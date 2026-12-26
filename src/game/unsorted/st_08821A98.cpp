// Structured rewrites of functions from 08821A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If the first byte of the text at a1 is not NUL, copies at most 0x80 bytes of it into a stack buffer (0x08B1AEAC) and passes
// the buffer to 0x088219F8(this, buffer). The text is 16-bit: 0x80 units fill 0x100 bytes, and without a NUL the callee
// reads on into the saved registers above the buffer.
GT_FUNCTION(0x08821A98u, func_08821A98, Void, (Game &game, u32 self, u32 text)) {
    Frame frame(game, 0x110u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x100u}, {31u, 0x104u}});
    const u32 buffer = frame.at(0x0u);
    const s32 first = s8_at(game, text);
    if (first == 0) return;
    func_08B1AEAC(game, buffer, text, 0x80u);
    func_088219F8(game, self, buffer);
}

// slot (a0) is a holder slot, count (a1) a count, holder (a2) a pointer to an object pointer; only when count > 0: builds
// a temporary (0x08931B74), fills it with a virtual call on *holder, 0x08931E54 decides whether 0x0883F508 converts it
// into the slot, the holder is released, 0x08B60804 / 0x08B8542C run on the object taken from sp+8, and 0x08931C38 closes.
GT_FUNCTION(0x0883F654u, MSpecDB_getCarsInRaceSet, Void, (Game &game, u32 slot, s32 count, u32 holder)) {
    Frame frame(game, 0x40u);
    if (count <= 0) return;
    const u32 buffer = frame.at(0x10u);
    func_08931B74(game, buffer);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {frame.at(8u), object});
    const u32 converted = func_08931E54(game, buffer, word(game, frame.at(8u)));
    u32 arg = word(game, frame.at(8u));
    if (converted != 0u) {
        const u32 buf = frame.at(4u);
        func_0883F508(game, buf, buffer, 0u);
        const u32 released = word(game, buf);
        if (slot != buf) gt_core_holder_reset(game, slot, released);
        gt_core_holder_destroy(game, buf);
        arg = word(game, frame.at(8u));
    }
    const u32 base = arg - 0xCu;
      // the compared constant, still in the result register at the next call
    if (base != 0x08D74FD0u) {
        const u32 result = func_08B60804(game, arg - 4u, 0xFFFFFFFFu);
        if (signed_of(result) <= 0) func_08B8542C(game, base);
    }
    func_08931C38(game, buffer);
}

// Picks one of the sub-structures of word(self) by the flag bytes at +0x14..+0x18 (offsets 0x90, 0x100, 0xE4, 0xC8 or 0xAC),
// then submits its fields to 0x08865A04 when flag +0x17 is set, or clamps the racers_max count over +0x7C to the structure's
// first word and submits it to 0x08865B98. Returns 0.
GT_FUNCTION(0x0885BFE0u, func_0885BFE0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self);
    const u32 flag_14 = u8_at(game, object + 0x14u);
    const u32 flag_15 = u8_at(game, object + 0x15u);
    const u32 flag_17 = u8_at(game, object + 0x17u);
    u32 selected = u8_at(game, object + 0x18u) != 0u ? object + 0x100u : object + 0x90u;
    if (flag_14 != 0u) {
        if (flag_17 != 0u) selected = object + 0xE4u;
        else selected = flag_15 != 0u ? object + 0xC8u : object + 0xACu;
    }
    const u32 limit = flag_15 != 0u ? 0xFFFFFFFFu : word(game, selected + 0x14u);
    if (flag_17 != 0u) {
        func_08865A04(game, word(game, self + 4u), word(game, selected + 4u), word(game, selected + 8u), word(game, selected + 0xCu), word(game, selected + 0x10u), word(game, selected + 0x18u));
    } else {
        const u32 count = RaceParameter_racers_max(game, word(game, object + 0x7Cu));
        const u32 structure_limit = word(game, selected);
        const u32 next_word = word(game, selected + 0x18u);
        const u32 smaller = signed_of(count) < signed_of(structure_limit) ? count : structure_limit;
        const u32 chosen = structure_limit != 0u ? smaller : count;
        func_08865B98(game, word(game, self + 4u), chosen, word(game, selected + 4u), word(game, selected + 8u), word(game, selected + 0xCu), word(game, selected + 0x10u), next_word, limit);
    }
    return 0u;
}

// Registers the slot at table + 0x1C + 4*index under a mutex, creates a record if the slot is free, waits for the pending
// record to finish, submits a new one built from (source, third) and waits for it to finish. t0 is the extra finish
// argument. Returns 1 on success, 0 on failure or timeout.
GT_FUNCTION(0x0885CCDCu, func_0885CCDC, Word, (Game &game, u32 owner, u32 index, u32 source, u32 third, u32 a4)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0u), a4);  // sw t0, 0(sp): the last call reads it back
    const u32 lock = owner + 8u;
    const u32 slot_offset = index * 4u;
    gt_libc_page_heap_heap_lock(game, lock);
    u32 table = word(game, owner);
    u32 number = word(game, table + slot_offset + 0x1Cu);
    if (number == 0xFFFFFFFFu) {
        const u32 used = word(game, table + 4u);
        if (signed_of(used) < 4) {
            const u32 record = word(game, table) + used * 0x188u;
            func_0885D480(game, record, 0x08C9F574u);
            func_0885DB04(game, record);
            put(game, word(game, owner) + 4u, used + 1u);
            number = used;
            table = word(game, owner);
        }
    }
    put(game, table + slot_offset + 0x1Cu, number);
    gt_libc_page_heap_heap_unlock(game, lock);
    if (number == 0xFFFFFFFFu) {
        return 0u;
    }
    const u32 record = word(game, word(game, owner)) + number * 0x188u;
    const u32 pending = word(game, record + 0x1Cu);
    if (pending != 0xFFFFFFFFu) {
        func_08861C2C(game, word(game, owner + 4u), pending, 0u);
        u32 tries = 0u;
        while (func_0885E4C4(game, word(game, owner + 4u), pending) != 3u) {
            func_08B2E2B8(game, 0x2710u);
            if (tries == 0x15u) {
                return 0u;
            }
            ++tries;
        }
    }
    const u32 first = func_0888EBE0(game, source, 0u);
    const u32 made = func_0888EBF4(game, source, 0u, 0u);
    if (first == 0u) {
        return 0u;
    }
    if (made == 0u) {
        return 0u;
    }
    func_0885DB58(game, record, first, made);
    if (func_08862150(game, word(game, owner + 4u), number) == 0u) {
        return 0u;
    }
    u32 tries = 0u;
    u32 current;
    for (;;) {
        current = word(game, record + 0x1Cu);
        if (current != 0xFFFFFFFFu && func_0885E4C4(game, word(game, owner + 4u), current) != 3u) break;
        func_08B2E2B8(game, 0x2710u);
        if (tries == 0x3E9u) {
            return 0u;
        }
        ++tries;
    }
    func_0885E68C(game, word(game, owner + 4u), current, third, word(game, frame.at(0u)));
    return 1u;
}

} // namespace gt::game
