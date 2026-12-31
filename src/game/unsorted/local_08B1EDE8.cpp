// Functions that share the helpers of this file.
#include "gt/globals/08C93.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 mt_twist(u32 upper, u32 lower, u32 far, u32 seed0, u32 seed1) {
    const u32 y = (upper & 0x80000000u) | (lower & 0x7FFFFFFFu);
    const u32 mag = (y & 1u) ? seed1 : seed0;
    return far ^ (y >> 1) ^ mag;
}

} // namespace

GT_FUNCTION(0x08B1EDE8u, regenerate_twister_state, Void, (Game &game, Ptr<Object_08B1EDE8> state)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 seed0 = g_twister_seed0;
    const u32 seed1 = g_twister_seed1;
    local_0 = seed0;
    local_4 = seed1;
    for (u32 k = 0; k < 0xE3u; ++k) {
        state->state[k] = mt_twist(state->state[k], state->state[k + 1u], state->state[k + 397u], seed0, seed1);
    }
    for (u32 k = 0; k < 0x18Cu; ++k) {
        state->state[k + 227u] = mt_twist(state->state[k + 227u], state->state[k + 228u], state->state[k], seed0, seed1);
    }
    const u32 upper = state->state[623u];
    const u32 lower = state->state[0u];
    state->state[623u] = mt_twist(upper, lower, state->state[396u], seed0, seed1);
    state->index = 0u;
}

} // namespace gt::game
