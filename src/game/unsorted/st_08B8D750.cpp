// Structured rewrites of functions from 08B8D750 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Searches the string held at `holder` from `position` for the set [set, set + count) through 0x08B8D5D8; returns the offset found,
// or -1 when the range starts past the end or nothing matched a non-empty set.
GT_FUNCTION(0x08B8D750u, find_substring_2, Word, (Game &game, Ptr<Object_08B8D750> holder, u32 set, u32 position, u32 count)) {
    GT_FRAME(0x10u);
    const u32 data = holder->f0;
    const u32 length = word(game, data - 0xCu);
    const u32 end = data + length;
    if (length < position + count) {
        return 0xFFFFFFFFu;
    }
    const u32 found = search_subsequence(game, data + position, end, set, count + set, 0x08B8D5C4u);
    u32 offset = found - data;
    if (found == end && count != 0u) offset = 0xFFFFFFFFu;
    return offset;
}

// Releases a {value, object} slot: the object's first virtual takes the value and both words are cleared, then 0x08B64654 gets the
// slot. A null slot does nothing.
GT_FUNCTION(0x08B8DA64u, Class_08CBEBD8_release_and_delete_slot, Void, (Game &game, Ptr<u32>, Ptr<Object_08B8DA64_1> slot)) {
    {
        GT_FRAME(0x10u);
        if (slot == 0u) return;
        const u32 object = slot->object_id;
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, slot->f0});
            slot->object_id = 0u;
            slot->f0 = 0u;
        }
    }
    operator_delete(game, slot);
}

// Forwards to the virtual function at +0x30 of the object.
GT_FUNCTION(0x08B8E500u, func_08B8E500, Word, (Game &game, Ptr<Object_08B8E500> object)) {
    const Ptr<Object_08B8E500_vtable> vtable = object->method_table;
    low_word_before(game, vtable);
    return call_address(game, vtable->method_address, {object}).v0;
}

// Calls the virtual function at +0x18 of the object in the second argument, if any, with the object first.
GT_FUNCTION(0x08B8E65Cu, Class_08CBF598_call_virtual_if_present, Void, (Game &game, Ptr<u32>, Ptr<Object_08B8E65C_1> object)) {
    if (object == 0u) return;
    const Ptr<Object_08B8E65C_vtable> vtable = object->method_table;
    call_address(game, vtable->method_address, {object, object});
}

// Releases the two shared-pointer control blocks of the object, the one at +0xC and then the one at +4.
GT_FUNCTION(0x08B8ED98u, release_shared_blocks_2, Void, (Game &game, Ptr<Object_08B8ED98> self)) {
    u32 block;
    {
        GT_FRAME(0x10u);
        release_block(game, self->block_handle);
        block = self->block;
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_08B8ED98_vtable> vtable = Ptr<Object_08B8ED98_block>(block)->f0;
    call_address(game, vtable->method_address, {block});
}

// Fills *out with a shared pointer {object, control block} to a new 0x48-byte object built from a2, a3 and t0; {0, 0} when
// 0x08B8F080 rejects a2. Returns out.
GT_FUNCTION(0x08B8F2B4u, Class_08CBF440_create_shared_held_object, Word, (Game &game, Ptr<Object_08B8EBC4> out, u32, u32 source, Ptr<Object_0889C2C0_2> second, Ptr<Object_0889C2C0_2> third)) {
    GT_FRAME(0x30u);
    if (cast_to_static_type(game, source) == 0u) {
        out->method_table = 0u;
        out->f4 = 0u;
        return out;
    }
    const Ptr<Object_0889DB2C> object = static_cast<u32>(operator_new(game, 0x48u));
    construct_shared_item_holder(game, object, source, second, third, 0u, 0u);
    put(game, frame.at(8u), object);
    const Ptr<Object_08B8EB80> block = static_cast<u32>(operator_new(game, 0x10u));
    block->f4 = 1u;
    block->method_table = methods_08CBF458;
    block->f8 = 1u;
    block->child = object;
    put(game, frame.at(0xCu), block);
    ignore_variadic_arguments(game, frame.at(0xCu), object, object, 1u);

    // A copy of the pointer, with its own reference, for 0x0889E258.
    const Ptr<Object_0889DD64> held = word(game, frame.at(8u));
    const u32 held_block = word(game, frame.at(0xCu));
    put(game, frame.at(0u), held);
    put(game, frame.at(4u), held_block);
    retain_block(game, held_block);
    prepare_or_defer_held_objects(game, held, frame.at(0u));
    release_block(game, word(game, frame.at(4u)));

    const u32 result_block = word(game, frame.at(0xCu));
    const u32 result_object = word(game, frame.at(8u));
    out->f4 = result_block;
    out->method_table = result_object;
    if (result_block != 0u) {
        count_up(game, result_block + 4u);
        release_block(game, word(game, frame.at(0xCu)));
    }
    return out;
}

// Runs 0x08B8FE44 on the two words of the object with a stack buffer, then frees what the first word points to, if anything.
GT_FUNCTION(0x08B8FF64u, destroy_shared_entry_vector, Void, (Game &game, Ptr<Object_08B8FF64> self)) {
    GT_FRAME(0x20u);
    destroy_shared_entry_range_2(game, self->begin, self->end, frame.at(0u));
    const Ptr<Object_088E884C_1> block = self->begin;
    if (block != 0u) gt_libc_free(game, block);
}

// Builds the two static type descriptors on first use and passes the object, its type id (virtual +8) and the descriptor to
// 0x08B93430. Returns 0 for a null object.
GT_FUNCTION(0x08B93734u, cast_to_static_type_2, Word, (Game &game, u32 self)) {
    u32 type;
    {
        GT_FRAME(0x20u);
        if (self == 0u) {
            return 0u;
        }
        type = call_virtual(game, self, 8u, {self}).v0;
        if (g_static_node_family_is_ready_b == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_node_family_is_ready_b)) != 0u) {
            if (s8_at(game, &g_static_type_info_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_static_type_info_is_ready))) != 0u) {
                g_08D752B0 = data_static_type_info_table;
                g_08D752AC = data_shared_type_name;
                g_static_type_info_record->f0 = 0u;
                cxa_guard_release(game, &g_static_type_info_is_ready);
            }
            g_08D752C4 = &g_static_type_info_record;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_node_family_is_ready_b));
        }
        if (g_static_node_family_is_ready_a == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_static_node_family_is_ready_a)) != 0u) {
            g_static_type_info_table = data_static_type_info_table;
            g_static_type_object = &g_08D752C4;
            g_08D752B8 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_static_node_family_is_ready_a));
        }
    }
    return find_offset_in_tree(game, self, type, &g_08D752B8, 0u);
}

// Finds the byte `value` in the string held at `holder` from `position` on (0x08B79998); returns its offset, or -1.
GT_FUNCTION(0x08B93BCCu, find_byte_in_string, Word, (Game &game, Ptr<Object_08B93BCC> holder, u32 value, u32 position)) {
    GT_FRAME(0x10u);
    const u32 data = holder->string_data;
    const u32 length = word(game, data - 0xCu);
    u32 offset = 0xFFFFFFFFu;
    if (position < length) {
        const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
        const u32 found = find_byte_in_memory(game, data + position, byte, length - position);
        if (found != 0u) offset = found - data;
    }
    return offset;
}

// Inserts a new 0x18-byte tree node with the key {word, byte} under `parent`, rebalances (0x08B5F2B8) and counts it; returns the
// node. It goes to the left when forced, when the parent is the header, or when its key is smaller (signed).
GT_FUNCTION(0x08B93F38u, insert_word_tag_tree_node, Word, (Game &game, Ptr<Object_08B93F38> self, u32 force_left, Ptr<Object_08B93F38_2> parent, Ptr<Object_08B93F38_3> key)) {
    GT_FRAME(0x20u);
    const u32 header = self + 4u;
    const bool left = force_left != 0u || parent == header || signed_of(key->key) < parent->key;
    const Ptr<Object_08B93F38_result> node = static_cast<u32>(gt_libc_malloc(game, 0x18u));
    const Ptr<Object_08B93F38_entry> entry = address_of(node->entry);
    if (entry != 0u) {
        const u32 tag = key->tag;
        const u32 value = key->key;
        put(game, node + 0x10u, value);
        entry->tag = tag;
    }
    tree_insert_and_rebalance(game, left ? 1u : 0u, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(parent), header);
    self->f14 += 1u;
    return node;
}

} // namespace gt::game
