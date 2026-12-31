// Structured rewrites of functions from 08ABCBEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABCBEC {

using namespace gt::game::structured;

} // namespace st_08ABCBEC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ABCBEC;

// Tail-calls the virtual +0x24 of *holder with (object, holder, low byte of flag) when both holder and *holder are set.
GT_FUNCTION(0x08ABCBECu, forward_flag_to_object, Void, (Game &game, Ptr<Object_08ABCBEC> holder, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    if (holder == 0u) return;
    const Ptr<Object_08ABCBEC_object> object = holder->f0;
    if (object == 0u) return;
    const Ptr<Object_08ABCBEC_table> table = object->method_table;
    const u32 method = table->method;
    call_address(game, method, {object, holder, flag});
}

// Tail-calls the virtual +0x40 of the global object at 0x08CFFAAC with the low byte of the argument.
GT_FUNCTION(0x08ABCE94u, forward_byte_to_global_object, Word, (Game &game, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    const Ptr<Object_08ABCE94_object> object = g_global_manager;
    const Ptr<Object_08ABCE94_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->f40, {object, value}).v0;
}

// Tail-calls the virtual +0x28 of the object (a0).
GT_FUNCTION(0x08ABCFA8u, func_08ABCFA8, Word, (Game &game, Ptr<Object_08ABCFA8> object)) {
    const Ptr<Object_08ABCFA8_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object}).v0;
}

// Passes on to 0x08ABE53C with the first argument (a0) sign-extended to 64 bits; a1 and a2 move up one place.
GT_FUNCTION(0x08ABE38Cu, func_08ABE38C, Word, (Game &game, u32 value, Ptr<u8> second, u32 third)) {
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    return format_money_string(game, value, sign, second, third);
}

// format_decimal_number for a 32-bit number: sign-extends a0 to 64 bits and moves the other four arguments up one place.
GT_FUNCTION(0x08ABE514u, format_decimal_number_32, Void, (Game &game, u32 value, u32 group, u32 decimals, u32 buffer, u32 size)) {
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    format_decimal_number(game, value, sign, group, decimals, buffer, size);
}

// Passes on to 0x08ABE53C with the first argument (a0) sign-extended to 64 bits; a1 and a2 move up one place.
GT_FUNCTION(0x08ABE760u, func_08ABE760, Void, (Game &game, u32 value, Ptr<u8> second, u32 third)) {
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    format_money_string(game, value, sign, second, third);
}

// Tail-calls the virtual +8 of the member object at +0x58, if there is one.
GT_FUNCTION(0x08ABFA18u, call_member_virtual_2, Word, (Game &game, Ptr<Object_08ABFA18> self)) {
    const Ptr<Object_08ABFA18_result> object = self->f58;
    if (object == 0u) return object;
    const Ptr<Object_08ABFA18_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object}).v0;
}

// Tail-calls the virtual +0xC of the member object at +0x58, if there is one.
GT_FUNCTION(0x08ABFA3Cu, invoke_member_virtual, Word, (Game &game, Ptr<Object_08ABFA3C> self)) {
    const Ptr<Object_08ABFA3C_result> object = self->f58;
    if (object == 0u) return object;
    const Ptr<Object_08ABFA3C_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object}).v0;
}

// Calls the virtuals +0x48 and +0x44 of the object (a0), then ends in its virtual +0x28 with the float argument (f12).
GT_FUNCTION(0x08ABFA60u, call_virtuals_with_float, Void, (Game &game, Ptr<Object_08ABFA60> object, float value)) {
    u32 method = 0u;
    {
        GT_FRAME(0x20u);
        call_virtual(game, object, 0x48u, {object});
        call_virtual(game, object, 0x44u, {object});
        method = object->method_table->f28;
    }
    call_address(game, method, {object}, {value});
}

// Tail-calls the virtual +0xC of the object (a0).
GT_FUNCTION(0x08ABFBD8u, func_08ABFBD8, Word, (Game &game, Ptr<Object_08ABFBD8> object)) {
    const Ptr<Object_08ABFBD8_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object}).v0;
}

} // namespace gt::game

