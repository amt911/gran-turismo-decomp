// Functions that share the helpers of this file.
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Operand { Word, SignedHalf, SignedByte, UnsignedHalf, UnsignedByte };

enum class Binary {
    Add,
    Subtract,
    Xor,
    And,
    Or,
    ShiftLeft,
    ShiftRight,
    ShiftRightArithmetic,
    ValueBelowField,
    FieldBelowValue,
    ValueSignedBelowField,
    FieldSignedBelowValue,
};

u32 operand_at(Game &game, u32 address, Operand operand) {
    switch (operand) {
    case Operand::Word: return word(game, address);
    case Operand::SignedHalf:
        return static_cast<u32>(s16_at(game, address));
    case Operand::SignedByte:
        return static_cast<u32>(s8_at(game, address));
    case Operand::UnsignedHalf: return u16_at(game, address);
    case Operand::UnsignedByte: return u8_at(game, address);
    }
    return 0u;
}

u32 apply_binary(Binary binary, u32 field, u32 value) {
    switch (binary) {
    case Binary::Add: return field + value;
    case Binary::Subtract: return field - value;
    case Binary::Xor: return field ^ value;
    case Binary::And: return field & value;
    case Binary::Or: return field | value;
    case Binary::ShiftLeft: return field << (value & 31u);
    case Binary::ShiftRight: return field >> (value & 31u);
    case Binary::ShiftRightArithmetic: return static_cast<u32>(static_cast<s32>(field) >> (value & 31u));
    case Binary::ValueBelowField: return value < field ? 1u : 0u;
    case Binary::FieldBelowValue: return field < value ? 1u : 0u;
    case Binary::ValueSignedBelowField:
        return static_cast<s32>(value) < static_cast<s32>(field) ? 1u : 0u;
    case Binary::FieldSignedBelowValue:
        return static_cast<s32>(field) < static_cast<s32>(value) ? 1u : 0u;
    }
    return 0u;
}

} // namespace

GT_FUNCTION(0x08A5FD68u, subtract_boxed_value_from_word_field, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08A5FD68_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5FD68_box> box = object->box;
    const u32 field = operand_at(game, self + 0x14u, Operand::Word);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->f0->f4C, {box}).v0;
    hUInt_new_object_for_2(game, &local_0, apply_binary(Binary::Subtract, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A602F0u, test_word_field_below_boxed_value, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08A602F0_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A602F0_box> box = object->box;
    const u32 field = operand_at(game, self + 0x14u, Operand::Word);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_bool_object(game, address_of(local_0), apply_binary(Binary::FieldBelowValue, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A73E84u, bitwise_and_signed_half, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08A73E84_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A73E84_box> box = object->boxed_value;
    const u32 field = operand_at(game, self + 0x14u, Operand::SignedHalf);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_integer_object(game, address_of(local_0), apply_binary(Binary::And, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A73F04u, bitwise_or_signed_half, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08A73F04_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A73F04_box> box = object->boxed_value;
    const u32 field = operand_at(game, self + 0x14u, Operand::SignedHalf);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_integer_object(game, address_of(local_0), apply_binary(Binary::Or, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A73F84u, bitwise_xor_signed_half, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08A73F84_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A73F84_box> box = object->boxed_value;
    const u32 field = operand_at(game, self + 0x14u, Operand::SignedHalf);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_integer_object(game, address_of(local_0), apply_binary(Binary::Xor, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB0A30u, is_unsigned_halfword_below_value, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08AB0A30_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB0A30_box> box = object->box;
    const u32 field = operand_at(game, self + 0x14u, Operand::UnsignedHalf);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f48, {box}).v0;
    adhoc_new_bool_object(game, address_of(local_0), apply_binary(Binary::FieldBelowValue, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB0F64u, shift_right_unsigned_halfword, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08AB0F64_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB0F64_box> box = object->f0;
    const u32 field = operand_at(game, self + 0x14u, Operand::UnsignedHalf);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_integer_object(game, address_of(local_0), apply_binary(Binary::ShiftRightArithmetic, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB2510u, bitwise_and_byte_value, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08AB2510_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB2510_box> box = object->box;
    const u32 field = operand_at(game, self + 0x14u, Operand::UnsignedByte);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_integer_object(game, address_of(local_0), apply_binary(Binary::And, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB2710u, shift_right_byte_value, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08AB2710_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB2710_box> box = object->box;
    const u32 field = operand_at(game, self + 0x14u, Operand::UnsignedByte);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_integer_object(game, address_of(local_0), apply_binary(Binary::ShiftRightArithmetic, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
