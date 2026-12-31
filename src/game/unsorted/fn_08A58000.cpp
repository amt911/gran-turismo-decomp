// Functions from 08A58000 on, in address order.
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A58014u, stRecord_destroy, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = pointer_cast<Object_08A56CD8_table>(methods_of_stRecord);
            gt_core_holder_destroy(game, self + 0x18u);
            gt_core_holder_destroy(game, self + 0x18u - 4u);
        }
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A58458: s2 = a0 (out), s1 = a1 (holder); obj = 0x08A5BC20(0x20, 4); 0x08A58394(obj, holder); local = obj;
// 0x08A76AB4(out, &local); v0 = its result. frame 0x20.
GT_FUNCTION(0x08A58458u, stRecord_new_object_for, Word, (Game &game, Ptr<u32> out, u32 holder)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A54104_1> object = allocate_memory(game, 0x20u, 4u);
    stRecord_construct_2(game, object, holder);
    put(game, frame.at(0u), object);
    return Holder_copy(game, out, frame.at(0u));
}

// 0x08A58518 (a0 = holder): object = word(holder+0x14) (the assert 0x08A5BB7C with 0x08CAF798 if null), then the
// virtual at +0x120 on the object; v0 = (result + 15) rounded down to 16.
GT_FUNCTION(0x08A58518u, get_aligned_size_2, Word, (Game &game, Ptr<Object_08A58518> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A58518_object> object = holder->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->f120;
    const u32 answer = call_pointer(game, method, {object}).v0;
    return (answer + 0xFu) & 0xFFFFFFF0u;  // ins $v0, $zero, 0, 4
}

// 0x08A58564 (a0 = this, a1 = destination): the size comes from word(this+0x1C) or, when null, from word(this+0x18)+0xC
// (0x08A5BB7C asserts on both being null); 0x08B79A88(a1, size, slot 0x120 of word(this+0x14)); then the same slot again
// rounds its answer up to 16. v0 = a1 + that rounded size.
GT_FUNCTION(0x08A58564u, copy_value_to_buffer, Word, (Game &game, Ptr<Object_08A58564> self, Ptr<Object_0880D054_2> destination)) {
    GT_FRAME(0x20u);
    Ptr<u8> size = self->size;
    if (size == 0u) {
        const Ptr<Object_08A58564_holder> holder = self->holder;
        if (holder == 0u) gt_core_null_object_check(game);
        size = holder->size;
    }
    Ptr<Object_08A58564_object> object = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 amount = call_pointer(game, object->method_table->f120, {object}).v0;
    gt_libc_memcpy(game, destination, size, amount);
    object = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 written = call_pointer(game, object->method_table->f120, {object}).v0;
    return destination + ((written + 0xFu) & ~0xFu);
}

GT_FUNCTION(0x08A588CCu, stObject_the_class, Word, (Game &game)) {
    return g_stobject_class;
}

GT_FUNCTION(0x08A588D8u, stObject_holder_class, Word, (Game &game)) {
    return stObject_the_class(game);
}

GT_FUNCTION(0x08A588E0u, stObject_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_stobject_class = result;
    return result;
}

GT_FUNCTION(0x08A58904u, stObject_forget_class, Word, (Game &game)) {
    g_stobject_class = 0u;
    return ((data_st_object_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A58974u, stObject_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_object_class_record, text_08CAF86C, 0x3Cu, 0x08A588E0u, 0x08A58DE0u, 0x08A58904u);
    }
    return 0xFFFFu;
}

// Calls 08A76AAC with value in a stack slot passed by address; returns a0.
GT_FUNCTION(0x08A589D0u, Class_08CD2168_construct_holder, Word, (Game &game, Ptr<Object_08A58910> self, u32, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0x0u), value);
    Holder_copy_2(game, self, frame.at(0x0u));
    return self;
}

GT_FUNCTION(0x08A58A00u, func_08A58A00, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A58A08u, func_08A58A08, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A58A10u, func_08A58A10, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A58A18u, func_08A58A18, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A58A20u, stObject_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A58A20_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stObject_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A58A8Cu, stObject_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A58A8C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = stObject_holder_class(game);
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

GT_FUNCTION(0x08A58B38u, stObject_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_6(game, out, &g_empty_holder);  // a holder that holds nothing
    stObject_take_or_empty(game, out, source);
}

// 0x08A58B78: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A58A8C(a0, a1).
GT_FUNCTION(0x08A58B78u, stObject_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stObject_take_or_empty(game, self, other);
}

// attach_class_binding(_, a, mode, value): in mode 1, the object stObject_holder_from gives for a gets a binding
// (replace_attached_object) to an 8-byte holder {0x08CD2168, the object hClass_holder_from_2 makes of value}.
GT_FUNCTION(0x08A58C2Cu, attach_class_binding, Void, (Game &game, u32, u32 a, u32 mode, u32 source)) {
    if (mode != 1u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)hClass_holder_from_2(game, address_of(local_4), source);
    (void)stObject_holder_from(game, address_of(local_0), a);
    const Ptr<Object_08A58928> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    const u32 value = local_4;
    if (value == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A58910> binding = static_cast<u32>(operator_new(game, 8u));
    binding->method_table = pointer_cast<Object_08A58928_table>(methods_08CD2168);
    binding->attribute = value;
    (void)replace_attached_object(game, target, binding);
    (void)gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A58DECu, stObject_get_value, Word, (Game &game, Ptr<stObject> output, Ptr<Object_08A58DEC_1> owner, Ptr<Object_08A58DEC_2> field)) {
    // Calls the formatter object's virtual +0x10 on the field's value, writing to the output.
    GT_FRAME(0x10);
    Ptr<Object_08A58DEC_value> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A58DEC_node> node = field->f18;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    const Ptr<Object_08A58DEC_formatter> formatter = owner->formatter;
    const u32 content = value->content;
    const Ptr<Object_08A58DEC_table> table = formatter->method_table;
    call_pointer(game, table->method, {output, formatter, content});
    return output;
}

// Finds the node and, when it holds no value yet, asks the member of `self` for one through the virtual at +8. The virtual at +0x10
// of the member then fills a local holder. Returns 0 when the result slot is empty.
GT_FUNCTION(0x08A58EF0u, stObject_resolve_source_node_into_result_slot, Word, (Game &game, Ptr<stObject> self, Ptr<Object_08A58EF0_1> source, Ptr<u32> result_slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    Ptr<Object_08A58EF0_s0> node = source->node;
    if (node == 0u) {
        const Ptr<Object_08A58EF0_t> owner = source->owner;
        if (owner == 0u) (void)gt_core_null_object_check(game);
        node = owner->node;
    }
    if (*result_slot == 0u) {
        return 0u;
    }
    u32 value;
    if (node->f0 != 0u) {
        value = node->f0;
    } else {
        const u32 member = self->child;
        value = call_virtual(game, member, 8u, {member}).v0;
        node->f0 = value;
    }
    const u32 member = self->child;
    call_virtual(game, member, 0x10u, {address_of(holder), member, value});
    u32 held = holder;
    if (held == 0u) (void)gt_core_null_object_check(game);
    call_virtual(game, held, 0xF4u, {held, result_slot});
    return gt_core_holder_destroy(game, &holder);
}

// create_object_type(holder *out): out = a new 60-byte node (base stType_construct_5 with the symbol of 0x08CAF8D8,
// vtable 0x08CBEDF8, +0x38 cleared) wrapped by Holder_copy_6.
GT_FUNCTION(0x08A59014u, create_object_type, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stObject> node = allocate_memory(game, 60u, 4u);
    (void)Symbol_from_text(game, &local_0, text_08CAF8D8);
    (void)stType_construct_5(game, pointer_cast<Object_08A52660>(node), address_of(local_0));
    (void)Symbol_release(game, &local_0.symbol);
    node->method_table = methods_of_stObject;
    node->child = 0u;
    local_4 = node;
    (void)Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
    gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A590B4u, func_08A590B4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A590BCu, func_08A590BC, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A590C4u, func_08A590C4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A590CCu, func_08A590CC, Void, (Game &game, u32 target, u32 source)) {
    gt_core_holder_copy(game, target, source);
}

// Stores a child's answer at +0x10 and returns it plus the child's own count.
GT_FUNCTION(0x08A590D4u, set_offset_and_get_end, Word, (Game &game, Ptr<Object_08A590D4> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    Ptr<Object_08A590D4_child> child = self->child;
    if (child == 0u) gt_core_null_object_check(game);
    const u32 first = round_up_to_alignment(game, child, argument_value);
    child = self->child;
    self->f10 = first;
    if (child == 0u) gt_core_null_object_check(game);
    const u32 method = child->method_table->f120;
    const u32 second = call_pointer(game, method, {child}).v0;
    return first + second;
}

GT_FUNCTION(0x08A59160u, stLong_the_class, Word, (Game &game)) {
    return g_stlong_class;
}

GT_FUNCTION(0x08A5916Cu, stLong_holder_class, Word, (Game &game)) {
    return stLong_the_class(game);
}

GT_FUNCTION(0x08A59174u, stLong_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_stlong_class = result;
    return result;
}

GT_FUNCTION(0x08A59198u, stLong_forget_class, Word, (Game &game)) {
    g_stlong_class = 0u;
    return ((data_st_long_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A591A4u, stLong_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_long_class_record, text_08CAF918, 0x38u, 0x08A59174u, 0x08A59588u, 0x08A59198u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A59200u, stLong_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A59200_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stLong_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// 0x08A59318: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A5926C(a0, a1).
GT_FUNCTION(0x08A59318u, stLong_holder_from, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stLong_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08A59358u, stLong_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    GT_FRAME(0x10u);
    Holder_copy_6(game, self, &g_empty_holder);
    frame.close();
    return stLong_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08A59398u, func_08A59398, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A593A0u, func_08A593A0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A593A8u, func_08A593A8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A593B0u, func_08A593B0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

// stULong_get_value with other constants:
GT_FUNCTION(0x08A593B8u, stLong_get_value, Word, (Game &game, Ptr<stLong> output, u32 format, Ptr<Object_08A593B8_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<Object_08A593B8_value> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A593B8_node> node = field->node;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    const u32 second = value->f4;
    const u32 first = value->f0;
    new_long_holder_from_words(game, &local_0, format, first, second);
    Holder_copy_3(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

GT_FUNCTION(0x08A59594u, create_long_type, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stLong> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CAF980);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stLong;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A59630u, stInt_the_class, Word, (Game &game)) {
    return g_stint_class;
}

GT_FUNCTION(0x08A5963Cu, stInt_holder_class, Word, (Game &game)) {
    return stInt_the_class(game);
}

GT_FUNCTION(0x08A59644u, stInt_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_stint_class = result;
    return result;
}

GT_FUNCTION(0x08A59668u, stInt_forget_class, Word, (Game &game)) {
    g_stint_class = 0u;
    return ((data_st_int_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A59674u, stInt_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_int_class_record, text_08CAF990, 0x38u, 0x08A59644u, 0x08A59A4Cu, 0x08A59668u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A596D0u, stInt_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A596D0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stInt_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A597E8u, stInt_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stInt_take_or_empty(game, self, argument_value);
}

// 0x08A59828 (a0, a1 = object): 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A5973C(a0, a1).
GT_FUNCTION(0x08A59828u, stInt_holder_from_2, Word, (Game &game, u32 object, u32 second)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, object, &g_empty_holder);
    }
    return stInt_take_or_empty(game, object, second);
}

GT_FUNCTION(0x08A59868u, func_08A59868, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A59870u, func_08A59870, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A59878u, func_08A59878, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A59880u, func_08A59880, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

// stUInt_get_value with other constants:
GT_FUNCTION(0x08A59888u, stInt_get_value, Word, (Game &game, Ptr<stInt> result, u32, Ptr<Object_08A59888_2> request)) {
    Ptr<Object_08A59888_text> text = request->text;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (text == 0u) {
        const Ptr<Object_08A59888_owner> owner = request->owner;
        if (owner == 0u) gt_core_null_object_check(game);
        text = owner->text;
    }
    adhoc_new_integer_object(game, address_of(local_0), text->f0);
    Holder_copy_3(game, result, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return result;
}

GT_FUNCTION(0x08A59A58u, create_int_type, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stInt> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CAF9F8);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stInt;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A59AF4u, stFloat_the_class, Word, (Game &game)) {
    return g_stfloat_class;
}

GT_FUNCTION(0x08A59B00u, stFloat_holder_class, Word, (Game &game)) {
    return stFloat_the_class(game);
}

GT_FUNCTION(0x08A59B08u, stFloat_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_stfloat_class = result;
    return result;
}

GT_FUNCTION(0x08A59B2Cu, stFloat_forget_class, Word, (Game &game)) {
    g_stfloat_class = 0u;
    return ((data_st_float_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A59B38u, stFloat_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_float_class_record, text_08CAFA08, 0x38u, 0x08A59B08u, 0x08A59F14u, 0x08A59B2Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A59B94u, stFloat_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A59B94_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stFloat_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A59CACu, stFloat_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stFloat_take_or_empty(game, self, argument_value);
}

// The 16-insn wrapper idiom: 0x08A52AB0(a0, 0x08CF6ED8) selects the member, then the tail gets the original (a0, a1).
GT_FUNCTION(0x08A59CECu, stFloat_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    GT_FRAME(0x10u);
    Holder_copy_6(game, self, &g_empty_holder);
    frame.close();
    return stFloat_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08A59D2Cu, func_08A59D2C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A59D34u, func_08A59D34, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A59D3Cu, func_08A59D3C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A59D44u, func_08A59D44, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A59D4Cu, stFloat_get_value, Word, (Game &game, Ptr<stFloat> output, u32, Ptr<Object_08A59D4C_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<float> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A59D4C_node> node = field->node;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    adhoc_new_float_object(game, address_of(local_0), *value);
    Holder_copy_3(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

GT_FUNCTION(0x08A59F20u, create_named_object, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stFloat> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CAFA70);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stFloat;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A59FBCu, stByte_the_class, Word, (Game &game)) {
    return g_stbyte_class;
}

GT_FUNCTION(0x08A59FC8u, stByte_holder_class, Word, (Game &game)) {
    return stByte_the_class(game);
}

GT_FUNCTION(0x08A59FD0u, stByte_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_stbyte_class = result;
    return result;
}

GT_FUNCTION(0x08A59FF4u, stByte_forget_class, Word, (Game &game)) {
    g_stbyte_class = 0u;
    return ((data_st_byte_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A5A000u, stByte_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_byte_class_record, text_08CAFA80, 0x38u, 0x08A59FD0u, 0x08A5A3DCu, 0x08A59FF4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A5A05Cu, stByte_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A5A05C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stByte_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A5A174u, stByte_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stByte_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A5A1B4u, stByte_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    GT_FRAME(0x10u);
    Holder_copy_6(game, self, &g_empty_holder);
    frame.close();
    return stByte_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08A5A1F4u, func_08A5A1F4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5A1FCu, func_08A5A1FC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5A204u, func_08A5A204, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A5A20Cu, func_08A5A20C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A5A214u, stByte_get_value, Word, (Game &game, Ptr<stByte> output, u32, Ptr<Object_08A5A214_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<s8> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A5A214_node> node = field->f18;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    store_new_byte_holder(game, &local_0, static_cast<u32>(*value));
    Holder_copy_3(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

// 0x08A5A28C (a1 = a holder, a2 = a pointer to an object): the byte at the holder's +0x1C member (else the +0x18 member's
// +0xC member, asserted, message 0x08CAFA9C) is set from the object's virtual slot 0x34 when the pointer is non-null.
GT_FUNCTION(0x08A5A28Cu, stByte_set_value, Void, (Game &game, Ptr<stByte>, Ptr<Object_08A5A28C_1> holder, Ptr<Object_08A5A28C_2> pointer)) {
    GT_FRAME(0x10u);
    Ptr<u8> target = holder->target;
    if (target == 0u) {
        const Ptr<Object_08A5A28C_owner> owner = holder->owner;
        if (owner == 0u) gt_core_null_object_check(game);
        target = owner->target;
    }
    const u32 object = pointer->f0;
    if (object != 0u) *target = call_virtual(game, object, 0x34u, {object}).v0;
}

GT_FUNCTION(0x08A5A3E8u, create_named_object_2, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stByte> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CAFAE8);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stByte;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A5A484u, stArray_the_class, Word, (Game &game)) {
    return g_starray_class;
}

GT_FUNCTION(0x08A5A490u, stArray_holder_class, Word, (Game &game)) {
    return stArray_the_class(game);
}

GT_FUNCTION(0x08A5A498u, stArray_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_starray_class = result;
    return result;
}

GT_FUNCTION(0x08A5A4BCu, stArray_forget_class, Word, (Game &game)) {
    g_starray_class = 0u;
    return ((data_st_array_class_id) & 0xFFFF0000u);
}

// One of two global words, by the byte at +0x40.
GT_FUNCTION(0x08A5A4C8u, stArray_get_global_by_flag, Word, (Game &game, Ptr<stArray> self)) {
    if (u8_at(game, self + 0x40u) != 0u) {
        return g_named_entry_kind_0b;
    }
    return g_named_entry_kind_0d;
}

GT_FUNCTION(0x08A5A4E8u, stArray_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_array_class_record, text_08CAFAF0, 0x44u, 0x08A5A498u, 0x08A5AB58u, 0x08A5A4BCu);
    }
    return 0xFFFFu;
}

// Calls the member's virtual at +0x15C with 0, then tail-calls the base step.
GT_FUNCTION(0x08A5A544u, stArray_get_aligned_end_offset, Word, (Game &game, Ptr<stArray> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        const Ptr<stArray> member = self->holder;
        if (member == 0u) gt_core_null_object_check(game);
        call_pointer(game, member->method_table->f15C, {member, 0u});
    }
    return stType_get_aligned_end_offset(game, pointer_cast<Object_08A52824>(self), argument_value);
}

GT_FUNCTION(0x08A5A5ACu, stArray_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A5A5AC_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = stArray_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A5A618u, func_08A5A618, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A5A620u, func_08A5A620, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A5A628u, func_08A5A628, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5A630u, func_08A5A630, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5A638u, stArray_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A5A638_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = stArray_holder_class(game);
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

GT_FUNCTION(0x08A5A6E4u, stArray_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_6(game, out, &g_empty_holder);  // a holder that holds nothing
    stArray_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A5A724u, stArray_holder_from_2, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, object, &g_empty_holder);
    }
    return stArray_take_or_empty(game, object, argument_value);
}

// stArray_get_value(this, _, x) -> this = a value func_08A577FC builds from &x (as stStructure_get_value);
// assign_bool_object(this, flag) -> this = adhoc_new_bool_object(flag).
GT_FUNCTION(0x08A5A7D4u, stArray_get_value, Word, (Game &game, Ptr<stArray> self, u32, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_0 = value;
    (void)func_08A577FC(game, &local_4, address_of(local_0));
    (void)Holder_copy_3(game, self, &local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    return self;
}

// set_element_type_and_count(_, a, n, holder): with n == 2, the object stArray_holder_from gives takes the held value
// (stType_holder_from, at +0x38) and, from a second lookup, the held object's virtual +0x3C at +0x3C.
GT_FUNCTION(0x08A5A828u, set_element_type_and_count, Void, (Game &game, u32, u32 a, u32 count, Ptr<Object_08A5A828_3> holder)) {
    if (count != 2u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)stArray_holder_from(game, address_of(local_8), a);
    u32 object = local_8;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)stType_holder_from(game, address_of(local_4), holder);
    if (object + 56u != address_of(local_4)) (void)gt_core_holder_reset(game, object + 56u, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    (void)gt_core_holder_destroy(game, &local_8);
    (void)stArray_holder_from(game, address_of(local_0), a);
    object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A5A828_held> held = holder->held;
    if (held == 0u) (void)gt_core_null_object_check(game);
    Ptr<Object_08A5A828_object_v2>(object)->f3C = call_pointer(game, held->f0->f3C, {held}).v0;
    gt_core_holder_destroy(game, &local_0);
}

// Jumps to the routine that handles the global object.
GT_FUNCTION(0x08A5AB58u, stArray_fill_class, Word, (Game &game)) {
    return stArray_register_members(game, g_starray_class);
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08A5AD68 (a0 = destination, a1 = source object, a2 = layout object): copies the source's items into the destination, one
// block built from the layout (byte at +0x40 set) or item by item (the +0x3C items at +0x38).
GT_FUNCTION(0x08A5AD68u, stArray_copy_array_items, Word, (Game &game, Ptr<stArray> destination, Ptr<Object_08A5AD68_1> source, Ptr<Object_08A5AD68_2> layout)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAB8, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    if (u8_at(game, source + 0x40u) != 0u) {
        Ptr<u8> stride = layout->stride;
        if (stride == 0u) {
            const Ptr<Object_08A5AD68_owner> owner = layout->owner;
            if (owner == 0u) gt_core_null_object_check(game);
            stride = owner->stride;
        }
        u32 element = layout->element;
        if (element == 0u) gt_core_null_object_check(game);
        const u32 size = call_virtual(game, element, 0x120u, {element}).v0;
        GT_LOCAL(u32, block, 0x14u);
        make_holder_from_source(game, address_of(block), stride, size, 0x10u);
        u32 maker = block;
        if (maker == 0u) gt_core_null_object_check(game);
        const Ptr<u8> first = call_virtual(game, maker, 0xDCu, {maker, 0u}).v0;
        maker = block;
        if (maker == 0u) gt_core_null_object_check(game);
        const u32 second = call_virtual(game, maker, 0xD8u, {maker}).v0;
        const Ptr<Object_08A56018> created = allocate_memory(game, 0x18u, 4u);
        Class_08CD2100_construct(game, created, first, second, 0u, 0u);
        local_0.f0 = created;
        gt_core_holder_copy_2(game, &local_18, &local_0);
        local_10 = source;
        func_08A52AA8(game, address_of(local_1C), address_of(local_10));
        construct_st_record(game, address_of(local_C), &local_1C, &local_18.core_holder, first);
        const Ptr<Object_08A56974> built = local_C;
        if (built == 0u) gt_core_null_object_check(game);
        call_held_object_virtual_with_self(game, built);
        gt_core_holder_destroy(game, &local_C);
        Holder_copy_3(game, destination, &block);
        gt_core_holder_destroy(game, &local_1C);
        gt_core_holder_destroy(game, &local_18.core_holder);
        gt_core_holder_destroy(game, &block);
        return destination;
    }
    ArrayObject_make(game, &local_1C, source->count);
    if (source->count != 0u) {
        u32 index = 0u;
        do {
            u32 element = source->element;
            if (element == 0u) gt_core_null_object_check(game);
            const u32 size = call_virtual(game, element, 0x120u, {element}).v0;
            const u32 offset = index * size;
            Ptr<u8> base = layout->stride;
            if (base == 0u) {
                const Ptr<Object_08A5AD68_owner> owner = layout->owner;
                if (owner == 0u) gt_core_null_object_check(game);
                base = owner->stride;
            }
            const u32 target_slot = word(game, local_1C + 0x14u) + (index << 2);
            construct_st_record(game, address_of(local_4), address_of(source->element), address_of(layout->owner), base + offset);
            const u32 item = local_4;
            if (item == 0u) gt_core_null_object_check(game);
            call_virtual(game, item, 0xF0u, {address_of(local_8), item});
            if (target_slot != address_of(local_8)) gt_core_holder_reset(game, target_slot, local_8);
            gt_core_holder_destroy(game, &local_8);
            gt_core_holder_destroy(game, &local_4);
            ++index;
        } while (index < source->count);
    }
    Holder_copy_3(game, destination, &local_1C);
    gt_core_holder_destroy(game, &local_1C);
    return destination;
}

// stArray_get_element_value(out, x, frame, n) -> out: build_held_value_from_object(out, slot) for the slot construct_st_record finds at offset
// n x (x's +0x38 object's virtual +0x120) into the frame's locals (+0x1C, else +0x18's +0xC).
GT_FUNCTION(0x08A5B3F0u, stArray_get_element_value, Word, (Game &game, Ptr<stArray> out, Ptr<Object_08A5B3F0_1> x, Ptr<Object_08A5B3F0_2> scope, u32 n)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5B3F0_object> object = x->f38;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 offset = call_pointer(game, object->method_table->f120, {object}).v0 * n;
    u32 base = scope->f1C;
    if (base == 0u) {
        const Ptr<Object_08A5B3F0_parent> parent = scope->f18;
        if (parent == 0u) (void)gt_core_null_object_check(game);
        base = parent->base;
    }
    (void)construct_st_record(game, address_of(local_0), address_of(x->f38), address_of(scope->f18), base + offset);
    const Ptr<Object_08A54104_1> slot = local_0;
    if (slot == 0u) (void)gt_core_null_object_check(game);
    (void)build_held_value_from_object(game, out, slot);
    (void)gt_core_holder_destroy(game, &local_0);
    return out;
}

GT_FUNCTION(0x08A5B5C0u, stArray_get_element_record, Word, (Game &game, Ptr<stArray> slot, Ptr<Object_08A5B5C0_1> source, Ptr<Object_08A5B5C0_2> descriptor, u32 count)) {
    constexpr u32 kElementSizeSlot = 0x120u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, record, 0u);
    const Ptr<Object_08A5B5C0_typed> typed = source->typed_object;
    if (typed == 0u) (void)gt_core_null_object_check(game);
    const u32 element_size = call_pointer(game, typed->method_table->f120, {typed}).v0;
    const u32 span = element_size * count;
    u32 end = descriptor->f1C;
    if (end == 0u) {
        const Ptr<Object_08A5B5C0_owner> owner = descriptor->owner;
        if (owner == 0u) (void)gt_core_null_object_check(game);
        end = owner->end;
    }
    end += span;
    (void)construct_st_record(game, address_of(record), address_of(source->typed_object), address_of(descriptor->owner), end);
    (void)Holder_copy_3(game, slot, &record);
    (void)gt_core_holder_destroy(game, &record);
    return slot;
}

// 0x08A5B690 (a0 = object, source, value): block constructed and destructed around 0x08A52A98 on source; sets vtable 0x08CB8400.
GT_FUNCTION(0x08A5B690u, stArray_construct_2, Word, (Game &game, Ptr<stArray> self, Ptr<u32> source, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, sp, 0u);
    Symbol_from_text(game, &sp, text_08CAFB60);
    stType_construct_5(game, pointer_cast<Object_08A52660>(self), address_of(sp));
    Symbol_release(game, &sp.symbol);
    self->method_table = pointer_cast<Object_08B86DFC_table>(methods_of_stArray);
    const u32 result = func_08A52A98(game, address_of(self->holder), source);
    self->count = value;
    put8(game, self + 0x40u, 0);
    return result;
}

// stArray_construct(this, a, b): constructor — base stType_construct_5 with the symbol of 0x08CAFB60 (Symbol_from_text),
// vtable 0x08CB8400, func_08A52A98(+0x38, a), +0x3C = b, +0x40 cleared.
GT_FUNCTION(0x08A5B70Cu, stArray_construct, Void, (Game &game, Ptr<stArray> self, Ptr<u32> a, u32 b)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08A69B3C, local_0, 0u);
        (void)Symbol_from_text(game, &local_0, text_08CAFB60);
        (void)stType_construct_5(game, pointer_cast<Object_08A52660>(self), address_of(local_0));
        (void)Symbol_release(game, &local_0.symbol);
        self->method_table = pointer_cast<Object_08B86DFC_table>(methods_of_stArray);
        func_08A52A98(game, address_of(self->holder), a);
    }
    self->count = b;
    put8(game, self + 0x40u, 0u);
}

// make_empty_array_object(holder *out): out = Holder_copy_6 of a new 68-byte stArray_construct(null value, 0).
GT_FUNCTION(0x08A5B788u, make_empty_array_object, Void, (Game &game, u32 out)) {
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)Holder_copy_5(game, &local_4, kNullValue);
    const Ptr<stArray> object = allocate_memory(game, 68u, 4u);
    (void)stArray_construct(game, object, &local_4, 0u);
    local_0 = object;
    (void)Holder_copy_6(game, address_of(local_8), address_of(local_0));
    if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
    (void)gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, &local_4);
}

// Class_08CD2318_construct(list): an empty list — its vtable, +4 and +8 cleared.
GT_FUNCTION(0x08A5B828u, Class_08CD2318_construct, Void, (Game &game, Ptr<Object_08A5B828> self)) {
    constexpr u32 kEmptyListVtable = methods_08CD2318;
    self->f4 = 0u;
    self->method_table = kEmptyListVtable;
    self->f8 = 0u;
}

// Class_08CD2318_construct with other constants:
GT_FUNCTION(0x08A5B844u, Class_08CD2318_construct_2, Void, (Game &game, Ptr<Object_08A5B844> self)) {
    constexpr u32 kEmptyListVtable = methods_08CD2318;
    self->f4 = 0u;
    self->method_table = kEmptyListVtable;
    self->f8 = 0u;
}

// mBox_destroy_2 with other constants:
GT_FUNCTION(0x08A5B860u, Class_08CD2318_construct_3, Void, (Game &game, Ptr<Object_0881C378> self)) {
    constexpr u32 kVtable2318 = methods_08CD2318;
    self->f4 = 0u;
    self->method_table = kVtable2318;
    self->f8 = 0u;
}

GT_FUNCTION(0x08A5B87Cu, Class_08CD2318_construct_4, Void, (Game &game, Ptr<Object_08A5B87C> self)) {
    constexpr u32 kEmptyListVtable = methods_08CD2318;
    self->f4 = 0u;
    self->method_table = kEmptyListVtable;
    self->f8 = 0u;
}

// Constructor: vtable, then the base setup with sizes 12 and 4.
GT_FUNCTION(0x08A5B898u, Class_08CD2318_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD2318;
    free_memory(game, self);
}

GT_FUNCTION(0x08A5B8B0u, func_08A5B8B0, Void, (Game &, Ptr<Object_08A5B8B0> first)) {
}

GT_FUNCTION(0x08A5B8B8u, func_08A5B8B8, Void, (Game &)) {
}

// Clears a global when called with (1, 0xFFFF).
GT_FUNCTION(0x08A5B8C0u, destroy_static_null_value, Word, (Game &game, u32 first, u32 second)) {
    u32 result = 0xFFFFu;
    if (first == 1u) {
        result = pointer_cast<stInt>(&g_transform_tooltip_table);
        if (second == 0xFFFFu) g_empty_holder->f0 = 0u;
    }
    return result;
}

// Builds a temporary from the a1 object's virtual +0x10 result and returns the a0 object.
GT_FUNCTION(0x08A5B8ECu, make_string_from_virtual_text, Word, (Game &game, u32 self, Ptr<Object_08A5B8EC_1> source)) {
    GT_FRAME(0x20u);
    const u32 method = source->method_table->f10;
    const u32 value = call_pointer(game, method, {source, source}).v0;
    String_from_text(game, self, value, frame.at(0x0u));
    return self;
}

// func_08A5BB5C(object): resets its vtable to the empty list's (a base destructor).
GT_FUNCTION(0x08A5BB5Cu, func_08A5BB5C, Word, (Game &game, Ptr<u32> list)) {
    constexpr u32 kEmptyListVtable = methods_08CD2318;
    *list = kEmptyListVtable;
    return kEmptyListVtable;
}

GT_FUNCTION(0x08A5BB6Cu, Class_08CD2318_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD2318;
    return methods_08CD2318;
}

GT_FUNCTION(0x08A5BB7Cu, gt_core_null_object_check, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BB84u, free_memory_2, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

// Pushes a node on a global list head.
GT_FUNCTION(0x08A5BB8Cu, func_08A5BB8C, Word, (Game &game, Ptr<Object_08A5BB8C> node, u32 next_head)) {
    const u32 old_head = g_list_head;
    node->next = old_head;
    g_list_head = next_head;
    return old_head;
}

// Pushes value onto the head at 0x08CDF7BC, returning the old head in v0 and writing it to self.
GT_FUNCTION(0x08A5BBA0u, func_08A5BBA0, Word, (Game &game, Ptr<Object_08A5BBA0> self, u32 value)) {
    const u32 old_head = g_list_head;
    self->f0 = old_head;
    g_list_head = value;
    return old_head;
}

// Copies the first word into a global.
GT_FUNCTION(0x08A5BBB4u, func_08A5BBB4, Void, (Game &game, Ptr<Object_08A5BBB4> self)) {
    g_list_head = self->next;
}

// Stores the word at self into 0x08CDF7BC.
GT_FUNCTION(0x08A5BBC4u, func_08A5BBC4, Word, (Game &game, Ptr<Object_08A5BBC4> self)) {
    const u32 value = self->f0;
    g_list_head = value;
    return 0x08CE0000u;
}

GT_FUNCTION(0x08A5BBD4u, func_08A5BBD4, Word, (Game &game)) {
    return g_list_head;
}

// 0x08A5BBE0: v0 = ((*(*(0x08CFFAAC) + 0x10) ^ func_08B2E750(a0)) == 0).
GT_FUNCTION(0x08A5BBE0u, is_stored_value_matching, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 value = word(game, g_global_manager + 0x10u);
    const u32 result = func_08B2E750(game);
    return (value ^ result) == 0u ? 1u : 0u;
}

// allocate_memory_16(size) -> allocate_aligned_with_retry(16, size): 16-byte aligned allocation.
GT_FUNCTION(0x08A5BC14u, allocate_memory_16, Word, (Game &game, u32 size)) {
    return allocate_aligned_with_retry(game, 16u, size);
}

// allocate_memory(size, alignment): allocates with an alignment of at least 4, 8 or 16 by size (<= 4,
// <= 8, larger) when the requested one is below 16. The object factories call it (src/core/factories.cpp).
GT_FUNCTION(0x08A5BC20u, allocate_memory, Word, (Game &game, u32 size, u32 alignment)) {
    if (alignment < 0x10u) alignment = size < 5u ? 4u : size < 9u ? 8u : 0x10u;
    return allocate_aligned_with_retry(game, alignment, size);
}

GT_FUNCTION(0x08A5BC54u, free_memory, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08A5BC5Cu, func_08A5BC5C, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BC64u, func_08A5BC64, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BC6Cu, func_08A5BC6C, Word, (Game &game)) {
    return reset_cache_locked(game);
}

GT_FUNCTION(0x08A5BC74u, func_08A5BC74, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BC7Cu, func_08A5BC7C, Word, (Game &game)) {
    return LightMutex_delete_mutex(game, &g_08CFF140);
}

GT_FUNCTION(0x08A5BC88u, get_static_light_mutex, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_static_light_mutex_is_ready);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_static_light_mutex_is_ready)) != 0u) {
            (void)LightMutex_create(game, &g_08CFF140);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_light_mutex_is_ready));
            (void)libc_atexit(game, 0x08A5BC7Cu);
        }
    }
    return &g_08CFF140;
}

GT_FUNCTION(0x08A5BCF4u, func_08A5BCF4, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BCFCu, func_08A5BCFC, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BD04u, func_08A5BD04, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BD58u, func_08A5BD58, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A5BD60u, func_08A5BD60, Void, (Game &game, Ptr<Object_08A5BD60> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08A5BD6Cu, func_08A5BD6C, Void, (Game &game, Ptr<Object_08A5BD6C> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08A5BD78u, func_08A5BD78, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BD80u, func_08A5BD80, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BD88u, func_08A5BD88, Word, (Game &)) {
    return 0u;
}

// init_or_destroy_static_symbols(initialize, priority): a translation unit's static constructor / destructor (only for priority 0xFFFF;
// otherwise v0 = 0xFFFF and nothing happens). initialize == 1: construct_static_symbol_records(0x08CFF060), construct_static_symbol_table(0x08CF705C),
// the 94 global symbols below made by Symbol_from_text(global, name), an empty tree at 0x08CFF120 (header 0x08CFF124
// linked to itself) and the destructor 0x08A5BD90 of 0x08CFF110 registered by a tail jump to register_callback_3(object,
// destructor, 0). initialize == 0: destroy_global_symbol_tree(tree, its root +8), the symbols released by Symbol_release in reverse,
// destroy_static_symbol_table(0x08CF705C) and a tail jump to func_08AAD510(0x08CFF060).
GT_FUNCTION(0x08A5BE8Cu, init_or_destroy_static_symbols, Void, (Game &game, u32 initialize, u32 priority)) {
    static constexpr u32 kSymbols[][2] = {
        {table_08CF7054, text_08CAFC54}, {data_08CF7050, text_08CAFC5C}, {data_08CF704C, text_08CAFC60},
        {data_08CF7048, text_08CAFC6C}, {data_08CF7044, text_08CAFC74}, {data_08CF7040, text_08CAFC7C},
        {data_08CF703C, text_08CAFC84}, {data_08CF7038, text_08CAFC8C}, {data_08CF7034, text_08CAFC94},
        {data_08CF7030, text_08CAFCA0}, {data_08CF702C, text_08CAFCB0}, {data_08CF7028, text_08CAFCB8},
        {data_08CF7024, text_08CAFCBC}, {data_08CF7020, text_08CAFCC4}, {data_08CF701C, text_08CAFCCC},
        {data_08CF7018, text_08CAFCD4}, {data_local_variable_attribute, text_08CAFCDC}, {data_08CF7010, text_08CAFCE4},
        {data_08CF700C, text_08CAFCE8}, {table_function_object_symbol, text_08CAFCF0}, {data_08CF7004, text_08CAFCFC},
        {data_08CF7000, text_08CAFD00}, {data_08CF6FFC, text_08CAFD08}, {data_08CF6FF8, text_08CAFD0C},
        {data_08CF6FF4, text_08CAFD14}, {table_module_value, text_08CAFD24}, {table_08CF6FEC, text_08CAFD30},
        {table_method_object_symbol, text_08CAFD38}, {data_08CF6FE4, text_08CAFD40}, {table_08CF6FE0, text_08CAFD48},
        {&g_empty_symbol, text_08CAFD4C}, {data_08CF6FD8, text_08CAFD50}, {&g_hobject_symbol, text_08CAFD5C},
        {table_08CF6FD0, text_08CAFD64}, {data_08CF6FCC, text_08CAFD6C}, {data_08CF6FC8, text_08CAFD74},
        {table_08CF6FC4, text_08CAFD7C}, {table_08CF6FC0, text_08CAFD88}, {table_08CF6FBC, text_08CAFD90},
        {table_08CF6FB8, text_08CAFD98}, {data_08CF6FB4, text_08CAFDA0}, {table_08CF6FB0, text_08CAFDAC},
        {data_08CF6FAC, text_08CAFDB4}, {table_08CF6FA8, text_08CAFDC0}, {data_08CF6FA4, text_08CAFDC8},
        {&g_all_marker_symbol, text_08CAFDD0}, {table_08CF6F9C, text_08CAFDD8}, {data_08CF6F98, text_08CAFDE0},
        {data_08CF6F94, text_08CAFDE8}, {data_08CF6F90, text_08CAFDF0}, {data_08CF6F8C, text_08CAFE00},
        {data_08CF6F88, text_08CAFE10}, {data_08CF6F84, text_08CAFE18}, {data_08CF6F80, text_08CAFE28},
        {data_08CF6F7C, text_08CAFE38}, {data_08CF6F78, text_08CAFE44}, {data_08CF6F74, text_08CAFE4C},
        {data_08CF6F70, text_08CAFE58}, {data_08CF6F6C, text_08CAFE64}, {data_08CF6F68, text_08CAFE6C},
        {data_08CF6F64, text_08CAFE78}, {data_08CF6F60, text_08CAFE7C}, {data_08CF6F5C, text_08CAFE84},
        {data_08CF6F58, text_08CAFE90}, {data_08CF6F54, text_08CAFE98}, {data_08CF6F50, text_08CAFEA0},
        {data_08CF6F4C, text_08CAFEA4}, {data_08CF6F48, text_08CAFEAC}, {data_08CF6F44, text_08CAFEB4},
        {data_08CF6F40, text_08CAFEBC}, {data_08CF6F3C, text_08CAFEC4}, {table_builtin_module, text_08CAFECC},
        {table_attribute_methods, text_08CAFED4}, {data_08CF6F30, text_08CAFEE0}, {data_08CF6F2C, text_08CAFEF0},
        {data_08CF6F28, text_08CAFEFC}, {table_member_registrations, text_08CAFF0C}, {data_08CF6F20, text_08CAFF18},
        {data_08CF6F1C, text_08CAFF24}, {&g_second_symbol_tag, text_08CAFF30}, {&g_method_symbol, text_08CAFF3C},
        {&g_mnode_key, text_08CAFF44}, {table_module_definition, text_08CAFF54}, {&g_hclass_key, text_08CAFF64},
        {&g_first_symbol_tag, text_08CAFF70}, {data_08CF6F00, text_08CAFF80}, {data_08CF6EFC, text_08CAFF88},
        {data_08CF6EF8, text_08CAFF8C}, {data_08CF6EF4, text_08CAFF94}, {data_08CF6EF0, text_08CAFF9C},
        {data_08CF6EEC, text_08CAFFA8}, {data_08CF6EE8, text_08CAFFAC}, {data_08CF6EE4, text_08CAFFB4},
        {data_08CF6EE0, text_08CAFFBC},
    };
    GT_FRAME(0x10u);
    constexpr u32 kTree = &g_thread_object_map;
    if (priority != 0xFFFFu || (initialize != 1u && initialize != 0u)) return;
    if (initialize == 1u) {
        construct_static_symbol_records(game, pointer_cast<Object_08AACE40>(&g_name_registry));
        construct_static_symbol_table(game, pointer_cast<Object_08AAD9C4>(&g_symbol_registry));
        for (const auto &symbol : kSymbols) (void)Symbol_from_text(game, symbol[0], symbol[1]);
        put(game, kTree + 0x10u, kTree + 4u);
        put(game, kTree + 0x14u, 0u);
        put(game, kTree + 4u, 0u);
        put(game, kTree + 8u, 0u);
        put(game, kTree + 0xCu, kTree + 4u);
        { frame.close();
          register_callback_3(game, &g_static_symbol_callback, 0x08A5BD90u, 0u); return; }
    }
    destroy_global_symbol_tree(game, kTree, word(game, kTree + 8u));
    for (std::size_t index = std::size(kSymbols); index-- > 0u;) (void)Symbol_release(game, kSymbols[index][0]);
    destroy_static_symbol_table(game, &g_symbol_registry);
    frame.close();
    func_08AAD510(game, pointer_cast<Object_08AACE40>(&g_name_registry));
}

} // namespace gt::game
