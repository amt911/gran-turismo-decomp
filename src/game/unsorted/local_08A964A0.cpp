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

u32 signed_quotient(s32 dividend, s32 divisor) {
    if (divisor == 0) return dividend >= 0 ? 0xFFFFFFFFu : 1u;
    if (dividend == static_cast<s32>(0x80000000u) && divisor == -1) return 0x80000000u;
    return static_cast<u32>(dividend / divisor);
}

u32 signed_remainder(s32 dividend, s32 divisor) {
    if (divisor == 0) return static_cast<u32>(dividend);
    if (dividend == static_cast<s32>(0x80000000u) && divisor == -1) return 0u;
    return static_cast<u32>(dividend % divisor);
}

u32 unsigned_quotient(u32 dividend, u32 divisor) {
    if (divisor == 0u) return 0xFFFFFFFFu;
    return dividend / divisor;
}

u32 unsigned_remainder(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    return dividend % divisor;
}

enum class Field { Word, SignedHalf, UnsignedHalf, SignedByte, UnsignedByte };

u32 field_at(Runtime &rt, u32 address, Field kind) {
    switch (kind) {
    case Field::Word: return word(rt, address);
    case Field::SignedHalf: return static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(rt, address))));
    case Field::UnsignedHalf: return u16_at(rt, address);
    case Field::SignedByte: return static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(rt, address))));
    case Field::UnsignedByte: return u8_at(rt, address);
    }
    return 0u;
}

u32 divide_through(Game &game, u32 self, u32 out, u32 arguments, u32 vtable_offset, u32 guard_text, Field kind, bool is_signed, bool quotient, u32 builder) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 holder = word(game, arguments);
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, vtable_offset, {holder});
    holder = word(game, arguments);
    const u32 dividend = field_at(game, self + 0x14u, kind);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 divisor = call_virtual(game, holder, vtable_offset, {holder}).v0;
    u32 value;
    if (quotient) {
        value = is_signed ? signed_quotient(static_cast<s32>(dividend), static_cast<s32>(divisor))
                          : unsigned_quotient(dividend, divisor);
    } else {
        value = is_signed ? signed_remainder(static_cast<s32>(dividend), static_cast<s32>(divisor))
                          : unsigned_remainder(dividend, divisor);
    }
    call_address(game, builder, {address_of(local_0), value});
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08A964A0u, divide_by_argument, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return divide_through(game, self, out, arguments, 0x34u, text_08CB21E8, Field::SignedByte, true, true, 0x08A85B1Cu);
}

GT_FUNCTION(0x08AB06CCu, modulo_value_2, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return divide_through(game, self, out, arguments, 0x48u, text_08CB3A78, Field::UnsignedHalf, false, false, 0x08A85B1Cu);
}

} // namespace gt::game
