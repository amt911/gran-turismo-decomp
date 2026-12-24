// Structured rewrites of functions from 08821A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08821A98 {

using namespace gt::game::structured;

// If the first byte of the text at a1 is not NUL, copies at most 0x80 bytes of it into a stack buffer (0x08B1AEAC) and passes
// the buffer to 0x088219F8(this, buffer). The text is 16-bit: 0x80 units fill 0x100 bytes, and without a NUL the callee
// reads on into the saved registers above the buffer.
void func_08821A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x110u);
    const Saved saved(rt, ctx, frame, {{16u, 0x100u}, {31u, 0x104u}});
    const u32 buffer = frame.at(0x0u);
    const s32 first = s8_at(rt, text);
    give(ctx, static_cast<u32>(first));
    if (first == 0) return;
    call(rt, ctx, 0x08B1AEACu, {buffer, text, 0x80u});
    call(rt, ctx, 0x088219F8u, {self, buffer});
}

// slot (a0) is a holder slot, count (a1) a count, holder (a2) a pointer to an object pointer; only when count > 0: builds
// a temporary (0x08931B74), fills it with a virtual call on *holder, 0x08931E54 decides whether 0x0883F508 converts it
// into the slot, the holder is released, 0x08B60804 / 0x08B8542C run on the object taken from sp+8, and 0x08931C38 closes.
void func_0883F654(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 buffer = frame.at(0x10u);
    call(rt, ctx, 0x08931B74u, {buffer});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, object, 0xCu, {frame.at(8u), object});
    const u32 converted = call(rt, ctx, 0x08931E54u, {buffer, word(rt, frame.at(8u))});
    u32 arg = word(rt, frame.at(8u));
    if (converted != 0u) {
        const u32 buf = frame.at(4u);
        call(rt, ctx, 0x0883F508u, {buf, buffer, 0u});
        const u32 released = word(rt, buf);
        if (slot != buf) call(rt, ctx, guest::holder_reset, {slot, released});
        call(rt, ctx, guest::holder_destroy, {buf});
        arg = word(rt, frame.at(8u));
    }
    const u32 base = arg - 0xCu;
    give(ctx, 0x08D74FD0u);  // the compared constant, still in the result register at the next call
    if (base != 0x08D74FD0u) {
        const u32 result = call(rt, ctx, 0x08B60804u, {arg - 4u, 0xFFFFFFFFu});
        if (signed_of(result) <= 0) call(rt, ctx, 0x08B8542Cu, {base, frame.at(0u)});
    }
    call(rt, ctx, 0x08931C38u, {buffer});
}

// Picks one of the sub-structures of word(self) by the flag bytes at +0x14..+0x18 (offsets 0x90, 0x100, 0xE4, 0xC8 or 0xAC),
// then submits its fields to 0x08865A04 when flag +0x17 is set, or clamps the racers_max count over +0x7C to the structure's
// first word and submits it to 0x08865B98. Returns 0.
void func_0885BFE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self);
    const u32 flag_14 = u8_at(rt, object + 0x14u);
    const u32 flag_15 = u8_at(rt, object + 0x15u);
    const u32 flag_17 = u8_at(rt, object + 0x17u);
    u32 selected = u8_at(rt, object + 0x18u) != 0u ? object + 0x100u : object + 0x90u;
    if (flag_14 != 0u) {
        if (flag_17 != 0u) selected = object + 0xE4u;
        else selected = flag_15 != 0u ? object + 0xC8u : object + 0xACu;
    }
    const u32 limit = flag_15 != 0u ? 0xFFFFFFFFu : word(rt, selected + 0x14u);
    if (flag_17 != 0u) {
        call(rt, ctx, 0x08865A04u,
             {word(rt, self + 4u), word(rt, selected + 4u), word(rt, selected + 8u), word(rt, selected + 0xCu),
              word(rt, selected + 0x10u), word(rt, selected + 0x18u)});
    } else {
        const u32 count = call(rt, ctx, 0x088D5DA8u, {word(rt, object + 0x7Cu), object});
        const u32 structure_limit = word(rt, selected);
        const u32 next_word = word(rt, selected + 0x18u);
        const u32 smaller = signed_of(count) < signed_of(structure_limit) ? count : structure_limit;
        const u32 chosen = structure_limit != 0u ? smaller : count;
        call(rt, ctx, 0x08865B98u,
             {word(rt, self + 4u), chosen, word(rt, selected + 4u), word(rt, selected + 8u), word(rt, selected + 0xCu),
              word(rt, selected + 0x10u), next_word, limit});
    }
    give(ctx, 0u);
}

// Registers the slot at table + 0x1C + 4*index under a mutex, creates a record if the slot is free, waits for the pending
// record to finish, submits a new one built from (source, third) and waits for it to finish. t0 is the extra finish
// argument. Returns 1 on success, 0 on failure or timeout.
void func_0885CCDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0u), argument(ctx, 4));  // sw t0, 0(sp): the last call reads it back
    const u32 lock = owner + 8u;
    const u32 slot_offset = index * 4u;
    call(rt, ctx, guest::heap_lock, {lock});
    u32 table = word(rt, owner);
    u32 number = word(rt, table + slot_offset + 0x1Cu);
    if (number == 0xFFFFFFFFu) {
        const u32 used = word(rt, table + 4u);
        if (signed_of(used) < 4) {
            const u32 record = word(rt, table) + used * 0x188u;
            call(rt, ctx, 0x0885D480u, {record, 0x08C9F574u});
            call(rt, ctx, 0x0885DB04u, {record});
            put(rt, word(rt, owner) + 4u, used + 1u);
            number = used;
            table = word(rt, owner);
        }
    }
    put(rt, table + slot_offset + 0x1Cu, number);
    call(rt, ctx, guest::heap_unlock, {lock});
    if (number == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 record = word(rt, word(rt, owner)) + number * 0x188u;
    const u32 pending = word(rt, record + 0x1Cu);
    if (pending != 0xFFFFFFFFu) {
        call(rt, ctx, 0x08861C2Cu, {word(rt, owner + 4u), pending, 0u});
        u32 tries = 0u;
        while (call(rt, ctx, 0x0885E4C4u, {word(rt, owner + 4u), pending}) != 3u) {
            call(rt, ctx, 0x08B2E2B8u, {0x2710u});
            if (tries == 0x15u) {
                give(ctx, 0u);
                return;
            }
            ++tries;
        }
    }
    const u32 first = call(rt, ctx, 0x0888EBE0u, {source, 0u});
    const u32 made = call(rt, ctx, 0x0888EBF4u, {source, 0u, 0u});
    if (first == 0u) {
        give(ctx, 0u);
        return;
    }
    if (made == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x0885DB58u, {record, first, made});
    if (call(rt, ctx, 0x08862150u, {word(rt, owner + 4u), number}) == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 tries = 0u;
    u32 current;
    for (;;) {
        current = word(rt, record + 0x1Cu);
        if (current != 0xFFFFFFFFu && call(rt, ctx, 0x0885E4C4u, {word(rt, owner + 4u), current}) != 3u) break;
        call(rt, ctx, 0x08B2E2B8u, {0x2710u});
        if (tries == 0x3E9u) {
            give(ctx, 0u);
            return;
        }
        ++tries;
    }
    call(rt, ctx, 0x0885E68Cu, {word(rt, owner + 4u), current, third, word(rt, frame.at(0u))});
    give(ctx, 1u);
}

} // namespace st_08821A98
} // namespace gt::game

GT_DECOMP(0x08821A98u, gt::game::st_08821A98::func_08821A98, gt::ReturnKind::Word);
GT_DECOMP(0x0883F654u, gt::game::st_08821A98::func_0883F654, gt::ReturnKind::Word);
GT_DECOMP(0x0885BFE0u, gt::game::st_08821A98::func_0885BFE0, gt::ReturnKind::Word);
GT_DECOMP(0x0885CCDCu, gt::game::st_08821A98::func_0885CCDC, gt::ReturnKind::Word);
