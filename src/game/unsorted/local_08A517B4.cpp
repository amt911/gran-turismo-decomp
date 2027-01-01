// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/types/08A5.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float f32(u32 bits) { return std::bit_cast<float>(bits); }

float table_entry(Game &game, u32 table, u32 field) {
    const u32 first = u8_at(game, field + 1u);
    const u32 second = u8_at(game, field + 2u);
    const float value = float_at(game, table + 4u * (4u * first + second));
    return u8_at(game, field) == 0x2Du ? -value : value;
}

float unit_value(Game &game, float value) {
    u64 bits = pair(0u, 0x3FF00000u);
    if (value < -1.0f) {
        bits = float_to_double(game, -1.0f);
    } else if (value < 1.0f) {
        bits = float_to_double(game, value);
    }
    const u64 second = compute_arcsine_checked_2(game, static_cast<u32>(bits), static_cast<u32>(bits >> 32));
    return double_to_float(game, static_cast<u32>(second), static_cast<u32>(second >> 32));
}

} // namespace

// 0x08A517B4 (out = output, table = float table, index = parameter index): out[0..2] = the three components named by the block's
// three index bytes, out[3] = 1.0. The block at 0x08C8E910 + 24 * index holds three byte-pairs into the table (a '-' negates),
// a scale, and two angles; the components come out of a clamp/inverse/atan2 chain (0x08B66FBC) with a +/-pi wrap.
GT_FUNCTION(0x08A517B4u, extract_euler_angles, Void, (Game &game, Ptr<float> out, Ptr<float> table, u32 index)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A517B4_field> field = data_euler_angle_fields + index * 24u;

    // The first angle, clamped and converted to a unit value, then through 0x08B662C4 (kept for the last component).
    const float kept = unit_value(game, table_entry(game, table, field + 3u));
    float divisor = compute_cosine_2(game, kept);
    if (divisor < -1.0f) {
        divisor = -1.0f;
    } else if (!(divisor < 1.0f)) {
        divisor = 1.0f;
    }

    float angle = 0.0f;  // what the first component gets
    float polar = 0.0f;  // 0x08B66FBC's result
    if (f32(0x358637BDu) < std::fabs(divisor)) {
        const float inverse = 1.0f / divisor;
        const float first = table_entry(game, table, field + 6u) * inverse;
        const float second = table_entry(game, table, field + 9u) * inverse;
        polar = compute_arctangent2_checked(game, first, second);
        const float third = table_entry(game, table, field + 0x0Cu) * inverse;
        const float fourth = table_entry(game, table, field + 0x0Fu) * inverse;
        angle = unit_value(game, third);
        if (fourth < 0.0f) {
            // A negative angle turns a half turn before the wrap below.
            const u64 half = float_to_double(game, angle);
            const u64 shifted = subtract_doubles(game, 0x54442D18u, 0x400921FBu, static_cast<u32>(half), static_cast<u32>(half >> 32));
            angle = double_to_float(game, static_cast<u32>(shifted), static_cast<u32>(shifted >> 32));
        }
        // Wrap into [-pi, pi]: a positive difference from pi gets one 2*pi taken off.
        const u64 pair_bits = float_to_double(game, angle);
        const u32 over_pi = compare_doubles(game, static_cast<u32>(pair_bits), static_cast<u32>(pair_bits >> 32), 0x54442D18u, 0x400921FBu);
        if (static_cast<s32>(over_pi) > 0) {
            const u64 wrapped = subtract_doubles(game, static_cast<u32>(pair_bits), static_cast<u32>(pair_bits >> 32), 0x54442D18u, 0x401921FBu);
            angle = double_to_float(game, static_cast<u32>(wrapped), static_cast<u32>(wrapped >> 32));
        }
    } else {
        // The near-zero path leaves the first component at 0 and takes both angles straight from the block.
        const float first = table_entry(game, table, field + 0x12u);
        const float second = table_entry(game, table, field + 0x15u);
        angle = 0.0f;
        polar = compute_arctangent2_checked(game, first, second);
    }

    out[3u] = f32(0x3F800000u);
    *out = 0.0f;
    out[1u] = 0.0f;
    out[2u] = 0.0f;
    out[field->angle_index] = angle;
    out[field->kept_index] = kept;
    out[field->polar_index] = polar;
}

} // namespace gt::game
