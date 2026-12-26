// Structured rewrites of functions from 088CED68 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clears the listed words of the object at a0 (+0xA8..+0xE4) and the ten words at a0 + 0xEC + 4i; v0 ends at a0 + 0x28.
GT_FUNCTION(0x088CED68u, func_088CED68, Word, (Game &game, u32 self)) {
    for (const u32 offset : {0xA8u, 0xACu, 0xB0u, 0xB4u, 0xB8u, 0xBCu, 0xC0u, 0xC4u, 0xCCu, 0xD0u, 0xD4u, 0xDCu, 0xE0u, 0xE4u}) {
        put(game, self + offset, 0u);
    }
    for (u32 i = 0u; i < 10u; ++i) put(game, self + 0xECu + 4u * i, 0u);
    return self + 4u * 10u;
}

// Looks up the record of the object at a0 (pointer at +0, index at +0x10) with 0x088DA788; returns 1 when the
// record's words +0x14 and +0x18 are equal and its float at +0xC minus the one at +0 does not exceed 20.0f.
GT_FUNCTION(0x088CF108u, func_088CF108, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 record = func_088DA788(game, word(game, self), word(game, self + 0x10u));
    if (word(game, record + 0x14u) != word(game, record + 0x18u)) {
        return 0u;
    }
    const float start = float_at(game, record);
    const float end = float_at(game, record + 0xCu);
    const float limit = float_of(0x41A00000u);
    const bool too_far = limit < end - start;
    return too_far ? 0u : 1u;
}

// Returns min(a1 + a2, 999999).
GT_FUNCTION(0x088CF2CCu, func_088CF2CC, Word, (Game &, u32, u32 a1, u32 a2)) {
    const u32 sum = a1 + a2;
    const u32 limit = 0xF423Fu;
    return signed_of(sum) < signed_of(limit) ? sum : limit;
}

// Normalises the float argument by the float at a0+0x150 into [0, 1.2], returning 0.0f below zero and 1.0f above 1.2.
GT_FUNCTION(0x088CF4F8u, func_088CF4F8, Float, (Game &game, u32 self, float f0)) {
    const float scale = float_at(game, self + 0x150u);
    const float limit = float_of(0x3F99999Au);
    if (!(0.0f < scale)) {
        return 0.0f;
    }
    const float value = f0 / scale;
    if (limit < value) {
        return 1.0f;
    }
    if (value < 0.0f) {
        return 0.0f;
    }
    return value / limit;
}

// Interpolates the float at a0+0x58 over the signed index at +0xC0 between the bounds at +0x4C/+0x4E (values +0x54/+0x58)
// and below the lower bound from +0x50 with a step of 1.0 per index down to the minimum at +0x4A.
GT_FUNCTION(0x088CF8B0u, func_088CF8B0, Float, (Game &game, u32 self)) {
    const s32 index = s32_at(game, self + 0xC0u);
    const s32 high = s16_at(game, self + 0x4Eu);
    if (index >= high) {
        return float_at(game, self + 0x58u);
    }
    const s32 low = s16_at(game, self + 0x4Cu);
    if (index >= low) {
        const float base = float_at(game, self + 0x54u);
        const float end = float_at(game, self + 0x58u);
        const float fraction = static_cast<float>(index - low);
        const float span = static_cast<float>(high - low);
        return base + (end - base) * fraction / span;
    }
    const s32 minimum = s16_at(game, self + 0x4Au);
    if (minimum < index) {
        const float base = float_at(game, self + 0x50u);
        const float end = float_at(game, self + 0x54u);
        const float fraction = static_cast<float>(index - minimum);
        const float span = static_cast<float>(low - minimum);
        return base + (end - base) * fraction / span;
    }
    const float base = float_at(game, self + 0x50u);
    const float fraction = static_cast<float>(index);
    const float span = static_cast<float>(minimum);
    return 1.0f + (base - 1.0f) * fraction / span;
}

// Returns the word at a0+0xB0 unless +0x9C is set and the mode at +0x12C is neither 2 nor 3; then tail-calls 0x088CFA28.
GT_FUNCTION(0x088CFA54u, func_088CFA54, Word, (Game &game, u32 self)) {
    if (word(game, self + 0x9Cu) != 0u) {
        const u32 mode = word(game, self + 0x12Cu);
        if (mode != 3u && mode != 2u) {
            return func_088CFA28(game, self);
        }
    }
    return word(game, self + 0xB0u);
}

// Copies the 16 floats at a0 to a0+0x40, then tail-calls 0x088D04FC(a0 + 0x90, a0 + 0x88).
GT_FUNCTION(0x088D0590u, func_088D0590, Void, (Game &game, u32 self)) {
    for (u32 i = 0u; i < 0x10u; ++i) {
        put_float(game, self + 0x40u + i * 4u, float_at(game, self + i * 4u));
    }
    func_088D04FC(game, self + 0x90u, self + 0x88u);
}

// Fills the word at a0+0x7C and the two 16-word tables at a0+0x80 and a0+0x144 with 0x481907FF.
GT_FUNCTION(0x088D07C0u, func_088D07C0, Void, (Game &game, u32 self)) {
    const u32 value = 0x481907FFu;
    put(game, self + 0x7Cu, value);
    for (u32 i = 0u; i < 16u; ++i) {
        put(game, self + 0x80u + i * 4u, value);
        put(game, self + 0x144u + i * 4u, value);
    }
}

} // namespace gt::game
