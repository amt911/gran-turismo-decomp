// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class FieldKind { Byte, UnsignedByte, Half, UnsignedHalf, Word };

enum class CompareOp { Equal, NotEqual, FieldAtLeast, ResultAtLeast, Product };

u32 load_field(Runtime &rt, u32 address, FieldKind kind) {
    switch (kind) {
    case FieldKind::Byte: return static_cast<u32>(s8_at(rt, address));
    case FieldKind::UnsignedByte: return u8_at(rt, address);
    case FieldKind::Half: return static_cast<u32>(s16_at(rt, address));
    case FieldKind::UnsignedHalf: return u16_at(rt, address);
    case FieldKind::Word: return word(rt, address);
    }
    return 0u;
}

// The Adhoc comparison family: `this + 0x14` holds the left operand (signed byte/half for lb/lh, unsigned for lbu/lhu, a word
// for lw); arguments is a holder whose word 0 is the right operand; its vtable slot is called with (object). The two are compared
// (xor ==/!= 0, `>=` in the field's own signedness, or multiplied), an Adhoc bool/int/day object is built into a stack holder,
// and the caller's holder (a1) is reset from it. `emit` is one of new_bool_object / new_integer_object / new_day_object.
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
    case CompareOp::FieldAtLeast:
        argument_value = (kind == FieldKind::Byte || kind == FieldKind::Half) ? (static_cast<s32>(field) >= static_cast<s32>(result) ? 1u : 0u)
                                         : (field >= result ? 1u : 0u);
        break;
    case CompareOp::ResultAtLeast:
        argument_value = (kind == FieldKind::Byte || kind == FieldKind::Half) ? (static_cast<s32>(result) >= static_cast<s32>(field) ? 1u : 0u)
                                         : (result >= field ? 1u : 0u);
        break;
    case CompareOp::Product: argument_value = static_cast<u32>(static_cast<s32>(field) * static_cast<s32>(result)); break;
    }
    call_address(game, emit, {address_of(local_0), argument_value});
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08A96840u, is_at_least_argument, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x34u, FieldKind::Byte, CompareOp::FieldAtLeast, text_08CB21E8, 0x08A97A6Cu);
}

GT_FUNCTION(0x08AB2158u, unsigned_byte_field_at_least, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return compare_field(game, self, out, arguments, 0x44u, FieldKind::UnsignedByte, CompareOp::FieldAtLeast, text_08CB3AF0, 0x08A97A6Cu);
}

} // namespace gt::game
