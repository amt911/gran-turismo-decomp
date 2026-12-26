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

} // namespace

// --- Pair shims: (v0, v1) = (a0, a1) ----------------------------------------------------------------------------

// --- Vectors of floats ------------------------------------------------------------------------------------------

// func_08BAC428(d3, a3, b3) / func_08C46658(d4, a4, b4) / func_08B4AC30(d2, a2, b2): d = a - b.
void sub_components(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t count) {
    for (std::uint32_t i = 0; i < count; ++i) put_float(rt, ctx.gpr[4] + 4u * i, float_at(rt, ctx.gpr[5] + 4u * i) - float_at(rt, ctx.gpr[6] + 4u * i));
}
// --- Small objects --------------------------------------------------------------------------------------------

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
// --- The graphics library (state at 0x08D6CE00; see hot_batch_57.cpp) ----------------------------------------------

} // namespace hot_batch_58
} // namespace gt::game

#define HOT58(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_58::name, gt::ReturnKind::kind)
#undef HOT58
