// Functions that share the helpers of this file.
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// FPU values with the original's operand order (fs first): a NaN operand comes back quieted, fs's first; inf * 0 gives 0x7FC00000.
struct Single {
    float v;
    Single() = default;
    constexpr Single(float x) : v(x) {}
    explicit operator float() const { return v; }
};
inline bool nan_first(Single a, Single b, float &out) {
    if (std::isnan(a.v)) {
        out = float_of(bits_of(a.v) | 0x00400000u);
        return true;
    }
    if (std::isnan(b.v)) {
        out = float_of(bits_of(b.v) | 0x00400000u);
        return true;
    }
    return false;
}
inline Single operator+(Single a, Single b) { float r; return nan_first(a, b, r) ? Single(r) : Single(a.v + b.v); }
inline Single operator-(Single a, Single b) { float r; return nan_first(a, b, r) ? Single(r) : Single(a.v - b.v); }
inline Single operator/(Single a, Single b) { float r; return nan_first(a, b, r) ? Single(r) : Single(a.v / b.v); }
inline Single operator*(Single a, Single b) {
    float r;
    if (nan_first(a, b, r)) return Single(r);
    if ((std::isinf(a.v) && b.v == 0.0f) || (std::isinf(b.v) && a.v == 0.0f)) return Single(float_of(0x7FC00000u));
    return Single(a.v * b.v);
}
inline Single operator-(Single a) { return Single(float_of(bits_of(a.v) ^ 0x80000000u)); }
inline Single &operator+=(Single &a, Single b) { return a = a + b; }
inline Single &operator-=(Single &a, Single b) { return a = a - b; }
inline Single &operator*=(Single &a, Single b) { return a = a * b; }
inline bool operator<(Single a, Single b) { return a.v < b.v; }
inline bool operator>(Single a, Single b) { return a.v > b.v; }
inline bool operator<=(Single a, Single b) { return a.v <= b.v; }
inline bool operator==(Single a, Single b) { return a.v == b.v; }
inline bool operator!=(Single a, Single b) { return a.v != b.v; }
inline Single ps(Single a, Single b) { return a - b; }
inline Single pd(Single a, Single b) { return a / b; }
inline Single pa(Single a, Single b) { return a + b; }
inline Single pm(Single a, Single b) { return a * b; }
inline Single absf(Single a) { return Single(std::bit_cast<float>(std::bit_cast<u32>(a.v) & 0x7FFFFFFFu)); }  // abs.s
inline Single single_at(Game &game, u32 address) { return Single(float_at(game, address)); }
inline void put_single(Game &game, u32 address, Single value) { put_float(game, address, value.v); }
inline Single arc_tangent(Game &game, Single a, Single b) { return Single(compute_arctangent2(game, a.v, b.v)); }
inline constexpr u32 kState = data_tuning_config_table;
inline constexpr u32 kParamsA = &g_parameter_block_3;
inline constexpr u32 kParamsB = &g_parameter_block_2;
inline constexpr u32 kParamsC = &g_parameter_block_1;
inline constexpr u32 kTableA = &g_08CF2FEC;
inline constexpr u32 kTableB = data_tuning_factor_table;  // the disasm tool shows 0x08CEE10C (a [LO] annotation 0x10000 too high); the original loads 0x08CDE10C
inline constexpr u32 kTwoPointSeven = &g_speed_a_clamped;
inline constexpr u32 kLimitA = &g_speed_b_clamped;
inline constexpr u32 kLimitB = &g_08CF3014;
inline constexpr u32 kK3 = &g_08CF300C;
inline constexpr u32 kK4 = &g_heading_angle;
inline constexpr u32 kK5 = &g_08CF3008;
inline constexpr u32 kBlend = &g_config_00_percent;
constexpr Single kTwoPointSevenValue = std::bit_cast<float>(0x4031C71Du);   // 2.7777778
constexpr Single kFivePointFiveValue = std::bit_cast<float>(0x40B1C71Du);   // 5.5555556
constexpr Single kNegativeTwo = std::bit_cast<float>(0xC0000000u);          // -2.0
constexpr Single kEighthThousandth = std::bit_cast<float>(0x39000000u);     // 1/8192
constexpr Single kTwelfthThousandth = std::bit_cast<float>(0x39800000u);    // 1/4096

} // namespace

// One step of a car driven by its own input record (32 bytes): sets the transmission state, moves the steering position toward the
// record's targets with the per-gear rate tables, then the pedal, steering and brake values of the car's constants block.
GT_FUNCTION(0x08952B68u, apply_input_record, Void, (Game &game, Ptr<Car> car, Ptr<u8> record)) {
    GT_FRAME(0xE0u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    Ptr<CarState> constants = car->state;
    Ptr<CarRecord> chassis = car->record;
    // 0x08952B6C..0x08952C3C: 32 bytes copied (the original copies words when a1 is 4-aligned, halfwords otherwise,
    // which produces the same bytes), and every field below is read from this copy.
    for (u32 offset = 0u; offset < 0x20u; ++offset) {
        put8(game, frame.at(0x10u + offset), record[offset]);
    }

    const u32 flags = u8_at(game, frame.at(0x10u));
    const u32 mode = u8_at(game, frame.at(0x11u));
    const s32 field2 = s8_at(game, frame.at(0x12u));
    const s32 field3 = s8_at(game, frame.at(0x13u));
    const s32 field4 = s16_at(game, frame.at(0x14u));
    const s32 field8 = s16_at(game, frame.at(0x18u));
    const s32 fieldA = s16_at(game, frame.at(0x1Au));
    const s32 fieldC = s16_at(game, frame.at(0x1Cu));
    const s32 fieldE = s16_at(game, frame.at(0x1Eu));
    const s32 field16 = s8_at(game, frame.at(0x26u));
    const s32 field17 = s8_at(game, frame.at(0x27u));

    // The original keeps these fields in frame slots and reloads them after calls (a callee can change the words).
    put(game, frame.at(0x3Cu), static_cast<u32>(fieldC));
    put(game, frame.at(0x40u), flags);
    put(game, frame.at(0x44u), static_cast<u32>(fieldE));
    put(game, frame.at(0x48u), static_cast<u32>(field8));
    put(game, frame.at(0x70u), ((flags ^ 8u) >> 3) & 1u);
    put(game, frame.at(0x6Cu), ((flags ^ 0x10u) >> 4) & 1u);
    put(game, frame.at(0x68u), ((flags ^ 2u) >> 1) & 1u);
    put(game, frame.at(0x50u), static_cast<u32>(fieldA));
    put(game, frame.at(0x4Cu), static_cast<u32>(field2));
    // 0x08952C40..0x08952D1C: one bit per axis in the state byte at constants+0x50E. The axis is tested as it stands
    // when its flag bit (3, 4, 1 of the record's flag byte) is set, else shifted left 12 (the value then has to be
    // nibble-aligned); the bit is set when the tested value reaches 0x400. +0x50F keeps the bits that rose.
    const auto tested = [](bool raw, s32 value) {
        return raw ? static_cast<u32>(value) : (static_cast<u32>(value) << 12);
    };
    u32 state_bits = 0u;
    if (tested(((flags ^ 8u) & 8u) == 0u, fieldC) >= 0x400u) state_bits |= 1u;
    if (tested(((flags ^ 0x10u) & 0x10u) == 0u, fieldE) >= 0x400u) state_bits |= 2u;
    if (tested(((flags ^ 2u) & 2u) == 0u, field8) >= 0x400u) state_bits |= 4u;
    state_bits &= 0xFFu;
    const u32 previous_bits = constants->previous_bits;
    constants->previous_bits = state_bits;
    constants->new_bits = state_bits & ~previous_bits & 0xFFu;

    // The byte at constants+4 as an unsigned value (its +6 case is compared again at 0x08953FA8, and the last call
    // receives the 0/1 answer as a3).
    const u32 type = constants->transmission_type;
    const bool type6 = type == 6u && (field2 != 0 || fieldC != 0);
    put(game, frame.at(0x74u), type);
    put(game, frame.at(0x64u), type6 ? 1u : 0u);

    // 0x08952D1C..0x08952D68: the signed half at +4 as the transmission target at constants+0x508; mode 0 keeps only
    // its sign (+-0x2000) and zero stays zero.
    if (mode != 0u) {
        constants->input_value = static_cast<u32>(field4);
    } else if (field4 == 0) {
        constants->input_value = 0u;
    } else if (field4 > 0) {
        constants->input_value = 0x2000u;
    } else {
        constants->input_value = static_cast<u32>(-0x2000);
    }

    // 0x08952D68..0x08952D94: constants+0x50A is cleared unless the +6 half is the "held" value (0 when bit 1 of the
    // flags is clear, 0x1000 when it is set).
    if (((flags ^ 2u) & 2u) != 0u) {
        if (field8 == 0) constants->f50A = 0u;
    } else if (field8 != 0x1000) {
        constants->f50A = 0u;
    }

    // 0x08952D98..0x08952DD8: the table forward_to_embedded_object selects, and the car's kind as a third argument from the record.
    const u32 rate_table = forward_to_embedded_object(game, car) != 0u ? kTableA : kTableB;
    put(game, frame.at(0x60u), rate_table);
    if (field3 >= 2 && field16 != 0) {
        add_to_channel_level(game, car, field16, static_cast<u32>(field17));
    }
    constants->f504 = constants->f500;
    constants->f506 = constants->f502;

    // 0x08952DF8..0x08952EA0: the transmission state (constants+0x50C = gear, +0x50D = a sub-state) from the record's
    // mode byte; +4 == 0 keeps the previous gear (only 3 and 0 fall back to 1).
    if (mode == 4u) {
        constants->gear_state = 0u;
        constants->f50D = 0u;
    } else if (mode == 6u) {
        constants->gear_state = 3u;
        constants->f50D = 0u;
    } else if (mode == 7u) {
        constants->gear_state = 3u;
        constants->f50D = 1u;
    } else if (mode == 8u) {
        constants->gear_state = 3u;
        constants->f50D = 2u;
    } else if (field4 == 0) {
        const u32 gear = constants->gear_state;
        if (gear == 3u || gear == 0u) constants->gear_state = 1u;
    } else {
        constants->gear_state = mode == 2u ? 2u : 1u;
        constants->f50D = 0u;
    }

    // 0x08952EA8..0x08952ED4: the driver-mode gate (0, 2 and 3 drive the car in this body) and the position to step.
    const bool driving = mode == 0u || mode == 2u || mode == 3u;
    const Ptr<CarState> first_constants = constants;  // the original's copy (loaded in the delay slot of the 0x0893ECA4 call), used from 0x08953F84 on
    constants = car->state;
    chassis = car->record;  // 0x08952EB4: reloaded after the calls above
    const Single old_position = Single(constants->steering_range);
    put(game, frame.at(0x5Cu), mode == 0u ? 1u : 0u);
    put_single(game, frame.at(0x58u), old_position);

    // 0x08952ED8..0x08952F50: the mean of the first two of the four suspension readings (the loop's likely branch
    // skips indices 2 and 3), then the same accessor twice more with the result dropped.
    Single suspension_sum = 0.0f;
    s32 suspension_count = 0;
    for (s32 index = 0; index < 2; ++index) {
        suspension_sum = Single(Ptr<Object_08952B68_given>(get_indexed_state_member(game, car, static_cast<u32>(index)))->f28) + suspension_sum;
        ++suspension_count;
    }
    // 0x08952F1C: the speed word is read before the two calls below (f20).
    const Single speed_word = Single(constants->speed);
    Single travel = suspension_sum / static_cast<float>(suspension_count);
    for (s32 index = 0; index < 2; ++index) {
        get_indexed_state_member(game, car, static_cast<u32>(index));
    }

    // 0x08952F54..0x08952FE0: func_0894D048 picks the parameter block, evaluate_curve_at the angle it feeds and
    // get_feedback_scale a gain factor the angle is scaled by.
    const u32 kind = func_0894D048(game, car->world);
    Ptr<Object_08952B68_params> params = kParamsA;
    Single gain;
    {
        Single position = speed_word;
        if (position < 0.0f) position = 0.0f;
        if ((kind - 2u) < 2u) {
            gain = Single(evaluate_curve_at(game, address_of(chassis->third_curve), position.v));
            params = kParamsB;
        } else {
            gain = Single(evaluate_curve_at(game, address_of(chassis->first_curve), position.v));
        }
    }
    if (func_08949A08(game, chassis) != 0u) params = kParamsC;
    if (is_feedback_flag_set(game, car) != 0u) {
        gain *= Single(get_feedback_scale(game, car));
    }
    const Single negative_gain = -gain;

    // 0x08952FF4..0x08953160: with the state block's +0x1CE variant set, the car's bit 0 clear and above 2.7778, the
    // travel follows the slide angle 0x08B4A430 (atan2) reports, computed in the variant's frame (1 or 2).
    Single speed = Single(constants->speed);
    if (u8_at(game, kState + 0x1CEu) != 0u) {
        const u32 variant = u8_at(game, kState + 0x1CEu);
        if ((constants->state_flags & 1u) == 0u && kTwoPointSevenValue < speed) {
            const Single x = ps(Single(constants->x), Single(constants->position[0u]));
            const Single y = ps(Single(constants->y), Single(constants->position[1u]));
            Single angle = 0.0f;
            if (variant == 1u) {
                const Single radius = Single(constants->planar_speed);
                const Single dx = pd(Single(constants->velocity.velocity[1u]), radius);
                const Single dy = pd(Single(constants->velocity.velocity[0u]), radius);
                const Single distance = pa(pm(x, x), pm(y, y));
                const Single numerator = pm(pm(radius, kNegativeTwo), ps(pm(x, dx), pm(y, dy)));
                const Single arm = ps(Single(constants->lateral_speed),
                                     pm(pd(numerator, distance), Single(chassis->f10[0u])));
                angle = arc_tangent(game, -arm, speed);
            } else if (variant == 2u) {
                const Single z = ps(Single(constants->z), Single(constants->position[2u]));
                const Single first = ps(pa(pa(pm(x, Single(constants->right.x)), pm(y, Single(constants->right.y))),
                                          pm(z, Single(constants->right.z))),
                                       Single(chassis->f10[0u]));
                const Single second = pa(pm(z, Single(constants->forward.z)),
                                        pa(pm(x, Single(constants->forward.x)), pm(y, Single(constants->forward.y))));
                angle = arc_tangent(game, -first, second);
            }
            if (angle > 0.0f) {
                if (angle < travel) travel = angle;
            } else if (angle < 0.0f) {
                if (angle > travel) travel = angle;
            }
        }
    }
    speed = Single(constants->speed);

    // The pair the body blends between: `upper` is the mean's positive side (constants+0x52C), `lower` its negative
    // side (constants+0x528 = the clamped value below).
    Single upper = gain;
    Single lower = 0.0f;
    Single signed_upper = 0.0f;
    Single lower_clamped = 0.0f;
    if (driving) {
        // 0x08953164..0x08953194: the block's first entry scales the travel by the gear's factor.
        if (params->f0 != 0u) {
            travel *= Single(params->travel_scales[u32(constants->option_flags) >> 4 & 1u]);
        }
        // 0x0895319C..0x08953218: the second entry pulls the travel toward zero by the angle it reports.
        if (params->fC != 0u && kTwoPointSevenValue < speed) {
            const Single pull = arc_tangent(game, speed * Single(params->pull_speed_scale) + Single(params->pull_offset), speed);
            if (0.0f < travel) {
                travel -= pull;
                if (travel < 0.0f) travel = 0.0f;
            } else {
                travel += pull;
                if (0.0f < travel) travel = 0.0f;
            }
        }
        speed = Single(constants->speed);
        // 0x0895321C..0x08953348: the third entry (constants+0x60 is the strength) scales the travel and both sides
        // of the mean, its factors clamped at 0.5.
        const Single strength = Single(constants->side_axis.z);
        if (params->f18 == 0u) {
            upper = gain;
            lower = negative_gain;
        } else if (strength > 0.0f) {
            const Single factor1 = 1.0f - strength * Single(params->first_strength_coefficient);
            upper = gain * (factor1 < 0.5f ? 0.5f : factor1);
            const Single factor2 = 1.0f - strength * Single(params->second_strength_coefficient);
            lower = (factor2 < 0.5f ? 0.5f : factor2) * negative_gain;
            if (travel < 0.0f) {
                const Single factor3 = 1.0f - strength * Single(params->f24);
                travel *= (factor3 < 0.5f ? 0.5f : factor3);
            }
        } else if (strength < 0.0f) {
            const Single factor1 = strength * Single(params->first_strength_coefficient) + 1.0f;
            lower = (factor1 < 0.5f ? 0.5f : factor1) * negative_gain;
            const Single factor2 = strength * Single(params->second_strength_coefficient) + 1.0f;
            upper = gain * (factor2 < 0.5f ? 0.5f : factor2);
            if (travel > 0.0f) {
                const Single factor3 = strength * Single(params->f24) + 1.0f;
                travel *= (factor3 < 0.5f ? 0.5f : factor3);
            }
        } else {
            upper = gain;
            lower = negative_gain;
        }
    } else {
        lower = negative_gain;
    }

    // 0x08953350..0x089534D4: with the block's +0x28 entry set, the speed above 2.7778 and the sign of its +0x6F8
    // speed term choose, the travel is re-derived from the angle between heading and velocity and replaces one side
    // of the mean; the same angle feeds the reflected travel used just below.
    // The block's +0x28 / +0x34 words are read again at each use (a callee in between may have changed them).
    const auto select_word = [&]() { return static_cast<s32>(params->selection_word); };
    const auto transmission_word = [&]() { return static_cast<s32>(params->transmission_word); };
    const Single travel_factor = Single(constants->travel_factor);
    const Single velocity_factor = Single(constants->velocity_factor);
    Single reflected = travel;
    Single replacement_upper = upper;
    Single replacement_lower = lower;
    if (select_word() != 0) {
        if (driving && kTwoPointSevenValue < speed && 0.0f < travel_factor * Single(constants->body_yaw_rate)) {
            const Single arm = Single(constants->lateral_speed) +
                              velocity_factor * Single(params->first_velocity_coefficient) -
                              (Single(constants->body_yaw_rate) + travel_factor * Single(params->f2C)) *
                                  Single(chassis->f10[0u]);
            const Single delta = arc_tangent(game, -arm, speed) - travel;
            speed = Single(constants->speed);  // f6 is reloaded after the call on every path
            if (Single(constants->body_yaw_rate) > 0.0f) {
                replacement_upper = upper - delta;
                if (select_word() < 2 && replacement_upper < 0.0f) replacement_upper = 0.0f;
            } else if (Single(constants->body_yaw_rate) < 0.0f) {
                replacement_lower = lower - delta;
                if (select_word() < 2 && 0.0f < replacement_lower) replacement_lower = 0.0f;
            }
        }
    }
    if (transmission_word() != 0 && driving) {
        const Single arm = Single(constants->lateral_speed) +
                          velocity_factor * Single(params->second_velocity_coefficient) -
                          (Single(constants->body_yaw_rate) + travel_factor * Single(params->second_travel_coefficient)) *
                              Single(chassis->f10[0u]);
        const Single angle = arc_tangent(game, -arm, speed);
        reflected = travel - (angle - travel);
        speed = Single(constants->speed);
    }
    const bool select_b = select_word() != 0;
    if (select_b) {
        upper = replacement_upper;
        lower = replacement_lower;
    }

    // 0x089534D8..0x0895362C: travel outside [lower, upper] picks that side's replacement (the block's +0x34 entry
    // and the sign of its +0x6F8 term decide), and both sides are clamped by the chassis' limit.
    {
        Single upper_v = upper;
        Single lower_v = lower;
        if ((travel < lower_v) || (upper_v < travel)) {
            if (travel > 0.0f) {
                const s32 transmission_now = transmission_word();
                if (transmission_now == 0 || !(travel_factor > 0.0f) ||
                    !(Single(constants->body_yaw_rate) < 0.0f)) {
                    upper_v = travel;
                } else if (transmission_now == 2) {
                    upper_v = reflected < 0.0f ? 0.0f : reflected;
                } else {
                    upper_v = gain < reflected ? reflected : travel;
                }
            } else if (travel < 0.0f) {
                if (select_b) upper_v = replacement_upper;
                const s32 transmission_now = transmission_word();
                if (transmission_now == 0 || !(travel_factor < 0.0f) ||
                    !(Single(constants->body_yaw_rate) > 0.0f)) {
                    lower_v = travel;
                } else if (transmission_now == 2) {
                    lower_v = reflected > 0.0f ? 0.0f : reflected;
                } else {
                    lower_v = reflected < negative_gain ? reflected : travel;
                }
            }
        }
        const Single limit = Single(chassis->max_steering_angle);
        if (limit < upper_v) upper_v = limit;
        const Single negative_limit = -limit;
        if (lower_v < negative_limit) lower_v = negative_limit;
        upper = upper_v;
        lower_clamped = lower_v;
    }

    // The gear request from the state block's auto-shift index (bits 4 / 3 of constants+7 pick it), -1 under the speed
    // threshold, and forced -1 / -3 when func_0895B59C answers non-zero.
    s32 gear = -1;
    if (single_at(game, kTwoPointSeven) < speed) {
        const u32 selector = constants->option_flags;
        if ((selector & 0x10u) != 0u && driving) {
            gear = (static_cast<s32>(u8_at(game, kState + 0x1C0u)) << 1);
        } else if ((selector & 8u) != 0u && !driving) {
            gear = (static_cast<s32>(u8_at(game, kState + 0x1C0u)) << 1) | 1;
        }
    }
    const u32 engaged = func_0895B59C(game, car);
    const s32 state34 = engaged != 0u ? -3 : gear - 2;
    const s32 state38 = engaged != 0u ? -1 : gear;
    put(game, frame.at(0x38u), static_cast<u32>(state38));
    put(game, frame.at(0x34u), static_cast<u32>(state34));

    if (driving) {
        constants->upper_steering_limit = float(upper);
        constants->lower_steering_limit = float(lower_clamped);
        // 0x089536C8..0x0895372C: the record's +4 half as the steer sign, or a 1/8192 scale of it when a mode byte is
        // present.
        Single sign_factor;
        if (word(game, frame.at(0x5Cu)) == 0u) {
            sign_factor = static_cast<float>(field4) * kEighthThousandth;
            signed_upper = sign_factor * upper;
            if (!(0.0f <= sign_factor)) signed_upper = sign_factor * (-lower_clamped);
        } else {
            sign_factor = 1.0f;
            signed_upper = upper;
            if (field4 <= 0) {
                if (field4 < 0) {
                    sign_factor = -1.0f;
                    signed_upper = lower_clamped;
                } else {
                    sign_factor = 0.0f;
                    signed_upper = 0.0f;
                }
            }
        }
        const u32 selected = (constants->gear_state ^ 2u) < 1u ? 1u : 0u;

        if (params->fA8 != 0u) {
            // 0x08953740..0x08953960: the state block's own rate: func_0895549C's rate scales the travel, and the
            // steering value at constants+0x51C steps by the gear table's row (chosen by classify_three_floats).
            const Ptr<CarState> stable = car->state;
            const Single rate = Single(func_0895549C(game, car));
            const Single position = Single(constants->steering_range);
            const s32 step_kind = static_cast<s32>(classify_three_floats(game, 1u, position.v, signed_upper.v, travel.v));
            const Ptr<Object_08952B68_row> row = params + (selected != 0u ? 4u : 0u);
            Single step = Single(row->fAC);
            Single loss = Single(row->fD4);
            switch (step_kind) {
            case 1:
                loss = Single(row->fDC);
                step = Single(row->fB4);
                break;
            case 2:
                loss = Single(row->fEC);
                step = Single(row->fC4);
                break;
            case 3:
                loss = Single(row->fE4);
                step = Single(row->fBC);
                break;
            case 4:
                loss = Single(row->fF4);
                step = Single(row->fCC);
                break;
            default:
                break;
            }
            Single shift = Single(stable->shift);
            Single ratio;
            if (position < signed_upper) {
                ratio = Single(stable->upper_steering_limit) / step;
            } else if (signed_upper < position) {
                ratio = Single(stable->lower_steering_limit) / step;
            } else {
                ratio = 0.0f;
            }
            if (params->fFC[selected] != 0u && step_kind != 1 && step_kind != 3 &&
                step_kind != 4) {
                if (sign_factor < 0.0f) sign_factor = -sign_factor;
                const Single threshold = Single(row->f100);
                if (sign_factor < threshold) {
                    const Single blend = Single(row->f108);
                    ratio = ratio * ((1.0f - blend) + (sign_factor * blend) / threshold);
                }
            }
            if (loss == 0.0f) {
                // f1 was already ratio * rate; the ratio at +0x524 stays as it is
            } else if (ratio == 0.0f) {
                ratio = 0.0f;  // 0x089538B8: mov.s f3, f1 (+0), also for -0
            } else {
                if (params->clamp_negative_shift != 0u && pm(ratio, shift) < 0.0f) shift = 0.0f;
                const Single magnitude = absf(ratio);
                Single candidate;
                if (shift < ratio) {
                    candidate = shift + pm(magnitude / loss, rate);  // clang swapped the original mulss operands
                } else if (ratio < shift) {
                    candidate = shift - pm(magnitude / loss, rate);
                } else {
                    candidate = shift;
                }
                if (!((ratio - shift) * (ratio - candidate) < 0.0f)) ratio = candidate;
            }
            {
                Single value = pa(pm(ratio, rate), position);  // clang swapped the original addss operands
                if ((signed_upper - position) * (signed_upper - value) < 0.0f) value = signed_upper;
                constants->steering_range = float(value);
                stable->shift = float(ratio);
            }
        } else {
            // 0x08953964..0x08953CC4: the pedal travel toward rates from the block's +0x50..+0x6C entries, then the
            // steering step from the row's steering limits and the wheel's response curve.
            const Ptr<CarState> stable = car->state;
            put(game, frame.at(0x54u), constants + 0x51Cu);  // 0x0895396C, before the call
            const Single saved_524 = Single(stable->shift);
            const Single rate = Single(func_0895549C(game, car));
            const Single force_scale = Single(params->force_scale);
            const Single steer_scale = Single(params->f48);
            const Single helper_scale = Single(params->f4C);
            Single steer = Single(params->initial_steer);
            if (params->f50 != 0u) {
                const Single current_speed = Single(stable->speed);
                const Single speed_high = Single(params->speed_high);
                if (speed_high <= current_speed) {
                    steer = Single(params->replacement_steer);
                } else {
                    const Single speed_low = Single(params->speed_low);
                    if (speed_low < current_speed) {
                        steer += (current_speed - speed_low) / (speed_high - speed_low) *
                                 (Single(params->replacement_steer) - steer);
                    }
                }
            }
            const Ptr<Object_08952B68_row_v2> row = params + (selected != 0u ? 4u : 0u);
            Single above = Single(row->f88);
            Single below = Single(row->f70);
            const Single decay = pm(steer, saved_524);
            put(game, frame.at(0x30u), params->fA0);
            const s32 code = static_cast<s32>(params->fA0);
            const Single position = single_at(game, word(game, frame.at(0x54u)));
            Single force = pm(force_scale, signed_upper - position) - decay;
            const s32 guard = (code != 0 && (Single(stable->upper_steering_limit) < position ||
                                             position < Single(stable->lower_steering_limit)))
                                  ? static_cast<s32>(word(game, frame.at(0x30u)))
                                  : 0;
            Single chosen;
            s32 action = 0;
            if (params->f40 != 0u) {
                const s32 choice =
                    static_cast<s32>(classify_three_floats(game, 0u, position.v, signed_upper.v, travel.v));
                chosen = pm(force, rate);
                if (choice == 2 || choice == 3) {
                    action = 1;
                    chosen = travel - position;
                } else if (choice == 1 || choice == 4) {
                    action = 2;
                    chosen = pm(steer_scale, position);
                }
            } else {
                chosen = 0.0f;
                bool from_gap = false;
                if (helper_scale != 0.0f && guard == 0) {
                    if (signed_upper > position) {
                        if (position < travel) {
                            chosen = travel - position;
                            from_gap = true;
                        }
                    } else if (signed_upper < position) {
                        if (travel < position) {
                            chosen = travel - position;
                            from_gap = true;
                        }
                    }
                }
                if (from_gap) {
                    action = 1;
                } else {
                    if (!(position <= chosen) && signed_upper < position) {
                        action = 2;
                        chosen = pm(steer_scale, position);
                    }
                    if (action == 0) {
                        if (guard > 0) {
                            action = 2;
                            chosen = pm(steer_scale, position);
                        } else if (chosen <= position) {
                            chosen = pm(force, rate);
                        } else if (position < signed_upper) {
                            action = 2;
                            chosen = pm(steer_scale, position);
                        } else {
                            chosen = pm(force, rate);
                        }
                    }
                }
            }
            if (action == 1) {
                above = Single(row->f98);
                below = Single(row->f80);
                force = pm(helper_scale, chosen) + force;  // clang swapped the original's addss operands
                chosen = pm(force, rate);
            } else if (action == 2) {
                above = Single(row->f90);
                below = Single(row->f78);
                force = force - chosen;
                chosen = pm(force, rate);
            }
            Single value = saved_524 + chosen;
            if (params->f64 != 0u) {
                const Single current_speed = Single(stable->speed);
                const Single speed_low = Single(params->second_speed_low);
                if (speed_low < current_speed) {
                    const Single speed_high = Single(params->second_speed_high);
                    if (!(speed_high <= current_speed)) {
                        below += (above - below) * (current_speed - speed_low) / (speed_high - speed_low);
                    } else {
                        below = above;
                    }
                }
            }
            if (!(below < value)) {
                below = -below;
                if (!(value < below)) below = value;
            }
            const Single wheel = pm(below, rate);
            const Single reach = position + wheel;
            bool store_upper = false;
            bool decided = false;
            if (signed_upper < position) {
                // falls through to the second test below
            } else if (signed_upper <= reach) {
                store_upper = true;
                decided = true;
            }
            if (!decided && !(position < signed_upper) && reach <= signed_upper) store_upper = true;
            if (store_upper) {
                put_single(game, word(game, frame.at(0x54u)), signed_upper);
                stable->shift = float(0.0f);
            } else {
                Single next = reach;
                if (word(game, frame.at(0x30u)) == 2u) {
                    const Single wheel_low = Single(stable->lower_steering_limit);
                    const Single push = pm(rate, Single(params->fA4));
                    if (next < wheel_low) {
                        next += push;
                        if (wheel_low < next) next = wheel_low;
                    } else {
                        const Single wheel_high = Single(stable->upper_steering_limit);
                        if (wheel_high < next) {
                            next -= push;
                            if (next < wheel_high) next = wheel_high;
                        }
                    }
                }
                put_single(game, word(game, frame.at(0x54u)), next);
                stable->shift = float(below);
            }
        }
        // 0x08953CC8: the stepped position becomes the previous one.
        const Single position_now = Single(constants->steering_range);
        constants->steering_angle = float(position_now);
    }

    // 0x08953CD0..0x08953D04: the position delta drives the physics helper, whose four outputs go to the frame.
    const Single position_now = Single(constants->steering_range);
    const Single delta = pm(ps(position_now, single_at(game, frame.at(0x58u))), Single(constants->suspension_factor));
    compute_yaw_ratio_and_gain(game, car, &local_4, &local_0, frame.at(8u), frame.at(0xCu), delta.v);
    constants->sensitivity = float(single_at(game, address_of(local_4)));

    // 0x08953CF8..0x08953DB4: the gear sub-state below 2 takes the pitch target from the helper's output.
    if (word(game, frame.at(0x38u)) < 2u) {
        const Single arm = Single(constants->lateral_speed) -
                          (Single(constants->body_yaw_rate) +
                           Single(constants->travel_factor) * single_at(game, kLimitB)) *
                              Single(chassis->f10[0u]);
        const Single angle = arc_tangent(game, -arm, Single(constants->speed));
        Single pitch = angle - travel;
        const Single current_speed = Single(constants->speed);
        if (current_speed < single_at(game, kLimitA)) {
            pitch = (current_speed / (single_at(game, kLimitA) - single_at(game, kTwoPointSeven))) * pitch;  // f0 * f1: the ratio first
        } else {
            pitch = Single(1.0f) * pitch;  // 0x08953D64: mul.s f1, f0 (= 1.0), f1
        }
        constants->steering_angle = float(Single(constants->steering_angle) - pitch);
        const Single limit = Single(chassis->max_steering_angle);
        if (limit < Single(constants->steering_angle)) {
            constants->steering_angle = float(limit);
        } else if (Single(constants->steering_angle) < -limit) {
            constants->steering_angle = float(-limit);
        }
    }

    // 0x08953DC4..0x08953F20: below 2 in the other sub-state, the helper's flags and the pitch are corrected by the
    // two angles (0x08CF300C's dead zone) and their difference, then clamped.
    if (word(game, frame.at(0x34u)) < 2u) {
        bool clamp = true;
        if (local_0 != 0u && u8_at(game, kState + 0x1C5u) != 0u && state38 == 3) {
            constants->steering_angle = float(single_at(game, frame.at(0xCu)));
        } else {
            const Single dead = single_at(game, kK3);
            const Single filtered = single_at(game, address_of(local_4));
            const Single first = filtered > dead ? filtered - dead : (filtered < -dead ? filtered + dead : 0.0f);
            const Single second = Single(constants->body_yaw_rate);
            const Single other = second > dead ? second - dead : (second < -dead ? second + dead : 0.0f);
            const Single difference = (first - other) * single_at(game, kK5);
            const Single product = other * difference;
            if (0.0f < product) {
                clamp = false;
            } else if ((constants->option_flags & 0x40u) != 0u && lower_clamped < travel && travel < upper) {
                clamp = false;
            } else {
                const Single clamp_value = single_at(game, kK4);
                Single correction = difference;
                if (clamp_value < correction) {
                    correction = clamp_value;
                } else if (correction < -clamp_value) {
                    correction = -clamp_value;
                }
                constants->steering_angle = float(Single(constants->steering_angle) + correction);
            }
        }
        if (clamp) {
            const Single limit = Single(chassis->max_steering_angle);
            if (limit < Single(constants->steering_angle)) {
                constants->steering_angle = float(limit);
            } else if (Single(constants->steering_angle) < -limit) {
                constants->steering_angle = float(-limit);
            }
        }
    }

    // 0x08953F24..0x08953F44: gears 1 and 2 turn the position into a sent value through scale_and_clamp_unit.
    if ((constants->gear_state - 1u) <= 1u) {
        constants->scaled_input = scale_and_clamp_unit(game, constants->steering_angle);
    }

    // 0x08953F48..0x08953FDC: the two axis amounts (zero-extended 16-bit, or the low nibble shifted) and the byte at
    // first_constants+0x510 that says an axis is engaged.
    u32 steer_amount;
    u32 brake_amount;
    u32 axis_mode;
    if (word(game, frame.at(0x68u)) != 0u) {
        steer_amount = ((static_cast<u32>(static_cast<s32>(word(game, frame.at(0x48u)))) & 0xFFFFu) << 12) & 0xFFFFu;
        axis_mode = 0u;
    } else {
        steer_amount = static_cast<u32>(static_cast<s32>(word(game, frame.at(0x48u)))) & 0xFFFFu;
        axis_mode = 1u;
    }
    if (word(game, frame.at(0x70u)) != 0u) {
        brake_amount = ((static_cast<u32>(static_cast<s32>(word(game, frame.at(0x3Cu)))) & 0xFFFFu) << 12) & 0xFFFFu;
    } else {
        brake_amount = static_cast<u32>(static_cast<s32>(word(game, frame.at(0x3Cu)))) & 0xFFFFu;
    }
    if (kFivePointFiveValue < Single(first_constants->speed)) brake_amount = 0u;
    if (word(game, frame.at(0x74u)) < 3u) {
        if (brake_amount < steer_amount) {
            brake_amount = 0u;
        } else {
            axis_mode = word(game, frame.at(0x70u)) == 0u ? 1u : 0u;  // a0 of 0x08953F74/80
            steer_amount = brake_amount;
        }
    } else if (word(game, frame.at(0x74u)) == 5u) {
        brake_amount = 0u;
    }
    first_constants->drive_direction = brake_amount > 0u ? 1u : 0u;

    Single pedal;
    if (axis_mode != 0u && steer_amount != 0u) {
        // 0x08954064..0x089541F4: an engaged axis moves first_constants+0x530 toward the amount scaled by the table picked
        // from bits 4-5 of the word(game, frame.at(0x40u)) (evaluate_mirrored_curve's curve), and the gear byte follows the brake amount.
        Single target = static_cast<float>(steer_amount) * kTwelfthThousandth;
        const u32 high = word(game, frame.at(0x40u)) & 0x60u;
        if (high == 0x20u) {
            target = Single(evaluate_mirrored_curve(game, pointer_cast<Vector4>(&g_one_pole_filter_10), 0u, target.v));
        } else if (high == 0x40u) {
            target = Single(evaluate_mirrored_curve(game, pointer_cast<Vector4>(&g_one_pole_filter_12), 0u, target.v));
        } else if (high == 0u) {
            target = Single(evaluate_mirrored_curve(game, pointer_cast<Vector4>(&g_one_pole_filter_0e), 0u, target.v));
        }
        target += (1.0f - target) * single_at(game, kBlend);
        const Single current = Single(first_constants->throttle);
        if (current < target) {
            const Single step = current + single_at(game, word(game, frame.at(0x60u)));
            pedal = target < step ? target : step;
        } else if (target < current) {
            const Single step = current - single_at(game, word(game, frame.at(0x60u)) + 4u);
            pedal = step < target ? target : step;
        } else {
            pedal = current;
        }
        first_constants->brake_active = brake_amount != 0u ? 1u : 0u;
    } else if (axis_mode == 0u && steer_amount != 0u) {
        // 0x08953FE4..0x08954024: no engaged axis but a steering amount keeps the pedal climbing to 1.
        pedal = single_at(game, word(game, frame.at(0x60u))) + Single(first_constants->throttle);
        if (1.0f < pedal) pedal = 1.0f;
        first_constants->brake_active = brake_amount != 0u ? 3u : 2u;
    } else if (axis_mode != 0u) {
        // 0x08954178..: engaged axis but no amount; below gear byte 2 the pedal drops to 0 without touching 0x510.
        const u32 gear_byte = first_constants->brake_active;
        pedal = 0.0f;
        if (gear_byte >= 2u) {
            pedal = Single(first_constants->throttle) - single_at(game, word(game, frame.at(0x60u)) + 4u);
            u32 state = gear_byte;
            if (pedal <= 0.0f) {
                pedal = 0.0f;
                if (gear_byte == 2u) {
                    first_constants->brake_active = 0u;
                    state = 0u;
                } else if (gear_byte == 3u) {
                    first_constants->brake_active = 1u;
                    state = 1u;
                }
            }
            if (state == 3u || state == 1u) first_constants->drive_direction = 1u;
        }
    } else {
        // 0x0895402C..0x089541F4: neither, so the pedal falls and the gear byte leaves 2 / 1.
        pedal = Single(first_constants->throttle) - single_at(game, word(game, frame.at(0x60u)) + 4u);
        const u32 gear_byte = first_constants->brake_active;
        if (pedal < 0.0f) {
            pedal = 0.0f;
            if (gear_byte == 2u) {
                first_constants->brake_active = 0u;
            } else if (gear_byte == 3u) {
                first_constants->brake_active = 1u;
                first_constants->drive_direction = 1u;
            } else if (gear_byte == 1u) {
                first_constants->drive_direction = 1u;
            }
        } else if (gear_byte == 3u || gear_byte == 1u) {
            first_constants->drive_direction = 1u;
        }
    }
    first_constants->throttle = float(pedal);

    // 0x08954208..0x0895431C: the steering value at first_constants+0x538 (bit 2 of the word(game, frame.at(0x40u)) selects the analog +0xA
    // axis, otherwise the sign of the +0x18 half) toward its rate table's steps.
    if ((word(game, frame.at(0x40u)) & 4u) == 0u) {
        if (static_cast<s32>(word(game, frame.at(0x50u))) != 0) {
            const Single value = single_at(game, word(game, frame.at(0x60u)) + 8u) + Single(first_constants->brake);
            first_constants->brake = float(value);
            if (1.0f < value) first_constants->brake = float(1.0f);
        } else {
            const Single value = Single(first_constants->brake) - single_at(game, word(game, frame.at(0x60u)) + 0xCu);
            first_constants->brake = float(value);
            if (value < 0.0f) first_constants->brake = float(0.0f);
        }
    } else {
        Single target = static_cast<float>(static_cast<u32>(static_cast<s32>(word(game, frame.at(0x50u)))) & 0xFFFFu) * kTwelfthThousandth;
        if (target != 0.0f) target += (1.0f - target) * single_at(game, kBlend);
        const Single current = Single(first_constants->brake);
        if (current < target) {
            const Single step = single_at(game, word(game, frame.at(0x60u)) + 8u) + current;
            first_constants->brake = float(target < step ? target : step);
        } else if (target < current) {
            const Single step = current - single_at(game, word(game, frame.at(0x60u)) + 0xCu);
            first_constants->brake = float(step < target ? target : step);
        } else {
            first_constants->brake = float(current);
        }
    }

    // 0x08954320..0x0895438C: bit 1 of first_constants+0xC follows the state bits, the gear byte and the axis amount.
    first_constants->rearm_flag = static_cast<u32>(static_cast<s32>(word(game, frame.at(0x4Cu))));
    {
        const u32 current = first_constants->state_flags;
        if ((current & 2u) == 0u) {
            if ((first_constants->new_bits & 2u) != 0u) first_constants->state_flags = current | 2u;
        } else if ((first_constants->new_bits & 2u) != 0u ||
                   ((first_constants->previous_bits & 2u) == 0u &&
                    (first_constants->angle_reset_flag == 0u || steer_amount >= 0x401u))) {
            first_constants->state_flags = current & ~2u;
        }
    }

    // 0x08954390..0x089544C4: the brake value at first_constants+0x53C (bit 4 of the word(game, frame.at(0x40u)) selects the analog +0xE half;
    // the digital path holds it while bit 1 of first_constants+0xC is set).
    if (word(game, frame.at(0x6Cu)) != 0u) {
        if (static_cast<s32>(word(game, frame.at(0x44u))) != 0) {
            const Single value = single_at(game, word(game, frame.at(0x60u)) + 0x10u) + Single(first_constants->brake_input);
            first_constants->brake_input = float(value);
            if (1.0f < value) first_constants->brake_input = float(1.0f);
        } else if ((first_constants->state_flags & 2u) == 0u) {
            const Single value = Single(first_constants->brake_input) - single_at(game, word(game, frame.at(0x60u)) + 0x14u);
            first_constants->brake_input = float(value);
            if (value < 0.0f) first_constants->brake_input = float(0.0f);
        }
    } else {
        Single target = static_cast<float>(static_cast<s32>(word(game, frame.at(0x44u)))) * kTwelfthThousandth;
        if (target != 0.0f) target += (1.0f - target) * single_at(game, kBlend);
        const Single current = Single(first_constants->brake_input);
        if (current < target) {
            const Single step = current + single_at(game, word(game, frame.at(0x60u)) + 0x10u);
            first_constants->brake_input = float(target < step ? target : step);
        } else if (target < current) {
            if ((first_constants->state_flags & 2u) != 0u) {
                first_constants->brake_input = float(current);
            } else {
                const Single step = current - single_at(game, word(game, frame.at(0x60u)) + 0x14u);
                first_constants->brake_input = float(step < target ? target : step);
            }
        } else {
            first_constants->brake_input = float(current);
        }
    }

    // 0x089544C4..0x089544FC: the axes' zero test (a2), the block and the two changes, then first_constants+0x534 keeps the
    // pedal and 0x08956758 the wheel position.
    const u32 both_zero = static_cast<s32>(word(game, frame.at(0x48u))) == 0 && static_cast<s32>(word(game, frame.at(0x3Cu))) == 0 ? 1u : 0u;
    update_release_factor_and_flags(game, car, word(game, frame.at(0x74u)), both_zero, word(game, frame.at(0x64u)));
    first_constants->throttle_input = first_constants->throttle;
    set_all_wheels_value(game, car, first_constants->brake);
}

} // namespace gt::game
