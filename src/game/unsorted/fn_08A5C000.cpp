// Functions from 08A5C000 on, in address order.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// get_current_thread_object() -> the object of the current thread in the map at 0x08CFF120: found, or a new 8-byte object (operator_new, construct_with_fixed_string) inserted
// under the key func_08B2E750() (lower_bound_current_thread_map / insert_thread_object_entry), all under the lock get_static_light_mutex().
GT_FUNCTION(0x08A5CB28u, get_current_thread_object, Word, (Game &game)) {
    constexpr Ptr<Object_089BA6E8_2> kMap = &g_thread_object_map;
    constexpr u32 kEnd = &g_thread_map_end;
    GT_FRAME(0x30u);
    put(game, frame.at(0u), func_08B2E750(game));
    const u32 lock = get_static_light_mutex(game);
    (void)gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B5F174> node = find_current_thread_map_node(game, pointer_cast<Object_08C1ECC0>(kMap), frame.at(0u));
    u32 object;
    if (node != kEnd) {
        object = node->entry.key;
    } else {
        object = static_cast<u32>(operator_new(game, 8u));
        (void)construct_with_fixed_string(game, object);
        const Ptr<Object_08B5F174> position = lower_bound_current_thread_map(game, kMap, frame.at(0u));
        const u32 key = word(game, frame.at(0u));
        if (position != kEnd && !(static_cast<s32>(key) < static_cast<s32>(position->entry.f0))) {
            position->entry.key = object;
        } else {
            put(game, frame.at(4u), key);
            put(game, frame.at(8u), 0u);
            const Ptr<Object_08C1EEEC_result> inserted = insert_thread_object_entry(game, kMap, position, frame.at(4u));
            inserted->f14 = object;
        }
    }
    (void)gt_libc_page_heap_heap_unlock(game, lock);
    return object;
}

// get_thread_object_data(x) -> get_current_thread_object(x) + 4.
GT_FUNCTION(0x08A5CC40u, get_thread_object_data, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return get_current_thread_object(game) + 4u;
}

// 0x08A5CC88: 0x08A5CB28(caller's a0) answers a slot; v0 = the word it holds.
GT_FUNCTION(0x08A5CC88u, get_thread_object_word, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A5CC88_slot> slot = get_current_thread_object(game);
    return slot->f0;
}

GT_FUNCTION(0x08A5CF74u, hVariable_the_class, Word, (Game &game)) {
    return g_hvariable_class;
}

GT_FUNCTION(0x08A5CF80u, hVariable_holder_class, Word, (Game &game)) {
    return hVariable_the_class(game);
}

GT_FUNCTION(0x08A5CF88u, hVariable_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hvariable_class = result;
    return result;
}

GT_FUNCTION(0x08A5CFACu, hVariable_forget_class, Word, (Game &game)) {
    g_hvariable_class = 0u;
    return ((data_h_variable_class_id) & 0xFFFF0000u);
}

// hVariable_construct(this, x): SlotObject_construct(this, x), the vtable, then Symbol_copy(this + 0x14, x).
GT_FUNCTION(0x08A5CFB8u, hVariable_construct, Void, (Game &game, Ptr<hVariable> self, Ptr<u32> x)) {
    {
        GT_FRAME(0x10u);
        (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_hVariable;
    Symbol_copy(game, address_of(self->symbol), x);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08A5CFFC (a0 = object, a1 = source): base 0x08A76ACC(object, source), the vtable 0x08CCB870 at +0, then the tail
// call 0x08A6972C(object + 0x14, source) whose answer is v0.
GT_FUNCTION(0x08A5CFFCu, hVariable_construct_2, Word, (Game &game, Ptr<hVariable> self, Ptr<u32> source)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_hVariable;
    }
    return Symbol_copy(game, address_of(self->symbol), source);
}

GT_FUNCTION(0x08A5D040u, func_08A5D040, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A5D04Cu, func_08A5D04C, Word, (Game &, u32 self)) {
    return self + 20u;
}

// Field 0x4u of the object at +0x14.
GT_FUNCTION(0x08A5D054u, func_08A5D054, Word, (Game &game, Ptr<Object_08A5D054> self)) {
    const Ptr<Object_08A5D054_object> object = self->f14;
    return object->f4;
}

GT_FUNCTION(0x08A5D060u, hVariable_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_variable_class_record, text_08CB0008, 0x18u, 0x08A5CF88u, 0x08A5D184u, 0x08A5CFACu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A5D190u, func_08A5D190, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A5D198u, func_08A5D198, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A5D1A0u, func_08A5D1A0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A5D1A8u, func_08A5D1A8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A5D1B0u, func_08A5D1B0, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A5D1BCu, hVariable_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A5D1BC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hVariable_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A5D228u, hVariable_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A5D228_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hVariable_holder_class(game);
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

GT_FUNCTION(0x08A5D2D4u, hVariable_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hVariable_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A5D314u, hVariable_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return hVariable_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A5D354u, hVariable_destroy_2, Word, (Game &game, Ptr<hVariable> self)) {
    self->method_table = methods_of_hVariable;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5D38Cu, hVariable_destroy, Word, (Game &game, Ptr<hVariable> self)) {
    self->method_table = methods_of_hVariable;
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->symbol));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5D3C4u, hVariable_destroy_and_free, Void, (Game &game, Ptr<hVariable> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_of_hVariable;
            Symbol_release(game, address_of(self->symbol));
            SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
        }
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A5D40Cu, func_08A5D40C, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A5D414u, func_08A5D414, Void, (Game &game, Ptr<u32> target, u32 source)) {
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(target), source);
}

GT_FUNCTION(0x08A5D41Cu, func_08A5D41C, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A5D424u, func_08A5D424, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return gt_core_holder_copy(game, pointer_cast<Object_08A5BA78>(target), source);
}

GT_FUNCTION(0x08A5D42Cu, func_08A5D42C, Word, (Game &game, u32 target)) {
    return gt_core_holder_copy_2(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A5D438u, func_08A5D438, Word, (Game &game, Ptr<u32> target)) {
    constexpr u32 kLookupTable = &g_empty_holder; return gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(target), kLookupTable); }

GT_FUNCTION(0x08A5D444u, func_08A5D444, Word, (Game &, u32 self)) {
    return self + 12u;
}

GT_FUNCTION(0x08A5D44Cu, func_08A5D44C, Void, (Game &)) {
}

GT_FUNCTION(0x08A5D454u, func_08A5D454, Word, (Game &game, Ptr<Object_08A5D454> self)) {
    const u32 value = self->fC;
    return word(game, value + 4u);
}

// clear_key_if_linked_to(this, object): when this->+0x10 (if live) is `object`, resets the key at +0xC to the empty key.
GT_FUNCTION(0x08A5D460u, clear_key_if_linked_to, Void, (Game &game, Ptr<Object_08A5D460> self, u32 removed_object)) {
    constexpr u32 kEmptyKey = &g_empty_symbol;
    Ptr<Object_08A54104_height> link = word(game, self + 0x10u);
    if (link != 0u && link->f4 == 0u) link = 0u;
    if (link == removed_object) assign_reference_2(game, self + 0xCu, kEmptyKey);
}

// set_weak_object(this, object): this->+0x10 = object, retaining the new one and releasing the old.
GT_FUNCTION(0x08A5D4A0u, set_weak_object, Word, (Game &game, Ptr<Object_08A5D4A0> self, u32 object)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        if (object != 0u) (void)gt_core_object_retain_weak(game, object);
        const u32 old = self->weak_object;
        result = old;  // v0 ends as the old object, or as the release's result
        if (old != 0u) result = gt_core_object_release_weak(game, old);
    }
    self->weak_object = object;
    return result;
}

// is_held_object_alive(holder) -> whether the object it holds is live (func_08A5D4F4).
GT_FUNCTION(0x08A5D50Cu, is_held_object_alive, Word, (Game &game, Ptr<u32> holder)) {
    const Ptr<Object_08838DA8_1> object = *holder;
    u32 result = 0u;
    if (object != 0u) {
        GT_FRAME(0x10u);
        result = func_08A5D4F4(game, object) != 0u ? 1u : 0u;
    }
    return result;
}

// Class_08CD2578_construct(this, x): base Class_08CD2318_construct(this, x), the vtable, Symbol_copy(this + 0xC, x), clears +0x10.
GT_FUNCTION(0x08A5D5A0u, Class_08CD2578_construct, Void, (Game &game, Ptr<Object_08A5D544> self, Ptr<u32> x)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
        self->method_table = methods_08CD2578;
        Symbol_copy(game, address_of(self->symbol), x);
    }
    self->block = 0u;
}

// 0x08A5D5EC (76 B): base init, a sub-object at +0xC is set up by 0x08A6972C(a1), word +0x10 cleared; v0 = the callee's.
GT_FUNCTION(0x08A5D5ECu, Class_08CD2578_construct_2, Word, (Game &game, Ptr<Object_08A5D544> self, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    self->method_table = methods_08CD2578;
    const u32 result = Symbol_copy(game, address_of(self->symbol), value);
    self->block = 0u;
    return result;
}

// destroy_holder_and_weak_reference(this): its destructor — vtable, release +0x10, destroy the holder at +0xC, base destructor.
GT_FUNCTION(0x08A5D638u, destroy_holder_and_weak_reference, Word, (Game &game, Ptr<Object_08A5D638> self)) {
    constexpr u32 kVtable2578 = methods_08CD2578;
    self->method_table = kVtable2578;
    {
        GT_FRAME(0x10u);
        const u32 held = self->held;
        if (held != 0u) (void)gt_core_object_release_weak(game, held);
        (void)Symbol_release(game, address_of(self->symbol));
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

// clear_weak_object(this): func_08A5B8B8(this), then releases and clears the object at +0x10.
GT_FUNCTION(0x08A5D6D0u, clear_weak_object, Void, (Game &game, Ptr<Object_08A5D6D0> self)) {
    GT_FRAME(0x10u);
    (void)func_08A5B8B8(game);
    const u32 held = self->weak_object;
    if (held != 0u) (void)gt_core_object_release_weak(game, held);
    self->weak_object = 0u;
}

GT_FUNCTION(0x08A5D70Cu, hULong_the_class, Word, (Game &game)) {
    return g_hulong_class;
}

GT_FUNCTION(0x08A5D718u, hULong_holder_class, Word, (Game &game)) {
    return hULong_the_class(game);
}

GT_FUNCTION(0x08A5D720u, hULong_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hulong_class = result;
    return result;
}

GT_FUNCTION(0x08A5D744u, hULong_forget_class, Word, (Game &game)) {
    g_hulong_class = 0u;
    return ((data_h_ulong_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A5D750u, hULong_construct, Word, (Game &game, Ptr<hULong> self, u32, Ptr<u32> second, u32 third)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->low_word = second;
    self->high_word = third;
    self->method_table = pointer_cast<Object_08A5D750_0>(methods_of_hULong);
    return methods_of_hULong;
}

// 0x08A5D7F0 (76 B): copies the +0x18/+0x1C pair of a1 into a0 and sets vtable 0x08CB8688; v0 = the copied first word.
GT_FUNCTION(0x08A5D7F0u, hULong_construct_2, Word, (Game &game, Ptr<hULong> dst, Ptr<Object_08A5D7F0_1> src)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(dst), src);
    const Ptr<u32> first = src->f18;
    const u32 second = src->f1C;
    dst->low_word = first;
    dst->high_word = second;
    dst->method_table = pointer_cast<Object_08A5D750_0>(methods_of_hULong);
    return first;
}

// 0x08A5D83C (76 B): the same body as 0x08A5D7F0.
GT_FUNCTION(0x08A5D83Cu, hULong_construct_3, Word, (Game &game, Ptr<hULong> dst, Ptr<Object_08A5D7F0_1> src)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(dst), src);
    const Ptr<u32> first = src->f18;
    const u32 second = src->f1C;
    dst->low_word = first;
    dst->high_word = second;
    dst->method_table = pointer_cast<Object_08A5D750_0>(methods_of_hULong);
    return first;
}

GT_FUNCTION(0x08A5D8D4u, func_08A5D8D4, Void, (Game &game, Ptr<Object_08A5D8D4> self, u32, u32 first, u32 second)) {
    self->f18 = first;
    self->f1C = second;
}

GT_FUNCTION(0x08A5D8E0u, hULong_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A5D8E8u, func_08A5D8E8, DoubleWord, (Game &game, Ptr<Object_08A5D8E8> self)) {
    return pair(self->f18, self->f1C);
}

// Whether either of the words at +0x18 and +0x1C is non-zero.
GT_FUNCTION(0x08A5D8F4u, hULong_to_bool, Word, (Game &game, Ptr<hULong> self)) {
    const u32 high = self->high_word;
    const Ptr<u32> low = self->low_word;
    return (low | high) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A5D918u, hULong_to_int32, Word, (Game &game, Ptr<hULong> self)) {
    return self->low_word;
}

// func_08931970 with other constants:
GT_FUNCTION(0x08A5D920u, hULong_to_int64, DoubleWord, (Game &game, Ptr<hULong> self)) {
    return pair(self->low_word, self->high_word);
}

GT_FUNCTION(0x08A5D92Cu, hULong_to_uint8, Word, (Game &game, Ptr<hULong> self)) {
    return u8_at(game, self + 24u);
}

// The halfword at +0x18.
GT_FUNCTION(0x08A5D934u, hULong_to_uint16, Word, (Game &game, Ptr<hULong> self)) {
    return u16_at(game, self + 0x18u);
}

GT_FUNCTION(0x08A5D93Cu, hULong_to_uint32, Word, (Game &game, Ptr<hULong> self)) {
    return self->low_word;
}

GT_FUNCTION(0x08A5D944u, hULong_to_uint64, DoubleWord, (Game &game, Ptr<hULong> self)) {
    return pair(self->low_word, self->high_word);
}

// Templates of their families (the members are the batch 148 rows below).
GT_FUNCTION(0x08A5DA68u, hULong_byte_address, Word, (Game &game, Ptr<hULong> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 24u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A5DB74u, hULong_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_ulong_class_record, text_08CB0088, 0x20u, 0x08A5D720u, 0x08A5F244u, 0x08A5D744u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A5DBD0u, func_08A5DBD0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A5DBD8u, func_08A5DBD8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A5DBE0u, func_08A5DBE0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A5DBE8u, func_08A5DBE8, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A5DC48u, convert_to_ulong, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A5DC48_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hULong_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    convert_cell_to_ulong(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A5DDCCu, convert_value_to_ulong_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return convert_to_ulong(game, self, argument_value);
}

// 0x08A5DE78 (a0 = self, a1 kept by the allocator's a1 = 4, low_word, high_word): allocate 0x20, construct, store the block, consume.
GT_FUNCTION(0x08A5DE78u, make_long_object, Word, (Game &game, Ptr<u32> self, u32, u32 low_word, u32 high_word)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08A5D7A0> block = allocate_memory(game, 0x20u, 4u);
    adhoc_construct_long(game, block, 4u, low_word, high_word);
    put(game, sp, block);
    return Holder_copy(game, self, sp);
}

// 0x08A5E018 (a0 = container): allocates 0x20 bytes (alignment 4), constructs with 0x08A5D7A0(block, 0, 0, 0), then
// 0x08A76AB4(this, &block). v0 = that last call's answer.
GT_FUNCTION(0x08A5E018u, make_zero_long_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A5D7A0> allocated = allocate_memory(game, 0x20u, 4u);
    adhoc_construct_long(game, allocated, 0u, 0u, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A5E070u, construct_zero_long, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08A5D7A0> node = allocate_memory(game, 0x20u, 4u);
    adhoc_construct_long(game, node, 4u, 0u, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08A5E0C8u, assign_zero_long, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    construct_zero_long(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A5E108u, func_08A5E108, Word, (Game &game, Ptr<hULong> self)) {
    self->method_table = pointer_cast<Object_08A5D750_0>(methods_of_hULong);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5E118u, hULong_destroy, Word, (Game &game, Ptr<hULong> self)) {
    self->method_table = pointer_cast<Object_08A5D750_0>(methods_of_hULong);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5E128u, hULong_destroy_and_free, Void, (Game &game, Ptr<hULong> self)) {
    self->method_table = pointer_cast<Object_08A5D750_0>(methods_of_hULong);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A5E680u, compare_equal, Void, (Game &game, Ptr<Object_08A5E680> self, u32 out, u32, Ptr<Object_08A5E680_3> operand)) {
    char mode = '=';
    const Ptr<Object_08A5E680_object> object = operand->f0;
    const u32 low = self->low;
    const u32 high = self->high;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult other = call_pointer(game, object->f0->f50, {object});
    const bool same = other.v0 == low && other.v1 == high;
    const bool flag = mode == '=' ? same : mode == '!' ? !same : high < other.v1 || (high == other.v1 && low < other.v0);
    (void)adhoc_new_bool_object(game, address_of(local_0), flag ? 1u : 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// 64-bit comparison (compare_u64_value): compare_not_equal (not equal).
GT_FUNCTION(0x08A5E71Cu, compare_not_equal, Void, (Game &game, Ptr<Object_08A5E71C> self, u32 out, u32, Ptr<Object_08A5E71C_3> operand)) {
    char mode = '!';
    const Ptr<Object_08A5E71C_object> object = operand->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult other = call_pointer(game, object->f0->f50, {object});
    const bool same = other.v0 == low && other.v1 == high;
    const bool flag = mode == '=' ? same : mode == '!' ? !same : high < other.v1 || (high == other.v1 && low < other.v0);
    (void)adhoc_new_bool_object(game, address_of(local_0), flag ? 1u : 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// 64-bit comparisons (compare_u64_value): compare_less_2 (less), compare_equal (equal).
GT_FUNCTION(0x08A5E91Cu, compare_less_2, Void, (Game &game, Ptr<Object_08A5E91C> self, u32 out, u32, Ptr<Object_08A5E91C_3> other_holder)) {
    char mode = 'l';
    const Ptr<Object_08A5E91C_object> object = other_holder->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult other = call_pointer(game, object->f0->f50, {object});
    const bool same = other.v0 == low && other.v1 == high;
    const bool flag = mode == '=' ? same : mode == '!' ? !same : high < other.v1 || (high == other.v1 && low < other.v0);
    (void)adhoc_new_bool_object(game, address_of(local_0), flag ? 1u : 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A5EACCu, negate_long_value_into_out, Word, (Game &game, Ptr<Object_08A5EACC> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 negated_low = 0u - self->low_word;
    const u32 borrow = negated_low != 0u ? 1u : 0u;
    const u32 negated_high = 0u - self->high_word - borrow;
    adhoc_new_long_object(game, &slot, borrow, negated_low, negated_high);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

// 0x08A5DEE8(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
GT_FUNCTION(0x08A5EB24u, copy_value_2, Word, (Game &game, Ptr<Object_08A5EB24> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_long_object(game, &slot, out, self->low_word, self->high_word);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A5EB6C: bumps the 64-bit counter at self+0x18 / self+0x1C, passes (carry, low, high) to 0x08A5DEE8 over the local frame, pushes
// the frame value into holder (0x08A5BAD8 when holder is not the frame) and releases the frame with 0x08A5B9EC.
GT_FUNCTION(0x08A5EB6Cu, pre_increment_value, Word, (Game &game, Ptr<Object_08A5EB6C> self, u32 holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = self->low_word;
    const u32 next = low + 1u;
    const u32 carry = next < low ? 1u : 0u;
    const u32 high = carry + self->high_word;
    self->low_word = next;
    self->high_word = high;
    adhoc_new_long_object(game, &local_0, carry, next, high);
    if (holder != address_of(local_0)) gt_core_holder_reset(game, holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A5ECF4 (a0 = the object, a1 = the destination, a3 = the source): the 64-bit word at +0x18 of the object ANDed
// with what the object at *a3 returns from its virtual at +0x50 (v0 / v1); 0x08A5DEE8(sp, a1, low, high) builds the
// value, then it is assigned into *a1 and destroyed.
GT_FUNCTION(0x08A5ECF4u, bitwise_and_value, Word, (Game &game, Ptr<Object_08A5ECF4> self, u32 destination, u32, Ptr<Object_08A5ECF4_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5ECF4_object> object = source->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    if (object == 0u) gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult limits = call_pointer(game, object->f0->f50, {object});
    adhoc_new_long_object(game, &local_0, limits.a1, low & limits.v0, high & limits.v1);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A5EE14: the same with an exclusive OR.
GT_FUNCTION(0x08A5EE14u, bitwise_xor_value, Word, (Game &game, Ptr<Object_08A5EE14> self, u32 destination, u32, Ptr<Object_08A5EE14_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5EE14_object> object = source->f0;
    const u32 low = self->low_word;
    const u32 high = self->high_word;
    if (object == 0u) gt_core_null_object_check(game);
    high_word_before(game, object->f0);  // the vtable: the high word of a method that returns none
    const GuestResult limits = call_pointer(game, object->f0->f50, {object});
    adhoc_new_long_object(game, &local_0, limits.a1, low ^ limits.v0, high ^ limits.v1);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A5EEA4 (a0 = object with a 64-bit value at +0x18/+0x1C, a1 = output, object = pointer to a source): the source's
// virtual +0x50 is the shift amount, the value is shifted left into (low, high), 0x08B6EE4C runs, and 0x08A5DEE8 builds
// the result at sp, which is assigned to a1 when a1 is not sp and destroyed. v0 = the destroy's.
GT_FUNCTION(0x08A5EEA4u, shift_left_long, Word, (Game &game, Ptr<Object_08A5EEA4> self, u32 out, u32, Ptr<Object_08A5EEA4_3> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5EEA4_source> source = object->source;
    const u32 low = self->f18;
    const u32 high = self->high_word;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 shift = call_pointer(game, source->method_table->f50, {source}).v0;
    const u32 upper = (high << (shift & 31u)) | ((low >> 1) >> ((~shift) & 31u));
    const u32 lower = low << (shift & 31u);
    const u32 answer = compare_signed_int64(game, shift & 0x20u, 0u, 0u, 0u);
    u32 second = lower;
    u32 first = upper;
    if ((answer ^ 1u) != 0u) {
        first = lower;
        second = 0u;
    }
    adhoc_new_long_object(game, &local_0, 0u, second, first);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08A5EF7C (a0 = the source object, a1 = the destination value, a3 = the shift object): the shift-right twin of
// 0x08A5EEA4. The 64-bit value at source + 0x18 (low) and + 0x1C (high) is shifted right by the count a virtual call on
// the shift object's word returns (vtable slot 0x50; 0x08A5BB7C(0x08CB0080) when the word is null). The shifted pair is
// built on the frame by 0x08A5DEE8(frame, 0, low, high), copied into the destination by 0x08A5BAD8 unless the destination
// is the frame itself, and the temporary is destroyed by 0x08A5B9EC. A count of 32 or more moves the shifted high word
// into the low word and clears the high one; 0x08B6EE4C tests that on the count's bit 5, as the original does.
GT_FUNCTION(0x08A5EF7Cu, shift_right_unsigned_long, Word, (Game &game, Ptr<Object_08A5EF7C> source, u32 destination, u32, Ptr<Object_08A5EF7C_3> shift_source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5EF7C_shift_object> shift_object = shift_source->shift_object;
    const u32 value_low = source->low_word;
    const u32 value_high = source->high_word;
    if (shift_object == 0u) gt_core_null_object_check(game);
    const u32 count = call_pointer(game, shift_object->method_table->f50, {shift_object}).v0;
    const u32 shift = count & 31u;
    const u32 moved_low = ((value_high << 1u) << ((~count) & 31u)) | (value_low >> shift);
    const u32 moved_high = value_high >> shift;
    const u32 high_bit = compare_signed_int64(game, count & 0x20u, 0u, 0u, 0u);
    u32 low = moved_low;
    u32 high = moved_high;
    if ((high_bit ^ 1u) != 0u) {
        low = moved_high;
        high = 0u;
    }
    adhoc_new_long_object(game, &local_0, 0u, low, high);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A5F374u, hUInt_the_class, Word, (Game &game)) {
    return g_huint_class;
}

GT_FUNCTION(0x08A5F380u, hUInt_holder_class, Word, (Game &game)) {
    return hUInt_the_class(game);
}

GT_FUNCTION(0x08A5F388u, hUInt_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_huint_class = result;
    return result;
}

GT_FUNCTION(0x08A5F3ACu, hUInt_forget_class, Word, (Game &game)) {
    g_huint_class = 0u;
    return ((data_h_uint_class_id) & 0xFFFF0000u);
}

// 0x08A5F3B8: func_272ACC(this, a1); this+0x14 = a1; this+0 = 0x08CBDFD0; v0 = 0x08CBDFD0.
GT_FUNCTION(0x08A5F3B8u, hUInt_construct_2, Word, (Game &game, Ptr<hUInt> self, Ptr<u8> value)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f14 = value;
    self->method_table = pointer_cast<Object_08A5F3B8_0>(methods_of_hUInt);
    return methods_of_hUInt;
}

GT_FUNCTION(0x08A5F3F8u, hUInt_construct, Void, (Game &game, Ptr<hUInt> object, Ptr<u8> initial_value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<hUInt> self = object;
        const Ptr<u8> value = initial_value;
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->f14 = value;
        self->method_table = pointer_cast<Object_08A5F3B8_0>(methods_of_hUInt);
    }
}

GT_FUNCTION(0x08A5F438u, hUInt_construct_3, Word, (Game &game, Ptr<hUInt> self, Ptr<Object_08A5D7F0_1> src)) {
    {
        GT_FRAME(0x10u);
        hObject_construct_2(game, pointer_cast<Object_0881C378>(self), src);
    }
    self->f14 = src->begin;
    self->method_table = pointer_cast<Object_08A5F3B8_0>(methods_of_hUInt);
    return methods_of_hUInt;
}

GT_FUNCTION(0x08A5F47Cu, hUInt_construct_4, Word, (Game &game, Ptr<hUInt> self, Ptr<Object_08A5D7F0_1> src)) {
    {
        GT_FRAME(0x10u);
        hObject_construct_2(game, pointer_cast<Object_0881C378>(self), src);
    }
    self->f14 = src->begin;
    self->method_table = pointer_cast<Object_08A5F3B8_0>(methods_of_hUInt);
    return methods_of_hUInt;
}

GT_FUNCTION(0x08A5F504u, func_08A5F504, Void, (Game &game, Ptr<Object_08A5F504> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08A5F50Cu, hUInt_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A5F514u, func_08A5F514, Word, (Game &game, Ptr<Object_08A5F514> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A5F51Cu, hUInt_to_bool, Word, (Game &game, Ptr<hUInt> self)) {
    return self->f14 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A5F538u, hUInt_to_int32, Word, (Game &game, Ptr<hUInt> self)) {
    return self->f14;
}

// func_08A12C40 with other constants:
GT_FUNCTION(0x08A5F540u, hUInt_to_int64, DoubleWord, (Game &game, Ptr<hUInt> self)) {
    return pair(self->f14, 0x0u);
}

GT_FUNCTION(0x08A5F54Cu, hUInt_to_uint8, Word, (Game &game, Ptr<hUInt> self)) {
    return u8_at(game, self + 20u);
}

// hULong_to_uint16 with other constants:
GT_FUNCTION(0x08A5F554u, hUInt_to_uint16, Word, (Game &game, Ptr<hUInt> self)) {
    return u16_at(game, self + 0x14u);
}

GT_FUNCTION(0x08A5F55Cu, hUInt_to_uint32, Word, (Game &game, Ptr<hUInt> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A5F564u, hUInt_to_uint64, DoubleWord, (Game &game, Ptr<hUInt> self)) {
    return pair(self->f14, 0x0u);
}

// The unsigned word at +0x14 as a float.
GT_FUNCTION(0x08A5F570u, hUInt_to_float, Float, (Game &game, Ptr<hUInt> self)) {
    const Ptr<u8> value = self->f14;
    const u32 halved = (value & 1u) | (value >> 1);
    float result = static_cast<float>(static_cast<s32>(value));
    if (static_cast<s32>(value) < 0) {
        result = static_cast<float>(static_cast<s32>(halved));
        result += result;
    }
    return result;
}

GT_FUNCTION(0x08A5F5E4u, hUInt_copy_from, Void, (Game &game, Ptr<hUInt> value, Ptr<Object_0896E9F4_1> source_object)) {
    GT_FRAME(0x10u);
    {
        const Ptr<hUInt> self = value;
        const Ptr<Object_0896E9F4_1> source = source_object;
        hObject_copy_from(game, pointer_cast<Object_08A7A3D4>(self), source_object);
        if (source != 0u) {
            const Ptr<u8> answer = source->f14;
            self->f14 = answer;
        }
    }
}

GT_FUNCTION(0x08A5F624u, hUInt_byte_address, Word, (Game &game, Ptr<hUInt> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 20u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A5F730u, hUInt_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_uint_class_record, text_08CB0100, 0x18u, 0x08A5F388u, 0x08A60A84u, 0x08A5F3ACu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A5F78Cu, func_08A5F78C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A5F794u, func_08A5F794, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A5F79Cu, func_08A5F79C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A5F7A4u, func_08A5F7A4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A5F800u, convert_to_uint, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A5F800_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hUInt_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    assign_uint_from_holder(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A5F8B0u, convert_value_to_uint, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    convert_to_uint(game, out, source);
}

GT_FUNCTION(0x08A5F980u, convert_value_to_uint_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return convert_to_uint(game, self, argument_value);
}

// 0x08A5FA2C: the same shape with a 0x18 block, construct 0x08A5F3F8 and init 0x08A76AB4.
GT_FUNCTION(0x08A5FA2Cu, hUInt_new_object_for, Word, (Game &game, Ptr<u32> out, u32 holder)) {
    GT_FRAME(0x20u);
    const Ptr<hUInt> object = allocate_memory(game, 0x18u, 4u);
    hUInt_construct(game, object, holder);
    put(game, frame.at(0u), object);
    return Holder_copy(game, out, frame.at(0u));
}

// hUInt_copy_of_value(result, source) -> result: a value object built in the frame by hUInt_new_object_for_2(temp, source->+0x14) is
// handed to Holder_copy_3(result, temp), then destroyed.
GT_FUNCTION(0x08A5FB60u, hUInt_copy_of_value, Word, (Game &game, Ptr<hUInt> result, Ptr<Object_08A5FB60_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    hUInt_new_object_for_2(game, &temporary, source->f14);
    Holder_copy_3(game, result, &temporary);
    gt_core_holder_destroy(game, &temporary);
    return result;
}

// 0x08A5FBA4 (a0 = container): allocates 0x18 bytes (alignment 4), runs 0x08A5F3F8 on the fresh block with a1 = 0,
// then hands the block to 0x08A76AB4(this, &block). v0 = that last call's answer.
GT_FUNCTION(0x08A5FBA4u, make_zero_uint_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hUInt> allocated = allocate_memory(game, 0x18u, 4u);
    hUInt_construct(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A5FBF8u, make_zero_uint_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<hUInt> node = allocate_memory(game, 0x18u, 4u);
    hUInt_construct(game, node, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08A5FC4Cu, assign_zero_uint, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    make_zero_uint_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A5FC8Cu, func_08A5FC8C, Word, (Game &game, Ptr<hUInt> self)) {
    self->method_table = pointer_cast<Object_08A5F3B8_0>(methods_of_hUInt);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5FC9Cu, hUInt_destroy, Word, (Game &game, Ptr<hUInt> self)) {
    self->method_table = pointer_cast<Object_08A5F3B8_0>(methods_of_hUInt);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A5FCACu, hUInt_destroy_and_free, Void, (Game &game, Ptr<hUInt> self)) {
    self->method_table = pointer_cast<Object_08A5F3B8_0>(methods_of_hUInt);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A5FDE8u, multiply_word_field_by_boxed_value, Word, (Game &game, Ptr<Object_08A5FDE8> self, u32 result_holder, u32, Ptr<Object_08A5FDE8_3> factor_holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5FDE8_object> object = factor_holder->factor;
    const u32 field = self->f14;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 count = call_pointer(game, object->method_table->f4C, {object}).v0;
    hUInt_new_object_for_2(game, &local_0, field * count);
    if (result_holder != address_of(local_0)) (void)gt_core_holder_reset(game, result_holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
