// Functions that share the helpers of this file.
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline float quiet_nan(float value) {
    return std::bit_cast<float>(std::bit_cast<u32>(value) | 0x00400000u);
}
inline float ordered_add(float left, float right) {
    if (std::isnan(left)) return quiet_nan(left);
    if (std::isnan(right)) return quiet_nan(right);
    return left + right;
}
inline float ordered_sub(float left, float right) {
    if (std::isnan(left)) return quiet_nan(left);
    if (std::isnan(right)) return quiet_nan(right);
    return left - right;
}
inline float ordered_div(float left, float right) {
    if (std::isnan(left)) return quiet_nan(left);
    if (std::isnan(right)) return quiet_nan(right);
    return left / right;
}
inline float ordered_mul(float left, float right) {
    if ((std::isinf(left) && right == 0.0f) || (std::isinf(right) && left == 0.0f))
        return std::bit_cast<float>(0x7FC00000u);
    if (std::isnan(left)) return quiet_nan(left);
    if (std::isnan(right)) return quiet_nan(right);
    return left * right;
}
inline float ordered_add_right(float left, float right) {
    if (std::isnan(right)) return quiet_nan(right);
    if (std::isnan(left)) return quiet_nan(left);
    return left + right;
}
inline float ordered_mul_right(float left, float right) {
    if ((std::isinf(left) && right == 0.0f) || (std::isinf(right) && left == 0.0f))
        return std::bit_cast<float>(0x7FC00000u);
    if (std::isnan(right)) return quiet_nan(right);
    if (std::isnan(left)) return quiet_nan(left);
    return left * right;
}

} // namespace

// Copies the source's 0x34 bytes into the state, then integrates it for min(count, 300 * table byte) steps in chunks of
// (steps + 25) / 50: velocities at +8 / +0xC step along +0x14 / +0x18 scaled by the chunk rate, position at +0x10 advances by
// rate * (+0x1C); until the chunk index passes `segment` the block rotates by its heading via two 0x08B498AC evaluations.
GT_FUNCTION(0x08959704u, func_08959704, Void, (Game &game, u32 object, u32 state, u32 source, u32 count_word)) {
    Frame frame(game, 0x50u);
    const s32 count = static_cast<s32>(count_word);
    const float total_span = ordered_mul(static_cast<float>(count), std::bit_cast<float>(0x39AEC33Fu));
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        const u32 w0 = word(game, source + offset);
        const u32 w1 = word(game, source + offset + 4u);
        const u32 w2 = word(game, source + offset + 8u);
        const u32 w3 = word(game, source + offset + 0xCu);
        put(game, state + offset, w0);
        put(game, state + offset + 4u, w1);
        put(game, state + offset + 8u, w2);
        put(game, state + offset + 0xCu, w3);
    }
    put(game, state + 0x30u, word(game, source + 0x30u));
    if (count <= 0) return;
    // The sine/cosine pair of the source's heading (+0x10): this call writes it to (sp+4, sp).
    func_08B498AC(game, frame.at(4u), frame.at(0u), float_at(game, source + 0x10u));
    const s32 budget = static_cast<s32>(u8_at(game, 0x08CDE1F6u)) * 300;
    s32 steps = count;
    if (budget > 0) steps = std::min(count, budget);
    const float side = float_at(game, source + 0x14);
    const float forward = float_at(game, source + 0x18);
    const float cross = float_at(game, frame.at(0u));
    const float along = float_at(game, frame.at(4u));
    const float heading = ordered_sub(ordered_mul(forward, cross), ordered_mul(along, side));
    s32 chunk = static_cast<s32>(static_cast<u32>(steps) * 60u + 1500u) / 3000;  // (steps + 25) / 50, wrapping as the original
    float chunk_float = static_cast<float>(chunk);
    if (chunk <= 0) {
        chunk = 1;
        chunk_float = 1.0f;
    }
    const s32 segments = u8_at(game, 0x08CDE1FAu) != 0u ? static_cast<s32>(u8_at(game, 0x08CDE1FAu)) * 6 : chunk;
    const float rate = ordered_mul(ordered_div(total_span, chunk_float), float_at(game, object + 0x4F0u));
    if (chunk <= 0) return;
    float spin = float_at(game, state + 0x1Cu);
    float scale = 1.0f;
    s32 index = 0;
    do {
        const u32 counter = word(game, 0x08CF3550u);
        float step_scale = rate;
        if (counter != 0u) {
            const bool ahead = index < static_cast<s32>(counter);
            step_scale = ordered_mul(scale, rate);
            if (ahead) scale = ordered_sub(scale, float_at(game, 0x08CF354Cu));
        }
        for (u32 k = 0u; k != 2u; ++k) {
            const u32 at = state + 4u * k;
            const float velocity = float_at(game, at + 0x14u);
            const float current = float_at(game, at + 8u);
            put_float(game, at + 8u, ordered_add_right(current, ordered_mul(rate, velocity)));
        }
        const float position = ordered_add(float_at(game, state + 0x10u), ordered_mul(rate, spin));
        put_float(game, state + 0x10u, position);
        if (!(segments < index)) {
            const float speed_x = float_at(game, state + 0x20u);
            const float speed_y = float_at(game, state + 0x24u);
            func_08B498AC(game, frame.at(0u), frame.at(4u), position);
            const float s = float_at(game, frame.at(0u));
            const float c = float_at(game, frame.at(4u));
            const float back = std::bit_cast<float>(std::bit_cast<u32>(s) ^ 0x80000000u);
            float vx = ordered_mul(rate, speed_x);
            float vy = ordered_mul(step_scale, speed_y);
            float y = float_at(game, state + 0x14u);
            const float vy_s = ordered_mul(vy, s);
            const float vx_c = ordered_mul_right(vx, c);
            vy = ordered_mul(vy, c);
            vx = ordered_mul(vx, back);
            float z = float_at(game, state + 0x18u);
            const float sum0 = ordered_add(vx_c, vy_s);
            const float zero = 0.0f;
            const float sum_vx = ordered_add(vx, vy);
            z = ordered_add_right(z, sum0);
            y = ordered_add_right(y, sum_vx);
            const float z_c = ordered_mul(z, c);
            put_float(game, state + 0x18u, z);
            float q0 = ordered_mul(back, y);
            q0 = ordered_add(q0, z_c);
            const float turn = ordered_mul_right(heading, q0);
            const bool negative = turn < zero;
            put_float(game, state + 0x14u, y);
            if (negative) {
                float m0 = ordered_mul(y, c);
                const float m4 = ordered_mul(z, s);
                float m1 = ordered_mul(c, zero);
                float m2 = ordered_mul(back, zero);
                m0 = ordered_add(m0, m4);
                const float m3 = ordered_mul_right(m0, s);
                const float m5 = ordered_mul_right(c, m0);
                m1 = ordered_add(m1, m3);
                m2 = ordered_add_right(m2, m5);
                put_float(game, state + 0x18u, m1);
                put_float(game, state + 0x14u, m2);
            }
            const float spin_add = ordered_mul(step_scale, float_at(game, state + 0x28u));
            const float current_spin = float_at(game, state + 0x1Cu);
            const float updated = ordered_add_right(current_spin, spin_add);
            spin = updated;
            put_float(game, state + 0x1Cu, updated);
        }
        ++index;
    } while (index != chunk);
}

} // namespace gt::game
