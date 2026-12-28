// Functions that share the helpers of this file.
#include "gt/types/08B6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reduces an angle-like double (low, high words) by quadrant, optionally swapping sine/cosine.
// `swapped` selects the order in which the two components are returned.
u64 reduce_quadrant(Game &game, u32 low, u32 high, bool swapped) {
    const u32 magnitude = high & 0x7FFFFFFFu;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B6975C_2, local_0, 0u);
    if (magnitude <= 0x3FE921FBu) {
        if (swapped) return func_08B6D284(game, low, high, 0u, 0u, 0u);
        return func_08B6C158(game, low, high, 0u, 0u);
    }
    if (magnitude > 0x7FEFFFFFu) return func_08B712B0(game, low, high, low, high);
    const u32 kind = func_08B6975C(game, low, high, &local_0) & 3u;
    const u32 a = local_0.f0;
    const u32 b = local_0.f4;
    const u32 c = local_0.f8;
    const u32 d = local_0.fC;
    if (!swapped) {
        if (kind == 0u) return func_08B6C158(game, a, b, c, d);
        if (kind == 1u) return func_08B6D284(game, a, b, c, d, 1u) ^ 0x8000000000000000ull;
        if (kind == 2u) return func_08B6C158(game, a, b, c, d) ^ 0x8000000000000000ull;
        return func_08B6D284(game, a, b, c, d, 1u);
    }
    if (kind == 0u) return func_08B6D284(game, a, b, c, d, 1u);
    if (kind == 1u) return func_08B6C158(game, a, b, c, d);
    if (kind == 2u) return func_08B6D284(game, a, b, c, d, 1u) ^ 0x8000000000000000ull;
    return func_08B6C158(game, a, b, c, d) ^ 0x8000000000000000ull;
}

} // namespace

// Computes the reduced quadrant pair for (low, high) with the components in normal order.
GT_FUNCTION(0x08B65CB4u, func_08B65CB4, DoubleWord, (Game &game, u32 low, u32 high)) {
    return reduce_quadrant(game, low, high, false);
}

// Computes the reduced quadrant pair for (low, high) with the components swapped.
GT_FUNCTION(0x08B65DE0u, func_08B65DE0, DoubleWord, (Game &game, u32 low, u32 high)) {
    return reduce_quadrant(game, low, high, true);
}

} // namespace gt::game
