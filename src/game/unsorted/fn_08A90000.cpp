// Functions from 08A90000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Forwards with a zero second argument and the others shifted up.
GT_FUNCTION(0x08A90344u, func_08A90344, Void, (Game &game, Ptr<Object_08A192D4_1> self, u32 key, u32 third, u32 reference)) {
    remove_matching_entries(game, self, 0u, key, third, reference);
}

GT_FUNCTION(0x08A9035Cu, hCode_the_class, Word, (Game &game)) {
    return g_code_class_handle;
}

GT_FUNCTION(0x08A90368u, hCode_holder_class, Word, (Game &game)) {
    return hCode_the_class(game);
}

GT_FUNCTION(0x08A90370u, hCode_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_code_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A90394u, hCode_forget_class, Word, (Game &game)) {
    g_code_class_handle = 0u;
    return ((data_h_code_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A903A0u, hCode_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_code, text_08CB1DD4, 0x34u, 0x08A90370u, 0x08A907C0u, 0x08A90394u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A903FCu, hCode_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A903FC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hCode_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A90468u, func_08A90468, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A90470u, func_08A90470, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A90478u, func_08A90478, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A90480u, func_08A90480, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

// 0x08A90488 (172 B): the release_chain shape written out. The asm leaves a1 = v (the word at sp) for the last call on
// both paths (the delay slot of `beqz v0`), so that call passes v explicitly; the branch to 0x08A5BAD8 keeps a1 = v too.
GT_FUNCTION(0x08A90488u, hCode_take_or_empty, Word, (Game &game, Ptr<u32> self, Ptr<Object_08A90488_1> slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, sp, 0u);
    const u32 object = slot->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), 0u);
        return 1u;
    }
    const u32 a = hCode_holder_class(game);
    const u32 b = gt_game_isInstanceOf(game, object, a);
    if (b != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), slot->f0);
        return 1u;
    }
    Holder_make_empty(game, address_of(sp));
    u32 succeeded = 0u;
    const u32 v = sp;
    if (v != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), v);
        succeeded = 1u;
    }
    gt_core_holder_destroy(game, &sp);
    return succeeded;
}

GT_FUNCTION(0x08A90534u, hCode_holder_from, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hCode_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A90574u, hCode_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hCode_take_or_empty(game, self, argument_value);
}

// hCode_destroy_and_free(this): deleting destructor — vtable 0x08CB6C98, reset_code_and_release_owner, the value +0x30, the vectors
// +0x24 and +0x18 (destroy_elements_2, storage freed), the reference +0x14, base SlotObject_destroy, 52 bytes freed.
GT_FUNCTION(0x08A90950u, hCode_destroy_and_free, Void, (Game &game, Ptr<hCode> self)) {
    self->method_table = methods_of_hCode;
    GT_FRAME(0x20u);
    (void)reset_code_and_release_owner(game, self);
    (void)gt_core_holder_destroy(game, address_of(self->holder));
    for (const auto [vector, scratch] : {std::pair{36u, 1u}, std::pair{24u, 0u}}) {
        (void)destroy_elements_2(game, word(game, self + vector), word(game, self + vector + 4u), frame.at(scratch));
        if (const u32 data = word(game, self + vector); data != 0u)
            (void)free_memory(game, data);
    }
    if (const u32 reference = self->weak_reference; reference != 0u) (void)gt_core_object_release_weak(game, reference);
    (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// 0x220 (0x08A90B18, a0 = object): stores the vtable 0x08CB6C98 at +0, runs 0x08A90888, destroys the member at +0x30
// and releases the two vectors at +0x24 and +0x18 (0x08C2AE8C / 0x08A5BC54), then the member at +0x14 when it is not
// null (0x08A5B930) and goes on in 0x08A780B0(object). v0 = its answer.
GT_FUNCTION(0x08A90B18u, hCode_destroy_2, Word, (Game &game, Ptr<hCode> self)) {
    // a1..a3 come in from the caller and the asm passes them on untouched wherever it does not write them.
    GT_FRAME(0x20u);
    self->method_table = methods_of_hCode;
    reset_code_and_release_owner(game, self);
    gt_core_holder_destroy(game, address_of(self->holder));
    // Vector at +0x24 (scratch sp+1). The asm sets a1 = (end - begin) >> 2 << 2 and a2 = 4 whether or not the
    // release runs (the sll sits in the delay slot of the beqz), so both are read after the prepare call.
    const Ptr<Object_08C2C1FC> first = address_of(self->f24);
    destroy_elements_2(game, pointer_cast<u32>(first->begin), first->end, frame.at(1u));
    const Ptr<Object_08C2B76C_2> first_begin = first->begin;
    if (first_begin != 0u) free_memory(game, first_begin);
    // Vector at +0x18 (scratch sp+0), the same way.
    const Ptr<Object_08C2C1FC> second = address_of(self->f18);
    destroy_elements_2(game, pointer_cast<u32>(second->begin), second->end, frame.at(0u));
    const Ptr<Object_08C2B76C_2> second_begin = second->begin;
    if (second_begin != 0u) free_memory(game, second_begin);
    // After that the asm's a1 is second_count and a2 is 4 on both paths; a3 is still inherited.
    const u32 member = self->weak_reference;
    if (member != 0u) gt_core_object_release_weak(game, member);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// set_weak_smart_pointer(this, x): the smart pointer at +0x14 = x (gt_core_object_retain_weak retains, gt_core_object_release_weak releases).
GT_FUNCTION(0x08A90BF4u, set_weak_smart_pointer, Void, (Game &game, Ptr<Object_08A90BF4> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        if (x != 0u) (void)gt_core_object_retain_weak(game, x);
        const u32 answer = self->weak_pointer;
        if (answer != 0u) (void)gt_core_object_release_weak(game, answer);
    }
    self->weak_pointer = x;
}

// 0x08A90C48 (self = a0, source = a1): 0x08A782D8(self, source) then vtable 0x08CB6C98 at self+0 and +0x14 = 0. The two
// arrays source+0x18 {begin, end} and source+0x24 {begin, end} are copied into self+0x18 / self+0x24 as
// {buffer, used, buffer + bytes} with bytes = (end - begin) & ~3: 0x08A5BC20(bytes, 4) allocates and 0x08C2AED8(begin,
// end, buffer, &flag) decompresses (the flag words are the two bytes of the frame). source+0x30 is copied to self+0x30
// by 0x08AB5004.
GT_FUNCTION(0x08A90C48u, hCode_construct_3, Word, (Game &game, Ptr<hCode> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x30u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), source);
    self->method_table = methods_of_hCode;
    self->weak_reference = 0u;
    const Ptr<u32> first_begin = source->f18;
    const u32 first_end = source->f1C;
    self->f18.begin = 0u;
    self->f18.end = 0u;
    self->f18.capacity = 0u;
    const u32 first_bytes = (first_end - first_begin) & ~3u;
    const Ptr<u32> first_buffer = allocate_memory(game, first_bytes, 4u);
    self->f18.begin = pointer_cast<Object_08C2B76C_2>(first_buffer);
    self->f18.end = pointer_cast<Object_08C2B76C_2>(first_buffer);
    self->f18.capacity = first_buffer + first_bytes;
    const Ptr<u32> first_used = copy_construct_elements(game, first_begin, first_end, first_buffer);
    self->f18.end = pointer_cast<Object_08C2B76C_2>(first_used);
    const Ptr<u32> second_begin = word(game, source + 0x24u);
    const u32 second_end = word(game, source + 0x28u);
    self->f24.begin = 0u;
    self->f24.end = 0u;
    self->f24.capacity = 0u;
    const u32 second_bytes = (second_end - second_begin) & ~3u;
    const Ptr<u32> second_buffer = allocate_memory(game, second_bytes, 4u);
    self->f24.begin = pointer_cast<Object_08C2B76C_2>(second_buffer);
    self->f24.end = pointer_cast<Object_08C2B76C_2>(second_buffer);
    self->f24.capacity = second_buffer + second_bytes;
    const Ptr<u32> second_used = copy_construct_elements(game, second_begin, second_end, second_buffer);
    self->f24.end = pointer_cast<Object_08C2B76C_2>(second_used);
    return func_08AB5004(game, address_of(self->holder), source + 0x30u);
}

// hCode_construct(this, const source *s): copy constructor — base hObject_construct_2, vtable 0x08CB6C98, the word
// vectors +0x18 and +0x24 copied, then +0x30 (func_08AB5004).
GT_FUNCTION(0x08A90D6Cu, hCode_construct, Void, (Game &game, Ptr<hCode> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x30u);
    (void)hObject_construct_2(game, pointer_cast<Object_0881C378>(self), source);
    self->method_table = methods_of_hCode;
    self->weak_reference = 0u;
    {
        const Ptr<Object_08C2C1FC> to = address_of(self->f18);
        const Ptr<Object_08A90D6C_from> from = source + 24u;
        const u32 bytes = (from->f4 - from->f0) & ~3u;
        to->end = 0u;
        to->begin = 0u;
        to->capacity = 0u;
        const Ptr<Object_08C2B76C_2> storage = allocate_memory(game, bytes, 4u);
        to->begin = storage;
        to->end = storage;
        to->capacity = storage + bytes;
        to->end = copy_construct_elements(game, from->f0, from->f4, storage);
    }
    {
        const Ptr<Object_08C2C1FC> to = address_of(self->f24);
        const Ptr<Object_08A90D6C_from_v2> from = source + 36u;
        const u32 bytes = (from->f4 - from->f0) & ~3u;
        to->end = 0u;
        to->begin = 0u;
        to->capacity = 0u;
        const Ptr<Object_08C2B76C_2> storage = allocate_memory(game, bytes, 4u);
        to->begin = storage;
        to->end = storage;
        to->capacity = storage + bytes;
        to->end = copy_construct_elements(game, from->f0, from->f4, storage);
    }
    func_08AB5004(game, address_of(self->holder), source + 48u);
}

GT_FUNCTION(0x08A90E90u, assign_from_2, Word, (Game &game, Ptr<Object_08A5B8B0> self, Ptr<Object_08A5D888_1> src)) {
    GT_FRAME(0x10u);
    if (self != src) {
        assign_tree(game, self, src);
        if (self + 0x18u != src + 0x18u) {
            copy_assign_element_vector(game, self + 0x18u, src + 0x18u);
        }
        if (self + 0x24u != src + 0x24u) {
            copy_assign_element_vector(game, address_of(self->element_vector), address_of(src->element_vector));
        }
        if (self + 0x30u != src + 0x30u) {
            gt_core_holder_reset(game, self + 0x30u, src->core_holder);
        }
        const Ptr<u8> cur = pointer_cast<u8>(self->string_vector.begin);
        if (cur != 0u) {
            gt_core_object_release_weak(game, cur);
        }
        self->string_vector.begin = 0u;
    }
    return self;
}

// hCode_construct_4(this = a0, value = a1): 0x08A76ACC, vtable 0x08CB6C98, +0x14/+0x18 and +0x24 (their words +0x1C/+0x20
// and +0x28/+0x2C) cleared; 0x08A5BC20(0x3C, 4) and 0x08AB50FC(value) build a value object, 0x08A5BAB8(+0x30, sp)
// assigns it to the member at +0x30 (reported through 0x08A5BB7C(0x08CB1E08) when null), whose +0x34 becomes value.
// v0 is the assignment's answer (the report's when the member was null).
GT_FUNCTION(0x08A90F2Cu, hCode_construct_4, Void, (Game &game, Ptr<hCode> self, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hCode;
    self->weak_reference = 0u;
    self->f18.begin = 0u;
    self->f18.end = 0u;
    self->f18.capacity = 0u;
    self->f24.begin = 0u;
    self->f24.end = 0u;
    self->f24.capacity = 0u;
    const Ptr<Object_08AB500C> object = allocate_memory(game, 0x3Cu, 4u);
    Class_08CD5798_construct_2(game, object);
    local_0.f0 = object;
    gt_core_holder_copy_2(game, self + 0x30u, &local_0);
    const Ptr<Object_08A907CC_object> member = self->holder;
    if (member == 0u) (void)gt_core_null_object_check(game);
    member->f34 = value;
}

// hCode_construct_2(this, x): constructor — base SlotObject_construct, vtable 0x08CB6C98, two empty vectors (+0x18,
// +0x24), +0x14 cleared, +0x30 = a new 60-byte Class_08CD5798_construct_2 object whose +0x34 = x.
GT_FUNCTION(0x08A90FE4u, hCode_construct_2, Void, (Game &game, Ptr<hCode> self, u32 x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hCode;
    for (const u32 at : {20u, 32u, 28u, 44u, 40u, 24u, 36u}) put(game, self + at, 0u);
    const Ptr<Object_08AB500C> object = allocate_memory(game, 60u, 4u);
    (void)Class_08CD5798_construct_2(game, object);
    local_0.f0 = object;
    (void)gt_core_holder_copy_2(game, self + 0x30u, &local_0);
    const Ptr<Object_08A907CC_object> held = self->holder;
    if (held == 0u) (void)gt_core_null_object_check(game);
    held->f34 = x;
}

GT_FUNCTION(0x08A91934u, Class_08CD43D8_set_weak_and_attached_object, Word, (Game &game, Ptr<Object_08A91914> self, u32 x)) {
    GT_FRAME(0x10u);
    set_weak_object(game, pointer_cast<Object_08A5D4A0>(self), x);
    const Ptr<Object_08808D54> object = self->held_class;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    return set_attached_object(game, pointer_cast<Object_08A7BE18>(object), x);
}

GT_FUNCTION(0x08A91984u, Class_08CD43D8_clear_object_references, Void, (Game &game, Ptr<Object_08A91914> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)clear_weak_object(game, pointer_cast<Object_08A5D6D0>(self));
    (void)func_08A924F0(game, address_of(local_0), kLookupTable);
    if (self + 0x14u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 0x14u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A919D4u, func_08A919D4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A919DCu, func_08A919DC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A919E4u, func_08A919E4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A919ECu, func_08A919EC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A919F4u, Class_08CD43D8_construct, Void, (Game &game, Ptr<Object_08A91914> self, u32 base_argument, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), base_argument);
            self->method_table = methods_08CD43D8;
        }
    }
    func_08A92500(game, address_of(self->held_class), argument_value);
}

// build_named_value_wrapper_2(holder *out, a, b): out wraps (func_08A5D40C) a new 24-byte Class_08CD43D8_construct(a, b).
GT_FUNCTION(0x08A91A38u, build_named_value_wrapper_2, Void, (Game &game, Ptr<u32> self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A91914> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD43D8_construct(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A5D40C(game, self, frame.at(0u));
}

// Copies self's name into `out`, collects a list for self's class (+0x14) and walks it: members owned by that class are
// applied to `out` (virtual +0x28); others with a live owner are looked up by name, applied if missing, and registered.
GT_FUNCTION(0x08A91AECu, Class_08CD43D8_declare_class_members, Void, (Game &game, Ptr<Object_08A91914> self, Ptr<Object_08A192D4_1> out)) {
    VisibleRegisters visible(game);
    GT_FRAME(0x80u);
    const Saved callers(game, frame, {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu}, {20u, 0x60u},
                                      {21u, 0x64u}, {22u, 0x68u}, {23u, 0x6Cu}, {30u, 0x70u}, {31u, 0x74u}});
    visible.set(7u, self);
    visible.set(4u, out);
    const u32 header = frame.at(0x34u);
    const u32 tree = frame.at(0x30u);
    GT_LOCAL(u32, owner_ref, 8u);
    GT_LOCAL(u32, owner_slot, 4u);
    GT_LOCAL(u32, text, 0xCu);
    GT_LOCAL(u32, found, 0x10u);
    GT_LOCAL(u32, wrapper, 0x14u);
    GT_LOCAL(Object_089E8408_current, entry_name, 0x18u);
    GT_LOCAL(Object_089E8408_current, lookup_name, 0x24u);

    const Ptr<Object_08A6A23C_1> name = func_08A5D444(game, self);
    append_single_path_element(game, out, name);
    const Ptr<Object_08808D54> klass = self->held_class;
    put(game, frame.at(0x44u), 0u);
    put(game, header, 0u);
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x3Cu), header);
    put(game, frame.at(0x40u), header);
    visible.set(0u, klass);
    if (klass == 0u) gt_core_null_object_check(game);
    insert_entries_under_lock(game, klass, tree);

    Ptr<Object_08A91AEC_node> node = word(game, frame.at(0x3Cu));
    for (;;) {
        visible.set(1u, node);
        if (node == header) break;
        Ptr<Object_08A91AEC_current> member = node->member;
        visible.set(0u, member);
        if (member == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A91AEC_owner> owner_pointer = member->owner;
        Ptr<Object_08A91AEC_owner> owner_class = 0u;
        if (owner_pointer != 0u && owner_pointer->f4 != 0u) owner_class = owner_pointer;
        const Ptr<Object_08808D54> own_class = self->held_class;
        member = node->member;
        if (owner_class == own_class) {
            if (member == 0u) gt_core_null_object_check(game);
            call_virtual(game, member, 0x28u, {member, out});
        } else {
            if (member == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08A91AEC_owner> owner = member->owner;
            if (owner != 0u && owner->f4 != 0u) {
                const Ptr<Object_08A91AEC_current> current = node->member;
                if (current == 0u) gt_core_null_object_check(game);
                const Ptr<Object_08A91AEC_owner> owner_now = current->owner;
                Ptr<Object_08A91AEC_owner> owner_value = 0u;
                if (owner_now != 0u && owner_now->f4 != 0u) owner_value = owner_now;
                owner_slot = owner_value;
                func_08A7C0E0(game, &owner_ref, address_of(owner_slot));
                const Ptr<Object_08808D54> resolved = owner_ref;
                if (resolved == 0u) gt_core_null_object_check(game);
                build_qualified_path(game, &text, resolved, 0u, text_08CB1EE0);
                func_08A76724(game, &lookup_name, address_of(text));
                resolve_symbol_path(game, pointer_cast<Object_08A8CE2C>(&found), out, pointer_cast<Object_08A8CE2C_2>(&lookup_name));
                destroy_symbol_vector(game, &lookup_name.f0[0]);
                if (found == 0u) {
                    const Ptr<Object_08808D54> registered = owner_ref;
                    if (registered == 0u) gt_core_null_object_check(game);
                    const u32 owner_name = func_08A7BCC0(game, registered);
                    build_named_value_wrapper(game, address_of(wrapper), owner_name, address_of(owner_ref));
                    const u32 object = wrapper;
                    if (object == 0u) gt_core_null_object_check(game);
                    call_virtual(game, object, 0x28u, {object, out});
                    gt_core_holder_destroy(game, &wrapper);
                }
                func_08A76724(game, &entry_name, address_of(text));
                const Ptr<Object_08A91AEC_current> member_now = node->member;
                if (member_now == 0u) gt_core_null_object_check(game);
                const u32 member_name = func_08A5D444(game, member_now);
                func_08A9032C(game, out, address_of(entry_name), member_name, node + 0x10u);
                destroy_symbol_vector(game, &entry_name.f0[0]);
                gt_core_holder_destroy(game, &found);
                const u32 data = text;
                const u32 rep = data - 0xCu;
                if (rep != &g_empty_string_sentinel && signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
                    String_free_block(game, rep);
                }
                gt_core_holder_destroy(game, &owner_ref);
            }
        }
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    }

    func_08A8C1BC(game, out);
    erase_subtree(game, tree, word(game, frame.at(0x38u)));
}

// Class_08CD40C8_set_held_module with other constants:
GT_FUNCTION(0x08A91E1Cu, Class_08CD43D8_set_held_class, Word, (Game &game, Ptr<Object_08A91914> self, u32, u32 value)) {
    GT_FRAME(0x20u);
    {
        Ptr<u32> out = address_of(self->held_class);
        u32 slot = frame.at(0x0u);
        u32 key = value;
        hClass_holder_from_2(game, slot, key);
        if (out != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x08A91E60 (a0 = self, a1, a2): allocate 0x18, constructor 0x08A919F4, consumer 0x08A5D40C.
GT_FUNCTION(0x08A91E60u, create_wrapped_object_2, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08A91914> block = allocate_memory(game, 0x18u, 4u);
    Class_08CD43D8_construct(game, block, a1, a2);
    put(game, sp, block);
    return func_08A5D40C(game, self, sp);
}

GT_FUNCTION(0x08A91ED0u, destroy_holder_and_base_2, Word, (Game &game, Ptr<Object_08A91914> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD43D8;
        gt_core_holder_destroy(game, address_of(self->held_class));
    }
    return destroy_holder_and_weak_reference(game, self + 0x0u);
}

GT_FUNCTION(0x08A91F08u, Class_08CD43D8_destroy, Word, (Game &game, Ptr<Object_08A91914> self)) {
    self->method_table = methods_08CD43D8;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->held_class));
    }
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A91F40u, Class_08CD43D8_destroy_and_free, Void, (Game &game, Ptr<Object_08A91914> self)) {
    self->method_table = methods_08CD43D8;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->held_class));
        destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
    }
    if (true) free_memory(game, self);
    else free_memory_2(game, self);
}

GT_FUNCTION(0x08A920E0u, push_class_record_global_list, Word, (Game &game, Ptr<Object_08A920E0> node)) {
    if (node != 0u) {
        node->f10 = g_class_record_list_head;
        g_class_record_list_head = node;
    }
    return g_class_record_list_head;
}

// create_flagged_module() -> the value create_module_2(&t, a local acquire_initialized_instance built, 1) produces.
GT_FUNCTION(0x08A9212Cu, create_flagged_module, Word, (Game &game)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)acquire_initialized_instance(game, address_of(local_0));
    const Ptr<Object_08A9C0A8_1> source = local_0;
    if (source == 0u) (void)gt_core_null_object_check(game);
    (void)create_module_2(game, pointer_cast<Object_08A9C0A8>(&local_4), source, 1u);
    (void)gt_core_holder_destroy(game, &local_0);
    const u32 result = local_4;
    (void)gt_core_holder_destroy(game, &local_4);
    return result;
}

GT_FUNCTION(0x08A9219Cu, hClass_the_class, Word, (Game &game)) {
    return g_class_class_handle;
}

GT_FUNCTION(0x08A921A8u, hClass_holder_class, Word, (Game &game)) {
    return hClass_the_class(game);
}

GT_FUNCTION(0x08A921B0u, hClass_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_class_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A921D4u, hClass_forget_class, Word, (Game &game)) {
    g_class_class_handle = 0u;
    return ((data_h_class_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A921E0u, hClass_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_class, text_08CB1F48, 0xA4u, 0x08A921B0u, 0x08A92F54u, 0x08A921D4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A9223Cu, hClass_set_slot_reference_by_kind, Void, (Game &game, Ptr<Object_089675A0> self, Ptr<u32> message, Ptr<Object_08A7E6E0_2> value)) {
    // Replaces the reference in the slot of the message's kind (below 0x1A), then chains to the base handler.
    {
        GT_FRAME(0x20u);
        const s32 kind = static_cast<s32>(word(game, *message + 8u));
        if (kind < 0x1A) {
            const Ptr<Object_08A9223C_slot> slot = (static_cast<u32>(kind) << 2) + self + 0x3Cu;
            u32 kept = 0u;
            const u32 reference = value->reference;
            if (reference != 0u) {
                kept = reference;
                gt_core_object_retain_weak(game, reference);
            }
            const u32 old = slot->reference[0u];
            if (old != 0u) gt_core_object_release_weak(game, old);
            slot->reference[0u] = kept;
        }
    }
    hModule_notify_and_set_entry_value(game, self, message, value);
}

GT_FUNCTION(0x08A922DCu, hClass_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A922DC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hClass_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A92348u, hClass_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_08A92348_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = hClass_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

// build_first_unset_node_value(holder *out, node) -> out: for the first node from node (then its +0x38 chain, while those
// are live) without a value (+0xC), the value found under 0x08CF6F14 (lookup_named_value_by_key) is built into out
// (virtual +0xCC) and remembers node (+0xC); out stays empty otherwise.
GT_FUNCTION(0x08A923F4u, build_first_unset_node_value, Void, (Game &game, Ptr<Object_08A77444> out, Ptr<Object_08808D54> start)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)Holder_make_empty(game, out);
    if (start == 0u) return;
    Ptr<Object_08808D54> node = start;
    while (node->class_id != 0u) {
        node = word(game, node + 56u);
        if (node == 0u || node->f4 == 0u) return;
    }
    (void)Holder_make_empty(game, address_of(local_0));
    (void)lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(node), address_of(local_0), &g_method_symbol);
    if (const u32 found = local_0; found != 0u) {
        (void)call_slot(game, found, 0xCCu, {found, out, 0u, 0u});
        const Ptr<Object_08A77444_object> value = out->f0;
        if (value == 0u) (void)gt_core_null_object_check(game);
        value->fC = start;
    }
    (void)gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A924E8u, func_08A924E8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_5(game, target, source);
}

GT_FUNCTION(0x08A924F0u, func_08A924F0, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_5(game, target, source);
}

GT_FUNCTION(0x08A924F8u, func_08A924F8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7C0E8(game, target, source);
}

GT_FUNCTION(0x08A92500u, func_08A92500, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A7C0E8(game, target, source);
}

GT_FUNCTION(0x08A92508u, hClass_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_5(game, out, &g_empty_holder);  // a holder that holds nothing
    hClass_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A92548u, hClass_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_5(game, out, &g_empty_holder);  // a holder that holds nothing
    hClass_take_or_empty(game, out, source);
}

// create_unflagged_module(holder *out): out = create_module_2(registry, 0) for the registry acquire_initialized_instance gives.
GT_FUNCTION(0x08A92734u, create_unflagged_module, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)acquire_initialized_instance(game, address_of(local_0));
    const Ptr<Object_08A9C0A8_1> registry = local_0;
    if (registry == 0u) (void)gt_core_null_object_check(game);
    (void)create_module_2(game, pointer_cast<Object_08A9C0A8>(&local_4), registry, 0u);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A927B8u, store_is_same_class, Word, (Game &game, u32 target, u32 source, u32, u32 other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    hClass_holder_from_2(game, address_of(first), source);
    hClass_holder_from_2(game, address_of(second), other);
    const u32 differ = first ^ second;
    const u32 answer = false ? (differ != 0u ? 1u : 0u) : (differ < 1u ? 1u : 0u);
    adhoc_new_integer_object(game, frame.at(0u), answer);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &first);
}

GT_FUNCTION(0x08A92850u, store_is_different_class, Word, (Game &game, u32 target, u32 source, u32, u32 other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    hClass_holder_from_2(game, address_of(first), source);
    hClass_holder_from_2(game, address_of(second), other);
    const u32 differ = first ^ second;
    const u32 answer = true ? (differ != 0u ? 1u : 0u) : (differ < 1u ? 1u : 0u);
    adhoc_new_integer_object(game, frame.at(0u), answer);
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &first);
}

// create_instance_and_initialize(holder *out, a, b, c): out = build_first_unset_node_value of the object hClass_holder_from_2 gives; then, when the
// result's lookup (get_attribute_value with 0x08CF6F24) finds a value, its virtual +0xCC(local, b, c).
GT_FUNCTION(0x08A928E8u, create_instance_and_initialize, Void, (Game &game, Ptr<Object_08A928E8> out, u32 source, u32 b, u32 c)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    (void)hClass_holder_from_2(game, address_of(local_4), source);
    const Ptr<Object_08808D54> made = local_4;
    if (made == 0u) (void)gt_core_null_object_check(game);
    (void)build_first_unset_node_value(game, pointer_cast<Object_08A77444>(&local_0), made);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    (void)Holder_make_empty(game, address_of(local_8));
    const u32 held = out->f0;
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)get_attribute_value(game, held, address_of(local_8), table_member_registrations);
    if (local_8 != 0u) {
        (void)Holder_make_empty(game, address_of(local_C));
        const u32 found = local_8;
        if (found == 0u) (void)gt_core_null_object_check(game);
        (void)call_slot(game, found, 204u, {found, address_of(local_C), b, c});
        (void)gt_core_holder_destroy(game, &local_C);
    }
    (void)gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, &local_4);
}

// hClass_clear_and_release_references(this): after hModule_clear_and_detach_object, the 26 references at +0x3C and the one at +0x38 released and
// cleared.
GT_FUNCTION(0x08A92A18u, hClass_clear_and_release_references, Void, (Game &game, Ptr<Object_089675A0> self)) {
    GT_FRAME(0x20u);
    (void)hModule_clear_and_detach_object(game, self);
    for (u32 i = 0; i < 26u; ++i) {
        const Ptr<Object_08A9223C_slot> slot = self + 60u + 4u * i;
        if (const u32 object = slot->reference[0u]; object != 0u) (void)gt_core_object_release_weak(game, object);
        slot->reference[0u] = 0u;
    }
    if (const Ptr<Object_08808D54> object = word(game, self + 56u); object != 0u) (void)gt_core_object_release_weak(game, object);
    put(game, self + 56u, 0u);
}

// Looks a type up by name and attaches a counter-sized array to the matching object.
GT_FUNCTION(0x08A92F60u, attach_counter_array_by_type, Word, (Game &game, u32, u32 source, u32 argument_count, Ptr<Object_08A92F60_3> args)) {
    const s32 count = s32(argument_count);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    hClass_holder_from_2(game, address_of(local_C), source);
    const Ptr<Object_08A92F60_target> target = local_C;
    if (count > 0) {
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A92F60_table> table = target->table;
        const Ptr<Object_08A92F60_object> object = args->f0;
        const u32 method = table->f108;
        if (object == 0u) gt_core_null_object_check(game);
        call_pointer(game, object->method_table->fC, {address_of(local_8), object});
        call_pointer(game, method, {target, address_of(local_8)});
        const u32 data = local_8;
        if (data - 0xCu != &g_empty_string_sentinel) {
            if (s32(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, data - 0xCu);
        }
        u32 child = 0u;
        if (count >= 2) {
            hClass_holder_from_2(game, address_of(local_4), args + 4u);
            const u32 found = local_4;
            if (found == 0u) gt_core_null_object_check(game);
            gt_core_holder_destroy(game, &local_4);
            child = found;
        } else {
            child = hObject_the_class(game);
        }
        const Ptr<Object_08A92F60_owner> owner = local_C;
        if (owner == 0u) gt_core_null_object_check(game);
        if (child != 0u) gt_core_object_retain_weak(game, child);
        const u32 previous = owner->f38;
        if (previous != 0u) gt_core_object_release_weak(game, previous);
        owner->f38 = child;
    }
    return gt_core_holder_destroy(game, &local_C);
}

GT_FUNCTION(0x08A93444u, func_08A93444, Word, (Game &game, Ptr<Object_08A93444> self)) {
    return func_08A72758(game, self->f8);
}

GT_FUNCTION(0x08A9344Cu, func_08A9344C, Word, (Game &game, Ptr<Object_08A9344C> self, u32 a1)) {
    return func_08A72768(game, self->f8, a1);
}

GT_FUNCTION(0x08A93454u, func_08A93454, Word, (Game &game, Ptr<Object_08A93454> self)) {
    return func_08A72790(game, self->f8);
}

GT_FUNCTION(0x08A9345Cu, func_08A9345C, Word, (Game &game, Ptr<Object_08A9345C> self, u32 index)) {
    return func_08A72780(game, self->f8, index);
}

GT_FUNCTION(0x08A93464u, func_08A93464, Word, (Game &game, Ptr<Object_08A93464> self)) {
    return func_08A727B0(game, self->f8);
}

GT_FUNCTION(0x08A9346Cu, func_08A9346C, Word, (Game &game, Ptr<Object_08A9346C> self, u32 a1)) {
    return func_08A72798(game, self->f8, a1);
}

// Asserts the owner's record exists, then forwards its +0xC field.
GT_FUNCTION(0x08A93474u, forward_owner_record_value, Word, (Game &game, Ptr<Object_08A93474> self)) {
    u32 target = 0u;
    u32 argument_value = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A93474_record> record = self->owner->f30;
        target = self->target;
        if (record == 0u) gt_core_null_object_check(game);
        argument_value = record->fC;
    }
    return func_08A72768(game, target, argument_value);
}

// 0x08A93578 (a0 = self, a1 = source): when the source's member at +0x14 has an entry, builds the entry's value through
// func_08A7BDB0 / gt_libc_strlen into self; the final call is assign_chars on (self, 0x08CB2080, 9) when the self's slot is empty.
GT_FUNCTION(0x08A93578u, get_string_with_fallbacks, Word, (Game &game, Ptr<u32> self, Ptr<Object_08A93578_1> src)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A93578_s0> entry = src->entry_holder->f30;
    if (entry == 0u) (void)gt_core_null_object_check(game);
    String_copy(game, pointer_cast<Object_08B88F44>(self), address_of(entry->f2C));
    if (word(game, *self - 0xCu) == 0u) {
        const Ptr<Object_08A93578_p> p = src->entry_holder;
        const Ptr<Object_08A93578_node> node = p->node;
        if (node != 0u && node->f4 != 0u) {
            const Ptr<u8> s0n = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node));
            const u32 length = gt_libc_strlen(game, s0n);
            assign_chars(game, pointer_cast<u32>(self), s0n, length);
        }
    }
    if (word(game, *self - 0xCu) == 0u) {
        assign_chars(game, pointer_cast<u32>(self), text_08CB2080, 9u);
    }
    return self;
}

GT_FUNCTION(0x08A93654u, hByteStream_the_class, Word, (Game &game)) {
    return g_byte_stream_class_handle;
}

// Function-local statics (create_flagged_module() stored in the word): hByteStream_make_class (0x08CFF648), hFileStream_make_class (0x08CFF574),
// hObject_make_class (0x08CFF40C), hStringStream_make_class (0x08CFF33C), hThreadGroup_make_class (0x08CFF1D4), mBlob_make_class (0x08CF68B0),
// mGameInputAnalog_make_class (0x08CF6840), mMonitor_make_class (0x08CF67BC), mRecorder_make_class (0x08CF672C), mThread_make_class (0x08CF66D8),
// mTime_make_class (0x08CF66BC), mGameObjectManager_make_class (0x08CF6580), mVoucher_make_class (0x08CF6428), mMenuGameObjectManager_make_class (0x08CF6230),
// mActivateEvent_make_class (0x08CF61EC).
GT_FUNCTION(0x08A93660u, hByteStream_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_byte_stream_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A93684u, hByteStream_forget_class, Word, (Game &game)) {
    g_byte_stream_class_handle = 0u;
    return ((data_h_byte_stream_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A93690u, hByteStream_holder_class, Word, (Game &game)) {
    return hByteStream_the_class(game);
}

GT_FUNCTION(0x08A93698u, func_08A93698, Void, (Game &game, Ptr<hByteStream> self, u32 value)) {
    self->cursor = value;
}

GT_FUNCTION(0x08A936A0u, func_08A936A0, Word, (Game &game, Ptr<hByteStream> self)) {
    return self->cursor;
}

GT_FUNCTION(0x08A936A8u, hByteStream_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_byte_stream, text_08CB2094, 0x28u, 0x08A93660u, 0x08A94448u, 0x08A93684u);
    }
    return 0xFFFFu;
}

// reset_stream_state(this): a local holder made by Holder_make_empty assigned to this + 0x1C and released; another made by func_08A94CE8
// assigned to this + 0x20 and released; +0x24 = 0.
GT_FUNCTION(0x08A93704u, reset_stream_state, Word, (Game &game, Ptr<hByteStream> self)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    (void)Holder_make_empty(game, frame.at(4u));
    {
        Ptr<u32> self_given = address_of(self->holder);
        u32 source = frame.at(4u);
        if (self_given != source) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self_given), word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
    (void)func_08A94CE8(game, frame.at(0u));
    {
        Ptr<u32> self_given = self + 32u;
        u32 source = frame.at(0u);
        if (self_given != source) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self_given), word(game, source));
        (void)(result = gt_core_holder_destroy(game, source));
    }
    self->cursor = 0u;
    return result;
}

GT_FUNCTION(0x08A9378Cu, func_08A9378C, Word, (Game &game, Ptr<hByteStream> self)) {
    return reset_stream_state(game, self);
}

GT_FUNCTION(0x08A93794u, hByteStream_copy_bytes, Word, (Game &game, Ptr<hByteStream> self, u32 a, u32 b, u32 c)) {
    const Ptr<hByteData> object = self->buffer;
    if (object == 0u) {
        GT_FRAME(0x20u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, object->method_table);
    const Ptr<Object_08A93794_answer> answer = object->method_table;
    low_word_before(game, answer);
    return call_address(game, answer->callback, {object, a, b, c}).v0;
}

// hStringStream_initialize_string_stream_from_text with other constants:
GT_FUNCTION(0x08A93804u, hByteStream_construct_fixed_string, Word, (Game &game, Ptr<hByteStream> value)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<hByteStream> self = value;
        String_from_text(game, pointer_cast<Object_08B85EB8>(self), table_fixed_string_text, slot);
        return self;
    }
}

// hByteStream_write_bytes(this, first, n) -> n: n items appended from first on — set in place (the target's virtual
// +0xE0) while the cursor +0x24 is under its size (virtual +0xD8), else added (append_bytes); the target
// is +0x20.
GT_FUNCTION(0x08A93838u, hByteStream_write_bytes, Word, (Game &game, Ptr<hByteStream> self, u32 item, u32 n)) {
    if (n == 0u) return n;
    GT_FRAME(0x20u);
    u32 cursor = self->cursor;
    for (u32 done = 0u; done != n; ++done, ++item) {
        Ptr<hByteData> target = self->buffer;
        if (target == 0u) (void)gt_core_null_object_check(game);
        const u32 size = call_pointer(game, target->method_table->fD8, {target}).v0;
        target = self->buffer;
        if (target == 0u) (void)gt_core_null_object_check(game);
        if (cursor < size) (void)call_slot(game, target, 224u, {target, self->cursor, item, 1u});
        else (void)append_bytes(game, target, item, 1u);
        cursor = self->cursor + 1u;
        self->cursor = cursor;
    }
    return n;
}

// Forwards a1 to the virtual at +0xDC of the object at +0x1C.
GT_FUNCTION(0x08A939F4u, hByteStream_byte_address, Word, (Game &game, Ptr<hByteStream> self, u32 argument_value)) {
    Ptr<Object_0881B068> object = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        object = self->holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A939F4_table> table = pointer_cast<Object_08A939F4_table>(object->interface_objects[0u].begin);
        target = table->read_bytes_method;
        low_word_before(game, target);
    }
    return call_pointer(game, target, {object, argument_value}).v0;
}

// Reads up to `count` bytes from the stream object at +0x1C into a buffer; returns how many.
GT_FUNCTION(0x08A93A48u, hByteStream_read_bytes, Word, (Game &game, Ptr<hByteStream> self, u32 buffer, u32 count)) {
    GT_FRAME(0x30u);
    const Ptr<u32> holder = address_of(self->holder);
    Ptr<Object_0881B068> stream = self->holder;
    u32 position = self->cursor;
    if (stream == 0u) gt_core_null_object_check(game);
    u32 size = call_pointer(game, word(game, stream->interface_objects[0u].begin + 0xD8u), {stream}).v0;
    if (position >= size) {
        self->f14 = 1u;
        return 0u;
    }
    u32 done = 0u;
    if (count != 0u) {
        do {
            stream = *holder;
            position = self->cursor;
            if (stream == 0u) gt_core_null_object_check(game);
            size = call_pointer(game, word(game, stream->interface_objects[0u].begin + 0xD8u), {stream}).v0;
            if (position >= size) break;
            stream = *holder;
            if (stream == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08A939F4_table> vtable = pointer_cast<Object_08A939F4_table>(stream->interface_objects[0u].begin);
            const u32 at = self->cursor;
            const u32 method = vtable->read_bytes_method;
            self->cursor = at + 1u;
            const Ptr<u8> byte = call_pointer(game, method, {stream, at, vtable}).v0;
            const u8 value = *byte;
            const Ptr<u8> out = buffer + done;
            ++done;
            *out = value;
        } while (count != done);
    }
    return done;
}

GT_FUNCTION(0x08A93C28u, func_08A93C28, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E10(game, target, source);
}

GT_FUNCTION(0x08A93C30u, func_08A93C30, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E10(game, target, source);
}

GT_FUNCTION(0x08A93C38u, func_08A93C38, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E20(game, target, source);
}

GT_FUNCTION(0x08A93C40u, func_08A93C40, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E20(game, target, source);
}

GT_FUNCTION(0x08A93C48u, hByteStream_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A71E10(game, out, &g_empty_holder);  // a holder that holds nothing
    hByteStream_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A93C88u, hByteStream_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_08A71E10(game, out, &g_empty_holder);  // a holder that holds nothing
    hByteStream_take_or_empty(game, out, source);
}

// Constructor: base hStream_construct(self, a1), vtable 0x08CD3B28, a string at +0x1C (Holder_make_empty), func_08A94CE8 at
// +0x20, the word +0x24 cleared, then a tail jump to attach_source(self, a1).
GT_FUNCTION(0x08A93D24u, hByteStream_construct, Void, (Game &game, Ptr<hByteStream> self, u32 argument)) {
    GT_FRAME(0x10u);
    hStream_construct(game, pointer_cast<Object_08A719F0>(self));
    self->method_table = pointer_cast<Object_08A93698_0>(methods_of_hByteStream);
    Holder_make_empty(game, self + 0x1Cu);
    func_08A94CE8(game, self + 0x20u);
    self->cursor = 0u;
    attach_source(game, self, argument);
}

// 0x08A93D7C (a0 = object, a1 = member source): 0x08A719F0, vtable at +0, 0x08A76AA0(+0x1C), 0x08A94CE8(+0x20),
// +0x24 = 0, then the tail call 0x08A93CC8(this, a1).
GT_FUNCTION(0x08A93D7Cu, hByteStream_construct_3, Word, (Game &game, Ptr<hByteStream> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        hStream_construct(game, pointer_cast<Object_08A719F0>(self));
        self->method_table = pointer_cast<Object_08A93698_0>(methods_of_hByteStream);
        Holder_make_empty(game, self + 0x1Cu);
        func_08A94CE8(game, self + 0x20u);
        self->cursor = 0u;
    }
    return attach_source(game, self, other);
}

// open_empty_buffer(this): the virtual +0x11C(this), a holder made by store_new_sized_holder(&local, 0) assigned to this + 0x20, then to this +
// 0x1C from this + 0x20; the local released; +0x18 = 2, +0x14 = 0. Returns 1.
GT_FUNCTION(0x08A93DD4u, open_empty_buffer, Word, (Game &game, Ptr<hByteStream> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    call_pointer(game, self->method_table->f11C, {self});
    (void)store_new_sized_holder(game, &local_0, 0u);
    if (self + 32u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 32u, local_0);
    if (self + 28u != self + 32u) (void)gt_core_holder_reset(game, self + 28u, self->buffer);
    (void)gt_core_holder_destroy(game, &local_0);
    self->mode = 2u;
    self->f14 = 0u;
    return 1u;
}

} // namespace gt::game
