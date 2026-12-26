// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 trunc_word(float value) {
    if (!(value < 2147483648.0f)) return 0x7FFFFFFFu;
    if (value <= -2147483648.0f) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(value));
}

} // namespace

// ---------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------
// 0x0891EE68 (a0 = output, a1 = the pose state, a2 = flag byte): a small state machine on state[0x21C].
// 0: progress = state[0x218] / 180; when state[0x224] is negative it is cleared, a random half is drawn
// (0x08B1ED60(0x08CF28A8), 0x08B1EFF8 of it, doubled, truncated) and kept at state[0x228] (or 1 with the flag,
// which also makes the 180 check use the elapsed time again); 180 <= elapsed then clears state[0x220] and bumps
// the state. 1: 0x220/0xC0 set once, progress = (elapsed - 180) / 120, 0x224 = 1 and, at 300, state 2.
// 2: 0x220/0xC0 set once, progress = (elapsed - 300) / 180, 0x224 = 2 and, at 480, 0x089281E4(state[0x1E0], 3)
// then state 3. Any other state: progress 0. Progress is capped at 1, the 0x48-byte table entry
// (0x08CF22A4 when state[0x228] == 1, else 0x08CF237C, at 0x48 * state[0x224]) is copied to the frame and
// 0x0891E2A8(output, state, frame, progress) runs; v0 = output.
GT_FUNCTION(0x0891EE68u, func_0891EE68, Void, (Game &game, u32 output, u32 state, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x80u);
    float progress = 0.0f;
    const u32 mode = word(game, state + 0x21Cu);
    if (mode == 1u) {
        if (word(game, state + 0x220u) == 0u) {
            put8(game, state + 0xC0u, 1u);
            put(game, state + 0x220u, 1u);
        }
        const float elapsed = float_at(game, state + 0x218u);
        progress = (elapsed - 180.0f) / 120.0f;
        put(game, state + 0x224u, mode);
        if (300.0f <= elapsed) {
            put(game, state + 0x21Cu, 2u);
            put(game, state + 0x220u, 0u);
        }
    } else if (mode == 2u) {
        if (word(game, state + 0x220u) == 0u) {
            put(game, state + 0x220u, 1u);
            put8(game, state + 0xC0u, 1u);
        }
        const float elapsed = float_at(game, state + 0x218u);
        progress = (elapsed - 300.0f) / 180.0f;
        put(game, state + 0x224u, mode);
        if (480.0f <= elapsed) {
            func_089281E4(game, word(game, state + 0x1E0u), 3u);
            put(game, state + 0x220u, 0u);
            put(game, state + 0x21Cu, word(game, state + 0x21Cu) + 1u);
        }
    } else if (mode != 0u) {
        progress = 0.0f;
    } else {
        const float elapsed = float_at(game, state + 0x218u);
        const s32 pending = signed_of(word(game, state + 0x224u));
        progress = elapsed / 180.0f;
        if (pending < 0) {
            put(game, state + 0x224u, 0u);
            const u32 seed = func_08B1ED60(game, 0x08CF28A8u);
            float drawn = func_08B1EFF8(game, seed);
            drawn = drawn + drawn;
            const u32 truncated = trunc_word(drawn);
            put(game, state + 0x228u, truncated);
            if (flag != 0u) {
                put(game, state + 0x228u, 1u);
            }
        }
        put(game, state + 0x224u, 0u);
        if (180.0f <= elapsed) {
            put(game, state + 0x220u, 0u);
            put(game, state + 0x21Cu, word(game, state + 0x21Cu) + 1u);
        }
    }
    if (1.0f < progress) progress = 1.0f;
    const u32 table = word(game, state + 0x228u) == 1u ? 0x08CF22A4u : 0x08CF237Cu;
    const u32 entry = table + word(game, state + 0x224u) * 0x48u;
    const u32 buffer = frame.at(0u);
    for (u32 offset = 0u; offset != 0x48u; offset += 4u) put(game, buffer + offset, word(game, entry + offset));
    func_0891E2A8(game, output, state, buffer, progress);
}

} // namespace gt::game
