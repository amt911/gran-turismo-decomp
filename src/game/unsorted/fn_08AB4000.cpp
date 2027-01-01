// Functions from 08AB4000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/machine.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08AB4168 (a0 = returned object, a1 = an argument, a2 = pointer to the source object): builds a temporary from
// the source's virtual slot 0x3C, gives it to a1, releases it, then returns a0.
GT_FUNCTION(0x08AB4168u, hRegexp_get_item, Word, (Game &game, Ptr<hRegexp> self, Ptr<Object_08AB4090_1> argument_value, Ptr<Object_08AB4168_2> source)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08AB4168_object> object = source->regexp;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
    get_part_by_index(game, sp + 4u, argument_value, value);
    StringObject_make(game, sp + 8u, sp + 4u);
    Holder_copy_3(game, self, sp + 8u);
    gt_core_holder_destroy(game, sp + 8u);
    const u32 block = word(game, sp + 4u);
    const u32 control = block - 0xCu;
    if (control != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, control);
    }
    return self;
}

// With exactly one argument: formats a property of the named object into the output string.
GT_FUNCTION(0x08AB43B4u, adhoc_init_2B0248_match, Word, (Game &game, u32 output, u32 target_source, u32 count, Ptr<Object_08AB43B4_3> values)) {
    if (count != 1u) return 1u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    hRegexp_holder_from_2(game, &local_C, target_source);
    const Ptr<Object_08AB3E04> target = local_C;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AB43B4_source> source = values->source;
    if (source == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AB43B4_table> table = source->table;
    const u32 method = table->method;
    low_word_before(game, table); call_address(game, method, {address_of(local_4), source});
    const u32 result = assign_text_and_match(game, target, &local_4);
    adhoc_new_bool_object(game, address_of(local_8), result);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
    return gt_core_holder_destroy(game, &local_C);
}

// 0x08AB44C0 (a0 = the destination, a2 = the mode, a3 = the holder of the object): mode 1 only (other modes return 1). The holder's object (0x08CB3D0C
// text when null) gets a text from 0x08AB3FC0 into the stack; the object's slot 0xC is called on the stack text (with the holder's word), 0x08AB3DF8
// fills the destination's text, and the texts are released (0x08B60804 / 0x08B8542C unless empty, 0x08A5BAD8 copies to the destination, 0x08A5B9EC).
GT_FUNCTION(0x08AB44C0u, adhoc_init_2B0248_compile, Word, (Game &game, u32 destination, u32 second, u32 mode, Ptr<Object_08AB44C0_3> holder)) {
    GT_FRAME(0x30u);
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, slot, 8u);
    const u32 text_out = frame.at(4u);
    hRegexp_holder_from_2(game, &slot, second);
    const Ptr<Object_08AB3DF8> source = slot;
    if (source == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AB44C0_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AB44C0_vtable> vtable = object->method_table;
    const u32 method = vtable->method;
    call_pointer(game, method, {text_out, object});
    func_08AB3DF8(game, source, text_out);
    const u32 text = word(game, text_out);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header);
        }
    }
    const u32 result = slot;
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, result);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB481Cu, hRegexp_construct, Void, (Game &game, Ptr<hRegexp> self)) {
    GT_FRAME(0x10u);
    constexpr u32 kMemberVtable = &g_empty_string_table;
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hRegexp;
    construct_hregexp_member(game, address_of(self->f14));
    self->string_data = kMemberVtable;
}

GT_FUNCTION(0x08AB4910u, assign_new_regexp_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    create_regexp_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08AB4950: a key record filled by 0x08B85EB8, a 0x28-byte block built by 0x08AB481C, the object's first word compared
// with 0x08D74FD0; the release through 0x08B8542C runs when 0x08B60804 does not answer positive.
GT_FUNCTION(0x08AB4950u, create_regexp_object_inline, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    String_from_text(game, frame.at(4u), table_regexp_default_text, frame.at(1u));
    const Ptr<hRegexp> block = allocate_memory(game, 0x28u, 4u);
    // The delay slot of the 0x08AB481C call runs first: s0 = block, and that is what is stored at sp+8.
    hRegexp_construct(game, block);
    put(game, frame.at(8u), block);
    Holder_copy(game, self, frame.at(8u));
    const u32 first = word(game, frame.at(4u));
    const u32 owner = first - 0xCu;
    if (owner != &g_empty_string_sentinel) {
        const s32 answer = static_cast<s32>(exchange_and_add(game, first - 4u, 0xFFFFFFFFu));
        if (answer <= 0) String_free_block(game, owner);
    }
}

// 0x08AB49FC (72 B): base init, sub-object at +0x14, vtable and a pointer +0x24 to 0x08D74FDC (returned).
GT_FUNCTION(0x08AB49FCu, hRegexp_construct_2, Word, (Game &game, Ptr<hRegexp> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hRegexp;
    construct_hregexp_member(game, address_of(self->f14));
    const u32 table = &g_empty_string_table;
    self->string_data = table;
    return table;
}

GT_FUNCTION(0x08AB4A44u, hNumeric_the_class, Word, (Game &game)) {
    return g_numeric_class_handle;
}

GT_FUNCTION(0x08AB4A50u, hNumeric_holder_class, Word, (Game &game)) {
    return hNumeric_the_class(game);
}

GT_FUNCTION(0x08AB4A58u, hNumeric_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_numeric_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AB4A7Cu, hNumeric_forget_class, Word, (Game &game)) {
    g_numeric_class_handle = 0u;
    return ((data_h_numeric_class) & 0xFFFF0000u);
}

// 0x08AB4A88: base 0x08A76ACC, vtable 0x08CD4948.
GT_FUNCTION(0x08AB4A88u, hNumeric_construct, Word, (Game &game, Ptr<hNumeric> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hNumeric;
    return methods_of_hNumeric;
}

// 0x08AB4AB8: base 0x08A76ACC, vtable 0x08CD4948.
GT_FUNCTION(0x08AB4AB8u, hNumeric_construct_2, Word, (Game &game, Ptr<hNumeric> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hNumeric;
    return methods_of_hNumeric;
}

// 0x08AB4AE8: base 0x08A782D8, vtable 0x08CD4948.
GT_FUNCTION(0x08AB4AE8u, hNumeric_construct_3, Word, (Game &game, Ptr<hNumeric> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), source);
    self->method_table = methods_of_hNumeric;
    return methods_of_hNumeric;
}

// 0x08AB4B18: base 0x08A782D8, vtable 0x08CD4948.
GT_FUNCTION(0x08AB4B18u, hNumeric_construct_4, Word, (Game &game, Ptr<hNumeric> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), source);
    self->method_table = methods_of_hNumeric;
    return methods_of_hNumeric;
}

// 0x08AB4B48 (a0, src): when a0 != src, 0x08A781D4(a0, src); v0 = a0.
GT_FUNCTION(0x08AB4B48u, assign_tree_if_different, Word, (Game &game, Ptr<Object_08A5B8B0> object, Ptr<Object_08A5D888_1> src)) {
    GT_FRAME(0x10u);
    if (object != src) assign_tree(game, object, src);
    return object;
}

GT_FUNCTION(0x08AB4B78u, hNumeric_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_numeric, text_08CB3E14, 0x14u, 0x08AB4A58u, 0x08AB4FE0u, 0x08AB4A7Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AB4BD4u, hNumeric_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AB4BD4_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->numeric;
    if (object == 0u) return 0u;
    const u32 type = hNumeric_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->numeric);
    return 1u;
}

GT_FUNCTION(0x08AB4D60u, func_08AB4D60, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AB4D68u, func_08AB4D68, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AB4D70u, func_08AB4D70, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AB4D78u, func_08AB4D78, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AB4D80u, hNumeric_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hNumeric_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08AB4DC0u, hNumeric_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 other)) {
    GT_FRAME(0x10u);
    Holder_copy(game, self, &g_empty_holder);
    frame.close();
    return hNumeric_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08AB4E00u, func_08AB4E00, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08AB4E0Cu, func_08AB4E0C, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

// Assigns the object's number, formatted, to a string.
GT_FUNCTION(0x08AB4E18u, adhoc_init_2B0EE8_toFloat, Void, (Game &game, u32 out, Ptr<Object_08AB4E18_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB4E18_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AB4E18_vtable> vtable = object->method_table;
    const float answer = call_pointer(game, vtable->to_float_method, {object}).f0;
    adhoc_new_float_object(game, address_of(local_0), answer);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB4E8Cu, func_08AB4E8C, Word, (Game &game, Ptr<hNumeric> self)) {
    self->method_table = methods_of_hNumeric;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB4E9Cu, hNumeric_destroy, Word, (Game &game, Ptr<hNumeric> self)) {
    self->method_table = methods_of_hNumeric;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB4EACu, hNumeric_destroy_and_free, Void, (Game &game, Ptr<hNumeric> self)) {
    self->method_table = methods_of_hNumeric;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08AB4FECu, func_08AB4FEC, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08AB4FF4u, func_08AB4FF4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08AB4FFCu, func_08AB4FFC, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08AB5004u, func_08AB5004, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return gt_core_holder_copy(game, pointer_cast<Object_08A5BA78>(target), source);
}

GT_FUNCTION(0x08AB500Cu, Class_08CD5798_call_and_clear_elements, Word, (Game &game, Ptr<Object_08AB500C> self)) {
    // Calls virtual +0xC on every element of the vector at +0x1C, then tail-calls its range routine.
    const Ptr<Object_08C37A54> begin_field = address_of(self->elements);
    const Ptr<Object_08AB500C_end_field> end_field = self + 0x20;
    GT_FRAME(0x10);
    const u32 end = self->elements.end;
    Ptr<u32> element = pointer_cast<u32>(self->elements.begin);
    if (element != end) {
        do {
            const Ptr<Object_08AB500C_object> object = *element;
            const Ptr<Object_08AB500C_table> table = object->table;
            call_pointer(game, table->method, {object});
            ++element;
        } while (end_field->element != element);
    }
    const Ptr<u8> last = end_field->element;
    const Ptr<u8> first = begin_field->begin;
    frame.close();
    return erase_cleared_element_range(game, begin_field, first, last);
}

// 0x08AB5084 (a0 = object): calls 0x08A5B828, then sets the vtable 0x08CD5798 and the fields; returns 1.
GT_FUNCTION(0x08AB5084u, Class_08CD5798_construct, Word, (Game &game, Ptr<Object_08AB500C> self)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    self->method_table = methods_08CD5798;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->elements.begin = 0u;
    const Ptr<Object_08C37A54> inner = address_of(self->elements);   // a0 of the asm: the inner block at +0x1C
    inner->end = 0u;
    inner->capacity = 0u;
    const u32 vtable_inner = &g_empty_string_table; // lui/addiu 0x08D74FD0, then +0xC
    self->second_text = vtable_inner;
    self->f38 = 1;
    self->f39 = 0;
    self->first_text = vtable_inner;
    self->f30 = 0u;
    self->f34 = 0u;
    return 1u;
}

// Class_08CD5798_construct_2(this, x): base Class_08CD2318_construct(this, x), the vtable, two empty strings (+0x28 / +0x2C), the
// flag +0x38 = 1 and everything else cleared.
GT_FUNCTION(0x08AB50FCu, Class_08CD5798_construct_2, Void, (Game &game, Ptr<Object_08AB500C> self)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    {
        GT_FRAME(0x10u);
        (void)Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    }
    self->method_table = methods_08CD5798;
    for (u32 offset = 0xCu; offset <= 0x24u; offset += 4u) put(game, self + offset, 0u);
    self->second_text = kEmptyString;
    self->f38 = 1u;
    self->f39 = 0u;
    self->first_text = kEmptyString;
    self->f30 = 0u;
    self->f34 = 0u;
}

GT_FUNCTION(0x08AB5454u, hBinaryWriter_the_class, Word, (Game &game)) {
    return g_binary_writer_class_handle;
}

GT_FUNCTION(0x08AB5460u, hBinaryWriter_holder_class, Word, (Game &game)) {
    return hBinaryWriter_the_class(game);
}

GT_FUNCTION(0x08AB5468u, hBinaryWriter_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_binary_writer_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AB548Cu, hBinaryWriter_forget_class, Word, (Game &game)) {
    g_binary_writer_class_handle = 0u;
    return ((data_h_binary_writer_class) & 0xFFFF0000u);
}

// 0x08AB5498: base constructor, vtable 0x08CD5240 at +0, zero at +0x1C; v0 = the vtable.
GT_FUNCTION(0x08AB5498u, hBinaryWriter_construct_2, Word, (Game &game, Ptr<hBinaryWriter> self, u32 source)) {
    GT_FRAME(0x10u);
    hStreamWriter_construct_2(game, pointer_cast<hStreamWriter>(self), source);
    self->method_table = methods_of_hBinaryWriter;
    self->f1C = 0u;
    return methods_of_hBinaryWriter;
}

GT_FUNCTION(0x08AB54CCu, hBinaryWriter_construct, Void, (Game &game, Ptr<hBinaryWriter> self, u32 source)) {
    GT_FRAME(0x10u);
    {
        hStreamWriter_construct_2(game, pointer_cast<hStreamWriter>(self), source);
        self->method_table = methods_of_hBinaryWriter;
    }
    self->f1C = 0u;
}

// func_08C312F4 with other constants:
GT_FUNCTION(0x08AB5500u, hBinaryWriter_writeBool, Word, (Game &game, Ptr<Object_08AB5500> self, u32 a1)) {
    return write_byte_via_vtable_2(game, self, a1 & 0xFFu);
}

GT_FUNCTION(0x08AB5518u, hBinaryWriter_writeInt, Word, (Game &game, Ptr<Object_08AB5518> object, u32 value)) {
    return write_int32(game, object, value);
}

GT_FUNCTION(0x08AB5520u, hBinaryWriter_writeLong, Word, (Game &game, Ptr<Object_08AB5520> object, u32 first, u32 low_word, u32 high_word)) {
    return write_int64(game, object, first, low_word, high_word);
}

GT_FUNCTION(0x08AB5528u, hBinaryWriter_writeUByte, Word, (Game &game, Ptr<Object_08AB5528> self, u32 a1)) {
    return write_byte_via_vtable_3(game, self, a1 & 0xFFu);
}

// func_08C3132C with other constants:
GT_FUNCTION(0x08AB5530u, hBinaryWriter_writeUShort, Word, (Game &game, Ptr<Object_08AB5510> object, u32 a1)) {
    return write_ushort_in_byte_order(game, object, a1 & 0xFFFFu);
}

GT_FUNCTION(0x08AB5538u, hBinaryWriter_writeUInt, Word, (Game &game, Ptr<Object_08AB5538> self, u32 value)) {
    return write_word_in_byte_order(game, self, value);
}

GT_FUNCTION(0x08AB5540u, hBinaryWriter_writeULong, Word, (Game &game, Ptr<Object_08AB5540> object, u32 first, u32 low_word, u32 high_word)) {
    return write_qword_in_byte_order(game, object, first, low_word, high_word);
}

// func_08AA1E6C with other constants:
GT_FUNCTION(0x08AB5548u, hBinaryWriter_writeFloat, Word, (Game &game, Ptr<Object_08AB5538> self, float value)) {
    // `mfc1 a1, f12`: the float's bits
    return write_word_in_byte_order(game, self, std::bit_cast<u32>(value));
}

GT_FUNCTION(0x08AB5550u, hBinaryWriter_writeDouble, Word, (Game &game, Ptr<Object_08AB5540> object, u32 first, u32 low_word, u32 high_word)) {
    return write_qword_in_byte_order(game, object, first, low_word, high_word);
}

GT_FUNCTION(0x08AB5558u, hBinaryWriter_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_binary_writer, text_08CB3E90, 0x20u, 0x08AB5468u, 0x08AB5E44u, 0x08AB548Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AB55B4u, hBinaryWriter_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AB55B4_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->binary_writer;
    if (object == 0u) return 0u;
    const u32 type = hBinaryWriter_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->binary_writer);
    return 1u;
}

// 0x08AB5620 (a0 = an object, a1 = a pointer to a holder pointer): a null holder ends the function with no work.
// Otherwise the holder's virtual +0xDC is called with (holder, 0) while the object's +0x108 slot is fetched as the
// tail target, the holder is re-read (reported through gt_core_null_object_check(0x08CB3EC4) when null and read anyway) and its
// virtual +0xD8 called; the object's +0x108 handler ends the function with (a0, the first answer, the second).
GT_FUNCTION(0x08AB5620u, hBinaryWriter_writeByteData, Void, (Game &game, Ptr<Object_08AB5620> self, Ptr<Object_08AB5620_1> holder_pointer)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AB5620_holder> holder = holder_pointer->holder;
    if (holder == 0u) return;
    const u32 tail = self->method_table->f108;
    const u32 first = call_pointer(game, holder->f0->fDC, {holder, 0u}).v0;
    const Ptr<Object_08AB5620_holder> second_holder = holder_pointer->holder;
    if (second_holder == 0u) gt_core_null_object_check(game);
    const u32 second = call_pointer(game, second_holder->f0->fD8, {second_holder}).v0;
    frame.close();
    call_address(game, tail, {self, first, second});
}

GT_FUNCTION(0x08AB56D8u, func_08AB56D8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7027C(game, target, source);
}

GT_FUNCTION(0x08AB56E0u, func_08AB56E0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7027C(game, target, source);
}

GT_FUNCTION(0x08AB56E8u, func_08AB56E8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7026C(game, target, source);
}

GT_FUNCTION(0x08AB56F0u, func_08AB56F0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7026C(game, target, source);
}

GT_FUNCTION(0x08AB56F8u, hBinaryWriter_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08AB56F8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = hBinaryWriter_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08AB57A4u, hBinaryWriter_holder_from, Void, (Game &game, u32 out, u32 source)) {
    constexpr u32 kEmptyHolder = &g_empty_holder;
    GT_FRAME(0x10u);
    func_08A7026C(game, out, kEmptyHolder);
    frame.close();
    hBinaryWriter_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08AB5968u, hBinaryWriter_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A7026C(game, self, &g_empty_holder);
    }
    return hBinaryWriter_take_or_empty(game, self, argument_value);
}

// 0x08AB59A8 (a0 = self, a1): new 0x20, construct 0x08AB54CC(object, a1), sink 0x08A7026C(self, &object).
GT_FUNCTION(0x08AB59A8u, hBinaryWriter_new_object_for, Word, (Game &game, u32 self, u32 ctor_second)) {
    GT_FRAME(0x20u);
    const Ptr<hBinaryWriter> object = allocate_memory(game, 0x20u, 4u);
    hBinaryWriter_construct(game, object, ctor_second);
    put(game, frame.at(0u), object);
    return func_08A7026C(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB5A68u, create_binary_writer_object, Word, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, second, 4u);
    func_08A71E18(game, &local_0, &g_empty_holder);
    hBinaryWriter_new_object_for_2(game, address_of(second), address_of(local_0));
    if (object != address_of(second)) gt_core_holder_reset(game, object, second);
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB5AD0u, func_08AB5AD0, Word, (Game &game, Ptr<hBinaryWriter> self)) {
    self->method_table = methods_of_hBinaryWriter;
    return hStreamWriter_destroy_2(game, pointer_cast<hStreamWriter>(self));
}

GT_FUNCTION(0x08AB5AE0u, hBinaryWriter_destroy, Word, (Game &game, Ptr<hBinaryWriter> self)) {
    self->method_table = methods_of_hBinaryWriter;
    return hStreamWriter_destroy_2(game, pointer_cast<hStreamWriter>(self));
}

GT_FUNCTION(0x08AB5AF0u, hBinaryWriter_destroy_and_free, Void, (Game &game, Ptr<hBinaryWriter> self)) {
    self->method_table = methods_of_hBinaryWriter;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A70A48u, {self});
    }
    free_memory(game, self);
}

// Sets up a script object: names it through its table (+0x108), keeps a weak reference to the handle from hStreamWriter_the_class
// at +0x38, then registers its members and properties.
GT_FUNCTION(0x08AB5B2Cu, hBinaryWriter_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x80u);
    const u32 name = frame.at(4u);
    const u32 set_name = object->method_table->registration_method;
    String_from_text(game, name, text_08CB3F4C, frame.at(1u));
    call_address(game, set_name, {object, name});

    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {  // the shared empty string is not counted
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }

    const Ptr<Object_08808D54> handle = hStreamWriter_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    register_method_by_symbol(game, object, &g_method_symbol, 0x08AB5A68u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08AB58D8u);

    // Each pair of words is copied to the frame and passed by address.
    const auto copy_pair = [&](Ptr<Object_08AB5B2C_source_copy_pair> source, u32 offset) {
        const u32 first = source->f0;
        const u32 second = source->f4;
        const u32 slot = frame.at(offset);
        put(game, slot, first);
        put(game, slot + 4u, second);
        return slot;
    };
    func_08C39AB0(game, object, text_08CB3F5C, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C903C4), 0x60u));
    func_08C39914(game, object, text_08CB3F68, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C903BC), 0x58u));
    func_08C39778(game, object, text_08CB3F74, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C903B4), 0x50u));
    func_08C395DC(game, object, text_08CB3F80, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C903AC), 0x48u));
    func_08C39440(game, object, text_08CB3F8C, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C903A4), 0x40u));
    func_08C392A4(game, object, text_08CB3F98, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C9039C), 0x38u));
    add_paired_method_from_pairs(game, object, text_08CB3FA4, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C90394), 0x30u));
    func_08C38F6C(game, object, text_08CB3FB0, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C9038C), 0x28u));
    func_08C38DD0(game, object, text_08CB3FBC, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C90384), 0x20u));
    set_two_pair_property(game, object, text_08CB3FC8, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C9037C), 0x18u));
    func_08C38A98(game, object, text_08CB3FD4, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C90374), 0x10u));
    func_08C388FC(game, object, text_08CB3FE0, copy_pair(pointer_cast<Object_08AB5B2C_source_copy_pair>(method_08C9036C), 0x8u));
    return register_attribute(game, object, text_08CB3FF0, 0x08AB57E4u, 0x08AB57E4u);
}

GT_FUNCTION(0x08AB5E50u, hBinaryReader_the_class, Word, (Game &game)) {
    return g_binary_reader_class_handle;
}

GT_FUNCTION(0x08AB5E5Cu, hBinaryReader_holder_class, Word, (Game &game)) {
    return hBinaryReader_the_class(game);
}

GT_FUNCTION(0x08AB5E64u, hBinaryReader_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_binary_reader_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AB5E88u, hBinaryReader_forget_class, Word, (Game &game)) {
    g_binary_reader_class_handle = 0u;
    return ((data_h_binary_reader_class) & 0xFFFF0000u);
}

// 0x08AB5E94: base constructor, vtable 0x08CD5128 at +0, zero at +0x24; v0 = the vtable.
GT_FUNCTION(0x08AB5E94u, hBinaryReader_construct_2, Word, (Game &game, Ptr<hBinaryReader> self, u32 source)) {
    GT_FRAME(0x10u);
    hStreamReader_construct_2(game, pointer_cast<hStreamReader>(self), source);
    self->method_table = methods_of_hBinaryReader;
    self->f24 = 0u;
    return methods_of_hBinaryReader;
}

GT_FUNCTION(0x08AB5EC8u, hBinaryReader_construct, Void, (Game &game, Ptr<hBinaryReader> self, u32 source)) {
    GT_FRAME(0x10u);
    {
        hStreamReader_construct_2(game, pointer_cast<hStreamReader>(self), source);
        self->method_table = methods_of_hBinaryReader;
    }
    self->f24 = 0u;
}

GT_FUNCTION(0x08AB5EFCu, hBinaryReader_readByte, DoubleWord, (Game &game, u32 stream)) {
    GT_FRAME(0x10u);
    return read_int8(game, stream);
}

// 0x08AB5F18: 0x08C39AF8(caller's stream) and v0 = (v0 != 0) (`sltu v0, zero, v0`).
GT_FUNCTION(0x08AB5F18u, read_bool_2, Word, (Game &game, u32 stream)) {
    GT_FRAME(0x10u);
    const u32 answer = static_cast<u32>(read_int8(game, stream));
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AB5F38u, hBinaryReader_readShort, DoubleWord, (Game &game, Ptr<Object_08AB5F38> self)) {
    GT_FRAME(0x10u);
    return read_int16(game, self);
}

GT_FUNCTION(0x08AB5F54u, hBinaryReader_readInt, Word, (Game &game, Ptr<Object_08AB5F54> self)) {
    return read_int32(game, self);
}

GT_FUNCTION(0x08AB5F5Cu, hBinaryReader_readLong, DoubleWord, (Game &game, Ptr<Object_08AB5F5C> self)) {
    return read_int64(game, self);
}

GT_FUNCTION(0x08AB5F64u, hBinaryReader_readUByte, DoubleWord, (Game &game, u32 stream)) {
    GT_FRAME(0x10u);
    return read_unsigned_byte_from_stream(game, stream);
}

GT_FUNCTION(0x08AB5F80u, hBinaryReader_readUShort, DoubleWord, (Game &game, Ptr<Object_08AB5F80> self)) {
    GT_FRAME(0x10u);
    return read_unsigned_short_with_byte_order(game, self);
}

GT_FUNCTION(0x08AB5F9Cu, hBinaryReader_readUInt, Word, (Game &game, Ptr<Object_08AB5F9C> self)) {
    return read_unsigned_int_with_byte_order(game, self);
}

GT_FUNCTION(0x08AB5FA4u, hBinaryReader_readULong, DoubleWord, (Game &game, Ptr<Object_08AB5F5C> self)) {
    return read_unsigned_long_via_eight_bytes(game, self);
}

// Returns the callee's integer result reinterpreted as a float.
GT_FUNCTION(0x08AB5FACu, hBinaryReader_readFloat, Float, (Game &game, Ptr<Object_08AB5F9C> self)) {
    GT_FRAME(0x10u);
    const u32 bits = read_unsigned_int_with_byte_order(game, self);
    return std::bit_cast<float>(bits);
}

GT_FUNCTION(0x08AB5FCCu, hBinaryReader_readDouble, DoubleWord, (Game &game, Ptr<Object_08AB5F5C> self)) {
    GT_FRAME(0x10u);
    return read_unsigned_long_via_eight_bytes(game, self);
}

GT_FUNCTION(0x08AB5FE8u, hBinaryReader_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_binary_reader, text_08CB4000, 0x28u, 0x08AB5E64u, 0x08AB6958u, 0x08AB5E88u);
    }
    return 0xFFFFu;
}

// Initialises through 08A951B8, then forwards to the other object's virtual at +0x108.
GT_FUNCTION(0x08AB6044u, hBinaryReader_readByteData, Word, (Game &game, Ptr<u32> self, Ptr<Object_08AB6044_1> other, u32 extra)) {
    GT_FRAME(0x10u);
    store_new_sized_holder(game, self, extra);
    const Ptr<Object_08A8220C> table = *self;
    const Ptr<Object_08AB6044_other_table> other_table = other->table;
    const Ptr<Object_08A8207C_target> value = pointer_cast<Object_08A8207C_target>(table->container.begin);
    call_pointer(game, other_table->method, {other, value, extra});
    return self;
}

GT_FUNCTION(0x08AB60A4u, func_08AB60A4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70ED8(game, target, source);
}

GT_FUNCTION(0x08AB60ACu, func_08AB60AC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70ED8(game, target, source);
}

GT_FUNCTION(0x08AB60B4u, func_08AB60B4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70EC8(game, target, source);
}

GT_FUNCTION(0x08AB60BCu, func_08AB60BC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70EC8(game, target, source);
}

GT_FUNCTION(0x08AB60C4u, hBinaryReader_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AB60C4_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hBinaryReader_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08AB6130u, hBinaryReader_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08AB6130_1> source)) {
    const u32 object = source->binary_reader;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = hBinaryReader_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->binary_reader);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08AB61DCu, hBinaryReader_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A70EC8(game, out, &g_empty_holder);  // a holder that holds nothing
    hBinaryReader_take_or_empty(game, out, source);
}

// 0x08AB62AC: call 0x08A70EC8(a0, 0x08CF6ED8); tail 0x08AB6130(a0, a1).
GT_FUNCTION(0x08AB62ACu, hBinaryReader_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08A70EC8(game, self, &g_empty_holder);
    }
    return hBinaryReader_take_or_empty(game, self, other);
}

// 0x08AB62EC (a0 = self, a1): new 0x28, construct 0x08AB5EC8(object, a1), sink 0x08A70EC8(self, &object).
GT_FUNCTION(0x08AB62ECu, hBinaryReader_new_object_for, Word, (Game &game, u32 self, u32 ctor_second)) {
    GT_FRAME(0x20u);
    const Ptr<hBinaryReader> object = allocate_memory(game, 0x28u, 4u);
    hBinaryReader_construct(game, object, ctor_second);
    put(game, frame.at(0u), object);
    return func_08A70EC8(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB63ACu, create_binary_reader_object, Word, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, second, 4u);
    func_08A71E18(game, &local_0, &g_empty_holder);
    hBinaryReader_new_object_for_2(game, address_of(second), address_of(local_0));
    if (object != address_of(second)) gt_core_holder_reset(game, object, second);
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB6508u, func_08AB6508, Word, (Game &game, Ptr<hBinaryReader> self)) {
    self->method_table = methods_of_hBinaryReader;
    return hStreamReader_destroy_2(game, pointer_cast<hStreamReader>(self));
}

GT_FUNCTION(0x08AB6518u, hBinaryReader_destroy, Word, (Game &game, Ptr<hBinaryReader> self)) {
    self->method_table = methods_of_hBinaryReader;
    return hStreamReader_destroy_2(game, pointer_cast<hStreamReader>(self));
}

GT_FUNCTION(0x08AB6528u, hBinaryReader_destroy_and_free, Void, (Game &game, Ptr<hBinaryReader> self)) {
    self->method_table = methods_of_hBinaryReader;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7171Cu, {self});
    }
    free_memory(game, self);
}

// pdistd_GetSystemTimeMicroSecond with other constants:
GT_FUNCTION(0x08AB6964u, adhoc_init_2B29B0_GetMicroSecond, Word, (Game &game, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u64 both = func_08B2E05C(game);
    new_long_holder_from_words(game, &temporary, 0u, static_cast<u32>(both), static_cast<u32>(both >> 32));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        return gt_core_holder_destroy(game, &temporary);
    }
}

GT_FUNCTION(0x08AB69B0u, create_module_with_method, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    (void)Symbol_from_text(game, &local_0, text_08CB4170);
    const Ptr<hModule> object = allocate_memory(game, 56u, 4u);
    (void)hModule_construct(game, object, &local_0.symbol);
    put(game, frame.at(4u), object);
    (void)Holder_copy(game, self, frame.at(4u));
    (void)Symbol_release(game, &local_0.symbol);
    const Ptr<Object_08A8220C> target = *self;
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)register_named_method(game, pointer_cast<Object_08808D54>(target), text_08CB4180, 0x08AB6964u);
}

// GetFileModifyTime: when count > 0, takes the object at *holder, gets its handle (virtual slot 0xC), builds a record from it
// and fills `out` with a six-entry container of the record's time fields (half at +0x4C, bytes at +0x4E..+0x52).
GT_FUNCTION(0x08AB6BA0u, adhoc_init_2B2AD0_GetFileModifyTime, Void, (Game &game, u32 out, u32 count, Ptr<Object_08AB6BA0_2> holder)) {
    GT_FRAME(0x110u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    if (signed_of(count) <= 0) return;

    const Ptr<Object_08AB6BA0_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AB6BA0_table> table = object->f0;
    const u32 method = table->method;
    low_word_before(game, table);
    high_word_before(game, method);
    call_address(game, method, {address_of(local_1C), object});

    get_file_status(game, frame.at(0xA0u), local_1C);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, frame.at(0x58u + offset), word(game, frame.at(0xA0u + offset)));

    const u32 field_0 = word(game, frame.at(0x7Cu));
    const u32 field_1 = word(game, frame.at(0x80u));
    const u32 field_2 = word(game, frame.at(0x84u));
    const u32 field_3 = word(game, frame.at(0x88u));
    const u32 field_4 = word(game, frame.at(0x8Cu));
    const u32 field_5 = word(game, frame.at(0x90u));
    put(game, frame.at(0x4Cu), field_4);
    put(game, frame.at(0x50u), field_5);
    put(game, frame.at(0x3Cu), field_0);
    put(game, frame.at(0x24u), field_0);
    put(game, frame.at(0x40u), field_1);
    put(game, frame.at(0x44u), field_2);
    put(game, frame.at(0x48u), field_3);
    put(game, frame.at(0x28u), field_1);
    put(game, frame.at(0x2Cu), field_2);
    put(game, frame.at(0x30u), field_3);
    put(game, frame.at(0x34u), field_4);
    put(game, frame.at(0x38u), field_5);

    const u32 keys[6] = {
        static_cast<u32>(s16_at(game, frame.at(0x4Cu))),
        u8_at(game, frame.at(0x4Eu)),
        u8_at(game, frame.at(0x4Fu)),
        u8_at(game, frame.at(0x50u)),
        u8_at(game, frame.at(0x51u)),
        u8_at(game, frame.at(0x52u)),
    };
    ArrayObject_make(game, frame.at(0x20u), 6u);

    for (u32 index = 0u; index < 6u; ++index) {
        const Ptr<Object_08AB6BA0_container> container = word(game, frame.at(0x20u));
        const u32 entry = container->entries + index * 4u;
        const u32 temporary = frame.at(0x18u - index * 4u);
        adhoc_new_integer_object(game, temporary, keys[index]);
        if (entry != temporary) gt_core_holder_reset(game, entry, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }

    if (out != frame.at(0x20u)) gt_core_holder_reset(game, out, word(game, frame.at(0x20u)));
    gt_core_holder_destroy(game, frame.at(0x20u));

    const u32 handle = local_1C;
    const u32 block = handle - 0xCu;
    if (block != &g_empty_string_sentinel && signed_of(exchange_and_add(game, handle - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, block);
}

GT_FUNCTION(0x08AB6F54u, func_08AB6F54, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08AB6F5Cu, func_08AB6F5C, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08AB6F64u, func_08AB6F64, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08AB6F6Cu, func_08AB6F6C, Void, (Game &game, u32 target, Ptr<u32> source)) {
    gt_core_holder_copy(game, target, pointer_cast<Object_08A5BA78_1>(source));
}

GT_FUNCTION(0x08AB6F74u, func_08AB6F74, Word, (Game &game, u32 target, u32 source)) {
    return func_08AB6F64(game, target, source);
}

GT_FUNCTION(0x08AB6F7Cu, get_member_qualified_identifier, Void, (Game &game, u32 self, Ptr<Object_08AB6F7C_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AAE224_1> member = object->member_holder;
    if (member == 0u) gt_core_null_object_check(game);
    build_qualified_identifier(game, self, member);
}

GT_FUNCTION(0x08AB6FCCu, func_08AB6FCC, Word, (Game &game, u32 target, u32 source)) {
    return func_08AB6F54(game, target, source);
}

GT_FUNCTION(0x08AB6FD4u, func_08AB6FD4, Word, (Game &game, u32 target, u32 source)) {
    return func_08AB6F54(game, target, source);
}

GT_FUNCTION(0x08AB6FDCu, func_08AB6FDC, Word, (Game &game, u32 target, u32 source)) {
    return func_08AB6F64(game, target, source);
}

GT_FUNCTION(0x08AB6FE4u, func_08AB6FE4, Word, (Game &game, u32 target, u32 source)) {
    return func_08AB6F64(game, target, source);
}

GT_FUNCTION(0x08AB6FECu, func_08AB6FEC, Word, (Game &game, u32 target, u32 source)) {
    return func_08AB6F54(game, target, source);
}

GT_FUNCTION(0x08AB6FF4u, func_08AB6FF4, Word, (Game &game, u32 target, u32 source)) {
    return func_08AB6F54(game, target, source);
}

GT_FUNCTION(0x08AB6FFCu, func_08AB6FFC, Word, (Game &game, u32 target, u32 source)) {
    return func_08AB6F64(game, target, source);
}

// 0x08AB7004: the same forwarding to 0x08AAE224.
GT_FUNCTION(0x08AB7004u, quote_member_name_if_needed, Void, (Game &game, u32 self, Ptr<Object_08AB7004_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AAE224_1> argument_value = object->fC;
    if (argument_value == 0u) gt_core_null_object_check(game);
    quote_member_identifier_if_needed(game, self, argument_value);
}

GT_FUNCTION(0x08AB7054u, get_member_type_name, Void, (Game &game, u32 self, Ptr<Object_08AB7054_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AAE2D4_1> member = object->fC;
    if (member == 0u) gt_core_null_object_check(game);
    get_type_name(game, self, member);
}

// ---- 0x08AB70A4: obj = this->+0xC (0x08A5BB7C(0x08CB4250) when null); tail 0x08AAE4E4(obj, a1). ----
GT_FUNCTION(0x08AB70A4u, forward_to_member_object_2, Void, (Game &game, Ptr<Object_08AB70A4> node, Ptr<Object_08AAE4E4_1> arg)) {
    GT_FRAME(0x10u);
    const u32 object = node->member_holder;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    insert_recursive_value_into_list(game, object, arg);
}

// 0x08AB7190 (a0 = object, a1 = destination): two temporaries — 0x08AB7054(sp+8, a0) and 0x08AB7004(sp+4, a0) —
// then 0x08A767EC(a1, 0x08CB4280, word(sp+8), word(sp+4)), and both are dropped: 0x08B60804(temp-4, -1) and, when
// that was not positive, 0x08B8542C(temp-0xC, sp+1 / sp). v0 = word(sp+8) unless a drop overwrote it.
GT_FUNCTION(0x08AB7190u, Class_08CD5E30_print_member_type_and_name, Void, (Game &game, Ptr<Object_08AB7190> self, Ptr<Object_08A62908_1> out)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    get_member_type_name(game, sp + 8u, pointer_cast<Object_08AB7054_1>(self));
    const u32 first = word(game, sp + 8u);
    quote_member_name_if_needed(game, sp + 4u, pointer_cast<Object_08AB7004_1>(self));
    print_indented_format(game, out, text_08CB4280, first, word(game, sp + 4u));
    const u32 lower = word(game, sp + 4u);
    if (lower - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, lower - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, lower - 0xCu);
    }
    const u32 upper = word(game, sp + 8u);
    if (upper - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, upper - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, upper - 0xCu);
    }
}

GT_FUNCTION(0x08AB7754u, initialize_language_setting, Void, (Game &game)) {
    constexpr u32 kRegionName = text_08CB42D0;
    constexpr u32 kLanguageSlot = &g_language_setting;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, language_slot, 0u);
    GT_LOCAL(u32, button_slot, 4u);
    const u32 offered = frame.at(8u);
    func_08B2ED74(game, 8u, address_of(language_slot));
    const Ptr<u8> region = get_product_version(game);
    const u32 differs = gt_libc_strcmp(game, region, kRegionName);
    const u32 console = language_slot;

    u32 language = 0u;
    switch (console) {
        case 0u: language = 0u; break;
        case 1u: language = differs != 0u ? 1u : 2u; break;
        case 2u: case 3u: case 4u: case 5u: case 6u: case 7u: case 8u: case 9u: case 10u: language = console + 1u; break;
        case 11u: language = 12u; break;
        default: language = 0u; break;
    }

    const u32 count = parse_language_list(game, offered, 14u);
    if (static_cast<s32>(count) > 0) {
        const u32 first = word(game, offered);
        bool found = language == first;
        for (u32 i = 1u; !found && i != count; ++i) found = language == word(game, offered + 4u * i);
        if (!found) language = first;
    }
    set_language_index(game, kLanguageSlot, language);
    func_08B2ED74(game, 9u, address_of(button_slot));

    u32 console_language = 0u;
    switch (language) {
        case 1u: case 2u: console_language = 1u; break;
        case 3u: case 4u: case 5u: case 6u: case 7u: case 8u: case 9u: case 10u: case 11u: console_language = language - 1u; break;
        case 12u: console_language = 11u; break;
        default: console_language = 0u; break;
    }
    platform::impose_set_language_mode(game, console_language, button_slot);
}

GT_FUNCTION(0x08AB791Cu, func_08AB791C, Word, (Game &)) {
    return 168u;
}

GT_FUNCTION(0x08AB7E50u, has_entry_with_name, Word, (Game &game, Ptr<Object_08AB7E50> self, Ptr<u8> wanted)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(self->entry_count);
    bool found = false;
    for (s32 i = 0; i < count; ++i) {
        if (gt_libc_strcmp(game, address_of(self->entries[i].f0), wanted) == 0u) {
            found = true;
            break;
        }
    }
    return found ? 1u : 0u;
}

// 0x08AB7FF4 (a0 = table, a1 = key, a2 / a3 passed through): the signed count at +0x1480 bounds a scan of 0xA4-byte
// entries (0x08B35FD8(this + i * 0xA4, key)) looking for the first zero answer. No entry matched (or a negative count)
// answers 1. The match's 0x20-byte block at entry + 0x80 is copied to the stack, 0x08B29798(stack, a2, a3) and
// 0x08B29E88(0, a2, a3) run; when the latter equals the big-endian word at entry + 0xA0 the answer is 1 (the block was left as it
// was), otherwise 0x08B29798 runs again and the answer is 0.
GT_FUNCTION(0x08AB7FF4u, decrypt_and_verify_entry, Word, (Game &game, Ptr<Object_08AB7FF4> self, Ptr<u8> key, Ptr<u8> second, u32 third)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08B29930, local_0, 0u);
    if (static_cast<s32>(self->entry_count) <= 0) {
        return 1u;
    }
    const s32 count = static_cast<s32>(self->entry_count);
    u32 index = 0u;
    u32 offset = 0u;
    while (gt_libc_strcmp(game, address_of(self->f0[offset]), key) != 0u) {
        index += 1u;
        offset += 0xA4u;
        if (index == static_cast<u32>(count)) {
            return 1u;
        }
    }
    const Ptr<u8> source = address_of(self->f0[offset + 128u]);
    if (source == 0u) {
        return 1u;
    }
    const Ptr<u32> destination = self + offset + 0xA0u;
    set_salsa20_key(game, &local_0, source, 0x20u);
    apply_salsa20_keystream(game, pointer_cast<Object_08B2933C>(&local_0), second, third);
    if (gt_game_crc32(game, 0u, second, third) == __builtin_bswap32(*destination)) {  // stored big-endian (wsbw)
        return 1u;
    }
    apply_salsa20_keystream(game, pointer_cast<Object_08B2933C>(&local_0), second, third);
    return 0u;
}

} // namespace gt::game
