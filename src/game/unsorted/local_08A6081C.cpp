// Functions that share the helpers of this file.
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Takes the number of the object boxed at *argument, combines it with a member of self, boxes the result through `report`
// into a temporary holder and hands it over to `holder`.
u32 boxed_binary(Game &game, u32 holder, u32 field, u32 argument, u32 slot, u32 (*combine)(u32 field, u32 value),
                 void (*report)(Game &game, u32 out, u32 result)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 box = word(game, argument);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, box, slot, {box}).v0;
    report(game, address_of(local_0), combine(field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

u32 shift_right(u32 field, u32 value) { return field >> (value & 31u); }
u32 shift_right_arithmetic(u32 field, u32 value) { return static_cast<u32>(static_cast<s32>(field) >> (value & 31u)); }
u32 subtract(u32 field, u32 value) { return field - value; }
u32 value_signed_below(u32 field, u32 value) { return static_cast<s32>(value) < static_cast<s32>(field) ? 1u : 0u; }

} // namespace

// Operator: the word member at +0x14 of self shifted right by the boxed argument, as an integer object in `holder`.
GT_FUNCTION(0x08A6081Cu, shift_right_word_field_by_boxed, Word, (Game &game, Ptr<Object_08A6081C> self, u32 holder, u32, u32 argument)) {
    return boxed_binary(game, holder, self->f14, argument, 0x4Cu, shift_right, with_words<hUInt_new_object_for_2>);
}

// Operator: the signed half member at +0x14 of self minus the boxed argument, as an integer object in `holder`.
GT_FUNCTION(0x08A73628u, subtract_boxed_from_signed_half, Word, (Game &game, Ptr<Object_08A73628> self, u32 holder, u32, u32 argument)) {
    const u32 field = static_cast<u32>(self->f14);
    return boxed_binary(game, holder, field, argument, 0x38u, subtract, adhoc_new_integer_object);
}

// Operator: whether the boxed argument is below the signed half member at +0x14 of self (signed), as a bool object in `holder`.
GT_FUNCTION(0x08A73A4Cu, is_boxed_below_signed_half, Word, (Game &game, Ptr<Object_08A73A4C> self, u32 holder, u32, u32 argument)) {
    const u32 field = static_cast<u32>(self->f14);
    return boxed_binary(game, holder, field, argument, 0x38u, value_signed_below, adhoc_new_bool_object);
}

// Operator: the signed half member at +0x14 of self shifted right (arithmetic) by the boxed argument, as an integer object.
GT_FUNCTION(0x08A74084u, arithmetic_shift_right_signed_half, Word, (Game &game, Ptr<Object_08A74084> self, u32 holder, u32, u32 argument)) {
    const u32 field = static_cast<u32>(self->f14);
    return boxed_binary(game, holder, field, argument, 0x4Cu, shift_right_arithmetic, adhoc_new_integer_object);
}

// Operator: whether the boxed argument is below the signed byte member at +0x14 of self (signed), as a bool object in `holder`.
GT_FUNCTION(0x08A967C0u, is_greater_than_argument, Word, (Game &game, Ptr<Object_08A967C0> self, u32 holder, u32, u32 argument)) {
    const u32 field = static_cast<u32>(self->f14);
    return boxed_binary(game, holder, field, argument, 0x34u, value_signed_below, adhoc_new_bool_object);
}

// Operator: the signed byte member at +0x14 of self shifted right (arithmetic) by the boxed argument, as an integer object.
GT_FUNCTION(0x08A96DF8u, shift_right_signed_byte_boxed, Word, (Game &game, Ptr<Object_08A96DF8> self, u32 holder, u32, u32 argument)) {
    const u32 field = static_cast<u32>(self->f14);
    return boxed_binary(game, holder, field, argument, 0x4Cu, shift_right_arithmetic, adhoc_new_integer_object);
}

} // namespace gt::game
