// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The boxed operators: reads a field of `self` (+0x14), asks the boxed object for its value through `slot` of its table, boxes
// apply(field, value) in a local holder, gives it to `holder` (unless that is the local one) and destroys the local holder.
template <typename Apply>
u32 boxed_operator(Game &game, u32 self, u32 holder, u32 box_pointer, bool halfword, u32 slot, Apply apply,
                   void (*emit)(Game &, u32, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 box = word(game, box_pointer);
    const u32 field = halfword ? u16_at(game, self + 0x14u) : u8_at(game, self + 0x14u);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, box, slot, {box}).v0;
    emit(game, address_of(local_0), apply(field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Gives `holder` a new bool object: whether the value is below the unsigned halfword field of the boxed object at `box_pointer`.
GT_FUNCTION(0x08AB092Cu, is_unsigned_halfword_above_value, Word, (Game &game, u32 self, u32 holder, u32, u32 box_pointer)) {
    const auto apply = [](u32 field, u32 value) { return value < field ? 1u : 0u; };
    return boxed_operator(game, self, holder, box_pointer, true, 0x48u, apply, adhoc_new_bool_object);
}

// Gives `holder` a new integer object: unsigned halfword field OR value of the boxed object at `box_pointer`.
GT_FUNCTION(0x08AB0DE4u, bitwise_or_unsigned_halfword, Word, (Game &game, u32 self, u32 holder, u32, u32 box_pointer)) {
    const auto apply = [](u32 field, u32 value) { return field | value; };
    return boxed_operator(game, self, holder, box_pointer, true, 0x4Cu, apply, adhoc_new_integer_object);
}

// Gives `holder` a new integer object: unsigned halfword field XOR value of the boxed object at `box_pointer`.
GT_FUNCTION(0x08AB0E64u, bitwise_xor_unsigned_halfword, Word, (Game &game, u32 self, u32 holder, u32, u32 box_pointer)) {
    const auto apply = [](u32 field, u32 value) { return field ^ value; };
    return boxed_operator(game, self, holder, box_pointer, true, 0x4Cu, apply, adhoc_new_integer_object);
}

// Gives `holder` a new integer object: unsigned byte field minus value of the boxed object at `box_pointer`.
GT_FUNCTION(0x08AB1C8Cu, subtract_boxed_from_byte_field, Word, (Game &game, u32 self, u32 holder, u32, u32 box_pointer)) {
    const auto apply = [](u32 field, u32 value) { return field - value; };
    return boxed_operator(game, self, holder, box_pointer, false, 0x44u, apply, adhoc_new_integer_object);
}

// Gives `holder` a new bool object: whether the value is below the unsigned byte field of the boxed object at `box_pointer`.
GT_FUNCTION(0x08AB20D8u, is_byte_field_above_boxed, Word, (Game &game, u32 self, u32 holder, u32, u32 box_pointer)) {
    const auto apply = [](u32 field, u32 value) { return value < field ? 1u : 0u; };
    return boxed_operator(game, self, holder, box_pointer, false, 0x44u, apply, adhoc_new_bool_object);
}

// Gives `holder` a new integer object: unsigned byte field OR value of the boxed object at `box_pointer`.
GT_FUNCTION(0x08AB2590u, bitwise_or_byte_value, Word, (Game &game, u32 self, u32 holder, u32, u32 box_pointer)) {
    const auto apply = [](u32 field, u32 value) { return field | value; };
    return boxed_operator(game, self, holder, box_pointer, false, 0x4Cu, apply, adhoc_new_integer_object);
}

// Gives `holder` a new integer object: unsigned byte field shifted left by the value of the boxed object at `box_pointer`.
GT_FUNCTION(0x08AB2690u, shift_left_byte_value, Word, (Game &game, u32 self, u32 holder, u32, u32 box_pointer)) {
    const auto apply = [](u32 field, u32 value) { return field << (value & 31u); };
    return boxed_operator(game, self, holder, box_pointer, false, 0x4Cu, apply, adhoc_new_integer_object);
}

} // namespace gt::game
