// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments, float value) {
    u32 answer = 0u;
    answer = call_address(game, target, arguments, {value}).v0;
    return answer;
}

enum class Reported { Word, UnsignedHalf, UnsignedByte, Object, Address, Float };

// The reporting shape every function of the family has: a 0x20-byte frame, a constructor on a temporary (`object_below`
// false: it builds at sp+4 and the report builds at sp — true: the constructor builds at sp and the report at sp+4),
// the object read back from that slot, one build call with the value, then 0x08A5BAD8 for the caller's holder a0
// (unless the holder *is* the temporary: `beq a0, sp+4`) and 0x08A5B9EC on both temporaries, the first-built one last.
u32 report_value(Game &game, u32 holder, u32 source, u32 constructor, u32 error_text, u32 report, Reported reported, u32 offset, bool object_below) {
    GT_FRAME(0x20u);
    const u32 object_slot = frame.at(object_below ? 0u : 4u);
    const u32 value_slot = frame.at(object_below ? 4u : 0u);
    call_address(game, constructor, {object_slot, source});
    const u32 object = word(game, object_slot);
    if (object == 0u) gt_core_null_object_check(game);
    switch (reported) {
    case Reported::Word: call_address(game, report, {value_slot, word(game, object + offset)}).v0; break;
    case Reported::UnsignedHalf: call_address(game, report, {value_slot, u16_at(game, object + offset)}).v0; break;
    case Reported::UnsignedByte: call_address(game, report, {value_slot, u8_at(game, object + offset)}).v0; break;
    case Reported::Object: call_address(game, report, {value_slot, object}).v0; break;
    case Reported::Address: call_address(game, report, {value_slot, object + offset}).v0; break;
    case Reported::Float: own_call_float(game, report, {value_slot}, float_at(game, object + offset)); break;
    }
    if (holder != value_slot) gt_core_holder_reset(game, holder, word(game, value_slot));
    gt_core_holder_destroy(game, value_slot);
    return gt_core_holder_destroy(game, object_slot);
}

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

u32 operand_at(Runtime &rt, u32 address, Operand operand) {
    switch (operand) {
    case Operand::Word: return word(rt, address);
    case Operand::SignedHalf:
        return static_cast<u32>(s16_at(rt, address));
    case Operand::SignedByte:
        return static_cast<u32>(s8_at(rt, address));
    case Operand::UnsignedHalf: return u16_at(rt, address);
    case Operand::UnsignedByte: return u8_at(rt, address);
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

GT_FUNCTION(0x08A3FC30u, mGamePort_port_name, Word, (Game &game, u32 holder, u32 source)) {
    return report_value(game, holder, source, 0x08A3F76Cu, text_08CADA50, 0x08A6D2D4u, Reported::Address, 0x108u, false);
}

GT_FUNCTION(0x08A417A4u, mDomNode_elems, Word, (Game &game, u32 holder, u32 source)) {
    return report_value(game, holder, source, 0x08A40E90u, text_08CADBFC, 0x08A416BCu, Reported::Object, 0u, true);
}

GT_FUNCTION(0x08A6071Cu, bitwise_xor_word_field_with_boxed, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08A6071C_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A6071C_box> box = object->box;
    const u32 field = operand_at(game, self + 0x14u, Operand::Word);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f4C, {box}).v0;
    hUInt_new_object_for_2(game, &local_0, apply_binary(Binary::Xor, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A73B50u, is_signed_half_below_boxed, Word, (Game &game, u32 self, u32 holder, u32, Ptr<Object_08A73B50_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A73B50_box> box = object->boxed_value;
    const u32 field = operand_at(game, self + 0x14u, Operand::SignedHalf);
    if (box == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, box->method_table->f38, {box}).v0;
    adhoc_new_bool_object(game, address_of(local_0), apply_binary(Binary::FieldSignedBelowValue, field, value));
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
