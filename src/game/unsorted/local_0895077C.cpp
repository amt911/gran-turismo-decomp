// Functions that share the helpers of this file.
#include "gt/globals/08CDE.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_s(float value) {
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

// --- 0x0895077C ------------------------------------------------------------------------------------------------------
// a0 = A (a state record), a1 = B (the output record), a2 = C (a settings record, only +0xCE is read). Fills B from A: the
// gear/wheel table at B+0x58.., the spring/damper values at B+0xA8.., and the clamps at B+0x10/+0x34/+0x38/+0x48.
GT_FUNCTION(0x0895077Cu, build_drivetrain_parameters, Void, (Game &game, Ptr<Object_0893C2C0> A, Ptr<Object_0893EB08> B, Ptr<Object_0895077C_2> C)) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0);
    const float k_gravity = float_of(0x411CCCCDu);  // 9.8
    const float k_hundredth = float_of(0x3C23D70Au); // 0.01
    const float k_tenth = float_of(0x3DCCCCCDu);     // 0.1
    const float k_milli = float_of(0x3A83126Fu);     // 0.001

    classify_drivetrain(game, A, address_of(B->f0), address_of(B->f1), address_of(B->f2), address_of(B->f3), address_of(B->f8), address_of(B->fC));
    B->f16 = A->f12C;
    B->f17 = A->f12D;
    clamp_byte_pair_to_step(game, B + 0x16u, B + 0x17u);
    for (u32 i = 0; i < 2u; ++i) {
        const u32 value = find_byte_in_table(game, static_cast<u32>(A->f168[i]));
        B->f14[i] = value;
    }
    set_flags_by_kind(game, B->f0, sp);
    for (u32 i = 0; i < 2u; ++i) {
        if (u8_at(game, sp + i) == 0u) {
            if (B->f14[i] != 0u) B->f14[i] = 0u;
        } else {
            if (B->f14[i] == 0u) B->f14[i] = 2u;
        }
    }
    // Per wheel pair: three scaled floats at B+0x1C/+0x24/+0x2C chosen by the mode byte at B+0x14+i.
    for (u32 i = 0; i < 2u; ++i) {
        const u32 mode = B->f14[i];
        if (mode >= 8u) continue;
        const float x = static_cast<float>((static_cast<s32>(A->f16A[i])));
        const float y = static_cast<float>((static_cast<s32>(A->f16C[i])));
        const float z = static_cast<float>((static_cast<s32>(A->f16E[i])));
        switch (mode) {
        case 0u:
        case 1u:
        case 2u:
            B->f1C[i] = 0.0f;
            B->f24[i] = 0.0f;
            B->f2C[i] = 0.0f;
            break;
        case 3u:
        case 4u:
        case 6u:
            B->f1C[i] = x * k_gravity;
            B->f24[i] = y * k_hundredth;
            B->f2C[i] = z * k_hundredth;
            break;
        case 5u:
            B->f1C[i] = x * x;
            B->f2C[i] = 0.0f;
            B->f24[i] = (y * k_tenth) * k_gravity;
            break;
        default: // 7
            B->f1C[i] = x * k_hundredth;
            B->f24[i] = y * k_hundredth;
            B->f2C[i] = z * k_hundredth;
            break;
        }
    }

    // B+0x10 (the last wheel index in use): from A+0x155 unless A+0x156/+0x157 ask for a rebuild of the halfword list at A+0x138.
    const u32 flag_156 = A->f156;
    const u32 flag_157 = A->f157;
    u32 value_155 = A->f155;
    bool rebuild;
    if (flag_156 != 0u) {
        rebuild = flag_157 != 0u;
    } else if (flag_157 == 0u) {
        rebuild = false;
    } else if (value_155 < 3u) {
        rebuild = false;
    } else {
        rebuild = A->f138[1u] == 0;
    }
    if (rebuild) {
        const u32 argument_value = flag_157 == 0xFFu ? 0xFFu : flag_157 * 10u;
        for (u32 i = 0; i < 10u; ++i) A->f138[i] = 0xFFFFu;
        build_gear_ratio_table(game, A, argument_value, A + 0x138u, 0u);
        value_155 = A->f155;
    }
    B->f10 = value_155;

    // B+0x11 from A+0x158 (5 becomes 2), then both clamped against each other.
    B->f11 = A->f158;
    if (A->f158 == 5u) B->f11 = 2u;
    u32 count = B->f10;   // s0
    u32 kind = B->f11;    // a0
    const u32 count_before = count;
    if (count_before >= 10u) {
        count = 9u;
        B->f10 = 9u;
        kind = B->f11;
    } else if (count_before == 0u) {
        count = 1u;
        B->f10 = 1u;
        kind = B->f11;
    } else {
        kind = B->f11;
        bool done = false;
        if (kind == 3u && count_before != 1u) {
            count = 1u;
            B->f10 = 1u;
            done = true;
        }
        if (!done && A->f158 == 1u && count_before < 2u) {
            B->f11 = 0u;
            kind = 0u;
        }
    }
    B->f13 = 0u;
    if (kind < 9u && (((1u << (kind & 31u)) & 0x166u) != 0u)) B->f13 = 1u;

    // Stiffness table B+0x58+4k, k = 0..count: 4000 (or 3500 for k = 0) when A's halfword k is below 100, else the halfword; all * 0.001.
    const s32 base_half = A->f150;
    const float base = (base_half < 500) ? float_of(0x457A0000u) : static_cast<float>(base_half);
    const float scale = base * k_milli;  // f20
    for (u32 k = 0; k <= count; ++k) {
        const s32 half = A->f138[k];
        float value;
        if (half < 100) {
            if (k >= 2u) {
                count = k - 1u;
                B->f10 = count;
                break;
            }
            value = (k == 1u ? float_of(0x457A0000u) : float_of(0x455AC000u)) * k_milli;
        } else {
            value = static_cast<float>(half) * k_milli;
        }
        B->f58[k] = scale * value;
    }
    const float first = B->f58[0u];
    const float negated = -first;
    B->f58[0u] = negated;

    const u32 mode_154 = A->f154;
    if (mode_154 != 0u && mode_154 != 4u) {
        const s32 half = A->f152;
        if (half >= 500) {
            float factor = static_cast<float>(half) * k_milli;
            if (mode_154 == 2u) {
                factor = factor / scale;
                B->f58[0u] = negated * factor;
                for (u32 k = 5u; k <= count; ++k) B->f58[k] = factor * B->f58[k];
            } else if (mode_154 == 3u) {
                factor = factor / scale;
                B->f58[0u] = negated * factor;
                for (u32 k = 3u; k < 5u; ++k) B->f58[k] = factor * B->f58[k];
            } else if (mode_154 == 1u) {
                for (u32 k = 0; k <= count; ++k) B->f58[k] = factor * B->f58[k];
            }
        }
    }

    // The two axle records: compute_entry_dimensions fills B+0xA8/+0xB8/+0xC0 (+4 each), the reciprocal goes to B+0xB0.
    for (u32 i = 0; i < 2u; ++i) {
        compute_entry_dimensions(game, A, i, address_of(B->fA8[i]), address_of(B->fB8[i]), address_of(B->fC0[i]));
        const float spring = B->fA8[i];
        if (!(spring == 0.0f)) B->fB0[i] = 1.0f / spring;
    }
    B->f4 = 0u;
    if (B->f0 == 5u) {
        if (!(B->fA8[0u] == B->fA8[1u])) B->f4 = 1u;
    }
    if (A->f154 == 4u) B->f4 = 1u;

    // Two ratios from A's halfwords at +0x174/+0x176 (* 0.01), kept at sp+4/+8.
    for (u32 i = 0; i < 2u; ++i) put_float(game, sp + 4u + 4u * i, static_cast<float>(A->f174[i]) * k_hundredth);
    for (u32 i = 0; i < 2u; ++i) {
        const float ratio = float_at(game, sp + 4u + 4u * i);
        if (!(ratio == 0.0f)) {
            const float spring = B->fA8[i];
            const float inverse = B->fB0[i];
            const float scaled = spring / ratio;
            const float middle = ratio * inverse;
            B->fE8[i] = inverse * middle;
            B->fD0[i] = scaled;
        }
    }
    const float period = static_cast<float>((static_cast<s32>(A->fB8))) * k_milli;
    B->f18 = period;
    if (A->fB8 != 0u) B->fE4 = 1.0f / period;
    const u32 flag_04 = B->f4;
    for (u32 i = 0; i < 2u; ++i) {
        float weight = static_cast<float>(A->f164[i]) * k_hundredth;
        if (flag_04 != 0u) {
            const u32 other = B->f2;
            if (other != i) weight = weight * (B->fA8[other] / B->fA8[i]);
        }
        const float ratio = float_at(game, sp + 4u + 4u * i);
        const float twice = ratio + ratio;
        B->fD8[i] = (weight * scale) + twice;
    }
    const float sum = B->fD8[0u] + B->fD8[1u];
    B->fE0 = 1.0f / sum;
    count = B->f10;
    B->f34 = A->f160 * 10u;
    B->f36[0u] = A->fBE * 100u;
    const float divisor = B->fA8[B->f2];
    for (u32 k = 0; k <= count; ++k) {
        B->f80[k] = B->f58[k] / divisor;
    }
    if (func_08950770(game, B) != 0u) {
        B->f34 = C->fCE;
    } else {
        const s32 lowest = static_cast<s32>(B->f34) - 100;
        const s32 limit = static_cast<s32>(C->fCE);
        if (lowest < limit) B->f34 = static_cast<u32>(limit + 100);
    }

    if (count >= 2u) {
        const u32 height = B->f36[0u];
        const u32 start = B->f34;
        const float height_scaled = static_cast<float>((static_cast<s32>(height))) * float_of(0x3DD67750u);
        const float k_sixty = float_of(0x42700000u);
        const float k_two_pi = float_of(0x40C90FDBu);
        const float k_ratio = float_of(0x4031C71Du);
        const s32 floor_limit = static_cast<s32>(start + 0x1F4u);
        for (u32 j = 0; j + 2u <= count; ++j) {  // n - 1 iterations: the original tests a3 = j + 2 < n after each
            B->f36[j + 1u] = height;
            const bool flagged = g_08CDE666 != 0u;
            float numerator = height_scaled * B->f58[j + 2u];
            numerator = numerator / B->f58[j + 1u];
            numerator = (numerator * k_sixty) / k_two_pi;
            s32 target = trunc_s(numerator);
            if (flagged && j == 0u) {
                const s32 sum_start = target + static_cast<s32>(start);
                target = (sum_start + static_cast<s32>(static_cast<u32>(sum_start) >> 31)) >> 1;
            }
            float drop = B->f80[j + 2u] * k_ratio;
            drop = (drop * k_sixty) / k_two_pi;
            const s32 low = target - trunc_s(drop);
            B->f48[j] = static_cast<u32>(low > floor_limit ? low : floor_limit);
        }
    }
    if (func_0895BBC4(game, B) != 0u) {
        count = B->f10;
        if (count >= 2u) {
            for (u32 j = 0; j + 2u <= count; ++j) {
                B->f58[j + 2u] = B->f58[j + 2u] / B->f58[1u];
            }
        }
    }
    classify_value_into_band(game, B);
    if (A->f1 == 5u) {
        B->f12 = 4u;
    }
}

} // namespace gt::game
