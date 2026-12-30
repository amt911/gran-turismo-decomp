// Functions that share the helpers of this file.
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08BE.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BE.hpp"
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

struct Dispatch {
    u32 function;   // the address the tail call / indirect call goes to
    u32 pointer;    // the adjusted pointer (the tail call's first argument)
    u32 v0;         // what the original holds in v0 when the second call starts
    u32 v1;         // and in v1
};

Dispatch second_dispatch(Runtime &rt, u32 invoker, u32 pointer) {
    const u32 tag = word(rt, invoker + 0x28u);
    const u32 half = static_cast<u32>(static_cast<s32>(tag) >> 1);
    const u32 at = pointer + half;
    if ((tag & 1u) == 0u) return {word(rt, invoker + 0x24u), at, 0u, half};
    const u32 base = word(rt, invoker + 0x24u);
    const u32 sum = word(rt, at) + base;
    return {word(rt, sum), at, sum, base};
}

u32 first_dispatch(Game &game, u32 invoker, u32 index) {
    const u32 tag = word(game, invoker + 0x18u);
    const u32 base = word(game, invoker + 0x14u);
    const u32 at = index + static_cast<u32>(static_cast<s32>(tag) >> 1);
    if ((tag & 1u) == 0u) {
        return call_pointer(game, base, {at}).v0;
    }
    const u32 table = word(game, at);
    return call_pointer(game, word(game, table + base), {at}).v0;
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

// -------------------------------------------------------------------------------------------------------------------------
// 0x08ACBDF0 / 0x08ACBEB0 (a1 = the request text, a2 = 0): take a global lock (0x08D69170), build a stack request with its mode,
// chain it through 0x08ACBC78, release. Returns 0 when the lock or the chain refuses, else 0x08ACBC78's answer.
u32 copy_pair(Game &game, u32 self, u32 text, u32 mode) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08ACB788_1, descriptor, 0xCu);
    const u32 held = func_08B31990(game);
    if (held == 0u) {
        if (Class_08CDA730_switch_network_mode(game, &g_network_manager, 2u) == 0u) {
            return 0u;
        }
    }
    if (initialize_record_from_global_table(game, self, pointer_cast<Object_08ACB910_1>(&descriptor)) == 0u) {
        return 0u;
    }
    descriptor.requests[3].f0 = mode;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    if (text != 0u) libc_strncpy(game, frame.at(0u), text, 8u);
    descriptor.requests[3].f4 = frame.at(0u);
    return start_with_record_if_idle(game, self, &descriptor);
}

} // namespace

GT_FUNCTION(0x08AB060Cu, divide_value_2, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return divide_through(game, self, out, arguments, 0x48u, text_08CB3A78, Field::UnsignedHalf, false, true, 0x08A85B1Cu);
}

GT_FUNCTION(0x08AB1D90u, divide_value_3, Word, (Game &game, u32 self, u32 out, u32, u32 arguments)) {
    return divide_through(game, self, out, arguments, 0x44u, text_08CB3AF0, Field::UnsignedByte, false, true, 0x08A85B1Cu);
}

GT_FUNCTION(0x08ACBDF0u, create_adhoc, Word, (Game &game, Ptr<Object_08ACB910> self, Ptr<u8> text)) {
    return copy_pair(game, self, text, 4u);
}

GT_FUNCTION(0x08ACBEB0u, connect_adhoc, Word, (Game &game, Ptr<Object_08ACB910> self, Ptr<u8> text)) {
    return copy_pair(game, self, text, 2u);
}

GT_FUNCTION(0x08BEBBF8u, Class_08CCDB28_set_bound_float_pair, Word, (Game &game, Ptr<Object_08BEBBF8> invoker, Ptr<Object_08BEBBF8_1> object, Ptr<Object_08974C20_3> value_argument)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089761DC, local_0, 0u);
    const u32 result = first_dispatch(game, invoker, object->f0);
    const Dispatch target = second_dispatch(game, invoker, result);
    read_float_pair(game, &local_0, value_argument);
    return call_address(game, target.function, {target.pointer, address_of(local_0)}).v0;
}

} // namespace gt::game
