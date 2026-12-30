// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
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

} // namespace

// 0x08A8B678: v0 < 1 (unsigned).
// 0x08A8B718: 0 < v0 (unsigned).
// 0x08A8B7B8: 0 < v0 (signed).
// 0x08A8B8FC: v0 < 0.
GT_FUNCTION(0x08A8B8FCu, pair_predicate_negative_signed, Word, (Game &game, Ptr<Object_08A8B8FC> self, u32 destination, u32, Ptr<Object_08A8B8FC_3> arguments)) {
    return predicate_pair_compare(game, self, destination, arguments, text_08CB1BE8, 0x08B71BD0u, PairOrder::Negative);
}

} // namespace gt::game
