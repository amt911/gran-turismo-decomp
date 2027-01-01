// Functions from 08A64000 on, in address order.
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// take_pending_result(this, holder *out) -> whether a pending result (state +0x50 == 2) was handed out: out takes
// the value +0x4C, which is reset (Holder_make_empty) before run_as_current_until_depth(this, 0); state 1 then runs
// func_08A6158C and func_08A615D4(this, 0).
GT_FUNCTION(0x08A640ECu, take_pending_result, Void, (Game &game, Ptr<Object_08A61584> self, u32 out)) {
    const Ptr<Object_08A61E3C_mine> value = address_of(self->pending_result);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (self->state == 2u) {
        if (out != value) (void)gt_core_holder_reset(game, out, value->f0);
        (void)Holder_make_empty(game, address_of(local_0));
        (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(value), local_0);
        (void)gt_core_holder_destroy(game, &local_0);
        (void)run_as_current_until_depth(game, self, 0u);
    }
    if (self->state == 1u) {
        (void)func_08A6158C(game, self);
        (void)func_08A615D4(game, self, 0u);
    }
}

// 0x08A64198 (a0 = an argument): 0x08A61C18(scope) gives an object (assert 0x08CB02D0 when null), 0x08A640EC(object, a0),
// scope closed.
GT_FUNCTION(0x08A64198u, adhoc_init_25E010_resume, Word, (Game &game, u32 argument_value, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    hThread_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A61584> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    take_pending_result(game, object, argument_value);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x212 (0x08A641F4, a0 = object, a1 = pointer to the source object, a2, a3): 0x08A615D4 / 0x08A61BC0 set the object up
// from sp, the source's virtual +0xD0 runs with the temporary at sp+4, and 0x08A63F1C runs; when the object's +0x50 is
// 1 the two teardown calls follow. v0 = the temporary's destroy.
GT_FUNCTION(0x08A641F4u, call_object_and_resume, Void, (Game &game, Ptr<Object_08A61584> self, Ptr<Object_08A641F4_1> source, u32 arg2, u32 arg3)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    func_08A615D4(game, self, 1u);
    local_0 = self;
    func_08A61BC0(game, &temporary, address_of(local_0));
    const Ptr<Object_08A641F4_object> object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->fD0, {object, address_of(temporary), arg2, arg3});
    run_as_current_until_depth(game, self, 0u);
    if (self->state == 1u) {
        func_08A6158C(game, self);   // a0 = s1 = self (the stale a0 held it too)
        func_08A615D4(game, self, 0u);
    }
    gt_core_holder_destroy(game, &temporary);
}

GT_FUNCTION(0x08A642C8u, adhoc_init_25E010_wrap, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08A641F4_1> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    hThread_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A61584> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    call_object_and_resume(game, object, list, count - 1u, list + 4u);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A64340u, call_in_thread_with_arguments, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08A641F4_1> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    hThread_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A61584> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    call_object_and_resume(game, object, list, count - 1u, list + 4u);
    gt_core_holder_destroy(game, &local_0);
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08A643B8 (a0 = vector, a1 = argument, a2 = index): erases the element at +0x24 by stepping the ring at +0x28
// through its virtual slots; returns 1 when the index was past the end, else runs the erase and returns 0.
GT_FUNCTION(0x08A643B8u, erase_ring_element_at_index, Word, (Game &game, Ptr<Object_08A61584> self, u32 arg1, u32 index)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C22ED8> v1slot = address_of(self->stack);
    const Ptr<Object_08A643B8_first> first = word(game, self->stack.end - 4u);
    const u32 top_status = call_pointer(game, first->method_table->f8, {first}).v0;
    u32 result = 1u;
    bool erased = (top_status == 2u);
    while (!erased) {
        const Ptr<Object_08A643B8_node> node = word(game, v1slot->end - 4u);
        call_pointer(game, node->f0->fC, {node, self});
        call_pointer(game, node->f0->f4, {node});
        const Ptr<Object_08C1FC00_1> newEnd = v1slot->end - 4u;
        const u32 begin = self->stack.begin;
        const u32 count = static_cast<u32>(static_cast<s32>(newEnd - begin) >> 2);
        v1slot->end = newEnd;
        if (!(index < count)) {
            result = 1u;
            break;
        }
        const Ptr<Object_08A643B8_obj> obj = word(game, self->stack.end - 4u);
        const u32 r = call_pointer(game, obj->f0->f8, {obj}).v0;
        if (r == 2u) erased = true;
    }
    if (erased) {
        const Ptr<Object_08A643B8_node_v2> node = word(game, v1slot->end - 4u);
        call_pointer(game, node->f0->fC, {node, self});
        call_pointer(game, node->f0->f4, {node});
        v1slot->end = v1slot->end - 4u;
        const Ptr<Object_08A61DD4_result> pushed = self->cursor + 8u;
        self->cursor = pushed;
        func_08A61584(game, self, arg1);
        result = 0u;
    }
    return result;
}

GT_FUNCTION(0x08A64554u, destroy_shared_symbol_base_object, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD2868;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A64594u, Class_08CD2CF0_destroy_and_free, Void, (Game &game, Ptr<Object_08A64594> self)) {
    constexpr u32 kVtable2CF0 = methods_08CD2CF0;
    self->method_table = kVtable2CF0;
    {
        GT_FRAME(0x10u);
        (void)destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
    }
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A645CCu, Class_08CD2CF0_destroy, Word, (Game &game, Ptr<Object_08A64594> self)) {
    self->method_table = methods_08CD2CF0;
    return destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
}

GT_FUNCTION(0x08A645DCu, func_08A645DC, Word, (Game &game, Ptr<Object_08A64594> self)) {
    self->method_table = methods_08CD2CF0;
    return destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
}

GT_FUNCTION(0x08A64624u, construct_class_08cd2cf0, Word, (Game &game, u32 kState)) {
    const u32 x = kState & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2CF0_construct(game, pointer_cast<Object_08A64594>(object), x);
    return object;
}

GT_FUNCTION(0x08A646A0u, Class_08CD2BB0_destroy_and_free, Void, (Game &game, Ptr<Object_08A63714> self)) {
    self->method_table = pointer_cast<Object_08A68C18_vtable>(methods_08CD2BB0);
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 0xCu);
        destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
    }
    if (false) free_memory(game, self);
    else free_memory_2(game, self);
}

GT_FUNCTION(0x08A646E4u, Class_08CD2BB0_destroy, Word, (Game &game, Ptr<Object_08A63714> self)) {
    self->method_table = pointer_cast<Object_08A68C18_vtable>(methods_08CD2BB0);
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, self + 0xCu);
    }
    return destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
}

GT_FUNCTION(0x08A6471Cu, func_08A6471C, Word, (Game &game, Ptr<Object_08A63714> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08A68C18_vtable>(methods_08CD2BB0);
        gt_core_holder_destroy(game, self + 0xCu);
    }
    return destroy_shared_symbol_base_object(game, self + 0x0u);
}

GT_FUNCTION(0x08A64754u, Class_08CD2BB0_construct, Void, (Game &game, Ptr<Object_08A63714> self, u32 source, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0x14u, source);
            self->method_table = pointer_cast<Object_08A68C18_vtable>(methods_08CD2BB0);
        }
    }
    func_08A90480(game, self + 0xCu, argument_value);
}

GT_FUNCTION(0x08A647A0u, construct_class_08cd2bb0, Word, (Game &game, u32 a, u32 b)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 16u);
    (void)Class_08CD2BB0_construct(game, object, a, b);
    return object;
}

// 0x08A647F4 (76 B): see tail_with_block; tag 0x14, vtable 0x08CD2BB0.
GT_FUNCTION(0x08A647F4u, Class_08CD2BB0_construct_2, Word, (Game &game, Ptr<Object_08A63714> self, u32 src, u32 third)) {
    GT_FRAME(0x10u);
    Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0x14u, src);
    self->method_table = pointer_cast<Object_08A68C18_vtable>(methods_08CD2BB0);
    frame.close();
    return func_08A90480(game, self + 0xCu, third);
}

GT_FUNCTION(0x08A64878u, Class_08CD2B38_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD2B38;
    return destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
}

GT_FUNCTION(0x08A64888u, func_08A64888, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD2B38;
    return destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
}

GT_FUNCTION(0x08A648D0u, construct_class_08cd2b38, Word, (Game &game, u32 kState)) {
    const u32 x = kState & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2B38_construct(game, pointer_cast<u32>(object), x);
    return object;
}

// 0x08A64914 / 0x08A64BC0: base constructor 0x08A644FC with kind 0x11 / 0x02.
GT_FUNCTION(0x08A64914u, Class_08CD2B38_construct_2, Word, (Game &game, Ptr<u32> self, u32 arg)) {
    GT_FRAME(0x10u);
    Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0x11u, arg);
    *self = methods_08CD2B38;
    return methods_08CD2B38;
}

GT_FUNCTION(0x08A6494Cu, Class_08CD2A20_destroy_and_free, Void, (Game &game, Ptr<Object_08A635E0> self)) {
    self->method_table = methods_08CD2A20;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->core_holder));
        destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
    }
    if (false) free_memory(game, self);
    else free_memory_2(game, self);
}

GT_FUNCTION(0x08A64990u, Class_08CD2A20_destroy, Word, (Game &game, Ptr<Object_08A635E0> self)) {
    self->method_table = methods_08CD2A20;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    return destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
}

GT_FUNCTION(0x08A649C8u, func_08A649C8, Word, (Game &game, Ptr<Object_08A635E0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD2A20;
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    return destroy_shared_symbol_base_object(game, self + 0x0u);
}

GT_FUNCTION(0x08A64A00u, Class_08CD2A20_construct, Void, (Game &game, Ptr<Object_08A635E0> self, u32 source, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0xAu, source);
            self->method_table = methods_08CD2A20;
        }
    }
    func_08A90480(game, address_of(self->core_holder), argument_value);
}

GT_FUNCTION(0x08A64A4Cu, construct_class_08cd2a20, Word, (Game &game, u32 a, u32 b)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A635E0> object = allocate_memory_16(game, 16u);
    (void)Class_08CD2A20_construct(game, object, a, b);
    return object;
}

// 0x08A64AA0 (76 B): see tail_with_block; tag 0xA, vtable 0x08CD2A20.
GT_FUNCTION(0x08A64AA0u, Class_08CD2A20_construct_2, Word, (Game &game, Ptr<Object_08A635E0> self, u32 src, u32 third)) {
    GT_FRAME(0x10u);
    Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0x0Au, src);
    self->method_table = methods_08CD2A20;
    frame.close();
    return func_08A90480(game, address_of(self->core_holder), third);
}

GT_FUNCTION(0x08A64AECu, Class_08CD28E0_destroy_and_free, Void, (Game &game, Ptr<Object_08A64AEC> self)) {
    constexpr u32 kVtable28E0 = methods_08CD28E0;
    self->method_table = kVtable28E0;
    {
        GT_FRAME(0x10u);
        (void)destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
    }
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A64B24u, Class_08CD28E0_destroy, Word, (Game &game, Ptr<Object_08A64AEC> self)) {
    self->method_table = methods_08CD28E0;
    return destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
}

GT_FUNCTION(0x08A64B34u, func_08A64B34, Word, (Game &game, Ptr<Object_08A64AEC> self)) {
    self->method_table = methods_08CD28E0;
    return destroy_shared_symbol_base_object(game, pointer_cast<Object_08A619C8>(self));
}

GT_FUNCTION(0x08A64B7Cu, construct_class_08cd28e0, Word, (Game &game, u32 kState)) {
    const u32 x = kState & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD28E0_construct(game, pointer_cast<Object_08A64AEC>(object), x);
    return object;
}

GT_FUNCTION(0x08A64BC0u, Class_08CD28E0_construct_2, Word, (Game &game, Ptr<Object_08A64AEC> self, u32 arg)) {
    GT_FRAME(0x10u);
    Class_08CD2868_construct(game, pointer_cast<Object_08A644FC>(self), 0x02u, arg);
    self->method_table = methods_08CD28E0;
    return methods_08CD28E0;
}

GT_FUNCTION(0x08A64BF8u, Class_08CD2868_destroy, Word, (Game &game, Ptr<Object_08A644FC> self)) {
    self->method_table = methods_08CD2868;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

// vtable 0x08CD2868, the member at +8 built by 0x08A69D68, vtable 0x08CD3638, then a tail call to
// 0x08A5BB84(self, 0xC).
GT_FUNCTION(0x08A64C38u, Class_08CD2868_destroy_and_free, Void, (Game &game, Ptr<Object_08A644FC> self)) {
    constexpr u32 kVtable = methods_08CD2868;
    constexpr u32 kBaseVtable = methods_08CD3638;
    {
        GT_FRAME(0x10u);
        self->method_table = kVtable;
        Symbol_release(game, address_of(self->symbol));
        self->method_table = kBaseVtable;
    }
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A64CC8u, create_word_value_with_initial_value, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2890_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A64D0Cu, func_08A64D0C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A64D1Cu, func_08A64D1C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

// func_08A619C8 with other constants:
GT_FUNCTION(0x08A64D2Cu, func_08A64D2C, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A64DF4u, func_08A64DF4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A64E04u, func_08A64E04, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A64E14u, func_08A64E14, Word, (Game &game)) {
    return func_08A64E04(game, &g_08CFF288);
}

GT_FUNCTION(0x08A64E20u, func_08A64E20, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// Class_08CD2958_construct_2 with other constants:
GT_FUNCTION(0x08A64E34u, Class_08CD2908_construct, Word, (Game &game, Ptr<Object_08A622CC> self, u32 src)) {
    put8(game, self + 4u, 3u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2908;
    self->f4 = old & 0xFFu;
    return copy_construct_symbol_vector(game, address_of(self->symbol), src);
}

// 0x08A64E60: tag 3, vtable 0x08CD2908, then copy_construct_symbol_vector on the object + 8.
GT_FUNCTION(0x08A64E60u, Class_08CD2908_construct_2, Void, (Game &game, Ptr<Object_08A622CC> self, u32 src)) {
    put8(game, self + 4u, 0x3u);      // sb: the 0x3u byte
              // the address, loaded before it is stored
    self->method_table = methods_08CD2908;        // 0x08CD2908u word at +0
    self->f4 = 0x3u;      // the word +4 reloaded with its upper 24 bits cleared (`ins a2, zero, 8, 24`)
    copy_construct_symbol_vector(game, address_of(self->symbol), src);
}

GT_FUNCTION(0x08A64E8Cu, construct_class_08cd2908, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A622CC> object = allocate_memory_16(game, 20u);
    (void)Class_08CD2908_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A64ED0u, destroy_class_08cd2908, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2908;
    destroy_symbol_vector(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A64F10u, Class_08CD2908_destroy, Word, (Game &game, Ptr<Object_08A622CC> self)) {
    self->method_table = methods_08CD2908;
    {
        GT_FRAME(0x10u);
        destroy_symbol_vector(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A64F50u, Class_08CD2908_destroy_and_free, Void, (Game &game, Ptr<Object_08A622CC> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2908;
    {
        GT_FRAME(0x10u);
        (void)destroy_symbol_vector(game, address_of(self->symbol));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A64F98u, Class_08CD2930_construct, Word, (Game &game, Ptr<Object_08A623B8> self, Ptr<u32> source)) {
    put8(game, self + 4u, 4u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2930;
    self->f4 = old & 0xFFu;
    return Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A64FF0u, create_other_table_value_case_four, Word, (Game &game, u32 kOther)) {
    const Ptr<u32> x = kOther & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2930_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65034u, func_08A65034, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2930;
    Symbol_release(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65074u, Class_08CD2930_destroy, Word, (Game &game, Ptr<Object_08A623B8> self)) {
    self->method_table = methods_08CD2930;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A650B4u, Class_08CD2930_destroy_and_free, Void, (Game &game, Ptr<Object_08A623B8> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2930;
    {
        GT_FRAME(0x10u);
        (void)Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A650FCu, Class_08CD2958_construct, Word, (Game &game, Ptr<Object_08A62468> self, Ptr<u32> source)) {
    put8(game, self + 4u, 5u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2958;
    self->f4 = old & 0xFFu;
    return Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A65128u, Class_08CD2958_construct_2, Void, (Game &game, Ptr<Object_08A62468> self, Ptr<u32> source)) {
    put8(game, self + 4u, 5u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2958;
    self->f4 = old & 0xFFu;
    Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A65154u, create_other_table_value_case_five, Word, (Game &game, u32 kOther)) {
    const Ptr<u32> x = kOther & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A62468> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2958_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65198u, func_08A65198, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2958;
    Symbol_release(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A651D8u, Class_08CD2958_destroy, Word, (Game &game, Ptr<Object_08A62468> self)) {
    self->method_table = methods_08CD2958;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65218u, Class_08CD2958_destroy_and_free, Void, (Game &game, Ptr<Object_08A62468> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2958;
    {
        GT_FRAME(0x10u);
        (void)Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

// Class_08CD2980_construct_2 with other constants:
GT_FUNCTION(0x08A65260u, Class_08CD2980_construct, Word, (Game &game, Ptr<Object_08A61644> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(6u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2980;
    return methods_08CD2980;
}

GT_FUNCTION(0x08A65288u, Class_08CD2980_construct_2, Void, (Game &game, Ptr<Object_08A61644> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(6u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2980;
}

// `new` script values (12 bytes unless noted): func_08A652B0 (Class_08CD2980_construct_2), func_08A6598C,
// create_24_byte_object (24), func_08A66548, construct_class_08cd2908 (20), create_other_table_value_case_five, func_08A68310, func_08A67EBC,
// func_08A65BE4, func_08A65A54, construct_class_08cd28e0, func_08A66AFC, construct_class_08cd2bd8 (20), construct_class_08cd2cf0,
// func_08A65B1C, func_08A66998, func_08A689EC, func_08A66750, func_08A67270, create_other_table_value_case_four,
// func_08A67C80, func_08A68B7C (a bool); each constructor sits right before its factory.
GT_FUNCTION(0x08A652B0u, func_08A652B0, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A61644> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2980_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A652F4u, func_08A652F4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65304u, func_08A65304, Word, (Game &game, Ptr<Object_08A61644> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65314u, func_08A65314, Void, (Game &game, Ptr<Object_08A61644> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// `new` objects with arguments: create_28_byte_object(a, b) (28 bytes, Class_08CD29A8_construct_2), func_08A679E4(a, flag)
// (16, Class_08CD2F98_construct_2), create_28_byte_object_2(a, b, c) (28, Class_08CD2A48_construct_2).
GT_FUNCTION(0x08A653F0u, create_28_byte_object, Word, (Game &game, u32 a, u32 b)) {
    {
        std::initializer_list<u32> args = {a, b};
        GT_FRAME(0x10u);
        const Ptr<Object_08A63714> object = allocate_memory_16(game, 28u);
        u32 regs[4]{object, 0u, 0u, 0u};
        unsigned n = 1u;
        for (const u32 value : args) regs[n++] = value;
        (void)Class_08CD29A8_construct_2(game, regs[0], regs[1], regs[2]);
        return object;
    }
}

// func_08A65584() -> the function-local static at 0x08CFF290 (Class_08CD29D0_construct_2 / func_08A65610).
GT_FUNCTION(0x08A65584u, func_08A65584, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF268);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF268)) != 0u) {
            (void)Class_08CD29D0_construct_2(game, &g_08CFF290);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF268));
            (void)libc_atexit(game, 0x08A65610u);
        }
    }
    return &g_08CFF290;
}

GT_FUNCTION(0x08A655F0u, func_08A655F0, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65600u, func_08A65600, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65610u, func_08A65610, Word, (Game &game)) {
    return func_08A65600(game, &g_08CFF290);
}

GT_FUNCTION(0x08A6561Cu, func_08A6561C, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// create_float_value(x) -> a new 12-byte script value Class_08CD29F8_construct_2(object, x) builds from the float x.
GT_FUNCTION(0x08A65680u, create_float_value, Word, (Game &game, float x)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD29F8_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A656C4u, func_08A656C4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A656D4u, func_08A656D4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A656E4u, func_08A656E4, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A657E0u, create_28_byte_object_2, Word, (Game &game, u32 a, u32 b, u32 c)) {
    {
        std::initializer_list<u32> args = {a, b, c};
        GT_FRAME(0x20u);
        const Ptr<Object_08A63714> object = allocate_memory_16(game, 28u);
        u32 regs[4]{object, 0u, 0u, 0u};
        unsigned n = 1u;
        for (const u32 value : args) regs[n++] = value;
        (void)Class_08CD2A48_construct_2(game, regs[0], regs[1], regs[2], regs[3]);
        return object;
    }
}

GT_FUNCTION(0x08A6593Cu, Class_08CD2A70_construct, Word, (Game &game, Ptr<Object_08A6166C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(12u));
    const u32 low = self->f4 & 0xFFu;
    self->integer_value.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2A70;
    return methods_08CD2A70;
}

GT_FUNCTION(0x08A65964u, Class_08CD2A70_construct_2, Void, (Game &game, Ptr<Object_08A6166C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(12u));
    const u32 low = self->f4 & 0xFFu;
    self->integer_value.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2A70;
}

GT_FUNCTION(0x08A6598Cu, func_08A6598C, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A6166C> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2A70_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A659D0u, func_08A659D0, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A659E0u, func_08A659E0, Word, (Game &game, Ptr<Object_08A6166C> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A659F0u, func_08A659F0, Void, (Game &game, Ptr<Object_08A6166C> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A65A04u, Class_08CD2A98_construct, Word, (Game &game, Ptr<Object_08A6167C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(13u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2A98;
    return methods_08CD2A98;
}

GT_FUNCTION(0x08A65A2Cu, Class_08CD2A98_construct_2, Void, (Game &game, Ptr<Object_08A6167C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(13u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2A98;
}

GT_FUNCTION(0x08A65A54u, func_08A65A54, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A6167C> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2A98_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65A98u, func_08A65A98, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65AA8u, func_08A65AA8, Word, (Game &game, Ptr<Object_08A6167C> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65AB8u, func_08A65AB8, Void, (Game &game, Ptr<Object_08A6167C> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A65ACCu, Class_08CD2AC0_construct, Word, (Game &game, Ptr<Object_08A6168C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(14u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2AC0;
    return methods_08CD2AC0;
}

GT_FUNCTION(0x08A65AF4u, Class_08CD2AC0_construct_2, Void, (Game &game, Ptr<Object_08A6168C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(14u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2AC0;
}

GT_FUNCTION(0x08A65B1Cu, func_08A65B1C, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A6168C> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2AC0_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65B60u, func_08A65B60, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65B70u, func_08A65B70, Word, (Game &game, Ptr<Object_08A6168C> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65B80u, func_08A65B80, Void, (Game &game, Ptr<Object_08A6168C> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A65B94u, Class_08CD2AE8_construct, Word, (Game &game, Ptr<Object_08A6169C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(15u));
    const u32 low = self->f4 & 0xFFu;
    self->target_index.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2AE8;
    return methods_08CD2AE8;
}

GT_FUNCTION(0x08A65BBCu, Class_08CD2AE8_construct_2, Void, (Game &game, Ptr<Object_08A6169C> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(15u));
    const u32 low = self->f4 & 0xFFu;
    self->target_index.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2AE8;
}

GT_FUNCTION(0x08A65BE4u, func_08A65BE4, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A6169C> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2AE8_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65C28u, func_08A65C28, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65C38u, func_08A65C38, Word, (Game &game, Ptr<Object_08A6169C> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65C48u, func_08A65C48, Void, (Game &game, Ptr<Object_08A6169C> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A65C5Cu, Class_08CD2B10_construct, Word, (Game &game, Ptr<Object_08A616AC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(16u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2B10;
    return methods_08CD2B10;
}

GT_FUNCTION(0x08A65C84u, Class_08CD2B10_construct_2, Void, (Game &game, Ptr<Object_08A616AC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(16u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2B10;
}

GT_FUNCTION(0x08A65CACu, func_08A65CAC, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A616AC> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2B10_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65CF0u, func_08A65CF0, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65D00u, func_08A65D00, Word, (Game &game, Ptr<Object_08A616AC> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65D10u, func_08A65D10, Void, (Game &game, Ptr<Object_08A616AC> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A65D24u, Class_08CD2B60_construct, Word, (Game &game, Ptr<Object_08A616BC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(18u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2B60;
    return methods_08CD2B60;
}

GT_FUNCTION(0x08A65D4Cu, Class_08CD2B60_construct_2, Void, (Game &game, Ptr<Object_08A616BC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(18u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2B60;
}

GT_FUNCTION(0x08A65D74u, func_08A65D74, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A616BC> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2B60_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65DB8u, func_08A65DB8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65DC8u, func_08A65DC8, Word, (Game &game, Ptr<Object_08A616BC> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65DD8u, func_08A65DD8, Void, (Game &game, Ptr<Object_08A616BC> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A65DECu, Class_08CD2B88_construct, Word, (Game &game, Ptr<Object_08A616CC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(64u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2B88;
    return methods_08CD2B88;
}

GT_FUNCTION(0x08A65E14u, Class_08CD2B88_construct_2, Void, (Game &game, Ptr<Object_08A616CC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(64u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2B88;
}

GT_FUNCTION(0x08A65E3Cu, func_08A65E3C, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A616CC> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2B88_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65E80u, func_08A65E80, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65E90u, func_08A65E90, Word, (Game &game, Ptr<Object_08A616CC> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65EA0u, func_08A65EA0, Void, (Game &game, Ptr<Object_08A616CC> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A65EB4u, Class_08CD2BD8_construct, Word, (Game &game, Ptr<Object_08A616DC> self, u32 src)) {
    put8(game, self + 4u, 21u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2BD8;
    self->f4 = old & 0xFFu;
    return copy_construct_symbol_vector(game, address_of(self->symbol), src);
}

// 0x08A65EE0: tag 0x15, vtable 0x08CD2BD8, then copy_construct_symbol_vector on the object + 8.
GT_FUNCTION(0x08A65EE0u, Class_08CD2BD8_construct_2, Void, (Game &game, Ptr<Object_08A616DC> self, u32 src)) {
    put8(game, self + 4u, 0x15u);      // sb: the 0x15u byte
              // the address, loaded before it is stored
    self->method_table = methods_08CD2BD8;        // 0x08CD2BD8u word at +0
    self->f4 = 0x15u;      // the word +4 reloaded with its upper 24 bits cleared (`ins a2, zero, 8, 24`)
    copy_construct_symbol_vector(game, address_of(self->symbol), src);
}

GT_FUNCTION(0x08A65F0Cu, construct_class_08cd2bd8, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A616DC> object = allocate_memory_16(game, 20u);
    (void)Class_08CD2BD8_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A65F50u, destroy_class_08cd2bd8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2BD8;
    destroy_symbol_vector(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65F90u, Class_08CD2BD8_destroy, Word, (Game &game, Ptr<Object_08A616DC> self)) {
    self->method_table = methods_08CD2BD8;
    {
        GT_FRAME(0x10u);
        destroy_symbol_vector(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A65FD0u, Class_08CD2BD8_destroy_and_free, Void, (Game &game, Ptr<Object_08A616DC> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2BD8;
    {
        GT_FRAME(0x10u);
        (void)destroy_symbol_vector(game, address_of(self->symbol));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

// func_08A66060() -> a new 8-byte object constructed by Class_08CD2C00_construct_2.
GT_FUNCTION(0x08A66060u, func_08A66060, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 8u);
    (void)Class_08CD2C00_construct_2(game, object);
    return object;
}

GT_FUNCTION(0x08A66094u, func_08A66094, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A660A4u, func_08A660A4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A660B4u, func_08A660B4, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A6617Cu, func_08A6617C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6618Cu, func_08A6618C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6619Cu, func_08A6619C, Word, (Game &game)) {
    return func_08A6618C(game, &g_08CFF298);
}

GT_FUNCTION(0x08A661A8u, func_08A661A8, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A66270u, func_08A66270, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66280u, func_08A66280, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66290u, func_08A66290, Word, (Game &game)) {
    return func_08A66280(game, &g_08CFF2A0);
}

GT_FUNCTION(0x08A6629Cu, func_08A6629C, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A662B0u, Class_08CD2C78_construct, Word, (Game &game, Ptr<Object_08A616FC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(25u));
    const u32 low = self->f4 & 0xFFu;
    self->count.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2C78;
    return methods_08CD2C78;
}

GT_FUNCTION(0x08A662D8u, Class_08CD2C78_construct_2, Void, (Game &game, Ptr<Object_08A616FC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(25u));
    const u32 low = self->f4 & 0xFFu;
    self->count.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2C78;
}

GT_FUNCTION(0x08A66300u, func_08A66300, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A616FC> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2C78_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A66344u, func_08A66344, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66354u, func_08A66354, Word, (Game &game, Ptr<Object_08A616FC> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66364u, func_08A66364, Void, (Game &game, Ptr<Object_08A616FC> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// func_08A663C0() -> a new 8-byte object constructed by Class_08CD2CA0_construct_2.
GT_FUNCTION(0x08A663C0u, func_08A663C0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 8u);
    (void)Class_08CD2CA0_construct_2(game, object);
    return object;
}

GT_FUNCTION(0x08A663F4u, func_08A663F4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66404u, func_08A66404, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66414u, func_08A66414, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A66428u, Class_08CD2CC8_construct, Word, (Game &game, Ptr<Object_08A61714> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(27u));
    const u32 low = self->f4 & 0xFFu;
    self->f8 = value;
    self->f4 = low;
    self->method_table = methods_08CD2CC8;
    return methods_08CD2CC8;
}

GT_FUNCTION(0x08A66450u, Class_08CD2CC8_construct_2, Void, (Game &game, Ptr<Object_08A61714> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(27u));
    const u32 low = self->f4 & 0xFFu;
    self->f8 = value;
    self->f4 = low;
    self->method_table = methods_08CD2CC8;
}

GT_FUNCTION(0x08A66478u, func_08A66478, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A61714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2CC8_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A664BCu, func_08A664BC, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A664CCu, func_08A664CC, Word, (Game &game, Ptr<Object_08A61714> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A664DCu, func_08A664DC, Void, (Game &game, Ptr<Object_08A61714> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A664F0u, Class_08CD2D18_construct, Word, (Game &game, Ptr<Object_08A61740> self, Ptr<u32> source)) {
    put8(game, self + 4u, 29u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2D18;
    self->f4 = old & 0xFFu;
    return String_copy(game, self + 8u, source);
}

GT_FUNCTION(0x08A66548u, func_08A66548, Word, (Game &game, u32 initial_value)) {
    const Ptr<u32> x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2D18_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A6658Cu, func_08A6658C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x20u);
    {
        const u32 link = self->symbol;
        const u32 node = link - 0xCu;
        self->method_table = methods_08CD2D18;
        if (node != &g_empty_string_sentinel) {
            const s32 status = static_cast<s32>(exchange_and_add(game, link - 4u, 0xFFFFFFFFu));
            if (status <= 0) String_free_block(game, node);
        }
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66700u, Class_08CD2D40_construct, Word, (Game &game, Ptr<Object_08A61750> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(30u));
    const u32 low = self->f4 & 0xFFu;
    self->count.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2D40;
    return methods_08CD2D40;
}

GT_FUNCTION(0x08A66728u, Class_08CD2D40_construct_2, Void, (Game &game, Ptr<Object_08A61750> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(30u));
    const u32 low = self->f4 & 0xFFu;
    self->count.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2D40;
}

GT_FUNCTION(0x08A66750u, func_08A66750, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A61750> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2D40_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A66794u, func_08A66794, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A667A4u, func_08A667A4, Word, (Game &game, Ptr<Object_08A61750> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A667B4u, func_08A667B4, Void, (Game &game, Ptr<Object_08A61750> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A66810u, func_08A66810, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> block = allocate_memory_16(game, 8u);
    Class_08CD2D68_construct_2(game, block);
    return block;
}

GT_FUNCTION(0x08A66844u, func_08A66844, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66854u, func_08A66854, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66864u, func_08A66864, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A66878u, Class_08CD2D90_construct, Word, (Game &game, Ptr<Object_08A61768> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(32u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2D90;
    return methods_08CD2D90;
}

GT_FUNCTION(0x08A668A0u, Class_08CD2D90_construct_2, Void, (Game &game, Ptr<Object_08A61768> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(32u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.f0 = value;
    self->f4 = low;
    self->method_table = methods_08CD2D90;
}

// func_08A668C8(x) -> a new 12-byte object (allocate_memory_16) constructed by Class_08CD2D90_construct_2(object, x).
GT_FUNCTION(0x08A668C8u, func_08A668C8, Word, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A61768> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2D90_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A6690Cu, func_08A6690C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6691Cu, func_08A6691C, Word, (Game &game, Ptr<Object_08A61768> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6692Cu, func_08A6692C, Void, (Game &game, Ptr<Object_08A61768> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A66940u, Class_08CD2DB8_construct, Word, (Game &game, Ptr<Object_08A626F8> self, Ptr<u32> source)) {
    put8(game, self + 4u, 33u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2DB8;
    self->f4 = old & 0xFFu;
    return Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A66998u, func_08A66998, Word, (Game &game, u32 kOther)) {
    const Ptr<u32> x = kOther & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2DB8_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A669DCu, func_08A669DC, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2DB8;
    Symbol_release(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66A1Cu, Class_08CD2DB8_destroy, Word, (Game &game, Ptr<Object_08A626F8> self)) {
    self->method_table = methods_08CD2DB8;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66A5Cu, Class_08CD2DB8_destroy_and_free, Void, (Game &game, Ptr<Object_08A626F8> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2DB8;
    {
        GT_FRAME(0x10u);
        (void)Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A66AA4u, Class_08CD2DE0_construct, Word, (Game &game, Ptr<Object_08A627A8> self, Ptr<u32> source)) {
    put8(game, self + 4u, 34u);
    const u32 old = self->header;
    self->method_table = methods_08CD2DE0;
    self->header = old & 0xFFu;
    return Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A66AFCu, func_08A66AFC, Word, (Game &game, u32 kOther)) {
    const Ptr<u32> x = kOther & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A627A8> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2DE0_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A66B40u, func_08A66B40, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2DE0;
    Symbol_release(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66B80u, Class_08CD2DE0_destroy, Word, (Game &game, Ptr<Object_08A627A8> self)) {
    self->method_table = methods_08CD2DE0;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66BC0u, Class_08CD2DE0_destroy_and_free, Void, (Game &game, Ptr<Object_08A627A8> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2DE0;
    {
        GT_FRAME(0x10u);
        (void)Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A66C08u, Class_08CD2E08_construct, Word, (Game &game, Ptr<Object_08A61778> self, u32 src)) {
    put8(game, self + 4u, 35u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2E08;
    self->f4 = old & 0xFFu;
    return copy_construct_symbol_vector(game, address_of(self->symbol_vector), src);
}

// ---- 0x08A66C60 ----
// 0x08A5BC14(0x14) (an allocator: 0x08B2B4D8(0x10, 0x14)) answers an object, 0x08A66C34(object, a0) builds it, and the
// object itself is returned.
GT_FUNCTION(0x08A66C60u, construct_class_08cd2e08, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 0x14u);
    Class_08CD2E08_construct_2(game, object, self);
    return object;
}

GT_FUNCTION(0x08A66CA4u, destroy_class_08cd2e08, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2E08;
    destroy_symbol_vector(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66CE4u, Class_08CD2E08_destroy, Word, (Game &game, Ptr<Object_08A61778> self)) {
    self->method_table = methods_08CD2E08;
    {
        GT_FRAME(0x10u);
        destroy_symbol_vector(game, address_of(self->symbol_vector));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

// 0x08A66D6C (a0 = object): byte +4 = 0x24, *object = 0x08CD2E30, the word at +4 keeps only its low byte; calls 0x08A75D04(object + 8),
// then word +0x14 = 0. v0 = the call's result.
GT_FUNCTION(0x08A66D6Cu, Class_08CD2E30_construct, Word, (Game &game, Ptr<Object_08A66D6C> self, u32 src)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        put8(game, self + 4u, 0x24u);
        const u32 flags = static_cast<u8>(self->flags);  // ins: keeps the low byte, clears bits 8..31
        self->method_table = methods_08CD2E30;
        self->flags = flags;
        result = copy_construct_symbol_vector(game, address_of(self->f8), src);
        put(game, self + 0x14u, 0u);
    }
    return result;
}

GT_FUNCTION(0x08A66E04u, create_24_byte_object, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A66D6C> object = allocate_memory_16(game, 24u);
    (void)Class_08CD2E30_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A66E48u, destroy_class_08cd2e30, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2E30;
    destroy_symbol_vector(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66E88u, Class_08CD2E30_destroy, Word, (Game &game, Ptr<Object_08A66D6C> self)) {
    self->method_table = methods_08CD2E30;
    {
        GT_FRAME(0x10u);
        destroy_symbol_vector(game, address_of(self->f8));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66EC8u, Class_08CD2E30_destroy_and_free, Void, (Game &game, Ptr<Object_08A66D6C> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2E30;
    {
        GT_FRAME(0x10u);
        (void)destroy_symbol_vector(game, address_of(self->f8));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A66F10u, Class_08CD2E58_construct, Word, (Game &game, Ptr<Object_08A617BC> self, u32 src)) {
    put8(game, self + 4u, 37u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2E58;
    self->f4 = old & 0xFFu;
    return copy_construct_symbol_vector(game, address_of(self->symbol), src);
}

// 0x08AC3340: the object held by the global 0x08CFFCB0; zero answers v0 = 0 and returns, otherwise
// the global is cleared in the `j`'s delay slot and the object goes to 0x08AC3324.
// 0x08B0B34C (a0 = holder, src = output, a2 = second output): v0 = 0; a null word at +4 returns,
// otherwise 0x08B0B2E0(member, src, a2), which writes the +4 word at src and (when not null) the +8
// word at a2.
// 0x088E46BC (a0 = pointer to the object): the object's vtable slot 0x7C, called with the object as
// a0, a2 = a3 = t0 = 0 and t1 = -1; v0 is the vtable word the asm loads.
// 0x08A66F3C (a0 = object): tag byte 0x25 at +4, vtable 0x08CD2E58 at +0, the tag word reloaded and
// its upper three bytes cleared by `ins`, then 0x08A75D04(object + 8, src).
GT_FUNCTION(0x08A66F3Cu, Class_08CD2E58_construct_2, Void, (Game &game, Ptr<Object_08A617BC> self, u32 src)) {
    put8(game, self + 4u, 0x25u);
    self->method_table = methods_08CD2E58;
    self->f4 = 0x25u;  // the word reloaded with only its low byte kept
    copy_construct_symbol_vector(game, address_of(self->symbol), src);
}

// construct_class_08cd2e58(arg) -> a new 0x14-byte object constructed with arg (Class_08CD2E58_construct_2).
GT_FUNCTION(0x08A66F68u, construct_class_08cd2e58, Word, (Game &game, u32 arg)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A617BC> object = allocate_memory_16(game, 0x14u);
    (void)Class_08CD2E58_construct_2(game, object, arg);
    return object;
}

GT_FUNCTION(0x08A66FACu, destroy_class_08cd2e58, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2E58;
    destroy_symbol_vector(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A66FECu, Class_08CD2E58_destroy, Word, (Game &game, Ptr<Object_08A617BC> self)) {
    self->method_table = methods_08CD2E58;
    {
        GT_FRAME(0x10u);
        destroy_symbol_vector(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6702Cu, Class_08CD2E58_destroy_and_free, Void, (Game &game, Ptr<Object_08A617BC> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2E58;
    {
        GT_FRAME(0x10u);
        (void)destroy_symbol_vector(game, address_of(self->symbol));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

// create_24_byte_object_2(arg) -> a new 0x18-byte object constructed with arg (Class_08CD2E80_construct_2).
GT_FUNCTION(0x08A6710Cu, create_24_byte_object_2, Word, (Game &game, u32 arg)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A67074> object = allocate_memory_16(game, 0x18u);
    (void)Class_08CD2E80_construct_2(game, object, arg);
    return object;
}

GT_FUNCTION(0x08A67150u, destroy_class_08cd2e80, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2E80;
    destroy_symbol_vector(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67190u, Class_08CD2E80_destroy, Word, (Game &game, Ptr<Object_08A67074> self)) {
    self->method_table = methods_08CD2E80;
    {
        GT_FRAME(0x10u);
        destroy_symbol_vector(game, address_of(self->f8));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

// Deleting destructors of script values: Class_08CD2E80_destroy_and_free / Class_08CD2E30_destroy_and_free (24 bytes), Class_08CD2E58_destroy_and_free /
// Class_08CD2908_destroy_and_free / Class_08CD2BD8_destroy_and_free (20), over destroy_symbol_vector; Class_08CD2958_destroy_and_free / Class_08CD2DE0_destroy_and_free / Class_08CD2DB8_destroy_and_free
// (12) over Symbol_release.
GT_FUNCTION(0x08A671D0u, Class_08CD2E80_destroy_and_free, Void, (Game &game, Ptr<Object_08A67074> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2E80;
    {
        GT_FRAME(0x10u);
        (void)destroy_symbol_vector(game, address_of(self->f8));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A67218u, Class_08CD2EA8_construct, Word, (Game &game, Ptr<Object_08A61800> self, Ptr<u32> source)) {
    put8(game, self + 4u, 39u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2EA8;
    self->f4 = old & 0xFFu;
    return String_copy(game, self + 8u, source);
}

// 0x08A67244: tag 0x27, vtable 0x08CD2EA8, tail call String_copy.
GT_FUNCTION(0x08A67244u, Class_08CD2EA8_construct_2, Void, (Game &game, Ptr<Object_08A61800> self, Ptr<u32> source)) {
    put8(game, self + 0x4u, 0x27u);
    self->method_table = methods_08CD2EA8;
    self->f4 = 0x27u;
    String_copy(game, self + 0x8u, source);
}

GT_FUNCTION(0x08A67270u, func_08A67270, Word, (Game &game, u32 initial_value)) {
    const Ptr<u32> x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A61800> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2EA8_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A672B4u, func_08A672B4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x20u);
    {
        const u32 link = self->symbol;
        const u32 node = link - 0xCu;
        self->method_table = methods_08CD2EA8;
        if (node != &g_empty_string_sentinel) {
            const s32 status = static_cast<s32>(exchange_and_add(game, link - 4u, 0xFFFFFFFFu));
            if (status <= 0) String_free_block(game, node);
        }
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67428u, Class_08CD2ED0_construct, Word, (Game &game, Ptr<Object_08A63848> self, u32 source)) {
    put8(game, self + 4u, 40u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2ED0;
    self->f4 = old & 0xFFu;
    return func_08A90480(game, address_of(self->source_holder), source);
}

// 0x08A67454: tag 0x28, vtable 0x08CD2ED0, tail call func_08A90480.
GT_FUNCTION(0x08A67454u, Class_08CD2ED0_construct_2, Void, (Game &game, Ptr<Object_08A63848> self, u32 source)) {
    put8(game, self + 0x4u, 0x28u);
    self->method_table = methods_08CD2ED0;
    self->f4 = 0x28u;
    func_08A90480(game, address_of(self->source_holder), source);
}

GT_FUNCTION(0x08A67480u, func_08A67480, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63848> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2ED0_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A674C4u, func_08A674C4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2ED0;
    gt_core_holder_destroy(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67504u, Class_08CD2ED0_destroy, Word, (Game &game, Ptr<Object_08A63848> self)) {
    self->method_table = methods_08CD2ED0;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->source_holder));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

// Class_08CD2ED0_destroy_and_free: deleting destructor of a 12-byte script value holding a value (vtable 0x08CD2ED0).
GT_FUNCTION(0x08A67544u, Class_08CD2ED0_destroy_and_free, Void, (Game &game, Ptr<Object_08A63848> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2ED0;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->source_holder));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A6758Cu, Class_08CD2EF8_construct, Word, (Game &game, Ptr<Object_08A61EDC> self, u32 source)) {
    put8(game, self + 4u, 41u);
    const u32 old = self->f4;
    self->method_table = methods_08CD2EF8;
    self->f4 = old & 0xFFu;
    return func_08A90480(game, address_of(self->owner), source);
}

// func_08A675E4(x) -> a new 12-byte Class_08CD2EF8_construct_2(x) (allocate_memory_16).
GT_FUNCTION(0x08A675E4u, func_08A675E4, Word, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2EF8_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A67628u, func_08A67628, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD2EF8;
    gt_core_holder_destroy(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67668u, Class_08CD2EF8_destroy, Word, (Game &game, Ptr<Object_08A61EDC> self)) {
    self->method_table = methods_08CD2EF8;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->owner));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

// Class_08CD2EF8_destroy_and_free(this): deleting destructor — vtable 0x08CD2EF8, the holder +0x8, base vtable 0x08CD3638,
// 12 bytes (free_memory_2).
GT_FUNCTION(0x08A676A8u, Class_08CD2EF8_destroy_and_free, Void, (Game &game, Ptr<Object_08A61EDC> self)) {
    self->method_table = methods_08CD2EF8;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->owner));
    }
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A676F0u, Class_08CD2F20_construct, Word, (Game &game, Ptr<Object_08A61810> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(42u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2F20;
    return methods_08CD2F20;
}

GT_FUNCTION(0x08A67718u, Class_08CD2F20_construct_2, Void, (Game &game, Ptr<Object_08A61810> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(42u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2F20;
}

GT_FUNCTION(0x08A67740u, func_08A67740, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A61810> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2F20_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A67784u, func_08A67784, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67794u, func_08A67794, Word, (Game &game, Ptr<Object_08A61810> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A677A4u, func_08A677A4, Void, (Game &game, Ptr<Object_08A61810> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A67810u, func_08A67810, Word, (Game &game, u32 a, u32 b)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A61820> object = allocate_memory_16(game, 16u);
    (void)Class_08CD2F48_construct_2(game, object, 0u, a, b);
    return object;
}

GT_FUNCTION(0x08A67864u, func_08A67864, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67874u, func_08A67874, Word, (Game &game, Ptr<Object_08A61820> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67884u, func_08A67884, Void, (Game &game, Ptr<Object_08A61820> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// func_08A678E0() -> the function-local static at 0x08CFF2A8 (Class_08CD2F70_construct_2 / func_08A6796C).
GT_FUNCTION(0x08A678E0u, func_08A678E0, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF250);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF250)) != 0u) {
            (void)Class_08CD2F70_construct_2(game, &g_08CFF2A8);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF250));
            (void)libc_atexit(game, 0x08A6796Cu);
        }
    }
    return &g_08CFF2A8;
}

GT_FUNCTION(0x08A6794Cu, func_08A6794C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6795Cu, func_08A6795C, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A6796Cu, func_08A6796C, Word, (Game &game)) {
    return func_08A6795C(game, &g_08CFF2A8);
}

GT_FUNCTION(0x08A67978u, func_08A67978, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A679E4u, func_08A679E4, Word, (Game &game, u32 a, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        std::initializer_list<u32> args = {a, flag};
        GT_FRAME(0x10u);
        const Ptr<Object_08A63714> object = allocate_memory_16(game, 16u);
        u32 regs[4]{object, 0u, 0u, 0u};
        unsigned n = 1u;
        for (const u32 value : args) regs[n++] = value;
        (void)Class_08CD2F98_construct_2(game, regs[0], regs[1], regs[2]);
        return object;
    }
}

GT_FUNCTION(0x08A67A38u, func_08A67A38, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67A48u, func_08A67A48, Word, (Game &game, Ptr<Object_08A61838> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67A58u, func_08A67A58, Void, (Game &game, Ptr<Object_08A61838> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A67A6Cu, Class_08CD2FC0_construct, Word, (Game &game, Ptr<Object_08A61894> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(46u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2FC0;
    return methods_08CD2FC0;
}

GT_FUNCTION(0x08A67A94u, Class_08CD2FC0_construct_2, Void, (Game &game, Ptr<Object_08A61894> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(46u));
    const u32 low = self->f4 & 0xFFu;
    self->f8.count = value;
    self->f4 = low;
    self->method_table = methods_08CD2FC0;
}

GT_FUNCTION(0x08A67ABCu, func_08A67ABC, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A61894> object = allocate_memory_16(game, 12u);
    (void)Class_08CD2FC0_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A67B00u, func_08A67B00, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67B10u, func_08A67B10, Word, (Game &game, Ptr<Object_08A61894> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67B20u, func_08A67B20, Void, (Game &game, Ptr<Object_08A61894> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

// func_08A67B7C() -> the function-local static at 0x08CFF2B0 (Class_08CD2FE8_construct_2 / func_08A67C08).
GT_FUNCTION(0x08A67B7Cu, func_08A67B7C, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF248);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF248)) != 0u) {
            (void)Class_08CD2FE8_construct_2(game, &g_08CFF2B0);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF248));
            (void)libc_atexit(game, 0x08A67C08u);
        }
    }
    return &g_08CFF2B0;
}

GT_FUNCTION(0x08A67BE8u, func_08A67BE8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67BF8u, func_08A67BF8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67C08u, func_08A67C08, Word, (Game &game)) {
    return func_08A67BF8(game, &g_08CFF2B0);
}

GT_FUNCTION(0x08A67C14u, func_08A67C14, Void, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A67C28u, Class_08CD3010_construct, Word, (Game &game, Ptr<Object_08A62858> self, Ptr<u32> source)) {
    put8(game, self + 4u, 48u);
    const u32 old = self->f4;
    self->method_table = methods_08CD3010;
    self->f4 = old & 0xFFu;
    return Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A67C80u, func_08A67C80, Word, (Game &game, u32 kState)) {
    const Ptr<u32> x = kState & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A63714> object = allocate_memory_16(game, 12u);
    (void)Class_08CD3010_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A67CC4u, func_08A67CC4, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD3010;
    Symbol_release(game, address_of(self->symbol));
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67D04u, Class_08CD3010_destroy, Word, (Game &game, Ptr<Object_08A62858> self)) {
    self->method_table = methods_08CD3010;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67D44u, Class_08CD3010_destroy_and_free, Void, (Game &game, Ptr<Object_08A62858> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD3010;
    {
        GT_FRAME(0x10u);
        (void)Symbol_release(game, address_of(self->symbol));
    }
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

// `new` 16-byte objects (a, b): func_08A67DE4 (Class_08CD3038_construct_2), construct_class_08cd2bb0 (Class_08CD2BB0_construct),
// construct_class_08cd2a20 (Class_08CD2A20_construct).
GT_FUNCTION(0x08A67DE4u, func_08A67DE4, Word, (Game &game, u32 a, u32 b)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A618AC> object = allocate_memory_16(game, 16u);
    (void)Class_08CD3038_construct_2(game, object, a, b);
    return object;
}

GT_FUNCTION(0x08A67E38u, func_08A67E38, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67E48u, func_08A67E48, Word, (Game &game, Ptr<Object_08A618AC> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67E58u, func_08A67E58, Void, (Game &game, Ptr<Object_08A618AC> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A67E6Cu, Class_08CD3060_construct, Word, (Game &game, Ptr<Object_08A618EC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(50u));
    const u32 low = self->f4 & 0xFFu;
    self->capacity.count = value;
    self->f4 = low;
    self->method_table = methods_08CD3060;
    return methods_08CD3060;
}

GT_FUNCTION(0x08A67E94u, Class_08CD3060_construct_2, Void, (Game &game, Ptr<Object_08A618EC> self, u32 value)) {
    put8(game, self + 4u, static_cast<u8>(50u));
    const u32 low = self->f4 & 0xFFu;
    self->capacity.count = value;
    self->f4 = low;
    self->method_table = methods_08CD3060;
}

GT_FUNCTION(0x08A67EBCu, func_08A67EBC, Word, (Game &game, u32 initial_value)) {
    const u32 x = initial_value & 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08A618EC> object = allocate_memory_16(game, 12u);
    (void)Class_08CD3060_construct_2(game, object, x);
    return object;
}

GT_FUNCTION(0x08A67F00u, func_08A67F00, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67F10u, func_08A67F10, Word, (Game &game, Ptr<Object_08A618EC> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67F20u, func_08A67F20, Void, (Game &game, Ptr<Object_08A618EC> self)) {
    self->method_table = methods_08CD3638;
    free_memory_2(game, self);
}

GT_FUNCTION(0x08A67F7Cu, func_08A67F7C, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CFF240);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CFF240)) != 0u) {
            (void)Class_08CD3088_construct_2(game, &g_08CFF2B8);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CFF240));
            (void)libc_atexit(game, 0x08A68008u);
        }
    }
    return &g_08CFF2B8;
}

GT_FUNCTION(0x08A67FE8u, func_08A67FE8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

GT_FUNCTION(0x08A67FF8u, func_08A67FF8, Word, (Game &game, Ptr<Object_08A619C8> self)) {
    self->method_table = methods_08CD3638;
    return methods_08CD3638;
}

} // namespace gt::game
