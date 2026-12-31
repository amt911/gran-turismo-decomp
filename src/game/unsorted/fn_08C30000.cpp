// Functions from 08C30000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// The same list destruction as 0x08BE9B60, with 0x18-byte nodes, recursing on itself (asm: jal 0x08C301B0).
GT_FUNCTION(0x08C301B0u, destroy_string_subtree, Void, (Game &game, Ptr<Object_08C301B0> owner, Ptr<Object_08C301B0_1> node)) {
    GT_FRAME(0x30u);
    if (node != 0u) {
        do {
            destroy_string_subtree(game, owner, node->subtree);
            const u32 data = node->f10;
            const Ptr<Object_08C301B0_1> next = node->next;
            const u32 representation = data - 0xCu;
            if (representation != &g_empty_string_sentinel) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
            free_memory(game, node);
            node = next;
        } while (node != 0u);
    }
}

GT_FUNCTION(0x08C30258u, Class_08CD48E0_destroy, Word, (Game &game, Ptr<Object_08A9E0F4> self)) {
    self->method_table = methods_08CD48E0;
    return func_08A9E848(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C30268u, Class_08CD48E0_destroy_and_free, Void, (Game &game, Ptr<Object_08A9E0F4> self)) {
    self->method_table = methods_08CD48E0;
    {
        GT_FRAME(0x10u);
        func_08A9E848(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Divides the signed word at a0 by a1 in steps of 4*a1, 2*a1 and a1 (signed compares, as the asm): the quotient
// (0-11) is returned in v0 and the remainder is stored back at a0.
GT_FUNCTION(0x08C303C4u, divide_small_quotient, Word, (Game &game, Ptr<Object_08C303C4> cell, u32 divisor)) {
    const u32 four = divisor << 2;
    const u32 two = divisor << 1;
    u32 remainder = cell->remainder;
    u32 quotient = 0u;
    if (static_cast<s32>(remainder) >= static_cast<s32>(four)) {
        remainder -= four;
        quotient = 4u;
        if (static_cast<s32>(remainder) >= static_cast<s32>(four)) {
            remainder -= four;
            quotient = 8u;
        }
    }
    if (static_cast<s32>(remainder) >= static_cast<s32>(two)) {
        remainder -= two;
        quotient += 2u;
    }
    if (static_cast<s32>(remainder) >= static_cast<s32>(divisor)) {
        remainder -= divisor;
        quotient += 1u;
    }
    cell->remainder = remainder;
    return quotient;
}

GT_FUNCTION(0x08C30428u, hNumeric_empty_text, Word, (Game &)) {
    return table_08C8FBD8;
}

GT_FUNCTION(0x08C30434u, hNumeric_object_size, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C3043Cu, hNumeric_get_class, Word, (Game &game, Ptr<hNumeric> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hNumeric_the_class(game);
    return value;
}

GT_FUNCTION(0x08C30458u, hRegexp_empty_text, Word, (Game &)) {
    return table_08C8FBD8;
}

GT_FUNCTION(0x08C30464u, hRegexp_object_size, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C3046Cu, hRegexp_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C30474u, hRegexp_get_class, Word, (Game &game, Ptr<hRegexp> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hRegexp_the_class(game);
    return value;
}

GT_FUNCTION(0x08C30490u, stBool_empty_text, Word, (Game &)) {
    return table_08C8FBD8;
}

GT_FUNCTION(0x08C3049Cu, stBool_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08C304A4u, stBool_value_size, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C304ACu, func_08C304AC, Word, (Game &game)) {
    return g_08CDF800;
}

GT_FUNCTION(0x08C304B8u, stBool_get_class, Word, (Game &game, Ptr<stBool> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return stBool_the_class(game);
    return value;
}

GT_FUNCTION(0x08C304D4u, stUByte_empty_text, Word, (Game &)) {
    return table_08C8FBD8;
}

GT_FUNCTION(0x08C304E0u, stUByte_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08C304E8u, stUByte_value_size, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C304F0u, func_08C304F0, Word, (Game &game)) {
    return g_08CDF7EC;
}

GT_FUNCTION(0x08C304FCu, stUByte_get_class, Word, (Game &game, Ptr<stUByte> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return stUByte_the_class(game);
    return value;
}

GT_FUNCTION(0x08C30518u, stUShort_empty_text, Word, (Game &)) {
    return table_08C8FBD8;
}

GT_FUNCTION(0x08C30524u, stUShort_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08C3052Cu, stUShort_value_size, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C30534u, func_08C30534, Word, (Game &game)) {
    return g_08CDF7E8;
}

GT_FUNCTION(0x08C30540u, stUShort_get_class, Word, (Game &game, Ptr<stUShort> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return stUShort_the_class(game);
    return value;
}

GT_FUNCTION(0x08C3055Cu, define_converted_value, Void, (Game &game, Ptr<Object_08808D54> out, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A7C5C8_1, local_8, 8u);
    (void)func_08A983E8(game, &local_0, y);
    (void)assign_converted_holder(game, address_of(local_4), address_of(local_0));
    (void)build_defined_value_pair(game, address_of(local_8), x, address_of(local_4));
    (void)call_method_with_resolved_value(game, out, &local_8);
    (void)gt_core_holder_destroy(game, &local_8.value_holder);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C305ECu, assign_converted_holder_3, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A6C358(game, address_of(local_0), source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C3062Cu, define_value_by_name_2, Void, (Game &game, Ptr<Object_08808D54> target, u32 text, u32 argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    GT_LOCAL(Object_08A7C5C8_1, local_C, 0xCu);
    (void)Symbol_from_text(game, &local_8, text);
    (void)func_08A6C358(game, address_of(local_0), argument);
    (void)assign_converted_holder_3(game, address_of(local_4), address_of(local_0));
    (void)build_defined_value_pair(game, address_of(local_C), address_of(local_8), address_of(local_4));
    (void)call_method_with_resolved_value(game, target, &local_C);
    (void)gt_core_holder_destroy(game, &local_C.value_holder);
    (void)gt_core_holder_destroy(game, &local_4);
    (void)gt_core_holder_destroy(game, &local_0);
    Symbol_release(game, &local_8.symbol);
}

GT_FUNCTION(0x08C3070Cu, stBool_destroy, Word, (Game &game, Ptr<stBool> self)) {
    self->method_table = methods_of_stType;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08C3071Cu, stBool_destroy_and_free, Void, (Game &game, Ptr<stBool> self)) {
    self->method_table = methods_of_stType;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C30758u, stUByte_destroy, Word, (Game &game, Ptr<stUByte> self)) {
    self->method_table = methods_of_stType;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08C30768u, stUByte_destroy_and_free, Void, (Game &game, Ptr<stUByte> self)) {
    self->method_table = methods_of_stType;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C307A4u, stUShort_destroy, Word, (Game &game, Ptr<stUShort> self)) {
    self->method_table = methods_of_stType;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08C307B4u, func_08C307B4, Word, (Game &)) {
    return data_08C8FC1C;
}

GT_FUNCTION(0x08C307C0u, func_08C307C0, Word, (Game &)) {
    return 24u;
}

// func_08BE4C90 with other constants:
GT_FUNCTION(0x08C307C8u, func_08C307C8, Word, (Game &game, Ptr<Object_08C307B4> self, u32 a1)) {
    const u32 method = self->method;
    return call_address(game, method, {a1, 0u, 0u}).v0;
}

GT_FUNCTION(0x08C307DCu, register_function_member_2, Void, (Game &game, Ptr<Object_08A8220C> target, u32 text, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    Symbol_from_text(game, &local_8, text);
    const Ptr<Object_08C307B4> object = allocate_memory(game, 24u, 4u);
    Class_08CD3990_construct(game, address_of(object->method_table), address_of(local_8));
    object->method_table = methods_08CD4FD0;
    object->method = extra;
    Symbol_release(game, &local_8.symbol);
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, pointer_cast<Object_08808D54>(target), &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

GT_FUNCTION(0x08C30888u, Class_08CD4FD0_destroy, Word, (Game &game, Ptr<Object_08C307B4> self)) {
    self->method_table = methods_08CD4FD0;
    return func_08A72654(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C30898u, Class_08CD4FD0_destroy_and_free, Void, (Game &game, Ptr<Object_08C307B4> self)) {
    self->method_table = methods_08CD4FD0;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A72654u, {self});
    }
    free_memory(game, self);
}

// replace_chars_in_range(first, last, from*, to*): every byte of [first, last) equal to the signed byte *from becomes *to; v0 = the last byte read for the
// comparison (*from) or, after a replacement, *to (unchanged for an empty range).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a byte equal to *from (the replacement).
GT_FUNCTION(0x08C30980u, replace_chars_in_range, Void, (Game &game, Ptr<s8> kept, u32 last, Ptr<s8> from, Ptr<u8> to)) {
    for (u32 p = kept; p != last; ++p) {
        const auto current = s32(*Ptr<s8>{p});
        const auto wanted = s32(*from);
        if (current == wanted) {
            const u32 answer = *to;
            *Ptr<s8>{p} = static_cast<u8>(answer);
        }
    }
}

// construct_string_from_begin_end(this, a, b, c) (13 instructions): *this = create_counted_string_from_range(a, b, c); v0 = the result.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
GT_FUNCTION(0x08C309B4u, construct_string_from_begin_end, Void, (Game &game, Ptr<Object_08C309B4> self, Ptr<u8> begin, u32 end, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> result = create_counted_string_from_range(game, begin, end);
    self->f0 = result;
}

GT_FUNCTION(0x08C30CB4u, hTextReader_empty_text, Word, (Game &)) {
    return data_empty_text_19;
}

GT_FUNCTION(0x08C30CC0u, hTextReader_object_size, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C30CC8u, hTextReader_get_class, Word, (Game &game, Ptr<hTextReader> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hTextReader_the_class(game);
    return value;
}

GT_FUNCTION(0x08C30CE4u, hBinaryReader_empty_text, Word, (Game &)) {
    return data_empty_text_19;
}

GT_FUNCTION(0x08C30CF0u, hBinaryReader_object_size, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C30CF8u, hBinaryReader_get_class, Word, (Game &game, Ptr<hBinaryReader> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hBinaryReader_the_class(game);
    return value;
}

GT_FUNCTION(0x08C30D14u, hBinaryWriter_empty_text, Word, (Game &)) {
    return data_empty_text_19;
}

GT_FUNCTION(0x08C30D20u, hBinaryWriter_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C30D28u, hBinaryWriter_get_class, Word, (Game &game, Ptr<hBinaryWriter> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hBinaryWriter_the_class(game);
    return value;
}

// builds at `destination`, with String_copy, a copy of each word from `first` up to `last`
GT_FUNCTION(0x08C30E74u, uninitialized_copy_strings, Void, (Game &game, Ptr<u32> first, Ptr<u32> last, Ptr<u32> destination)) {
    GT_FRAME(0x10u);
    {
        u32 source = first;
        const Ptr<u32> end = last;
        u32 target = destination;
        if (source != end) {
            do {
                const Ptr<u32> element = source;
                source += 4u;
                if (target != 0u) String_copy(game, target, element);
                target += 4u;
            } while (source != end);
        }
    }
}

GT_FUNCTION(0x08C312A4u, Class_08CD5388_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C312B4u, Class_08CD5388_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5388;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C312C4u, func_08C312C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C312CCu, func_08C312CC, Void, (Game &)) {
}

GT_FUNCTION(0x08C312D4u, func_08C312D4, Void, (Game &)) {
}

GT_FUNCTION(0x08C312DCu, func_08C312DC, Void, (Game &)) {
}

GT_FUNCTION(0x08C312E4u, func_08C312E4, Void, (Game &game, Ptr<Object_08A71B00> self, u32 value)) {
    write_uint32_big_endian(game, self, value);
}

GT_FUNCTION(0x08C312ECu, func_08C312EC, Void, (Game &game, Ptr<Object_08A71B00> self, Ptr<u32> text)) {
    write_string(game, self, text);
}

GT_FUNCTION(0x08C312F4u, func_08C312F4, Void, (Game &game, Ptr<Object_08AA18F0> self, u32 a1)) {
    write_byte_through_vtable(game, self, a1 & 0xFFu);
}

GT_FUNCTION(0x08C312FCu, func_08C312FC, Void, (Game &game, u32 object, Ptr<u8> out)) {
    read_bool(game, object, out);
}

GT_FUNCTION(0x08C3130Cu, func_08C3130C, Void, (Game &game, Ptr<Object_08AA1988> object, u32 a1)) {
    func_08AA1988(game, object, a1);
}

GT_FUNCTION(0x08C31314u, func_08C31314, Void, (Game &game, Ptr<Object_08AA199C> self, u32 a1)) {
    write_byte_via_vtable(game, self, a1 & 0xFFu);
}

GT_FUNCTION(0x08C31324u, func_08C31324, Void, (Game &game, Ptr<Object_08AA1A28> self, Ptr<u16> destination)) {
    read_int16_big_endian(game, self, destination);
}

GT_FUNCTION(0x08C3132Cu, func_08C3132C, Void, (Game &game, Ptr<Object_08AA1A8C> self, u32 a1)) {
    write_uint16_big_endian(game, self, a1 & 0xFFFFu);
}

GT_FUNCTION(0x08C31334u, func_08C31334, Void, (Game &game, Ptr<Object_08AA1AD8> self, Ptr<u16> destination)) {
    read_uint16_big_endian(game, self, destination);
}

GT_FUNCTION(0x08C3133Cu, func_08C3133C, Void, (Game &game, Ptr<Object_08AA1B3C> self, u32 value)) {
    write_int32_big_endian(game, self, value);
}

GT_FUNCTION(0x08C31344u, func_08C31344, Void, (Game &game, u32 stream, Ptr<Object_08AA1B84_1> out)) {
    read_big_endian_word(game, stream, out);
}

GT_FUNCTION(0x08C3134Cu, func_08C3134C, Void, (Game &game, u32 object, Ptr<Object_08AA1C2C_1> out)) {
    read_uint32_big_endian(game, object, out);
}

// func_08C3134C(object, &local) and the local's word.
GT_FUNCTION(0x08C31354u, get_filled_word, Word, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AA1C2C_1, local_0, 0u);
    func_08C3134C(game, object, &local_0);
    return local_0.f0;
}

GT_FUNCTION(0x08C31374u, func_08C31374, Void, (Game &game, Ptr<Object_08AA1C8C> object, Ptr<Object_08AA1C8C_1> second, u32 low_word, u32 high_word)) {
    write_int64_big_endian(game, object, second, low_word, high_word);
}

GT_FUNCTION(0x08C3137Cu, func_08C3137C, Void, (Game &game, u32 object, Ptr<Object_08AA1CF8_1> out)) {
    read_int64_big_endian(game, object, out);
}

GT_FUNCTION(0x08C31384u, func_08C31384, Void, (Game &game, u32 stream, Ptr<Object_08AA9100> second, u32 low, u32 high)) {
    write_uint64_big_endian(game, stream, second, low, high);
}

GT_FUNCTION(0x08C3138Cu, func_08C3138C, Void, (Game &game, Ptr<Object_08AA1DE8> self, Ptr<Object_08AA1DE8_1> destination)) {
    read_uint64_big_endian(game, self, destination);
}

GT_FUNCTION(0x08C31394u, func_08C31394, Void, (Game &game, Ptr<Object_08A71B00> self, float value)) {
    func_08AA1E6C(game, self, value);
}

GT_FUNCTION(0x08C3139Cu, func_08C3139C, Void, (Game &game, u32 object, Ptr<u32> out)) {
    read_float_big_endian(game, object, out);
}

GT_FUNCTION(0x08C313A4u, func_08C313A4, Void, (Game &game, u32 target, Ptr<Object_08AA1EA4_1> second, u32 third, u32 fourth)) {
    func_08AA1EA4(game, target, second, third, fourth);
}

GT_FUNCTION(0x08C313ACu, func_08C313AC, Void, (Game &game, Ptr<Object_08AA1DE8> self, Ptr<Object_08AA1EAC_1> out)) {
    read_word_pair_big_endian(game, self, out);
}

GT_FUNCTION(0x08C313B4u, func_08C313B4, Void, (Game &game, Ptr<Object_08A71B00> stream, Ptr<Object_08AA1F40_1> a1)) {
    read_variable_length_string(game, stream, a1);
}

GT_FUNCTION(0x08C313BCu, func_08C313BC, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C313C4u, func_08C313C4, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C313CCu, func_08C313CC, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08C313D4u, func_08C313D4, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C313DCu, func_08C313DC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C313E4u, func_08C313E4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C313ECu, func_08C313EC, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08C313F4u, func_08C313F4, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C313FCu, func_08C313FC, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08C31404u, func_08C31404, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C3140Cu, func_08C3140C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C31414u, func_08C31414, DoubleWord, (Game &game, Ptr<Object_08AA2854> holder)) {
    return read_held_double_pair(game, holder);
}

GT_FUNCTION(0x08C3141Cu, assign_double_value_2, Void, (Game &game, u32 self, u32 first, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    assign_double_value(game, self, first, low, high);
}

GT_FUNCTION(0x08C31444u, func_08C31444, DoubleWord, (Game &game, Ptr<Object_08AA28DC> holder)) {
    return get_held_long(game, holder);
}

GT_FUNCTION(0x08C3144Cu, forward_long_object_assignment, Void, (Game &game, u32 self, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x10u);
    assign_long_object(game, self, second, third, fourth);
}

GT_FUNCTION(0x08C31474u, convert_to_halfword_value, Word, (Game &game, Ptr<Object_08AA2964> self)) {
    GT_FRAME(0x10u);
    return func_08AA2964(game, self);
}

GT_FUNCTION(0x08C31490u, make_unsigned_short_value_2, Void, (Game &game, u32 object, u32 value_word)) {
    GT_FRAME(0x10u);
    {
        u32 value = value_word & 0xFFFFu;
        const u32 self = object;
        make_unsigned_short_value(game, self, value);
    }
}

// 0x08B1A06C: 0x08B1A02C(word(a0)).
// 0x08B779F0: platform::rename(a0).
// 0x08B77AAC: platform::libc_time(a0).
// 0x08B77AC8: platform::libc_gettimeofday(a0).
// 0x08C314BC: 0x08AA29A8(a0).
GT_FUNCTION(0x08C314BCu, convert_to_byte_value_2, Word, (Game &game, Ptr<Object_08AA29A8> self)) {
    GT_FRAME(0x10u);
    return func_08AA29A8(game, self);
}

GT_FUNCTION(0x08C314D8u, make_unsigned_byte_value_2, Void, (Game &game, u32 object, u32 value_word)) {
    GT_FRAME(0x10u);
    {
        u32 value = value_word & 0xFFu;
        const u32 self = object;
        make_unsigned_byte_value(game, self, value);
    }
}

GT_FUNCTION(0x08C31504u, func_08C31504, DoubleWord, (Game &game, Ptr<Object_08AA29EC> holder)) {
    return func_08AA29EC(game, holder);
}

GT_FUNCTION(0x08C3150Cu, make_long_value_2, Void, (Game &game, u32 self, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x10u);
    make_long_value(game, self, second, third, fourth);
}

GT_FUNCTION(0x08C31534u, convert_to_signed_halfword_value, Word, (Game &game, Ptr<Object_08AA2A74> self)) {
    GT_FRAME(0x10u);
    return func_08AA2A74(game, self);
}

GT_FUNCTION(0x08C31550u, make_short_value_2, Void, (Game &game, u32 object, u32 raw_value)) {
    GT_FRAME(0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(raw_value)));
        const u32 self = object;
        make_short_value(game, self, value);
    }
}

GT_FUNCTION(0x08C3157Cu, convert_to_signed_byte_value, Word, (Game &game, Ptr<Object_08AA2AB8> self)) {
    GT_FRAME(0x10u);
    return func_08AA2AB8(game, self);
}

// passes the low byte of `byte_value`, sign extended, to store_signed_byte_holder
GT_FUNCTION(0x08C31598u, set_sign_extended_byte, Void, (Game &game, u32 object, u32 byte_value)) {
    GT_FRAME(0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(byte_value)));
        const u32 self = object;
        store_signed_byte_holder(game, self, value);
    }
}

// 0x08B114A4: the first call takes a0, the tail call a1.
// 0x08B120E0: call on this, tail call on this + 0x4D8.
// 0x08AC2F90: when a0 + 4 holds an object, jump to its virtual (slot 0x34) with (a0 + 0, that object); v0 = 0 when it is null.
// 0x08ACCD34: stores a2 at 0x08D00408, then a tail call with (a1->+0xB4, a1->+0xBC, a1->+0xD0, 0x08D00408, the old a3).
// 0x08AD08D8: two calls, v0 = 0.
GT_FUNCTION(0x08C317CCu, func_08C317CC, Void, (Game &game, Ptr<Object_08AA8F88> self, Ptr<Object_08AA1EAC_1> a1)) {
    GT_FRAME(0x10u);
    func_08AA8F88(game, self, a1);
}

GT_FUNCTION(0x08C317F4u, forward_three_and_return_self, Word, (Game &game, Ptr<Object_08AA1EA4_1> self, Ptr<Object_08AA1EA4_1> second, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    forward_three_to_held(game, self, second, low, high);
    return self;
}

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: one call on this, v0 = this.
GT_FUNCTION(0x08C31850u, func_08C31850, Void, (Game &game, Ptr<Object_08AA9028> self, Ptr<u32> a1)) {
    {
        GT_FRAME(0x10u);
        func_08AA9028(game, self, a1);
    }
}

GT_FUNCTION(0x08C31878u, forward_float_and_return_self, Word, (Game &game, Ptr<Object_08AA9070> self, float value)) {
    GT_FRAME(0x10u);
    forward_float_to_held(game, self, value);
    return self;
}

GT_FUNCTION(0x08C318D0u, func_08C318D0, Void, (Game &game, Ptr<Object_08AA90B8> self, Ptr<Object_08AA1DE8_1> a1)) {
    GT_FRAME(0x10u);
    func_08AA90B8(game, self, a1);
}

GT_FUNCTION(0x08C318F8u, forward_three_and_return_self_2, Word, (Game &game, Ptr<Object_08AA9100> self, Ptr<Object_08AA9100> second, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    forward_three_to_held_2(game, self, second, low, high);
    return self;
}

GT_FUNCTION(0x08C31954u, func_08C31954, Void, (Game &game, Ptr<Object_08AA9158> self, Ptr<Object_08AA1CF8_1> a1)) {
    GT_FRAME(0x10u);
    func_08AA9158(game, self, a1);
}

GT_FUNCTION(0x08C3197Cu, forward_three_and_return_self_3, Word, (Game &game, Ptr<Object_08AA1C8C_1> self, Ptr<Object_08AA1C8C_1> second, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    forward_three_to_held_3(game, self, second, low, high);
    return self;
}

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: one call on this, v0 = this.
GT_FUNCTION(0x08C319D8u, read_length_and_byte_buffer, Void, (Game &game, Ptr<Object_08AA91F8> self, Ptr<Object_08AA1C2C_1> a1)) {
    {
        GT_FRAME(0x10u);
        func_08AA91F8(game, self, a1);
    }
}

// forward_and_return_self(o) -> o: func_08AA9240(o).
GT_FUNCTION(0x08C31A00u, forward_and_return_self, Word, (Game &game, Ptr<Object_08AA8F38> o, u32 a1)) {
    GT_FRAME(0x10u);
    (void)func_08AA9240(game, o, a1);
    return o;
}

// func_XXXXXXXX (convert, then tail): see convert_tail.
GT_FUNCTION(0x08C31A28u, Class_08CD54A8_convert_and_assign_value, Word, (Game &game, Ptr<Object_08C313CC>, Ptr<Object_08AA8F38> a, u32 source)) {
    u32 converted;
    {
        GT_FRAME(0x10u);
        converted = func_08BF3BF8(game, source);
    }
    return forward_and_return_self(game, a, converted);
}

GT_FUNCTION(0x08C31A58u, func_08C31A58, Void, (Game &game, Ptr<Object_08AA9288> self, Ptr<Object_08AA1B84_1> a1)) {
    GT_FRAME(0x10u);
    func_08AA9288(game, self, a1);
}

GT_FUNCTION(0x08C31A80u, forward_and_return_self_2, Word, (Game &game, Ptr<Object_08AA92D0> self, u32 converted)) {
    GT_FRAME(0x10u);
    func_08AA92D0(game, self, converted);
    return self;
}

// Class_08CD5428_convert_and_assign_value(_, a, c): forward_and_return_self_2(a, func_08BE9068(c)) (tail call).
GT_FUNCTION(0x08C31AA8u, Class_08CD5428_convert_and_assign_value, Word, (Game &game, Ptr<Object_08C313FC>, Ptr<Object_08AA92D0> a, u32 source)) {
    u32 converted;
    { GT_FRAME(0x10u); converted = func_08BE9068(game, source); }
    return forward_and_return_self_2(game, a, converted);
}

GT_FUNCTION(0x08C31AD8u, func_08C31AD8, Void, (Game &game, Ptr<Object_08AA9318> self, Ptr<u16> a1)) {
    GT_FRAME(0x10u);
    func_08AA9318(game, self, a1);
}

GT_FUNCTION(0x08C31B00u, forward_halfword_and_return_self, Word, (Game &game, Ptr<Object_08AA9360> self, u32 answer)) {
    GT_FRAME(0x10u);
    forward_halfword_to_held(game, self, answer & 0xFFFFu);
    return self;
}

GT_FUNCTION(0x08C31B5Cu, func_08C31B5C, Void, (Game &game, Ptr<Object_08AA93A8> self, Ptr<u16> a1)) {
    GT_FRAME(0x10u);
    func_08AA93A8(game, self, a1);
}

GT_FUNCTION(0x08C31B84u, forward_signed_halfword_and_return_self, Word, (Game &game, Ptr<Object_08AA93F0> object, u32 converted)) {
    GT_FRAME(0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(converted)));
        const Ptr<Object_08AA93F0> self = object;
        forward_signed_halfword_to_held(game, self, value);
        return self;
    }
}

GT_FUNCTION(0x08C31BB0u, Class_08CD5408_convert_and_assign_signed_halfword, Word, (Game &game, Ptr<Object_08C31404>, Ptr<Object_08AA93F0> a, Ptr<Object_08AA2A74> source)) {
    u32 converted;
    {
        GT_FRAME(0x10u);
        converted = convert_to_signed_halfword_value(game, source);
    }
    return forward_signed_halfword_and_return_self(game, a, converted);
}

GT_FUNCTION(0x08C31BE0u, func_08C31BE0, Void, (Game &game, Ptr<Object_08AA9438> self, u32 a1)) {
    GT_FRAME(0x10u);
    func_08AA9438(game, self, a1);
}

// 0x08AA5FA8 (a0 = object, answer = value): answer & 0xFF goes to func_08AA5D90. 0x08AA602C: answer & 0xFFFF goes to write_uint16.
// 0x08C31B00: forward_halfword_to_held(a0, answer & 0xFFFF) runs, then v0 = a0. 0x08C31C08: forward_byte_to_held with answer & 0xFF.
GT_FUNCTION(0x08C31C08u, forward_byte_and_return_self, Word, (Game &game, u32 self, u32 answer)) {
    u32 second = answer & 0xFFu;
    GT_FRAME(0x10u);
    forward_byte_to_held(game, self, second);
    return self;
}

GT_FUNCTION(0x08C31C64u, func_08C31C64, Void, (Game &game, Ptr<Object_08AA94C8> self, u32 a1)) {
    GT_FRAME(0x10u);
    func_08AA94C8(game, self, a1);
}

// passes the low byte of `byte_value`, sign extended, to forward_signed_byte_to_held and returns the object
GT_FUNCTION(0x08C31C8Cu, forward_signed_byte_and_return_self, Word, (Game &game, Ptr<Object_08AA9510> object, u32 byte_value)) {
    GT_FRAME(0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(byte_value)));
        const Ptr<Object_08AA9510> self = object;
        forward_signed_byte_to_held(game, self, value);
        return self;
    }
}

GT_FUNCTION(0x08C31CB8u, Class_08CD53E8_convert_and_assign_signed_byte, Word, (Game &game, Ptr<Object_08C3140C>, Ptr<Object_08AA9510> a, Ptr<Object_08AA2AB8> source)) {
    u32 converted;
    {
        GT_FRAME(0x10u);
        converted = convert_to_signed_byte_value(game, source);
    }
    return forward_signed_byte_and_return_self(game, a, converted);
}

GT_FUNCTION(0x08C31CE8u, func_08C31CE8, Void, (Game &game, Ptr<Object_08AA9558> self, Ptr<u8> a1)) {
    GT_FRAME(0x10u);
    func_08AA9558(game, self, a1);
}

GT_FUNCTION(0x08C31D10u, forward_byte_and_return_self_2, Word, (Game &game, Ptr<Object_08AA95A0> object, u32 answer)) {
    GT_FRAME(0x10u);
    {
        u32 value = answer & 0xFFu;
        const Ptr<Object_08AA95A0> self = object;
        forward_byte_to_held_2(game, self, value);
        return self;
    }
}

// Builds a request from a1, lets the owner's sink fill it and stores the answer in a2.
GT_FUNCTION(0x08C32088u, Class_08CD5528_fill_buffer_and_store_result, Word, (Game &game, Ptr<Object_08C31FB4>, Ptr<Object_08C32088_1> request, Ptr<Object_08C32088_2> out)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    read_length_and_byte_buffer(game, pointer_cast<Object_08AA91F8>(request), sp);
    make_holder_from_source(game, sp + 4u, 0u, word(game, sp), 0x10u);
    const Ptr<Object_08C32088_buffer> buffer = word(game, sp + 4u);
    const Ptr<Object_08C32088_sink> sink = request->sink;
    const u32 data = buffer->f14;
    const u32 length = word(game, sp);
    if (sink == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08C32088_table> table = sink->table;
    call_pointer(game, table->callback, {sink, data, length});
    const Ptr<Object_08C32088_current> current = out->current;
    if (current != 0u) {
        const Ptr<Object_08C32088_vtable> vtable = current->method_table;
        call_pointer(game, vtable->callback, {current, sp + 4u});
    } else {
        if (out != sp + 4u) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, sp + 4u));
    }
    return gt_core_holder_destroy(game, sp + 4u);
}

// 0x08C32210(hole, input, holder): func_08C31850 builds at frame +8 (a0 = the incoming a1, a1 = that address); the
// float there then either wraps the temporary at frame +4 (holder's word 0, assigned to the holder) or is taken by
// assign_float_value and the holder's object's +0xF4 virtual runs with the frame; the frame object is destroyed.
GT_FUNCTION(0x08C32210u, Class_08CD54E8_assign_held_float, Word, (Game &game, Ptr<Object_08C313EC>, Ptr<Object_08AA9028> input, Ptr<Object_08C32210_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    func_08C31850(game, input, &local_8);
    const Ptr<Object_08C32210_object> object = holder->f0;
    if (object == 0u) {
        assign_float_value(game, address_of(local_4), float_of(local_8));
        if (holder != address_of(local_4)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(holder), local_4);
        return gt_core_holder_destroy(game, &local_4);
    }
    const Ptr<Object_08C32210_answer> answer = object->answer;
    const u32 slot = answer->slot;  // the delay slot of the call below
    // a0 is frame +0 here too: the `addu $a0, $sp` in the bnez delay slot runs on both paths.
    assign_float_value(game, address_of(local_0), float_of(local_8));
    call_address(game, slot, {object, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

// A string built by Holder_make_empty into a local; assigned to *a2 (kAssign) unless a2 is that local, then destroyed.
GT_FUNCTION(0x08C32874u, Class_08CD53A8_assign_empty_holder, Void, (Game &game, Ptr<Object_08C312CC>, Ptr<Object_08C312CC>, u32 out)) {
    GT_FRAME(0x20u);
    Holder_make_empty(game, frame.at(0u));
    {
        u32 local = frame.at(0u);
        if (out != local) gt_core_holder_reset(game, out, word(game, local));
        gt_core_holder_destroy(game, local);
    }
}

// 0x08C328B4 (a0 = holder, a1 = object, a2 = the output holder): make_holder_from_source builds a 0x10-byte record at sp
// from the holder's word at +8; the object at a1 + 4 (reported through gt_core_null_object_check against 0x08CB30B0 when null)
// takes its virtual at vtable +0x110 with a0 = the object, a1 = the record's word at +0x14 and a2 = the holder's
// word at +8. The output is released when it is not sp, then the record: v0 = that destruction's answer.
GT_FUNCTION(0x08C328B4u, Class_08CD5368_call_virtual_with_built_holder, Word, (Game &game, Ptr<Object_08C312D4> holder, Ptr<Object_08C328B4_1> owner, u32 out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    make_holder_from_source(game, address_of(local_0), 0u, holder->f8, 0x10u);
    const Ptr<Object_08C328B4_record> record = local_0;
    const Ptr<Object_08C328B4_object> object = owner->f4;
    const u32 argument_value = holder->f8;
    const u32 passed = record->passed;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 target = object->method_table->f110;
    call_pointer(game, target, {object, passed, argument_value});  // v0 = the target before the jalr
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C32AACu, read_key_string, Void, (Game &game, Ptr<Object_08AA95E8_1> self, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    func_08AA99DC(game, self, out);
}

GT_FUNCTION(0x08C32AD4u, invoke_handler_and_return_self, Word, (Game &game, Ptr<Object_08AA8F38> self, Ptr<Object_08AA9B68_1> out)) {
    {
        GT_FRAME(0x10u);
        invoke_handler_by_name(game, self, out);
    }
    return self;
}

// Reads an element count from `source`, then reads that many elements. They go into the array held by `array_ref` (created here
// if there is none). An array that is not writable only has the elements consumed. The first argument is not used. Returns 0.
GT_FUNCTION(0x08C32AFCu, Class_08CD5568_read_array_elements, Word, (Game &game, Ptr<Object_08C32AFC>, Ptr<Object_08AA8F38> source, Ptr<Object_08C32AFC_2> array_ref)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_ref, 0u);
    GT_LOCAL(Object_08AA1C2C_1, count_slot, 4u);
    GT_LOCAL(Object_08AA9B68_1, value_ref, 8u);

    read_length_and_byte_buffer(game, pointer_cast<Object_08AA91F8>(source), &count_slot);
    const u32 holder = array_ref->holder;
    if (holder == 0u) {
        ArrayObject_make(game, &local_ref, count_slot.f0);
        if (array_ref != address_of(local_ref)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(array_ref), local_ref);
        gt_core_holder_destroy(game, &local_ref);
        if (count_slot.f0 != 0u) {
            u32 index = 0u;
            do {
                Holder_make_empty(game, address_of(value_ref));
                invoke_handler_and_return_self(game, source, &value_ref);
                const u32 array = array_ref->holder;
                if (array == 0u) gt_core_null_object_check(game);
                call_virtual(game, array, 0x88u, {array, index, address_of(value_ref)});
                ++index;
                gt_core_holder_destroy(game, &value_ref.f0);
            } while (index < count_slot.f0);
        }
        return 0u;
    }
    const u32 writable = call_virtual(game, holder, 0x78u, {holder}).v0;
    if (count_slot.f0 == 0u) return 0u;
    u32 index = 0u;
    if (writable != 0u) {
        do {
            u32 array = array_ref->holder;
            if (array == 0u) gt_core_null_object_check(game);
            call_virtual(game, array, 0x8Cu, {address_of(value_ref), array, index});
            if (value_ref.f0 != 0u) {
                invoke_handler_and_return_self(game, source, &value_ref);
            } else {
                invoke_handler_and_return_self(game, source, &value_ref);
                array = array_ref->holder;
                if (array == 0u) gt_core_null_object_check(game);
                call_virtual(game, array, 0x88u, {array, index, address_of(value_ref)});
            }
            gt_core_holder_destroy(game, &value_ref.f0);
            ++index;
        } while (index < count_slot.f0);
    } else {
        do {
            Holder_make_empty(game, address_of(value_ref));
            invoke_handler_and_return_self(game, source, &value_ref);
            gt_core_holder_destroy(game, &value_ref.f0);
            ++index;
        } while (index < count_slot.f0);
    }
    return 0u;
}

// Constructor: vtable 0x08D74FDC, then func_08C313B4(stream, self); returns self.
GT_FUNCTION(0x08C33360u, construct_from_stream, Void, (Game &game, Ptr<u32> self, Ptr<Object_08A71B00> stream)) {
    *self = pointer_cast<u32>(&g_empty_string_table);
    func_08C313B4(game, stream, pointer_cast<Object_08AA1F40_1>(self));
}

GT_FUNCTION(0x08C33F1Cu, write_key_stamp_2, Void, (Game &game, Ptr<Object_08AA9BEC> self, Ptr<u32> key)) {
    {
        GT_FRAME(0x10u);
        write_key_stamp(game, self, key);
    }
}

GT_FUNCTION(0x08C33FE8u, func_08C33FE8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5388;
    return methods_08CD5388;
}

GT_FUNCTION(0x08C33FF8u, func_08C33FF8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5388;
    operator_delete(game, self);
}

} // namespace gt::game
