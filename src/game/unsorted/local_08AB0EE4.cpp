// Functions that share the helpers of this file.
#include "gt/types/08AB.hpp"
#include "gt/functions/08A5.hpp"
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
    ShiftLeft,
    ShiftRightArithmetic,
    ValueBelowField,
    FieldBelowValue,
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
    case Binary::ShiftLeft: return field << (value & 31u);
    case Binary::ShiftRightArithmetic: return static_cast<u32>(static_cast<s32>(field) >> (value & 31u));
    case Binary::ValueBelowField: return value < field ? 1u : 0u;
    case Binary::FieldBelowValue: return field < value ? 1u : 0u;
    case Binary::FieldSignedBelowValue:
        return static_cast<s32>(field) < static_cast<s32>(value) ? 1u : 0u;
    }
    return 0u;
}

} // namespace

GT_FUNCTION(0x08AB0EE4u, shift_left_unsigned_halfword, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08AB0EE4_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB0EE4_box> box = object->f0;
    const u32 field = operand_at(game, self + 0x14u, Operand::UnsignedHalf);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_integer_object(game, address_of(local_0), apply_binary(Binary::ShiftLeft, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB21DCu, is_byte_field_below_value, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08AB21DC_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB21DC_box> box = object->box;
    const u32 field = operand_at(game, self + 0x14u, Operand::UnsignedByte);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f44, {box}).v0;
    adhoc_new_bool_object(game, address_of(local_0), apply_binary(Binary::FieldBelowValue, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB2610u, bitwise_xor_byte_value, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08AB2610_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB2610_box> box = object->f0;
    const u32 field = operand_at(game, self + 0x14u, Operand::UnsignedByte);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    adhoc_new_integer_object(game, address_of(local_0), apply_binary(Binary::Xor, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
