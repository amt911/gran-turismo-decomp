// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The method of the second object of the pair at +4 when there is one, else that of the first at +0; 0.0 with neither.
template <typename OnSecond, typename OnFirst>
float pair_dispatch(Game &game, u32 pair_address, OnSecond on_second, OnFirst on_first) {
    if (const u32 second = word(game, pair_address + 0x4u); second != 0u) return on_second(second);
    if (const u32 first = word(game, pair_address); first != 0u) return on_first(first);
    return 0.0f;
}

} // namespace

// The 64-bit words at +0x30 / +0x34 of the object at self + 0x130 minus the result of get_time_milliseconds(self);
// all ones when the difference is negative.
GT_FUNCTION(0x088DA394u, get_timeout_time_left, DoubleWord, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088DC180> state = word(game, self + 0x130u);
    const u32 total_low = state->timeout_deadline_low;
    const u32 total_high = state->timeout_deadline_high;
    low_word_before(game, state);
    const u64 used = get_time_milliseconds(game, self);
    const u32 low = total_low - static_cast<u32>(used);
    const u32 borrow = total_low < low ? 1u : 0u;
    const u32 high = total_high - static_cast<u32>(used >> 32) - borrow;
    if (static_cast<s32>(high) < 0) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    return pair(low, high);
}

// get_second_pair_row_value of the second object or get_first_pair_row_value of the first, with a column and a row index.
GT_FUNCTION(0x088FAE64u, get_row_value_3, Float, (Game &game, Ptr<Object_08898918_1> self, u32 column, u32 index)) {
    return pair_dispatch(
        game, self, [&](u32 second) { return get_second_pair_row_value(game, second, column, index); },
        [&](u32 first) { return get_first_pair_row_value(game, first, column, index); });
}

// wrap_by_period of the second object or wrap_by_period_2 of the first, with one float.
GT_FUNCTION(0x088FB0C8u, wrap_by_period_3, Float, (Game &game, u32 self, float x)) {
    return pair_dispatch(
        game, self, [&](u32 second) { return wrap_by_period(game, second, x); }, [&](u32 first) { return wrap_by_period_2(game, first, x); });
}

// get_crossing_ratio of the second object or get_crossing_ratio_2 of the first, with three floats.
GT_FUNCTION(0x088FB17Cu, get_crossing_ratio_3, Float, (Game &game, Ptr<Object_08898918_1> self, float a, float b, float c)) {
    return pair_dispatch(
        game, self, [&](u32 second) { return get_crossing_ratio(game, second, a, b, c); },
        [&](u32 first) { return get_crossing_ratio_2(game, first, a, b, c); });
}

// Writes the current time to the holder `out`: the scaled 64-bit clock goes to +0x14 / +0x18 of a new object.
GT_FUNCTION(0x08A33C70u, MTime_getCurrentTime, Word, (Game &game, u32 out)) {
    GT_FRAME(0x30u);
    const u64 clock = get_local_time_seconds(game);
    const u64 scaled = convert_seconds_to_date_time(game, static_cast<u32>(clock), static_cast<u32>(clock >> 32));
    put(game, frame.at(0x4u), static_cast<u32>(scaled));
    put(game, frame.at(0x8u), static_cast<u32>(scaled >> 32));
    put(game, frame.at(0x10u), static_cast<u32>(scaled));
    put(game, frame.at(0x14u), static_cast<u32>(scaled >> 32));
    mTime_new_object_2(game, frame.at(0u));
    const Ptr<Object_08A33C70_holder> holder = word(game, frame.at(0u));
    if (holder == 0u) gt_core_null_object_check(game);
    // Both frame words are loaded before either store: the holder may overlap the frame.
    const u32 second_word = word(game, frame.at(8u));
    const u32 first_word = word(game, frame.at(4u));
    holder->seconds_high = second_word;
    holder->seconds_low = first_word;
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Multiplies the 64-bit number at self + 0x18 by the one the object's method (table slot 0x50) returns, makes a long
// object of the product in a local holder and assigns it to `destination`.
GT_FUNCTION(0x08A5E294u, multiply_long_value_by_object_virtual, Word, (Game &game, Ptr<Object_08A5E294> self, u32 destination, u32, Ptr<Object_08A5E294_3> object_address)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5E294_object> object = object_address->f0;
    const u32 low = self->low;
    const u32 high = self->high;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5E294_table> table = object->method_table;
    const u32 method = table->method;
    high_word_before(game, table);
    const GuestResult answer = call_pointer(game, method, {object});
    const u64 product = pair(low, high) * pair(answer.v0, answer.v1);
    adhoc_new_long_object(game, &local_0, answer.a1, static_cast<u32>(product), static_cast<u32>(product >> 32));
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
