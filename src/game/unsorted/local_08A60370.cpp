// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class FieldKind { SignedByte, UnsignedByte, SignedHalf, UnsignedHalf, Word };

enum class CompareOp { Equal, NotEqual, FieldAtLeast, ResultAtLeast, FieldAtLeastUnsigned, ResultAtLeastUnsigned, Product };

u32 load_field(Runtime &rt, u32 address, FieldKind kind) {
    switch (kind) {
    case FieldKind::SignedByte: return static_cast<u32>(s8_at(rt, address));
    case FieldKind::UnsignedByte: return u8_at(rt, address);
    case FieldKind::SignedHalf: return static_cast<u32>(s16_at(rt, address));
    case FieldKind::UnsignedHalf: return u16_at(rt, address);
    case FieldKind::Word: return word(rt, address);
    }
    return 0u;
}

// The Adhoc comparison family. `self + 0x14` holds the left operand; arguments is a holder whose word 0 is the right
// operand's object, called through vtable `slot`. `emit` is new_bool_object (0x08A97A6C), new_integer_object
// (0x08A85B1C) or new_day_object (0x08A5FA8C); the caller's holder (a1) is reset from the stack holder, which is
// then destroyed. v0 ends as the destroy's result.
u32 compare_field(Game &game, u32 self, u32 out, u32 arguments, u32 slot, FieldKind kind, CompareOp op, u32 message, u32 emit) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, arguments);
    const u32 field = load_field(game, self + 0x14u, kind);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 result = call_pointer(game, word(game, table + slot), {object}).v0;
    u32 argument_value = 0u;
    switch (op) {
    case CompareOp::Equal: argument_value = (field ^ result) == 0u ? 1u : 0u; break;
    case CompareOp::NotEqual: argument_value = (field ^ result) != 0u ? 1u : 0u; break;
    case CompareOp::FieldAtLeast: argument_value = static_cast<s32>(field) >= static_cast<s32>(result) ? 1u : 0u; break;
    case CompareOp::ResultAtLeast: argument_value = static_cast<s32>(result) >= static_cast<s32>(field) ? 1u : 0u; break;
    case CompareOp::FieldAtLeastUnsigned: argument_value = field >= result ? 1u : 0u; break;
    case CompareOp::ResultAtLeastUnsigned: argument_value = result >= field ? 1u : 0u; break;
    case CompareOp::Product: argument_value = static_cast<u32>(static_cast<s32>(field) * static_cast<s32>(result)); break;
    }
    call_address(game, emit, {address_of(local_0), argument_value});
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// The field at this + 0x14 is a word multiplied by the virtual's answer (mult / mflo: signed), emitted as a day.
GT_FUNCTION(0x08A60370u, compare_result_at_least_unsigned, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x4Cu, FieldKind::Word, CompareOp::ResultAtLeastUnsigned, text_08CB00F8, 0x08A97A6Cu);
}

GT_FUNCTION(0x08A73944u, compare_signed_half_equal, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x38u, FieldKind::SignedHalf, CompareOp::Equal, text_08CB0BA8, 0x08A97A6Cu);
}

GT_FUNCTION(0x08A73ACCu, compare_signed_half_at_least, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x38u, FieldKind::SignedHalf, CompareOp::FieldAtLeast, text_08CB0BA8, 0x08A97A6Cu);
}

GT_FUNCTION(0x08A9641Cu, multiply_by_argument, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x34u, FieldKind::SignedByte, CompareOp::Product, text_08CB21E8, 0x08A85B1Cu);
}

GT_FUNCTION(0x08A97ED0u, compare_not_equal_3, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x30u, FieldKind::UnsignedByte, CompareOp::NotEqual, text_08CB2298, 0x08A97A6Cu);
}

GT_FUNCTION(0x08AB09ACu, compare_unsigned_halfword_field_at_least, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x48u, FieldKind::UnsignedHalf, CompareOp::FieldAtLeastUnsigned, text_08CB3A78, 0x08A97A6Cu);
}

GT_FUNCTION(0x08AB0AB0u, compare_unsigned_halfword_result_at_least, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x48u, FieldKind::UnsignedHalf, CompareOp::ResultAtLeastUnsigned, text_08CB3A78, 0x08A97A6Cu);
}

GT_FUNCTION(0x08AB2054u, not_equal_unsigned_byte_field, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x44u, FieldKind::UnsignedByte, CompareOp::NotEqual, text_08CB3AF0, 0x08A97A6Cu);
}

} // namespace gt::game
