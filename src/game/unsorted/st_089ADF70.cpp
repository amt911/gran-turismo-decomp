// Structured rewrites of functions from 089ADF70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089ADF70 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `data` (its header is 0xC bytes before, the count 4 bytes
// before). The shared empty string at 0x08D74FD0 is never released.
static void release_string_067(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_089ADF70
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089ADF70;

// Reads two floats from the object prepared from argument 1, boxes each into a new float object stored in the two words
// at +0x14 of a new two-entry holder, and stores that holder in the destination (argument 0).
GT_FUNCTION(0x089ADF70u, MRenderContext_getMousePosition, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, second_box, 0u);
    GT_LOCAL(u32, first_box, 4u);
    GT_LOCAL(u32, prepared, 8u);
    GT_LOCAL(Object_089AA95C_1, first_float, 0xCu);
    GT_LOCAL(Object_089AA95C_2, second_float, 0x10u);
    GT_LOCAL(u32, entries, 0x14u);

    mRenderContext_holder_from(game, &prepared, source);
    const Ptr<Object_08809BB0_1> object = prepared;
    if (object == 0u) gt_core_null_object_check(game);
    get_locked_float_pair(game, object, &first_float, &second_float);
    gt_core_holder_destroy(game, &prepared);
    ArrayObject_make(game, &entries, 2u);

    const u32 first_slot = word(game, entries + 0x14u);
    adhoc_new_float_object(game, address_of(first_box), float_of(first_float.x));
    if (first_slot != address_of(first_box)) gt_core_holder_reset(game, first_slot, first_box);
    gt_core_holder_destroy(game, &first_box);

    const float second_value = float_of(second_float.y);
    const u32 second_slot = word(game, entries + 0x14u) + 4u;
    adhoc_new_float_object(game, address_of(second_box), second_value);
    if (second_slot != address_of(second_box)) gt_core_holder_reset(game, second_slot, second_box);
    gt_core_holder_destroy(game, &second_box);

    if (destination != address_of(entries)) gt_core_holder_reset(game, destination, entries);
    return gt_core_holder_destroy(game, &entries);
}

// Only when argument 2 is 1: asks the object behind *argument 3 for a string (virtual +0xC), hands it to virtual +0x188
// of the object prepared from argument 1, and releases both.
GT_FUNCTION(0x089AEB0Cu, MRenderContext_shotScreen, Word, (Game &game, u32, u32 receiver, u32 mode, Ptr<Object_089AEB0C_3> source)) {
    GT_FRAME(0x20u);
    if (mode != 1u) {
        return 1u;
    }
    GT_LOCAL(u32, prepared, 4u);
    const u32 text = frame.at(8u);

    mRenderContext_holder_from(game, &prepared, receiver);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {text, object});
    const u32 target = prepared;
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0x188u, {target, word(game, text)});

    const u32 data = word(game, text);
    release_string_067(game.rt, game.ctx, data, frame.at(0u));
    return gt_core_holder_destroy(game, &prepared);
}

// When argument 2 is positive: gets the string of the object behind *argument 3, turns it into an integer through
// 0x089C677C on the object 0x089C9C34 returns, and stores that integer object in the holder of argument 0.
GT_FUNCTION(0x089AEBE4u, MRenderContext_existGpbBinary, Void, (Game &game, u32 destination, u32, u32 count, Ptr<Object_089AEBE4_3> source)) {
    GT_FRAME(0x30u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(Object_089A32C4_1, text, 4u);
    GT_LOCAL(u32, owner_holder, 8u);
    GT_LOCAL(u32, number, 0xCu);

    get_shared_manager_singleton(game, address_of(owner_holder));
    const Ptr<Object_089C677C> owner = owner_holder;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {address_of(text), object});
    const u32 parsed = has_key_in_entries(game, owner, &text);
    adhoc_new_integer_object(game, address_of(number), parsed);
    const u32 boxed = number;
    if (destination != address_of(number)) gt_core_holder_reset(game, destination, boxed);
    gt_core_holder_destroy(game, &number);

    const u32 data = text.string_rep;
    release_string_067(game.rt, game.ctx, data, frame.at(0u));
    gt_core_holder_destroy(game, &owner_holder);
}

// Under the lock at 0x08CF4A04: retains the object (argument 1), marks it (+0x138 bit 9), finds or inserts the node of
// this owner's (argument 0) key in a tree, gives the node a new callback block, and notifies around the object's virtual +0x164.
GT_FUNCTION(0x089AFC78u, close_page, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089AFC78_1> object)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, key_slot, 0u);
    GT_LOCAL(u32[2], entry, 4u);
    const u32 record = frame.at(0xCu);
    const u32 tree = frame.at(0x10u);
    const u32 end_node = frame.at(0x14u);

    gt_libc_page_heap_heap_lock(game, data_outer_page_lock);
    gt_core_object_retain(game, object);
    object->flags |= 0x200u;
    process_crossing_events(game, self, self + 0x30u, address_of(self->navigation_state));
    put(game, record, methods_08CCFD88);
    put(game, frame.at(0x24u), 0u);
    put(game, end_node, 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), end_node);
    put(game, frame.at(0x20u), end_node);
    key_slot = mNodeEvent_the_class(game);  // a0 is not set for this call
    Ptr<Object_08B5F174> node = find_event_tree_lower_bound(game, tree, address_of(key_slot));
    if (node == end_node || key_slot < node->entry.f0) {
        entry[0] = key_slot;
        entry[1] = 0u;
        node = hint_insert_first_tree_family(game, tree, node, address_of(entry[0]));
    }
    const Ptr<Object_08BF8BFC> block = static_cast<u32>(operator_new(game, 0xCu));
    block->method_table = methods_08CCEA88;
    block->offset = 0x08BF8A7Cu;
    block->tagged = 0u;
    node->entry.key = block;
    put(game, record, methods_08CCEA78);
    put(game, frame.at(0x28u), object);
    func_089A931C(game, self, record);
    call_virtual(game, object, 0x164u, {object, self});
    func_089A9314(game, self, record);
    gt_core_object_release(game, pointer_cast<Object_08A5B970>(object));
    func_08A5BC6C(game);
    put(game, record, methods_08CCEA78);
    destroy_tree_object_registry(game, record);
    gt_libc_page_heap_heap_unlock(game, data_outer_page_lock);
}

// With argument 2 (count) of 2 or more: collects values of the source (argument 3) into a temporary vector (its own items
// if virtual +0x78 says so, else the count - 1 words from +4) and passes it to 0x089B1CC8 on the object of argument 1.
GT_FUNCTION(0x089B1D10u, MRenderContext_insertPage, Word, (Game &game, u32, u32 destination, u32 count, Ptr<Object_089B1D10_3> source)) {
    GT_FRAME(0x60u);
    if (signed_of(count) < 2) {
        return 1u;
    }
    GT_LOCAL(u32, prepared, 0xCu);
    GT_LOCAL(u32, copy, 0x1Cu);
    const u32 vector = frame.at(0x20u);  // begin, end, capacity end
    const u32 vector_end = frame.at(0x24u);
    const u32 vector_capacity = frame.at(0x28u);

    mRootWindow_holder_from(game, address_of(copy), address_of(source->f0));
    const u32 list = source->f4.f0;
    put(game, vector, 0u);
    put(game, vector_end, 0u);
    put(game, vector_capacity, 0u);
    if (list == 0u) gt_core_null_object_check(game);
    if (call_virtual(game, list, 0x78u, {list}).v0 != 0u) {
        const u32 counted = source->f4.f0;
        if (counted == 0u) gt_core_null_object_check(game);
        const u32 wanted = call_virtual(game, counted, 0x7Cu, {counted}).v0;
        const Ptr<u8> end = word(game, vector_end);
        const Ptr<u8> begin = word(game, vector);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        GT_LOCAL(u32, zero, 8u);
        zero = 0u;
        if (wanted < size) {
            erase_render_page_word_range(game, vector, begin + wanted * 4u, end);
        } else {
            fill_insert_words(game, vector, end, wanted - size, &zero);
        }
        GT_LOCAL(Object_0880B184_2, item, 0x14u);
        GT_LOCAL(u32, item_copy, 0x18u);
        for (u32 index = 0u; index != wanted; ++index) {
            const Ptr<u32> slot = word(game, vector) + index * 4u;
            const u32 items = source->f4.f0;
            if (items == 0u) gt_core_null_object_check(game);
            call_virtual(game, items, 0x84u, {address_of(item), items, index});
            mRootWindow_holder_from(game, address_of(item_copy), &item);
            *slot = item_copy;
            gt_core_holder_destroy(game, &item_copy);
            gt_core_holder_destroy(game, &item.f0);
        }
    } else {
        const Ptr<u8> end = word(game, vector_end);
        const Ptr<u8> begin = word(game, vector);
        const u32 wanted = count - 1u;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        GT_LOCAL(u32, zero, 4u);
        zero = 0u;
        if (wanted < size) {
            erase_render_page_word_range(game, vector, begin + wanted * 4u, end);
        } else {
            fill_insert_words(game, vector, end, wanted - size, &zero);
        }
        GT_LOCAL(u32, item_copy, 0x10u);
        Ptr<Object_0880B184_2> from = address_of(source->f4);
        u32 offset = 0u;
        for (u32 next = 1u; next != count; ++next, offset += 4u, ++from) {
            const u32 base = word(game, vector);
            mRootWindow_holder_from(game, address_of(item_copy), from);
            put(game, base + offset, item_copy);
            gt_core_holder_destroy(game, &item_copy);
        }
    }
    mRenderContext_holder_from(game, &prepared, destination);
    const Ptr<Object_08809BB0_1> target = prepared;
    if (target == 0u) gt_core_null_object_check(game);
    merge_entries_and_process_crossings(game, target, copy, vector);
    gt_core_holder_destroy(game, &prepared);
    func_08BF8B48(game, word(game, vector), word(game, vector_end));
    const u32 storage = word(game, vector);
    if (storage != 0u) free_memory(game, storage);
    return gt_core_holder_destroy(game, &copy);
}

// Static initialiser shape: only for (argument 0, argument 1) == (1, 0xFFFF) it registers three static objects, the last
// with a copy of the two words at 0x08C8C914.
GT_FUNCTION(0x089B35BCu, mProject_enlist_class, Word, (Game &game, u32 initialise, u32 priority)) {
    GT_FRAME(0x20u);
    if (initialise != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_project_class_record, text_08CA5630, 0x130u, 0x089B3418u, 0x089B3CD8u, 0x089B343Cu);
    func_0897D534(game, &g_project_class_info, text_08CA5630, 0x089B437Cu, 0x089B3A58u);
    const u32 high = g_08C8C918;
    const u32 low = method_08C8C914[0u];
    GT_LOCAL(Object_08BFD208_2, pair, 0u);
    pair.f0 = low;
    pair.f4 = high;
    return init_mproject_global_node(game, &g_project_global_node, text_08CA563C, &pair);
}

// When argument 2 is positive: gets an object from 0x089B3840 and passes it to 0x089B34B0 with whether virtual +0x3C of
// the object behind *argument 3 answered non-zero.
GT_FUNCTION(0x089B3880u, MProject_exportRootWindow, Void, (Game &game, u32, u32 receiver, u32 count, Ptr<Object_089B3880_3> source)) {
    GT_FRAME(0x20u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, owner_holder, 0u);
    mProject_holder_from(game, address_of(owner_holder), receiver);
    const Ptr<Object_089B34B0> owner = owner_holder;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    set_flag_on_list_nodes(game, owner, answer != 0u ? 1u : 0u);
    gt_core_holder_destroy(game, &owner_holder);
}

// Walks the nodes from object (argument 0) +0xF4 and returns the last one whose name equals the string at *argument 1
// (compare the common length, then the lengths); 0 when none does.
GT_FUNCTION(0x089B3A9Cu, find_last_child_by_name, Word, (Game &game, Ptr<Object_089B3A9C> object, Ptr<Object_089B3A9C_1> wanted)) {
    GT_FRAME(0x40u);
    const u32 name = frame.at(4u);
    const u32 wanted_length = frame.at(8u);
    const u32 name_length = frame.at(0xCu);
    Ptr<Object_08808D54> found = 0u;
    for (Ptr<Object_08808D54> node = object->first_child; node != 0u; node = func_08968A38(game, node)) {
        const u32 value = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node));
        String_from_text(game, name, value, frame.at(1u));
        const Ptr<Object_08838DA8_1> head = wanted->head;
        const Ptr<Object_08838DA8_1> data = word(game, name);
        const u32 length = word(game, head - 0xCu);
        put(game, wanted_length, length);
        const u32 other = word(game, data - 0xCu);
        const Ptr<Object_089B3A9C_shorter> shorter = other < length ? name_length : wanted_length;
        put(game, name_length, other);
        u32 difference = length - other;
        const u32 compared = gt_libc_memcmp(game, head, data, shorter->length);
        if (compared != 0u) difference = compared;
        if (difference == 0u) found = node;
        release_string_067(game.rt, game.ctx, data, frame.at(0u));
    }
    return found;
}

// When argument 2 is positive: looks up (0x089B3A9C) the node named by the string of the object behind *argument 3 in the
// object from 0x089B3840, boxes it with 0x089A32B4 and stores the box in the holder of argument 0.
GT_FUNCTION(0x089B3DC0u, MProject_findPage, Void, (Game &game, u32 destination, u32 receiver, u32 count, Ptr<Object_089B3DC0_3> source)) {
    GT_FRAME(0x40u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, node_slot, 4u);
    GT_LOCAL(u32, box, 8u);
    const u32 text = frame.at(0xCu);
    GT_LOCAL(u32, owner_holder, 0x10u);

    mProject_holder_from(game, address_of(owner_holder), receiver);
    const Ptr<Object_089B3A9C> owner = owner_holder;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {text, object});
    const Ptr<Object_08808D54> node = find_last_child_by_name(game, owner, text);

    const u32 data = word(game, text);
    release_string_067(game.rt, game.ctx, data, frame.at(0u));
    node_slot = node;
    func_089A32B4(game, address_of(box), address_of(node_slot));
    const u32 boxed = box;
    if (destination != address_of(box)) gt_core_holder_reset(game, destination, boxed);
    gt_core_holder_destroy(game, &box);
    gt_core_holder_destroy(game, &owner_holder);
}

} // namespace gt::game
