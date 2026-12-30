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

enum class Order {
    LessThanOneUnsigned,     // sltiu a1, v0, 1
    GreaterThanZeroUnsigned, // sltu a1, zero, v0
    GreaterThanZeroSigned,   // slt a1, zero, v0
    Negative,                // slti a1, v0, 0
};

// The 64-bit pair predicates: arguments's object method at +0x58 leaves v0/v1 (the asm leaves the vtable in
// v0 and the callee in a1 at the jalr), the comparison combines it with a0+0x18/+0x1C, and its low
// word turns into the bool built at sp.
u32 predicate_pair_compare(Game &game, u32 self, u32 destination, u32 arguments, u32 message, u32 compare, Order order) {
    GT_FRAME(0x30u);
    const u32 object = word(game, arguments);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x58u);
    low_word_before(game, table);    // v0 = the vtable at the jalr
      // a1 = the callee's address at the jalr
    const GuestResult method = call_address(game, target, {object, target});
    const u32 compared = call_address(game, compare, {low, high, method.v0, method.v1}).v0;
    u32 flag = 0u;
    switch (order) {
    case Order::LessThanOneUnsigned: flag = compared < 1u ? 1u : 0u; break;
    case Order::GreaterThanZeroUnsigned: flag = 0u < compared ? 1u : 0u; break;
    case Order::GreaterThanZeroSigned: flag = static_cast<s32>(compared) > 0 ? 1u : 0u; break;
    case Order::Negative: flag = static_cast<s32>(compared) < 0 ? 1u : 0u; break;
    }
    adhoc_new_bool_object(game, frame.at(0), flag);
    {
        u32 temporary = frame.at(0);
        if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

} // namespace

// The pair predicates through the comparison helpers at the given addresses.
GT_FUNCTION(0x08A8B678u, pair_predicate_less_than_one_unsigned, Word, (Game &game, Ptr<Object_08A8B678> self, u32 destination, u32, Ptr<Object_08A8B678_3> arguments)) {
    return predicate_pair_compare(game, self, destination, arguments, text_08CB1BE8, 0x08B71980u, Order::LessThanOneUnsigned);
}

} // namespace gt::game
