// Functions that share the helpers of this file.
#include "gt/types/0892.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Moves the cursor (+0x10) of a range (+8 begin, +0xC end) by `step` modulo its length, clamped to the range.
// Nothing happens while the byte at +4 is 0.
GT_FUNCTION(0x0892B778u, advance_cursor, Void, (Game &game, Ptr<Object_0892B758> object, u32 step)) {
    if (object->enabled == 0u) return;
    const u32 end = object->end_index;
    const u32 begin = object->begin_index;
    const u32 current = object->current_index;
    const u32 sum = static_cast<u32>(remainder(signed_of(step), signed_of(end - begin))) + current;
    u32 next = begin;
    if (signed_of(sum) >= signed_of(begin)) next = signed_of(sum) < signed_of(end) ? sum : end - 1u;
    object->current_index = next;
}

// Runs 08B34888 on the member at +0x10, then 08ACD1F8 on the member at +0x240 when the byte at +0x1F6 is set, and
// ends in 08B34B24 on the first member. The incoming float is read by none of them.
GT_FUNCTION(0x08A13AD8u, Class_08CD0418_set_entry_rates_negative_if_enabled, Word, (Game &game, Ptr<Object_08A12AE0> object, float)) {
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, address_of(object->lock));
    if (u8_at(game, object + 0x1F6u) != 0u) set_all_entry_rates_negative(game, address_of(object->stream_control));
    frame.close();
    return static_cast<u32>(RecursiveLock_release(game, address_of(object->lock)));
}

// Builds a float object from the float at source + 0x14, assigns it to `target`, releases the local and gives `target`.
GT_FUNCTION(0x08A87FC0u, hFloat_copy_of_value, Word, (Game &game, Ptr<hFloat> target, Ptr<Object_08A87FC0_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    adhoc_new_float_object(game, address_of(local_0), source->f14);
    Holder_copy_3(game, target, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return target;
}

// While the first byte of `object` is 0, asks 08B643A8 about it and runs 08B64344 when the answer is 0.
// Gives (1, 1) when 08B643A8 answered non-zero, else (0, 0).
GT_FUNCTION(0x08B6441Cu, cxa_guard_acquire, DoubleWord, (Game &game, Ptr<s8> object)) {
    GT_FRAME(0x10u);
    if (*object != 0) return pair(0u, 0u);
    lock_guard_mutex(game);
    if (func_08B643A8(game, object) != 0u) return pair(1u, 1u);
    func_08B64344(game);
    return pair(0u, 0u);
}

// C's div(): quotient (low) and remainder (high). The fix-up of a remainder with the wrong sign never fires, but is kept.
GT_FUNCTION(0x08B77CD8u, divide_with_remainder, DoubleWord, (Game &game, u32 numerator, u32 denominator)) {
    const s32 dividend = signed_of(numerator);
    const s32 divisor = signed_of(denominator);
    u32 result = static_cast<u32>(quotient(dividend, divisor));
    u32 rest = static_cast<u32>(remainder(dividend, divisor));
    if (dividend >= 0 && signed_of(rest) < 0) {
        ++result;
        rest -= denominator;
    } else if (dividend < 0 && signed_of(rest) > 0) {
        --result;
        rest += denominator;
    }
    return pair(result, rest);
}

} // namespace gt::game
