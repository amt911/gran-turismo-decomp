// Functions from 089F8000 on, in address order.
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089F8674u, mFaceColorInterpolator_destroy, Word, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_089F78A4_0>(methods_of_mFaceColorInterpolator);
    self->f38 = methods_08CC7E24;
    destroy_face_color_interpolator_elements(game, pointer_cast<Object_08BE5B74>(self->records.begin), self->records.end, frame.at(0));
    const Ptr<Object_08BE834C> begin = pointer_cast<Object_08BE834C>(self->records.begin);
    if (begin != 0u) free_memory(game, begin);
    return mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(self));
}

GT_FUNCTION(0x089F89C4u, func_089F89C4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_static_names_tree_root;
    StringTree_erase_subtree(game, &g_static_map_names_tree, argument_value);
}

GT_FUNCTION(0x089F89D4u, func_089F89D4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_face_color_interpolator_root;
    StringTree_erase_subtree(game, &g_face_color_interpolator_map, argument_value);
}

GT_FUNCTION(0x089F8A24u, func_089F8A24, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_static_map_names_tree(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089F8A68u, walk_static_map_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_static_map_names_tree(game);
    }
    walk_name_list(game, object);
}

GT_FUNCTION(0x089F8A88u, mFaceColorInterpolator_property_map, Word, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = get_face_color_interpolator_property_map(game);
    }
    const Ptr<Object_089F8A88_record> result = record;
    if (Ptr<Object_089F8A88_record>(record)->f14 == 0u) return mInterpolator_property_map(game, pointer_cast<mInterpolator>(self));
    return result;
}

GT_FUNCTION(0x089F8AC8u, func_089F8AC8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_face_color_interpolator_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089F8B0Cu, func_089F8B0C, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_face_color_interpolator_property_map(game);
    }
    func_089F877C(game, object);
}

GT_FUNCTION(0x089F9308u, set_start_values_from_object, Void, (Game &game, Ptr<Object_089F7BD4> self, Ptr<Object_089F9308_1> source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_089F7BD4_1, temporary, 4u);
    const u32 record = frame.at(0x14u);
    construct_with_default_record_2(game, pointer_cast<Object_089F9B34>(&temporary));
    // The vtable is read before the record is written, its slot after.
    const Ptr<Object_089F9308_vtable> vtable = source->method_table;
    put(game, frame.at(0x18u), &g_empty_string_table);
    put(game, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(game, record, methods_08CCFCB0);
    put(game, frame.at(0x20u), address_of(temporary));
    call_pointer(game, vtable->set_start_values, {source, record, vtable});
    const u32 header = word(game, frame.at(0x18u));
    put(game, record, methods_08CCD990);
    const u32 head = header - 0xCu;
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, header - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
    set_all_start_values_2(game, self, &temporary);
    destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&temporary));
}

GT_FUNCTION(0x089F951Cu, mFaceColorInterpolator_copy_from, Word, (Game &game, Ptr<mFaceColorInterpolator> self, Ptr<Object_08835168_1> other)) {
    {
        GT_FRAME(0x10u);
        (void)mInterpolator_copy_from(game, pointer_cast<mInterpolator>(self), other);
    }
    if (other == 0u || self + 0xA8u == other + 0xA8u) return other + 0xA8u;
    return assign_face_color_interpolator_vector(game, address_of(self->records), address_of(other->fA8));
}

// 0x089F9578: the same shape with three stack objects (+0x04, +0x24, +0x34), four float fills and two releasing calls.
GT_FUNCTION(0x089F9578u, mFaceColorInterpolator_construct_2, Word, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, first, 4u);
    const u32 second = frame.at(0x24u);
    const u32 third = frame.at(0x34u);
    mInterpolator_construct_2(game, pointer_cast<mInterpolator>(self));
    self->method_table = pointer_cast<Object_089F78A4_0>(methods_of_mFaceColorInterpolator);
    self->f38 = methods_08CC7E24;
    self->records.begin = 0u;
    self->records.end = 0u;
    self->records.capacity = 0u;
    const Ptr<Object_08BE834C> block = allocate_memory(game, 0u, 4u);
    self->records.begin = pointer_cast<Object_089A0774>(block);
    self->records.end = pointer_cast<Object_08BECEAC_2>(block);
    self->records.capacity = pointer_cast<Object_0897434C>(block);
    Class_08CCF440_construct_2(game, pointer_cast<Object_089D76A8>(&first));
    first = methods_08CCFC90;
    construct_with_default_record_2(game, second);
    construct_with_default_record_2(game, third);
    construct_record_copies_2(game, block, 0u, pointer_cast<Object_08BE834C_2>(&first));
    first = methods_08CCFC90;
    destroy_range_and_free(game, third);
    destroy_range_and_free(game, second);
    func_089D6684(game, &first);
    self->records.end = pointer_cast<Object_08BECEAC_2>(self->records.begin);
    self->answer = 0u;
    return self->records.begin;
}

GT_FUNCTION(0x089F9780u, mFaceColorInterpolator_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mFaceColorInterpolator> object = allocate_memory(game, 0xB8u, 0x4u);
    mFaceColorInterpolator_construct(game, object);
    put(game, frame.at(0u), object);
    func_089D8A60(game, out, frame.at(0u));
}

GT_FUNCTION(0x089F97D0u, mFaceColorInterpolator_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mFaceColorInterpolator_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x089F99C0 (a0 = the object, a1 = an index): the vector of 0x40-byte elements at object + 0xA8 (begin +0, end +4, capacity +8) is edited: with the index in range (0 <= index <
// the object's virtual +0x1C8 count) the element is erased by 0x08C0D458(vector, element + 0x40, element). Otherwise a default element is appended: 0x089D76A8(frame) builds it
// (frame + 0 is then set to 0x08CCFC90, the two members at frame + 0x20 / + 0x30 are built by 0x089FA09C), with room (end != capacity) its first 0x20 bytes are copied to the end slot
// (word 0 = 0x08CCFC90, when the end is not null) and the members are copy-built by 0x089FA280(slot + 0x20 / + 0x30, frame + 0x20 / + 0x30), the end moving up 0x40;
// without room 0x08C0D100(vector, end, frame) grows it. The temporaries are then destroyed by 0x089F9B74 (members) and 0x089D6684(frame) after frame + 0 is set to 0x08CCFC90 again.
// v0 = the last callee's.
GT_FUNCTION(0x089F99C0u, mFaceColorInterpolator_duplicate_or_append_record, Word, (Game &game, Ptr<mFaceColorInterpolator> self, s32 index)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32[8], local_0, 0u);
    const Ptr<Object_08BE5A78> vector = address_of(self->records);
    if (index >= 0 && index < static_cast<s32>(call_pointer(game, self->method_table->f1C8, {self}).v0)) {
        const u32 element = vector->begin + (static_cast<u32>(index) << 6);
        return insert_record_at_3(game, vector, element + 0x40u, element);
    }
    const u32 vtable = pointer_cast<Object_089F9308_vtable>(methods_08CCFC90);
    const u32 members = frame.at(0x20u);
    const u32 second_members = frame.at(0x30u);
    Class_08CCF440_construct_2(game, pointer_cast<Object_089D76A8>(&local_0[0]));
    local_0[0] = vtable;
    construct_with_default_record_2(game, members);
    construct_with_default_record_2(game, second_members);
    Ptr<Object_089F7908> end = pointer_cast<Object_089F7908>(vector->end);
    if (end == vector->capacity) {
        insert_record(game, vector, end, pointer_cast<Object_08BE5988>(&local_0[0]));
    } else {
        if (end != 0u) {
            bits(end->fC) = local_0[3];
            end->f4 = local_0[1];
            bits(end->f10) = local_0[4];
            bits(end->f14) = local_0[5];
            end->f8 = local_0[2];
            bits(end->f18) = local_0[6];
            bits(end->f1C) = local_0[7];
            end->method_table = vtable;
            copy_color_array_storage(game, end + 0x20u, members);
            copy_color_array_storage(game, end + 0x30u, second_members);
            end = pointer_cast<Object_089F7908>(vector->end);
        }
        vector->end = end + 0x40u;
    }
    local_0[0] = vtable;
    destroy_range_and_free(game, second_members);
    destroy_range_and_free(game, members);
    return func_089D6684(game, &local_0[0]);
}

GT_FUNCTION(0x089F9B24u, func_089F9B24, Word, (Game &, Ptr<Object_089F9B24> first)) {
    return first;
}

GT_FUNCTION(0x089F9B2Cu, func_089F9B2C, Word, (Game &, u32 first)) {
    return first;
}

// func_089F9B34(this, i) -> &this->array0[i] (stride 0x20; a second copy of func_089F9B54).
GT_FUNCTION(0x089F9B34u, func_089F9B34, Word, (Game &game, Ptr<Object_089F9B34> self, u32 index)) {
    return self->begin + (index << 5);
}

// func_089F9B34 with other constants:
GT_FUNCTION(0x089F9B44u, func_089F9B44, Word, (Game &game, Ptr<Object_089F9B44> self, u32 index)) {
    return self->record_base + (index << 5);
}

// func_089F9B54(this, i) -> &this->array0[i] (stride 0x20).
GT_FUNCTION(0x089F9B54u, func_089F9B54, Word, (Game &game, Ptr<Object_089F9B54> self, u32 index)) {
    return self->f0 + (index << 5);
}

GT_FUNCTION(0x089F9B64u, func_089F9B64, Word, (Game &game, Ptr<Object_089F9B64> self, u32 index)) {
    return self->record_base + (index << 5);
}

// destroy_range_and_free(this): func_08BE5888(+0x0, +0x4, &local), then gt_libc_free(+0x0) when it is set.
GT_FUNCTION(0x089F9B74u, destroy_range_and_free, Void, (Game &game, Ptr<Object_089F9B34> self)) {
    GT_FRAME(0x20u);
    (void)func_08BE5888(game, self->begin, self->end);
    const Ptr<Object_08BE6028> object = self->begin;
    if (object != 0u) gt_libc_free(game, object);
}

// ---- 0x089F9BB8: 0x08BE5888(this->+0, this->+4, &frame); v0 = this->+0, released with 0x08B35254 when non-null. ----
GT_FUNCTION(0x089F9BB8u, destroy_range_and_free_2, Void, (Game &game, Ptr<Object_089F9BB8> self)) {
    GT_FRAME(0x20u);
    func_08BE5888(game, self->begin, self->end);
    const u32 object = self->begin;
    if (object != 0u) gt_libc_free(game, object);
}

// get_entry_first_word_2(i, ...) -> the first word of entry i (12 bytes) of the table get_static_three_words(...) returns.
GT_FUNCTION(0x089F9C6Cu, get_entry_first_word_2, Word, (Game &game, u32 i)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C0E874> table = get_static_three_words(game);
    return table->begin[i].f0;
}

// 0x089F9CE0: 0x089F9BFC answers a record; v0 = ((word(+4) - word(+0)) >> 2) * 0xAAAAAAAB as a 32-bit product (mflo),
// the 12-byte element count of the vector between the two pointers.
GT_FUNCTION(0x089F9CE0u, count_table_entries, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C0E874> record = get_static_three_words(game);
    const s32 words = static_cast<s32>(record->end - record->begin);
    const u32 value = static_cast<u32>(words >> 2);
    return value * 0xAAAAAAABu;
}

// 0x089F9D1C: 0x08C0DC90 fills the temporary at sp from 0x08CF5B20's two words, then the table there is released with
// 0x08A5BC54(table, word(+8) - table words, 4) when it is not empty.
GT_FUNCTION(0x089F9D1Cu, destroy_static_table, Void, (Game &game)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089F9D1C_table> table = pointer_cast<Object_089F9D1C_table>(&g_static_three_words_table);
    destroy_replaced_12_byte_elements(game, table->begin, table->f4);
    const Ptr<Object_08C0DC90> begin = table->begin;
    if (begin != 0u) free_memory(game, begin);
}

GT_FUNCTION(0x089F9E44u, func_089F9E44, Void, (Game &game)) {
    const u32 argument_value = g_08CF5B34;
    erase_string_key(game, &g_static_string_tree, argument_value);
}

// get_keyed_tree_node_word(key): the node find_by_key_2(get_static_tree(), key) is looked up; when it is not the end (get_static_tree() + 4) v0 = node[5], otherwise 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the lookup answering the end node (v0 = 0).
GT_FUNCTION(0x089F9F7Cu, get_keyed_tree_node_word, Word, (Game &game, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> root = get_static_tree(game);
    const Ptr<Object_089F9F7C_node> node = find_by_key_2(game, root, key);
    const Ptr<Object_08B5F174> end = address_of(Ptr<Object_0896BF44>(get_static_tree(game))->string_tree);
    u32 value = 0u;
    if (end != node) value = node->f14;
    return value;
}

// 0x089F9FC8: the same shape, tail call into get_entry_first_word_2.
GT_FUNCTION(0x089F9FC8u, find_entry_first_word, Word, (Game &game, u32 key)) {
    u32 first;
    {
        GT_FRAME(0x10u);
        first = get_keyed_tree_node_word(game, key);
    }
    return get_entry_first_word_2(game, first);
}

// 0x089F9FE8: the same, tail call into get_twelve_byte_entry_address.
GT_FUNCTION(0x089F9FE8u, find_entry_address, Word, (Game &game, u32 key)) {
    u32 first;
    {
        GT_FRAME(0x10u);
        first = get_keyed_tree_node_word(game, key);
    }
    return get_twelve_byte_entry_address(game, first);
}

// construct_with_default_record_2(this): a one-element vector of 32-byte entries, built by fill_32byte_vec4_records from {1, 1, 1, 1,
// -1}; +0xC = -1.
GT_FUNCTION(0x089FA09Cu, construct_with_default_record_2, Void, (Game &game, Ptr<Object_089F9B34> self)) {
    for (const u32 offset : {0x0u, 0x4u, 0x8u}) put(game, self + offset, 0u);
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08BE6028_2, local_10, 0x10u);
    const Ptr<Object_08BE6028> data = static_cast<u32>(gt_libc_memalign(game, 16u, 32u));
    self->begin = data;
    self->end = data;
    self->capacity = data + 32u;
    const u32 one = std::bit_cast<u32>(1.0f);
    local_10.f10 = 0xFFFFFFFFu;
    for (const u32 offset : {16u, 28u, 24u, 20u}) put(game, frame.at(offset), one);
    (void)fill_32byte_vec4_records(game, data, 1u, &local_10);
    self->fC = 0xFFFFFFFFu;
    const Ptr<Object_08BE6028> answer = self->begin + 32u;
    self->end = answer;
}

// 0x089FA130 (a0 = self, a1 = other): the object is set to a 0x10-byte block 0x08B35840(0x10, 0x20) with the end at +8,
// then 0x08BE6028(block, 1, four 1.0f floats, sp) with -1 in its stack argument; the object's links are restored and,
// when the other object differs, 0x089641C4(s2, other) runs and its +0x10 word is copied.
GT_FUNCTION(0x089FA130u, construct_from_single_record_2, Word, (Game &game, Ptr<Object_089FA130> self, Ptr<Object_089FA130_1> other)) {
    GT_FRAME(0x50u);
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    const Ptr<Object_08BE6028> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x20u));
    self->f0 = block;
    self->f4 = block;
    self->f8 = block + 0x20u;
    put(game, frame.at(0x10u), 0x3F800000u);
    put(game, frame.at(0x1Cu), 0x3F800000u);
    put(game, frame.at(0x18u), 0x3F800000u);
    put(game, frame.at(0x14u), 0x3F800000u);
    put(game, frame.at(0x20u), 0xFFFFFFFFu);
    fill_32byte_vec4_records(game, block, 1u, frame.at(0x10u));
    const Ptr<Object_08BE6028> links = self->f0;
    self->fC = 0xFFFFFFFFu;
    Ptr<Object_08BE6028> result = links + 0x20u;
    self->f4 = links + 0x20u;
    if (links != other) {
        result = Vector4_assign(game, links, other);
        links->entries[0u].f10 = other->f10;
    }
    return result;
}

// 0x089FA1F4: the same shape as 0x08A75C80 with a 16-byte allocation of the range rounded to 32, then 0x08C0D7F8.
GT_FUNCTION(0x089FA1F4u, construct_from_record_range, Word, (Game &game, Ptr<Object_089FA1F4> self, Ptr<Object_089FA1F4_1> range)) {
    GT_FRAME(0x20u);
    const u32 end = range->end;
    const u32 begin = range->begin;
    self->f4 = 0u;
    const u32 size = (end - begin) & ~0x1Fu;
    self->f0 = 0u;
    self->f8 = 0u;
    const Ptr<Object_08BE6028> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, size));
    const u32 cursor_end = block + size;
    self->f0 = block;
    self->f4 = block;
    self->f8 = cursor_end;
    const Ptr<Object_08BE6028> ret = copy_20_byte_record_range(game, range->begin, range->end, block);
    self->fC = 0xFFFFFFFFu;
    self->f4 = ret;
    return ret;
}

GT_FUNCTION(0x089FA280u, copy_color_array_storage, Void, (Game &game, Ptr<Object_089F9B34> dst, Ptr<Object_089F9B34> src)) {
    dst->end = 0u;
    const u32 bytes = (src->end - src->begin) & ~31u;
    dst->begin = 0u;
    dst->capacity = 0u;
    GT_FRAME(0x20u);
    const Ptr<Object_08BE6028> data = static_cast<u32>(gt_libc_memalign(game, 16u, bytes));
    dst->begin = data;
    dst->end = data;
    dst->capacity = data + bytes;
    const Ptr<Object_08BE6028> end = copy_20_byte_record_range(game, pointer_cast<Object_08C0D7F8>(src->begin), src->end, data);
    dst->end = end;
    const u32 answer = src->fC;
    dst->fC = answer;
}

// 0x089FA30C: the same vector shape; the copy's answer goes to +4, +0xC comes from the source's +0xC and v0 is it.
GT_FUNCTION(0x089FA30Cu, copy_vector_and_return_extra, Word, (Game &game, Ptr<Object_089FA30C> self, Ptr<Object_089FA30C_1> range)) {
    GT_FRAME(0x20u);
    const u32 end = range->end;
    const u32 begin = range->begin;
    self->f4 = 0u;
    const u32 bytes = (end - begin) & ~31u;
    self->f0 = 0u;
    self->f8 = 0u;
    const Ptr<Object_08BE6028> storage = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    const u32 limit = storage + bytes;
    self->f0 = storage;
    self->f4 = storage;
    const u32 first = range->begin;
    const u32 last = range->end;
    self->f8 = limit;
    const Ptr<Object_08BE6028> copied = copy_20_byte_record_range(game, first, last, storage);
    self->f4 = copied;
    const u32 extra = range->fC;
    self->extra = extra;
    return extra;
}

// 0x089FA398 (a0 = the output record, a1 = the source range): a buffer of (source->+4 - source->+0) bytes rounded down
// to 0x20 is allocated by gt_libc_memalign(0x10, size); the record gets {buffer, buffer, buffer + size, -1} and
// copy_20_byte_record_range(source->+0, source->+4, buffer, sp) copies the range in, its answer going to +4; v0 = that answer.
GT_FUNCTION(0x089FA398u, construct_from_record_range_2, Void, (Game &game, Ptr<Object_089F9D80> target, Ptr<Object_089FA398_1> range)) {
    GT_FRAME(0x20u);
    const u32 begin = range->f0;
    const u32 end = range->end;
    const u32 size = (end - begin) & ~31u;
    target->f4 = 0u;
    target->f0 = 0u;
    target->f8 = 0u;
    const Ptr<Object_08BE6028> buffer = static_cast<u32>(gt_libc_memalign(game, 0x10u, size));
    target->f0 = buffer;
    target->f4 = buffer;
    target->f8 = buffer + size;
    const Ptr<Object_08BE6028> written = copy_20_byte_record_range(game, range->f0, range->end, buffer);
    target->fC = 0xFFFFFFFFu;
    target->f4 = written;
}

// func_089FA8A0(vector) -> (end - begin) / 32: the element count of a vector of 0x20-byte items.
GT_FUNCTION(0x089FA8A0u, func_089FA8A0, Word, (Game &game, Ptr<Object_089FA8A0> self)) {
    const u32 begin = self->begin;
    const u32 end = self->end;
    return static_cast<u32>(static_cast<s32>(end - begin) >> 5);
}

GT_FUNCTION(0x089FAE20u, set_entry, Word, (Game &game, Ptr<Object_089FAE20> self, u32 target_index, Ptr<Object_089FAE20_2> src)) {
    const u32 index = target_index << 5;
    GT_FRAME(0x20u);
    const Ptr<Object_089FAE20_begin> begin = self->f0;
    const s32 count = static_cast<s32>(self->end - begin) >> 5;
    const Ptr<Object_089FAE20_target> target = begin + index;
    if (count == 1) {
        if (begin != src) {
            Vector4_assign(game, begin, src);
            begin->f10 = src->f10;
        }
    } else if (target != src) {
        Vector4_assign(game, target, src);
        target->f10 = src->f10;
    }
    self->fC = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// 0x089FAF78: v0 = (compare_single_or_cached_values(left) ^ 1) & 0xFF — the xori then the andi.
GT_FUNCTION(0x089FAF78u, negate_single_or_cached_equality, Word, (Game &game, Ptr<Object_089F9B24> left, Ptr<Object_089F9B24> right)) {
    GT_FRAME(0x10u);
    const u32 answer = compare_single_or_cached_values(game, left, right);
    return (answer ^ 1u) & 0xFFu;
}

GT_FUNCTION(0x089FB374u, func_089FB374, Void, (Game &game, Ptr<Object_089FB25C> object, u32 source)) {
    const u32 value = 0xFFFFFFFFu;
    object->entry_index = value;
    object->begin = 0u;
    object->end = 0u;
    object->f8 = 0u;
    set_entry_index_by_key(game, object, source);
}

// func_089FB374 with other constants:
GT_FUNCTION(0x089FB38Cu, func_089FB38C, Void, (Game &game, Ptr<Object_089FB25C> object, u32 source)) {
    const u32 value = 0xFFFFFFFFu;
    object->entry_index = value;
    object->begin = 0u;
    object->end = 0u;
    object->f8 = 0u;
    set_entry_index_by_key(game, object, source);
}

// Assignment operators: assign_element_vector_and_word(this, other) -> this (assign_element_vector, then the word at +0xC);
// set_color_2(this, other) (Vector4_assign on the member at +0x150, then its word at +0x10).
GT_FUNCTION(0x089FB570u, assign_element_vector_and_word, Word, (Game &game, Ptr<Object_089F9B34> self, Ptr<Object_089F7BD4_1> other)) {
    if (self != other) {
        {
            GT_FRAME(0x10u);
            (void)assign_element_vector(game, pointer_cast<Object_08C0DCF0>(self), other);
        }
        const u32 value = other->fC;
        self->fC = value;
    }
    return self;
}

GT_FUNCTION(0x089FB8D4u, mFBox_the_class, Word, (Game &game)) {
    return g_m_f_box_class;
}

GT_FUNCTION(0x089FB8E0u, mFBox_holder_class, Word, (Game &game)) {
    return mFBox_the_class(game);
}

GT_FUNCTION(0x089FB8E8u, mFBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_f_box_class = result;
    return result;
}

GT_FUNCTION(0x089FB90Cu, mFBox_forget_class, Word, (Game &game)) {
    g_m_f_box_class = 0u;
    return ((data_fbox_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089FB918u, construct_scroll_box_base, Void, (Game &game, Ptr<mScrollBox> self)) {
    constexpr u32 kVtable7C18 = methods_08CC7C18;
    constexpr u32 kVtable79C0 = methods_of_mFBox;
    {
        GT_FRAME(0x10u);
        (void)mBox_construct_2(game, pointer_cast<mBox>(self));
    }
    self->second_method_table = kVtable7C18;
    self->method_table = kVtable79C0;
}

// mFBox_construct: as construct_scroll_box_base (base constructor mBox_construct_2, then the vtables at +0x38 and +0x0).
GT_FUNCTION(0x089FB954u, mFBox_construct, Void, (Game &game, Ptr<mBox> self)) {
    constexpr u32 kVtable7C18 = methods_08CC7C18;
    constexpr u32 kVtable79C0 = methods_of_mFBox;
    {
        GT_FRAME(0x10u);
        (void)mBox_construct_2(game, self);
    }
    self->secondary_method_table = kVtable7C18;
    self->method_table = kVtable79C0;
}

// mFBox_update_size_from_children(self): grows a size from the chain of children starting at self[0xF8] (nothing when move_flag_bit_up(self), called after mComposite_update_children_inherit_flags(),
// answers 0). x = y = 0.0f; for each child c (c = func_08965BCC(c) until it answers 0) with are_both_checks_passed(self, c) non-zero:
// get_size_2(c, sp + 0x10, sp + 0x14) and get_padding(c, sp, sp + 4, sp + 8, sp + 0xC) fill two floats and four words;
// w = sp[0x10] + (float)(sp[0] + sp[4]) and h = sp[0x14] + (float)(sp[8] + sp[0xC]); by kind = mWidget_get_pack_side(c): 1 and 2 add w to x and raise y to h
// when y < h; 0 and 3 raise x to w when x < w and add h to y; any other kind leaves both; then set_third_float_pair(c, x, y). After the chain, when 0 < x or
// 0 < y, get_rectangle(self, sp, sp + 4, sp + 8, sp + 0xC) adds (float)(sp[0] + sp[4]) to x and (float)(sp[8] + sp[0xC]) to y; finally
// set_second_float_pair(self, x, y).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only
// review, branch targets and delay slots included): `if (child != 0u) {`; `if (call_set(rt, ctx, 0x08A00448u, {self, child}) != 0u) {`;
// `if (kind == 1u || kind == 2u) {`; `if (f20 < h) f20 = h;`; `else if (kind == 0u || kind == 3u) {`; `if (0.0f < f21 || 0.0f < f20) {`.
GT_FUNCTION(0x089FB990u, mFBox_update_size_from_children, Void, (Game &game, Ptr<mFBox> self, Ptr<Object_08809BB0_1> arg)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    mComposite_update_children_inherit_flags(game, pointer_cast<Object_08A00AB0>(self), arg);
    if (move_flag_bit_up(game, pointer_cast<Object_08968DE4>(self)) == 0u) return;
    float total_height = 0.0f, total_width = 0.0f;
    const auto whole = [&](Ptr<Object_089FB990_at_whole> pair) { return static_cast<float>(signed_of(pair->f0 + pair->f4)); };
    Ptr<Object_08808D54> child = self->fF8;
    if (child != 0u) {
        for (;;) {
            if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(child)) != 0u) {
                get_size_2(game, pointer_cast<Object_08965BE0>(child), &local_10, &local_14);
                get_padding(game, child, &local_0, &local_4, &local_8, &local_C);
                const float inner_height = local_14;
                const float extra_width = whole(pointer_cast<Object_089FB990_at_whole>(&local_0));
                const float extra_height = whole(pointer_cast<Object_089FB990_at_whole>(&local_8));
                const float inner_width = local_10;
                const float height = extra_height + inner_height;
                const float width = extra_width + inner_width;
                local_14 = height;
                local_10 = width;
                const u32 kind = mWidget_get_pack_side(game, child);
                if (kind == 1u || kind == 2u) {
                    total_width = total_width + width;
                    if (total_height < height) total_height = height;
                } else if (kind == 0u || kind == 3u) {
                    if (total_width < width) total_width = width;
                    total_height = total_height + height;
                }
                set_third_float_pair(game, child, total_width, total_height);
            }
            child = func_08965BCC(game, child);
            if (child == 0u) break;
        }
        if (0.0f < total_width || 0.0f < total_height) {
            get_rectangle(game, self, address_of(local_0), address_of(local_4), address_of(local_8), address_of(local_C));
            total_width = total_width + whole(pointer_cast<Object_089FB990_at_whole>(&local_0));
            total_height = total_height + whole(pointer_cast<Object_089FB990_at_whole>(&local_8));
        }
    }
    set_second_float_pair(game, pointer_cast<Object_08965BE0>(self), total_width, total_height);
}

// mFBox_layout_children(self, parent): lays out the children of a box widget (func_089673F4; otherwise mComposite_apply_to_each_child only).
// The box's padding (get_rectangle: left, right, top, bottom) and size (get_rectangle_by_mode) give the free area; each child
// accepted by are_both_checks_passed reads its position, size (get_size_2), margins (get_padding), fill (get_start_flags),
// stretch (get_end_flags), alignment (get_two_optional_values) and spacing (get_third_float_pair) into the stack, learns from
// find_accepted_node_get_flags whether the next sibling (func_08968A38) shares half the gap, and is placed by the box's direction
// (mWidget_get_pack_side): 0 top to bottom, 1 left to right, 2 right to left, 3 bottom to top; on the stacking axis the cursor
// advances by the child's extent and gap, on the other the child is stretched, aligned or kept inside the area.
// set_bounds_2 applies what changed (mWidget_get_pack_allocate_x .. mWidget_get_pack_allocate_h say which) and apply_layout_to_child finishes the child.
GT_FUNCTION(0x089FBC08u, mFBox_layout_children, Void, (Game &game, Ptr<mFBox> self, Ptr<Object_08809BB0_1> parent)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u8, local_4, 4u);
    GT_LOCAL(Object_08966C70_1, local_20, 0x20u);
    GT_LOCAL(Object_08966C70_2, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    if (func_089673F4(game, pointer_cast<Object_089673F4>(self)) == 0u) {
        mComposite_apply_to_each_child(game, pointer_cast<Object_08A01C30>(self), parent);
        return;
    }
    const u32 x = frame.at(8u);
    const u32 y = frame.at(0xCu);
    const u32 w = frame.at(0x10u);
    const u32 h = frame.at(0x14u);
    const auto fl = [&](u32 offset) { return float_at(game, frame.at(offset)); };
    const auto in = [&](u32 offset) { return static_cast<float>(signed_of(word(game, frame.at(offset)))); };
    const auto sum = [&](u32 a, u32 b) {
        return static_cast<float>(signed_of(word(game, frame.at(a)) + word(game, frame.at(b))));
    };
    const auto flag = [&](u32 offset) { return u8_at(game, frame.at(offset)) != 0u; };
    get_rectangle(game, self, address_of(local_28), address_of(local_2C), address_of(local_30), address_of(local_34));
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, w, h);
    float right = float_at(game, w) - in(0x2Cu);
    float bottom = float_at(game, h) - in(0x34u);
    float left = in(0x28u);
    float top = in(0x30u);
    // the cross axis: stretched (fill + stretch), aligned in the free span (fill), or kept inside the area
    const auto cross_x = [&](float child_w) {
        if (flag(0u)) {
            const float span = right - left;
            const float slack = span - child_w;
            const float at = left + in(0x28u);
            put_float(game, x, at);
            if (flag(2u)) {
                put_float(game, w, span - sum(0x28u, 0x2Cu));
            } else {
                put_float(game, x, at + hot::psp_mul(slack, fl(0x18u)));
            }
            return;
        }
        if (0.0f < (right - left) - child_w) {
            const float low = left + in(0x28u);
            if (float_at(game, x) < low) {
                put_float(game, x, low);
            } else {
                const float high = (right - in(0x2Cu)) - float_at(game, w);
                if (high < float_at(game, x)) put_float(game, x, high);
            }
        } else {
            put_float(game, x, left + in(0x28u));
        }
    };
    const auto cross_y = [&](float child_h) {
        if (flag(1u)) {
            const float span = bottom - top;
            const float slack = span - child_h;
            const float at = top + in(0x30u);
            put_float(game, y, at);
            if (flag(3u)) {
                put_float(game, h, span - sum(0x30u, 0x34u));
            } else {
                put_float(game, y, at + hot::psp_mul(slack, fl(0x1Cu)));
            }
            return;
        }
        if (0.0f < (bottom - top) - child_h) {
            const float low = top + in(0x30u);
            if (float_at(game, y) < low) {
                put_float(game, y, low);
            } else {
                const float high = (bottom - in(0x34u)) - float_at(game, h);
                if (high < float_at(game, y)) put_float(game, y, high);
            }
        } else {
            put_float(game, y, top + in(0x30u));
        }
    };
    for (Ptr<Object_08808D54> child = self->first_child; child != 0u; child = func_08968A38(game, child)) {
        if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(child)) == 0u) {
            apply_layout_to_child(game, pointer_cast<Object_08965BE0>(self), parent, pointer_cast<Object_08965BE0>(child));
            continue;
        }
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(child), x, y, 0u, 0u);
        get_size_2(game, pointer_cast<Object_08965BE0>(child), w, h);
        get_padding(game, child, &local_28, &local_2C, &local_30, &local_34);
        const float child_h = sum(0x30u, 0x34u) + fl(0x14u);
        const float child_w = sum(0x28u, 0x2Cu) + fl(0x10u);
        get_start_flags(game, child, frame.at(0u), frame.at(1u));
        get_end_flags(game, child, frame.at(2u), frame.at(3u));
        get_two_optional_values(game, child, frame.at(0x18u), frame.at(0x1Cu));
        get_third_float_pair(game, child, &local_20, &local_24);
        local_4 = 0u;
        put8(game, frame.at(5u), 0u);
        const Ptr<Object_08808D54> next = func_08968A38(game, child);
        find_accepted_node_get_flags(game, self, next, address_of(local_4), frame.at(5u));
        const u32 direction = mWidget_get_pack_side(game, child);
        if (direction == 0u || direction == 3u) {
            cross_x(child_w);
            float gap = 0.0f;
            if (flag(1u)) {
                gap = (bottom - top) - fl(0x24u);
                if (flag(5u)) gap = hot::psp_mul(gap, 0.5f);
                const float at = direction == 0u ? top + in(0x30u) : (top + (fl(0x24u) - child_h)) + in(0x30u);
                put_float(game, y, at);
                if (flag(3u)) {
                    put_float(game, h, gap - sum(0x30u, 0x34u));
                } else {
                    put_float(game, y, at + hot::psp_mul(gap, fl(0x1Cu)));
                }
            } else {
                put_float(game, y, direction == 0u ? top + in(0x30u) : (bottom - child_h) + in(0x30u));
            }
            if (direction == 0u) {
                top = top + (gap + child_h);
            } else {
                bottom = bottom - (gap + child_h);
            }
        } else if (direction == 1u || direction == 2u) {
            float gap = 0.0f;
            if (flag(0u)) {
                gap = (right - left) - fl(0x20u);
                if (flag(4u)) gap = hot::psp_mul(gap, 0.5f);
                const float at = direction == 1u ? left + in(0x28u) : (left + (fl(0x20u) - child_w)) + in(0x28u);
                put_float(game, x, at);
                if (flag(2u)) {
                    put_float(game, w, gap - sum(0x28u, 0x2Cu));
                } else {
                    put_float(game, x, at + hot::psp_mul(gap, fl(0x18u)));
                }
            } else {
                put_float(game, x, direction == 1u ? left + in(0x28u) : (right - child_w) + in(0x28u));
            }
            cross_y(child_h);
            if (direction == 1u) {
                left = left + (gap + child_w);
            } else {
                right = right - (gap + child_w);
            }
        }
        const Ptr<float> move_x = mWidget_get_pack_allocate_x(game, child) != 0u ? x : 0u;
        const Ptr<float> move_y = mWidget_get_pack_allocate_y(game, child) != 0u ? y : 0u;
        const Ptr<float> size_w = mWidget_get_pack_allocate_w(game, child) != 0u ? w : 0u;
        const Ptr<float> size_h = mWidget_get_pack_allocate_h(game, child) != 0u ? h : 0u;
        set_bounds_2(game, child, move_x, move_y, size_w, size_h);
        apply_layout_to_child(game, pointer_cast<Object_08965BE0>(self), parent, pointer_cast<Object_08965BE0>(child));
    }
}

} // namespace gt::game
