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

} // namespace
} // namespace big_08B3D4B8
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_08B3D4B8::name, gt::ReturnKind::kind)
