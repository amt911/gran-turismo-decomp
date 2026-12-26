// Functions that share the helpers of this file.
#include "gt/functions/0883.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStringRep = 0x08D74FD0u;

void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, rep);
}

} // namespace

// func_0883E7CC(holder *out, n, holder): for n > 0, out = the value func_08A5DEE8 makes of the held
// object's 64-bit id — of its name (virtual +0xC, func_08931014) when it is of the class func_08A6BF34
// names (func_08A76F20), else its virtual +0x50.
GT_FUNCTION(0x0883E7CCu, MSpecDB_getCourseCode, Void, (Game &game, u32 out, u32 count, u32 holder)) {
    if (static_cast<s32>(count) <= 0) return;
    Frame frame(game, 0x20u);
    const auto held = [&] {
        const u32 value = word(game, holder);
        if (value == 0u) gt_core_null_object_check(game);
        return value;
    };
    const auto deliver = [&](u64 id, u32 slot) {
        adhoc_new_long_object(game, frame.at(slot), 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
        if (out != frame.at(slot)) gt_core_holder_reset(game, out, word(game, frame.at(slot)));
        gt_core_holder_destroy(game, frame.at(slot));
    };
    const u32 object = held();
    const u32 class_id = func_08A6BF34(game);
    if (gt_game_isInstanceOf(game, object, class_id) != 0u) {
        const u32 named = held();
        (void)call_virtual(game, named, 0xCu, {frame.at(0xCu), named});
        const u64 id = func_08931014(game, word(game, frame.at(0xCu)));
        deliver(id, 4u);
        release_string(game, word(game, frame.at(0xCu)));
    } else {
        const u32 other = held();
        const GuestResult id = call_virtual(game, other, 0x50u, {other});
        deliver(pair(id.v0, id.v1), 8u);
    }
}

// a0 = self, a1 = output holder, a3 = holder. Converts the 64-bit value at self+0x18/+0x1C through 0x08B6EE4C/0x08B6EE80 (halving
// with 0x08B71328 when the answer is <= 0), divides it (0x08B6683C) by the virtual +0x50 value of the holder's object (converted
// the same way), converts the quotient (0x08B6F1B8), stores it as a long in a frame holder (0x08A5DEE8), moves it to output and
// releases both.
GT_FUNCTION(0x08A5E4E0u, func_08A5E4E0, Word, (Game &game, u32 self, u32 output, u32, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 high = word(game, self + 0x1Cu);
    const u32 low = word(game, self + 0x18u);
    const auto convert = [&](u32 lo, u32 hi) -> u64 {
        const u32 answer = func_08B6EE4C(game, lo, hi, 0u, 0u);
        if (static_cast<s32>(answer) > 0) return func_08B6EE80(game, lo, hi);
        const u32 half_lo = (lo >> 1) | (hi << 31);
        const u32 half_hi = hi >> 1;
        const u64 half = func_08B6EE80(game, (lo & 1u) | half_lo, half_hi);
        return func_08B71328(game, static_cast<u32>(half), static_cast<u32>(half >> 32),
                              static_cast<u32>(half), static_cast<u32>(half >> 32));
    };
    const u64 numerator = convert(low, high);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult size = call_virtual(game, object, 0x50u, {object});
    const u64 denominator = convert(size.v0, size.v1);
    const u64 quotient = func_08B6683C(game, static_cast<u32>(numerator), static_cast<u32>(numerator >> 32),
                                       static_cast<u32>(denominator), static_cast<u32>(denominator >> 32));
    const u64 converted = func_08B6F1B8(game, static_cast<u32>(quotient), static_cast<u32>(quotient >> 32));
    adhoc_new_long_object(game, frame.at(0u), static_cast<u32>(converted), static_cast<u32>(converted),
                          static_cast<u32>(converted >> 32));
    const u32 made = word(game, frame.at(0u));
    if (output != frame.at(0u)) gt_core_holder_reset(game, output, made);
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
