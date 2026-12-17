// 0x08B3D4B8 (a0 = the listener table): rebuilds the table's index for every entry that is free. Written by hand from
// `tools/disasm` as structured C; verified by the synthetic gate with the hand-built corpus config/synth_corpus/08B3D4B8.txt
// (no shape line: generated v2 cases never compare). The corpus lays out the table, its list items and listener objects
// of the game's range-set class (vtable 0x08CD93D8), whose slot 0x14 (0x08C4F94C) feeds the list 0x08B3CA7C builds.
// Fixed against the asm (the fuzzer's "decompiled run does not end"): at 0x08B3D7AC a kind-0 key whose lower-bound node
// is also kind 0 goes on to the length compare (the draft did nothing and the node was never inserted or assigned).
// Not reached by any case: the length-differs and tie paths of the map compare (every key has the same length and keys are
// unique) and the listener-reference tests of 0x08D694D8 != 0 (null in the scene).
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B3D4B8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using Runtime = psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose v1 and f0 the caller reads too (the original's 64-bit by-value struct returns land there).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The signed index split the original computes by hand: byte = index / 8 truncated toward zero, bit = index - 8 * byte
// (an `sllv` / `srav` amount, so only its low five bits count).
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
    return (rt.memory().load8(at.byte) >> at.amount) & 1u;
}
void or_bit(Runtime &rt, u32 base, s32 index) {
    const BitAt at = bit_at(base, index);
    rt.memory().store8(at.byte, static_cast<std::uint8_t>(rt.memory().load8(at.byte) | (1u << at.amount)));
}
void zero_bytes(Runtime &rt, u32 base, s32 count) {
    for (s32 i = 0; i < count; ++i) rt.memory().store8(base + static_cast<u32>(i), 0u);
}
void copy_bytes(Runtime &rt, u32 to, u32 from, s32 count) {
    for (s32 i = 0; i < count; ++i)
        rt.memory().store8(to + static_cast<u32>(i), rt.memory().load8(from + static_cast<u32>(i)));
}

// A refcounted pointer release, inlined by the original: --word(+4), and at zero the object's virtual at vtable slot
// 4 runs with the object in a0.
void release(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 count = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, count);
    if (count != 0u) return;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 4u), {object});
}

// The inlined push_back of a vector of 8-byte elements: with room the pair is written at `end` and `end` advances 8, a
// null `end` becomes 8 (as the original does), and a full vector goes to 0x08C4F48C (vector::_M_insert_aux).
void push_pair(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 value) {
    const u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        call(rt, ctx, 0x08C4F48Cu, {vector, end, value});
        return;
    }
    if (end == 0u) {
        put(rt, vector + 4u, 8u);
        return;
    }
    put(rt, end + 4u, word(rt, value + 4u));
    put(rt, end, word(rt, value));
    put(rt, vector + 4u, word(rt, vector + 4u) + 8u);
}

// The map's key comparison, as the original inlines it (the key_comp of std::map<std::pair<u8, std::string>, …>): the
// kind byte, then the string length, then two byte walks. `Before` inserts at the lower bound; `Assign` takes the node
// the lower bound already has (the original writes the value into it).
enum class KeyOrder { Before, Assign };
KeyOrder compare_key(Runtime &rt, u32 key, u32 node_key, s32 key_length, s32 node_length) {
    if (key_length > 0) {
        const u32 key_data = word(rt, key + 4u);
        const u32 node_data = word(rt, node_key + 4u);
        const u32 first_key = load8(rt, key_data);
        const u32 first_node = load8(rt, node_data);
        if (first_key < first_node) return KeyOrder::Before;
        if (first_key == first_node) {
            for (s32 i = 1; i != key_length; ++i) {
                const u32 key_byte = load8(rt, key_data + static_cast<u32>(i));
                const u32 node_byte = load8(rt, node_data + static_cast<u32>(i));
                if (key_byte < node_byte) return KeyOrder::Before;
                if (node_byte < key_byte) break;
            }
        }
    }
    // The reverse walk: it starts at the node's first byte again and assigns on the first difference (and at its end).
    const u32 key_data = word(rt, key + 4u);
    const u32 node_data = word(rt, node_key + 4u);
    for (s32 i = 0; i < node_length; ++i) {
        if (load8(rt, node_data + static_cast<u32>(i)) != load8(rt, key_data + static_cast<u32>(i))) break;
    }
    return KeyOrder::Assign;
}

// 0x08B3D4B8 (a0 = the listener table): rebuilds the table's index for every entry that is free. v0 = the index
// func_08B37E30 answered for the table's own bitset (0x08D694E4 = the bit count, a global the callees read).
//
// Frame (0xA0): 0x18 {bitset pointer, byte count}, 0x20 a list 0x08B3CA7C fills (head at 0x20, tail 0x24), 0x28 the
// map key {kind byte, text pointer, length}, 0x34 a copy of that key for the insert, 0x44 the map (header at +4:
// colour 0x48, root 0x4C, left 0x50, right 0x54, count 0x58), 0x60 the entry, 0x64 the answer. The list's nodes carry
// {next +0, kind +8, first +0xC, second +0x10, text {pointer +0x14, length +0x18}}; the map's nodes carry the kind byte
// at +0x10, the key text at +0x14 / length at +0x18 and the value object at +0x1C.
void func_08B3D4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xA0u);
    const u32 entries = self + 0x14u;  // the entry vector's begin pointer
    put(rt, 0x08D694E4u, word(rt, self + 0x10u));
    const s32 bits = static_cast<s32>(word(rt, self + 0x10u));
    const s32 bytes = bits / 8 + 1;
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), static_cast<u32>(bytes));
    if (bytes > 0) {
        const u32 buffer = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(bytes)});
        put(rt, frame.at(0x18u), buffer);
        zero_bytes(rt, buffer, bytes);
    }
    or_bit(rt, word(rt, frame.at(0x18u)), static_cast<s32>(word(rt, self + 8u)));
    call(rt, ctx, 0x08B37D8Cu, {self, frame.at(0x18u)});
    put(rt, frame.at(0x64u), call(rt, ctx, 0x08B37E30u, {self, frame.at(0x18u)}));

    for (;;) {
        const s32 index = static_cast<s32>(call(rt, ctx, 0x08B38074u, {self}));
        if (index < 0) break;
        const u32 offset = static_cast<u32>(index) * 16u;
        const u32 entry = word(rt, entries) + offset;
        store8(rt, entry + 9u, 1u);  // the entry is taken
        put(rt, frame.at(0x20u), frame.at(0x20u));
        put(rt, frame.at(0x24u), frame.at(0x20u));
        call(rt, ctx, 0x08B3CA7Cu, {self, frame.at(0x20u), entry});
        put(rt, frame.at(0x58u), 0u);
        put(rt, frame.at(0x48u), 0u);
        put(rt, frame.at(0x4Cu), 0u);
        put(rt, frame.at(0x50u), frame.at(0x48u));
        put(rt, frame.at(0x54u), frame.at(0x48u));

        // The list 0x08B3CA7C built: every node with a non-blank text becomes a key of the map at 0x44.
        for (u32 node = word(rt, frame.at(0x20u)); node != frame.at(0x20u); node = word(rt, node)) {
            const u32 text = node + 0x14u;
            const u32 pair = node + 8u;
            const s32 length = static_cast<s32>(word(rt, text + 4u));
            bool filled = false;
            if (length > 0) {
                const u32 data = word(rt, text);
                filled = load8(rt, data) != 0u;
                for (s32 i = 1; !filled && i != length; ++i) filled = load8(rt, data + static_cast<u32>(i)) != 0u;
            }
            if (!filled) continue;
            const u32 kind = load8(rt, pair);
            put(rt, frame.at(0x30u), 0u);
            store8(rt, frame.at(0x28u), kind);
            put(rt, frame.at(0x2Cu), 0u);
            put(rt, frame.at(0x30u), static_cast<u32>(length));
            const u32 text_copy = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(length)});
            put(rt, frame.at(0x2Cu), text_copy);
            copy_bytes(rt, text_copy, word(rt, text), length);

            const u32 found = call(rt, ctx, 0x08C51058u, {frame.at(0x44u), frame.at(0x28u)});
            if (found != frame.at(0x48u)) {
                // In the map already: the pair joins the value object's vector.
                put(rt, frame.at(0x08u), word(rt, pair + 4u));
                put(rt, frame.at(0x0Cu), word(rt, pair + 8u));
                push_pair(rt, ctx, word(rt, found + 0x1Cu) + 8u, frame.at(0x08u));
            } else {
                const u32 object = call(rt, ctx, 0x08B62344u, {0x18u});
                put(rt, object, 0x08CD93D8u);
                put(rt, object + 4u, 0u);
                put(rt, object + 8u, 0u);
                put(rt, object + 0xCu, 0u);
                put(rt, object + 0x10u, 0u);
                store8(rt, object + 0x14u, load8(rt, pair) ^ 1u);
                put(rt, frame.at(0x00u), word(rt, pair + 4u));
                put(rt, frame.at(0x04u), word(rt, pair + 8u));
                push_pair(rt, ctx, object + 8u, frame.at(0x00u));

                const u32 hint = call(rt, ctx, 0x08C50F00u, {frame.at(0x44u), frame.at(0x28u)});
                const s32 key_length = static_cast<s32>(word(rt, frame.at(0x30u)));
                bool insert = false;
                // 0x08B3D7AC: the lower bound is the end of the map's range (insert), else the kind bytes decide: for a kind-0 key
                // a node of kind != 0 inserts and a node of kind 0 goes on to the length compare; for a kind-1 key a node of kind 0
                // takes the value (0x08B3D7DC) and a node of kind != 0 goes on to the length compare.
                const u32 hint_kind = load8(rt, hint + 0x10u);
                bool compare_length = false;
                if (hint == found) {
                    insert = true;
                } else if (kind == 0u) {
                    if (hint_kind != 0u) insert = true;
                    else compare_length = true;
                } else if (hint_kind == 0u) {
                    put(rt, hint + 0x1Cu, object);
                } else {
                    compare_length = true;
                }
                if (compare_length) {
                    const s32 node_length = static_cast<s32>(word(rt, hint + 0x18u));
                    if (key_length < node_length) {
                        insert = true;
                    } else if (node_length < key_length) {
                        put(rt, hint + 0x1Cu, object);
                    } else {
                        insert = compare_key(rt, frame.at(0x28u), hint + 0x10u, key_length, node_length) ==
                                 KeyOrder::Before;
                        if (!insert) put(rt, hint + 0x1Cu, object);
                    }
                }
                if (insert) {
                    // The key goes in again as a fresh copy (the map owns it); the value object is stored at +0x1C.
                    store8(rt, frame.at(0x34u), kind);
                    put(rt, frame.at(0x38u), 0u);
                    put(rt, frame.at(0x3Cu), static_cast<u32>(key_length));
                    const u32 key_copy = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(key_length)});
                    put(rt, frame.at(0x38u), key_copy);
                    copy_bytes(rt, key_copy, text_copy, key_length);
                    put(rt, frame.at(0x40u), 0u);
                    const u32 inserted =
                        call(rt, ctx, 0x08C518D4u, {frame.at(0x44u), hint, frame.at(0x34u)});
                    if (word(rt, frame.at(0x38u)) != 0u) call(rt, ctx, 0x08B61FC0u, {word(rt, frame.at(0x38u))});
                    put(rt, inserted + 0x1Cu, object);
                }
            }
            if (word(rt, frame.at(0x2Cu)) != 0u) call(rt, ctx, 0x08B61FC0u, {word(rt, frame.at(0x2Cu))});
        }

        // The map in order: one 16-byte node per key, linked at the entry's +0xC and holding the entry's index.
        u32 tree_node = word(rt, frame.at(0x50u));
        if (tree_node != frame.at(0x48u)) {
            const u32 default_word = word(rt, 0x08CB6180u);
            const u32 default_temp = word(rt, 0x08CB617Cu);
            for (;;) {
                const u32 object = call(rt, ctx, 0x08B62344u, {0x10u});
                const u32 value = word(rt, tree_node + 0x1Cu);
                put(rt, object + 8u, 0u);
                put(rt, object + 0xCu, 0u);
                put(rt, object + 4u, 0u);
                put(rt, object, default_word);
                put(rt, frame.at(0x10u), default_temp);
                put(rt, frame.at(0x14u), value);
                if (value != 0u) put(rt, value + 4u, word(rt, value + 4u) + 1u);
                put(rt, frame.at(0x10u), default_word);  // the delay slot of the compare below rewrites the first word
                if (object != frame.at(0x10u)) {  // the original tests it; a fresh allocation never matches
                    const u32 held = word(rt, object + 4u);
                    if (held != 0u) release(rt, ctx, held);
                    put(rt, object + 4u, value);
                    if (value != 0u) put(rt, value + 4u, word(rt, value + 4u) + 1u);
                }
                if (word(rt, frame.at(0x14u)) != 0u) release(rt, ctx, word(rt, frame.at(0x14u)));
                put(rt, frame.at(0x2Cu), 0u);
                put(rt, frame.at(0x28u), 0u);
                const u32 key_text = tree_node + 0x14u;
                const s32 length = static_cast<s32>(word(rt, key_text + 4u));
                put(rt, frame.at(0x2Cu), static_cast<u32>(length));
                u32 key_copy = 0u;
                if (length > 0) {
                    key_copy = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(length)});
                    put(rt, frame.at(0x28u), key_copy);
                    copy_bytes(rt, key_copy, word(rt, key_text), length);
                }
                call(rt, ctx, 0x08B37D8Cu, {self, frame.at(0x28u)});
                put(rt, object + 8u, call(rt, ctx, 0x08B37E30u, {self, frame.at(0x28u)}));
                const u32 at = word(rt, entries) + offset;
                put(rt, object + 0xCu, word(rt, at + 0xCu));
                put(rt, at + 0xCu, object);
                if (key_copy != 0u) call(rt, ctx, 0x08B61FC0u, {key_copy});
                tree_node = call(rt, ctx, 0x08B5F100u, {tree_node});
                if (tree_node == frame.at(0x48u)) break;
            }
        }

        // Every set bit of the entry's own bitset: the listeners of self+4[bit].
        const s32 count = static_cast<s32>(word(rt, self + 0x10u));
        if (count > 0) {
            put(rt, frame.at(0x60u), word(rt, entries) + offset);
            const u32 entry_text = word(rt, word(rt, frame.at(0x60u)));
            u32 chain = 0u;  // the objects this entry collected, linked through +0x10
            for (s32 bit = 0; bit < count; ++bit) {
                if (get_bit(rt, entry_text, bit) == 0u) continue;
                for (u32 item = word(rt, word(rt, self + 4u) + static_cast<u32>(bit) * 4u); item != 0u;
                     item = word(rt, item + 0xCu)) {
                    const u32 object = word(rt, item + 4u);
                    const u32 reference = word(rt, 0x08D694D4u + 4u);
                    if (object == reference) continue;
                    if (object != 0u && reference != 0u) {
                        const u32 mine = call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
                        const u32 theirs = call_indirect(rt, ctx, word(rt, word(rt, reference) + 8u), {reference});
                        if (mine == theirs) {
                            const u32 filtered =
                                call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object, reference});
                            if (filtered != 0u) continue;
                        }
                    }
                    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object}) == 0u) continue;

                    // Every chain item whose object is that listener gets the bit too (the walk does not stop at the
                    // first match), and then a fresh chain item for the listener itself is always built.
                    for (u32 probe = chain; probe != 0u; probe = word(rt, probe + 0x10u)) {
                        const u32 held = word(rt, probe + 4u);
                        bool same = held == object;
                        if (!same && held != 0u && object != 0u) {
                            const u32 mine = call_indirect(rt, ctx, word(rt, word(rt, held) + 8u), {held});
                            const u32 theirs = call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
                            same = mine == theirs &&
                                   call_indirect(rt, ctx, word(rt, word(rt, held) + 0xCu), {held, object}) != 0u;
                        }
                        if (same) or_bit(rt, word(rt, probe + 8u), static_cast<s32>(word(rt, item + 8u)));
                    }
                    const u32 node = call(rt, ctx, 0x08B62344u, {0x14u});
                    put(rt, node, 0x08CDA8F8u);
                    put(rt, node + 4u, object);
                    if (object != 0u) put(rt, object + 4u, word(rt, object + 4u) + 1u);
                    const s32 chain_bytes = static_cast<s32>(word(rt, self + 0x10u)) / 8 + 1;
                    put(rt, node, 0x08CDA8E8u);
                    put(rt, node + 8u, 0u);
                    put(rt, node + 0xCu, static_cast<u32>(chain_bytes));
                    if (chain_bytes > 0) {
                        const u32 bitset = call(rt, ctx, 0x08B6461Cu, {static_cast<u32>(chain_bytes)});
                        put(rt, node + 8u, bitset);
                        zero_bytes(rt, bitset, chain_bytes);
                    }
                    put(rt, node + 0x10u, chain);
                    chain = node;
                    or_bit(rt, word(rt, node + 8u), static_cast<s32>(word(rt, item + 8u)));
                }
            }
            // The chain backwards: one 16-byte node per collected object, linked at the entry's +0xC as well.
            const u32 chain_default = word(rt, 0x08CB6180u);
            for (u32 item = chain; item != 0u; item = word(rt, item + 0x10u)) {
                const u32 object = call(rt, ctx, 0x08B62344u, {0x10u});
                put(rt, object + 4u, 0u);
                put(rt, object + 8u, 0u);
                put(rt, object + 0xCu, 0u);
                put(rt, object, chain_default);
                if (object != item) {
                    const u32 held = word(rt, item + 4u);
                    put(rt, object + 4u, held);
                    if (held != 0u) put(rt, held + 4u, word(rt, held + 4u) + 1u);
                }
                call(rt, ctx, 0x08B37D8Cu, {self, item + 8u});
                put(rt, object + 8u, call(rt, ctx, 0x08B37E30u, {self, item + 8u}));
                const u32 at = word(rt, entries) + offset;
                put(rt, object + 0xCu, word(rt, at + 0xCu));
                put(rt, at + 0xCu, object);
            }
        }

        call(rt, ctx, 0x08C512F4u, {frame.at(0x44u), word(rt, frame.at(0x4Cu))});
        call(rt, ctx, 0x08C52288u, {frame.at(0x20u)});
    }
    if (word(rt, frame.at(0x18u)) != 0u) call(rt, ctx, 0x08B61FC0u, {word(rt, frame.at(0x18u))});
    ctx.gpr[2] = word(rt, frame.at(0x64u));
}

} // namespace
} // namespace big_08B3D4B8
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_08B3D4B8::name, gt::ReturnKind::kind)
BIG11(0x08B3D4B8u, func_08B3D4B8, Word);
