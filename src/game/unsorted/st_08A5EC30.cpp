// Structured rewrites of functions from 08A5EC30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD2.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5EC30 {

using namespace gt::game::structured;

} // namespace st_08A5EC30
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A5EC30;

// Increments the 64-bit counter at self+0x18/+0x1C, passes the old counter (lo, hi) and the carry to 0x08A5DEE8 into the
// holder slot on the frame, resets the holder `target` to the new value when it is not the frame slot, and destroys the frame slot.
GT_FUNCTION(0x08A5EC30u, post_increment_value, Word, (Game &game, Ptr<Object_08A5EC30> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    const u32 new_low = low + 1u;
    const u32 carry = new_low < low ? 1u : 0u;
    const u32 new_high = carry + high;
    self->low_word = new_low;
    self->high_word = new_high;
    adhoc_new_long_object(game, &local_0, carry, low, high);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Converts the word at self+0x14 through 0x08B71CE0 and, when that word is negative, passes the 64-bit result and the
// double 2^31 (0x41F00000:0) to 0x08B71328. Returns the last call's result.
GT_FUNCTION(0x08A5F5A0u, hUInt_to_double, DoubleWord, (Game &game, Ptr<hUInt> self)) {
    GT_FRAME(0x10u);
    const Ptr<u8> value = self->f14;
    const u64 both = convert_int_to_double(game, value);
    const u32 low = static_cast<u32>(both);
    const u32 high = static_cast<u32>(both >> 32);
    if (signed_of(value) >= 0) return both;
    return double_add(game, low, high, 0u, 0x41F00000u);
}

// Callback (a1 = destination, kind = kind, a3 = value): only kind 1 acts; it builds the value into the frame slot, converts
// it into the holder at frame 0, hands the holder and the slot to 0x08A61444 and destroys both. Returns 1.
GT_FUNCTION(0x08A614A8u, adhoc_init_25D310_append, Word, (Game &game, u32, u32 destination, u32 kind, u32 value)) {
    if (kind != 1u) return 1u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, scratch, 4u);
    hThread_holder_from_2(game, &scratch, value);
    hThreadGroup_holder_from(game, &local_0, destination);
    const Ptr<Object_08A61444> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    append_entry(game, object, address_of(scratch));
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &scratch);
}

// Takes over the ring slot at this[0x20]: retains its old content, releases this[0x1C], stores the old content and puts
// this in the slot; then while limit < (this[0x28] - this[0x24]) / 4 calls 0x08A63C5C(this, limit) into this[0x50]
// (answer 2 ends the loop and is returned). Otherwise returns this[0x50]. Finally restores the slot and releases and
// clears this[0x1C].
GT_FUNCTION(0x08A63F1Cu, run_as_current_until_depth, Word, (Game &game, Ptr<Object_08A61584> self, u32 limit)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A63F1C_slot> slot = self->slot;
    const Ptr<Object_08A61584> previous = slot->f0;
    if (previous != 0u) gt_core_object_retain_weak(game, previous);
    const Ptr<Object_08A61584> old = self->previous;
    if (old != 0u) gt_core_object_release_weak(game, old);
    self->previous = previous;
    slot->f0 = self;
    Ptr<Object_08A61584> current = self;
    for (;;) {
        const u32 count = static_cast<u32>(signed_of(self->stack.end - current->stack.begin) >> 2);
        if (!(limit < count)) {
            current = current->state;
            break;
        }
        const Ptr<Object_08A61584> answer = run_until_stack_depth(game, current, limit);
        current->state = answer;
        if (answer == 2u) {
            current = 2u;
            break;
        }
    }
    slot->f0 = previous;
    const Ptr<Object_08A61584> leftover = self->previous;
    if (leftover != 0u) gt_core_object_release_weak(game, leftover);
    self->previous = 0u;
    return current;
}

// Constructor of self: calls 0x08A644FC(self, 0x1C, other) and sets the vtable to 0x08CD2CF0.
GT_FUNCTION(0x08A645ECu, Class_08CD2CF0_construct, Void, (Game &game, Ptr<Object_08A64594> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0x1Cu, other);
        self->method_table = methods_08CD2CF0;
    }
}

} // namespace gt::game

