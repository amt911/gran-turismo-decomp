// Structured rewrites of functions from 08AC3570 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC3570 {

using namespace gt::game::structured;

// Takes the lock at +0x18C of `owner`; when the flag at +0x1B4 is set, calls 0x08AC2CDC(owner) and clears +0x1B5.
// Releases the lock through the tail call.
void func_08AC37C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 lock = owner + 0x18Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (u8_at(rt, owner + 0x1B4u) != 0u) {
            call(rt, ctx, 0x08AC2CDCu, {owner});
            put8(rt, owner + 0x1B5u, 0u);
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Under the lock at self+0x18C: when the byte at +0x1B4 is set, either 0x08AC37C8 refreshes the state or the word at +0
// being negative selects 0x08AC36E0(self, self+0x1B6), whose result is returned; otherwise 1. 0 when +0x1B4 is clear.
void func_08AC381C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 0x18Cu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {lock});
    u32 answer = 0u;
    if (u8_at(rt, self + 0x1B4u) != 0u) {
        answer = 1u;
        if (u8_at(rt, self + 0x1B5u) != 0u) {
            call(rt, ctx, 0x08AC37C8u, {self});
            answer = call(rt, ctx, 0x08AC36E0u, {self, self + 0x1B6u});
        } else if (signed_of(word(rt, self)) < 0) {
            answer = call(rt, ctx, 0x08AC36E0u, {self, self + 0x1B6u});
        }
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, answer);
}

// Advances the cursor at self+0xC98 from the count 0x08AC38AC(self+0x9DC) gives. Count <= 0: cursor = -1, returns 0.
// Otherwise the cursor becomes (old + 1) mod count (0 while the old one is negative) when +0xCA8 is clear, or the
// result of 0x08AC30B4(self, 0) (refreshing +0xC9C on change) when it is set. Returns 1.
void func_08AC391C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 count = signed_of(call(rt, ctx, 0x08AC38ACu, {self + 0x9DCu}));
    if (count <= 0) {
        put(rt, self + 0xC98u, 0xFFFFFFFFu);
        give(ctx, 0u);
        return;
    }
    u32 cursor = 0u;
    if (u8_at(rt, self + 0xCA8u) == 0u) {
        const s32 previous = s32_at(rt, self + 0xC98u);
        if (previous >= 0) cursor = static_cast<u32>((previous + 1) % count);
    } else {
        if (word(rt, self + 0xC9Cu) != static_cast<u32>(count)) {
            put(rt, self + 0xC9Cu, static_cast<u32>(count));
            put(rt, self + 0xCA0u, 0u);
            put(rt, self + 0xCA4u, 0u);
        }
        cursor = call(rt, ctx, 0x08AC30B4u, {self, 0u});
    }
    put(rt, self + 0xC98u, cursor);
    give(ctx, 1u);
}

// Appends to `output` (limit `limit`) the name 0x08AC39B0 reads from this+0x9DC into the stack (under the lock at
// this+0xB68), when it ends with 0x08CB46FC and fits with the text at this+0xC12; returns 1 when it did, 0 otherwise.
void func_08AC3A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const s32 limit = signed_of(argument(ctx, 2));
    const u32 lock = self + 0xB68u;
    GuestFrame frame(ctx, 0x120u);
    if (s32_at(rt, self + 0xC98u) < 0) {
        if (call(rt, ctx, 0x08AC391Cu, {self}) == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    call(rt, ctx, guest::heap_lock, {lock});
    if (call(rt, ctx, 0x08AC39B0u, {self + 0x9DCu, word(rt, self + 0xC98u), frame.at(0u), 0x100u}) == 0u) {
        call(rt, ctx, guest::heap_unlock, {lock});
        give(ctx, 0u);
        return;
    }
    const u32 length = call(rt, ctx, guest::strlen, {frame.at(0u)});
    u32 result = 0u;
    if (signed_of(length) >= 5) {
        if (call(rt, ctx, 0x08B7B8C4u, {frame.at(0u) + length - 4u, 0x08CB46FCu}) == 0u) {
            const u32 text = self + 0xC12u;
            const u32 total = length + call(rt, ctx, guest::strlen, {text});
            if (signed_of(total) < limit) {
                call(rt, ctx, 0x08B7BB6Cu, {output, text});
                call(rt, ctx, 0x08B7B9ACu, {output, frame.at(0u)});
                result = 1u;
            }
        }
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

// True when the signed byte `ch` is an ASCII letter or digit.
void func_08AC447C(Runtime &rt, AllegrexContext &ctx) {
    const u32 ch = static_cast<u32>(signed_of(argument(ctx, 0)));
    const bool digit = ((ch - 0x30u) & 0xFFu) < 0xAu;
    const bool letter = ((ch - 0x41u) & 0xFFu) < 0x1Au;
    give(ctx, letter || digit ? 1u : 0u);
}

// Under the lock at self+8: when the float at +0x25AC is zero the byte at +0x25B2 is cleared; the pending object at
// +0x25B8 is taken and cleared, and after the unlock released through 0x08B1B99C when it was set.
void func_08AC5014(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 8u;
    u32 pending = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (float_at(rt, self + 0x25ACu) == 0.0f) put8(rt, self + 0x25B2u, 0u);
        pending = word(rt, self + 0x25B8u);
        put(rt, self + 0x25B8u, 0u);
        call(rt, ctx, guest::heap_unlock, {lock});
    }
    if (pending != 0u) tail_call(ctx, 0x08B1B99Cu, {pending});
}

// Resets `owner`: 0x08AC4ED4(owner), 0x08AC5014(owner), clears the words at +0 and +4, runs 0x08C3CC54(+0x25C0),
// 0x08AC64FC(+0x460) and 0x08B28BE0(+0x30), then tail-calls 0x08B28DC4(+8).
void func_08AC653C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AC4ED4u, {owner}, {0.0f});
        call(rt, ctx, 0x08AC5014u, {owner});
        put(rt, owner, 0u);
        put(rt, owner + 4u, 0u);
        call(rt, ctx, 0x08C3CC54u, {owner + 0x25C0u});
        call(rt, ctx, 0x08AC64FCu, {owner + 0x460u});
        call(rt, ctx, 0x08B28BE0u, {owner + 0x30u});
    }
    tail_call(ctx, 0x08B28DC4u, {owner + 8u});
}

// Resets the state block at `self`: initialises the sub-objects at +8, +0x30 and +0x460, clears the flags, timers
// and counters, sets the floats at +0x259C and +0x25A4 to 1.0f, builds the table at +0x5C (0x400 entries) and
// clears the pointer pair at +0 and +4.
void func_08AC6658(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B28DCCu, {self + 8u});
    call(rt, ctx, 0x08B28D34u, {self + 0x30u});
    call(rt, ctx, 0x08AC646Cu, {self + 0x460u});
    put8(rt, self + 0x25B1u, 0u);
    put8(rt, self + 0x25B2u, 0u);
    put_float(rt, self + 0x25A4u, 1.0f);
    put8(rt, self + 0x25B3u, 0u);
    put_float(rt, self + 0x259Cu, 1.0f);
    put(rt, self + 0x2598u, 0u);
    put(rt, self + 0x25A0u, 0u);
    put(rt, self + 0x25A8u, 0u);
    put(rt, self + 0x25ACu, 0u);
    put8(rt, self + 0x25B0u, 0u);
    put8(rt, self + 0x25B4u, 0u);
    put(rt, self + 0x25B8u, 0u);
    put(rt, self + 0x25BCu, 0u);
    call(rt, ctx, 0x08C3CC64u, {self + 0x25C0u, self + 0x6A00u, 2u});
    put(rt, self + 0x25E0u, 0xFFFFFFFFu);
    put8(rt, self + 0x25DCu, 0u);
    put(rt, self + 0x25E4u, 0u);
    call(rt, ctx, guest::memset, {self + 0x5Cu, 0u, 0x400u});
    put(rt, self + 4u, 0u);
    put(rt, self, 0u);
}

// Under the lock at self+8: sets the byte at +0x25B2, builds the frame block (0x2000, self, 0x08AC6414, 0) through
// 0x08B2E314(1, 0), feeds 0x08B2E134's answer into 0x08B1B92C(block+8, block, answer, 0) and stores the word at
// +0x25B8; unlocks.
void func_08AC67B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 8u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {lock});
    put8(rt, self + 0x25B2u, 1u);
    put(rt, frame.at(4u), 0x2000u);
    put(rt, frame.at(0xCu), self);
    put(rt, frame.at(8u), 0x08AC6414u);
    put(rt, frame.at(0u), 0u);
    const u32 created = call(rt, ctx, 0x08B2E314u, {1u, 0u});
    const u32 inner = call(rt, ctx, 0x08B2E134u, {created});
    const u32 handle = call(rt, ctx, 0x08B1B92Cu, {frame.at(8u), frame.at(0u), inner, 0u});
    put(rt, self + 0x25B8u, handle);
    call(rt, ctx, guest::heap_unlock, {lock});
}

// Releases the handle at +0x2C of `object` when it is valid (>= 0): locks, marks the field -1, calls 0x08C7AB38 on the
// handle and unlocks. Returns 1 either way.
void func_08AC7140(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (s32_at(rt, object + 0x2Cu) >= 0) {
        call(rt, ctx, guest::heap_lock, {object});
        const u32 handle = word(rt, object + 0x2Cu);
        put(rt, object + 0x2Cu, 0xFFFFFFFFu);
        call(rt, ctx, 0x08C7AB38u, {handle});
        call(rt, ctx, guest::heap_unlock, {object});
    }
    give(ctx, 1u);
}

} // namespace st_08AC3570
} // namespace gt::game

GT_DECOMP(0x08AC37C8u, gt::game::st_08AC3570::func_08AC37C8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC381Cu, gt::game::st_08AC3570::func_08AC381C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC391Cu, gt::game::st_08AC3570::func_08AC391C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC3A98u, gt::game::st_08AC3570::func_08AC3A98, gt::ReturnKind::Word);
GT_DECOMP(0x08AC447Cu, gt::game::st_08AC3570::func_08AC447C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC5014u, gt::game::st_08AC3570::func_08AC5014, gt::ReturnKind::Word);
GT_DECOMP(0x08AC653Cu, gt::game::st_08AC3570::func_08AC653C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC6658u, gt::game::st_08AC3570::func_08AC6658, gt::ReturnKind::Word);
GT_DECOMP(0x08AC67B0u, gt::game::st_08AC3570::func_08AC67B0, gt::ReturnKind::Word);
GT_DECOMP(0x08AC7140u, gt::game::st_08AC3570::func_08AC7140, gt::ReturnKind::Word);
