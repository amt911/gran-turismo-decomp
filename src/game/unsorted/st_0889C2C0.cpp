// Structured rewrites of functions from 0889C2C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889C2C0 {

using namespace gt::game::structured;

// Creates an object (0xBA0 bytes, configured with block_a, block_b, tables and shared pointers) into *out; host->vtable[0x104]
// gives a name owner, 088A0DD4 formats names into the 0x20-byte buffer, and by flag the host's 0xFC / 0x104 slots add the sub-objects to host.
void func_0889C2C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 host = argument(ctx, 1);
    const u32 block_a = argument(ctx, 2);
    const u32 block_b = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 user = argument(ctx, 5);
    GuestFrame frame(ctx, 0x80u);
    const u32 buffer = frame.at(0x24u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xBA0u});
    call(rt, ctx, 0x08BACF7Cu, {object, block_a, block_b});
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, out, object);
    put(rt, control + 4u, 1u);
    put(rt, control, 0x08CC23B8u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, out + 4u, control);
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});
    const u32 name_owner = call_virtual(rt, ctx, host, 0x104u, {host});
    put(rt, frame.at(0x1Cu), word(rt, out));
    put(rt, frame.at(0x20u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 4u : 5u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A188u, {word(rt, out) + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu)});
    release_block(rt, ctx, word(rt, frame.at(0x20u)));
    put(rt, frame.at(0x14u), word(rt, out));
    put(rt, frame.at(0x18u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 6u : 7u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A78Cu, {word(rt, out) + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u)});
    release_block(rt, ctx, word(rt, frame.at(0x18u)));
    call(rt, ctx, 0x088A0DD4u, {0xAu, 0u, name_owner, buffer, 0x20u});
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    call(rt, ctx, 0x08BAC9ECu, {word(rt, out) + 0x58u, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u, frame.at(0xCu)});
    release_block(rt, ctx, word(rt, frame.at(0x10u)));
    if (call_virtual(rt, ctx, host, 0xFCu, {host}) == 0u) return;
    put(rt, frame.at(4u), word(rt, out));
    put(rt, frame.at(8u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {3u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A78Cu, {word(rt, out) + 0x60u, block_b, buffer, 0u, user, frame.at(4u)});
    release_block(rt, ctx, word(rt, frame.at(8u)));
}

// Under the lock at this + 4, calls 0x088A1004 on each 0x7C-byte record of the table at *(this + 0x3C) (count at this + 0x38),
// then unlocks; v0 is the unlock's answer.
void func_088A117C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 4u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (s32_at(rt, self + 0x38u) > 0) {
            const u32 table = word(rt, self + 0x3Cu);
            for (s32 index = 0; index < s32_at(rt, self + 0x38u); ++index)
                call(rt, ctx, 0x088A1004u, {table + static_cast<u32>(index) * 0x7Cu});
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Tells the object 0x088A2364 of `first` and `second`, then, for each that is not -1, stores the other's low byte in the
// byte table at *(this + 0xC).
void func_088A24D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088A2364u, {self, first});
    call(rt, ctx, 0x088A2364u, {self, second});
    if (first == 0xFFFFFFFFu) return;  // v0 is the call's result
    const u32 table = word(rt, self + 0xCu);
    put8(rt, table + first, second);
    if (second == 0xFFFFFFFFu) return;  // v0 is still the call's result
    give(ctx, table + second);  // the address the asm leaves in v0
    put8(rt, table + second, first);
}

// Draws the list item `index` of this with a state chosen from `forced` (low byte of a2) and the object `object`, calls
// 0x088A24D0 with `first` when this + 0x18 is set, then tail-calls 0x088A258C with `first` and `second` when set.
void func_088A25A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 forced = argument(ctx, 2) & 0xFFu;
    const u32 object = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 second = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x20u);
        u32 state = 0u;
        u32 extra = 0u;
        if (forced != 0u) {
            state = 4u;
            if (object != 0u) extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        } else if (object != 0u) {
            if (call_virtual(rt, ctx, object, 0x60u, {object}) != 0u) state = 2u;
            extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        }
        const u32 kind = static_cast<u32>(s16_at(rt, word(rt, self + 0x10u) + index * 2u));
        const u32 record = word(rt, self + 0x4Cu) + kind * 0x7B0u;
        call(rt, ctx, 0x0894D9D0u, {word(rt, self + 0x54u), index, state, extra, record});
        if (u8_at(rt, self + 0x18u) == 0u) return;
        call(rt, ctx, 0x088A24D0u, {word(rt, self + 0x3Cu), index, first});
        if (second == 0u) return;
    }
    tail_call(ctx, 0x088A258Cu, {word(rt, self + 0x3Cu), first, second});
}

// Destructor of the object at a0: sets vtable 0x08CC27E8, frees the byte array at +0xC (0x08B61FC0), destroys the object at
// +8 through virtual slot 4, destroys the items at +4 from the last to the first through virtual slot 0, frees the item
// block (0x08B61FC0), and sets vtable 0x08CC2990 (returned in v0).
void func_088A2FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 8u}, {31u, 0xCu}, {17u, 4u}, {16u, 0u}});
    put(rt, self, 0x08CC27E8u);
    const u32 bytes = word(rt, self + 0xCu);
    if (bytes != 0u) call(rt, ctx, 0x08B61FC0u, {bytes});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call_virtual(rt, ctx, member, 4u, {member});
    const u32 head = word(rt, self + 4u);
    if (head != 0u) {
        const u32 count = word(rt, head - 4u);
        const u32 end = head + count * 0x7Cu;
        u32 item = end - 0x7Cu;
        if (head != end) {
            for (;;) {
                call_virtual(rt, ctx, item, 0u, {item});
                if (word(rt, self + 4u) == item) break;
                item -= 0x7Cu;
            }
        }
        call(rt, ctx, 0x08B61FC0u, {item - 4u});
    }
    put(rt, self, 0x08CC2990u);
    give(ctx, 0x08CC2990u);
}

// `holder` (a0) points to the owner word; takes the level record owner+0x38+384*(s8)(owner+8) through 0x08932558 and
// tail-calls 0x08930A9C(level id, owner, a1, a2).
void func_088A60E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 arg_a1 = argument(ctx, 1);
    const u32 arg_a2 = argument(ctx, 2);
    const u32 owner = word(rt, holder);
    const s32 level = s8_at(rt, owner + 8u);
    const u32 record = owner + static_cast<u32>(level) * 384u + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        const u32 level_id = call(rt, ctx, 0x08932558u, {record});
        give(ctx, level_id);
        tail_call(ctx, 0x08930A9Cu, {level_id, owner, arg_a1, arg_a2});
    }
}

} // namespace st_0889C2C0
} // namespace gt::game

GT_DECOMP(0x0889C2C0u, gt::game::st_0889C2C0::func_0889C2C0, gt::ReturnKind::Word);
GT_DECOMP(0x088A117Cu, gt::game::st_0889C2C0::func_088A117C, gt::ReturnKind::Word);
GT_DECOMP(0x088A24D0u, gt::game::st_0889C2C0::func_088A24D0, gt::ReturnKind::Word);
GT_DECOMP(0x088A25A8u, gt::game::st_0889C2C0::func_088A25A8, gt::ReturnKind::Word);
GT_DECOMP(0x088A2FA4u, gt::game::st_0889C2C0::func_088A2FA4, gt::ReturnKind::Word);
GT_DECOMP(0x088A60E8u, gt::game::st_0889C2C0::func_088A60E8, gt::ReturnKind::Word);
