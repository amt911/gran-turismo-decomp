// Structured rewrites of functions from 0894FE10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894FE10 {

using namespace gt::game::structured;

namespace {

// The gain curve shared by the two saturating blocks of 0x0894FE10: below the table's `limit` offset the result is 1;
// above it a ramp between the two table bounds, subtracted from 1 when the mode word is non-zero (clamped at 0) or
// added to 1 and capped at 2 otherwise. The curve lives in the float table at 0x08CF2F54.
static float gain_curve_559(Runtime &rt, float extent, u32 limit_offset, u32 mode_offset, u32 high_offset) {
    const float limit = float_at(rt, 0x08CF2F54u + limit_offset);
    if (!(limit < extent)) return 1.0f;
    const float high = float_at(rt, 0x08CF2F54u + high_offset);
    if (word(rt, 0x08CF2F54u + mode_offset) != 0u) {
        const float ramp = 1.0f - (extent - limit) / (high - limit);
        return ramp < 0.0f ? 0.0f : ramp;
    }
    const float ramp = (extent - limit) / (high - limit) + 1.0f;
    return 2.0f < ramp ? 2.0f : ramp;
}

} // namespace

} // namespace st_0894FE10
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0894FE10;

// Reads the mode byte at (self+0xC)+0x280, runs self's time / count / two float getters, sets *state (t0) to 1 when
// non-null, and picks three byte flags (a1, a2, a3) from windows of the time and the floats. Returns 1.
GT_FUNCTION(0x08950438u, func_08950438, Word, (Game &game, u32 self, u32 flag_a, u32 flag_b, u32 flag_c, u32 state)) {
    Frame frame(game, 0x40u);

    const u32 block = word(game, self + 0x0Cu) + 0x270u;
    const s32 time = signed_of(func_08949E8C(game, self));
    const u32 mode = u8_at(game, block + 0x10u);
    const u32 count = func_0895534C(game, self);
    const float first = func_08955960(game, self);
    const float second = func_0895596C(game, self);

    if (state != 0u) put(game, state, 1u);

    u32 window = (1u << 16) | 0x869Fu;
    if (count != 0u && mode != count && func_08955760(game, self) != 0u)
        window = func_0895DD1C(game, self, count);

    const bool small = signed_of(count) < 2;
    u32 threshold;
    if (!small) {
        threshold = func_0895DCB8(game, self, count);
    } else if (count != 1u) {
        threshold = 0xFFFE7961u;
    } else {
        if (signed_of(window - 0x3E8u) < time && 0.2f < first) put8(game, flag_a, count);
        if (time < static_cast<s32>(0xFFFE7579u)) put8(game, flag_b, 1u);
        return 1u;
    }

    if (signed_of(window - 0x12Cu) < time && 0.7f < first) put8(game, flag_a, 1u);
    if (0.0f < first) {
        if (time < signed_of(threshold)) put8(game, flag_b, 1u);
    } else if (second == 0.0f) {
        if (time < signed_of(threshold + 0x1F4u)) put8(game, flag_b, 1u);
    } else {
        if (time < signed_of(threshold + 0x3E8u)) put8(game, flag_b, 1u);
        if (!small) put8(game, flag_c, 1u);
    }
    return 1u;
}

// Classifies a car's drivetrain from bytes +0x128 / +0x129 of self (a0) into *a1 (returned), *a2, *a3 and *t0, with two
// factors: *t1 (percent byte +0x12A, adjusted per class) and *t2 (g = 9.8 * 10 * byte +0x12B, or a default).
GT_FUNCTION(0x089515C4u, func_089515C4, Void, (Game &game, u32 self, u32 kind, u32 flag, u32 driven, u32 mode, u32 factor, u32 weight)) {
    Frame frame(game, 0x10u);
    const float g = 9.8f;
    const auto weight_from = [&](u32 fallback) {
        u32 value = u8_at(game, self + 0x12Bu);
        if (value == 0u) value = fallback;
        put_float(game, weight, static_cast<float>(signed_of(value * 10u)) * g);
    };
    put8(game, kind, 1u);
    put8(game, flag, 0u);
    put8(game, driven, 0u);
    put8(game, mode, 0u);
    put(game, factor, 0u);
    put(game, weight, 0u);
    const u32 outer = u8_at(game, self + 0x128u);
    if (outer == 1u) {
        put8(game, kind, 1u);
        put8(game, driven, 0u);
    } else if (outer == 2u) {
        put_float(game, factor, static_cast<float>(u8_at(game, self + 0x12Au)) * 0.01f);
        put8(game, driven, 1u);
        switch (u8_at(game, self + 0x129u)) {
        case 0u:
            put8(game, kind, 2u);
            put8(game, driven, 0u);
            put8(game, mode, 2u);
            break;
        case 2u:
            put8(game, kind, 4u);
            put8(game, mode, 1u);
            if (!(u8_at(game, self + 0x12Au) < 0x32u)) put_float(game, factor, 1.0f);
            weight_from(8u);
            break;
        case 3u: {
            put8(game, kind, 5u);
            put8(game, mode, 2u);
            put_float(game, factor, float_at(game, factor) * 0.36f);
            const u32 six = u8_at(game, self + 0x158u) == 6u ? 1u : 0u;
            put8(game, flag, six);
            const float share = static_cast<float>(u8_at(game, 0x08CDE0E4u + six)) / 100.0f;
            const float mass = static_cast<float>(signed_of(u8_at(game, 0x08CDE0E0u + six) * 10u)) * g;
            put_float(game, factor, share * float_at(game, factor));
            put_float(game, weight, mass);
            break;
        }
        case 4u: {
            put8(game, kind, 6u);
            put8(game, mode, 1u);
            const float angle = float_at(game, factor);
            if (!(angle == 0.0f))
                put_float(game, factor, 1.0f / (angle * 100.0f * 0.017453292f));
            weight_from(15u);
            break;
        }
        case 5u:
            put8(game, kind, 7u);
            put8(game, mode, 2u);
            func_089475F0(game);
            break;
        case 6u:
            put8(game, kind, 9u);
            put8(game, driven, 0u);
            put8(game, mode, 1u);
            break;
        case 7u:
            put8(game, kind, 8u);
            put8(game, mode, 2u);
            break;
        case 8u:
            put8(game, kind, 10u);
            put8(game, mode, 2u);
            put_float(game, weight, static_cast<float>(u8_at(game, self + 0x12Bu)) * g);
            break;
        case 9u:
            put8(game, kind, 11u);
            put8(game, driven, 0u);
            put8(game, mode, 1u);
            weight_from(15u);
            break;
        default:
            put8(game, kind, 3u);
            put8(game, mode, 2u);
            break;
        }
    } else if (outer < 5u) {
        put8(game, kind, 0u);
        put8(game, driven, 1u);
    }
}

// a0 = object: 0x0894D074(*a0) decides; when it answers 0, 0x08945ECC(a0). f0 = +0 either way.
GT_FUNCTION(0x089556F4u, func_089556F4, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_0894D074(game, word(game, self));
    if (answer == 0u) func_08945ECC(game, self);
    return 0.0f;
}

} // namespace gt::game
