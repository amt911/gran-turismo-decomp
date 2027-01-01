// Structured rewrites of functions from 08AA48E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = the object, a1 = a mode word, a2 = a holder whose word +0 is a source; only mode 1 runs the body, which
// copies the source's text into the object; v0 = 1 or the last call's.
GT_FUNCTION(0x08AA48E0u, adhoc_init_2A0468_IsAbsolute, Void, (Game &game, u32 self, u32 mode, Ptr<Object_08AA48E0_2> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (mode != 1u) return;
    const u32 source = holder->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {address_of(local_4), source});
    const u32 value = is_absolute_path(game, &local_4);
    adhoc_new_bool_object(game, address_of(local_8), value);
    if (self != address_of(local_8)) gt_core_holder_reset(game, self, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    const u32 representation = text - 0xCu;
    if (representation == &g_empty_string_sentinel) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) String_free_block(game, representation);
}

// a0 = the object: 0x08AA45F8 fills a stack text slot, 0x08A6D2D4 makes a second slot, the object takes it when
// different, the second slot is destroyed and the first slot's text released.
GT_FUNCTION(0x08AA49B8u, adhoc_init_2A0468_GetCurrentDir, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, text_slot, 4u);
    GT_LOCAL(u32, second_slot, 8u);
    construct_fixed_string(game, address_of(text_slot));
    StringObject_make(game, &second_slot, &text_slot);
    if (self != address_of(second_slot)) gt_core_holder_reset(game, self, second_slot);
    gt_core_holder_destroy(game, &second_slot);
    const u32 text = text_slot;
    const u32 representation = text - 0xCu;
    if (representation == &g_empty_string_sentinel) return;
    const s32 remaining = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) String_free_block(game, representation);
}

// a0 = a destination, a1 = a word: stores its four bytes little-endian on the stack and calls 0x08AA5D2C(dest, stack, 4).
GT_FUNCTION(0x08AA5DE4u, write_uint32, Void, (Game &game, Ptr<Object_08AA5D2C> destination, u32 value)) {
    GT_FRAME(0x20u);
    for (u32 index = 0u; index != 4u; ++index) put8(game, frame.at(0u) + index, value >> (index * 8u));
    write_bytes_via_held_object(game, destination, frame.at(0u), 4u);
}

// a0 = a value to return, a1 = an object, a2 = an index: calls 0x08B88F44(a0, object->field_38[index], index*4) and
// returns a0.
GT_FUNCTION(0x08AA95E8u, get_string_at_index, Void, (Game &game, u32 result, Ptr<Object_08AA95E8_1> object, u32 index)) {
    GT_FRAME(0x10u);
    String_copy(game, result, object->strings + index * 4u);
}

// a0 = the object: destructor; installs the vtable at 0x08CD5358, frees the array at +0x38, destroys the two
// containers at +0x20 and +8 and the holder at +4.
GT_FUNCTION(0x08AA96B4u, Class_08CD5358_destroy, Word, (Game &game, Ptr<Object_08AA961C> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD5358;
    release_string_range_2(game, self->f20.string_tree.entry.key, self->f20.string_tree.entry.f8);
    const Ptr<u32> block = self->f20.string_tree.entry.key;
    if (block != 0u) free_memory(game, block);
    erase_subtree_3(game, address_of(self->f20), self->f20.string_tree.parent.root);
    destroy_string_tree_via_erase_str(game, self + 0x8u, word(game, self + 0x10u));
    return gt_core_holder_destroy(game, address_of(self->source_holder));
}

// a0 = the object, a1 = an output holder: looks up the handler for the key from 0x08AA8F38(a0); with one, calls
// handler->vtable[3](handler, a0, out); without, moves an empty string (0x08A76AA0) into out.
GT_FUNCTION(0x08AA9B68u, invoke_handler_by_name, Void, (Game &game, Ptr<Object_08AA8F38> self, Ptr<Object_08AA9B68_1> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 key = read_table_entry(game, self);
    const u32 handler = find_named_entry_value(game, self, key);
    if (handler != 0u) {
        call_virtual(game, handler, 0xCu, {handler, self, out});
        return;
    }
    Holder_make_empty(game, address_of(local_0));
    if (out != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), local_0);
    gt_core_holder_destroy(game, &local_0);
}

// a0 = the object: formats 0x08CB3198 into a stack buffer, passes the buffer and its strlen to 0x08BEED1C and
// returns a0.
GT_FUNCTION(0x08AAB940u, append_long, Void, (Game &game, u32 self, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    gt_libc_sprintf(game, address_of(local_0), text_08CB3198);
    const u32 length = gt_libc_strlen(game, address_of(local_0));
    String_append_text(game, self, &local_0, length);
}

// a0 = a value to return, a1 = an object with a type index at +0x14: calls 0x08B85EB8(a0, table[type], scratch)
// with the table at 0x08CDFA60 and returns a0.
GT_FUNCTION(0x08AAE2D4u, get_type_name, Void, (Game &game, u32 result, Ptr<Object_08AAE2D4_1> object)) {
    GT_FRAME(0x20u);
    const u32 name = table_type_names[object->type];
    String_from_text(game, result, name, frame.at(0u));
}

// a0 = the object, a1 = a value: object->vtable[8](out, object, list) fills a circular list at frame+4; each
// node's entry (+8, non-null) gets entry->vtable[6](entry, value), then out's object too; then out and the list
// are released.
GT_FUNCTION(0x08AAE3E0u, Class_08CD5618_apply_to_collected_entries, Void, (Game &game, Ptr<Object_08AAE288> object, u32 value)) {
    GT_FRAME(0x30u);
    const u32 list = frame.at(0x4u);
    GT_LOCAL(u32, out, 0u);
    put(game, frame.at(0x4u), list);
    put(game, frame.at(0x8u), list);
    call_virtual(game, object, 0x20u, {address_of(out), object, list});
    for (Ptr<Object_08AAE3E0_node> node = word(game, list); node != list; node = node->next) {
        const u32 entry = node->entry;
        if (entry == 0u) gt_core_null_object_check(game);
        call_virtual(game, entry, 0x18u, {entry, value});
    }
    const u32 extra = out;
    if (extra != 0u) call_virtual(game, extra, 0x18u, {extra, value});
    gt_core_holder_destroy(game, &out);
    destroy_list_nodes_2(game, list);
}

} // namespace gt::game
