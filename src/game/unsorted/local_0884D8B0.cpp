// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B7.hpp"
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
    NonNegative,             // slti v0, v0, 0; xori a1, v0, 1
    Negative,                // slti a1, v0, 0
    LessThanOneSigned,       // slti a1, v0, 1
};

// arguments's object method at +0x58 returns a 64-bit value; `compare` combines it with a0's +0x18/+0x1c
// pair and returns another 64-bit value whose low word the order test turns into the bool.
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
    case PairOrder::NonNegative: flag = signed_value < 0 ? 0u : 1u; break;
    case PairOrder::Negative: flag = signed_value < 0 ? 1u : 0u; break;
    case PairOrder::LessThanOneSigned: flag = signed_value < 1 ? 1u : 0u; break;
    }
    adhoc_new_bool_object(game, frame.at(0), flag);
    {
        u32 temporary = frame.at(0);
        if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

} // namespace

// 0x0884D8B0 (count = flag, a3 = holder): with the flag positive, build a handle at sp, unwrap it
// through 0x0884D3D8, then call the holder object's +0x3C virtual and pass both results to
// 0x088970A0.
GT_FUNCTION(0x0884D8B0u, MCarDriverParameter_setRTAUnadjustable, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0884D8B0_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    mCarDriverParameter_holder_from(game, &local_0, source);
    const u32 handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088970A0> inner = func_0884D3D8(game, handle);
    gt_core_holder_destroy(game, &local_0);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult value = call_virtual(game, object, 0x3Cu, {object});
    CarDriverParameter_set_rta_unadjustable(game, inner, value.v0);
}

// 0x08A83824 (a0 = comparison, a1 = result, holder = holder): 64-bit equality of a0+0x18/+0x1c with the
// holder object's vtable method at +0x40.
GT_FUNCTION(0x08A83824u, equal_pair_holder, Word, (Game &game, Ptr<Object_08A83824> self, u32 destination, u32, Ptr<Object_08A83824_3> holder)) {
    GT_FRAME(0x30u);
    const u32 object = holder->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult method = call_virtual(game, object, 0x40u, {object});
    const bool match = method.v0 == low && method.v1 == high;
    adhoc_new_bool_object(game, frame.at(0), (true ? match : !match) ? 1u : 0u);
    {
        u32 temporary = frame.at(0);
        if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// 0x08A838C0: the same pair, inequality.
GT_FUNCTION(0x08A838C0u, not_equal_pair_holder, Word, (Game &game, Ptr<Object_08A838C0> self, u32 destination, u32, Ptr<Object_08A838C0_3> holder)) {
    GT_FRAME(0x30u);
    const u32 object = holder->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult method = call_virtual(game, object, 0x40u, {object});
    const bool match = method.v0 == low && method.v1 == high;
    adhoc_new_bool_object(game, frame.at(0), (false ? match : !match) ? 1u : 0u);
    {
        u32 temporary = frame.at(0);
        if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// 0x08A8B224..0x08A8B5D4: the pair through a comparison that returns a 64-bit value built by
// 0x08A8B098.
GT_FUNCTION(0x08A8B224u, add_virtual_double_to_self, Word, (Game &game, Ptr<Object_08A8B224> self, u32 destination, u32, Ptr<Object_08A8B224_3> holder)) {
    GT_FRAME(0x30u);
    const u32 object = holder->f0;
    const u32 low = self->f18;
    const u32 high = self->high;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult method = own_call_virtual(game, object, 0x58u, {object});
    const u64 compared = double_add(game, low, high, method.v0, method.v1);
    construct_double_holder_in_place(game, frame.at(0), 0u, static_cast<u32>(compared), static_cast<u32>(compared >> 32));
    {
        u32 temporary = frame.at(0);
        if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// 0x08A9661C: a signed byte at a0+0x14 scaled by the object's +0x34 method.
// 0x08AB0788: an unsigned half at a0+0x14 scaled by the object's +0x48 method.
// 0x08A8B678: v0 < 1.
// 0x08A8B718: 0 < v0 (unsigned).
// 0x08A8B7B8: 0 < v0 (signed).
// 0x08A8B858: v0 >= 0.
// 0x08A8B8FC: v0 < 0.
// 0x08A8B99C: v0 < 1 (signed).
GT_FUNCTION(0x08A8B99Cu, pair_predicate_less_than_one_signed, Word, (Game &game, Ptr<Object_08A8B99C> self, u32 destination, u32, Ptr<Object_08A8B99C_3> arguments)) {
    return predicate_pair_compare(game, self, destination, arguments, text_08CB1BE8, 0x08B71C58u, PairOrder::LessThanOneSigned);
}

} // namespace gt::game
