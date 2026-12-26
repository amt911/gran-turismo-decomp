// Functions that share the helpers of this file.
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

u32 get_bit(Runtime &rt, u32 base, s32 index) {
    const BitAt at = bit_at(base, index);
    return (u8_at(rt, at.byte) >> at.amount) & 1u;
}

void or_bit(Runtime &rt, u32 base, s32 index) {
    const BitAt at = bit_at(base, index);
    put8(rt, at.byte, static_cast<u8>(u8_at(rt, at.byte) | (1u << at.amount)));
}

void zero_bytes(Runtime &rt, u32 base, s32 count) {
    for (s32 i = 0; i < count; ++i) put8(rt, base + static_cast<u32>(i), 0u);
}

void copy_bytes(Runtime &rt, u32 to, u32 from, s32 count) {
    for (s32 i = 0; i < count; ++i)
        put8(rt, to + static_cast<u32>(i), u8_at(rt, from + static_cast<u32>(i)));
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
        func_08C4F48C(game, vector, end, value);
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

KeyOrder compare_key(Runtime &rt, u32 key, u32 node_key, s32 key_length, s32 node_length) {
    if (key_length > 0) {
        const u32 key_data = word(rt, key + 4u);
        const u32 node_data = word(rt, node_key + 4u);
        const u32 first_key = u8_at(rt, key_data);
        const u32 first_node = u8_at(rt, node_data);
        if (first_key < first_node) return KeyOrder::Before;
        if (first_key == first_node) {
            for (s32 i = 1; i != key_length; ++i) {
                const u32 key_byte = u8_at(rt, key_data + static_cast<u32>(i));
                const u32 node_byte = u8_at(rt, node_data + static_cast<u32>(i));
                if (key_byte < node_byte) return KeyOrder::Before;
                if (node_byte < key_byte) break;
            }
        }
    }
    // The reverse walk: it starts at the node's first byte again and assigns on the first difference (and at its end).
    const u32 key_data = word(rt, key + 4u);
    const u32 node_data = word(rt, node_key + 4u);
    for (s32 i = 0; i < node_length; ++i) {
        if (u8_at(rt, node_data + static_cast<u32>(i)) != u8_at(rt, key_data + static_cast<u32>(i))) break;
    }
    return KeyOrder::Assign;
}

} // namespace

// 0x08B3D4B8 (a0 = the listener table): rebuilds the table's index for every entry that is free. v0 = the index
// func_08B37E30 answered for the table's own bitset (0x08D694E4 = the bit count, a global the callees read).
//
// Frame (0xA0): 0x18 {bitset pointer, byte count}, 0x20 a list 0x08B3CA7C fills (head at 0x20, tail 0x24), 0x28 the
// map key {kind byte, text pointer, length}, 0x34 a copy of that key for the insert, 0x44 the map (header at +4:
// colour 0x48, root 0x4C, left 0x50, right 0x54, count 0x58), 0x60 the entry, 0x64 the answer. The list's nodes carry
// {next +0, kind +8, first +0xC, second +0x10, text {pointer +0x14, length +0x18}}; the map's nodes carry the kind byte
// at +0x10, the key text at +0x14 / length at +0x18 and the value object at +0x1C.
GT_FUNCTION(0x08B3D4B8u, func_08B3D4B8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0xA0u);
    const u32 entries = self + 0x14u;  // the entry vector's begin pointer
    put(game, 0x08D694E4u, word(game, self + 0x10u));
    const s32 bits = static_cast<s32>(word(game, self + 0x10u));
    const s32 bytes = bits / 8 + 1;
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), static_cast<u32>(bytes));
    if (bytes > 0) {
        const u32 buffer = static_cast<u32>(func_08B6461C(game, static_cast<u32>(bytes)));
        put(game, frame.at(0x18u), buffer);
        zero_bytes(game, buffer, bytes);
    }
    or_bit(game, word(game, frame.at(0x18u)), static_cast<s32>(word(game, self + 8u)));
    func_08B37D8C(game, self, frame.at(0x18u));
    put(game, frame.at(0x64u), func_08B37E30(game, self, frame.at(0x18u)));

    for (;;) {
        const s32 index = static_cast<s32>(func_08B38074(game, self));
        if (index < 0) break;
        const u32 offset = static_cast<u32>(index) * 16u;
        const u32 entry = word(game, entries) + offset;
        put8(game, entry + 9u, 1u);  // the entry is taken
        put(game, frame.at(0x20u), frame.at(0x20u));
        put(game, frame.at(0x24u), frame.at(0x20u));
        func_08B3CA7C(game, self, frame.at(0x20u), entry);
        put(game, frame.at(0x58u), 0u);
        put(game, frame.at(0x48u), 0u);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0x50u), frame.at(0x48u));
        put(game, frame.at(0x54u), frame.at(0x48u));

        // The list 0x08B3CA7C built: every node with a non-blank text becomes a key of the map at 0x44.
        for (u32 node = word(game, frame.at(0x20u)); node != frame.at(0x20u); node = word(game, node)) {
            const u32 text = node + 0x14u;
            const u32 pair_value = node + 8u;
            const s32 length = static_cast<s32>(word(game, text + 4u));
            bool filled = false;
            if (length > 0) {
                const u32 data = word(game, text);
                filled = u8_at(game, data) != 0u;
                for (s32 i = 1; !filled && i != length; ++i) filled = u8_at(game, data + static_cast<u32>(i)) != 0u;
            }
            if (!filled) continue;
            const u32 kind = u8_at(game, pair_value);
            put(game, frame.at(0x30u), 0u);
            put8(game, frame.at(0x28u), kind);
            put(game, frame.at(0x2Cu), 0u);
            put(game, frame.at(0x30u), static_cast<u32>(length));
            const u32 text_copy = static_cast<u32>(func_08B6461C(game, static_cast<u32>(length)));
            put(game, frame.at(0x2Cu), text_copy);
            copy_bytes(game, text_copy, word(game, text), length);

            const u32 found = func_08C51058(game, frame.at(0x44u), frame.at(0x28u));
            if (found != frame.at(0x48u)) {
                // In the map already: the pair_value joins the value object's vector.
                put(game, frame.at(0x08u), word(game, pair_value + 4u));
                put(game, frame.at(0x0Cu), word(game, pair_value + 8u));
                push_pair(game, word(game, found + 0x1Cu) + 8u, frame.at(0x08u));
            } else {
                const u32 object = static_cast<u32>(func_08B62344(game, 0x18u));
                put(game, object, 0x08CD93D8u);
                put(game, object + 4u, 0u);
                put(game, object + 8u, 0u);
                put(game, object + 0xCu, 0u);
                put(game, object + 0x10u, 0u);
                put8(game, object + 0x14u, u8_at(game, pair_value) ^ 1u);
                put(game, frame.at(0x00u), word(game, pair_value + 4u));
                put(game, frame.at(0x04u), word(game, pair_value + 8u));
                push_pair(game, object + 8u, frame.at(0x00u));

                const u32 hint = func_08C50F00(game, frame.at(0x44u), frame.at(0x28u));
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
                    put(game, hint + 0x1Cu, object);
                } else {
                    compare_length = true;
                }
                if (compare_length) {
                    const s32 node_length = static_cast<s32>(word(game, hint + 0x18u));
                    if (key_length < node_length) {
                        insert = true;
                    } else if (node_length < key_length) {
                        put(game, hint + 0x1Cu, object);
                    } else {
                        insert = compare_key(game, frame.at(0x28u), hint + 0x10u, key_length, node_length) ==
                                 KeyOrder::Before;
                        if (!insert) put(game, hint + 0x1Cu, object);
                    }
                }
                if (insert) {
                    // The key goes in again as a fresh copy (the map owns it); the value object is stored at +0x1C.
                    put8(game, frame.at(0x34u), kind);
                    put(game, frame.at(0x38u), 0u);
                    put(game, frame.at(0x3Cu), static_cast<u32>(key_length));
                    const u32 key_copy = static_cast<u32>(func_08B6461C(game, static_cast<u32>(key_length)));
                    put(game, frame.at(0x38u), key_copy);
                    copy_bytes(game, key_copy, text_copy, key_length);
                    put(game, frame.at(0x40u), 0u);
                    const u32 inserted =
                        func_08C518D4(game, frame.at(0x44u), hint, frame.at(0x34u));
                    if (word(game, frame.at(0x38u)) != 0u) func_08B61FC0(game, word(game, frame.at(0x38u)));
                    put(game, inserted + 0x1Cu, object);
                }
            }
            if (word(game, frame.at(0x2Cu)) != 0u) func_08B61FC0(game, word(game, frame.at(0x2Cu)));
        }

        // The map in order: one 16-byte node per key, linked at the entry's +0xC and holding the entry's index.
        u32 tree_node = word(game, frame.at(0x50u));
        if (tree_node != frame.at(0x48u)) {
            const u32 default_word = word(game, 0x08CB6180u);
            const u32 default_temp = word(game, 0x08CB617Cu);
            for (;;) {
                const u32 object = static_cast<u32>(func_08B62344(game, 0x10u));
                const u32 value = word(game, tree_node + 0x1Cu);
                put(game, object + 8u, 0u);
                put(game, object + 0xCu, 0u);
                put(game, object + 4u, 0u);
                put(game, object, default_word);
                put(game, frame.at(0x10u), default_temp);
                put(game, frame.at(0x14u), value);
                if (value != 0u) put(game, value + 4u, word(game, value + 4u) + 1u);
                put(game, frame.at(0x10u), default_word);  // the delay slot of the compare below rewrites the first word
                if (object != frame.at(0x10u)) {  // the original tests it; a fresh allocation never matches
                    const u32 held = word(game, object + 4u);
                    if (held != 0u) release(game, held);
                    put(game, object + 4u, value);
                    if (value != 0u) put(game, value + 4u, word(game, value + 4u) + 1u);
                }
                if (word(game, frame.at(0x14u)) != 0u) release(game, word(game, frame.at(0x14u)));
                put(game, frame.at(0x2Cu), 0u);
                put(game, frame.at(0x28u), 0u);
                const u32 key_text = tree_node + 0x14u;
                const s32 length = static_cast<s32>(word(game, key_text + 4u));
                put(game, frame.at(0x2Cu), static_cast<u32>(length));
                u32 key_copy = 0u;
                if (length > 0) {
                    key_copy = static_cast<u32>(func_08B6461C(game, static_cast<u32>(length)));
                    put(game, frame.at(0x28u), key_copy);
                    copy_bytes(game, key_copy, word(game, key_text), length);
                }
                func_08B37D8C(game, self, frame.at(0x28u));
                put(game, object + 8u, func_08B37E30(game, self, frame.at(0x28u)));
                const u32 at = word(game, entries) + offset;
                put(game, object + 0xCu, word(game, at + 0xCu));
                put(game, at + 0xCu, object);
                if (key_copy != 0u) func_08B61FC0(game, key_copy);
                tree_node = func_08B5F100(game, tree_node);
                if (tree_node == frame.at(0x48u)) break;
            }
        }

        // Every set bit of the entry's own bitset: the listeners of self+4[bit].
        const s32 count = static_cast<s32>(word(game, self + 0x10u));
        if (count > 0) {
            put(game, frame.at(0x60u), word(game, entries) + offset);
            const u32 entry_text = word(game, word(game, frame.at(0x60u)));
            u32 chain = 0u;  // the objects this entry collected, linked through +0x10
            for (s32 bit = 0; bit < count; ++bit) {
                if (get_bit(game, entry_text, bit) == 0u) continue;
                for (u32 item = word(game, word(game, self + 4u) + static_cast<u32>(bit) * 4u); item != 0u;
                     item = word(game, item + 0xCu)) {
                    const u32 object = word(game, item + 4u);
                    const u32 reference = word(game, 0x08D694D4u + 4u);
                    if (object == reference) continue;
                    if (object != 0u && reference != 0u) {
                        const u32 mine = call_pointer(game, word(game, word(game, object) + 8u), {object}).v0;
                        const u32 theirs = call_pointer(game, word(game, word(game, reference) + 8u), {reference}).v0;
                        if (mine == theirs) {
                            const u32 filtered =
                                call_pointer(game, word(game, word(game, object) + 0xCu), {object, reference}).v0;
                            if (filtered != 0u) continue;
                        }
                    }
                    if (call_pointer(game, word(game, word(game, object) + 0x18u), {object}).v0 == 0u) continue;

                    // Every chain item whose object is that listener gets the bit too (the walk does not stop at the
                    // first match), and then a fresh chain item for the listener itself is always built.
                    for (u32 probe = chain; probe != 0u; probe = word(game, probe + 0x10u)) {
                        const u32 held = word(game, probe + 4u);
                        bool same = held == object;
                        if (!same && held != 0u && object != 0u) {
                            const u32 mine = call_pointer(game, word(game, word(game, held) + 8u), {held}).v0;
                            const u32 theirs = call_pointer(game, word(game, word(game, object) + 8u), {object}).v0;
                            same = mine == theirs &&
                                   call_pointer(game, word(game, word(game, held) + 0xCu), {held, object}).v0 != 0u;
                        }
                        if (same) or_bit(game, word(game, probe + 8u), static_cast<s32>(word(game, item + 8u)));
                    }
                    const u32 node = static_cast<u32>(func_08B62344(game, 0x14u));
                    put(game, node, 0x08CDA8F8u);
                    put(game, node + 4u, object);
                    if (object != 0u) put(game, object + 4u, word(game, object + 4u) + 1u);
                    const s32 chain_bytes = static_cast<s32>(word(game, self + 0x10u)) / 8 + 1;
                    put(game, node, 0x08CDA8E8u);
                    put(game, node + 8u, 0u);
                    put(game, node + 0xCu, static_cast<u32>(chain_bytes));
                    if (chain_bytes > 0) {
                        const u32 bitset = static_cast<u32>(func_08B6461C(game, static_cast<u32>(chain_bytes)));
                        put(game, node + 8u, bitset);
                        zero_bytes(game, bitset, chain_bytes);
                    }
                    put(game, node + 0x10u, chain);
                    chain = node;
                    or_bit(game, word(game, node + 8u), static_cast<s32>(word(game, item + 8u)));
                }
            }
            // The chain backwards: one 16-byte node per collected object, linked at the entry's +0xC as well.
            const u32 chain_default = word(game, 0x08CB6180u);
            for (u32 item = chain; item != 0u; item = word(game, item + 0x10u)) {
                const u32 object = static_cast<u32>(func_08B62344(game, 0x10u));
                put(game, object + 4u, 0u);
                put(game, object + 8u, 0u);
                put(game, object + 0xCu, 0u);
                put(game, object, chain_default);
                if (object != item) {
                    const u32 held = word(game, item + 4u);
                    put(game, object + 4u, held);
                    if (held != 0u) put(game, held + 4u, word(game, held + 4u) + 1u);
                }
                func_08B37D8C(game, self, item + 8u);
                put(game, object + 8u, func_08B37E30(game, self, item + 8u));
                const u32 at = word(game, entries) + offset;
                put(game, object + 0xCu, word(game, at + 0xCu));
                put(game, at + 0xCu, object);
            }
        }

        func_08C512F4(game, frame.at(0x44u), word(game, frame.at(0x4Cu)));
        func_08C52288(game, frame.at(0x20u));
    }
    if (word(game, frame.at(0x18u)) != 0u) func_08B61FC0(game, word(game, frame.at(0x18u)));
    return word(game, frame.at(0x64u));
}

} // namespace gt::game
