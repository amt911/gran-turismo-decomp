// Functions from 08A98000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A98218u, func_08A98218, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A98220u, Class_08CD4730_construct, Void, (Game &game, Ptr<u32> self, u32 holder)) {
    GT_FRAME(0x10u);
    Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), holder);
    *self = methods_08CD4730;
}

GT_FUNCTION(0x08A98280u, func_08A98280, Void, (Game &)) {
}

GT_FUNCTION(0x08A98288u, func_08A98288, Void, (Game &)) {
}

// 0x08A98290: func_08A5D444(a0, a1) then ensure_child_with_mode_zero(a1, its answer).
GT_FUNCTION(0x08A98290u, ensure_resolved_child_mode_zero, Word, (Game &game, u32 first, Ptr<Object_08A192D4_1> second)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = func_08A5D444(game, first);
    }
    return ensure_child_with_mode_zero(game, second, answer);
}

GT_FUNCTION(0x08A982BCu, func_08A982BC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A982C4u, func_08A982C4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A982CCu, func_08A982CC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A982D4u, func_08A982D4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4730;
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A982E4u, Class_08CD4730_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4730;
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A982F4u, Class_08CD4730_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4730;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A5D638u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A98330u, hArray_the_class, Word, (Game &game)) {
    return g_array_class_handle;
}

GT_FUNCTION(0x08A9833Cu, hArray_holder_class, Word, (Game &game)) {
    return hArray_the_class(game);
}

GT_FUNCTION(0x08A98344u, hArray_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_array_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A98368u, hArray_forget_class, Word, (Game &game)) {
    g_array_class_handle = 0u;
    return ((data_h_array_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A98374u, hArray_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_array, text_08CB2330, 0x24u, 0x08A98344u, 0x08A9B73Cu, 0x08A98368u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A983D0u, func_08A983D0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A983D8u, func_08A983D8, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A983E0u, func_08A983E0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A983E8u, func_08A983E8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A985C8u, hArray_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A985C8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hArray_holder_class(game);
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

GT_FUNCTION(0x08A98674u, hArray_holder_from, Void, (Game &game, Ptr<u32> out, Ptr<Object_0881E0AC_3> source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hArray_take_or_empty(game, out, pointer_cast<Object_08A985C8_1>(source));
}

GT_FUNCTION(0x08A986B4u, hArray_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hArray_take_or_empty(game, self, argument_value);
}

// 0x08A987EC (a0 = this, a1 = a count): vtable 0x08CB7108; this+0x14 / +0x18 / +0x1C take the block of count * 4 bytes
// from 0x08A5BC20, then 0x08A76AA0(sp+4), 0x08B85AF4(block, count, sp+4, sp) and 0x08A5B9EC(sp+4). v0 = the block.
GT_FUNCTION(0x08A987ECu, hArray_construct_5, Word, (Game &game, Ptr<hArray> self, u32 count)) {
    GT_FRAME(0x30u);
    const u32 bytes = count << 2;
    GT_LOCAL(u32, out, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
    self->elements.f0[0u] = 0u;
    self->elements.f0[1u] = 0u;
    self->elements.capacity[0u] = 0u;
    const Ptr<u32> block = allocate_memory(game, bytes, 4u);
    self->elements.capacity[0u] = block + bytes;
    self->elements.f0[0u] = block;
    self->elements.f0[1u] = block;
    Holder_make_empty(game, address_of(out));
    fill_with_holder_copies(game, block, count, &out);
    gt_core_holder_destroy(game, &out);
    const Ptr<u32> first = self->elements.f0[0u];
    self->elements.f0[1u] = bytes + first;
    self->f20 = 0u;
    return first;
}

// hArray_destroy_and_free(this): deleting destructor (the vector at +0x14 destroyed and freed, SlotObject_destroy, 36 bytes).
GT_FUNCTION(0x08A988B4u, hArray_destroy_and_free, Void, (Game &game, Ptr<hArray> self)) {
    self->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
    GT_FRAME(0x20u);
    (void)destroy_holder_range(game, self->elements.f0[0u], self->elements.f0[1u], frame.at(0u));
    if (const Ptr<u32> data = self->elements.f0[0u]; data != 0u) {
        (void)free_memory(game, data);
    }
    (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// Constructor: the base constructor, then the vtable at +0, +0x14 / +0x18 / +0x1C cleared and the byte at +0x20 cleared.
GT_FUNCTION(0x08A98A2Cu, hArray_construct, Void, (Game &game, Ptr<hArray> self)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
        self->elements.f0[0u] = 0u;
        self->elements.capacity[0u] = 0u;
        self->elements.f0[1u] = 0u;
        self->f20 = 0u;
    }
}

GT_FUNCTION(0x08A98A70u, hArray_new_object, Word, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<hArray> object = allocate_memory(game, 0x24u, 0x4u);
    hArray_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A98AC0u, hArray_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hArray> block = allocate_memory(game, 0x24u, 4u);
    hArray_construct(game, block);
    put(game, frame.at(0u), block);
    const u32 result = Holder_copy(game, self, frame.at(0u));
    return result;
}

GT_FUNCTION(0x08A98B54u, hArray_construct_2, Void, (Game &game, Ptr<hArray> self, u32 index)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_089E8408_current> list = address_of(self->elements);
    u32 bytes = index << 2;
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
    list->f0[0u] = 0u;
    list->f0[1u] = 0u;
    list->capacity[0u] = 0u;
    const Ptr<Object_08BF0C9C_1> block = allocate_memory(game, bytes, 4u);
    list->capacity[0u] = block + bytes;
    list->f0[0u] = block;
    list->f0[1u] = block;
    Holder_make_empty(game, address_of(local_4));
    fill_with_holder_copies(game, block, index, &local_4);
    gt_core_holder_destroy(game, &local_4);
    const Ptr<Object_08BF0C9C_1> used = list->f0[0u];
    bytes += used;
    list->f0[1u] = bytes;
    self->f20 = 0u;
}

GT_FUNCTION(0x08A98C1Cu, ArrayObject_make, Void, (Game &game, Ptr<u32> self, u32 value)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
    GT_FRAME(0x20u);
    const Ptr<hArray> object = allocate_memory(game, 36u, 4u);
    (void)hArray_construct_2(game, object, x);
    put(game, frame.at(0u), object);
    Holder_copy(game, self, frame.at(0u));
}

// 0x08A98C7C: allocate 0x24, construct with a1, sink 0x08A76AB4.
GT_FUNCTION(0x08A98C7Cu, hArray_new_object_for, Word, (Game &game, Ptr<u32> self, u32 arg)) {
    GT_FRAME(0x20u);
    const Ptr<hArray> block = allocate_memory(game, 0x24u, 4u);
    hArray_construct_2(game, block, arg);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// 0x08A98CDC: binary search of the table at object+0x14 between indices lo (a2) and hi (a3). The middle entry's virtual +0xC writes
// frame+4, then gt_libc_strcmp(key, entry) decides: 0 is the match, above 0 searches (mid+1, hi), below 0 searches (lo, mid). On a match
// or a search interval the entry's count is read with exchange_and_add and it is released with String_free_block unless it is the empty header
// 0x08D74FD0. Returns the index found, or -1 when lo == hi.
GT_FUNCTION(0x08A98CDCu, find_index_by_name, Word, (Game &game, Ptr<Object_08A98CDC> object, Ptr<u8> key, u32 lo, u32 hi)) {
    u32 found = 0xFFFFFFFFu;
    GT_FRAME(0x30u);
    if (lo != hi) {
        const s32 span = static_cast<s32>(hi - lo);
        const u32 mid = lo + static_cast<u32>((span + (span < 0 ? 1 : 0)) >> 1);
        found = mid;
        Ptr<Object_08A98CDC_entry> entry = object->f14[mid];
        if (entry == 0u) gt_core_null_object_check(game);
        call_pointer(game, entry->method_table->fC, {frame.at(0x4u), entry});
        entry = word(game, frame.at(0x4u));
        const s32 cmp = static_cast<s32>(gt_libc_strcmp(game, key, pointer_cast<u8>(entry)));
        if (cmp != 0) {
            found = cmp > 0 ? find_index_by_name(game, object, key, mid + 1u, hi) : find_index_by_name(game, object, key, lo, mid);
            entry = word(game, frame.at(0x4u));  // read again after the search
        }
        const u32 header = entry - 0xCu;
        if (header != &g_empty_string_sentinel) {
            const u32 count = exchange_and_add(game, entry - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) String_free_block(game, header);
        }
    }
    return found;
}

GT_FUNCTION(0x08A99198u, Array_randomShuffle, Void, (Game &game, u32, Ptr<Object_0881E0AC_3> source, u32 argument_count)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    if (argument_count == 0u) {
        hArray_holder_from(game, &slot, source);
        const Ptr<Object_08A990D4> object = slot;
        if (object == 0u) gt_core_null_object_check(game);
        shuffle_elements(game, object);
        gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A991ECu, hArray_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    hArray_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A99728 (a0 = holder, a1 = a record whose word at +0x14 is an array, a2 = first index, a3 = last): ArrayObject_make
// runs first; when a2 < a3 the elements [a2, a3) are moved one by one from the array the holder's word at +0x14
// points at into the record's array, each destination released through gt_core_holder_reset first (a0 = the source element,
// a1 = the destination's word). v0 = a0.
GT_FUNCTION(0x08A99728u, copy_array_slice_to_record, Void, (Game &game, Ptr<u32> holder, Ptr<Object_0881B068> record, u32 first, u32 last)) {
    GT_FRAME(0x20u);
    const u32 count = last - first;
    const bool any = signed_of(first) < signed_of(last);
    ArrayObject_make(game, holder, count);
    if (!any) return;
    u32 index = 0u;
    u32 offset = first << 2;
    do {
        const Ptr<Object_0897783C_object> table = *holder;
        const Ptr<Object_0881AFA0_1> destination = pointer_cast<Object_0881AFA0_1>(record->interface_objects[1u].begin);
        const Ptr<u8> source = table->source_data + (index << 2);
        const Ptr<Object_08A99728_target> target = offset + destination;
        ++index;
        offset += 4u;
        if (source != target) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(source), target->f0);
        if (count == index) break;
    } while (true);
}

// 0x08A997D0(range, compare): sorts the words of range's [+0x14, +0x18) with compare — introsort_holders(begin, end,
// merge_count, compare) then a tail jump to insertion_sort_holder_range(begin, end, compare). An empty range returns at once and
// leaves v0 alone. merge_count is 0 for one word, otherwise twice the number of halvings that reach one.
GT_FUNCTION(0x08A997D0u, sort_with_comparator, Void, (Game &game, Ptr<Object_08A997D0> self, Ptr<Object_08A997D0_1> compare)) {
    const Ptr<Object_08C2E7C4> begin = self->f14;
    const Ptr<u32> end = self->end;
    if (begin == end) return;
    s32 words = static_cast<s32>(end - begin) >> 2;
    u32 merges = 0u;
    if (words != 1) {
        do {
            ++merges;
            words >>= 1;
        } while (words != 1);
        merges <<= 1;
    }
    {
        GT_FRAME(0x10u);
        introsort_holders(game, pointer_cast<u32>(begin), end, merges, compare);
    }
    insertion_sort_holder_range(game, begin, end, compare);
}

// hArray_get_item(holder *out, const x *x, holder) -> out: x's method (+0x84 of its +0x0) applied to the held
// object's virtual +0x4C; an out whose virtual +0x28 holds is then replaced by its virtual +0x60 value.
GT_FUNCTION(0x08A9997Cu, hArray_get_item, Word, (Game &game, Ptr<hArray> out, Ptr<Object_08A9997C_1> x, Ptr<Object_08A9997C_2> holder)) {
    const u32 method = x->method_table->f84;
    const Ptr<Object_08A9997C_object> object = holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f4C, {object}).v0;
    (void)call_address(game, method, {out, x, value});
    const Ptr<Object_08A9997C_inner> result = out->method_table;
    if (result == 0u || call_pointer(game, result->f0->f28, {result}).v0 == 0u) {
        return out;
    }
    const Ptr<Object_08A9997C_inner> inner = out->method_table;
    if (inner == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, inner->f0->f60, {address_of(local_0), inner});
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    return out;
}

// hArray_clear_elements_once(this): after hObject_release_block576_tree(this), once (flag at +0x20): erase_holder_range(this + 0x14, the
// pair at +0x14).
GT_FUNCTION(0x08A99A64u, hArray_clear_elements_once, Void, (Game &game, Ptr<hArray> self)) {
    {
        GT_FRAME(0x10u);
        (void)hObject_release_block576_tree(game, pointer_cast<hObject>(self));
    }
    const u32 answer = self->f20;
    if (answer != 0u) return;
    self->f20 = 1u;
    erase_holder_range(game, address_of(self->elements), self->elements.f0[0u], self->elements.f0[1u]);
}

// 0x08A99AB4 (176 B): vtable store, a call on this and a1, then a length (rounded down to 4) from the slot, a call that yields a
// block, a call into 0x08C2DC4C with that block, and a flag byte cleared on this.
GT_FUNCTION(0x08A99AB4u, hArray_construct_6, Word, (Game &game, Ptr<hArray> self, Ptr<Object_08A5D7F0_1> slot)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089E8408_current> buffer_vector = address_of(self->elements);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), slot);
    self->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
    const u32 n = (slot->f18 - slot->begin) & ~3u;
    buffer_vector->f0[1u] = 0u;
    buffer_vector->f0[0u] = 0u;
    buffer_vector->capacity[0u] = 0u;
    const Ptr<Object_08BF0C9C_1> r = allocate_memory(game, n, 4u);
    const u32 capacity_end = r + n;
    buffer_vector->f0[0u] = r;
    buffer_vector->f0[1u] = r;
    const Ptr<u8> a = slot->begin;
    const Ptr<u32> b = slot->f18;
    buffer_vector->capacity[0u] = capacity_end;
    const Ptr<Object_08BF0C9C_1> ret = copy_holder_range_into_h(game, a, b, r);
    buffer_vector->f0[1u] = ret;
    self->f20 = 0u;
    return ret;
}

// 0x08A99FFC: v0 = a0 after a0's container has been given the element found by a binary search over a1's table: the count is
// the arithmetic (end - begin) >> 2 of the words at +0x18 / +0x14, searched with key (a2, a3) and bounds (0, count).
GT_FUNCTION(0x08A99FFCu, find_index_by_key_value, Word, (Game &game, u32 self, Ptr<Object_08A986F4> container, u32 key_low, u32 key_high)) {
    GT_FRAME(0x10u);
    const u32 end = container->end;
    const Ptr<u32> begin = container->begin;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    const u32 found = find_index_by_key_2(game, container, container, key_low, key_high, 0u, count);
    adhoc_new_integer_object(game, self, found);
    return self;
}

// Joins the texts of the handles in `list` (its handles from +0x14 to +0x18), with `separator` between them, into the
// string at `destination`, which is returned. Each text comes from the handle's method at +0xC.
GT_FUNCTION(0x08A9A1A0u, join_texts_with_separator, Void, (Game &game, u32 destination, Ptr<Object_08A9A1A0_1> list, u32 separator)) {
    constexpr u32 empty = &g_empty_string_sentinel;
    GT_FRAME(0x50u);
    const u32 joined = frame.at(8u);
    const u32 piece = frame.at(4u);
    put(game, joined, empty + 0xCu);
    const s32 count = static_cast<s32>(list->end - list->begin) >> 2;
    put(game, frame.at(0x10u), destination);
    // Drops one reference of a string's representation, which sits 0xC bytes before its data.
    const auto drop = [&](u32 data) {
        const u32 representation = data - 0xCu;
        if (representation == empty) return;
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    };
    if (count > 0) {
        for (s32 index = 0; index != count;) {
            if (index > 0) append_byte_string_in_place(game, joined, separator);
            const u32 handle = list->begin[index];
            ++index;
            if (handle == 0u) gt_core_null_object_check(game);
            call_virtual(game, handle, 0xCu, {piece, handle});
            append_byte_string_in_place(game, joined, piece);
            drop(word(game, piece));
        }
    }
    StringObject_make(game, word(game, frame.at(0x10u)), joined);
    drop(word(game, joined));
}

// hArray_get_element(this, list, i) -> this, after Holder_copy_3(this, &list->items[i]) (items at +0x14).
GT_FUNCTION(0x08A9A414u, hArray_get_element, Word, (Game &game, Ptr<hArray> self, Ptr<Object_08A9A414_1> object, u32 index)) {
    const u32 item = object->items + (index << 2);
    {
        GT_FRAME(0x10u);
        (void)Holder_copy_3(game, self, item);
    }
    return self;
}

// 0x08A9A448 (a0 = destination string, a2 = the kind, a3 = pointer to the holders; v0 = 2 for a kind other than 1 and 2, else the last call's): a string pair (0x08A98674 into
// the frame; a null result is reported through 0x08A5BB7C and used anyway) and the answers of the holders' objects' virtual +0x3C are combined with 0x08A99728(string, pair
// first, answer a, answer b): kind 1 takes the first holder's answer and the pair's size ((+0x18 - +0x14) >> 2) as the second argument, kind 2 takes both holders' answers.
// The result replaces the destination (0x08A5BAD8 unless it already is the destination) and both strings are released (0x08A5B9EC).
GT_FUNCTION(0x08A9A448u, Array_slice, Word, (Game &game, u32 destination, Ptr<Object_0881E0AC_3> source, u32 kind, Ptr<u32> holders)) {
    GT_FRAME(0x30u);
    if (kind != 1u && kind != 2u) {
        return 2u;
    }
    const auto checked = [&](u32 pointer, u32 message) {
        if (pointer == 0u) gt_core_null_object_check(game);
    };
    const auto answer = [&](u32 index) -> u32 {
        const Ptr<Object_08A9A448_object> object = holders[index];
        checked(object, text_08CB2328);
        return call_pointer(game, object->method_table->f3C, {object}).v0;
    };
    const Ptr<u32> pair_value = kind == 1u ? frame.at(0xCu) : frame.at(0u);
    const Ptr<u32> result = kind == 1u ? frame.at(8u) : frame.at(4u);
    hArray_holder_from(game, pair_value, source);
    const Ptr<Object_0881B068> first = *pair_value;
    checked(first, text_08CB23CC);
    const u32 a = answer(0u);
    u32 b;
    if (kind == 1u) {
        const Ptr<Object_0881B068> owner = *pair_value;
        checked(owner, text_08CB23CC);
        const Ptr<Object_0881AFA0_1> begin = pointer_cast<Object_0881AFA0_1>(owner->interface_objects[1u].begin);
        const Ptr<Object_08B859C4_1> end = owner->interface_objects[1u].end;
        b = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        copy_array_slice_to_record(game, result, first, a, b);
    } else {
        b = answer(1u);
        copy_array_slice_to_record(game, result, first, a, b);
    }
    if (destination != result) gt_core_holder_reset(game, destination, *result);
    gt_core_holder_destroy(game, result);
    return gt_core_holder_destroy(game, pair_value);
}

// Copy of this from a source object (a1) unless they are the same: a call, a member copy, and the flag byte at +0x20 cleared.
GT_FUNCTION(0x08A9A6A8u, assign_string_vector_and_clear_flag, Word, (Game &game, Ptr<Object_08A5B8B0> self, Ptr<Object_08A5D888_1> source)) {
    GT_FRAME(0x10u);
    if (self != source) {
        assign_tree(game, self, source);
        if (self + 0x14u != source + 0x14u) assign_string_vector(game, address_of(self->string_vector), address_of(source->string_vector));
        put8(game, self + 0x20u, static_cast<u8>(0u));
    }
    return self;
}

// 0x08A9AAD4: v0 = 1 (in range) or 0; when a1 is below the count at self+0x14 ((end - begin) / 4) it tail-calls
// 0x08C2E0AC(self + 0x14, begin + a1 * 4).
GT_FUNCTION(0x08A9AAD4u, remove_element_at, Void, (Game &game, Ptr<Object_08A9AAD4> self, u32 index)) {
    const Ptr<Object_08A9AAD4_begin> begin = address_of(self->items);
    const Ptr<Object_08C2E0AC_1> first = begin->f0;
    const u32 last = begin->last;
    const u32 count = static_cast<u32>(static_cast<s32>((last - first)) >> 2u);
    const bool in_range = static_cast<s32>(index) < static_cast<s32>(count);
    if (!in_range) return;
    erase_holder_at(game, pointer_cast<Object_08C2E0AC>(begin), first + (index << 2));
}

// Calls each element of the vector at self+0x14..+0x18 through the element's virtual +0xCC with (element, sp, 1, &slot), the
// element read through a1 (null reports 0x08CB2328); Holder_make_empty runs first and gt_core_holder_destroy(sp) last.
GT_FUNCTION(0x08A9ABA0u, for_each_element, Void, (Game &game, Ptr<Object_08A9ABA0> self, Ptr<Object_08A9ABA0_1> element_pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_make_empty(game, address_of(local_0));
    const s32 count = static_cast<s32>(self->end - self->begin) >> 2;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08A9ABA0_element> element = element_pointer->element;
        if (element == 0u) gt_core_null_object_check(game);
        const u32 method = element->method_table->fCC;
        const u32 slot = self->begin + static_cast<u32>(i) * 4u;
        call_address(game, method, {element, address_of(local_0), 1u, slot});
    }
    gt_core_holder_destroy(game, &local_0);
}

// hArray_reverse(out, source) -> out: hArray_new_object(out, source), then out's object's vector (+0x14) resized
// to the source's (+0x14; erase_holder_range / fill_insert_holder_copies with a null value) and filled with its items in
// reverse order.
GT_FUNCTION(0x08A9AE0Cu, hArray_reverse, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A9AE0C_1> source)) {
    const Ptr<Object_08A9AE0C_items> items = address_of(source->f14);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    (void)hArray_new_object(game, out);
    const auto count = static_cast<u32>(static_cast<s32>(items->end - items->begin) >> 2);
    const Ptr<Object_08A8220C> object = *out;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08B8A03C> vector = address_of(object->container);
    (void)Holder_make_empty(game, address_of(local_0));
    const Ptr<u32> begin = vector->begin;
    const Ptr<Object_08B859C4_1> end = vector->end;
    const auto size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (count < size) (void)erase_holder_range(game, pointer_cast<Object_089E8408_current>(vector), begin + count * 4u, pointer_cast<u32>(end));
    else (void)fill_insert_holder_copies(game, pointer_cast<Object_089E8408_current>(vector), end, count - size, &local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    for (u32 i = 0u; i < count; ++i) {
        const u32 to = word(game, *out + 20u) + i * 4u;
        const Ptr<Object_08A9AE0C_from> from = items->begin + (count - 1u - i) * 4u;
        if (to != from) (void)gt_core_holder_reset(game, to, from->f0);
    }
    return out;
}

// 0x08A9AF28 (a0 = a vector at +0x14, index = a wanted count): round the capacity up from 1 by doubling until it covers
// index + 1, then grow the vector: erase_holder_range moves the elements (capacity >= count) or fill_insert_holder_copies grows it
// (capacity < count). The temporary from Holder_make_empty is destroyed; v0 = that destruction's answer.
GT_FUNCTION(0x08A9AF28u, resize_to_power_of_two, Void, (Game &game, Ptr<hArray> self, u32 index)) {
    const u32 wanted = index + 1u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 capacity = 1u;
    if (wanted >= 2u) {
        do {
            capacity <<= 1;
        } while (capacity < wanted);
    }
    Holder_make_empty(game, address_of(local_0));
    const Ptr<u32> begin = self->elements.f0[0u];
    const Ptr<u32> end = self->elements.f0[1u];
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 2);
    if (capacity >= count) fill_insert_holder_copies(game, address_of(self->elements), end, capacity - count, &local_0);
    else erase_holder_range(game, address_of(self->elements), begin + (capacity << 2), end);
    gt_core_holder_destroy(game, &local_0);
}

// Two temporaries (sp+4 and the list entry it points to) are built and released through 08A98674, 08A76AA0 and 08A5B9EC. When
// a2 == 1 the entry's vtable slot 0x3C runs, and its record is moved by 08B85798 (unsigned index below the count) or 08B85F30.
// Any other a2 does nothing; the function returns the 1 it set.
GT_FUNCTION(0x08A9B1C4u, resize_from_argument, Word, (Game &game, u32, Ptr<Object_0881E0AC_3> owner_source, u32 mode, Ptr<Object_08A9B1C4_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, scratch, 0u);
    if (mode != 1u) return 1u;
    hArray_holder_from(game, &holder, owner_source);
    const Ptr<Object_08A9B1C4_owner> owner = holder;
    const Ptr<Object_08A9B1C4_list> list = address_of(owner->f14);
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A9B1C4_item> item = source->f0;
    if (item == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A9B1C4_vtable> vtable = item->method_table;
    const u32 method = vtable->method;
    const u32 index = call_pointer(game, method, {item}).v0;
    Holder_make_empty(game, address_of(scratch));
    const u32 begin = word(game, owner + 0x14u);
    const Ptr<u32> end = list->end;
    const u32 count = static_cast<u32>(static_cast<s32>((end - begin)) >> 2);
    const bool inside = index < count;
    if (inside) {
        erase_holder_range(game, pointer_cast<Object_089E8408_current>(list), begin + (index << 2), end);
    } else {
        fill_insert_holder_copies(game, pointer_cast<Object_089E8408_current>(list), end, index - count, &scratch);
    }
    gt_core_holder_destroy(game, &scratch);
    return gt_core_holder_destroy(game, &holder);
}

// 0x08A9B2C0 (a0 = the destination object, a1 = the source object or 0): both hold a vector of pointers at +0x14 (begin +0, end +4). The destination vector is
// resized to the source's element count (0x08B85798 trims it, 0x08B85F30 appends the missing slots), through a temporary 0x08A76AA0(frame) destroyed by
// 0x08A5B9EC; then every source element is copied into its slot: 0x08A5BB7C(0x08CB2328) when the element is null, 0x08A77444(temp, element) and, unless
// the slot is the temporary itself, 0x08A5BAD8(slot, temporary's word at frame +4), the temporary being 0x08A5B9EC'd after each. v0 = the last callee's.
GT_FUNCTION(0x08A9B2C0u, hArray_copy_from, Void, (Game &game, Ptr<hArray> self, Ptr<Object_08A9B2C0_1> other)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    if (other == 0u) return;
    const Ptr<Object_08A9B2C0_source_vector> source_vector = address_of(other->items);
    const Ptr<Object_089E8408_current> dest_vector = address_of(self->elements);
    const u32 count = static_cast<u32>(static_cast<s32>(source_vector->end - source_vector->begin) >> 2);
    Holder_make_empty(game, address_of(local_0));
    const Ptr<Object_08BF0C9C_1> begin = dest_vector->f0[0u];
    const Ptr<Object_08BF0C9C_1> end = dest_vector->f0[1u];
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (count < size) erase_holder_range(game, dest_vector, begin + (count << 2), address_of(end->elements[0u].f0));
    else fill_insert_holder_copies(game, dest_vector, end, count - size, &local_0);
    gt_core_holder_destroy(game, &local_0);
    if (count == 0u) return;
    GT_LOCAL(u32, temporary, 4u);
    u32 offset = 0u;
    for (u32 index = 0; index < count; ++index) {
        const u32 element = word(game, source_vector->begin + offset);
        const u32 slot = dest_vector->f0[0u] + offset;
        offset += 4u;
        if (element == 0u) gt_core_null_object_check(game);
        clone_object(game, pointer_cast<Object_08A77444>(&temporary), element);
        if (slot != address_of(temporary)) gt_core_holder_reset(game, slot, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
}

// Registers the script class held by `object`: names it, takes the class handle (kept at +0x38), then binds the constructor and methods.
GT_FUNCTION(0x08A9B404u, hArray_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08C2F4B8_2, local_8, 8u);
    GT_LOCAL(Object_08C2F610_2, local_10, 0x10u);
    GT_LOCAL(Object_08C2F7AC_2, local_18, 0x18u);
    GT_LOCAL(Object_08C2F948_2, local_20, 0x20u);
    const u32 name = frame.at(4u);
    const u32 set_name = object->method_table->registration_method;
    String_from_text(game, name, text_08CB2428, frame.at(1u));
    call_address(game, set_name, {object, name});
    const u32 text = word(game, name);
    const u32 representation = text - 0xCu;
    if (representation != &g_empty_string_sentinel) {  // the shared empty string is not counted
        const s32 remaining = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    register_method_by_symbol(game, object, &g_method_symbol, 0x08A991ECu);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A9B1C4u);
    register_attribute(game, object, text_08CB2430, 0x08A9B05Cu, 0x08A9B05Cu);
    register_native_method(game, object, text_08CB2438, 0x08A9B05Cu);
    register_native_method(game, object, text_08CB2440, 0x08A9A994u);
    register_native_method(game, object, text_08CB2448, 0x08A9922Cu);
    local_20.f0 = method_08C8FA5C[0u];
    local_20.f4 = g_08C8FA60;
    add_native_method_with_pair_3(game, object, text_08CB2450, &local_20);
    register_native_method(game, object, text_08CB2458, 0x08A9AA30u);
    register_native_method(game, object, text_08CB2460, 0x08A992ACu);
    register_native_method(game, object, text_08CB2464, 0x08A9A310u);
    register_native_method(game, object, text_08CB246C, 0x08A9A09Cu);
    register_native_method(game, object, text_08CB2474, 0x08A98F80u);
    register_native_method(game, object, text_08CB247C, 0x08A99864u);
    register_native_method(game, object, text_08CB2484, 0x08A9AB10u);
    register_native_method(game, object, text_08CB248C, 0x08A9A448u);
    register_native_method(game, object, text_08CB2494, 0x08A9AC60u);
    register_native_method(game, object, text_08CB249C, 0x08A99E1Cu);
    register_native_method(game, object, text_08CB24A4, 0x08A99698u);
    local_18.f4 = g_08C8FA58;
    local_18.f0 = method_08C8FA54[0u];
    register_array_member_pair_2(game, object, text_08CB24AC, &local_18);
    register_native_method(game, object, text_08CB24B4, 0x08A99198u);
    register_attribute_with_one_handler(game, object, text_08CB24C4, 0x08A9932Cu, 0u);
    local_10.f0 = method_08C8FA4C[0u];
    local_10.f4 = g_08C8FA50;
    create_method_node_with_pair_2(game, object, table_08CF6FD0, &local_10);
    local_8.f0 = method_08C8FA44[0u];
    local_8.f4 = g_08C8FA48;
    return add_native_method_with_pair_2(game, object, text_08CB24D8, &local_8);
}

GT_FUNCTION(0x08A9B748u, func_08A9B748, Void, (Game &game, u32 target, u32 source)) {
    gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A9B750u, hAny_the_class, Word, (Game &game)) {
    return g_any_class_handle;
}

GT_FUNCTION(0x08A9B75Cu, func_08A9B75C, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A9B764u, func_08A9B764, Void, (Game &game, Ptr<u32> target, u32 source)) {
    gt_core_holder_copy(game, pointer_cast<Object_08A5BA78>(target), source);
}

GT_FUNCTION(0x08A9B76Cu, func_08A9B76C, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A9B774u, hAny_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_any_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A9B798u, hAny_forget_class, Word, (Game &game)) {
    g_any_class_handle = 0u;
    return ((data_h_any_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A9B7A4u, hAny_holder_class, Word, (Game &game)) {
    return hAny_the_class(game);
}

GT_FUNCTION(0x08A9B7ACu, hAny_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_any, text_08CB24E8, 0x18u, 0x08A9B774u, 0x08A9B8D0u, 0x08A9B798u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A9B8DCu, func_08A9B8DC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A9B8E4u, func_08A9B8E4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A9B8ECu, func_08A9B8EC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A9B8F4u, func_08A9B8F4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A9B9A8u, hAny_holder_from, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hAny_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A9B9E8u, hAny_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hAny_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A9BA94u, func_08A9BA94, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A9BA9Cu, func_08A9BA9C, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A9BAA4u, func_08A9BAA4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A9BAACu, func_08A9BAAC, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A9BAB4u, func_08A9BAB4, Void, (Game &)) {
}

GT_FUNCTION(0x08A9BABCu, func_08A9BABC, Void, (Game &)) {
}

GT_FUNCTION(0x08A9BAC4u, func_08A9BAC4, Word, (Game &)) {
    return 0u;
}

// append_node_locked(this, x): under the lock +0x4C, a new 12-byte node holding x (+0x8) is linked into the list
// +0x24 (ListNode_hook).
GT_FUNCTION(0x08A9BACCu, append_node_locked, Void, (Game &game, Ptr<Object_08A9BACC> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 76u);
        const Ptr<Object_08A9BACC_node> node = allocate_memory(game, 12u, 4u);
        if (node + 8u != 0u) node->f8 = x;
        (void)ListNode_hook(game, pointer_cast<Object_089613A8>(node), address_of(self->list_head));
    }
    gt_libc_page_heap_heap_unlock(game, self + 76u);
}

GT_FUNCTION(0x08A9BB40u, copy_first_value_locked, Void, (Game &game, Ptr<u32> out, u32 source)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, source + 76u);
    (void)func_08A983E8(game, out, source + 116u);
    (void)gt_libc_page_heap_heap_unlock(game, source + 76u);
}

// copy_second_value_locked / copy_first_value_locked(out, source) -> out: under the lock source +0x4C: func_08A983E8(out, source + 0x78 /
// +0x74).
GT_FUNCTION(0x08A9BB98u, copy_second_value_locked, Void, (Game &game, Ptr<u32> out, u32 source)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, source + 76u);
    (void)func_08A983E8(game, out, source + 120u);
    (void)gt_libc_page_heap_heap_unlock(game, source + 76u);
}

GT_FUNCTION(0x08A9BBF0u, get_first_member_after_lock, Word, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        const u32 member = self + 0x4Cu;
        gt_libc_page_heap_heap_lock(game, member);
        gt_libc_page_heap_heap_unlock(game, member);
    }
    return self + 0x34u;
}

GT_FUNCTION(0x08A9BC30u, get_first_member_after_lock_2, Word, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x4Cu);
        (void)gt_libc_page_heap_heap_unlock(game, self + 0x4Cu);
    }
    return self + 0x34u;
}

GT_FUNCTION(0x08A9BC70u, get_second_member_after_lock, Word, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        const u32 member = self + 0x4Cu;
        gt_libc_page_heap_heap_lock(game, member);
        gt_libc_page_heap_heap_unlock(game, member);
    }
    return self + 0x3Cu;
}

GT_FUNCTION(0x08A9BCB0u, get_second_member_after_lock_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    {
        u32 object = self + 0x4Cu;
        gt_libc_page_heap_heap_lock(game, object);
        gt_libc_page_heap_heap_unlock(game, object);
    }
    return self + 0x3Cu;
}

GT_FUNCTION(0x08A9BCF0u, get_third_member_after_lock, Word, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        const u32 member = self + 0x4Cu;
        gt_libc_page_heap_heap_lock(game, member);
        gt_libc_page_heap_heap_unlock(game, member);
    }
    return self + 0x40u;
}

// The member at +0x4C started and stepped: get_third_member_after_lock_2 -> this + 0x40, get_first_member_after_lock_2 -> this + 0x34.
GT_FUNCTION(0x08A9BD30u, get_third_member_after_lock_2, Word, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x4Cu);
        (void)gt_libc_page_heap_heap_unlock(game, self + 0x4Cu);
    }
    return self + 0x40u;
}

GT_FUNCTION(0x08A9BD70u, get_fourth_member_after_lock, Word, (Game &game, u32 self)) {
    {
        GT_FRAME(0x10u);
        const u32 member = self + 0x4Cu;
        gt_libc_page_heap_heap_lock(game, member);
        gt_libc_page_heap_heap_unlock(game, member);
    }
    return self + 0x44u;
}

// 0x08A9BDB0: lock(this + 0x4C), body(this + 0x44, a1), then the tail call is the unlock with the lock's address.
GT_FUNCTION(0x08A9BDB0u, set_string_locked, Word, (Game &game, Ptr<Object_08A9BDB0> self, Ptr<u32> source)) {
    const u32 lock = self + 0x4Cu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    String_assign(game, address_of(self->f44), source);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

GT_FUNCTION(0x08A9BE00u, get_fifth_member_after_lock, Word, (Game &game, Ptr<Object_08A9BE00> self)) {
    GT_FRAME(0x10u);
    {
        u32 object = self + 0x4Cu;
        gt_libc_page_heap_heap_lock(game, object);
        gt_libc_page_heap_heap_unlock(game, object);
    }
    return self + 0x48u;
}

// set_value_by_object_name(this, holder): set_named_value_under_lock(this, the held object's name (func_08A7BCC0), holder).
GT_FUNCTION(0x08A9BF4Cu, set_value_by_object_name, Void, (Game &game, Ptr<Object_08A9BED4> self, Ptr<Object_08A9BED4_2> holder)) {
    u32 name;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08808D54> object = holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        name = func_08A7BCC0(game, object);
    }
    set_named_value_under_lock(game, self, name, holder);
}

// 0x08A9BFAC (a0 = object, a1 = argument): 0x08B344E0(a0 + 0x4C); target = the word at +0x38; a null target first calls 0x08A5BB7C with
// the string 0x08CB2570; then 0x08A7DE18(target, a1); then the tail call 0x08B3457C(a0 + 0x4C).
GT_FUNCTION(0x08A9BFACu, remove_entry_locked, Word, (Game &game, Ptr<Object_08A9BFAC> self, u32 argument_value)) {
    const u32 list = self + 0x4Cu;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, list);
        const Ptr<Object_08808D54> target = self->f38;
        if (target == 0u) gt_core_null_object_check(game);
        remove_registry_entry_by_key(game, target, argument_value);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, list));
}

} // namespace gt::game
