// Structured rewrites of functions from 0894FE10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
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
    const float limit = float_at(rt, &g_yaw_ratio_target + limit_offset);
    if (!(limit < extent)) return 1.0f;
    const float high = float_at(rt, &g_yaw_ratio_target + high_offset);
    if (word(rt, &g_yaw_ratio_target + mode_offset) != 0u) {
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
GT_FUNCTION(0x08950438u, choose_gear_threshold_flags, Word, (Game &game, Ptr<Car> self, Ptr<u8> flag_a, Ptr<u8> flag_b, Ptr<u8> flag_c, Ptr<u32> state)) {
    GT_FRAME(0x40u);

    const Ptr<Object_0893EB08> block = address_of(self->record->vehicle_state);
    const s32 time = signed_of(get_truncated_value_with_jitter(game, self));
    const u32 mode = block->gear_count;
    const u32 count = func_0895534C(game, self);
    const float first = func_08955960(game, self);
    const float second = func_0895596C(game, self);

    if (state != 0u) *state = 1u;

    u32 window = (1u << 16) | 0x869Fu;
    if (count != 0u && mode != count && func_08955760(game, self) != 0u)
        window = get_scaled_gear_value_a(game, self, count);

    const bool small = signed_of(count) < 2;
    u32 threshold;
    if (!small) {
        threshold = get_scaled_entry_halfword(game, self, count);
    } else if (count != 1u) {
        threshold = 0xFFFE7961u;
    } else {
        if (signed_of(window - 0x3E8u) < time && 0.2f < first) *flag_a = count;
        if (time < static_cast<s32>(0xFFFE7579u)) *flag_b = 1u;
        return 1u;
    }

    if (signed_of(window - 0x12Cu) < time && 0.7f < first) *flag_a = 1u;
    if (0.0f < first) {
        if (time < signed_of(threshold)) *flag_b = 1u;
    } else if (second == 0.0f) {
        if (time < signed_of(threshold + 0x1F4u)) *flag_b = 1u;
    } else {
        if (time < signed_of(threshold + 0x3E8u)) *flag_b = 1u;
        if (!small) *flag_c = 1u;
    }
    return 1u;
}

// Classifies a car's drivetrain from bytes +0x128 / +0x129 of self (a0) into *a1 (returned), *a2, *a3 and *t0, with two
// factors: *t1 (percent byte +0x12A, adjusted per class) and *t2 (g = 9.8 * 10 * byte +0x12B, or a default).
GT_FUNCTION(0x089515C4u, classify_drivetrain, Void, (Game &game, Ptr<Object_0893C2C0> self, Ptr<u8> kind, Ptr<u8> flag, Ptr<u8> driven, Ptr<u8> mode, Ptr<float> factor, Ptr<float> weight)) {
    GT_FRAME(0x10u);
    const float g = 9.8f;
    const auto weight_from = [&](u32 fallback) {
        u32 value = self->f12B;
        if (value == 0u) value = fallback;
        *weight = static_cast<float>(signed_of(value * 10u)) * g;
    };
    *kind = 1u;
    *flag = 0u;
    *driven = 0u;
    *mode = 0u;
    *factor = 0.0f;
    *weight = 0.0f;
    const u32 outer = self->layout;
    if (outer == 1u) {
        *kind = 1u;
        *driven = 0u;
    } else if (outer == 2u) {
        *factor = static_cast<float>(self->factor) * 0.01f;
        *driven = 1u;
        switch (self->drivetrain_type) {
        case 0u:
            *kind = 2u;
            *driven = 0u;
            *mode = 2u;
            break;
        case 2u:
            *kind = 4u;
            *mode = 1u;
            if (!(self->factor < 0x32u)) *factor = 1.0f;
            weight_from(8u);
            break;
        case 3u: {
            *kind = 5u;
            *mode = 2u;
            *factor *= 0.36f;
            const u32 six = self->f158 == 6u ? 1u : 0u;
            *flag = six;
            const float share = static_cast<float>(table_drivetrain_shares[six]) / 100.0f;
            const float mass = static_cast<float>(signed_of(table_drivetrain_masses[six] * 10u)) * g;
            *factor = share * *factor;
            *weight = mass;
            break;
        }
        case 4u: {
            *kind = 6u;
            *mode = 1u;
            const float angle = *factor;
            if (!(angle == 0.0f))
                *factor = 1.0f / (angle * 100.0f * 0.017453292f);
            weight_from(15u);
            break;
        }
        case 5u:
            *kind = 7u;
            *mode = 2u;
            compute_globals_from_setting_bytes(game);
            break;
        case 6u:
            *kind = 9u;
            *driven = 0u;
            *mode = 1u;
            break;
        case 7u:
            *kind = 8u;
            *mode = 2u;
            break;
        case 8u:
            *kind = 10u;
            *mode = 2u;
            *weight = static_cast<float>(self->f12B) * g;
            break;
        case 9u:
            *kind = 11u;
            *driven = 0u;
            *mode = 1u;
            weight_from(15u);
            break;
        default:
            *kind = 3u;
            *mode = 2u;
            break;
        }
    } else if (outer < 5u) {
        *kind = 0u;
        *driven = 1u;
    }
}

// a0 = object: 0x0894D074(*a0) decides; when it answers 0, 0x08945ECC(a0). f0 = +0 either way.
GT_FUNCTION(0x089556F4u, call_if_world_check_fails, Float, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    const u32 answer = func_0894D074(game, self->world);
    if (answer == 0u) func_08945ECC(game, self);
    return 0.0f;
}

} // namespace gt::game
