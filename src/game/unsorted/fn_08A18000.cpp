// Functions from 08A18000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08A1804C: tail call into 0x0896A35C. a0 = the original a1; a1/a2 are chosen by whether word(word(self)) is zero
// (zero: a1 = a2, a2 = a3; non-zero: a1 = a3, a2 = a2), with a3 = 0, t0 = 0, t1 = a3, t2 = a1.
GT_FUNCTION(0x08A1804Cu, get_position_maybe_transposed, Void, (Game &game, Ptr<Object_08A17B38> self, Ptr<Object_08808D54> arg1, Ptr<float> arg2, Ptr<float> arg3)) {
    const u32 flag = self->answer->f0;
    if (flag == 0u) {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(arg1), arg2, arg3, 0u, 0u);
    } else {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(arg1), arg3, arg2, 0u, 0u);
    }
}

// 0x08A18764 (a0 = self): 0x08B22594(self, 0, 0); vtable 0x08CD05F0; 0x08B20BA0(self+0x260); the four words
// self+0x280 / 0x284 / 0x288 / 0x28C are cleared. v0 = 0.
GT_FUNCTION(0x08A18764u, Class_08CD05F0_construct, Word, (Game &game, Ptr<Object_08A18764> self)) {
    GT_FRAME(0x10u);
    Class_08CD9560_construct(game, pointer_cast<Object_08B21A98>(self), 0u, 0u);
    self->method_table = pointer_cast<Object_089C69FC_table>(methods_08CD05F0);
    initialize_halfword_header(game, address_of(self->header));
    self->f28C = 0u;
    self->low = 0u;
    self->high = 0u;
    self->f288 = 0u;
    return 0u;
}

// Class_08CD05F0_construct_2(this): Class_08CD9560_construct(this, 0, 0), vtable 0x08CD05F0, initialize_halfword_header(this + 0x260), +0x28C = +0x280 =
// +0x284 = +0x288 = 0.
GT_FUNCTION(0x08A187BCu, Class_08CD05F0_construct_2, Void, (Game &game, Ptr<Object_08A18764> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9560_construct(game, pointer_cast<Object_08B21A98>(self), 0u, 0u);
        self->method_table = pointer_cast<Object_089C69FC_table>(methods_08CD05F0);
        (void)initialize_halfword_header(game, address_of(self->header));
    }
    self->f28C = 0u;
    self->low = 0u;
    self->high = 0u;
    self->f288 = 0u;
}

GT_FUNCTION(0x08A18814u, func_08A18814, Word, (Game &game, Ptr<Object_08A18764> self)) {
    self->method_table = pointer_cast<Object_089C69FC_table>(methods_08CD05F0);
    return func_08B22550(game, pointer_cast<Object_08B21A98>(self));
}

GT_FUNCTION(0x08A18824u, Class_08CD05F0_destroy, Word, (Game &game, Ptr<Object_08A18764> self)) {
    self->method_table = pointer_cast<Object_089C69FC_table>(methods_08CD05F0);
    return func_08B22550(game, pointer_cast<Object_08B21A98>(self));
}

GT_FUNCTION(0x08A18834u, Class_08CD05F0_destroy_and_free, Void, (Game &game, Ptr<Object_08A18764> self)) {
    self->method_table = pointer_cast<Object_089C69FC_table>(methods_08CD05F0);
    {
        GT_FRAME(0x10u);
        func_08B22550(game, pointer_cast<Object_08B21A98>(self));
    }
    operator_delete(game, self);
}

// Field 0xF4u of the object at +0x60.
GT_FUNCTION(0x08A18868u, func_08A18868, Word, (Game &game, Ptr<Object_08A18868> self)) {
    const Ptr<Object_08A18868_object> object = self->f60;
    return object->fF4;
}

// Field 0xF0u of the object at +0x60.
GT_FUNCTION(0x08A1899Cu, func_08A1899C, Word, (Game &game, Ptr<Object_08A1899C> self)) {
    const Ptr<Object_08A1899C_object> object = self->f60;
    return object->fF0;
}

GT_FUNCTION(0x08A189A8u, func_08A189A8, Word, (Game &game, Ptr<Object_08A18764> self)) {
    const Ptr<Object_08A189A8_inner> inner = self->inner;
    return inner->fF4;
}

GT_FUNCTION(0x08A189B4u, func_08A189B4, Word, (Game &game, Ptr<Object_08A18764> self)) {
    const Ptr<Object_08A189A8_inner> inner = self->inner;
    return inner->fF0;
}

// Members forwarded through set_attached_object (after set_weak_object): Class_08CD0618_set_weak_and_attached_object, Class_08CD40C8_set_weak_and_attached_object,
// Class_08CD43D8_set_weak_and_attached_object (each with its own null-object message).
GT_FUNCTION(0x08A18E48u, Class_08CD0618_set_weak_and_attached_object, Word, (Game &game, Ptr<Object_08A18E28> self, u32 x)) {
    GT_FRAME(0x10u);
    set_weak_object(game, pointer_cast<Object_08A5D4A0>(self), x);
    const Ptr<Object_08808D54> object = self->core_holder;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    return set_attached_object(game, pointer_cast<Object_08A7BE18>(object), x);
}

GT_FUNCTION(0x08A18E98u, func_08A18E98, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A18EA0u, func_08A18EA0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A18EA8u, func_08A18EA8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A18EB0u, func_08A18EB0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

// 0x08A18EB8 (a0 = object, a1 = value): key = 0x08A7BCC0(value); 0x08A5D5A0(object, key); the object's word 0 becomes the vtable
// 0x08CD0618; last 0x089BAC3C(object + 0x14, &the value stored on the frame).
GT_FUNCTION(0x08A18EB8u, Class_08CD0618_construct, Void, (Game &game, Ptr<Object_08A18E28> object, Ptr<Object_08808D54> value)) {
    GT_FRAME(0x20u);
    const u32 key = func_08A7BCC0(game, value);
    Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(object), key);
    object->method_table = methods_08CD0618;
    put(game, frame.at(0u), value);
    func_089BAC3C(game, address_of(object->core_holder), frame.at(0u));
}

// New objects handed to a wrapper: wrap_in_new_object (24 bytes, Class_08CD0618_construct, func_08A5D40C), StringObject_make
// (24, hString_construct, Holder_copy), Class_08CD20C0_new_object_for (20, Class_08CD20C0_construct_2, func_08A7263C), store_new_byte_holder
// (24, hByte_construct with a signed byte, Holder_copy), Class_08CD03E0_new_object_for (40, Class_08CD03E0_construct_2,
// func_089FE2D8), ArrayObject_make (36, hArray_construct_2, Holder_copy), hFileStream_new_object_for (328, hFileStream_construct,
// func_08A71E10), hIterator_new_object_for_2 (24, hIterator_construct, Holder_copy).
GT_FUNCTION(0x08A18F14u, wrap_in_new_object, Void, (Game &game, u32 self, Ptr<Object_08808D54> wrapped_object)) {
    const Ptr<Object_08808D54> x = false ? Ptr<Object_08808D54>(static_cast<u32>(static_cast<s32>(static_cast<s8>(wrapped_object)))) : wrapped_object;
    GT_FRAME(0x20u);
    const Ptr<Object_08A18E28> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD0618_construct(game, object, x);
    put(game, frame.at(0u), object);
    func_08A5D40C(game, self, frame.at(0u));
}

// 0x08A18F74 (a0 = self, a1 = argument): block = 0x08A7BCC0(a1); 0x08A5D5A0(self, block); vtable 0x08CD0618; then
// 0x089BAC3C(self+0x14, &local) with local = a1.
GT_FUNCTION(0x08A18F74u, Class_08CD0618_construct_2, Word, (Game &game, Ptr<Object_08A18E28> self, Ptr<Object_08808D54> argument_value)) {
    GT_FRAME(0x20u);
    const u32 value = func_08A7BCC0(game, argument_value);
    Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), value);
    self->method_table = methods_08CD0618;
    put(game, frame.at(0u), argument_value);
    return func_089BAC3C(game, address_of(self->core_holder), frame.at(0u));
}

// Members reset to a fresh value built from the table at kLookupTable: Class_08CD0618_clear_and_reset_value (func_089BAC3C),
// Class_08CD3A58_clear_object_and_member / Class_08CD3AA0_clear_and_reset_member (func_08A90470), Class_08CD3A18_clear_object_and_member (Holder_copy_2), Class_08CD40C8_clear_and_reset_member
// (func_08A7C0E0), Class_08CD43D8_clear_object_references (func_08A924F0) — all at +0x14 after clear_weak_object — and
// mWidget_destroy_tree_and_reset_value (func_0897D9C0 at +0xA0, after mNode_destroy_tree_if_mode_two).
GT_FUNCTION(0x08A18FD0u, Class_08CD0618_clear_and_reset_value, Void, (Game &game, Ptr<Object_08A18E28> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)clear_weak_object(game, pointer_cast<Object_08A5D6D0>(self));
    (void)func_089BAC3C(game, &local_0, kLookupTable);
    if (self + 0x14u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 0x14u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// ---- 0x08A19020: 0x089BB3A8(&local, a2, a2); assign local into this + 0x14 when it is not the slot itself;
// 0x08A5B9EC(&local). v0 is the last call's. ----
GT_FUNCTION(0x08A19020u, Class_08CD0618_set_node_holder, Word, (Game &game, Ptr<Object_08A18E28> self, u32, u32 arg)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mNode_holder_from(game, address_of(local_0), arg);
    if (self + 0x14u != address_of(local_0)) gt_core_holder_reset(game, self + 0x14u, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A190C4u, func_08A190C4, Word, (Game &game, Ptr<Object_08A18E28> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD0618;
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A190FCu, Class_08CD0618_destroy, Word, (Game &game, Ptr<Object_08A18E28> self)) {
    self->method_table = methods_08CD0618;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A19134u, Class_08CD0618_destroy_and_free, Void, (Game &game, Ptr<Object_08A18E28> self)) {
    self->method_table = methods_08CD0618;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->core_holder));
        destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
    }
    if (true) free_memory(game, self);
    else free_memory_2(game, self);
}

GT_FUNCTION(0x08A19688u, func_08A19688, Void, (Game &game, Ptr<Object_08A19688> self)) {
    put(game, self + 48u, 0u);
    self->f28 = 0u;
    self->f2C = 0u;
}

GT_FUNCTION(0x08A197F0u, func_08A197F0, Word, (Game &game, Ptr<Object_0897D5D0> self)) {
    return self->fC;
}

GT_FUNCTION(0x08A197F8u, Class_08CD0658_invoke_member_pointer, Word, (Game &game, Ptr<Object_08A19688> self, Ptr<Object_08A197F8_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A197F8_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08A197F8_slot> slot = object->base_address + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// build_file_path(this, a, b) -> join_path_parts(this, a, b, the string +0x4, 0 or 0x08C8E34C by the byte +0x34) when
// the string has a representation (word -12 of it), else 0.
GT_FUNCTION(0x08A19A9Cu, build_file_path, Void, (Game &game, Ptr<Object_08A19728> self, u32 out, u32 limit)) {
    const u32 text = self->text;
    if (word(game, text - 12u) == 0u) return;
    const u32 extra = self->use_default_extra == 0u ? data_default_file_path_extra.address : 0u;
    GT_FRAME(0x10u);
    join_path_parts(game, self, out, limit, text, extra);
}

// assign_screen_descriptor(this, const screen *source) -> this: assignment of a screen descriptor — name +0x4, size,
// flags, scale, the holder +0x24 and the tail fields.
GT_FUNCTION(0x08A19AE4u, assign_screen_descriptor, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08A13784_1> source)) {
    GT_FRAME(0x10u);
    (void)String_assign(game, address_of(self->f4), address_of(source->name));
    for (const u32 at : {8u, 12u}) put(game, self + at, word(game, source + at));
    for (const u32 at : {20u, 21u, 22u}) put8(game, self + at, source->f0[at]);
    put(game, self + 32u, word(game, source + 32u));
    put8(game, self + 23u, u8_at(game, source + 23u));
    put(game, self + 24u, word(game, source + 24u));
    put(game, self + 28u, word(game, source + 28u));
    if (self + 36u != source + 36u) (void)gt_core_holder_reset(game, self + 36u, word(game, source + 36u));
    for (const u32 at : {40u, 44u, 48u}) put(game, self + at, word(game, source + at));
    put8(game, self + 52u, source->f34);
}

// 0x08A19BA0 (self, value, holder): self->+0x28 = value; the object at *holder answers self->+0x2C through its virtual
// slot 0xDC (value = 0) and self->+0x30 is its word at +0x1C. A null *holder trips 0x08CA9DAC both times.
GT_FUNCTION(0x08A19BA0u, set_value_and_cache_answers, Void, (Game &game, Ptr<Object_08A19BA0> self, u32 value, Ptr<Object_089BF818_1> holder)) {
    GT_FRAME(0x10u);
    self->f28 = value;
    const Ptr<Object_08A19BA0_first> first = holder->f0;
    if (first == 0u) gt_core_null_object_check(game);
    self->cached_result = call_virtual(game, first, 0xDCu, {first, 0u}).v0;
    const Ptr<Object_08A19BA0_first> second = holder->f0;
    if (second == 0u) gt_core_null_object_check(game);
    const u32 answer = second->answer;
    self->answer = answer;
}

// 0x08A19C28 (a0 = this): constructor. Fields at +4..+0x34 set (0x08D74FD0 + 0xC at +4, 0x1E0 / 0x110, 1.0f at +0x18),
// 0x08A94CE8(this + 0x24), then a tail call of 0x08A19688(this). v0 = the first call's result.
GT_FUNCTION(0x08A19C28u, Class_08CD0658_construct, Void, (Game &game, Ptr<Object_08A19688> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD0658;
        self->string = &g_empty_string_table;
        self->f15 = 1u;
        self->f16 = 1u;
        self->f8 = 0x1E0u;
        self->fC = 0x110u;
        self->f18 = 1.0f;
        self->f14 = 0u;
        self->f17 = 0u;
        self->f1C = 0u;
        self->f20 = 0u;
        func_08A94CE8(game, address_of(self->core_holder));
        put8(game, self + 0x34u, 1u);
        self->f28 = 0u;
        self->f2C = 0u;
        put(game, self + 0x30u, 0u);
    }
    func_08A19688(game, self);
}

// Class_08CD0658_construct_2(this): constructor — vtable 0x08CD0658, an empty name, size 480 x 272, scale 1, flags, the
// member +0x24 (func_08A94CE8), then func_08A19688(this).
GT_FUNCTION(0x08A19CC0u, Class_08CD0658_construct_2, Void, (Game &game, Ptr<Object_08A19688> self)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    self->method_table = methods_08CD0658;
    self->string = kEmptyString;
    self->f15 = 1u;
    self->f16 = 1u;
    self->f8 = 480u;
    self->fC = 272u;
    self->f18 = 1.0f;
    self->f14 = 0u;
    self->f17 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    {
        GT_FRAME(0x10u);
        (void)func_08A94CE8(game, address_of(self->core_holder));
    }
    put8(game, self + 52u, 1u);
    for (const u32 at : {40u, 44u, 48u}) put(game, self + at, 0u);
    func_08A19688(game, self);
}

// 0x08A19D58 (a0 = self): vtable 0x08CD0658, 0x08A5B9EC(self + 0x24), the block at word(self+4) - 0xC freed unless it
// is the shared empty block 0x08D74FD0 and 0x08B60804(word-4, -1) is not positive; 0x0897D548(self) answers.
GT_FUNCTION(0x08A19D58u, destroy_string_and_holder, Word, (Game &game, Ptr<Object_08A19688> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD0658;
    gt_core_holder_destroy(game, address_of(self->core_holder));
    const u32 pointer = self->string;
    const u32 block = pointer - 0xCu;
     // the sentinel is also in v0 at the query
    if (block != &g_empty_string_sentinel &&
        static_cast<s32>(exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, block);
    }
    return func_0897D548(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A19ED4u, func_08A19ED4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_static_map_2_root;
    StringTree_erase_subtree(game, &g_static_map_2_map, argument_value);
}

GT_FUNCTION(0x08A19F24u, clear_static_string_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_static_map_2(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x08A1A08Cu, forward_static_map_name_registration, Void, (Game &game)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_static_map_2(game);
    }
    register_static_map_entry_names(game, value);
}

GT_FUNCTION(0x08A1A700u, func_08A1A700, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A1A708u, func_08A1A708, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A1A710u, func_08A1A710, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A1A718u, func_08A1A718, Void, (Game &game, u32 target, u32 source)) {
    gt_core_holder_copy(game, target, source);
}

// Class_08CD0678_construct(this): constructor — a list (kListInit), vtable 0x08CD0678, a key at +0xC (func_08969188 with
// kLookupTable), +0x10..+0x1C cleared and the flags +0x20 (low half cleared, bits 17 and 18 set, 16, 19 and
// 20 clear).
GT_FUNCTION(0x08A1A720u, Class_08CD0678_construct, Void, (Game &game, Ptr<Object_08A1A720> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        (void)Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
        self->method_table = methods_08CD0678;
        (void)func_08969188(game, address_of(self->fC), kLookupTable);
    }
    put16(game, self + 0x20u, 0u);
    const u32 flags = ((word(game, self + 0x20u) & ~0x10000u) | 0x20000u | 0x40000u) & ~0x180000u;
    self->f10 = 0u;
    put(game, self + 0x20u, flags);
    self->f14 = 0u;
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
}

// 0x08A1A794 (a0 = this): the vtable, the sub-object at +0xC, and the half at +0x20 that the flags word keeps with bits 16 and
// 19..20 fixed. v0 = the flags word.
GT_FUNCTION(0x08A1A794u, Class_08CD0678_construct_2, Word, (Game &game, Ptr<Object_08A1A720> self)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    self->method_table = methods_08CD0678;
    func_08969188(game, address_of(self->fC), &g_empty_holder);
    put16(game, self + 0x20u, 0u);
    self->f10 = 0u;
    u32 flags = word(game, self + 0x20u);
    flags &= ~0x10000u;
    flags |= 0x20000u;
    flags |= 0x40000u;
    flags &= ~(0x3u << 19);
    put(game, self + 0x20u, flags);
    self->f14 = 0u;
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    return flags;
}

GT_FUNCTION(0x08A1A808u, func_08A1A808, Word, (Game &game, Ptr<Object_08A1A720> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD0678;
        gt_core_holder_destroy(game, address_of(self->fC));
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A1A840u, Class_08CD0678_destroy, Word, (Game &game, Ptr<Object_08A1A720> self)) {
    self->method_table = methods_08CD0678;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->fC));
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

// Class_08CD0678_destroy_and_free(this): deleting destructor (member +0xC, func_08A5BB5C, 36 bytes).
GT_FUNCTION(0x08A1A878u, Class_08CD0678_destroy_and_free, Void, (Game &game, Ptr<Object_08A1A720> self)) {
    self->method_table = methods_08CD0678;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->fC));
        func_08A5BB5C(game, address_of(self->method_table));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A1A914u, Class_08CD0698_construct_2, Void, (Game &game, Ptr<Object_08A1A8C0> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD6B88_construct_2(game, pointer_cast<Object_08ACFF80>(self));
        self->method_table = methods_08CD0698;
        self->f64 = 0u;
        LightMutex_create(game, address_of(self->mutex));
        self->mutex.channel.waiters = 0u;
        func_08ABFF0C(game, address_of(self->f44), 1u);
    }
    func_08ABFF0C(game, address_of(self->f30), 1u);
}

GT_FUNCTION(0x08A1A9A0u, Class_08CD0698_destroy, Void, (Game &game, Ptr<Object_08A1A8C0> self)) {
    self->method_table = methods_08CD0698;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x68u);
    }
    func_08ACFFC4(game, pointer_cast<Object_08ACFF80>(self));
}

GT_FUNCTION(0x08A1A9D8u, Class_08CD0698_destroy_and_free, Void, (Game &game, Ptr<Object_08A1A8C0> self)) {
    self->method_table = methods_08CD0698;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 104u);
        func_08ACFFC4(game, pointer_cast<Object_08ACFF80>(self));
    }
    operator_delete(game, self);
}

// Class_08CD0698_update_and_process_input(this, dt): for the object get_value_locked finds — +0x90 filled once by get_current_thread_object();
// unless query_exit_game_flag() holds, its virtuals +0x114, process_held_input_events and +0x118(dt) — then
// update_pending_flag_and_signal(object).
GT_FUNCTION(0x08A1AB58u, Class_08CD0698_update_and_process_input, Void, (Game &game, Ptr<Object_08A1A8C0> self, float dt)) {
    u32 object;
    {
        GT_FRAME(0x20u);
        object = get_value_locked(game, self);
        if (object == 0u) return;
        if (self->mutex.channel.waiters == 0u) self->mutex.channel.waiters = get_current_thread_object(game);
        if (query_exit_game_flag(game) == 0u) {
            (void)call_slot(game, object, 0x114u, {object});
            (void)process_held_input_events(game, object);
            call_pointer(game, Ptr<Object_089771F4>(object)->method_table->f118, {object}, {dt});
        }
    }
    update_pending_flag_and_signal(game, object);
}

GT_FUNCTION(0x08A1B2DCu, mVoucher_the_class, Word, (Game &game)) {
    return g_m_voucher_class;
}

GT_FUNCTION(0x08A1B2E8u, mVoucher_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_voucher_class = result;
    return result;
}

GT_FUNCTION(0x08A1B30Cu, mVoucher_forget_class, Word, (Game &game)) {
    g_m_voucher_class = 0u;
    return ((data_voucher_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A1B318u, mVoucher_holder_class, Word, (Game &game)) {
    return mVoucher_the_class(game);
}

GT_FUNCTION(0x08A1B378u, func_08A1B378, Void, (Game &game, u32 self)) {
    release_handle_and_clear(game, self);
}

GT_FUNCTION(0x08A1B380u, func_08A1B380, Void, (Game &game, u32 self)) {
    release_handle_and_clear(game, self);
}

GT_FUNCTION(0x08A1B388u, func_08A1B388, Word, (Game &game, Ptr<Object_08A1B388> self)) {
    return func_08ACAFCC(game, self, self->f8);
}

GT_FUNCTION(0x08A1B390u, func_08A1B390, Word, (Game &game, Ptr<Object_08A1B390> self)) {
    return func_08ACAFD4(game, self, self->f8);
}

GT_FUNCTION(0x08A1B398u, func_08A1B398, Word, (Game &game, Ptr<Object_08A1B398> self)) {
    return func_08ACAFDC(game, self, self->f8);
}

GT_FUNCTION(0x08A1B3A0u, func_08A1B3A0, Word, (Game &game, Ptr<Object_08A1B3A0> self)) {
    return func_08ACAFE4(game, self, self->f8);
}

GT_FUNCTION(0x08A1B3A8u, func_08A1B3A8, Word, (Game &game, Ptr<Object_08A1B3A8> self)) {
    return func_08ACAFEC(game, self, self->f8);
}

GT_FUNCTION(0x08A1B3B0u, func_08A1B3B0, Word, (Game &game, Ptr<Object_08A1B3B0> self)) {
    return func_08ACAFF4(game, self, self->f8);
}

GT_FUNCTION(0x08A1B3B8u, func_08A1B3B8, Word, (Game &game, Ptr<Object_08A1B3B8> first, Ptr<Object_08A1B3B8_1> second)) {
    (void)first;
    (void)second;
    return func_08ACAFFC(game, first, first->f8, second);
}

GT_FUNCTION(0x08A1B3C4u, func_08A1B3C4, Word, (Game &game, Ptr<Object_08A1B3C4> self)) {
    return func_08ACADA0(game, self, self->handle);
}

GT_FUNCTION(0x08A1B3CCu, func_08A1B3CC, Word, (Game &game, Ptr<Object_08A1B3CC> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A1B3D4u, mVoucher_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_voucher_class_record, text_08CAA0A8, 0x1Cu, 0x08A1B2E8u, 0x08A1BE64u, 0x08A1B30Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A1B430u, func_08A1B430, Word, (Game &game, Ptr<Object_08A1B430> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A1B438u, func_08A1B438, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A1B440u, func_08A1B440, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A1B448u, func_08A1B448, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A1B450u, func_08A1B450, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A1B458u, mVoucher_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A1B458_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mVoucher_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A1B570u, mVoucher_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mVoucher_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A1B5B0u, mVoucher_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return mVoucher_take_or_empty(game, object, argument_value);
}

GT_FUNCTION(0x08A1BE70u, mVoucher_construct_2, Void, (Game &game, Ptr<mVoucher> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mVoucher;
    const Ptr<Object_08A1B34C> member = static_cast<u32>(operator_new(game, 0xCu));
    initialize_static_pair_and_slot_2(game, member);
    self->handle.member = member;
    if (g_m_voucher_is_ready->is_initialized == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_m_voucher_is_ready))) != 0) {
        g_m_voucher_methods = methods_08CD0D58;
        cxa_guard_release(game, &g_m_voucher_is_ready);
    }
    self->handle.f4 = &g_m_voucher_methods;
}

// Constructor: vtable 0x08CD0C48u at +0; a member of 0xCu bytes from 0x08B62344, built by 0x08A1B34Cu, at +0x14u.
// Its function-local static at 0x08D77110u (guard byte 0x08D77108u; first use: 0x08B6441C takes the guard, then vtable 0x08CD0D58u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08A1BF20u, mVoucher_construct, Void, (Game &game, Ptr<mVoucher> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mVoucher;
    const Ptr<Object_08A1B34C> member = static_cast<u32>(operator_new(game, 0xCu));
    initialize_static_pair_and_slot_2(game, member);
    self->handle.member = member;
    const Ptr<Object_08A1BF20_handle> handle = address_of(self->handle);
    const Ptr<s8> guard = pointer_cast<s8>(&g_m_voucher_is_ready);
    const Ptr<u32> object = &g_m_voucher_methods;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CD0D58;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x08A1BFD0u, mVoucher_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mVoucher> object = allocate_memory(game, 28u, 4u);
    (void)mVoucher_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

} // namespace gt::game
