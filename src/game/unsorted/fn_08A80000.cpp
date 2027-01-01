// Functions from 08A80000 on, in address order.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A80214u, Class_08CD4120_construct, Void, (Game &game, Ptr<u32> self, u32 holder)) {
    GT_FRAME(0x10u);
    Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), holder);
    *self = methods_08CD4120;
}

// --- constructors that only store the vtable (a0 = this) ----------------------------------------------------------
// 0x08A80244: 0x08A5D5A0(this, base_argument), vtable 0x08CD4120.
GT_FUNCTION(0x08A80244u, Class_08CD4120_construct_2, Word, (Game &game, Ptr<u32> self, u32 base_argument)) {
    {
        GT_FRAME(0x10u);
        Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), base_argument);
        *self = methods_08CD4120;
        return methods_08CD4120;
    }
}

GT_FUNCTION(0x08A80274u, func_08A80274, Word, (Game &game, u32 target)) {
    return func_08A5D40C(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A80280u, func_08A80280, Void, (Game &)) {
}

GT_FUNCTION(0x08A80288u, ensure_resolved_child_mode_four, Word, (Game &game, u32 first, Ptr<Object_08A192D4_1> second)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = func_08A5D444(game, first);
    }
    return ensure_child_with_mode_four(game, second, answer);
}

GT_FUNCTION(0x08A802B4u, func_08A802B4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A802BCu, func_08A802BC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A802C4u, func_08A802C4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A802CCu, func_08A802CC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A802D4u, func_08A802D4, Word, (Game &game, u32 target)) {
    return func_08A5D40C(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A802E0u, create_method_object, Word, (Game &game, u32 first, u32 out, Ptr<u32> second)) {
    // Creates a 0x1C-byte object and returns it through a smart pointer assigned to a1.
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<hMethodObject> object = allocate_memory(game, 0x1Cu, 4u);
    hMethodObject_construct_2(game, object, second, first);
    local_0 = object;
    func_08A80B54(game, &local_4, address_of(local_0));
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    return gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A8036Cu, func_08A8036C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4120;
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A8037Cu, Class_08CD4120_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4120;
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A8038Cu, Class_08CD4120_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4120;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A5D638u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A803C8u, hMethodObject_the_class, Word, (Game &game)) {
    return g_method_object_class_handle;
}

GT_FUNCTION(0x08A803D4u, hMethodObject_holder_class, Word, (Game &game)) {
    return hMethodObject_the_class(game);
}

GT_FUNCTION(0x08A803DCu, hMethodObject_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_method_object_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A80400u, hMethodObject_forget_class, Word, (Game &game)) {
    g_method_object_class_handle = 0u;
    return ((data_h_method_object_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8040Cu, hMethodObject_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_method_object, text_08CB14D0, 0x1Cu, 0x08A803DCu, 0x08A80EC4u, 0x08A80400u);
    }
    return 0xFFFFu;
}

// Formats a name from a record into the string at `out`, through a temporary string stream.
GT_FUNCTION(0x08A80468u, hMethodObject_to_string, Word, (Game &game, Ptr<hMethodObject> out, Ptr<Object_08A80468_1> record)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    const u32 first = append_c_string_3(game, address_of(stream), text_08CB1514);
    const u32 item = record->item;
    if (item == 0u) gt_core_null_object_check(game);
    const u32 name = func_08A5D454(game, item);
    const u32 second = append_c_string_3(game, first, name);
    append_c_string_3(game, second, table_method_object_second_text);
    const Ptr<u32> text = func_08AAB540(game, &stream);
    String_copy(game, pointer_cast<Object_08B88F44>(out), text);
    const u32 data = stream;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 previous = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(previous) <= 0) String_free_block(game, header);
    }
    return out;
}

GT_FUNCTION(0x08A805ACu, hMethodObject_construct_3, Word, (Game &game, Ptr<hMethodObject> self, Ptr<u32> source, u32 a2)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_hMethodObject;
        Holder_copy_3(game, self + 0x14u, source);
    }
    return func_08A802CC(game, self + 0x18u, a2);
}

// 0x08A8066C: this->vtable = 0x08CCFA70 after the first call; this+0x14 gets a1; this+0x18 gets a2 through a local.
GT_FUNCTION(0x08A8066Cu, hMethodObject_construct_4, Word, (Game &game, Ptr<hMethodObject> self, Ptr<u32> arg1, u32 arg2)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hMethodObject;
    Holder_copy_3(game, self + 0x14u, arg1);
    put(game, frame.at(0u), arg2);
    return func_08A802BC(game, self + 0x18u, frame.at(0u));
}

// hMethodObject_invoke_bound_method(this, a, b, c) -> the virtual +0x38 (object, a, this + 0x14, b, c) of the object at +0x18;
// Class_08CD3A58_call_stored_function(this, p, b, c, d) -> call_script_function(*p, this + 0x14, b, c, d).
GT_FUNCTION(0x08A806D0u, hMethodObject_invoke_bound_method, Word, (Game &game, Ptr<hMethodObject> self, u32 a, u32 b, u32 c)) {
    const Ptr<Object_08A806D0_object> object = self->bound_object;
    if (object == 0u) {
        GT_FRAME(0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, object->target);
    const Ptr<Object_08A806D0_answer> answer = object->target;
    low_word_before(game, answer);
    return call_address(game, answer->method, {object, a, self + 0x14u, b, c}).v0;
}

// hMethodObject_invoke_bound_method with other constants:
GT_FUNCTION(0x08A80750u, hMethodObject_invoke_bound_method_alternate, Word, (Game &game, Ptr<hMethodObject> self, u32 a, u32 b, u32 c)) {
    const Ptr<Object_08A806D0_object> object = self->bound_object;
    if (object == 0u) {
        GT_FRAME(0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, object->target);
    const Ptr<Object_08A806D0_answer> answer = object->target;
    low_word_before(game, answer);
    return call_address(game, answer->alternate_method, {object, a, self + 0x14u, b, c}).v0;
}

// Passes a temporary and the record at +0x14 to the member's virtual +0x38.
GT_FUNCTION(0x08A807D0u, hMethodObject_invoke_with_empty_target, Word, (Game &game, Ptr<hMethodObject> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_make_empty(game, address_of(local_0));
    const Ptr<Object_08A806D0_object> member = self->bound_object;
    if (member == 0u) gt_core_null_object_check(game);
    call_pointer(game, member->target->method, {member, address_of(local_0), self + 0x14u, 0u, 0u});
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A80AA0u, hMethodObject_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A80AA0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = hMethodObject_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A80B4Cu, func_08A80B4C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A80B54u, func_08A80B54, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A80B5Cu, func_08A80B5C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A80B64u, func_08A80B64, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A80B6Cu, hMethodObject_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hMethodObject_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A80BACu, hMethodObject_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hMethodObject_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A80CB8u, hMethodObject_destroy_2, Word, (Game &game, Ptr<hMethodObject> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_hMethodObject;
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->held_object));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A80CF8u, hMethodObject_destroy, Word, (Game &game, Ptr<hMethodObject> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_of_hMethodObject;
            gt_core_holder_destroy(game, self + 0x18u);
            gt_core_holder_destroy(game, self + 0x18u - 4u);
        }
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// hMethodObject_destroy_and_free(this): deleting destructor (members +0x18 and +0x14, SlotObject_destroy, 28 bytes).
GT_FUNCTION(0x08A80D38u, hMethodObject_destroy_and_free, Void, (Game &game, Ptr<hMethodObject> self)) {
    self->method_table = methods_of_hMethodObject;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 0x18u);
        (void)gt_core_holder_destroy(game, address_of(self->held_object));
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A80ED0u, hMap_the_class, Word, (Game &game)) {
    return g_map_class_handle;
}

GT_FUNCTION(0x08A80EDCu, hMap_holder_class, Word, (Game &game)) {
    return hMap_the_class(game);
}

GT_FUNCTION(0x08A80EE4u, hMap_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_map_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A80F08u, hMap_forget_class, Word, (Game &game)) {
    g_map_class_handle = 0u;
    return ((data_h_map_class) & 0xFFFF0000u);
}

// Forwards forwarded_argument as the fourth argument with a constant object.
GT_FUNCTION(0x08A80F14u, func_08A80F14, Word, (Game &game, u32 out, u32, u32 forwarded_argument)) {
    static_cast<void>(game.rt);
    return apply_binary_operator(game, out, table_08CF6FA8, 0x2u, forwarded_argument);
}

GT_FUNCTION(0x08A80F28u, hMap_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_map, text_08CB158C, 0x34u, 0x08A80EE4u, 0x08A82588u, 0x08A80F08u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A80F84u, hMap_key_count, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    return self->root.header.holder;
}

GT_FUNCTION(0x08A80F8Cu, func_08A80F8C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A80F94u, func_08A80F94, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A80F9Cu, func_08A80F9C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A80FA4u, func_08A80FA4, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A80FACu, hMap_build_shared_iterator_node, Word, (Game &game, Ptr<Object_08A80F84> holder, Ptr<Object_08A80FAC_1> source)) {
    // Builds a 0x18-byte node from the object in a1 and hands it to the holder in a0.
    GT_FRAME(0x30u);
    const Ptr<Object_08A80FAC_shared> shared = source->shared;
    const Ptr<Object_08C28634> node = static_cast<u32>(operator_new(game, 0x18u));
    node->method_table = methods_08CD1F30;
    Holder_make_empty(game, node + 4u);
    node->method_table = methods_08CD41C8;
    put(game, frame.at(0u), source);
    Holder_copy_2(game, node + 8u, frame.at(0u));
    put(game, node + 0x10u, source + 0x18u);
    put(game, node + 0x14u, shared);
    node->fC = shared;
    hIterator_new_object_for_2(game, pointer_cast<u32>(holder), node);
    return holder;
}

GT_FUNCTION(0x08A81048u, hMap_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A81048_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hMap_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A810F4u, hMap_holder_from, Word, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    return hMap_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A81134u, hMap_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return hMap_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A81174u, hMap_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A81174_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hMap_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

// hMap_destroy_and_free(this): deleting destructor (members +0x30 / +0x2C released, destroy_map_tree_nodes(this + 0x14,
// +0x1C), SlotObject_destroy, 52 bytes).
GT_FUNCTION(0x08A811E0u, hMap_destroy_and_free, Void, (Game &game, Ptr<Object_08A80F84> self)) {
    self->method_table = pointer_cast<Object_08A80F84_0>(methods_of_hMap);
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 0x30u);
        (void)gt_core_holder_destroy(game, self + 0x2Cu);
        (void)destroy_map_tree_nodes(game, address_of(self->root), self->root.header.f4);
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// 0x08A81380: initialises the record at a0 (vtable 0x08CB8798; its node at +0x14 links to itself, with empty lists at +0x18..+0x28), then
// calls 0x08A812D4 on the frame scratch and 0x08A76ABC / 0x08A5B9EC / 0x08A76AA0 on the sub-objects at +0x2C and +0x30.
GT_FUNCTION(0x08A81380u, hMap_construct, Void, (Game &game, Ptr<Object_08A80F84> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    const Ptr<Object_08C28648> node = address_of(self->root);
    const Ptr<Object_08C28648_1> tail = address_of(self->root.header);
    self->method_table = pointer_cast<Object_08A80F84_0>(methods_of_hMap);
    node->header.next = tail;
    node->header.left = tail;
    node->header.holder = 0u;
    node->header.f0 = 0u;
    node->header.f4 = 0u;
    self->root.comparator = self;
    register_native_function(game, &local_0);
    Holder_copy_3(game, self + 0x2Cu, &local_0);
    gt_core_holder_destroy(game, &local_0);
    Holder_make_empty(game, self + 0x30u);
}

GT_FUNCTION(0x08A813F4u, hMap_new_object, Word, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A80F84> object = allocate_memory(game, 0x34u, 0x4u);
    hMap_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A81444u, hMap_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A80F84> block = allocate_memory(game, 0x34u, 4u);
    hMap_construct(game, block);
    put(game, frame.at(0u), block);
    const u32 result = Holder_copy(game, self, frame.at(0u));
    return result;
}

// 0x08A81494 (a0 = self): vtable 0x08CB8798, self-linked list head at +0x14, two constructors on a local, returns the last call's v0.
GT_FUNCTION(0x08A81494u, hMap_construct_2, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = pointer_cast<Object_08A80F84_0>(methods_of_hMap);
    const Ptr<Object_08C28648> head = address_of(self->root);
    const Ptr<Object_08C28648_1> inner = address_of(self->root.header);
    head->header.next = inner;
    head->header.left = inner;
    head->header.holder = 0u;
    head->header.f0 = 0u;
    head->header.f4 = 0u;
    head->comparator = self;
    register_native_function(game, &sp);
    Holder_copy_3(game, self + 0x2Cu, &sp);
    gt_core_holder_destroy(game, &sp);
    return Holder_make_empty(game, self + 0x30u);
}

GT_FUNCTION(0x08A81508u, hMap_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    hMap_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// set_map_member_value(_, a, n, holder *value): with n == 1, the object hMap_holder_from gives takes the value at +0x2C.
GT_FUNCTION(0x08A81548u, set_map_member_value, Void, (Game &game, u32, u32 source, u32 argument_count, Ptr<Object_08A81548_3> value)) {
    if (argument_count != 1u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)hMap_holder_from(game, &local_0, source);
    const u32 object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (value != object + 44u) (void)gt_core_holder_reset(game, object + 44u, value->f0);
    gt_core_holder_destroy(game, &local_0);
}

// 0x08A815B8 (a0 = the caller's holder): builds a temporary at sp, and when the object its word 0 points to has a zero
// word at +0x28, emits a true bool into sp + 4 (sltiu $source, $source, 1); then resets a0 and destroys both holders.
GT_FUNCTION(0x08A815B8u, adhoc_init_27E3E4_empty, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temp = frame.at(0u) + 4u;
    hMap_holder_from(game, frame.at(0u), source);
    const Ptr<Object_08A815B8_object> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_bool_object(game, temp, object->size == 0u ? 1u : 0u);
    if (out != temp) gt_core_holder_reset(game, out, word(game, temp));
    gt_core_holder_destroy(game, temp);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// hMap_size(holder *out, source, mode): in mode 0 only, out = an int value of the +0x28 of the object
// hMap_holder_from gives.
GT_FUNCTION(0x08A8163Cu, hMap_size, Void, (Game &game, u32 out, u32 source, u32 mode)) {
    if (mode != 0u) return;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        GT_LOCAL(u32, local_4, 4u);
        (void)hMap_holder_from(game, &local_4, source);
        const Ptr<Object_08A8163C_object> object = local_4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)adhoc_new_integer_object(game, address_of(local_0), object->size);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        (void)gt_core_holder_destroy(game, &local_0);
        gt_core_holder_destroy(game, &local_4);
    }
}

GT_FUNCTION(0x08A816C4u, call_for_each_entry, Void, (Game &game, Ptr<Object_08A816C4> self, Ptr<Object_08A816C4_1> receiver_slot)) {
    GT_FRAME(0x40u);
    const u32 sentinel = self + 0x18u;
    GT_LOCAL(u32, array_value, 4u);
    const u32 node_value = frame.at(8u);
    Ptr<Object_08A816C4_node> node = self->node;
    while (node != sentinel) {
        put(game, frame.at(0xCu), 0u);
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x14u), 0u);
        const u32 block = allocate_memory(game, 8u, 4u);
        put(game, frame.at(0x14u), block + 8u);
        put(game, frame.at(0xCu), block);
        put(game, frame.at(0x10u), block);
        Holder_make_empty(game, address_of(array_value));
        fill_with_holder_copies(game, block, 2u, &array_value);
        gt_core_holder_destroy(game, &array_value);
        u32 target = word(game, frame.at(0xCu));
        put(game, frame.at(0x10u), target + 8u);
        if (target != node + 0x10u) {
            gt_core_holder_reset(game, target, node->f10);
            target = word(game, frame.at(0xCu));
        }
        if (target + 4u != node + 0x14u) gt_core_holder_reset(game, target + 4u, node->f14);
        Holder_make_empty(game, node_value);
        const Ptr<Object_08A816C4_receiver> receiver = receiver_slot->receiver;
        if (receiver == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A816C4_table> table = receiver->table;
        const u32 slot = table->fCC;
        call_address(game, slot, {receiver, node_value, 2u, word(game, frame.at(0xCu))});
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
        gt_core_holder_destroy(game, node_value);
        destroy_holder_range(game, word(game, frame.at(0xCu)), word(game, frame.at(0x10u)), frame.at(0u));
        const u32 begin = word(game, frame.at(0xCu));
        if (begin != 0u) free_memory(game, begin);
    }
}

GT_FUNCTION(0x08A819B4u, hMap_insert_entries_from_iterable, Word, (Game &game, Ptr<Object_08A80F84> scope, Ptr<Object_08A819B4_1> iterable_ref)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, value, 0u);     // the value Ref
    GT_LOCAL(u32, key, 4u);       // the key Ref
    GT_LOCAL(u32, iterator, 8u);  // the iterator Ref
    GT_LOCAL(u32, current, 0xCu);   // the current Ref
    GT_LOCAL(u32, found, 0x10u);    // the lookup's Ref

    u32 iterable = iterable_ref->iterable;
    if (iterable == 0u) (void)gt_core_null_object_check(game);
    call_slot(game, iterable, 0xA8u, {address_of(iterator), iterable});

    for (;;) {
        Ptr<Object_08A819B4_holder> holder = iterator;
        if (holder == 0u) (void)gt_core_null_object_check(game);
        Ptr<Object_08A819B4_inner> inner = holder->inner;
        if (call_pointer(game, inner->method_table->f8, {inner}).v0 == 0u) break;
        inner = holder->inner;
        call_pointer(game, inner->method_table->fC, {inner});

        holder = iterator;
        if (holder == 0u) (void)gt_core_null_object_check(game);
        Holder_copy_3(game, address_of(current), address_of(holder->inner->f4));
        Ptr<Object_08A819B4_object> object = current;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, object->method_table->f84, {address_of(key), object, 0u});
        assign_converted_value(game, address_of(found), scope, &key);
        gt_core_holder_destroy(game, &key);

        if (found != 0u) {
            object = current;
            const u32 setter = scope->method_table->fA0;
            if (object == 0u) (void)gt_core_null_object_check(game);
            call_pointer(game, object->method_table->f84, {address_of(value), object, 1u});
            call_pointer(game, setter, {scope, address_of(found), address_of(value)});
            gt_core_holder_destroy(game, &value);
        }
        gt_core_holder_destroy(game, &found);
        gt_core_holder_destroy(game, &current);
    }
    return gt_core_holder_destroy(game, &iterator);
}

// hMap_get_value_by_key(out, source) -> out: assigned from the entry find_predicate_map_node(source + 0x14, &key) finds for
// the key assign_converted_value(&key, source) gives, or cleared (Holder_make_empty) without one.
GT_FUNCTION(0x08A81B74u, hMap_get_value_by_key, Word, (Game &game, Ptr<Object_08A80F84> out, Ptr<Object_08A80F84> source, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)assign_converted_value(game, address_of(local_0), source, holder);
    bool found = false;
    if (local_0 != 0u) {
        const Ptr<Object_08A81B74_entry> entry = find_predicate_map_node(game, address_of(source->root), address_of(local_0));
        if (entry != source + 0x18u) {
            (void)Holder_copy_3(game, out, address_of(entry->f14));
            found = true;
        }
    }
    if (!found) (void)Holder_make_empty(game, out);
    (void)gt_core_holder_destroy(game, &local_0);
    return out;
}

GT_FUNCTION(0x08A81C60u, insert_entries_from_collection, Word, (Game &game, Ptr<Object_08A80F84> self, Ptr<Object_08A81C60_1> holder)) {
    u32 result = 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, iterator_ref, 8u);
    GT_LOCAL(u32, key_ref, 0xCu);
    GT_LOCAL(u32, name_ref, 4u);
    GT_LOCAL(u32, found_ref, 0x10u);
    GT_LOCAL(u32, value_ref, 0u);
    const Ptr<Object_08A81C60_collection> collection = holder->collection;
    if (collection == 0u) {
        return 0u;
    }
    if ((result = call_virtual(game, collection, 0x90u, {collection}).v0) == 0u) return result;
    Ptr<Object_08A81C60_collection> object = holder->collection;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xA8u, {address_of(iterator_ref), object});
    for (;;) {
        object = iterator_ref;
        if (object == 0u) gt_core_null_object_check(game);
        Ptr<Object_08A81C60_iterator> iterator = object->iterator;
        if (call_virtual(game, iterator, 8u, {iterator}).v0 == 0u) {
            return gt_core_holder_destroy(game, &iterator_ref);
        }
        iterator = object->iterator;
        call_virtual(game, iterator, 0xCu, {iterator});
        object = iterator_ref;
        if (object == 0u) {
            gt_core_null_object_check(game);
        }
        // 08A81D0C: the iterator's +4 holds the key Ref
        Holder_copy_3(game, address_of(key_ref), address_of(object->iterator->f4));
        u32 key = key_ref;
        if (key == 0u) gt_core_null_object_check(game);
        call_virtual(game, key, 0x84u, {address_of(name_ref), key, 0u});
        assign_converted_value(game, address_of(found_ref), self, &name_ref);
        gt_core_holder_destroy(game, &name_ref);
        if (found_ref != 0u) {
            key = key_ref;
            const u32 setter = self->method_table->fA0;  // the delay slot loads it even when key is null
            if (key == 0u) gt_core_null_object_check(game);
            call_virtual(game, key, 0x84u, {address_of(value_ref), key, 1u});
            call_pointer(game, setter, {self, address_of(found_ref), address_of(value_ref)});
            gt_core_holder_destroy(game, &value_ref);
        }
        gt_core_holder_destroy(game, &found_ref);
        gt_core_holder_destroy(game, &key_ref);
    }
}

GT_FUNCTION(0x08A81F2Cu, func_08A81F2C, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    return clear_entries_3(game, self);
}

GT_FUNCTION(0x08A81F34u, adhoc_init_27E3E4_clear, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    hMap_holder_from(game, &local_0, source);
    const Ptr<Object_08A80F84> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    clear_entries_3(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

// adhoc_init_27E3E4_find(holder *out, a, n, x): with n == 1, out = find_entry_as_pair of the object hMap_holder_from gives
// and x.
GT_FUNCTION(0x08A82170u, adhoc_init_27E3E4_find, Void, (Game &game, u32 out, u32 source, u32 argument_count, u32 x)) {
    if (argument_count != 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)hMap_holder_from(game, &local_0, source);
    const Ptr<Object_08A80F84> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)find_entry_as_pair(game, &local_4, object, x);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// get_or_insert_value(self, key): map lookup with refresh. The key value made by assign_converted_value is looked up in the map at
// self+0x14 (find_string_tree_lower_bound). A hit is checked first: (self+0x14)'s object +0x2C gets slot 0xCC(fresh, 2, {key, entry
// value}) and the fresh value's slot 0x30 decides; zero keeps the hit. A miss, or a non-zero answer, inserts {key, empty}
// at the found place (insert_script_value_tree_with_hint). Both calls on the map take it
// from frame+0x20. Returns the node's value address (+0x14). Null objects go to gt_core_null_object_check(0x08CB15A0).
GT_FUNCTION(0x08A8220Cu, get_or_insert_value, Word, (Game &game, Ptr<Object_08A8220C> self, u32 key)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_20, 0x20u);
    const Ptr<Object_08B8A03C> map = address_of(self->container);
    GT_LOCAL(Object_08C287AC_1, made, 4u);
    local_20 = map;
    assign_converted_value(game, address_of(made), pointer_cast<Object_08A80F84>(self), key);
    const Ptr<Object_08B5F174> place = find_string_tree_lower_bound(game, local_20, &made);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    Ptr<Object_08B5F174> node = place;
    bool insert = place == self + 0x18u;
    if (!insert) {
        const Ptr<Object_08A8207C_target> owner = pointer_cast<Object_08A8207C_target>(self->container.begin);
        GT_LOCAL(u32, fresh, 8u);
        const u32 pair = frame.at(0x14u);
        Holder_make_empty(game, address_of(fresh));
        Holder_make_empty(game, pair);
        Holder_make_empty(game, pair + 4u);
        gt_core_holder_reset(game, pair, made.holder);
        gt_core_holder_reset(game, pair + 4u, place->entry.f0);
        const u32 checker = checked(owner->f2C);
        call_virtual(game, checker, 0xCCu, {checker, address_of(fresh), 2u, pair});
        const u32 answer_object = checked(fresh);
        const u32 answer = call_virtual(game, answer_object, 0x30u, {answer_object}).v0;
        gt_core_holder_destroy(game, pair + 4u);
        gt_core_holder_destroy(game, pair);
        gt_core_holder_destroy(game, &fresh);
        insert = answer != 0u;
    }
    if (insert) {
        GT_LOCAL(u32, empty, 0u);
        const u32 entry = frame.at(0xCu);
        Holder_make_empty(game, address_of(empty));
        Holder_copy_3(game, entry, &made.holder);
        Holder_copy_3(game, entry + 4u, &empty);
        node = insert_script_value_tree_with_hint(game, word(game, frame.at(0x20u)), place, entry);
        gt_core_holder_destroy(game, entry + 4u);
        gt_core_holder_destroy(game, entry);
        gt_core_holder_destroy(game, &empty);
    }
    gt_core_holder_destroy(game, &made.holder);
    return node + 0x14u;
}

// Writes a text description of a node list into a string stream and returns it through `output`.
GT_FUNCTION(0x08A82594u, hMap_to_string, Word, (Game &game, Ptr<Object_08A80F84> output, Ptr<Object_08A82594_1> object)) {
    GT_FRAME(0x50);
    const u32 sp = frame.at(0);
    const Ptr<u32> stream = sp + 0xC;
    put(game, sp + 0x10, output);
    const Ptr<Object_08A82594_tail> tail = address_of(object->f14);
    const u32 sentinel = object + 0x18;
    const auto write = [&](u32 to, u32 text) { return append_c_string_3(game, to, text); };
    const auto release = [&](Ptr<Object_08A82594_holder_release> holder, u32 flag) {
        const u32 text = holder->f0;
        if (text - 0xC != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, text - 4, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, text - 0xC);
    };
    func_08AAB5DC(game, stream);
    const u32 head = write(stream, data_08CB1664);
    const u32 type = call_pointer(game, object->method_table->f24, {object}).v0;
    write(head, func_08A7BDB0(game, type));
    const u32 line = write(stream, data_08CB1664);
    write(append_unsigned_int(game, line, tail->size), text_08CB1668);
    write(stream, data_08CB166C);
    Ptr<Object_08A82594_node> node = tail->node;
    while (node != sentinel) {
        if (tail->node != node) write(stream, data_08CB1670);
        write(stream, data_08CB166C);
        const Ptr<Object_08A82594_key> key = node->key;
        if (key == 0) {
            write(stream, text_08CB1674);
        } else {
            call_pointer(game, key->f0->fC, {sp + 8, key});
            append_text_3(game, stream, sp + 8);
            release(sp + 8, sp + 2);
        }
        write(stream, data_08CB1678);
        const Ptr<Object_08A82594_value> value = node->f14;
        if (value == 0) {
            write(stream, text_08CB1674);
        } else {
            call_pointer(game, value->method_table->fC, {sp + 4, value});
            append_text_3(game, stream, sp + 4);
            release(sp + 4, sp + 1);
        }
        write(stream, data_08CB167C);
        const Ptr<u32> so_far = func_08AAB540(game, stream);
        if (word(game, *so_far - 0xC) > 0x80u) {
            write(stream, text_08CB1680);
            break;
        }
        node = func_08B5F16C(game, node);
    }
    write(stream, data_08CB167C);
    write(stream, data_08CB1688);
    const Ptr<u32> contents = func_08AAB540(game, stream);
    String_copy(game, word(game, sp + 0x10), contents);
    release(sp + 0xC, sp);
    return word(game, sp + 0x10);
}

// hMap_set_value_by_key(this, key, out): a lookup in the map at this + 0x14 (a tree whose end node is this + 0x18). assign_converted_value(sp + 4, this, key) makes a key holder (nothing else happens when sp[4] is 0); n = find_string_tree_lower_bound(this + 0x14, sp + 4) is the node found. When it is not the end node an array of two holders (sp + 0x14, sp + 0x18) is made (Holder_make_empty each, sp[0x14] = sp[4] and sp[0x18] = n[0x10]
// assigned with gt_core_holder_reset unless the destination is the source), o = this[0x14][0x2C] (null: gt_core_null_object_check(D_08CB15A0 (0x08CB15A0)) first) runs its virtual slot 0xCC with (sp + 8, 2, the array) and p = sp[8] (null: D_08CB15A0) its virtual slot 0x30; the array is destroyed from its end and sp + 8 too. A non-zero answer (or the end node found) inserts: holders sp + 0xC (a copy of sp + 4) and
// sp + 0x10 (a copy of sp[0]) and n' = insert_script_value_tree_with_hint(sp[0x20] (this + 0x14), n, sp + 0xC), all three destroyed. Then *out (gt_core_holder_reset(n + 0x14, *out) unless it is out) is assigned and sp + 4 destroyed. v0 = the last callee's.
// The delay slot of the jal after the insertion call sets s1 (the destination of the final assignment) to its result.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, frame.at(4u)) != 0u) {`; `if (pair != holder) (void)call_set(rt, ctx, 0x08A5BAD8u, {pair, word(rt, frame.at(4u))});`; `if (frame.at(0x18u) != node + 0x10u) (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x18u), word(rt, node +...`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});`; `if (insert) {`; `if (target != out) (void)call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, out)});`
GT_FUNCTION(0x08A82864u, hMap_set_value_by_key, Word, (Game &game, Ptr<Object_08A80F84> self, u32 key, Ptr<Object_08A82864_2> out)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A5BAD8, local_18, 0x18u);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(Object_08C287AC_1, holder, 4u);
    local_24 = out;
    assign_converted_value(game, address_of(holder), self, key);
    if (holder.holder != 0u) {
        local_20 = self + 0x14u;
        const Ptr<Object_08B5F174> node = find_string_tree_lower_bound(game, address_of(self->root), &holder);
        Ptr<Object_08B5F174> destination = node;  // s1
        bool insert = true;
        if (self + 0x18u != node) {
            const u32 pair = frame.at(0x14u);
            GT_LOCAL(u32, results, 8u);
            const Ptr<Object_08A80F84> first = self->root.comparator;
            Holder_make_empty(game, address_of(results));
            for (u32 cell = pair; cell != frame.at(0x1Cu); cell += 4u) (void)Holder_make_empty(game, cell);
            if (pair != address_of(holder)) (void)gt_core_holder_reset(game, pair, holder.holder);
            if (address_of(local_18) != node + 0x10u) (void)gt_core_holder_reset(game, &local_18, node->entry.f0);
            Ptr<Object_08A82864_object> object = first->root.header.f14;
            if (object == 0u) (void)gt_core_null_object_check(game);
            call_slot(game, object, 0xCCu, {object, address_of(results), 2u, pair});
            object = results;
            if (object == 0u) (void)gt_core_null_object_check(game);
            const u32 answer = call_pointer(game, object->member_class->f30, {object}).v0;
            u32 cell = frame.at(0x1Cu);
            do {
                cell -= 4u;
                gt_core_holder_destroy(game, cell);
            } while (cell != pair);
            gt_core_holder_destroy(game, &results);
            insert = answer != 0u;
        }
        if (insert) {
            GT_LOCAL(u32, copy, 0xCu);
            const u32 second = frame.at(0x10u);
            Holder_make_empty(game, address_of(local_0));
            Holder_copy_3(game, address_of(copy), &holder.holder);
            Holder_copy_3(game, second, &local_0);
            const Ptr<Object_08B5F174> made = insert_script_value_tree_with_hint(game, word(game, frame.at(0x20u)), node, pointer_cast<Object_08C28918_3>(&copy));
            destination = made;  // the delay slot of the next jal
            gt_core_holder_destroy(game, second);
            gt_core_holder_destroy(game, &copy);
            gt_core_holder_destroy(game, &local_0);
        }
        const Ptr<u32> target = destination + 0x14u;
        if (target != out) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), out->f0);
    }
    return gt_core_holder_destroy(game, &holder.holder);
}

GT_FUNCTION(0x08A82A5Cu, hLong_the_class, Word, (Game &game)) {
    return g_long_class_handle;
}

GT_FUNCTION(0x08A82A68u, hLong_holder_class, Word, (Game &game)) {
    return hLong_the_class(game);
}

GT_FUNCTION(0x08A82A70u, hLong_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_long_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A82A94u, hLong_forget_class, Word, (Game &game)) {
    g_long_class_handle = 0u;
    return ((data_h_long_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A82AA0u, hLong_construct_2, Word, (Game &game, Ptr<hLong> self, u32, Ptr<u32> second, u32 third)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->low_word = second;
    self->high_word = third;
    self->method_table = pointer_cast<Object_08A82AA0_0>(methods_of_hLong);
    return methods_of_hLong;
}

// Calls 0x08A76ACC with the caller's a0-a3 (the object is a0); then the object gets the vtable 0x08CBBD00 and the words a2 (+0x18) and a3 (+0x1C).
GT_FUNCTION(0x08A82AF0u, hLong_construct, Void, (Game &game, Ptr<hLong> object, u32, Ptr<u32> first, u32 second)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->low_word = first;
    object->high_word = second;
    object->method_table = pointer_cast<Object_08A82AA0_0>(methods_of_hLong);
}

// 0x08A82B40 (76 B): as 0x08A5D7F0 with vtable 0x08CBBD00.
GT_FUNCTION(0x08A82B40u, hLong_construct_3, Word, (Game &game, Ptr<hLong> dst, Ptr<Object_08A5D7F0_1> src)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(dst), src);
    const Ptr<u32> first = src->f18;
    const u32 second = src->f1C;
    dst->low_word = first;
    dst->high_word = second;
    dst->method_table = pointer_cast<Object_08A82AA0_0>(methods_of_hLong);
    return first;
}

GT_FUNCTION(0x08A82B8Cu, hLong_construct_4, Word, (Game &game, Ptr<hLong> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), source);
    const Ptr<u32> first = source->f18;
    const u32 second = source->f1C;
    self->low_word = first;
    self->high_word = second;
    self->method_table = pointer_cast<Object_08A82AA0_0>(methods_of_hLong);
    return first;
}

// 0x08A82BD8: the same copy.
GT_FUNCTION(0x08A82BD8u, copy_tree_with_two_fields, Word, (Game &game, Ptr<Object_08A5B8B0> dst, Ptr<Object_08A5D888_1> src)) {
    GT_FRAME(0x10u);
    if (dst != src) {
        assign_tree(game, dst, src);
        const u32 first = src->string_vector.source_end;
        const u32 second = word(game, src + 0x1Cu);
        dst->string_vector.end = first;
        dst->string_vector.capacity = second;
    }
    return dst;
}

GT_FUNCTION(0x08A82C24u, func_08A82C24, Void, (Game &game, Ptr<Object_08A82C24> self, u32, u32 low, u32 high)) {
    self->low_word = low;
    self->f1C = high;
}

GT_FUNCTION(0x08A82C30u, hLong_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A82C38u, func_08A82C38, DoubleWord, (Game &game, Ptr<Object_08A82C38> self)) {
    return pair(self->f18, self->f1C);
}

// hULong_to_bool with other constants:
GT_FUNCTION(0x08A82C44u, hLong_to_bool, Word, (Game &game, Ptr<hLong> self)) {
    const u32 high = self->high_word;
    const Ptr<u32> low = self->low_word;
    return (low | high) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A82C68u, hLong_to_int32, Word, (Game &game, Ptr<hLong> self)) {
    return self->low_word;
}

GT_FUNCTION(0x08A82C70u, hLong_to_int64, DoubleWord, (Game &game, Ptr<hLong> self)) {
    return pair(self->low_word, self->high_word);
}

GT_FUNCTION(0x08A82C7Cu, hLong_to_uint8, Word, (Game &game, Ptr<hLong> self)) {
    return u8_at(game, self + 24u);
}

GT_FUNCTION(0x08A82C84u, hLong_to_uint16, Word, (Game &game, Ptr<hLong> self)) {
    return u16_at(game, self + 0x18u);
}

GT_FUNCTION(0x08A82C8Cu, hLong_to_uint32, Word, (Game &game, Ptr<hLong> self)) {
    return self->low_word;
}

GT_FUNCTION(0x08A82C94u, hLong_to_uint64, DoubleWord, (Game &game, Ptr<hLong> self)) {
    return pair(self->low_word, self->high_word);
}

GT_FUNCTION(0x08A82CC0u, hLong_to_double, Word, (Game &game, Ptr<hLong> self)) {
    GT_FRAME(0x10u);
    return static_cast<u32>(convert_int64_to_double(game, self->low_word, self->high_word));
}

GT_FUNCTION(0x08A82CE0u, hLong_byte_address, Word, (Game &game, Ptr<hLong> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 24u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A82DECu, hLong_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_long, text_08CB1694, 0x20u, 0x08A82A70u, 0x08A84394u, 0x08A82A94u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A82E48u, func_08A82E48, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A82E50u, func_08A82E50, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A82E58u, func_08A82E58, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A82E60u, func_08A82E60, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A82F70u, build_handle_from_source, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    func_08A82EC0(game, out, source);
}

// 0x08A81134: call 0x08A76AB4; tail 0x08A81048.
// 0x08A83044: call 0x08A76AB4; tail 0x08A82EC0.
GT_FUNCTION(0x08A83044u, func_08A83044, Word, (Game &game, Ptr<u32> object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return func_08A82EC0(game, object, argument_value);
}

// 0x08A830F0 (a0 = self, a2, a3): as 0x08A5DE78 with constructor 0x08A82AF0.
GT_FUNCTION(0x08A830F0u, new_long_holder, Word, (Game &game, Ptr<u32> self, u32, u32 a2, u32 a3)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<hLong> block = allocate_memory(game, 0x20u, 4u);
    hLong_construct(game, block, 4u, a2, a3);
    put(game, sp, block);
    return Holder_copy(game, self, sp);
}

// hLong_copy_of_value(result, source) -> result: like hUInt_copy_of_value with new_long_holder_from_words(temp, source, source->+0x18, source->+0x1C).
GT_FUNCTION(0x08A83248u, hLong_copy_of_value, Word, (Game &game, Ptr<hLong> result, Ptr<Object_08A83248_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    new_long_holder_from_words(game, &temporary, source, source->low_word, source->high_word);
    Holder_copy_3(game, result, &temporary);
    gt_core_holder_destroy(game, &temporary);
    return result;
}

// 0x08A83290 (a0 = container): allocates 0x20 bytes (alignment 4), constructs with 0x08A82AF0(block, 0, 0, 0), then
// 0x08A76AB4(this, &block). v0 = that last call's answer.
GT_FUNCTION(0x08A83290u, new_zero_long_holder, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hLong> allocated = allocate_memory(game, 0x20u, 4u);
    hLong_construct(game, allocated, 0u, 0u, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A832E8u, make_zero_long_holder, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<hLong> node = allocate_memory(game, 0x20u, 4u);
    hLong_construct(game, node, 4u, 0u, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08A83340u, assign_zero_long_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    make_zero_long_holder(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A83380u, func_08A83380, Word, (Game &game, Ptr<hLong> self)) {
    self->method_table = pointer_cast<Object_08A82AA0_0>(methods_of_hLong);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A83390u, hLong_destroy, Word, (Game &game, Ptr<hLong> self)) {
    self->method_table = pointer_cast<Object_08A82AA0_0>(methods_of_hLong);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A833A0u, hLong_destroy_and_free, Void, (Game &game, Ptr<hLong> self)) {
    self->method_table = pointer_cast<Object_08A82AA0_0>(methods_of_hLong);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// 0x08A8350C (a0 = an object, a1 = a result slot, a3 = a pointer to a pointer to a source): the source's virtual slot 0x40
// gives a 64-bit value (v1:v0) that is multiplied by the object's pair (+0x18, +0x1C); the two words of the product go to
// 0x08A83160 with a block on the frame, which is then copied over a1 (0x08A5BAD8) unless it is a1, and released (0x08A5B9EC).
GT_FUNCTION(0x08A8350Cu, multiply_long, Word, (Game &game, Ptr<Object_08A8350C> self, u32 slot, u32, Ptr<Object_08A8350C_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 source = holder->f0;
    const u32 low_factor = self->low_factor;
    const u32 high_factor = self->high_factor;
    if (source == 0u) gt_core_null_object_check(game);
    const GuestResult size = call_virtual(game, source, 0x40u, {source});
    const u64 product = static_cast<u64>(low_factor) * size.v0;
    const u32 product_low = static_cast<u32>(product);
    const u32 product_high = static_cast<u32>(product >> 32) + low_factor * size.v1 + size.v0 * high_factor;
    new_long_holder_from_words(game, &local_0, size.a1, product_low, product_high);
    if (slot != address_of(local_0)) gt_core_holder_reset(game, slot, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A83758 (a0 = a pair holder, a1 = a result slot, a3 = pointer to an object): the 64-bit values map through 0x08B6EE80 /
// 0x08B6683C / 0x08B6F300 and 0x08A83160(frame, ..., result) builds a frame string that is copied to the slot and released;
// the object (null asserts with 0x08CB168C) supplies the second operand through its vtable slot 0x40.
GT_FUNCTION(0x08A83758u, raise_long_to_power, Word, (Game &game, Ptr<Object_08A83758> holder, u32 slot, u32, Ptr<Object_08A83758_3> object_pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u64 left = convert_int64_to_double(game, holder->low_word, holder->high_word);
    const u32 object = object_pointer->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult asked = call_virtual(game, object, 0x40u, {object});
    const u64 right = convert_int64_to_double(game, asked.v0, asked.v1);
    const u64 sum = compute_power_checked(game, static_cast<u32>(left), static_cast<u32>(left >> 32), static_cast<u32>(right), static_cast<u32>(right >> 32));
    const u64 mapped = convert_double_to_int64(game, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
    new_long_holder_from_words(game, &local_0, static_cast<u32>(sum >> 32), static_cast<u32>(mapped), static_cast<u32>(mapped >> 32));
    if (slot != address_of(local_0)) gt_core_holder_reset(game, slot, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A83B70u, pair_less_or_equal_holder, Word, (Game &game, Ptr<Object_08A83B70> pair_value, u32 out, u32, Ptr<Object_08A83B70_3> holder_ref)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = pair_value->low_word;
    const u32 high = pair_value->high_word;
    const Ptr<Object_08A83B70_object> object = holder_ref->f0;
    if (object == 0u) gt_core_null_object_check(game);
    // `lw v1, 0(s0)` loads the vtable into v1 and `lw v0, 0x40(v1)` the slot into v0 before the `jalr`: the callee
    // enters with v1 = vtable, v0 = its own address, a0 = the object.
    const Ptr<Object_08A83B70_vtable> vtable = object->method_table;
    high_word_before(game, vtable);
    const GuestResult loaded = call_pointer(game, vtable->method, {object});
    // The asm sets a1 = 0 when loaded < pair_value (signed high word, then unsigned low word) and a1 = 1 otherwise.
    const bool less = static_cast<s32>(loaded.v1) < static_cast<s32>(high) || (loaded.v1 == high && loaded.v0 < low);
    adhoc_new_bool_object(game, address_of(local_0), less ? 0u : 1u);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A83C70u, negate_long, Word, (Game &game, Ptr<Object_08A83C70> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 negated_low = 0u - self->low_word;
    const u32 borrow = negated_low != 0u ? 1u : 0u;
    const u32 negated_high = 0u - self->f1C - borrow;
    new_long_holder_from_words(game, &slot, borrow, negated_low, negated_high);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

// 0x08A83160(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
GT_FUNCTION(0x08A83CC8u, copy_long_value, Word, (Game &game, Ptr<Object_08A83CC8> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    new_long_holder_from_words(game, &slot, out, self->low_word, self->high_word);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A83D10: bumps the 64-bit counter at self+0x18 / self+0x1C, passes (carry, low, high) to 0x08A83160 over the local frame, pushes
// the frame value into holder (0x08A5BAD8 when holder is not the frame) and releases the frame with 0x08A5B9EC.
GT_FUNCTION(0x08A83D10u, pre_increment_long, Word, (Game &game, Ptr<Object_08A83D10> self, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = self->low_word;
    const u32 next = low + 1u;
    const u32 carry = next < low ? 1u : 0u;
    const u32 high = carry + self->f1C;
    self->low_word = next;
    self->f1C = high;
    new_long_holder_from_words(game, &local_0, carry, next, high);
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A83FB8: the exclusive OR again, with 0x08A83160 making the value and this module's assert text.
GT_FUNCTION(0x08A83FB8u, bitwise_xor_long, Word, (Game &game, Ptr<Object_08A83FB8> self, u32 destination, u32, Ptr<Object_08A83FB8_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A83FB8_object> object = source->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    if (object == 0u) gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // the vtable: the high word of a method that returns none
    const GuestResult limits = call_pointer(game, object->f0->f50, {object});
    new_long_holder_from_words(game, &local_0, limits.a1, low ^ limits.v0, high ^ limits.v1);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
