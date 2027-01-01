// Structured rewrites of functions from 089C5FE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x089C6610(first, second, &out, &out + 4); on a zero answer reports the error 0x08CF6ED8 through 0x08A44960(this, ...),
// otherwise hands the answer and the two output words to 0x08A44D9C(this, answer, word, byte). Returns `this`.
GT_FUNCTION(0x089C66F4u, create_blob_holder_for_key, Void, (Game &game, u32 self, Ptr<Object_089C6610> first, u32 second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_0880D054_2> answer = query_items_for_key(game, first, second, &local_0, &local_4);
    if (answer == 0u) {
        func_08A44960(game, self, &g_empty_holder);
    } else {
        create_blob_holder_2(game, self, answer, local_4, local_0);
    }
}

// Serializes the object word at *argument into a string, feeds it to the formatter at object+0x40 and to the virtual +0x108
// of the slot sp+0x10, then reports through 0x089C79F0(object, 0x21, word, tail) and frees the temporary strings.
GT_FUNCTION(0x089C7CD4u, define_and_register_class, Void, (Game &game, Ptr<mManager> object, Ptr<Object_089C7CD4_1> argument_ptr)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A77444, head, 0xCu);
    GT_LOCAL(u32, word_slot, 0x10u);
    const u32 line = frame.at(0x14u);
    Ptr<Object_08808D54> value = argument_ptr->f0;
    if (value == 0u) gt_core_null_object_check(game);
    build_first_unset_node_value(game, &head, value);
    mNode_holder_from(game, address_of(word_slot), address_of(head));
    gt_core_holder_destroy(game, pointer_cast<u32>(&head));
    if (word_slot != 0u) {
        value = argument_ptr->f0;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 printed = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(value));
        String_from_text(game, line, printed, frame.at(0x3u));
        const u32 owner = word_slot;
        if (owner == 0u) gt_core_null_object_check(game);
        call_virtual(game, owner, 0x108u, {owner, line});
        const Ptr<Object_08808D54> entry = object->class_list;
        if (entry == 0u) gt_core_null_object_check(game);
        value = argument_ptr->f0;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 serialized = func_08A7BCC0(game, value);
        GT_LOCAL(u32, output, 8u);
        func_089BAC2C(game, address_of(output), address_of(word_slot));
        define_value_under_key(game, entry, serialized, address_of(output));
        gt_core_holder_destroy(game, &output);
        const Ptr<Object_08808D54> keep = word_slot;
        GT_LOCAL(u32, tail, 4u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&tail), table_08C8CC2C, frame.at(0x2u));
        register_tree_by_path(game, object, 0x21u, keep, &tail);
        const u32 tail_data = tail;
        const u32 tail_header = tail_data - 0xCu;
        if (tail_header != &g_empty_string_sentinel) {
            const u32 left = exchange_and_add(game, tail_data - 0x4u, 0xFFFFFFFFu);
            if (signed_of(left) <= 0) String_free_block(game, tail_header);
        }
        const u32 line_data = word(game, line);
        const u32 line_header = line_data - 0xCu;
        if (line_header != &g_empty_string_sentinel) {
            const u32 left = exchange_and_add(game, line_data - 0x4u, 0xFFFFFFFFu);
            if (signed_of(left) <= 0) String_free_block(game, line_header);
        }
    }
    gt_core_holder_destroy(game, &word_slot);
}

// Builds a 0x80-byte path string into a stack buffer from the two words at a2 and a3 (with the heap mutex held), links it
// into the global list at 0x08D69524 through 0x08C00EB8(self+0x48, &string), hands the node at +0x14 to the holder a1
// when the node differs from self+0x4C, and returns 1 in that case, 0 otherwise.
GT_FUNCTION(0x089C970Cu, find_entry_for_language, Word, (Game &game, Ptr<Object_089C970C> self, u32 holder, Ptr<u32> first, Ptr<u32> second)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u8, buffer, 8u);
    gt_libc_page_heap_heap_lock(game, &g_entries_mutex);
    const u32 index = get_language_code(game, g_language_setting->language_index);
    gt_libc_snprintf(game, address_of(buffer), 0x80u, text_08CA6664, u32(*first), index, u32(*second));
    String_from_text(game, frame.at(4u), &buffer, frame.at(1u));
    const Ptr<Object_08C00EB8_result> node = find_by_string_key(game, address_of(self->string_map), frame.at(4u));
    const u32 text = word(game, frame.at(4u));
    const u32 owned = text - 0xCu;
    if (owned != &g_empty_string_sentinel) {
        const s32 verdict = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (verdict <= 0) String_free_block(game, owned);
    }
    u32 flag = 0u;
    if (node != self + 0x4Cu) {
        flag = 1u;
        if (node + 0x14u != holder) gt_core_holder_reset(game, holder, node->f14);
    }
    gt_libc_page_heap_heap_unlock(game, &g_entries_mutex);
    return flag;
}

// Constructor: runs the base 0x08A0D658(self), stores the vtable 0x08CC9FD8 and the table 0x08CCA230 at +0x38, sets the
// count at +0x120 to 2 and clears four sub-objects at +0x12C..+0x160. Leaves v0 = 2.
GT_FUNCTION(0x089CBA20u, mMBox_construct_2, Word, (Game &game, Ptr<Object_08966DA4> self)) {
    GT_FRAME(0x10u);
    mBox_construct_2(game, pointer_cast<mBox>(self));
    self->method_table = methods_of_mMBox;
    self->second_method_table = methods_08CCA230;
    self->items_per_row = 2u;
    self->column_gap = 0.0f;
    self->row_gap = 0.0f;
    self->column_widths.begin = 0u;
    self->column_widths.f8 = 0u;
    self->column_widths.end = 0u;
    self->row_heights.f8 = 0u;
    self->row_heights.end = 0u;
    self->row_heights.begin = 0u;
    self->column_flags.begin = 0u;
    self->column_flags.f8 = 0u;
    self->column_flags.end = 0u;
    self->row_flags.f8 = 0u;
    self->row_flags.end = 0u;
    self->row_flags.begin = 0u;
    self->row_count = 0u;
    self->column_count = 0u;
    return 2u;
}

// Calls 0x089CC040(&out, self) and 0x08B1ABB0(out), then drops the counted string at `out` (unless it is the empty block
// 0x08D74FD0: count 0x08B60804(out-4, -1), free with 0x08B8542C(header, sp) when it reaches zero). Returns the 0x08B1ABB0 result.
GT_FUNCTION(0x089CC068u, count_locked_string_characters, Word, (Game &game, Ptr<Object_089CBF70> self)) {
    GT_FRAME(0x20u);
    copy_string_locked(game, frame.at(0x4u), self);
    const u32 result = count_utf8_characters(game, word(game, frame.at(0x4u)));
    const u32 pointer = word(game, frame.at(0x4u));
    const u32 block = pointer - 0xCu;
    if (block != &g_empty_string_sentinel) {
        const s32 left = signed_of(exchange_and_add(game, pointer - 0x4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, block);
    }
    return result;
}

// Destructor part: stores the vtable 0x08CCF240, releases the counted strings at +0x14, +0x10 and +0x0C (each unless its
// header is the empty block 0x08D74FD0, with the count call and free as in 0x089CC068), then calls 0x08A5BB5C(self).
GT_FUNCTION(0x089CC4C0u, Class_08CCF240_destroy, Word, (Game &game, Ptr<Object_089CBF70> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08989264_table>(methods_08CCF240);
    const auto drop_string = [&](Ptr<u32> address, u32 pad) {
        const Ptr<Object_0897783C_object> data = *address;
        const u32 header = data - 0xCu;
        if (header == &g_empty_string_sentinel) return;
        const u32 count = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, header);
    };
    drop_string(self + 0x14u, frame.at(0x2u));
    drop_string(self + 0x10u, frame.at(0x1u));
    drop_string(address_of(self->string), frame.at(0u));
    return func_08A5BB5C(game, pointer_cast<u32>(self));
}

// Constructor: runs the base 0x08A5B828(self), stores the vtable 0x08CCF240 at +0 and the empty string 0x08D74FDC at
// +0x14, +0x0C and +0x10. Leaves v0 = 0x08CCF240 and v1 = 0x08D74FDC.
GT_FUNCTION(0x089CC760u, Class_08CCF240_construct_2, Word, (Game &game, Ptr<Object_089CBF70> self)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    const u32 empty = &g_empty_string_table;
    self->text = empty;
    self->method_table = pointer_cast<Object_08989264_table>(methods_08CCF240);
    self->string = empty;
    self->f10 = empty;
    return methods_08CCF240;
}

// Picks an output float at sp+0 for a4 (t0) when self[0x120] is zero, else for a3; asserts self[0x188] is non-null
// (0x08CA6984) and calls 0x0896A35C(object, 0, 0, a3, a4). v0 is the call's result and f0 the float written to sp+0.
GT_FUNCTION(0x089CD6ACu, get_cross_axis_size, Float, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    const u32 flag = self->style.style;
    const Ptr<Object_08808D54> object = self->style.f98;
    if (object == 0u) gt_core_null_object_check(game);
    if (flag == 0u) {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, 0u, &local_0);
    } else {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, &local_0, 0u);
    }
    return local_0;
}

} // namespace gt::game
