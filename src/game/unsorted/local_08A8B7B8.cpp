// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult own_call_virtual(Game &game, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(game, object);
    const u32 function = word(game, table + offset);
    low_word_before(game, table);
    return call_address(game, function, arguments);
}

enum class PairOrder {
    LessThanOneUnsigned,     // sltiu a1, v0, 1
    GreaterThanZeroUnsigned, // sltu a1, zero, v0
    GreaterThanZeroSigned,   // slt a1, zero, v0
    Negative,                // slti a1, v0, 0
};

// arguments's object method at +0x58 returns a 64-bit value; `compare` combines it with a0's +0x18/+0x1c pair and returns
// another 64-bit value whose low word the order test turns into the bool, built at sp through 0x08A97A6C.
u32 predicate_pair_compare(Game &game, u32 self, u32 destination, u32 arguments, u32 message, u32 compare, PairOrder order) {
    GT_FRAME(0x30u);
    const u32 object = word(game, arguments);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult method = own_call_virtual(game, object, 0x58u, {object});
    const u32 compared = call_address(game, compare, {low, high, method.v0, method.v1}).v0;
    const s32 signed_value = static_cast<s32>(compared);
    u32 flag = 0u;
    switch (order) {
    case PairOrder::LessThanOneUnsigned: flag = compared < 1u ? 1u : 0u; break;
    case PairOrder::GreaterThanZeroUnsigned: flag = 0u < compared ? 1u : 0u; break;
    case PairOrder::GreaterThanZeroSigned: flag = 0 < signed_value ? 1u : 0u; break;
    case PairOrder::Negative: flag = signed_value < 0 ? 1u : 0u; break;
    }
    adhoc_new_bool_object(game, frame.at(0), flag);
    {
        u32 temporary = frame.at(0);
        if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// A virtual dispatch through a holder in t0: index = t0[1], offset = t0[0]. An odd index means the offset is a vtable
// slot (base + index/2 is the object), an even one the function itself. The result is built at sp+4 (int through
// 0x08A85B1C or float through 0x08A87EEC) and both temporaries are released.
u32 dispatch_builder(Game &game, u32 destination, u32 a1, u32 a2, u32 a3, u32 holder, u32 first, u32 builder, bool float_result) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 index = word(game, holder + 4u);
    const u32 offset = word(game, holder);
    call_address(game, first, {address_of(local_0), a1, a2, a3});
    const u32 base = local_0;
    const u32 half = static_cast<u32>(static_cast<s32>(index) >> 1);
    const u32 address = base + half;
    const u32 target = (index & 1u) != 0u ? word(game, word(game, address) + offset) : offset;
    GT_LOCAL(u32, temporary, 4u);
    const GuestResult result = call_address(game, target, {address});
    if (float_result) {
        call_address(game, builder, {address_of(temporary)}, {result.f0});
    } else {
        call_address(game, builder, {address_of(temporary), result.v0});
    }
    if (destination != address_of(temporary)) gt_core_holder_reset(game, destination, temporary);
    gt_core_holder_destroy(game, &temporary);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// 0x08A8B678: v0 < 1 (unsigned).
// 0x08A8B718: 0 < v0 (unsigned).
// 0x08A8B7B8: 0 < v0 (signed).
GT_FUNCTION(0x08A8B7B8u, pair_predicate_greater_than_zero_signed, Word, (Game &game, Ptr<Object_08A8B7B8> self, u32 destination, u32, Ptr<Object_08A8B7B8_3> arguments)) {
    return predicate_pair_compare(game, self, destination, arguments, text_08CB1BE8, 0x08B71A90u, PairOrder::GreaterThanZeroSigned);
}

// Dispatches through the holder and builds the result (int or float).

GT_FUNCTION(0x08BFFC10u, build_and_dispatch_call, Word, (Game &game, u32 destination, u32 first_argument, u32 second_argument, u32 third_argument, u32 holder)) {
    return dispatch_builder(game, destination, first_argument, second_argument, third_argument, holder, 0x089BEE4Cu, 0x08A85B1Cu, false);
}

GT_FUNCTION(0x08C0B060u, build_float_result, Word, (Game &game, u32 destination, u32 first_argument, u32 second_argument, u32 third_argument, u32 holder)) {
    return dispatch_builder(game, destination, first_argument, second_argument, third_argument, holder, 0x089EE140u, 0x08A87EECu, true);
}

GT_FUNCTION(0x08C0B204u, build_int_result_2, Word, (Game &game, u32 destination, u32 first_argument, u32 second_argument, u32 third_argument, u32 holder)) {
    return dispatch_builder(game, destination, first_argument, second_argument, third_argument, holder, 0x089EE140u, 0x08A85B1Cu, false);
}

GT_FUNCTION(0x08C1B07Cu, build_mtime_day_dow_value, Word, (Game &game, u32 destination, u32 first_argument, u32 second_argument, u32 third_argument, u32 holder)) {
    return dispatch_builder(game, destination, first_argument, second_argument, third_argument, holder, 0x08A33604u, 0x08A85B1Cu, false);
}

} // namespace gt::game
