// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/08A5.hpp"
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

constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;

void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
}

} // namespace

// MSpecDB_getCourseCode(holder *out, n, holder): for n > 0, out = the value adhoc_new_long_object makes of the held
// object's 64-bit id — of its name (virtual +0xC, get_specdb_slot_34_value) when it is of the class hString_the_class
// names (gt_game_isInstanceOf), else its virtual +0x50.
GT_FUNCTION(0x0883E7CCu, MSpecDB_getCourseCode, Void, (Game &game, u32 out, u32 count, Ptr<Object_0883E7CC_2> holder)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    const auto held = [&] {
        const u32 value = holder->f0;
        if (value == 0u) gt_core_null_object_check(game);
        return value;
    };
    const auto deliver = [&](u64 id, u32 slot) {
        adhoc_new_long_object(game, frame.at(slot), 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
        if (out != frame.at(slot)) gt_core_holder_reset(game, out, word(game, frame.at(slot)));
        gt_core_holder_destroy(game, frame.at(slot));
    };
    const u32 object = held();
    const u32 class_id = hString_the_class(game);
    if (gt_game_isInstanceOf(game, object, class_id) != 0u) {
        const u32 named = held();
        (void)call_virtual(game, named, 0xCu, {frame.at(0xCu), named});
        const u64 id = get_specdb_slot_34_value(game, word(game, frame.at(0xCu)));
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
GT_FUNCTION(0x08A5E4E0u, raise_unsigned_long_to_power, Word, (Game &game, Ptr<Object_08A5E4E0> self, u32 output, u32, Ptr<Object_08A5E4E0_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 high = self->high;
    const u32 low = self->low;
    const auto convert = [&](u32 lo, u32 hi) -> u64 {
        const u32 answer = compare_signed_int64(game, lo, hi, 0u, 0u);
        if (static_cast<s32>(answer) > 0) return convert_int64_to_double(game, lo, hi);
        const u32 half_lo = (lo >> 1) | (hi << 31);
        const u32 half_hi = hi >> 1;
        const u64 half = convert_int64_to_double(game, (lo & 1u) | half_lo, half_hi);
        return double_add(game, static_cast<u32>(half), static_cast<u32>(half >> 32), static_cast<u32>(half), static_cast<u32>(half >> 32));
    };
    const u64 numerator = convert(low, high);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult size = call_virtual(game, object, 0x50u, {object});
    const u64 denominator = convert(size.v0, size.v1);
    const u64 quotient = compute_power_checked(game, static_cast<u32>(numerator), static_cast<u32>(numerator >> 32), static_cast<u32>(denominator), static_cast<u32>(denominator >> 32));
    const u64 converted = convert_double_to_uint64(game, static_cast<u32>(quotient), static_cast<u32>(quotient >> 32));
    adhoc_new_long_object(game, &local_0, static_cast<u32>(converted), static_cast<u32>(converted), static_cast<u32>(converted >> 32));
    const u32 made = local_0;
    if (output != address_of(local_0)) gt_core_holder_reset(game, output, made);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
