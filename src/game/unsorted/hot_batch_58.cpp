// Hot batch 58: more small functions the four pad routes call thousands of times (call probe as in batch 57, plus the
// shape clusters of tools.shapes): the same families — float vector helpers, pair-returning shims, display-list writers
// of the graphics library, object helpers — and the map lookups of the C++ runtime (std::map lower_bound / find with
// 32-bit keys, 13 instances in two shapes). The graphics library's state block and display list are described in
// hot_batch_57.cpp. Written from the asm; the generated code was only a reading aid.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_58 {
namespace {

using namespace gt::game::hot;

// Appends `count` words to the display list.
void append(psprecomp::Runtime &rt, std::uint32_t first, std::uint32_t second = 0u, bool two = false) {
    const std::uint32_t list = word(rt, kGuListPointer);
    put(rt, list, first);
    if (two) put(rt, list + 4u, second);
    put(rt, kGuListPointer, list + (two ? 8u : 4u));
}

} // namespace

// --- Pair shims: (v0, v1) = (a0, a1) ----------------------------------------------------------------------------

// --- Vectors of floats ------------------------------------------------------------------------------------------

// func_08BAC428(d3, a3, b3) / func_08C46658(d4, a4, b4) / func_08B4AC30(d2, a2, b2): d = a - b.
void sub_components(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t count) {
    for (std::uint32_t i = 0; i < count; ++i) put_float(rt, ctx.gpr[4] + 4u * i, float_at(rt, ctx.gpr[5] + 4u * i) - float_at(rt, ctx.gpr[6] + 4u * i));
}
// --- Small objects --------------------------------------------------------------------------------------------

// func_08C53CDC(delta, p*) / func_08C53CC4: *p += delta unless it is 0 (v0 = the old word).
void add_unless_zero(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t old = word(rt, ctx.gpr[5]);
    ctx.gpr[2] = old;
    ctx.gpr[3] = old + ctx.gpr[4];
    if (old != 0u) put(rt, ctx.gpr[5], old + ctx.gpr[4]);
}
// --- std::map lookups with 32-bit keys: nodes {left +8, right +12, key +16}, the header at tree + 4, root at +8 ---

std::uint32_t lower_bound(psprecomp::Runtime &rt, std::uint32_t tree, std::uint32_t key, bool is_signed) {
    std::uint32_t result = tree + 4u;
    for (std::uint32_t node = word(rt, tree + 8u); node != 0u;) {
        const std::uint32_t node_key = word(rt, node + 16u);
        const bool less = is_signed ? static_cast<std::int32_t>(node_key) < static_cast<std::int32_t>(key) : node_key < key;
        if (less) {
            node = word(rt, node + 12u);
        } else {
            result = node;
            node = word(rt, node + 8u);
        }
    }
    return result;
}
// lower_bound(*key) for func_08BFE7D0, func_08C25AF4, func_08C1D250, func_08BF9104, func_08C009CC (unsigned keys).
void tree_lower_bound(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // an empty tree is end() without reading the key, as the original (synthetic cases: a bad key pointer faulted here only)
    if (word(rt, ctx.gpr[4] + 8u) == 0u) {
        ctx.gpr[2] = ctx.gpr[4] + 4u;
        return;
    }
    ctx.gpr[2] = lower_bound(rt, ctx.gpr[4], word(rt, ctx.gpr[5]), false);
}
// find(*key): the lower bound when the key is not less than its node's, else end().
std::uint32_t find(psprecomp::Runtime &rt, std::uint32_t tree, std::uint32_t key_address, bool is_signed) {
    const std::uint32_t end = tree + 4u;
    if (word(rt, tree + 8u) == 0u) return end;  // empty: the original never reads the key
    const std::uint32_t key = word(rt, key_address);
    const std::uint32_t candidate = lower_bound(rt, tree, key, is_signed);
    if (candidate == end) return end;
    const std::uint32_t node_key = word(rt, candidate + 16u);
    const bool less = is_signed ? static_cast<std::int32_t>(key) < static_cast<std::int32_t>(node_key) : key < node_key;
    return less ? end : candidate;
}
// func_08C25C78, func_08C0080C, func_08C27D74, func_08C1D288, func_08C0EDF0, func_08C27D1C, func_08C1D1AC (unsigned keys).
void tree_find(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = find(rt, ctx.gpr[4], ctx.gpr[5], false); }
// func_08C1ECC0 (signed keys).
void tree_find_signed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = find(rt, ctx.gpr[4], ctx.gpr[5], true); }

// --- The graphics library (state at 0x08D6CE00; see hot_batch_57.cpp) ----------------------------------------------

} // namespace hot_batch_58
} // namespace gt::game

#define HOT58(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_58::name, gt::ReturnKind::kind)
HOT58(0x08BFE7D0u, tree_lower_bound, Word);
HOT58(0x08C25AF4u, tree_lower_bound, Word);
HOT58(0x08C1D250u, tree_lower_bound, Word);
HOT58(0x08BF9104u, tree_lower_bound, Word);
HOT58(0x08C009CCu, tree_lower_bound, Word);
HOT58(0x08C25C78u, tree_find, Word);
HOT58(0x08C0080Cu, tree_find, Word);
HOT58(0x08C27D74u, tree_find, Word);
HOT58(0x08C1D288u, tree_find, Word);
HOT58(0x08C0EDF0u, tree_find, Word);
HOT58(0x08C27D1Cu, tree_find, Word);
HOT58(0x08C1D1ACu, tree_find, Word);
HOT58(0x08C1ECC0u, tree_find_signed, Word);
#undef HOT58
