// Functions that share the helpers of this file.
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

struct Sides {
    float value[2];
    float sum[2];
};

enum class Band { AboveZeroNear, AboveZeroFar, BelowZeroNear, BelowZeroFar };

void apply_band(Sides &sides, float half, float blend, Band which) {
    const float plus = hot::psp_mul(blend, half + 1.0f);
    const float minus = hot::psp_mul(blend, 1.0f - half);
    switch (which) {
    case Band::AboveZeroNear:  // 0x089485D0: value0 = blend * (1 - half), clamp it at -1 after value1's edge.
        sides.value[0] = minus;
        sides.value[1] = plus;
        if (1.0f < sides.value[1]) {
            const float excess = sides.value[1] - 1.0f;
            sides.value[1] = 1.0f;
            sides.value[0] = sides.value[0] - excess;
        }
        if (sides.value[0] < -1.0f) sides.value[0] = -1.0f;
        break;
    case Band::AboveZeroFar:  // 0x08948664: the other way round.
        sides.value[0] = minus;
        sides.value[1] = plus;
        if (1.0f < sides.value[0]) {
            const float excess = sides.value[0] - 1.0f;
            sides.value[0] = 1.0f;
            sides.value[1] = sides.value[1] - excess;
        }
        if (sides.value[1] < -1.0f) sides.value[1] = -1.0f;
        break;
    case Band::BelowZeroNear:  // 0x08948904: value0 = blend * (half + 1), clamped at -1, then value1 at 0.
        sides.value[0] = plus;
        sides.value[1] = minus;
        if (sides.value[0] < -1.0f) {
            const float excess = sides.value[0] + 1.0f;
            sides.value[0] = -1.0f;
            sides.value[1] = sides.value[1] - excess;
        }
        if (0.0f < sides.value[1]) sides.value[1] = 0.0f;
        break;
    case Band::BelowZeroFar:  // 0x08948998: the other way round.
        sides.value[0] = plus;
        sides.value[1] = minus;
        if (sides.value[1] < -1.0f) {
            const float excess = sides.value[1] + 1.0f;
            sides.value[1] = -1.0f;
            sides.value[0] = sides.value[0] - excess;
        }
        if (0.0f < sides.value[0]) sides.value[0] = 0.0f;
        break;
    }
}

} // namespace

// 0x08948324 (a0 = object): per-frame update; a1 is not read. Returns the accessor's answer in v0, as the original leaves it.
GT_FUNCTION(0x08948324u, func_08948324, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x60u);
    const u32 state = word(game, object + 8u);
    const u32 unit = word(game, object + 0xCu) + 0x270u;

    const float scale = func_0895549C(game, object);
    const u32 mode = static_cast<u8>(static_cast<u8>(u8_at(game, (state + 0x5F9u))));
    put(game, state + 0x5F4u, 0u);
    const float target = mode == 3u ? float_at(game, state + 0x530u) : float_at(game, state + 0x534u);
    const float rate = func_08949128(game, object, target);
    const float facing = static_cast<float>(static_cast<s16>(static_cast<u16>(u16_at(game, (state + 0x58Eu)))));
    float blend = float_at(game, 0x08CF2EF4u);
    float side = hot::psp_mul(rate, facing);
    side = hot::psp_mul(side, std::bit_cast<float>(0x38DBC304u));

    constexpr float kOne = 1.0f;
    const float turn = func_08947E60(game, object);
    const float decay = kOne - blend;
    const float curve = float_at(game, 0x08CF2EA4u);
    const float divisor = float_at(game, 0x08CF2EA8u);
    side = side + hot::psp_mul(turn, curve);
    const float doubled = divisor + divisor;
    side = hot::psp_mul(side, blend);
    side = side / decay;
    blend = side / doubled;
    if (kOne < blend) {
        blend = kOne;
    } else if (blend < -kOne) {
        blend = -kOne;
    }
    const float curvature = func_08947BA4(game, object);
    const float eased = curvature + hot::psp_mul(kOne - curvature, float_at(game, 0x08CF2EF0u));
    if (eased < blend) blend = eased;

    const float drag = std::bit_cast<float>(0x3A832920u);
    const float dead_zone = std::bit_cast<float>(0x3E8E38E4u);
    u32 flagged[2] = {0u, 0u};
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 side_state = func_08955300(game, object, i);
        float sideways = float_at(game, side_state + 0x34u);
        if (sideways < 0.0f) sideways = -sideways;
        flagged[i] = sideways < dead_zone ? 0u : 1u;
        const u32 same = func_08955300(game, object, i);
        const float limit = float_at(game, 0x08CF2EECu);
        float slip = float_at(game, same + 0x98u);
        if (slip < 0.0f) slip = -slip;
        float scaled = hot::psp_mul(hot::psp_mul(sideways, slip), drag);
        if (limit < scaled) scaled = limit;
        func_08947C74(game, object, hot::psp_mul(scaled, scale));
    }

    const float spin = hot::psp_mul(float_at(game, unit + 0xA8u), std::bit_cast<float>(0x40C90FDBu));
    const float spun = hot::psp_mul(hot::psp_mul(spin, std::bit_cast<float>(0x411CCCCDu)), std::bit_cast<float>(0x44330CCDu));
    const float distance = spun / std::bit_cast<float>(0x4230851Eu);

    Sides sides{{blend, blend}, {0.0f, 0.0f}};
    if (0.0f < blend) {
        // 0x08948560: blend above zero.
        const float bound = hot::psp_mul(float_at(game, 0x08CF2EE8u), float_at(game, 0x08CF2EE4u));
        const float pressed = func_089481FC(game, object);
        float position = hot::psp_mul(pressed, float_at(game, 0x08CF2EE0u));
        const float released = func_089564D8(game, object);
        position = position - hot::psp_mul(released, float_at(game, 0x08CF2EDCu));
        const float band_width = float_at(game, 0x08CF2ED8u);
        if (0.0f < position) {
            position = position - band_width;
            if (!(position < 0.0f)) apply_band(sides, hot::psp_mul(position, 0.5f), blend, Band::AboveZeroNear);
        } else if (!(position < 0.0f)) {
            position = position + band_width;
            if (!(0.0f < position)) apply_band(sides, hot::psp_mul(position, 0.5f), blend, Band::AboveZeroFar);
        }
        // 0x089486C8: the lower clamp is -bound, the upper one bound (`f23` = bound).
        for (u32 i = 0u; i < 2u; ++i) {
            if (flagged[i] == 0u) {
                const u32 side_state = func_08955300(game, object, i);
                const float ratio = float_at(game, side_state + 0x34u);
                const float factor = hot::psp_mul(distance, float_at(game, 0x08CF2EA8u)) / ratio;
                float scaled = hot::psp_mul(sides.value[i], factor);
                sides.value[i] = scaled;
                if (ratio < 0.0f) {
                    scaled = -scaled;
                    sides.value[i] = scaled;
                }
                if (bound < scaled) {
                    scaled = bound;
                } else if (scaled < -bound) {
                    scaled = -bound;
                }
                float sum = hot::psp_mul(ratio, scaled) / distance;
                if (ratio < 0.0f) sum = -sum;
                sides.sum[i] = sum;
            } else if (!(float_at(game, state + 0x538u) == 0.0f)) {  // bc1fl: the stores run when it is NOT zero
                sides.sum[i] = 0.0f;
                sides.value[i] = bound;
            }
        }
        const float total = hot::psp_mul(scale, sides.sum[0] + sides.sum[1]);
        if (0.0f < total) {
            const float shrink = func_08947C04(game, object, total) / total;
            sides.value[1] = hot::psp_mul(shrink, sides.value[1]);
            sides.sum[0] = hot::psp_mul(sides.sum[0], shrink);
            sides.value[0] = hot::psp_mul(shrink, sides.value[0]);
            sides.sum[1] = hot::psp_mul(shrink, sides.sum[1]);
        }
        const float sum = (0.0f < sides.sum[0] ? sides.sum[0] : 0.0f) + (0.0f < sides.sum[1] ? sides.sum[1] : 0.0f);
        put_float(game, state + 0x5F4u, sum / float_at(game, 0x08CF2EA8u));
        if (static_cast<u8>(static_cast<u8>(u8_at(game, (state + 0x5F8u)))) == 0u) {
            sides.value[0] = -sides.value[0];
            sides.value[1] = -sides.value[1];
        }
        const u32 first = func_08955300(game, object, 0u);
        const float first_sum = float_at(game, first + 0x9Cu) + sides.value[0];
        const u32 second = func_08955300(game, object, 1u);
        put_float(game, first + 0x9Cu, first_sum);
        put_float(game, second + 0x9Cu, float_at(game, second + 0x9Cu) + sides.value[1]);
        return;  // v0 = `second`
    }

    // 0x08948894: blend at or below zero.
    const float bound = hot::psp_mul(float_at(game, 0x08CF2EE8u), float_at(game, 0x08CF2ED4u));
    const float pressed = func_089481FC(game, object);
    float position = hot::psp_mul(pressed, float_at(game, 0x08CF2ED0u));
    const float released = func_089564D8(game, object);
    position = position - hot::psp_mul(released, float_at(game, 0x08CF2ECCu));
    const float band_width = float_at(game, 0x08CF2EC8u);
    if (0.0f < position) {
        position = position - band_width;
        if (!(position < 0.0f)) apply_band(sides, hot::psp_mul(position, 0.5f), blend, Band::BelowZeroNear);
    } else if (!(position < 0.0f)) {
        position = position + band_width;
        if (!(0.0f < position)) apply_band(sides, hot::psp_mul(position, 0.5f), blend, Band::BelowZeroFar);
    }
    // 0x089489FC: the same shape with -bound / bound as the clamp and the per-side value added at +0x9C.
    for (u32 i = 0u; i < 2u; ++i) {
        float value = sides.value[i];
        if (flagged[i] == 0u) {
            const u32 side_state = func_08955300(game, object, i);
            const float ratio = float_at(game, side_state + 0x34u);
            float scaled = hot::psp_mul(value, hot::psp_mul(distance, float_at(game, 0x08CF2EA8u)) / ratio);
            if (ratio < 0.0f) scaled = -scaled;
            if (scaled < -bound) {
                value = -bound;
            } else if (bound < scaled) {
                value = bound;
            } else {
                value = scaled;
            }
        }
        if (static_cast<u8>(static_cast<u8>(u8_at(game, (state + 0x5F8u)))) == 0u) value = -value;
        const u32 side_state = func_08955300(game, object, i);
        put_float(game, side_state + 0x9Cu, value + float_at(game, side_state + 0x9Cu));
    }
}

} // namespace gt::game
