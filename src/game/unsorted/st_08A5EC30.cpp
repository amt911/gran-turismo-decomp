// Structured rewrites of functions from 08A5EC30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5EC30 {

using namespace gt::game::structured;

// Constructor of self: vtable 0x08CCB980, zeroed fields, sub-objects built at +0x20, +0x24, +0x3C, +0x4C and +0x54 and
// the byte at +0x58 copied from 0x08CFF20C; ends with a tail call 0x08C22DDC(self+0x24, 0xA).
void func_08A629FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 sub = self + 0x24u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76ACCu);
        put(rt, self, 0x08CCB980u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x1Cu, 0u);
        call(rt, ctx, 0x08A5CB28u);
        put(rt, self + 0x20u, given(ctx));
        put(rt, sub + 4u, 0u);
        put(rt, sub + 8u, 0u);
        put(rt, sub, 0u);
        put(rt, self + 0x30u, 0u);
        put(rt, self + 0x34u, 0u);
        put(rt, self + 0x38u, 0u);
        call(rt, ctx, 0x08A72818u, {0u, 0u, 0u, 1u});
        put(rt, self + 0x3Cu, given(ctx));
        put(rt, self + 0x40u, 0u);
        put(rt, self + 0x44u, 0u);
        put(rt, self + 0x48u, 0u);
        call(rt, ctx, 0x08A76AA0u, {self + 0x4Cu});
        put(rt, self + 0x50u, 0u);
        call(rt, ctx, guest::holder_copy_2, {self + 0x54u, 0x08CF6ED8u});
        give_pair(ctx, 0x08D00000u, u8_at(rt, 0x08CFF20Cu));
        put8(rt, self + 0x58u, given_high(ctx));
    }
    tail_call(ctx, 0x08C22DDCu, {sub, 0xAu});
}

} // namespace st_08A5EC30
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A5EC30;

// Increments the 64-bit counter at self+0x18/+0x1C, passes the old counter (lo, hi) and the carry to 0x08A5DEE8 into the
// holder slot on the frame, resets the holder `target` to the new value when it is not the frame slot, and destroys the frame slot.
GT_FUNCTION(0x08A5EC30u, func_08A5EC30, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    const u32 new_low = low + 1u;
    const u32 carry = new_low < low ? 1u : 0u;
    const u32 new_high = carry + high;
    put(game, self + 0x18u, new_low);
    put(game, self + 0x1Cu, new_high);
    adhoc_new_long_object(game, frame.at(0u), carry, low, high);
    if (target != frame.at(0u)) gt_core_holder_reset(game, target, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Converts the word at self+0x14 through 0x08B71CE0 and, when that word is negative, passes the 64-bit result and the
// double 2^31 (0x41F00000:0) to 0x08B71328. Returns the last call's result.
GT_FUNCTION(0x08A5F5A0u, func_08A5F5A0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 value = word(game, a0 + 0x14u);
    const u64 both = func_08B71CE0(game, value);
    const u32 low = static_cast<u32>(both), high = static_cast<u32>(both >> 32);
    if (signed_of(value) >= 0) return both;
    return func_08B71328(game, low, high, 0u, 0x41F00000u);
}

// Callback (a1 = destination, a2 = kind, a3 = value): only kind 1 acts; it builds the value into the frame slot, converts
// it into the holder at frame 0, hands the holder and the slot to 0x08A61444 and destroys both. Returns 1.
GT_FUNCTION(0x08A614A8u, adhoc_init_25D310_append, Word, (Game &game, u32, u32 destination, u32 a2, u32 value)) {
    if (a2 != 1u) return 1u;
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(4u);
    func_08A61C18(game, scratch, value);
    func_08A60D90(game, frame.at(0u), destination);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_08A61444(game, object, scratch);
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, scratch);
}

// Takes over the ring slot at this[0x20]: retains its old content, releases this[0x1C], stores the old content and puts
// this in the slot; then while limit < (this[0x28] - this[0x24]) / 4 calls 0x08A63C5C(this, limit) into this[0x50]
// (answer 2 ends the loop and is returned). Otherwise returns this[0x50]. Finally restores the slot and releases and
// clears this[0x1C].
GT_FUNCTION(0x08A63F1Cu, func_08A63F1C, Word, (Game &game, u32 self, u32 limit)) {
    Frame frame(game, 0x20u);
    const u32 slot = word(game, self + 0x20u);
    const u32 previous = word(game, slot);
    if (previous != 0u) gt_core_object_retain_weak(game, previous);
    const u32 old = word(game, self + 0x1Cu);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x1Cu, previous);
    put(game, slot, self);
    u32 current = self;
    for (;;) {
        const u32 count = static_cast<u32>(signed_of(word(game, self + 0x28u) - word(game, current + 0x24u)) >> 2);
        if (!(limit < count)) {
            current = word(game, current + 0x50u);
            break;
        }
        const u32 answer = func_08A63C5C(game, current, limit);
        put(game, current + 0x50u, answer);
        if (answer == 2u) {
            current = 2u;
            break;
        }
    }
    put(game, slot, previous);
    const u32 leftover = word(game, self + 0x1Cu);
    if (leftover != 0u) gt_core_object_release_weak(game, leftover);
    put(game, self + 0x1Cu, 0u);
    return current;
}

// Constructor of self: calls 0x08A644FC(self, 0x1C, other) and sets the vtable to 0x08CD2CF0.
GT_FUNCTION(0x08A645ECu, func_08A645EC, Void, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A644FC(game, self, 0x1Cu, other);
        put(game, self, 0x08CD2CF0u);
    }
}

} // namespace gt::game

GT_DECOMP(0x08A629FCu, gt::game::st_08A5EC30::func_08A629FC, gt::ReturnKind::Word);
