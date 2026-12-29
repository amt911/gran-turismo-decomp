// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Applies the constant-mode setup selected by the global mode word at 0x08C96698 to `input`, returning the base result or the
// value from func_08B71EC8.
float apply_constant_mode(Game &game, float input) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    const float base = func_08B6B238(game, input);
    const u32 mode = g_08C96698;
    if (mode == 0xFFFFFFFFu) return base;
    if (func_08B6ECB0(game, input) != 0u || !(input <= 0.0f)) return base;
    local_4 = text_08CB5E6C;
    local_20 = 0u;
    const u64 value = func_08B70F28(game, input);
    const u32 low = static_cast<u32>(value);
    const u32 high = static_cast<u32>(value >> 32);
    local_8 = low;
    local_C = high;
    local_10 = low;
    local_14 = high;
    if (mode == 0u) {
        local_18 = g_08CB6610;
        local_1C = g_08CB6614;
    } else {
        local_18 = g_08C96690;
        local_1C = g_08C96694 ^ 0x80000000u;
    }
    u32 code = 0u;
    if (input != 0.0f) {
        local_0 = 1u;
        if (mode == 2u) code = 0x21u;
    } else {
        local_0 = 2u;
        if (mode == 2u) code = 0x22u;
    }
    if (code == 0u && func_08B6E524(game) == 0u) code = 0x21u;
    if (code != 0u) put(game, func_08B77D40(game), code);
    if (local_20 != 0u) {
        const u32 sink = func_08B77D40(game);
        put(game, sink, local_20);
    }
    return func_08B71EC8(game, local_18, local_1C);
}

} // namespace

// Sets the constant mode for the float `input` via apply_constant_mode and returns the resulting float.
GT_FUNCTION(0x08B6759Cu, func_08B6759C, Float, (Game &game, float input)) {
    return apply_constant_mode(game, input);
}

} // namespace gt::game
