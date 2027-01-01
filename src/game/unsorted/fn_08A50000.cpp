// Functions from 08A50000 on, in address order.
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/fonts.hpp"
#include "gt/render/lights.hpp"

namespace gt::game {

using namespace structured;

// Stores a2 as the position of the stream in a1 when below its size; else error 0x80460008.
GT_FUNCTION(0x08A500D4u, seek_stream, Word, (Game &game, u32, Ptr<Object_08A500D4_1> stream, u32 position)) {
    u32 result = 0x80460008u;
    if (stream != 0u && position < stream->size) {
        stream->position = position;
        result = 0u;
    }
    return result;
}

// First word of the object at +0x10, or of the one at +8 without it.
GT_FUNCTION(0x08A5069Cu, get_active_first_word, Word, (Game &game, Ptr<Object_08A5069C> self)) {
    Ptr<Object_08A5069C_object> object = self->active_object;
    if (object == 0u) object = self->fallback_object;
    return object->f0;
}

// Replaces the entry named `key` in the map at self+0x14: removes the old one, builds a new one and inserts it if it accepts
// the source at self+0. Returns 1 when the new entry was inserted, else 0.
GT_FUNCTION(0x08A50758u, replace_font_entry, Word, (Game &game, Ptr<Object_08A50758> self, Ptr<u8> key, u32 context)) {
    GT_FRAME(0x40u);
    if (key == 0u || s8(*key) == 0) return 0u;
    const Ptr<Object_08C1CF0C> tree = address_of(self->tree);
    const u32 count = tree->tree_header.entry.f0;
    put(game, frame.at(0u), 0u);
    if (count != 0u) {
        Ptr<Object_08B5F174> node = tree->tree_header.leftmost.leftmost;
        const u32 end = self + 0x18u;
        while (end != node) {
            const Ptr<Object_08A4FC60> value = node->entry.f0;
            if (gt_libc_strcmp(game, value->name, key) == 0u) {
                if (value != 0u) {
                    destroy_string_reference_holder(game, value);
                    operator_delete(game, value);
                }
                put(game, frame.at(4u), node);
                const u32 removed = unlink_tree_node_and_rebalance(game, node, address_of(tree->tree_header));
                gt_libc_free(game, removed);
                tree->tree_header.entry.f0 -= 1u;
                break;
            }
            node = func_08B5F16C(game, node);
        }
    }
    const Ptr<Object_08A4F76C> entry = static_cast<u32>(operator_new(game, 0x14u));
    construct_font_entry(game, entry, key);
    const u32 source = self->source;
    put(game, frame.at(0u), entry);
    bool accepted = false;
    if (load_font_metrics(game, entry, source, context) != 0u) {
        accepted = build_glyph_cache(game, word(game, frame.at(0u)), self->source, context) != 0u;
    }
    if (accepted) {
        const u64 inserted = insert_string_pointer_key(game, tree, frame.at(0u));
        const u32 position = static_cast<u32>(inserted);
        put(game, frame.at(0x14u), static_cast<u32>(inserted >> 32));
        const u32 flag = u8_at(game, frame.at(0x14u));
        put(game, frame.at(4u), position);
        put8(game, frame.at(8u), flag);
        put(game, frame.at(0x10u), position);
        return 1u;
    }
    const Ptr<Object_08A4FC60> rejected = word(game, frame.at(0u));
    if (rejected != 0u) {
        destroy_string_reference_holder(game, rejected);
        operator_delete(game, rejected);
    }
    return 0u;
}

// construct_self_referential_node with other constants:
GT_FUNCTION(0x08A50A48u, init_fields_and_list, Word, (Game &game, Ptr<Object_08A50A48> self)) {
    for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(game, self + offset, 0u);
    const Ptr<Object_08A50A48_result> node = address_of(self->node);
    const u32 link = self + 0x18u;
    node->prev_link = link;
    node->f14 = 0u;
    node->f4 = 0u;
    node->f8 = 0u;
    node->next_link = link;
    return node;
}

// Zeroes five words at a0, then builds a small self-referential node at a0+0x14 whose +0xC and +0x10
// slots point to a0+0x18; v0 = a0+0x14, v1 = a0+0x18.
GT_FUNCTION(0x08A50A7Cu, construct_self_referential_node, Void, (Game &game, Ptr<Object_08A50400> self)) {
    for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(game, self + offset, 0u);
    const Ptr<Object_08C1CC2C> node = address_of(self->resource_tree);
    const Ptr<Object_08B5F174> link = address_of(self->resource_tree.tree_header);
    node->tree_header.rightmost.f0 = link;
    node->tree_header.entry.f0 = 0u;
    node->tree_header.node_colour = 0u;
    node->tree_header.parent.root = 0u;
    node->tree_header.leftmost.leftmost = link;
}

GT_FUNCTION(0x08A50AB0u, func_08A50AB0, Void, (Game &)) {
}

GT_FUNCTION(0x08A50AB8u, func_08A50AB8, Void, (Game &game, Ptr<Object_08A4CDD8>, u32 colour)) {
    render::set_colour(game, colour);
}

GT_FUNCTION(0x08A50F48u, func_08A50F48, Word, (Game &, Ptr<Object_08A50F48> self)) {
    return self + 20u;
}

// Hash table lookup or insert: probes the table's 16-bit keys for the key of `source`, starting at the count and wrapping at the
// capacity. Gives the matching record; otherwise takes the slot below the count, clears its record, stores key and flags.
GT_FUNCTION(0x08A510B4u, find_or_insert_record, Word, (Game &game, Ptr<Object_08A50F48> table, Ptr<Object_08A510B4_1> source)) {
    GT_FRAME(0x10u);
    const u32 capacity = table->capacity;
    const u32 count = table->f20;
    const Ptr<u16> keys = table->keys;
    const u32 key = source->key;
    const u32 stop = count + capacity - 1u;
    const u32 previous = signed_of(stop) < signed_of(capacity) ? stop : count - 1u;
    const u32 last = capacity - 1u;
    u32 index = count;
    for (;;) {
        const u32 candidate = keys[index];
        if (candidate == key) return table->record_base + index * table->record_size;
        if (candidate == 0u || previous == index) break;
        index = index == last ? 0u : index + 1u;
    }
    const u32 next_count = count != 0u ? count - 1u : capacity - 1u;
    table->f20 = next_count;
    const u32 size = table->record_size;
    const Ptr<u8> record = table->record_base + next_count * size;
    gt_libc_memset(game, record, 0u, size);
    table->keys[table->f20] = source->key;
    put8(game, table->f28 + table->f20, source->f4 * 2u);
    table->f5D = 1u;
    return record;
}

// 0x08A514DC (a0 = the object): mark +0x5C, 0x08B28C74(a0+0x30), 0x08B2E224 and 0x08B2E28C on the +0x2C owner, release the
// +0x28, +0xC and +0x10 blocks, take the global lock, release and clear the +0 and +4 blocks, and tail-call the unlock.
GT_FUNCTION(0x08A514DCu, stop_thread_and_close_fonts, Void, (Game &game, Ptr<Object_08A50EC0> self)) {
    GT_FRAME(0x10u);
    put8(game, self + 0x5Cu, 1u);
    signal_waiter_locked(game, address_of(self->lock));
    func_08B2E224(game, address_of(self->worker->thread));
    destroy_and_delete_thread(game, pointer_cast<Object_08B2E1AC>(self->worker));
    if (self->flags != 0u) gt_libc_free(game, self->flags);
    if (self->strip != 0u) gt_libc_free(game, self->strip);
    if (self->table != 0u) gt_libc_free(game, self->table);
    gt_libc_page_heap_heap_lock(game, &g_font_lock);
    if (self->made_font != 0u) {
        platform::font_close(game, self->made_font);
        self->made_font = 0u;
    }
    if (self->opened_font != 0u) {
        platform::font_close(game, self->opened_font);
        self->opened_font = 0u;
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, &g_font_lock);
}

// 0x08A5176C: func_08B2E924(this) runs under a 0x10 frame with s0 = this, then run_glyph_render_loop(this) takes over.
GT_FUNCTION(0x08A5176Cu, render_glyphs, Word, (Game &game, Ptr<Object_08A5159C> self)) {
    {
        GT_FRAME(0x10u);
        func_08B2E924(game);
    }
    return run_glyph_render_loop(game, self);
}

GT_FUNCTION(0x08A51794u, func_08A51794, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A5179Cu, func_08A5179C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08A517A4u, func_08A517A4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08A517ACu, func_08A517AC, Void, (Game &)) {
}

GT_FUNCTION(0x08A51C88u, stULong_the_class, Word, (Game &game)) {
    return g_stulong_class;
}

GT_FUNCTION(0x08A51C94u, stULong_holder_class, Word, (Game &game)) {
    return stULong_the_class(game);
}

GT_FUNCTION(0x08A51C9Cu, stULong_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_stulong_class = result;
    return result;
}

GT_FUNCTION(0x08A51CC0u, stULong_forget_class, Word, (Game &game)) {
    g_stulong_class = 0u;
    return ((data_st_ulong_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A51CCCu, stULong_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_ulong_class_record, text_08CAF3C0, 0x38u, 0x08A51C9Cu, 0x08A520B0u, 0x08A51CC0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A51D28u, stULong_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A51D28_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stULong_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A51E40u, stULong_holder_from, Word, (Game &game, u32 slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, slot, &g_empty_holder);
    }
    return stULong_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A51E80u, stULong_holder_from_2, Word, (Game &game, u32 slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, slot, &g_empty_holder);
    }
    return stULong_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A51EC0u, func_08A51EC0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A51EC8u, func_08A51EC8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A51ED0u, func_08A51ED0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A51ED8u, func_08A51ED8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A51EE0u, stULong_get_value, Word, (Game &game, Ptr<stULong> output, u32 format, Ptr<Object_08A51EE0_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<Object_08A51EE0_value> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A51EE0_node> node = field->node;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    const u32 second = value->f4;
    const u32 first = value->f0;
    adhoc_new_long_object(game, &local_0, format, first, second);
    Holder_copy_3(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

// stULong_set_value(_, slot, holder): the slot's storage (+0x1C, or +0x18's +0xC) takes the held object's
// 64-bit value (virtual +0x50).
GT_FUNCTION(0x08A51F5Cu, stULong_set_value, Void, (Game &game, Ptr<stULong>, Ptr<Object_08A51F5C_1> slot, Ptr<Object_08A51F5C_2> holder)) {
    GT_FRAME(0x10u);
    Ptr<Object_08A51F5C_storage> storage = slot->storage;
    if (storage == 0u) {
        const Ptr<Object_08A51F5C_owner> owner = slot->f18;
        if (owner == 0u) (void)gt_core_null_object_check(game);
        storage = owner->storage;
    }
    if (const Ptr<Object_08A51F5C_held> held = holder->held; held != 0u) {
        high_word_before(game, held->f0);  // the vtable: the high word of a method that returns none
        const GuestResult value = call_pointer(game, held->f0->f50, {held});
        storage->f0 = value.v0;
        storage->f4 = value.v1;
    }
}

GT_FUNCTION(0x08A520BCu, create_ulong_type, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stULong> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CAF428);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stULong;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A52158u, stUInt_the_class, Word, (Game &game)) {
    return g_stuint_class;
}

GT_FUNCTION(0x08A52164u, stUInt_holder_class, Word, (Game &game)) {
    return stUInt_the_class(game);
}

GT_FUNCTION(0x08A5216Cu, stUInt_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_stuint_class = result;
    return result;
}

GT_FUNCTION(0x08A52190u, stUInt_forget_class, Word, (Game &game)) {
    g_stuint_class = 0u;
    return ((data_st_uint_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A5219Cu, stUInt_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_uint_class_record, text_08CAF438, 0x38u, 0x08A5216Cu, 0x08A52574u, 0x08A52190u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A521F8u, stUInt_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A521F8_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stUInt_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A52310u, stUInt_holder_from, Word, (Game &game, u32 slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, slot, &g_empty_holder);
    }
    return stUInt_take_or_empty(game, slot, object);
}

// 0x08A52350: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A52264(a0, a1).
GT_FUNCTION(0x08A52350u, stUInt_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stUInt_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08A52390u, func_08A52390, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A52398u, func_08A52398, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A523A0u, func_08A523A0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A523A8u, func_08A523A8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

// Constructs the result from the request's string (its own, or the one of its owner).
GT_FUNCTION(0x08A523B0u, stUInt_get_value, Word, (Game &game, Ptr<stUInt> result, u32, Ptr<Object_08A523B0_2> request)) {
    Ptr<Object_08A523B0_text> text = request->text;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (text == 0u) {
        const Ptr<Object_08A523B0_owner> owner = request->owner;
        if (owner == 0u) gt_core_null_object_check(game);
        text = owner->fC;
    }
    hUInt_new_object_for_2(game, &local_0, text->f0);
    Holder_copy_3(game, result, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return result;
}

// stUInt_set_value(_, x, holder): the int slot of x's frame (+0x1C, else +0x18's +0xC) = the held object's
// virtual +0x4C when there is one.
GT_FUNCTION(0x08A52424u, stUInt_set_value, Void, (Game &game, Ptr<stUInt>, Ptr<Object_08A52424_1> x, Ptr<Object_08A52424_2> holder)) {
    GT_FRAME(0x10u);
    Ptr<Object_08A52424_slot> slot = x->slot;
    if (slot == 0u) {
        const Ptr<Object_08A52424_scope> scope = x->scope;
        if (scope == 0u) (void)gt_core_null_object_check(game);
        slot = scope->slot;
    }
    if (const Ptr<Object_08A52424_object> object = holder->f0; object != 0u) {
        const u32 answer = call_pointer(game, object->method_table->f4C, {object}).v0;
        slot->f0 = answer;
    }
}

// create_ulong_type with other constants:
GT_FUNCTION(0x08A52580u, create_uint_type, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stUInt> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CAF4A0);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stUInt;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A5261Cu, stType_the_class, Word, (Game &game)) {
    return g_sttype_class;
}

GT_FUNCTION(0x08A52628u, stType_holder_class, Word, (Game &game)) {
    return stType_the_class(game);
}

GT_FUNCTION(0x08A52630u, stType_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_sttype_class = result;
    return result;
}

GT_FUNCTION(0x08A52654u, stType_forget_class, Word, (Game &game)) {
    g_sttype_class = 0u;
    return ((data_st_type_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A52660u, stType_construct_5, Void, (Game &game, Ptr<Object_08A52660> self, u32 source)) {
    GT_FRAME(0x10u);
    hModule_construct_2(game, pointer_cast<hModule>(self), source);
    self->method_table = methods_of_stType;
}

// 0x08A52690: 0x08A7E88C(a0) then the vtable 0x08CB7440 at +0.
GT_FUNCTION(0x08A52690u, construct_returning_vtable_2, Word, (Game &game, Ptr<Object_08A52660> self, u32 source)) {
    GT_FRAME(0x10u);
    hModule_construct_2(game, pointer_cast<hModule>(self), source);
    self->method_table = methods_of_stType;
    return methods_of_stType;
}

GT_FUNCTION(0x08A526C0u, stType_get_value, Word, (Game &game, Ptr<Object_08A52660> self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A526E8u, stType_set_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A526F0u, stType_construct, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A52718u, func_08A52718, Void, (Game &)) {
}

GT_FUNCTION(0x08A52720u, stType_construct_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A52748u, func_08A52748, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A52750u, stType_construct_3, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A52778u, func_08A52778, Void, (Game &)) {
}

GT_FUNCTION(0x08A52780u, stType_construct_4, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A527A8u, func_08A527A8, Word, (Game &game, u32 self, Ptr<Object_08A527A8_1> object)) {
    const Ptr<Object_08A527A8_table> table = object->table;
    const u32 target = table->target;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

// stType_get_aligned_end_offset(this) -> round_up_to_alignment(this) + the virtual at +0x120.
GT_FUNCTION(0x08A52824u, stType_get_aligned_end_offset, Word, (Game &game, Ptr<Object_08A52824> self, u32 offset)) {
    GT_FRAME(0x10u);
    const u32 first = round_up_to_alignment(game, self, offset);
    return first + call_pointer(game, self->method_table->f120, {self}).v0;
}

GT_FUNCTION(0x08A52868u, stType_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_type_class_record, text_08CAF4B0, 0x38u, 0x08A52630u, 0x08A52D30u, 0x08A52654u);
    }
    return 0xFFFFu;
}

// Replaces the string handle with the converted one.
GT_FUNCTION(0x08A528C4u, stType_add_type_name_to_crc, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08A528C4_1> handle)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08A528C4_source> source = func_08A7BCC0(game, self);
    const Ptr<Object_08A528C4_holder> holder = source->holder;
    const u32 current = handle->current_crc;
    const Ptr<u8> text = holder->text;
    handle->current_crc = (result = update_crc_msb_first(game, current, text, word(game, text - 0xCu)));
    return result;
}

GT_FUNCTION(0x08A52900u, stType_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A52900_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = stType_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A5296Cu, stType_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A5296C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = stType_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A52A18u, stType_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_5(game, out, &g_empty_holder);  // a holder that holds nothing
    stType_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A52A58u, stType_holder_from_2, Word, (Game &game, u32 slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_5(game, slot, &g_empty_holder);
    }
    return stType_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A52A98u, func_08A52A98, Word, (Game &game, Ptr<u32> target, Ptr<u32> source)) {
    return func_08A7C0E8(game, target, source);
}

GT_FUNCTION(0x08A52AA0u, func_08A52AA0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7C0E8(game, target, source);
}

GT_FUNCTION(0x08A52AA8u, func_08A52AA8, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_5(game, target, source);
}

GT_FUNCTION(0x08A52AB0u, Holder_copy_6, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_5(game, target, source);
}

// 0x08A52EC4 (a0 = output, a1, a2 = a count, source = pointer to a source): with a positive count the source's virtual +0x3C
// gives a value (else -1), 0x08A52A18 fills sp, 0x08A52D3C builds the result at sp+4 from it, which is assigned to a0
// when a0 is not sp+4; both temporaries are destroyed. v0 = the last destroy's.
GT_FUNCTION(0x08A52EC4u, adhoc_init_24EC1C_tsm_new, Word, (Game &game, u32 out, u32 arg1, u32 count, Ptr<Object_08A52EC4_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    u32 value = 0xFFFFFFFFu;
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_08A52EC4_object> object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        value = call_pointer(game, object->method_table->f3C, {object}).v0;
    }
    stType_holder_from(game, address_of(local_0), arg1);
    const u32 first = local_0;
    if (first == 0u) gt_core_null_object_check(game);
    construct_sized_record(game, address_of(local_4), first, value, 0u, 0u);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A53074u, stStructure_the_class, Word, (Game &game)) {
    return g_ststructure_class;
}

GT_FUNCTION(0x08A53080u, stStructure_holder_class, Word, (Game &game)) {
    return stStructure_the_class(game);
}

GT_FUNCTION(0x08A53088u, stStructure_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_ststructure_class = result;
    return result;
}

GT_FUNCTION(0x08A530ACu, stStructure_forget_class, Word, (Game &game)) {
    g_ststructure_class = 0u;
    return ((data_st_structure_class_id) & 0xFFFF0000u);
}

// One of two global words, chosen by the flag at +0x58.
GT_FUNCTION(0x08A530B8u, stStructure_get_global_by_flag, Word, (Game &game, Ptr<stStructure> self)) {
    return u8_at(game, self + 0x58u) != 0u ? g_named_entry_kind_0b : g_named_entry_kind_0c;
}

GT_FUNCTION(0x08A530D8u, stStructure_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_st_structure_class_record, text_08CAF528, 0x5Cu, 0x08A53088u, 0x08A53EA4u, 0x08A530ACu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A53134u, stStructure_get_value_by_key, Word, (Game &game, Ptr<stStructure> self, u32 out, u32 key)) {
    // Looks a key up in the set at +0x38; assigns the found string, or falls back when absent.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 found = find_structure_member_node(game, address_of(self->member_tree), key);
    if (self + 0x3Cu == found) {
        return func_08A7D708(game, self, out, key);
    }
    Class_08CD20C0_new_object_for(game, address_of(local_0), key);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A531C0u, stStructure_get_value, Word, (Game &game, Ptr<stStructure> self, u32, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_0 = value;
    (void)func_08A577FC(game, &local_4, address_of(local_0));
    (void)Holder_copy_3(game, self, &local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    return self;
}

GT_FUNCTION(0x08A53214u, func_08A53214, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5321Cu, func_08A5321C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A53224u, func_08A53224, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A5322Cu, func_08A5322C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08A53234u, stStructure_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A53234_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stStructure_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A532A0u, stStructure_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A532A0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = stStructure_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A5334Cu, stStructure_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_6(game, out, &g_empty_holder);  // a holder that holds nothing
    stStructure_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A5338Cu, stStructure_holder_from_2, Word, (Game &game, u32 slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, slot, &g_empty_holder);
    }
    return stStructure_take_or_empty(game, slot, object);
}

// stStructure_create_iterator(this, x) -> a new 24-byte object (operator_new): vtable 0x08CD1F18 (after 0x08CD1F30 and Holder_make_empty(+0x4)),
// func_08A577FC(+0x8, &x), +0x10 = this + 0x3C, +0x14 = +0xC = the word this +0x44.
GT_FUNCTION(0x08A533CCu, stStructure_create_iterator, Word, (Game &game, Ptr<stStructure> self, u32 x)) {
    const Ptr<Object_08B5F174> member = pointer_cast<Object_08B5F174>(self->member_tree.member_list.f8);
    GT_FRAME(0x30u);
    const Ptr<Object_08C1D198> object = static_cast<u32>(operator_new(game, 24u));
    object->method_table = methods_08CD1F30;
    (void)Holder_make_empty(game, object + 4u);
    object->method_table = methods_08CD1F18;
    put(game, frame.at(0u), x);
    (void)func_08A577FC(game, object + 8u, frame.at(0u));
    put(game, object + 16u, self + 60u);
    put(game, object + 20u, member);
    object->member = member;
    return object;
}

// stStructure_get_max_alignment(this) -> the largest of the items' values (virtual +0x124 of each entry's object,
// func_08A52A98) in the tree +0x3C, cached in +0x54 (computed when negative, starting from 1).
GT_FUNCTION(0x08A5345Cu, stStructure_get_max_alignment, Word, (Game &game, Ptr<stStructure> self)) {
    const u32 result = word(game, self + 84u);
    if (static_cast<s32>(result) >= 0) return result;
    put(game, self + 84u, 1u);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08B5F174> end = self + 60u;
    for (Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->member_tree.member_list.f8); node != end;) {
        const Ptr<Object_08A5D460> entry = node->entry.key;
        if (entry == 0u) (void)gt_core_null_object_check(game);
        (void)func_08A52A98(game, &local_0, entry + 12u);
        Ptr<Object_08A5345C_item> item = local_0;
        if (item == 0u) (void)gt_core_null_object_check(game);
        const auto value = static_cast<s32>(call_pointer(game, item->method_table->f124, {item}).v0);
        if (static_cast<s32>(word(game, self + 84u)) < value) {
            item = local_0;
            if (item == 0u) (void)gt_core_null_object_check(game);
            put(game, self + 84u, call_pointer(game, item->method_table->f124, {item}).v0);
        }
        node = func_08B5F16C(game, node);
        (void)gt_core_holder_destroy(game, &local_0);
    }
    return word(game, self + 84u);
}

// stStructure_compute_layout(self, a1 = fp): n = self[0x4C] (the size of the red-black tree whose header is self + 0x3C, first node self[0x44]); a vector {sp[0xC] begin, sp[0x10] end, sp[0x14] capacity} of n holders is allocated (allocate_memory(4 n, 4), filled by fill_n_copies with n copies of a holder made by gt_core_holder_copy_2(sp + 4, 0x08CF6ED8)); every node's value
// object o = node[0x14] (null: gt_core_null_object_check(0x08CAF594)) is stored into the slot vector[o[0x14]] by gt_core_holder_reset (unless the slot is the node's own address), the tree walked with func_08B5F16C. self[0x54] = 1; then for every slot i the holder h = sp[8] made by func_08A52A98(sp + 8, slot_object + 0xC) (null: gt_core_null_object_check(0x08CAF548))
// gives slot_object[0x10] = round_up_to_alignment(h, c), c = the slot 0x15C of h (h, c) and self[0x54] = max(self[0x54], the slot 0x124 of h) in the signed sense; h is destroyed (gt_core_holder_destroy) each round. Then self[0x50] = round_up_to_alignment(self, c), r = stType_get_aligned_end_offset(self, fp), destroy_structure_slot_holders(begin, end, sp) and the vector's block is freed (free_memory(begin, capacity bytes, 4)); v0 = r.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08A539ACu, stStructure_compute_layout, Word, (Game &game, Ptr<stStructure> self, u32 fp)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A5BAB8, local_4, 4u);
    GT_LOCAL(u32[4], local_8, 8u);
    const u32 n = self->member_tree.member_list.key;
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->member_tree.member_list.f8);
    const Ptr<Object_08B5F174> header = self + 0x3Cu;
    local_8[1] = 0u;
    local_8[2] = 0u;
    local_8[3] = 0u;
    const u32 bytes = n << 2u;
    const u32 block = allocate_memory(game, bytes, 4u);
    local_8[3] = block + bytes;
    local_8[1] = block;
    local_8[2] = block;
    gt_core_holder_copy_2(game, &local_4, &g_empty_holder);
    fill_n_copies(game, block, n, address_of(local_4));
    gt_core_holder_destroy(game, &local_4.core_holder);
    local_8[2] = bytes + local_8[1];
    while (node != header) {
        const Ptr<Object_08A5D460> object = node->entry.key;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 slot = local_8[1] + (word(game, object + 0x14u) << 2u);
        if (slot != node + 0x14u) (void)gt_core_holder_reset(game, slot, node->entry.key);
        node = func_08B5F16C(game, node);
    }
    put(game, self + 0x54u, 1u);
    u32 accumulated = 0u;
    if (signed_of(n) > 0) {
        for (u32 i = 0u; i != n; ++i) {
            const Ptr<Object_08A539AC_slot_object> slot_object = word(game, local_8[1] + (i << 2u));
            if (slot_object == 0u) (void)gt_core_null_object_check(game);
            func_08A52A98(game, &local_8[0], address_of(slot_object->fC));
            const Ptr<Object_08A539AC_target> target = word(game, local_8[1] + (i << 2u));
            if (target == 0u) (void)gt_core_null_object_check(game);
            Ptr<Object_08A539AC_holder> holder = local_8[0];
            if (holder == 0u) (void)gt_core_null_object_check(game);
            const u32 value = round_up_to_alignment(game, holder, accumulated);
            target->f10 = value;
            holder = local_8[0];
            if (holder == 0u) (void)gt_core_null_object_check(game);
            accumulated = call_pointer(game, holder->method_table->f15C, {holder, accumulated}).v0;
            holder = local_8[0];
            if (holder == 0u) (void)gt_core_null_object_check(game);
            const u32 measure = call_pointer(game, holder->method_table->f124, {holder}).v0;
            if (signed_of(word(game, self + 0x54u)) < signed_of(measure)) {
                holder = local_8[0];
                if (holder == 0u) (void)gt_core_null_object_check(game);
                put(game, self + 0x54u, call_pointer(game, holder->method_table->f124, {holder}).v0);
            }
            gt_core_holder_destroy(game, &local_8[0]);
        }
    }
    self->member_tree.member_list.f14 = round_up_to_alignment(game, self, accumulated);
    const u32 result = stType_get_aligned_end_offset(game, pointer_cast<Object_08A52824>(self), fp);
    destroy_structure_slot_holders(game, local_8[1], local_8[2], frame.at(0u));
    const u32 begin = local_8[1];
    if (begin != 0u) (void)free_memory(game, begin);
    return result;
}

// Builds a temporary array from the object's tree, adds each entry's name to the text and notifies each entry.
GT_FUNCTION(0x08A53EB0u, stStructure_add_members_to_crc, Void, (Game &game, Ptr<stStructure> self, Ptr<Object_08A53EB0_1> output)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_089BA6E8_2> tree = address_of(self->member_tree);
    const Ptr<Object_08B5F174> header = self + 0x3Cu;
    const u32 name = frame.at(8);
    const s32 count = static_cast<s32>(tree->member_list.key);
    put(game, frame.at(0xC), 0u);
    const u32 bytes = static_cast<u32>(count) << 3;
    put(game, frame.at(0x10), 0u);
    put(game, frame.at(0x14), 0u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->member_list.f8);
    const Ptr<Object_08C1DA98> memory = allocate_memory(game, bytes, 4u);
    put(game, frame.at(0x14), memory + bytes);
    local_4 = &g_empty_string_table;
    put(game, frame.at(0xC), memory);
    put(game, frame.at(0x10), memory);
    Holder_copy_5(game, name, &g_empty_holder);
    fill_n_string_holder_entries(game, memory, static_cast<u32>(count), &local_4);
    gt_core_holder_destroy(game, name);
    const u32 text = local_4;
    const u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
    Ptr<Object_08C1DA0C> array = word(game, frame.at(0xC));
    put(game, frame.at(0x10), bytes + array);
    if (header != node) {
        do {
            Ptr<Object_08A5D460> entry = node->entry.key;
            if (entry == 0u) gt_core_null_object_check(game);
            u32 offset = word(game, entry + 0x14u);
            const Ptr<Object_08A4FC60> key = node->entry.f0;
            const u32 base = word(game, frame.at(0xC));
            offset <<= 3;
            String_assign(game, base + offset, address_of(key->string));
            entry = node->entry.key;
            const Ptr<Object_08A5D460> previous = entry;
            if (entry == 0u) {
                gt_core_null_object_check(game);
                entry = node->entry.key;
            }
            const u32 place = word(game, previous + 0x14u);
            const u32 field = word(game, frame.at(0xC)) + (place << 3) + 4u;
            if (entry == 0u) gt_core_null_object_check(game);
            if (field != entry + 0xCu) gt_core_holder_reset(game, field, entry->fC);
            node = func_08B5F16C(game, node);
        } while (node != header);
        array = word(game, frame.at(0xC));
    }
    if (count > 0) {
        s32 index = 0;
        do {
            const u32 offset = static_cast<u32>(index) << 3;
            const Ptr<u8> label = word(game, array + offset);
            const u32 sink = output->sink;
            ++index;
            const u32 joined = update_crc_msb_first(game, sink, label, word(game, label - 0xCu));
            const u32 current = word(game, frame.at(0xC));
            output->sink = joined;
            const Ptr<Object_08A53EB0_target> target = word(game, current + offset + 4u);
            if (target == 0u) gt_core_null_object_check(game);
            call_pointer(game, target->method_table->f158, {target, output});
            array = word(game, frame.at(0xC));
        } while (count != index);
    }
    destroy_string_holder_range(game, array, word(game, frame.at(0x10)), frame.at(0));
    const u32 begin = word(game, frame.at(0xC));
    if (begin != 0u) free_memory(game, begin);
}

} // namespace gt::game
