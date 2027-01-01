// Functions from 08AAC000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AAC03Cu, stUByte_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AAC03C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stUByte_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08AAC154u, stUByte_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, kTableArgument);
    }
    return stUByte_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08AAC194u, stUByte_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, &g_empty_holder);
    }
    return stUByte_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08AAC1D4u, func_08AAC1D4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08AAC1DCu, func_08AAC1DC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08AAC1E4u, func_08AAC1E4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08AAC1ECu, func_08AAC1EC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08AAC1F4u, stUByte_get_value, Word, (Game &game, Ptr<stUByte> output, u32, Ptr<Object_08AAC1F4_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<u8> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08AAC1F4_node> node = field->node;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    construct_byte_value_holder(game, &local_0, *value);
    Holder_copy_3(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

// stUByte_set_value(_, a, b): the byte at (a's +0x1C, or the +0xC of a's +0x18) = the virtual +0x44 of the object *b (when set).
GT_FUNCTION(0x08AAC26Cu, stUByte_set_value, Void, (Game &game, Ptr<stUByte>, Ptr<Object_08AAC26C_1> a, Ptr<Object_08AAC26C_2> b)) {
    GT_FRAME(0x10u);
    Ptr<u8> target = a->target;
    if (target == 0u) {
        const Ptr<Object_08AAC26C_holder> holder = a->f18;
        if (holder == 0u) (void)gt_core_null_object_check(game);
        target = holder->fC;
    }
    const Ptr<Object_08AAC26C_object> object = b->f0;
    if (object == 0u) return;
    *target = call_pointer(game, object->f0->f44, {object}).v0;
}

GT_FUNCTION(0x08AAC3C8u, create_ubyte, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stUByte> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CB32A8);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stUByte;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08AAC464u, stBool_the_class, Word, (Game &game)) {
    return g_st_bool_class_handle;
}

GT_FUNCTION(0x08AAC470u, stBool_holder_class, Word, (Game &game)) {
    return stBool_the_class(game);
}

GT_FUNCTION(0x08AAC478u, stBool_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_st_bool_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AAC49Cu, stBool_forget_class, Word, (Game &game)) {
    g_st_bool_class_handle = 0u;
    return ((data_st_bool_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AAC4A8u, stBool_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_st_bool, text_08CB32B8, 0x38u, 0x08AAC478u, 0x08AAC888u, 0x08AAC49Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AAC504u, stBool_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AAC504_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = stBool_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// 0x08AAC570 (172 B): same shape as release_chain with first call 0x08AAC470, written out here: the final release
// 0x08A5B9EC gets a1 = the word loaded from sp (the asm's delay slot sets a1 = v0 on both paths), which the shared helper
// does not pass.
GT_FUNCTION(0x08AAC570u, stBool_take_or_empty, Word, (Game &game, u32 self, Ptr<Object_08AAC570_1> slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, sp, 0u);
    const u32 object = slot->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, self, 0u);
        return 1u;
    }
    const u32 a = stBool_holder_class(game);
    const u32 b = gt_game_isInstanceOf(game, object, a);
    if (b != 0u) {
        gt_core_holder_reset(game, self, slot->f0);
        return 1u;
    }
    Holder_make_empty(game, address_of(sp));
    u32 succeeded = 0u;
    const u32 v = sp;
    if (v != 0u) {
        gt_core_holder_reset(game, self, v);
        succeeded = 1u;
    }
    gt_core_holder_destroy(game, &sp);
    return succeeded;
}

GT_FUNCTION(0x08AAC61Cu, func_08AAC61C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08AAC624u, func_08AAC624, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_6(game, target, source);
}

GT_FUNCTION(0x08AAC62Cu, func_08AAC62C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08AAC634u, func_08AAC634, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08AAC63Cu, stBool_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_6(game, out, &g_empty_holder);  // a holder that holds nothing
    stBool_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08AAC67Cu, stBool_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy_6(game, self, kTableArgument);
    }
    return stBool_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08AAC894u, create_bool, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<stBool> object = allocate_memory(game, 0x38u, 4u);
    Symbol_from_text(game, &local_0, text_08CB3320);
    stType_construct_5(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    Symbol_release(game, &local_0.symbol);
    object->method_table = methods_of_stBool;
    local_4 = object;
    Holder_copy_6(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08AAC930u, func_08AAC930, Void, (Game &)) {
}

// The value at object, clamped to 26 (unsigned).
GT_FUNCTION(0x08AAC958u, func_08AAC958, Word, (Game &game, u32, Ptr<Object_08AAC958_1> object)) {
    const u32 value = object->f0;
    return value < 0x1Bu ? value : 0x1Au;
}

// find_or_create_name_entry(self, key): returns self->+0x80 when the key string (a libstdc++ string slot) is empty or compares equal
// to the string String_from_text(0x08CB3374) makes (length difference, gt_libc_memcmp on the common length; that string
// released). Otherwise under the lock at self + 0x84 (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock) the map at self + 0x68 (end self + 0x6C)
// is searched with a copy of the key (String_copy, hash gt_game_crc32(0, text, length) at frame +0x14): find_by_number_and_text
// finds an entry whose +0x18 is the result; else a 12-byte node (func_08A69520(0xC), key copy at +4, 0x1A at +8) is made and
// find_lower_bound_by_key (lower bound) / insert_hinted_word_text_node (insert at the hint, with the key copy as frame +0x18) put it into the map
// (the entry's +0x18 = the node; an existing entry with an equal hash and key gets the node directly). The key copy is
// released, the lock freed and the entry's node returned.
GT_FUNCTION(0x08AACAF8u, find_or_create_name_entry, Word, (Game &game, Ptr<Object_08AACAF8> self, Ptr<u32> key)) {
    GT_FRAME(0x60u);
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    if (word(game, *key - 0xCu) == 0u) {
        return self->name_table.header.entry.key;
    }
    String_from_text(game, frame.at(4u), text_08CB3374, frame.at(3u));
    const Ptr<Object_08838DA8_1> text = *key;
    const Ptr<Object_08838DA8_1> other = word(game, frame.at(4u));
    const u32 text_length = word(game, text - 0xCu);
    put(game, frame.at(0xCu), text_length);
    const Ptr<Object_08AACAF8_other_rep> other_rep = other - 0xCu;
    const u32 other_length = other_rep->length;
    put(game, frame.at(8u), other_length);
    u32 difference = text_length - other_length;
    const u32 shorter = word(game, other_length < text_length ? frame.at(8u) : frame.at(0xCu));
    const u32 compared = gt_libc_memcmp(game, text, other, shorter);
    if (compared != 0u) difference = compared;
    if (other_rep != kEmptyRep) {
        if (!(signed_of(exchange_and_add(game, other - 4u, 0xFFFFFFFFu)) > 0)) String_free_block(game, other_rep);
    }
    if (difference == 0u) {
        return self->name_table.header.entry.key;
    }
    const u32 lock = self + 0x84u;
    const Ptr<Object_08C345A8> map = address_of(self->name_table);
    const u32 end = self + 0x6Cu;
    GT_LOCAL(u32[2], copy, 0x10u);
    const u32 hash = frame.at(0x14u);
    GT_LOCAL(Object_08C34990_3, pending, 0x18u);
    gt_libc_page_heap_heap_lock(game, lock);
    String_copy(game, pointer_cast<Object_08B88F44>(&copy[0]), key);
    const Ptr<Object_08838DA8_1> copy_text = *key;
    copy[1] = gt_game_crc32(game, 0u, pointer_cast<u8>(copy_text), word(game, copy_text - 0xCu));
    const Ptr<Object_08AACAF8_found> found = find_by_number_and_text(game, map, pointer_cast<Object_08C34FE8_1>(&copy[0]));
    u32 result;
    if (found != end) {
        result = found->f18;
    } else {
        const Ptr<Object_088AFB3C_next> memory = func_08A69520(game, 0xCu);
        memory->f0 = 0u;
        String_copy(game, memory + 4u, key);
        result = memory;
        Ptr<Object_088AFB3C_next>(result)->f8 = 0x1Au;
        const Ptr<Object_08B5F174> position = find_lower_bound_by_key(game, map, pointer_cast<Object_08C34770_1>(&copy[0]));
        Ptr<Object_08B5F174> entry = 0u;
        bool settled = false;
        bool insert = true;
        if (position != found) {
            const Ptr<Object_08A5D460> entry_hash = position->entry.key;
            entry = position;
            if (copy[1] < entry_hash) {
                insert = true;
            } else if (entry_hash < copy[1]) {
                insert = false;
                settled = true;
            } else {
                const u32 copy_length = word(game, copy[0] - 0xCu);
                put(game, frame.at(8u), copy_length);
                const u32 entry_length = word(game, position->entry.f0 - 0xCu);
                const Ptr<Object_08AACAF8_pick> pick = entry_length < copy_length ? frame.at(0xCu) : frame.at(8u);
                put(game, frame.at(0xCu), entry_length);
                s32 order = static_cast<s32>(copy_length - entry_length);
                const u32 r = gt_libc_memcmp(game, copy[0], position->entry.f0, pick->length);
                if (r != 0u) order = static_cast<s32>(r);
                insert = order < 0;
                settled = !insert;
            }
        }
        if (settled) {
            entry->entry.f8 = result;
        } else {
            String_copy(game, pointer_cast<Object_08B88F44>(&pending), &copy[0]);
            pending.key = copy[1];
            pending.f8 = 0u;
            entry = insert_hinted_word_text_node(game, map, position, &pending);
            const u32 pending_text = pending.text;
            const u32 pending_rep = pending_text - 0xCu;
            if (pending_rep != kEmptyRep) {
                if (!(signed_of(exchange_and_add(game, pending_text - 4u, 0xFFFFFFFFu)) > 0))
                    String_free_block(game, pending_rep);
            }
            entry->entry.f8 = result;
        }
    }
    const u32 copy_final = copy[0];
    const u32 copy_rep = copy_final - 0xCu;
    if (copy_rep != kEmptyRep) {
        if (!(signed_of(exchange_and_add(game, copy_final - 4u, 0xFFFFFFFFu)) > 0)) String_free_block(game, copy_rep);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// 0x08AAD580: 0x08AACE40(this, 0); base = this + 0x68; 0x08B28DC4(this + 0x84); 0x08C345A8(base, word(base + 8)); unless this is 0
// or base, 26 times: 0x08A69D68(slot) with slot walking down from base - 4 by 4.
GT_FUNCTION(0x08AAD580u, destroy_string_table_and_mutex, Void, (Game &game, Ptr<Object_08AACE40> self)) {
    GT_FRAME(0x10u);
    register_or_release_records(game, self, 0u);
    const Ptr<Object_08C345A8> base = address_of(self->f68);
    LightMutex_delete_mutex(game, self + 0x84u);
    destroy_string_nodes(game, base, pointer_cast<Object_08B5F174>(base->header.parent.root));
    if (self != 0u && self != base) {
        u32 slot = base - 4u;
        u32 remaining = 0x1Au;
        do {
            remaining -= 1u;
            Symbol_release(game, slot);
            slot -= 4u;
        } while (remaining != 0u);
    }
}

// construct_static_symbol_records(this): get_global_reference on the 26 words from this, +0x78 = +0x6C, +0x7C = 0, +0x6C = +0x70 = 0, +0x74 = +0x6C, +0x80 = 0,
// LightMutex_create(this + 0x84), then register_or_release_records(this, 1) (tail call).
GT_FUNCTION(0x08AAD5F0u, construct_static_symbol_records, Void, (Game &game, Ptr<Object_08AACE40> self)) {
    {
        GT_FRAME(0x20u);
        for (u32 k = 0u; k < 26u; ++k) (void)get_global_reference(game, self + 4u * k);
        self->f68.header.rightmost.f0 = address_of(self->f68.header);
        self->f68.header.entry.f0 = 0u;
        self->f68.header.node_colour = 0u;
        self->f68.header.parent.root = 0u;
        self->f68.header.leftmost.leftmost = address_of(self->f68.header);
        self->f68.header.entry.key = 0u;
        (void)LightMutex_create(game, self + 132u);
    }
    register_or_release_records(game, self, 1u);
}

// 0x08AAD860 (a0 = a base address): 0x08AAD7A0(); for 0x800 blocks from base + 0x7FF0 down, 0x08A5B9EC(block + 0xC) and
// 0x08A69D68(block + 8).
GT_FUNCTION(0x08AAD860u, destroy_static_symbol_table, Void, (Game &game, Ptr<Object_08AAD860> base)) {
    GT_FRAME(0x10u);
    reset_cache_entries(game, pointer_cast<Object_08AAD7A0>(base));
    if (base == 0u) return;
    u32 element = base + 0x8000u;
    for (u32 count = 0x800u; count != 0u; ) {
        element -= 0x10u;
        gt_core_holder_destroy(game, element + 0x0Cu);
        count -= 1u;
        Symbol_release(game, element + 8u);
    }
}

// construct_static_symbol_table(this): 2048 records of 16 bytes: +0x0 = 0, Symbol_copy(rec + 8, 0x08CF6FDC), func_08A5D438(rec + 12); then the word
// this + 0x8000 = 0 and reset_cache_entries(this) (tail call).
GT_FUNCTION(0x08AAD9C4u, construct_static_symbol_table, Void, (Game &game, Ptr<Object_08AAD9C4> self)) {
    {
        GT_FRAME(0x20u);
        for (u32 k = 0u; k < 2048u; ++k) {
            self->entries[k].f0 = 0u;
            (void)Symbol_copy(game, self + 16u * k + 8u, &g_empty_symbol);
            (void)func_08A5D438(game, self + 16u * k + 12u);
        }
    }
    put(game, self + 32768u, 0u);
    reset_cache_entries(game, pointer_cast<Object_08AAD7A0>(self));
}

// After a call, v0 = 0x8000; a non-null this walks 0x800 steps down from this + 0x8000 - 0x10: a call at +0xC and one at +8 per step.
GT_FUNCTION(0x08AADA3Cu, func_08AADA3C, Void, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    reset_cache_entries(game, self);
    if (self != 0u) {
        u32 p = self + 0x8000u - 0x10u;
        u32 remaining = 0x800u;
        do {
            gt_core_holder_destroy(game, p + 0xCu);
            remaining -= 1u;
            Symbol_release(game, p + 0x8u);
            p -= 0x10u;
        } while (remaining != 0u);
    }
}

GT_FUNCTION(0x08AADA98u, func_08AADA98, Word, (Game &game, Ptr<Object_08AADA98> self)) {
    GT_FRAME(0x20u);
    u32 p = self;
    u32 n = 0x800u;
    do {
        put(game, p, 0u);
        Symbol_copy(game, p + 8u, &g_empty_symbol);
        --n;
        func_08A5D438(game, p + 0xCu);
        p += 0x10u;
    } while (n != 0u);
    self->f8000 = 0u;
    frame.close();
    return reset_cache_entries(game, pointer_cast<Object_08AAD7A0>(self));
}

// Dispatches the selector (< 67) through the jump table at 0x08C8FEA8 and returns the selected call's result
// (0 for a selector of 67 or more). The entries that build a temporary on the stack destroy it after the handler.
GT_FUNCTION(0x08AADB10u, create_value_by_selector, Word, (Game &game, u32 selector)) {
    GT_FRAME(0x90u);
    if (selector >= 0x43u) return 0u;
    constexpr u32 kState = &g_empty_symbol;
    constexpr u32 kOther = table_08CF6FD0;
    Ptr<Object_08A63714> result = 0u;
    switch (selector) {
    case 0: result = create_word_value_with_initial_value(game, 0u); break;
    case 1: result = get_once_initialized_static_object(game); break;
    case 2: result = construct_class_08cd28e0(game, kState); break;
    case 3: {
        GT_LOCAL(Object_08A75BDC, object, 0x70u);
        make_single_element_vector(game, &object, kState);
        result = construct_class_08cd2908(game, address_of(object));
        destroy_symbol_vector(game, pointer_cast<u32>(&object));
        break;
    }
    case 4: result = create_other_table_value_case_four(game, kOther); break;
    case 5: result = create_other_table_value_case_five(game, kOther); break;
    case 6: result = func_08A652B0(game, 0u); break;
    case 7: {
        GT_LOCAL(Object_08A75BDC, object, 0x64u);
        make_single_element_vector(game, &object, kState);
        result = create_28_byte_object(game, kState, address_of(object));
        destroy_symbol_vector(game, pointer_cast<u32>(&object));
        break;
    }
    case 8: result = func_08A65584(game); break;
    case 9: result = create_float_value(game, 0.0f); break;
    case 10: {
        GT_LOCAL(u32, object, 0x18u);
        func_08A90470(game, &object, &g_empty_holder);
        result = construct_class_08cd2a20(game, kState, address_of(object));
        gt_core_holder_destroy(game, &object);
        break;
    }
    case 11: {
        GT_LOCAL(Object_08A75BDC, object, 0x58u);
        make_single_element_vector(game, &object, kState);
        result = create_28_byte_object_2(game, address_of(object), kState, kState);
        destroy_symbol_vector(game, pointer_cast<u32>(&object));
        break;
    }
    case 12: result = func_08A6598C(game, 0u); break;
    case 13: result = func_08A65A54(game, 0u); break;
    case 14: result = func_08A65B1C(game, 0u); break;
    case 15: result = func_08A65BE4(game, 0u); break;
    case 16: result = func_08A65CAC(game, 0u); break;
    case 17: result = construct_class_08cd2b38(game, kState); break;
    case 18: result = func_08A65D74(game, 0u); break;
    case 19: result = func_08A65E3C(game, 0u); break;
    case 20: {
        GT_LOCAL(u32, object, 0x14u);
        func_08A90470(game, &object, &g_empty_holder);
        result = construct_class_08cd2bb0(game, kState, address_of(object));
        gt_core_holder_destroy(game, &object);
        break;
    }
    case 21: {
        GT_LOCAL(Object_08A75BDC, object, 0x4Cu);
        make_single_element_vector(game, &object, kState);
        result = construct_class_08cd2bd8(game, address_of(object));
        destroy_symbol_vector(game, pointer_cast<u32>(&object));
        break;
    }
    case 22: result = func_08A66060(game); break;
    case 23: result = func_08A66110(game); break;
    case 24: result = func_08A66204(game); break;
    case 25: result = func_08A66300(game, 0u); break;
    case 26: result = func_08A663C0(game); break;
    case 27: result = func_08A66478(game, 3u); break;
    case 28: result = construct_class_08cd2cf0(game, kState); break;
    case 29: {
        const u32 object = frame.at(0x10u);
        String_from_text(game, object, table_selector_value_text, frame.at(3u));
        result = func_08A66548(game, object);
        const u32 characters = word(game, object);
        if (characters - 0xCu != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, characters - 0xCu);
            }
        }
        break;
    }
    case 30: result = func_08A66750(game, 0u); break;
    case 31: result = func_08A66810(game); break;
    case 32: result = func_08A668C8(game, 0u); break;
    case 33: result = func_08A66998(game, kOther); break;
    case 34: result = func_08A66AFC(game, kOther); break;
    case 35: {
        GT_LOCAL(Object_08A75BDC, object, 0x40u);
        make_single_element_vector(game, &object, kState);
        result = construct_class_08cd2e08(game, address_of(object));
        destroy_symbol_vector(game, pointer_cast<u32>(&object));
        break;
    }
    case 36: {
        GT_LOCAL(Object_08A75BDC, object, 0x34u);
        make_single_element_vector(game, &object, kState);
        result = create_24_byte_object(game, address_of(object));
        destroy_symbol_vector(game, pointer_cast<u32>(&object));
        break;
    }
    case 37: {
        GT_LOCAL(Object_08A75BDC, object, 0x28u);
        make_single_element_vector(game, &object, kState);
        result = construct_class_08cd2e58(game, address_of(object));
        destroy_symbol_vector(game, pointer_cast<u32>(&object));
        break;
    }
    case 38: {
        GT_LOCAL(Object_08A75BDC, object, 0x1Cu);
        make_single_element_vector(game, &object, kState);
        result = create_24_byte_object_2(game, address_of(object));
        destroy_symbol_vector(game, pointer_cast<u32>(&object));
        break;
    }
    case 39: {
        const u32 object = frame.at(0xCu);
        String_from_text(game, object, table_selector_value_text, frame.at(2u));
        result = func_08A67270(game, object);
        const u32 characters = word(game, object);
        if (characters - 0xCu != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, characters - 0xCu);
            }
        }
        break;
    }
    case 40: {
        GT_LOCAL(u32, object, 8u);
        func_08A90470(game, &object, &g_empty_holder);
        result = func_08A67480(game, address_of(object));
        gt_core_holder_destroy(game, &object);
        break;
    }
    case 41: {
        GT_LOCAL(u32, object, 4u);
        func_08A90470(game, &object, &g_empty_holder);
        result = func_08A675E4(game, address_of(object));
        gt_core_holder_destroy(game, &object);
        break;
    }
    case 42: result = func_08A67740(game, 0u); break;
    case 43: result = func_08A67810(game, 0u, 0u); break;
    case 44: result = func_08A678E0(game); break;
    case 45: result = func_08A679E4(game, 0u, 0u); break;
    case 46: result = func_08A67ABC(game, 0u); break;
    case 47: result = func_08A67B7C(game); break;
    case 48: result = func_08A67C80(game, kState); break;
    case 49: result = func_08A67DE4(game, 0u, 0u); break;
    case 50: result = func_08A67EBC(game, 0u); break;
    case 51: result = func_08A67F7C(game); break;
    case 52: result = func_08A68070(game); break;
    case 53: result = func_08A68120(game); break;
    case 54: result = func_08A68214(game); break;
    case 55: result = func_08A68310(game, 3u); break;
    case 56: result = func_08A683D0(game); break;
    case 57: result = func_08A68480(game); break;
    case 58: result = func_08A6857C(game, 0u); break;
    case 59: result = func_08A6864C(game, 0u, 0u); break;
    case 60: result = func_08A6872C(game, 0u, 0u); break;
    case 61: result = func_08A687FC(game); break;
    case 62: result = func_08A688F0(game); break;
    case 63: result = func_08A689EC(game, 0u); break;
    case 64: result = func_08A68AB4(game, 0u); break;
    case 65: result = func_08A68B7C(game, 0u); break;
    default: result = func_08A68C3C(game); break;
    }
    return result;
}

GT_FUNCTION(0x08AAE204u, func_08AAE204, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(target), source);
}

GT_FUNCTION(0x08AAE20Cu, func_08AAE20C, Void, (Game &game, Ptr<u32> target, u32 source)) {
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(target), source);
}

GT_FUNCTION(0x08AAE214u, func_08AAE214, Void, (Game &game, Ptr<u32> target, Ptr<u32> source)) {
    gt_core_holder_copy(game, pointer_cast<Object_08A5BA78>(target), pointer_cast<Object_08A5BA78_1>(source));
}

GT_FUNCTION(0x08AAE21Cu, func_08AAE21C, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08AAE224u, quote_member_identifier_if_needed, Void, (Game &game, u32 value, Ptr<Object_08AAE224_1> object)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        quote_identifier_if_needed(game, self, object->member_identifier);
    }
}

GT_FUNCTION(0x08AAE318u, func_08AAE318, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08AAE204(game, target, source);
}

GT_FUNCTION(0x08AAE320u, func_08AAE320, Void, (Game &game, Ptr<u32> target, u32 source)) {
    func_08AAE204(game, target, source);
}

GT_FUNCTION(0x08AAE328u, Class_08CD5618_set_from_value, Word, (Game &game, Ptr<Object_08AAE288> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    func_08AAE320(game, pointer_cast<u32>(self), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08AAE3A0u, func_08AAE3A0, Word, (Game &game, u32 target, u32 source)) {
    return func_08AAE21C(game, target, source);
}

GT_FUNCTION(0x08AAE3A8u, func_08AAE3A8, Void, (Game &game, Ptr<u32> target, Ptr<Object_08A8D308_2> source)) {
    func_08AAE21C(game, target, source);
}

// hObject_make_null_value with other constants:
GT_FUNCTION(0x08AAE3B0u, Class_08CD55E8_make_null_value, Word, (Game &game, Ptr<Object_08AAE250> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08AAE250> self = value;
        func_08AAE204(game, pointer_cast<u32>(self), &g_empty_holder);
        return self;
    }
}

// Formats into object (08A767EC) the name of the entry at +0x14 and two words of the record at +0x10.
GT_FUNCTION(0x08AAE4B4u, Class_08CD55E8_print_entry_description, Word, (Game &game, Ptr<Object_08AAE250> self, Ptr<Object_08A62908_1> object, u32, u32, u32, u32, u32, u32)) {
    const u32 slot = self->slot;
    const Ptr<Object_08AAE4B4_record> record = self->symbol;
    const Ptr<Object_08AAE4B4_at_> at = (slot << 2) + table_type_names;
    const u32 name = at->name;
    const u32 number = record->number;
    return print_indented_format(game, object, text_08CB3980, name, number, record);
}

// remove_child_entry_from_map(self): func_08C2B010(self+0x24) is compared with self+0x28; when they differ, unlink_tree_node_and_rebalance(that, self+0x28)
// answers a record whose +0x14 string is destroyed and whose +0x10 is released by Symbol_release and free_memory(record,
// 0x18, 4), and the counter at self+0x24->+0x14 drops by one.
GT_FUNCTION(0x08AAE5F0u, remove_child_entry_from_map, Void, (Game &game, Ptr<Object_08AAE5F0> self, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B5F174> found = func_08C2B010(game, address_of(self->child_map), key);
    if (found != self + 0x28u) {
        const Ptr<Object_08AAE5F0_record> record = unlink_tree_node_and_rebalance(game, found, self + 0x28u);
        gt_core_holder_destroy(game, record + 0x14u);
        Symbol_release(game, address_of(record->symbol));
        free_memory(game, record);
        self->child_map.end_node.key -= 1u;
    }
}

// 0x08AAE994(self): destructor-shaped. Stores the vtable 0x08CD5618 at +0, runs destroy_element_holders from the three words at
// +0x3C, +0x40, +0x44 into the frame, frees the array those delimit (last - first as a word count times 4, when the
// first is not null), releases the member pair around +0x24, runs destroy_buffer_symbol_owned and frees self (0x48 bytes,
// alignment 4).
GT_FUNCTION(0x08AAE994u, Class_08CD5618_destroy_and_free, Void, (Game &game, Ptr<Object_08AAE288> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD5618;
    destroy_element_holders(game, self->elements.f0, self->elements.count, frame.at(0u));
    const u32 first = self->elements.f0;
    if (first != 0u) free_memory(game, first);
    destroy_class_list_subtree(game, address_of(self->tree), self->tree.subtree);
    destroy_buffer_symbol_owned(game, pointer_cast<Object_08AAE250>(self));
    free_memory(game, self);
}

// 0x08AAEE04 (out, container, other): container-assign body. It returns out on every path (the
// word of the frame's +0x60 slot, which holds out). Word container +0x14 == 7 returns at once. An empty word
// container +0x38 (word +0x38 is the +0x14 of container + 0x24) builds one node from the temporary pair at frame
// +0x34 (func_08AAE20C / func_08AAE214 copy it into the node allocated by allocate_memory and set up by
// Class_08CD2318_construct, vtables 0x08CD5E30 / 0x08CD5E80), hands it to the slot at frame +0x38 through func_08AB6F54 and
// releases both temporaries. Otherwise the old list (container + 0x3C / +0x40, 12-byte elements counted through
// the modular-inverse divide by 12 the asm does) is walked down (tree_increment) into frame +0x50 with a node from
// func_08AB6F54 when it was non-empty, sorted through introsort_records / 0x08C35C80 when it is a single group, then
// every not-yet-flagged element (byte +8 clear) gets one: set_from_source_object + a virtual call (vtable +0x20) on the
// element's object into frame +0x40, or the pair at +0x1C / +0x18 when it is not the same object, plus the
// String_from_text key copy and a node from allocate_memory / Class_08CD2318_construct (vtable 0x08CD5E58) built with
// String_copy and func_08AB6F54; the temporaries are then released (gt_core_holder_destroy / mark_and_append_element / func_08B5C094
// / free_memory / exchange_and_add / String_free_block) and the element is flagged. Null pointers reach the library's
// diagnostic at 0x08A5BB7C with the message addresses 0x08CB39CC / 0x08CB39D8 / 0x08CB39A4. After an element's parent
// is read, the list that is tested and appended to is the one held in the slot at frame +0x3C, in both branches.
GT_FUNCTION(0x08AAEE04u, Class_08CD5618_assign_container_child_list, Word, (Game &game, Ptr<Object_08AAE288> out, Ptr<Object_08AAEE04_1> container, Ptr<Object_089613A8> other)) {
    GT_FRAME(0xA0u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08C356C8> list = address_of(container->list);
    put(game, sp + 0x60u, out);
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(out), &g_empty_holder);
    if (container->f14 == 7u) {
        return word(game, sp + 0x60u);
    }
    if (container->f38 == 0u) {
        const Ptr<u32> temp = sp + 0x34u;
        put(game, sp + 0x30u, container);
        func_08AAE20C(game, temp, sp + 0x30u);
        const Ptr<Object_08AB70A4> node = allocate_memory(game, 0x20u, 4u);
        Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(node));
        node->method_table = methods_08CD5E30;
        func_08AAE214(game, address_of(node->member_holder), temp);
        node->method_table = methods_08CD5E80;
        put8(game, node + 0x10u, 0u);
        node->f14 = 0u;
        put(game, node + 0x1Cu, 0u);
        put(game, node + 0x18u, 0u);
        const Ptr<u32> slot = sp + 0x38u;
        put(game, sp + 0x10u, node);
        func_08AB6F54(game, slot, sp + 0x10u);
        const u32 result = word(game, sp + 0x60u);
        if (result != slot) (void)gt_core_holder_reset(game, result, *slot);
        gt_core_holder_destroy(game, slot);
        gt_core_holder_destroy(game, temp);
        return word(game, sp + 0x60u);
    }

    const u32 list_head = container + 0x28u;
    if (container->list.begin == list->end) {
        Ptr<Object_08AAEE04_next> link = container->link;
        if (link != list_head) {
            const Ptr<u32> temp = sp + 0x50u;
            const Ptr<Object_08C356C8_2> word_slot = sp + 0x4Cu;
            for (;;) {
                const Ptr<Object_08AAEE04_table> table = link->table;
                word_slot->f0 = table->f4;
                func_08AAE214(game, temp, address_of(link->f14));
                Ptr<Object_08C35198_1> node = list->end;
                const bool full = node == list->capacity;
                put8(game, sp + 0x54u, 0u);  // the flag of the element being appended: C356C8 reads it too
                if (full) {
                    insert_record_at(game, list, pointer_cast<Object_08C356C8_1>(container->list.end), word_slot);
                } else {
                    if (node != 0u) {
                        node->f0 = word_slot->f0;
                        func_08AAE214(game, address_of(node->f4), temp);
                        put8(game, node + 8u, u8_at(game, sp + 0x54u));
                        node = list->end;
                    }
                    list->end = node + 0xCu;
                }
                gt_core_holder_destroy(game, temp);
                const Ptr<Object_08AAEE04_next> next = tree_increment(game, pointer_cast<Object_08B5F100>(link));
                if (list_head == next) break;
                link = next;
            }
        }
        const Ptr<Object_08C35A60> begin = pointer_cast<Object_08C35A60>(container->list.begin);
        const Ptr<Object_08C356C8_1> end = pointer_cast<Object_08C356C8_1>(container->list.end);
        if (begin != end) {
            const u32 span = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
            const u32 count = span * 0xAAAAAAABu;
            u32 depth = 0u;
            if (count != 1u) {
                u32 remaining = count;
                do {
                    remaining >>= 1;
                    ++depth;
                } while (remaining != 1u);
                depth <<= 1;
            }
            introsort_records(game, pointer_cast<Object_08C35F34>(begin), end, depth);
            insertion_sort_records(game, begin, end);
        }
    }

    const Ptr<u32> list_temp = sp + 0x2Cu;
    const Ptr<u32> slot = sp + 0x3Cu;
    const Ptr<u32> pair_temp = sp + 0x48u;
    const Ptr<u32> first_temp = sp + 0x40u;
    put(game, sp + 0x28u, container);
    func_08AAE20C(game, list_temp, sp + 0x28u);
    Ptr<Object_08AB70A4> node = allocate_memory(game, 0x20u, 4u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(node));
    node->method_table = methods_08CD5E30;
    func_08AAE214(game, address_of(node->member_holder), list_temp);
    node->method_table = methods_08CD5E80;
    put8(game, node + 0x10u, 0u);
    node->f14 = 0u;
    put(game, node + 0x1Cu, 0u);
    put(game, node + 0x18u, 0u);
    put(game, sp + 0xCu, node);
    func_08AB6F54(game, slot, sp + 0xCu);
    gt_core_holder_destroy(game, list_temp);

    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const Ptr<Object_08C35A60> begin = pointer_cast<Object_08C35A60>(container->list.begin);
        const u32 span = static_cast<u32>(static_cast<s32>(list->end - begin) >> 2);
        const u32 count = span * 0xAAAAAAABu;
        if (!(index < count)) break;
        const Ptr<Object_08AAEE04_element> element = begin + offset;
        if (element->f8 == 0u) {
            element->f8 = 1u;
            u32 target = word(game, container->list.begin + offset + 4u);
            if (target == 0u) (void)gt_core_null_object_check(game);
            set_from_source_object(game, sp + 0x24u, target);
            target = word(game, sp + 0x24u);
            gt_core_holder_destroy(game, sp + 0x24u);
            if (target == container) {
                u32 object = word(game, container->list.begin + offset + 4u);
                if (object == 0u) (void)gt_core_null_object_check(game);
                call_slot(game, object, 0x20u, {first_temp, object, other});
                if (*first_temp != 0u) {
                    const Ptr<Object_0881B068> held = *slot;
                    if (held == 0u) (void)gt_core_null_object_check(game);
                    mark_and_append_element(game, held, first_temp);
                }
            } else {
                const Ptr<Object_0881B068> held_list = *slot;
                if (held_list == 0u) (void)gt_core_null_object_check(game);
                if (held_list->interface_objects[1u].begin != held_list->interface_objects[1u].end) {
                    const u32 made = allocate_memory(game, 0xCu, 4u);
                    if (made + 8u != 0u) (void)func_08AB6F6C(game, made + 8u, slot);
                    ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08AAEE04_made>(made)), other);
                }
                Ptr<Object_0881B068> object = word(game, container->list.begin + offset + 4u);
                if (object == 0u) (void)gt_core_null_object_check(game);
                set_from_source_object(game, first_temp, pointer_cast<Object_08AAE358_1>(object));
                object = *first_temp;
                if (object == 0u) (void)gt_core_null_object_check(game);
                call_slot(game, object, 0x20u, {sp + 0x44u, object, other});
                if (word(game, sp + 0x44u) != 0u) {
                    const u32 made = allocate_memory(game, 0xCu, 4u);
                    if (made + 8u != 0u) (void)func_08AB6F6C(game, made + 8u, sp + 0x44u);
                    ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_08AAEE04_made_v2>(made)), other);
                }
                if (other->next != other) {
                    const Ptr<Object_08AAEE04_entry> entry = pointer_cast<Object_08AAEE04_entry>(other->prev);
                    if (entry->slot == *slot) {
                        func_08B5C094(game, pointer_cast<Object_08B5C094>(entry));
                        gt_core_holder_destroy(game, address_of(entry->slot));
                        free_memory(game, entry);
                    } else {
                        put(game, sp + 0x18u, container);
                        func_08AAE20C(game, sp + 0x1Cu, sp + 0x18u);
                        const Ptr<Object_08AB70A4> copy = allocate_memory(game, 0x20u, 4u);
                        Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(copy));
                        copy->method_table = methods_08CD5E30;
                        func_08AAE214(game, address_of(copy->member_holder), sp + 0x1Cu);
                        copy->method_table = methods_08CD5E80;
                        put8(game, copy + 0x10u, 0u);
                        copy->f14 = 0u;
                        put(game, copy + 0x1Cu, 0u);
                        put(game, copy + 0x18u, 0u);
                        put(game, sp + 0x8u, copy);
                        func_08AB6F54(game, sp + 0x20u, sp + 0x8u);
                        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), word(game, sp + 0x20u));
                        gt_core_holder_destroy(game, sp + 0x20u);
                        gt_core_holder_destroy(game, sp + 0x1Cu);
                    }
                }
                const Ptr<Object_08AAEE04_key> key = container->list.begin + offset;
                String_from_text(game, sp + 0x14u, key->text, sp + 1u);
                const Ptr<u32> key_next = address_of(key->next);
                const Ptr<Object_08AB6F7C_1> made = allocate_memory(game, 0x18u, 4u);
                Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(made));
                made->method_table = methods_08CD5E30;
                func_08AAE214(game, address_of(made->member_holder), key_next);
                made->method_table = methods_08CD5E58;
                put8(game, made + 0x10u, 0u);
                String_copy(game, made + 0x14u, sp + 0x14u);
                put(game, sp + 0x4u, made);
                func_08AB6F54(game, pair_temp, sp + 0x4u);
                const u32 owner = word(game, sp + 0x14u);
                if (owner - 0xCu != &g_empty_string_sentinel) {
                    if (!(static_cast<s32>(exchange_and_add(game, owner - 4u, 0xFFFFFFFFu)) > 0)) {
                        String_free_block(game, owner - 0xCu);
                    }
                }
                const Ptr<Object_0881B068> held = *slot;
                if (held == 0u) (void)gt_core_null_object_check(game);
                mark_and_append_element(game, held, pair_temp);
                gt_core_holder_destroy(game, pair_temp);
                gt_core_holder_destroy(game, sp + 0x44u);
            }
            gt_core_holder_destroy(game, first_temp);
        }
        ++index;
        offset += 0xCu;
    }

    const Ptr<Object_0881B068> last_held = *slot;
    if (last_held == 0u) (void)gt_core_null_object_check(game);
    if (last_held->interface_objects[1u].begin != last_held->interface_objects[1u].end) {
        const u32 result = word(game, sp + 0x60u);
        if (result != slot) (void)gt_core_holder_reset(game, result, *slot);
    }
    gt_core_holder_destroy(game, slot);
    return word(game, sp + 0x60u);
}

GT_FUNCTION(0x08AAF4B0u, hVoid_the_class, Word, (Game &game)) {
    return g_void_class_handle;
}

GT_FUNCTION(0x08AAF4BCu, hVoid_holder_class, Word, (Game &game)) {
    return hVoid_the_class(game);
}

GT_FUNCTION(0x08AAF4C4u, hVoid_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_void_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AAF4E8u, hVoid_forget_class, Word, (Game &game)) {
    g_void_class_handle = 0u;
    return ((data_h_void_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AAF4F4u, func_08AAF4F4, Void, (Game &)) {
}

GT_FUNCTION(0x08AAF4FCu, func_08AAF4FC, Void, (Game &)) {
}

GT_FUNCTION(0x08AAF504u, func_08AAF504, Void, (Game &)) {
}

GT_FUNCTION(0x08AAF50Cu, hVoid_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_void, text_08CB39F0, 0x1Cu, 0x08AAF4C4u, 0x08AAFB68u, 0x08AAF4E8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AAF568u, func_08AAF568, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AAF570u, func_08AAF570, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AAF578u, func_08AAF578, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AAF580u, func_08AAF580, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AAF634u, hVoid_holder_from, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hVoid_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08AAF674u, hVoid_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hVoid_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08AAF838u, hVoid_construct, Void, (Game &game, Ptr<hVoid> self, Ptr<u32> source, u32 value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hVoid;
    String_copy(game, self + 0x14u, source);
    self->line = value;
}

// New objects (x, y) handed to a wrapper: assign_new_void_object (28 bytes, hVoid_construct, Holder_copy),
// build_symbol_value_pair (24, Class_08CD3A58_construct_2, func_08A802B4), build_defined_value_pair (24, Class_08CD3A18_construct_2, func_08A7263C),
// build_named_method_value (24, Class_08CD3AA0_construct, func_08A86CF8), make_element_variable (32, hElementVariable_construct, func_08A5D190),
// build_named_value_wrapper (24, Class_08CD40C8_construct_2, func_08A5D40C).
GT_FUNCTION(0x08AAF890u, assign_new_void_object, Void, (Game &game, Ptr<u32> self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<hVoid> object = allocate_memory(game, 28u, 4u);
    (void)hVoid_construct(game, object, x, y);
    put(game, frame.at(0u), object);
    Holder_copy(game, self, frame.at(0u));
}

// 0x08AAF900 (a0 = self, source, value): allocate 0x1C, constructor 0x08AAF838, consumer 0x08A76AB4.
GT_FUNCTION(0x08AAF900u, assign_new_void_object_2, Word, (Game &game, Ptr<u32> self, u32 source, u32 value)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<hVoid> block = allocate_memory(game, 0x1Cu, 4u);
    hVoid_construct(game, block, source, value);
    put(game, sp, block);
    return Holder_copy(game, self, sp);
}

// 0x08AAF970 (a0 = object, a1 = member source, a2 = member value): base 0x08A76ACC, vtable at +0, 0x08B88F44(+0x14, a1),
// then +0x18 = a2. v0 stays the 0x08B88F44 answer (the asm never rewrites it).
GT_FUNCTION(0x08AAF970u, hVoid_construct_2, Word, (Game &game, Ptr<hVoid> self, Ptr<u32> other, u32 value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hVoid;
    const u32 result = String_copy(game, self + 0x14u, other);
    self->line = value;
    return result;
}

GT_FUNCTION(0x08AAFB74u, hUShort_the_class, Word, (Game &game)) {
    return g_ushort_class_handle;
}

GT_FUNCTION(0x08AAFB80u, hUShort_holder_class, Word, (Game &game)) {
    return hUShort_the_class(game);
}

GT_FUNCTION(0x08AAFB88u, hUShort_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_ushort_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AAFBACu, hUShort_forget_class, Word, (Game &game)) {
    g_ushort_class_handle = 0u;
    return ((data_h_u_short_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AAFBF8u, hUShort_construct, Void, (Game &game, Ptr<hUShort> object, u32 value_word)) {
    GT_FRAME(0x10u);
    {
        u32 value = value_word & 0xFFFFu;
        const Ptr<hUShort> self = object;
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        if (2u == 2u) self->f14 = static_cast<u16>(value);
        else put8(game, self + 0x14u, static_cast<u8>(value));
        self->method_table = pointer_cast<Object_08AAFBB8_0>(methods_of_hUShort);
    }
}

GT_FUNCTION(0x08AAFD04u, func_08AAFD04, Void, (Game &game, Ptr<Object_08AAFD04> self, u32 value)) {
    self->f14 = static_cast<u16>(value);
}

GT_FUNCTION(0x08AAFD0Cu, hUShort_value, Void, (Game &)) {
}

// func_08C4F07C with other constants:
GT_FUNCTION(0x08AAFD14u, func_08AAFD14, Word, (Game &game, Ptr<Object_08AAFD14> self)) {
    return self->f14;
}

// Whether the halfword at +0x14 is set.
GT_FUNCTION(0x08AAFD1Cu, hUShort_to_bool, Word, (Game &game, Ptr<hUShort> self)) {
    return self->f14 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AAFD38u, hUShort_to_int32, Word, (Game &game, Ptr<hUShort> self)) {
    return self->f14;
}

// The halfword at +0x14 as a 64-bit value.
GT_FUNCTION(0x08AAFD40u, hUShort_to_int64, DoubleWord, (Game &game, Ptr<hUShort> self)) {
    return pair(self->f14, 0x0u);
}

GT_FUNCTION(0x08AAFD4Cu, hUShort_to_uint8, Word, (Game &game, Ptr<hUShort> self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08AAFD54u, hUShort_to_uint16, Word, (Game &game, Ptr<hUShort> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AAFD5Cu, hUShort_to_uint32, Word, (Game &game, Ptr<hUShort> self)) {
    return self->f14;
}

// hUShort_to_int64 with other constants:
GT_FUNCTION(0x08AAFD64u, hUShort_to_uint64, DoubleWord, (Game &game, Ptr<hUShort> self)) {
    return pair(self->f14, 0x0u);
}

// Integer field converted to float.
GT_FUNCTION(0x08AAFD70u, hUShort_to_float, Float, (Game &game, Ptr<hUShort> self)) {
    const s32 value = self->f14;
    return static_cast<float>(value);
}

GT_FUNCTION(0x08AAFDC4u, hUShort_byte_address, Word, (Game &game, Ptr<hUShort> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 20u + index : 0u;
    return value;
}

GT_FUNCTION(0x08AAFED0u, hUShort_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_ushort, text_08CB3A80, 0x18u, 0x08AAFB88u, 0x08AB11CCu, 0x08AAFBACu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AAFF2Cu, func_08AAFF2C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AAFF34u, func_08AAFF34, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AAFF3Cu, func_08AAFF3C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AAFF44u, func_08AAFF44, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AAFF4Cu, hUShort_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AAFF4C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hUShort_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08AAFFB8u, convert_to_ushort_holder, Word, (Game &game, Ptr<u32> out, Ptr<Object_08AA2508_1> source)) {
    const Ptr<Object_08AA2508_object> object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hUShort_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    convert_object_to_ushort_holder(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

} // namespace gt::game
