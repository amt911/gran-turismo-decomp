// Functions that share the helpers of this file.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

// Runs a track's events until its time runs out: reads each delta, dispatches the event and advances the clock.
GT_FUNCTION(0x08AE5FF8u, func_08AE5FF8, Word, (Game &game, u32 player, u32 track, s32 step, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    u32 result = 0u;
    const Frame frame(game, 0x20u);
    const auto read_delta = [&]() {
        u32 total = 0u;
        u32 byte;
        do {
            byte = call_pointer(game, word(game, track + 0x34u), {track, track, static_cast<u32>(step), a3, a4, a5, a6, a7}).v0;
            total = (total << 7u) | (byte & 0x7Fu);
        } while ((byte & 0x80u) != 0u);
        return static_cast<s32>(total);
    };
    const auto add_delta = [&](s32 delta) {
        const float scaled = hot::psp_mul(static_cast<float>(delta), float_at(game, track + 0x50u));
        const u32 clock = word(game, track + 0x4Cu);
        put(game, track + 0x4Cu, clock + static_cast<u32>(trunc_w_s(scaled)));
    };
    if (word(game, track + 0x40u) == word(game, track + 0x48u)) {
        const s32 delta = read_delta();
        if (delta > 0) add_delta(delta);
    }
    s32 events = 0;
    for (;;) {
        const u32 state = u8_at(game, track + 0x55u);
        if (static_cast<s8>(state) != 0) break;
        if (static_cast<s32>(word(game, track + 0x4Cu)) > 0) break;
        if (static_cast<s32>(call_pointer(game, word(game, track + 0x38u), {track}).v0) <= 0) break;
        if (events >= 0x4000) break;
        if ((result = func_08AE5D60(game, player, track, 1u)) == 0u) return result;
        if (u8_at(game, track + 0x55u) == 0u) {
            const s32 delta = read_delta();
            if (delta > 0) add_delta(delta);
        }
        ++events;
    }
    if (events >= 0x4000) {
        if ((word(game, 0x08CDFB3Cu) & 1u) == 0u) {
            put8(game, track + 0x55u, 1u);
            return 1u;
        }
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9145Cu, 0x9D4u, 0x08C916D8u);
        low_word_before(game, 1u);
        put8(game, track + 0x55u, 1u);
        return 1u;
    }
    if (static_cast<s32>(call_pointer(game, word(game, track + 0x38u), {track}).v0) <= 0) {
        put8(game, track + 0x55u, 1u);
        return 1u;
    }
    const u32 clock = word(game, track + 0x4Cu) - static_cast<u32>(step);
    put(game, track + 0x4Cu, clock);
    return clock;
}

} // namespace gt::game
