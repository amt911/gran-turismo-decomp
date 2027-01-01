// Structured rewrites of functions from 08A4E084 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With a positive count: walks the entries from `first` through 0x08A4DF6C, putting each next entry into object->+0x20's
// +0x70, summing the sizes, making a 6-byte reference with 0x08A4F5C0 and handing it to 0x08A4F3CC (nonzero returns -1
// at once); clears the +0x70 at the end. Returns the size sum, or -1 on failure.
GT_FUNCTION(0x08A4E084u, Class_08CD1EF8_layout_plain_text, Word, (Game &game, Ptr<Object_08A4DE78> self, u32 first, s32 count)) {
    GT_FRAME(0x50u);
    if (count <= 0) {
        return 0u;
    }
    const u32 cursor = frame.at(0u);
    put(game, cursor, first);
    u32 current = read_code_point_with_length(game, cursor, cursor + 4u);
    u32 total = word(game, cursor + 4u);
    while (current != 0u) {
        const u32 next = read_code_point_with_length(game, cursor, cursor + 8u);
        const Ptr<Object_08A4CDD8> target = self->layout_target;
        const u32 size = word(game, cursor + 8u);
        target->next_index = next;
        total += size;
        const Ptr<Object_08A4CDD8> owner = self->layout_target;
        const u64 made = convert_character_code(game, current);
        const u32 low = static_cast<u32>(made);
        put16(game, cursor + 0x24u, static_cast<u32>(made >> 32));
        const u32 flag = self->f24;
        const u32 high = u16_at(game, cursor + 0x24u);
        put(game, cursor + 0xCu, low);
        put16(game, cursor + 0x10u, high);
        put(game, cursor + 0x20u, low);
        const u32 stop = layout_character_or_ellipsis(game, pointer_cast<Object_08A4F3CC>(owner), cursor + 0xCu, flag);
        if (stop != 0u) {
            return 0xFFFFFFFFu;
        }
        put(game, cursor + 4u, word(game, cursor + 8u));
        current = next;
    }
    self->layout_target->next_index = 0u;
    return total;
}

// Registers a handler (a1) with 0x08B0C5C0(a1, 0, a2, 0) and answers 0; a null a1 is ignored and answers 0x80460008.
GT_FUNCTION(0x08A50250u, seek_open_file, Word, (Game &game, u32, u32 handler, u32 extra)) {
    GT_FRAME(0x10u);
    if (handler == 0u) return 0x80460008u;
    seek_file(game, handler, 0u, extra, 0u);
    return 0u;
}

// a0 = object, a1 = a reference whose halfword at +4 picks the target: 0 the list at +0x10 (else +8), otherwise the one at +0xC,
// or, when that is null, the list at +8 with a new reference made by 0x08A4F5C0.
GT_FUNCTION(0x08A50288u, lookup_character_table_record, Word, (Game &game, Ptr<Object_08A50288> object, Ptr<Object_08A4EE1C_1> reference)) {
    GT_FRAME(0x30u);
    if (reference->f4 == 0u) {
        Ptr<Object_08A4F73C> target = object->current_font;
        if (target == 0u) target = object->default_font;
        return func_08A4F73C(game, target, reference);
    }
    const Ptr<Object_08A50F48> child = object->child;
    if (child != 0u) {
        return func_08A50F48(game, child);
    }
    const Ptr<Object_08A4F73C> list = object->default_font;
    const u64 made = convert_character_code(game, 0x20u);
    const u32 low = static_cast<u32>(made);
    put16(game, frame.at(0x14u), static_cast<u32>(made >> 32));
    const u32 high = u16_at(game, frame.at(0x14u));
    put(game, frame.at(0u), low);
    put16(game, frame.at(4u), high);
    put(game, frame.at(0x10u), low);
    return func_08A4F73C(game, list, frame.at(0u));
}

// a0 = object, a1 = a reference whose halfword at +4 picks the target: 0 the list at +0x10 (else +8), otherwise the one at +0xC,
// or, when that is null, the list at +8 with a new reference made by 0x08A4F5C0.
GT_FUNCTION(0x08A50328u, find_glyph_record, Word, (Game &game, Ptr<Object_08A50288> object, Ptr<Object_08A4F750_1> reference)) {
    GT_FRAME(0x30u);
    if (reference->f4 == 0u) {
        Ptr<Object_08A4F73C> target = object->current_font;
        if (target == 0u) target = object->default_font;
        return get_indexed_table_element_address(game, target, reference);
    }
    const Ptr<Object_08A50F48> child = object->child;
    if (child != 0u) {
        return find_or_insert_record(game, child, pointer_cast<Object_08A510B4_1>(reference));
    }
    const Ptr<Object_08A4F73C> list = object->default_font;
    const u64 made = convert_character_code(game, 0x20u);
    const u32 low = static_cast<u32>(made);
    put16(game, frame.at(0x14u), static_cast<u32>(made >> 32));
    const u32 high = u16_at(game, frame.at(0x14u));
    put(game, frame.at(0u), low);
    put16(game, frame.at(4u), high);
    put(game, frame.at(0x10u), low);
    return get_indexed_table_element_address(game, list, frame.at(0u));
}

// The map at a0+0x14: with a name (a1) erases the first node whose value has that name; with a null name destroys every value
// and empties the map.
GT_FUNCTION(0x08A508E0u, erase_by_name, Void, (Game &game, Ptr<Object_08A508E0> owner, Ptr<u8> name)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08C1CC2C> map = address_of(owner->map);
    const Ptr<Object_08B5F174> header = address_of(map->tree_header);
    const u32 size = map->tree_header.entry.f0;
    if (size == 0u) return;
    if (name != 0u) {
        for (Ptr<Object_08B5F174> node = map->tree_header.leftmost.leftmost; node != header; node = func_08B5F16C(game, node)) {
            const Ptr<Object_08A4FC60> value = node->entry.f0;
            if (gt_libc_strcmp(game, value->name, name) != 0u) continue;
            if (value != 0u) {
                destroy_string_reference_holder(game, value);
                operator_delete(game, value);
            }
            put(game, frame.at(0u), node);
            const u32 unlinked = unlink_tree_node_and_rebalance(game, node, header);
            gt_libc_free(game, unlinked);
            const u32 remaining = map->tree_header.entry.f0 - 1u;
            map->tree_header.entry.f0 = remaining;
            return;
        }
        return;
    }
    for (Ptr<Object_08B5F174> node = map->tree_header.leftmost.leftmost; node != header; node = func_08B5F16C(game, node)) {
        const Ptr<Object_08A4FC60> value = node->entry.f0;
        if (value != 0u) {
            destroy_string_reference_holder(game, value);
            operator_delete(game, value);
        }
    }
    free_subtree(game, map, pointer_cast<Object_08C1CC2C_1>(map->tree_header.parent.root));
    map->tree_header.rightmost.f0 = header;
    map->tree_header.leftmost.leftmost = header;
    map->tree_header.parent.root = 0u;
    map->tree_header.entry.f0 = 0u;
    // An empty map on the stack, exchanged with this one and then destroyed.
    put(game, frame.at(0x10u), frame.at(4u));
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), frame.at(4u));
    swap_trees(game, map, frame.at(0u));
    free_subtree(game, frame.at(0u), word(game, frame.at(8u)));
}

// (self): builds a record on the stack, runs the self's method at vtable+0x108 on it, releases the text record it holds,
// installs a new object at self+0x38 and registers two callbacks on self.
GT_FUNCTION(0x08A55774u, stString_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 record = frame.at(4u);
    const Ptr<Object_0880FA20_table> vtable = self->method_table;
    const u32 method = vtable->registration_method;
    String_from_text(game, record, text_08CAF654, frame.at(1u));
    call_pointer(game, method, {self, record});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
    const Ptr<Object_08808D54> fresh = stType_the_class(game);
    if (fresh != 0u) gt_core_object_retain_weak(game, fresh);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, fresh);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A555F0u);
    return register_value_member_with_pair(game, self, table_member_registrations, 0x08A55398u);
}

} // namespace gt::game
