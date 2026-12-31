// Functions from 089C8000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x089C83A4(self): destroys the node at self + 0x2C (erase_string_subtree(node + 0x18, node->+0x20), erase_subtree_2(node,
// node->+8), operator_delete(node)), then when the list sentinel self + 0x30 is not empty takes its next node
// (self->+0x34), stores that node's +8 at self + 0x2C, runs func_08B5C094(node) and tail jumps to the free of the node
// (0xC bytes, alignment 4). The empty case stores 0 at self + 0x2C and answers v0 = self + 0x30.
GT_FUNCTION(0x089C83A4u, pop_tree_pair, Void, (Game &game, Ptr<Object_089C4FD4> self)) {
    Ptr<Object_089C83A4_next> next = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0896BF44> node = self->node;
        if (node != 0u) {
            erase_string_subtree(game, node + 0x18u, node->string_tree.entry.fC);
            erase_subtree_2(game, node, pointer_cast<Object_08B5F174>(node->string_tree.parent.root));
            operator_delete(game, node);
        }
        const u32 sentinel = self->f30.next;
        if (sentinel == self + 0x30u) {
            self->node = 0u;
            return;
        }
        next = pointer_cast<Object_089C83A4_next>(self->f30.prev);
        self->node = next->node;  // the delay slot of the call
        func_08B5C094(game, pointer_cast<Object_08B5C094>(next));
    }
    free_memory(game, next);
}

// get_string_by_key(this, owner, key) -> this: the vtable, then String_assign(this, entry + 0x14) for the entry
// find_string_map_node(owner's +0x2C + 0x18, &key) finds (unless it is the end, +0x2C + 0x1C).
GT_FUNCTION(0x089C87A8u, get_string_by_key, Void, (Game &game, Ptr<u32> self, Ptr<Object_089C87A8_1> owner, Ptr<Object_089B3448> value)) {
    *self = pointer_cast<u32>(&g_empty_string_table);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = value;
    const Ptr<Object_08B5F174> entry = find_string_map_node(game, owner->block + 0x18u, address_of(local_0));
    if (entry != owner->block + 0x1Cu) (void)String_assign(game, self, entry + 0x14u);
}

// Builds a string from the name 0x08CA6654, passes the argument to the object it names and hands the result to a0 (returned).
GT_FUNCTION(0x089C8A00u, apply_value_to_named_widget, Word, (Game &game, u32 out, Ptr<Object_089C7128> context, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, name, 4u);
    GT_LOCAL(u32, holder, 8u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&name), text_08CA6654, frame.at(1u));
    get_widget_by_name(game, address_of(holder), context, address_of(name));
    const u32 data = name;
    const u32 string = data - 0xCu;
    if (string != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, string);
    }
    u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, Ptr<Object_089C8A00_object>(object)->f0->f108, {object, value});
    object = context->f3C;
    if (object == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, object, pointer_cast<Object_08A7CE50_1>(&holder));
    mProject_holder_from(game, out, address_of(holder));
    gt_core_holder_destroy(game, &holder);
    return out;
}

// 0x089C946C (a0 = object): the ring at +0x48 (its sentinel at +0x4C) is emptied under the global lock 0x08CF4E98: every node
// from the word at +0x54 releases its +0x14 through 0x089F0AFC (a null one reported through gt_core_null_object_check(0x08CA638C)) and the
// next node comes from 0x08B5F100; then 0x08C01C34(ring, ring's +8), the ring reset to empty and the lock released by tail call.
GT_FUNCTION(0x089C946Cu, release_and_clear_items, Void, (Game &game, Ptr<mManager> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C01C34> ring = address_of(self->ring);
    const Ptr<Object_089C946C_node> sentinel = self + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, &g_entries_mutex);
    Ptr<Object_089C946C_node> node = ring->head;
    while (node != sentinel) {
        const Ptr<Object_089F0AF4> item = node->item;
        if (item == 0u) gt_core_null_object_check(game);
        func_089F0AFC(game, item);
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    }
    destroy_mmanager_item_subtree(game, ring, ring->f8);
    ring->tail = sentinel;
    ring->f14 = 0u;
    ring->head = sentinel;
    ring->f8 = 0u;
    frame.close();
    gt_libc_page_heap_heap_unlock(game, &g_entries_mutex);
}

// 0x089C9528 (a0 = object): the destructor. Store the vtable 0x08CBB888, trim the array at +0x14 through
// 0x08C012FC, point its words at +0x10 / +0xC at +0x18 and clear +8 / +0x14, run 0x089C946C, release the arrays at
// +0x48 (0x08C01C34), +0x40, +0x3C and +0x38, release +0x30 (0x08C00980), trim +0x14 again, 0x08A780B0, and
// continue in the tail call 0x08A5BC54(a0, 0x80, 4).
GT_FUNCTION(0x089C9528u, mManager_destroy_and_free, Void, (Game &game, Ptr<mManager> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0896BF44> array = address_of(self->map);
        self->method_table = methods_of_mManager;
        erase_subtree_2(game, array, pointer_cast<Object_08B5F174>(array->string_tree.parent.root));
        const Ptr<Object_08B5F174> empty = address_of(self->map.string_tree);
        array->string_tree.rightmost.f0 = empty;
        array->string_tree.leftmost.leftmost = empty;
        array->string_tree.parent.root = 0u;
        array->string_tree.entry.f0 = 0u;  // in 0x089C946C's delay slot: before it runs
        release_and_clear_items(game, self);
        const Ptr<Object_08C01C34> record = address_of(self->ring);  // its word at +8 was the a1 below
        destroy_mmanager_item_subtree(game, record, record->f8);
        gt_core_holder_destroy(game, self + 0x40u);
        gt_core_holder_destroy(game, self + 0x3Cu);
        gt_core_holder_destroy(game, address_of(self->holder));
        clear_manager_circular_list(game, self + 0x30u);
        erase_subtree_2(game, array, pointer_cast<Object_08B5F174>(array->string_tree.parent.root));
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// 0x089C95D4(self): stores the vtable 0x08CBB888 at +0, runs erase_subtree_2(self + 0x14, word(self + 0x1C)), makes
// self + 0x18 the list sentinel of the member at self + 0x14 (+0x10 and +0xC point at it, +8 and +0x14 are 0), runs
// release_and_clear_items(self) and destroy_mmanager_item_subtree(self + 0x48, word(self + 0x48 + 8)), destroys self + 0x40 / +0x3C / +0x38, runs
// clear_manager_circular_list(self + 0x30) and erase_subtree_2(self + 0x14, its +8), then tail-jumps to SlotObject_destroy(self).
GT_FUNCTION(0x089C95D4u, mManager_destroy, Word, (Game &game, Ptr<mManager> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0896BF44> list = address_of(self->map);
        self->method_table = methods_of_mManager;
        erase_subtree_2(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
        list->string_tree.rightmost.f0 = address_of(self->map.string_tree);
        list->string_tree.leftmost.leftmost = address_of(self->map.string_tree);
        list->string_tree.parent.root = 0u;
        list->string_tree.entry.f0 = 0u;  // the delay slot of the call below
        release_and_clear_items(game, self);
        destroy_mmanager_item_subtree(game, address_of(self->ring), self->ring.f8);
        gt_core_holder_destroy(game, self + 0x40u);
        gt_core_holder_destroy(game, self + 0x3Cu);
        gt_core_holder_destroy(game, address_of(self->holder));
        clear_manager_circular_list(game, self + 0x30u);
        erase_subtree_2(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x089C9670 (a0 = the object): destructor-shaped. Store the vtable 0x08CBB888 at +0, release the list at +0x1C
// through 0x08C012FC(a0 + 0x14, word(a0 + 0x1C)), point the pair at +0x20 / +0x24 to +0x2C, clear +0x1C / +0x24 /
// +0x28/+0x2C's tail word, run 0x089C946C(a0), release +0x50 (0x08C01C34(a0 + 0x48, word(a0 + 0x50))), destroy the
// value objects at +0x40 / +0x3C / +0x38 (0x08A5B9EC), release the block at +0x30 (0x08C00980), release the list
// again (0x08C012FC(a0 + 0x14, word(a0 + 0x1C))) and tail-jump to 0x08A780B0(a0).
// v0 = the tail call's. Branches: none.
GT_FUNCTION(0x089C9670u, mManager_destroy_2, Word, (Game &game, Ptr<mManager> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = address_of(self->map);
    self->method_table = methods_of_mManager;
    erase_subtree_2(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    const Ptr<Object_08B5F174> pair_value = address_of(self->map.string_tree);
    list->string_tree.rightmost.f0 = pair_value;
    list->string_tree.leftmost.leftmost = pair_value;
    list->string_tree.parent.root = 0u;
    list->string_tree.entry.f0 = 0u;
    release_and_clear_items(game, self);
    destroy_mmanager_item_subtree(game, address_of(self->ring), self->ring.f8);
    gt_core_holder_destroy(game, self + 0x40u);
    gt_core_holder_destroy(game, self + 0x3Cu);
    gt_core_holder_destroy(game, address_of(self->holder));
    clear_manager_circular_list(game, self + 0x30u);
    erase_subtree_2(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    frame.close();
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Build the object in `self` (vtable + two intrusive sub-lists), hand the two heap-built 0x38-byte list holders to
// Holder_copy, copy eight words out of the global 0x08C8CC74 into the object, then walk the global node chain
// returned by push_global_list_entry(0) (head at 0x08CF40A0) calling each node's virtual at +4; returns the last such call's result.
//
// The pointer stored at self+0x3C / +0x40 is the 0x38-byte allocation, not what hModule_construct returns (that is
// object+0x20). The chain's callee must be entered through its own address, so it goes through call_pointer, not a plain call.
GT_FUNCTION(0x089C9834u, mManager_construct_2, Word, (Game &game, Ptr<mManager> self)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    const Ptr<u32> first_string = sp + 0x8u;

    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mManager;
    const Ptr<Object_0896BF44> lists = address_of(self->map);
    const Ptr<Object_08B5F174> first_end = address_of(self->map.string_tree);
    const Ptr<Object_08C00980> second_end = self + 0x30u;
    lists->string_tree.rightmost.f0 = first_end;
    lists->string_tree.leftmost.leftmost = first_end;
    lists->string_tree.entry.f0 = 0u;
    lists->string_tree.node_colour = 0u;
    lists->string_tree.parent.root = 0u;
    self->map.string_tree.entry.f8 = second_end;
    self->map.string_tree.entry.key = 0u;
    second_end->f4 = second_end;
    func_08977AE4(game, address_of(self->holder), &g_empty_holder);

    Symbol_from_text(game, pointer_cast<Object_08A69B3C>(first_string), text_08CA63AC);
    const Ptr<hModule> first_holder = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, first_holder, first_string);
    put(game, sp + 0xCu, first_holder);
    Holder_copy(game, self + 0x3Cu, sp + 0xCu);
    Symbol_release(game, first_string);

    Symbol_from_text(game, sp, text_08CA63BC);
    const Ptr<hModule> second_holder = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, second_holder, sp);
    put(game, sp + 0x4u, second_holder);
    Holder_copy(game, self + 0x40u, sp + 0x4u);
    Symbol_release(game, sp);

    const Ptr<Object_089C9834_g> defaults = &g_manager_defaults;
    const u32 word7 = defaults->word7;
    const u32 word0 = defaults->word0;
    const u32 word1 = defaults->f4;
    const u32 word2 = defaults->word2;
    const u32 word3 = defaults->word3;
    const u32 word4 = defaults->word4;
    const u32 word5 = defaults->word5;
    const u32 word6 = defaults->word6;
    const Ptr<Object_08C01C34> block = address_of(self->ring);
    const Ptr<Object_089C946C_node> list = self + 0x4Cu;
    put8(game, self + 0x46u, 1u);
    put8(game, self + 0x44u, 0u);
    put8(game, self + 0x45u, 0u);
    put8(game, self + 0x47u, 0u);
    block->tail = list;
    block->f14 = 0u;
    block->f4 = 0u;
    block->f8 = 0u;
    block->head = list;
    put(game, self + 0x7Cu, word7);
    put(game, self + 0x60u, word0);
    put(game, self + 0x64u, word1);
    put(game, self + 0x68u, word2);
    put(game, self + 0x6Cu, word3);
    put(game, self + 0x70u, word4);
    put(game, self + 0x74u, word5);
    put(game, self + 0x78u, word6);

    Ptr<Object_089C9834_result> node = push_global_list_entry(game, 0u);
    Ptr<Object_089C9834_result> result = node;
    while (node != 0u) {
        result = call_pointer(game, node->callback, {}).v0;
        node = node->fC;
    }
    return result;
}

GT_FUNCTION(0x089CA680u, copy_shared_manager, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    get_shared_manager_singleton(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089CA6C0u, mMBox_the_class, Word, (Game &game)) {
    return g_mbox_class;
}

GT_FUNCTION(0x089CA6CCu, mMBox_holder_class, Word, (Game &game)) {
    return mMBox_the_class(game);
}

GT_FUNCTION(0x089CA6D4u, mMBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mbox_class = result;
    return result;
}

GT_FUNCTION(0x089CA6F8u, mMBox_forget_class, Word, (Game &game)) {
    g_mbox_class = 0u;
    return ((data_mbox_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089CA704u, func_089CA704, Word, (Game &game, Ptr<Object_089CA704> self)) {
    return self->f120;
}

// Stores the value, at least 1.
GT_FUNCTION(0x089CA70Cu, func_089CA70C, Void, (Game &game, Ptr<Object_089CA70C> self, u32 count)) {
    self->count = count;
    if (static_cast<s32>(count) <= 0) {
        self->count = 1u;
    }
}

GT_FUNCTION(0x089CA724u, mMBox_call_member, Word, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_089CA724_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089CA724_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089CA724_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// mScrollRange_copy_from with other constants:
GT_FUNCTION(0x089CA760u, mMBox_copy_from, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_0896E9F4_1> other)) {
    {
        GT_FRAME(0x10u);
        mBox_copy_from(game, self, other);
    }
    if (other == 0u) return;
    // the three loads come before the stores
    const float z_component = other->style.f38;
    const u32 answer = other->style.style;
    const float y_component = other->style.f34;
    self->row_gap = z_component;
    self->items_per_row = answer;
    self->column_gap = y_component;
}

// Draws every item of a list in a grid: measures the cell steps, then places and draws row by row.
GT_FUNCTION(0x089CA94Cu, mMBox_draw_children_in_grid, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08809BB0_1> painter)) {
    GT_FRAME(0x80u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(Object_08966DA4_1, local_18, 0x18u);
    GT_LOCAL(Object_08966DA4_2, local_1C, 0x1Cu);
    if (func_089673F4(game, pointer_cast<Object_089673F4>(self)) == 0u) {
        mComposite_apply_to_each_child(game, pointer_cast<Object_08A01C30>(self), painter);
        return;
    }
    const auto integer = [&](u32 offset) { return static_cast<float>(static_cast<s32>(word(game, frame.at(offset)))); };
    const auto local = [&](u32 offset) { return float_at(game, frame.at(offset)); };
    const auto set_local = [&](u32 offset, float value) { put_float(game, frame.at(offset), value); };
    get_rectangle(game, self, frame.at(0x20u), 0u, frame.at(0x24u), 0u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, frame.at(0u), &local_4);
    get_second_float_pair(game, self, &local_18, &local_1C);
    const s32 columns = static_cast<s32>(self->column_count);
    float stretch_x = 0.0f;
    if (columns > 0) stretch_x = (local(0u) - local(0x18u)) / static_cast<float>(columns);
    const s32 rows = static_cast<s32>(self->row_count);
    float stretch_y = 0.0f;
    if (rows > 0) stretch_y = (local(4u) - local(0x1Cu)) / static_cast<float>(rows);
    float x = integer(0x20u);
    float y = integer(0x24u);
    Ptr<Object_08808D54> item = self->first_child;
    const float gap_x = self->column_gap;
    const float gap_y = self->row_gap;
    if (item == 0u) {
        return;
    }
    u32 column = 0u;
    u32 row = 0u;
    do {
        if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(item)) != 0u) {
            get_size_2(game, pointer_cast<Object_08965BE0>(item), frame.at(0u), &local_4);
            get_padding(game, item, &local_8, &local_C, &local_10, &local_14);
            float outer_x = integer(8u) + local(0u);
            float outer_y = integer(0x10u) + local(4u);
            outer_x += integer(0xCu);
            outer_y += integer(0x14u);
            set_local(0x18u, outer_x);
            set_local(0x1Cu, outer_y);
            get_two_optional_values(game, item, frame.at(0x28u), frame.at(0x2Cu));
            float width = self->column_widths.begin->f0[column];
            const u8 align_x = u8_at(game, self->column_flags.begin + column);
            float draw_x = x + integer(8u);
            if (align_x != 0u) {
                width += stretch_x;
                if (mWidget_get_pack_fill_x(game, item) != 0u) {
                    const u32 margin = local_8 + local_C;
                    set_local(0u, width - static_cast<float>(static_cast<s32>(margin)));
                } else {
                    draw_x = x + hot::psp_mul(width - local(0x18u), local(0x28u));
                }
            }
            const u8 align_y = u8_at(game, self->row_flags.begin + row);
            float height = self->row_heights.begin->f0[row];
            float draw_y = y + integer(0x10u);
            if (align_y != 0u) {
                height += stretch_y;
                if (mWidget_get_pack_fill_y(game, item) != 0u) {
                    const u32 margin = local_10 + local_14;
                    set_local(4u, height - static_cast<float>(static_cast<s32>(margin)));
                } else {
                    draw_y = y + hot::psp_mul(height - local(0x1Cu), local(0x2Cu));
                }
            }
            set_allowed_bounds(game, self, item, draw_x, draw_y, local(0u), local(4u));
            const float advance = width + gap_x;
            ++column;
            x += advance;
            if (column == self->items_per_row) {
                const float line = height + gap_y;
                ++row;
                column = 0u;
                y += line;
                x = integer(0x20u);
            }
        }
        apply_layout_to_child(game, pointer_cast<Object_08965BE0>(self), painter, pointer_cast<Object_08965BE0>(item));
        item = func_08968A38(game, item);
    } while (item != 0u);
}

GT_FUNCTION(0x089CADA0u, func_089CADA0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x089CADA8u, func_089CADA8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x089CADB0u, func_089CADB0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x089CADB8u, func_089CADB8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x089CADC0u, mMBox_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, &g_empty_holder);  // a holder that holds nothing
    mMBox_take_or_empty(game, out, source);
}

// mMBox_reset_tree_and_clear_vectors(this): mComposite_reset_tree_and_values(this), then erase_word_vector_range (twice) / erase_byte_range (twice) on the members +0x12C,
// +0x138, +0x144, +0x150 with (member, its first word, its second word); the last is a tail call.
GT_FUNCTION(0x089CAE40u, mMBox_reset_tree_and_clear_vectors, Void, (Game &game, Ptr<Object_08966DA4> self, u32 a1)) {
    {
        GT_FRAME(0x10u);
        (void)mComposite_reset_tree_and_values(game, pointer_cast<Object_08A02244>(self), a1);
        for (const u32 member : {300u, 312u})
            (void)erase_word_vector_range(game, self + member, word(game, self + member), word(game, self + member + 4u));
        (void)erase_byte_range(game, address_of(self->column_flags), pointer_cast<u8>(self->column_flags.begin), self->column_flags.end);
    }
    erase_byte_range(game, address_of(self->row_flags), pointer_cast<u8>(self->row_flags.begin), self->row_flags.end);
}

GT_FUNCTION(0x089CB0B0u, func_089CB0B0, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_mbox_map_root;
    StringTree_erase_subtree(game, &g_mbox_property_map, argument_value);
}

GT_FUNCTION(0x089CB100u, func_089CB100, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_mbox_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089CB144u, func_089CB144, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_mbox_property_map(game);
    }
    func_089CAF8C(game, object);
}

// mMBox_update_grid_size(self): after mComposite_update_children_inherit_flags(self), nothing when move_flag_bit_up(self) is 0. With n = self->+0x120 and `rows` =
// (self->+0xF0 - 1) / n + 1 (the quotient is kept at frame +0x30) the four vectors at +0x144 (bytes, n), +0x12C (floats, n), +0x150
// (bytes, rows) and +0x138 (floats, rows) are resized (fill_insert_bytes / 08C01DFC for bytes, fill_insert_floats / 08BEF1A8 for floats; new
// items 0) and cleared. Over the chain self->+0xF4, func_08968A38(...), whose items are_both_checks_passed(self, item) accepts, the
// item's extents (get_size_2, get_padding) are added to the per-column maximum floats [+0x12C] and per-row maxima
// [+0x138] (and the flag bytes set when mWidget_get_pack_expand_x / mWidget_get_pack_expand_y say so). Then the counts +0x15C / +0x160 of flagged columns /
// rows and the total width / height of the maxima are formed, adjusted by get_rectangle's margins (+0x124 and +0x128 spacings)
// when positive, and set_second_float_pair(self) is called with that width and height.
GT_FUNCTION(0x089CB534u, mMBox_update_grid_size, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08809BB0_1> extra)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u8, local_1, 1u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    mComposite_update_children_inherit_flags(game, pointer_cast<Object_08A00AB0>(self), extra);
    if (move_flag_bit_up(game, pointer_cast<Object_08968DE4>(self)) == 0u) return;
    const Ptr<Object_088219F8> column_flags = address_of(self->column_flags);
    const Ptr<Object_088219F8> column_widths = address_of(self->column_widths);
    const Ptr<Object_088219F8> row_flags = address_of(self->row_flags);
    const Ptr<Object_088219F8> row_heights = address_of(self->row_heights);
    const s32 last_item = signed_of(self->item_count) - 1;
    const s32 per_row = signed_of(self->items_per_row);
    const s32 last_row = quotient(last_item, per_row);
    put(game, frame.at(0x30u), static_cast<u32>(last_row));
    const u32 rows = static_cast<u32>(last_row) + 1u;
    // vector<byte> resized to `wanted` items: grown with fill_insert_bytes(vector, end, missing, &0),
    // shrunk with erase_byte_range(vector, begin + wanted, end).
    const auto resize_bytes = [&](Ptr<Object_088219F8> vector, u32 wanted, Ptr<u8> fill) {
        const Ptr<Object_088219F8_begin> begin = vector->begin;
        const Ptr<u8> end = vector->end;
        const u32 size = end - begin;
        if (wanted == size) return;
        *fill = 0u;
        if (wanted < size) erase_byte_range(game, vector, begin + wanted, end);
        else fill_insert_bytes(game, vector, end, wanted - size, fill);
    };
    const auto resize_floats = [&](Ptr<Object_088219F8> vector, u32 wanted, Ptr<u32> fill) {
        const Ptr<Object_088219F8_begin> begin = vector->begin;
        const Ptr<u8> end = vector->end;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        if (wanted == size) return;
        *fill = 0u;
        if (wanted < size) erase_word_vector_range(game, pointer_cast<Object_08BEF1A8>(vector), begin + (wanted << 2), end);
        else fill_insert_floats(game, vector, end, wanted - size, fill);
    };
    resize_bytes(column_flags, self->items_per_row, &local_1);
    resize_floats(column_widths, self->items_per_row, &local_8);
    resize_bytes(row_flags, rows, &local_0);
    resize_floats(row_heights, rows, &local_4);
    for (s32 index = 0; index < signed_of(self->items_per_row); ++index) {
        column_widths->begin->f0[index] = 0.0f;
        put8(game, column_flags->begin + static_cast<u32>(index), 0u);
    }
    for (u32 index = 0u; signed_of(rows) > 0 && index != rows; ++index) {
        row_heights->begin->f0[index] = 0.0f;
        put8(game, row_flags->begin + index, 0u);
    }
    Ptr<Object_08808D54> item = self->first_child;
    if (item != 0u) {
        u32 column = 0u;
        u32 row = 0u;
        do {
            if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(item)) != 0u) {
                get_size_2(game, pointer_cast<Object_08965BE0>(item), &local_C, &local_10);
                get_padding(game, item, &local_14, &local_18, &local_1C, frame.at(0x20u));
                const u32 horizontal_extents = local_14 + local_18;
                float item_width = static_cast<float>(signed_of(horizontal_extents));
                const u32 vertical_extents = local_1C + word(game, frame.at(0x20u));
                const float extents_height = static_cast<float>(signed_of(vertical_extents));
                item_width = item_width + local_C;
                float item_height = extents_height + local_10;
                local_C = item_width;
                local_10 = item_height;
                const Ptr<float> column_width = address_of(column_widths->begin->f0[column]);
                if (*column_width < item_width) {
                    *column_width = item_width;
                    item_height = local_10;
                }
                const Ptr<float> row_height = address_of(row_heights->begin->f0[row]);
                if (*row_height < item_height) *row_height = item_height;
                if (mWidget_get_pack_expand_x(game, item) != 0u) put8(game, column_flags->begin + column, 1u);
                if (mWidget_get_pack_expand_y(game, item) != 0u) put8(game, row_flags->begin + row, 1u);
                ++column;
                if (column == self->items_per_row) {
                    ++row;
                    column = 0u;
                }
            }
            item = func_08968A38(game, item);
        } while (item != 0u);
    }
    self->column_count = 0u;
    float total_width = 0.0f;
    const s32 columns = signed_of(self->items_per_row);
    if (columns > 0) {
        for (s32 index = 0; index < columns; ++index) {
            const float width = column_widths->begin->f0[index];
            const s32 flagged = s8_at(game, column_flags->begin + static_cast<u32>(index));
            total_width = total_width + width;
            if (flagged != 0) self->column_count += 1u;
        }
    }
    self->row_count = 0u;
    float total_height = 0.0f;
    if (signed_of(rows) > 0) {
        for (u32 index = 0u; index != rows; ++index) {
            const float height = row_heights->begin->f0[index];
            const s32 flagged = s8_at(game, row_flags->begin + index);
            total_height = total_height + height;
            if (flagged != 0) self->row_count += 1u;
        }
    }
    const float zero = 0.0f;
    if (zero < total_width || zero < total_height) {
        get_rectangle(game, self, address_of(local_14), address_of(local_18), address_of(local_1C), frame.at(0x20u));
        if (zero < total_width) {
            const u32 first_margin = local_14;
            const u32 column_gaps = self->items_per_row - 1u;
            const float spacing = self->column_gap;
            const float gap_count = static_cast<float>(signed_of(column_gaps));
            const u32 margins = first_margin + local_18;
            const float spaced = psp_mul(gap_count, spacing);
            const float margin_width = static_cast<float>(signed_of(margins));
            const float spaced_total = spaced + total_width;
            total_width = spaced_total + margin_width;
        }
        if (zero < total_height) {
            const u32 first_margin = local_1C;
            const u32 margins = first_margin + word(game, frame.at(0x20u));
            const float spaced = psp_mul(static_cast<float>(last_row), self->row_gap);
            const float spaced_total = spaced + total_height;
            total_height = spaced_total + static_cast<float>(signed_of(margins));
        }
    }
    set_second_float_pair(game, pointer_cast<Object_08965BE0>(self), total_width, total_height);
}

// A constructor: 0x08A0D658(self), the vtables 0x08CC9FD8 at *self and 0x08CCA230 at self + 0x38, the constant 2 at
// self + 0x120, and self + 0x124 .. self + 0x160 zeroed (the four three-word groups at +0x12C, +0x138, +0x144 and +0x150
// among them).
GT_FUNCTION(0x089CBAB4u, mMBox_construct, Void, (Game &game, Ptr<Object_08966DA4> self)) {
    {
        GT_FRAME(0x10u);
        {
            mBox_construct_2(game, pointer_cast<mBox>(self));
        }
        const Ptr<Object_088219F8> triple_a = address_of(self->column_widths);
        const Ptr<Object_088219F8> triple_b = address_of(self->row_heights);
        const Ptr<Object_088219F8> triple_c = address_of(self->column_flags);
        const Ptr<Object_088219F8> triple_d = address_of(self->row_flags);
        self->method_table = methods_of_mMBox;
        self->second_method_table = methods_08CCA230;
        self->items_per_row = 2u;
        self->column_gap = 0.0f;
        self->row_gap = 0.0f;
        triple_a->begin = 0u;
        triple_a->f8 = 0u;
        triple_a->end = 0u;
        triple_b->f8 = 0u;
        triple_b->end = 0u;
        self->row_heights.begin = 0u;
        self->column_flags.begin = 0u;
        triple_c->f8 = 0u;
        triple_c->end = 0u;
        triple_d->f8 = 0u;
        triple_d->end = 0u;
        self->row_flags.begin = 0u;
        self->row_count = 0u;
        self->column_count = 0u;
    }
}

GT_FUNCTION(0x089CBB48u, mMBox_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08966DA4> object = allocate_memory(game, 0x170u, 0x4u);
    mMBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A0D868(game, out, frame.at(0u));
}

GT_FUNCTION(0x089CBB98u, mMBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mMBox_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089CBBD8u, mMBox_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_08966DA4> object = allocate_memory(game, 0x170u, 4u);
    mMBox_construct(game, object);
    put(game, block, object);
    return func_08A0D868(game, out, block);
}

GT_FUNCTION(0x089CBF48u, func_089CBF48, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x089CBF50u, func_089CBF50, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x089CBF58u, func_089CBF58, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x089CBF60u, func_089CBF60, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x089CBF68u, func_089CBF68, Word, (Game &, u32 self)) {
    return self + 12u;
}

GT_FUNCTION(0x089CBF70u, func_089CBF70, Word, (Game &, Ptr<Object_089CBF70> self)) {
    return self + 16u;
}

GT_FUNCTION(0x089CBFD4u, func_089CBFD4, Void, (Game &game, Ptr<Object_089CBFD4> member, Ptr<u32> a1)) {
    String_assign(game, address_of(member->fC), a1);
}

GT_FUNCTION(0x089CBFDCu, func_089CBFDC, Void, (Game &game, Ptr<Object_089CBF70> owner, Ptr<u32> name)) {
    String_assign(game, owner + 0x10u, name);
}

// make_string_locked(a0, a1): String_from_text(a0, a1[5], &tmp) between gt_libc_page_heap_heap_lock and gt_libc_page_heap_heap_unlock of the object at 0x08CF4F40. v0 = a0.
GT_FUNCTION(0x089CBFE4u, make_string_locked, Void, (Game &game, u32 out, Ptr<Object_089CBF70> source)) {
    GT_FRAME(0x20u);
    (void)gt_libc_page_heap_heap_lock(game, &g_string_mutex);
    (void)String_from_text(game, out, source->text, frame.at(0u));
    (void)gt_libc_page_heap_heap_unlock(game, &g_string_mutex);
}

} // namespace gt::game
