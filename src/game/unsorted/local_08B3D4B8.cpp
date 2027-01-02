// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct BitAt {
    u32 byte;
    u32 amount;
};

BitAt bit_at(u32 base, s32 index) {
    const s32 byte = index / 8;
    return BitAt{base + static_cast<u32>(byte), static_cast<u32>(index - 8 * byte) & 31u};
}

u32 get_bit(Game &game, u32 base, s32 index) {
    const BitAt at = bit_at(base, index);
    return (u8_at(game, at.byte) >> at.amount) & 1u;
}

void or_bit(Game &game, u32 base, s32 index) {
    const BitAt at = bit_at(base, index);
    put8(game, at.byte, static_cast<u8>(u8_at(game, at.byte) | (1u << at.amount)));
}

void zero_bytes(Game &game, u32 base, s32 count) {
    for (s32 i = 0; i < count; ++i) put8(game, base + static_cast<u32>(i), 0u);
}

void copy_bytes(Game &game, u32 to, u32 from, s32 count) {
    for (s32 i = 0; i < count; ++i)
        put8(game, to + static_cast<u32>(i), u8_at(game, from + static_cast<u32>(i)));
}

void release(Game &game, u32 object) {
    const u32 count = word(game, object + 4u) - 1u;
    put(game, object + 4u, count);
    if (count != 0u) return;
    call_pointer(game, word(game, word(game, object) + 4u), {object});
}

void push_pair(Game &game, u32 vector, u32 value) {
    const u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        insert_into_vector(game, vector, end, value);
        return;
    }
    if (end == 0u) {
        put(game, vector + 4u, 8u);
        return;
    }
    put(game, end + 4u, word(game, value + 4u));
    put(game, end, word(game, value));
    put(game, vector + 4u, word(game, vector + 4u) + 8u);
}

enum class KeyOrder { Before, Assign };

KeyOrder compare_key(Game &game, u32 key, u32 node_key, s32 key_length, s32 node_length) {
    if (key_length > 0) {
        const u32 key_data = word(game, key + 4u);
        const u32 node_data = word(game, node_key + 4u);
        const u32 first_key = u8_at(game, key_data);
        const u32 first_node = u8_at(game, node_data);
        if (first_key < first_node) return KeyOrder::Before;
        if (first_key == first_node) {
            for (s32 i = 1; i != key_length; ++i) {
                const u32 key_byte = u8_at(game, key_data + static_cast<u32>(i));
                const u32 node_byte = u8_at(game, node_data + static_cast<u32>(i));
                if (key_byte < node_byte) return KeyOrder::Before;
                if (node_byte < key_byte) break;
            }
        }
    }
    // The reverse walk: it starts at the node's first byte again and assigns on the first difference (and at its end).
    const u32 key_data = word(game, key + 4u);
    const u32 node_data = word(game, node_key + 4u);
    for (s32 i = 0; i < node_length; ++i) {
        if (u8_at(game, node_data + static_cast<u32>(i)) != u8_at(game, key_data + static_cast<u32>(i))) break;
    }
    return KeyOrder::Assign;
}

} // namespace

// 0x08B3D4B8 (a0 = the listener table): rebuilds the table's index for every entry that is free. v0 = the index
// find_or_add_string answered for the table's own bitset (0x08D694E4 = the bit count, a global the callees read).
//
// Frame (0xA0): 0x18 {bitset pointer, byte count}, 0x20 a list 0x08B3CA7C fills (head at 0x20, tail 0x24), 0x28 the
// map key {kind byte, text pointer, length}, 0x34 a copy of that key for the insert, 0x44 the map (header at +4:
// colour 0x48, root 0x4C, left 0x50, right 0x54, count 0x58), 0x60 the entry, 0x64 the answer. The list's nodes carry
// {next +0, kind +8, first +0xC, second +0x10, text {pointer +0x14, length +0x18}}; the map's nodes carry the kind byte
// at +0x10, the key text at +0x14 / length at +0x18 and the value object at +0x1C.
GT_FUNCTION(0x08B3D4B8u, rebuild_listener_table_index, Word, (Game &game, Ptr<Object_08B37B34> self)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u32[2], local_0, 0u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    const Ptr<Object_08C5086C> entries = address_of(self->list);  // the entry vector's begin pointer
    g_element_bit_count = self->count;
    const s32 bits = static_cast<s32>(self->count);
    const s32 bytes = bits / 8 + 1;
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), static_cast<u32>(bytes));
    if (bytes > 0) {
        const u32 buffer = static_cast<u32>(operator_new_array(game, static_cast<u32>(bytes)));
        put(game, frame.at(0x18u), buffer);
        zero_bytes(game, buffer, bytes);
    }
    or_bit(game, word(game, frame.at(0x18u)), static_cast<s32>(self->bit_index));
    mark_reachable_from_set_bits(game, self, frame.at(0x18u));
    put(game, frame.at(0x64u), find_or_add_string(game, self, frame.at(0x18u)));

    for (;;) {
        const s32 index = static_cast<s32>(find_first_unflagged_entry(game, self));
        if (index < 0) break;
        const u32 offset = static_cast<u32>(index) * 16u;
        const Ptr<Object_08B3CA7C_2> entry = entries->begin + offset;
        entry->f9 = 1u;  // the entry is taken
        put(game, frame.at(0x20u), frame.at(0x20u));
        put(game, frame.at(0x24u), frame.at(0x20u));
        gather_masked_slot_ranges(game, self, frame.at(0x20u), entry);
        put(game, frame.at(0x58u), 0u);
        put(game, frame.at(0x48u), 0u);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0x50u), frame.at(0x48u));
        put(game, frame.at(0x54u), frame.at(0x48u));

        // The list 0x08B3CA7C built: every node with a non-blank text becomes a key of the map at 0x44.
        for (Ptr<Object_08B3D4B8_node> node = word(game, frame.at(0x20u)); node != frame.at(0x20u); node = node->f0) {
            const Ptr<Object_08B3D4B8_text> text = address_of(node->f14);
            const Ptr<Object_08B3D4B8_pair_value> pair_value = address_of(node->f8);
            const s32 length = static_cast<s32>(text->length);
            bool filled = false;
            if (length > 0) {
                const Ptr<u8> data = text->f0;
                filled = *data != 0u;
                for (s32 i = 1; !filled && i != length; ++i) filled = data[i] != 0u;
            }
            if (!filled) continue;
            const u32 kind = pair_value->kind;
            put(game, frame.at(0x30u), 0u);
            put8(game, frame.at(0x28u), kind);
            put(game, frame.at(0x2Cu), 0u);
            put(game, frame.at(0x30u), static_cast<u32>(length));
            const u32 text_copy = static_cast<u32>(operator_new_array(game, static_cast<u32>(length)));
            put(game, frame.at(0x2Cu), text_copy);
            copy_bytes(game, text_copy, text->f0, length);

            const Ptr<Object_08C51058_result> found = find_flagged_string_node(game, frame.at(0x44u), frame.at(0x28u));
            if (found != frame.at(0x48u)) {
                // In the map already: the pair_value joins the value object's vector.
                local_8[0] = pair_value->f4;
                local_8[1] = pair_value->f8;
                push_pair(game, found->listener_table + 8u, address_of(local_8[0]));
            } else {
                const Ptr<Object_08C4F1B4> object = static_cast<u32>(operator_new(game, 0x18u));
                object->method_table = pointer_cast<Object_08C4F1B4_0>(methods_08CD93D8);
                object->reference_count = 0u;
                put(game, object + 8u, 0u);
                object->f8.f4 = 0u;
                object->f8.f8 = 0u;
                object->f14 = pair_value->kind ^ 1u;
                local_0[0] = pair_value->f4;
                local_0[1] = pair_value->f8;
                push_pair(game, object + 8u, address_of(local_0[0]));

                const Ptr<Object_08B5F174> hint = find_lower_bound_node_3(game, frame.at(0x44u), frame.at(0x28u));
                const s32 key_length = static_cast<s32>(word(game, frame.at(0x30u)));
                bool insert = false;
                // 0x08B3D7AC: the lower bound is the end of the map's range (insert), else the kind bytes decide: for a kind-0 key
                // a node of kind != 0 inserts and a node of kind 0 goes on to the length compare; for a kind-1 key a node of kind 0
                // takes the value (0x08B3D7DC) and a node of kind != 0 goes on to the length compare.
                const u32 hint_kind = u8_at(game, hint + 0x10u);
                bool compare_length = false;
                if (hint == found) {
                    insert = true;
                } else if (kind == 0u) {
                    if (hint_kind != 0u) insert = true;
                    else compare_length = true;
                } else if (hint_kind == 0u) {
                    hint->entry.fC = object;
                } else {
                    compare_length = true;
                }
                if (compare_length) {
                    const s32 node_length = static_cast<s32>(hint->entry.f8);
                    if (key_length < node_length) {
                        insert = true;
                    } else if (node_length < key_length) {
                        hint->entry.fC = object;
                    } else {
                        insert = compare_key(game, frame.at(0x28u), hint + 0x10u, key_length, node_length) ==
                                 KeyOrder::Before;
                        if (!insert) hint->entry.fC = object;
                    }
                }
                if (insert) {
                    // The key goes in again as a fresh copy (the map owns it); the value object is stored at +0x1C.
                    put8(game, frame.at(0x34u), kind);
                    put(game, frame.at(0x38u), 0u);
                    put(game, frame.at(0x3Cu), static_cast<u32>(key_length));
                    const u32 key_copy = static_cast<u32>(operator_new_array(game, static_cast<u32>(key_length)));
                    put(game, frame.at(0x38u), key_copy);
                    copy_bytes(game, key_copy, text_copy, key_length);
                    put(game, frame.at(0x40u), 0u);
                    const u32 inserted =
                        insert_string_tree_node_with_hint(game, frame.at(0x44u), hint, frame.at(0x34u));
                    if (word(game, frame.at(0x38u)) != 0u) operator_delete_array(game, word(game, frame.at(0x38u)));
                    put(game, inserted + 0x1Cu, object);
                }
            }
            if (word(game, frame.at(0x2Cu)) != 0u) operator_delete_array(game, word(game, frame.at(0x2Cu)));
        }

        // The map in order: one 16-byte node per key, linked at the entry's +0xC and holding the entry's index.
        Ptr<Object_08B3D4B8_tree_node> tree_node = word(game, frame.at(0x50u));
        if (tree_node != frame.at(0x48u)) {
            const u32 default_word = g_listener_table_default_word;
            const u32 default_temp = g_listener_table_default_temp;
            for (;;) {
                const Ptr<Object_08B3D4B8_object> object = static_cast<u32>(operator_new(game, 0x10u));
                const Ptr<Object_08B3D4B8_held> value = tree_node->f1C;
                object->f8 = 0u;
                object->fC = 0u;
                object->f4 = 0u;
                object->f0 = default_word;
                local_10[0] = default_temp;
                local_10[1] = value;
                if (value != 0u) value->f4 += 1u;
                local_10[0] = default_word;  // the delay slot of the compare below rewrites the first word
                if (object != address_of(local_10[0])) {  // the original tests it; a fresh allocation never matches
                    const Ptr<Object_08B3D4B8_held> held = object->f4;
                    if (held != 0u) release(game, held);
                    object->f4 = value;
                    if (value != 0u) value->f4 += 1u;
                }
                if (local_10[1] != 0u) release(game, local_10[1]);
                put(game, frame.at(0x2Cu), 0u);
                put(game, frame.at(0x28u), 0u);
                const Ptr<Object_08B3D4B8_key_text> key_text = address_of(tree_node->f14);
                const s32 length = static_cast<s32>(key_text->f4);
                put(game, frame.at(0x2Cu), static_cast<u32>(length));
                u32 key_copy = 0u;
                if (length > 0) {
                    key_copy = static_cast<u32>(operator_new_array(game, static_cast<u32>(length)));
                    put(game, frame.at(0x28u), key_copy);
                    copy_bytes(game, key_copy, key_text->f0, length);
                }
                mark_reachable_from_set_bits(game, self, frame.at(0x28u));
                object->f8 = find_or_add_string(game, self, frame.at(0x28u));
                const Ptr<Object_08B3D4B8_at_> at = entries->begin + offset;
                object->fC = at->fC;
                at->fC = object;
                if (key_copy != 0u) operator_delete_array(game, key_copy);
                tree_node = tree_increment(game, pointer_cast<Object_08B5F100>(tree_node));
                if (tree_node == frame.at(0x48u)) break;
            }
        }

        // Every set bit of the entry's own bitset: the listeners of self+4[bit].
        const s32 count = static_cast<s32>(self->count);
        if (count > 0) {
            put(game, frame.at(0x60u), entries->begin + offset);
            const u32 entry_text = word(game, word(game, frame.at(0x60u)));
            Ptr<Object_08C5060C> chain = 0u;  // the objects this entry collected, linked through +0x10
            for (s32 bit = 0; bit < count; ++bit) {
                if (get_bit(game, entry_text, bit) == 0u) continue;
                for (Ptr<Object_08B3D4B8_item> item = pointer_cast<Object_08B3D4B8_item>(self->entries[bit].head); item != 0u;
                     item = item->fC) {
                    const Ptr<Object_08B380C4_object> object = item->f4;
                    const Ptr<Object_08B3D4B8_reference> reference = g_08D694D8;
                    if (object == reference) continue;
                    if (object != 0u && reference != 0u) {
                        const u32 mine = call_pointer(game, object->table->f8, {object}).v0;
                        const u32 theirs = call_pointer(game, reference->f0->f8, {reference}).v0;
                        if (mine == theirs) {
                            const u32 filtered =
                                call_pointer(game, object->table->fC, {object, reference}).v0;
                            if (filtered != 0u) continue;
                        }
                    }
                    if (call_pointer(game, object->table->f18, {object}).v0 == 0u) continue;

                    // Every chain item whose object is that listener gets the bit too (the walk does not stop at the
                    // first match), and then a fresh chain item for the listener itself is always built.
                    for (Ptr<Object_08C5060C> probe = chain; probe != 0u; probe = probe->next) {
                        const Ptr<Object_08B380C4_object> held = probe->f4;
                        bool same = held == object;
                        if (!same && held != 0u && object != 0u) {
                            const u32 mine = call_pointer(game, held->table->f8, {held}).v0;
                            const u32 theirs = call_pointer(game, object->table->f8, {object}).v0;
                            same = mine == theirs &&
                                   call_pointer(game, held->table->fC, {held, object}).v0 != 0u;
                        }
                        if (same) or_bit(game, probe->bit_set.f0, static_cast<s32>(item->f8));
                    }
                    const Ptr<Object_08C5060C> node = static_cast<u32>(operator_new(game, 0x14u));
                    node->method_table = methods_08CDA8F8;
                    node->f4 = object;
                    if (object != 0u) object->reference_count += 1u;
                    const s32 chain_bytes = static_cast<s32>(self->count) / 8 + 1;
                    node->method_table = methods_08CDA8E8;
                    node->bit_set.f0 = 0u;
                    node->bit_set.length = static_cast<u32>(chain_bytes);
                    if (chain_bytes > 0) {
                        const u32 bitset = static_cast<u32>(operator_new_array(game, static_cast<u32>(chain_bytes)));
                        node->bit_set.f0 = bitset;
                        zero_bytes(game, bitset, chain_bytes);
                    }
                    node->next = chain;
                    chain = node;
                    or_bit(game, node->bit_set.f0, static_cast<s32>(item->f8));
                }
            }
            // The chain backwards: one 16-byte node per collected object, linked at the entry's +0xC as well.
            const u32 chain_default = g_listener_table_default_word;
            for (Ptr<Object_08C5060C> item = chain; item != 0u; item = item->next) {
                const Ptr<Object_08B3D4B8_object_v2> object = static_cast<u32>(operator_new(game, 0x10u));
                object->f4 = 0u;
                object->f8 = 0u;
                object->fC = 0u;
                object->f0 = chain_default;
                if (object != item) {
                    const Ptr<Object_08B380C4_object> held = item->f4;
                    object->f4 = held;
                    if (held != 0u) held->reference_count += 1u;
                }
                mark_reachable_from_set_bits(game, self, address_of(item->bit_set));
                object->f8 = find_or_add_string(game, self, address_of(item->bit_set));
                const Ptr<Object_08B3D4B8_at__v2> at = entries->begin + offset;
                object->fC = at->fC;
                at->fC = object;
            }
        }

        destroy_owned_node_list(game, frame.at(0x44u), word(game, frame.at(0x4Cu)));
        free_circular_list(game, frame.at(0x20u));
    }
    if (word(game, frame.at(0x18u)) != 0u) operator_delete_array(game, word(game, frame.at(0x18u)));
    return word(game, frame.at(0x64u));
}

} // namespace gt::game
