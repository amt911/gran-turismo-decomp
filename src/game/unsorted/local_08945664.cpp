// Functions that share the helpers of this file.
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The FPU's sum and product, kept out of line so that the first operand stays first: with two NaNs it decides the one that comes out.
[[gnu::noinline]] float plus(float left, float right) { return left + right; }
[[gnu::noinline]] float times(float left, float right) { return psp_mul(left, right); }

} // namespace

// Traction control of a car; `control` is its controller with the gains at +0x20..+0x2C. The driven wheels' grip, slip and torque give
// a cut factor that scales the throttle at constants+0x534 (above 100 km/h through a spring filter). The early ends and the low-speed
// path finish in the jump to 0x08945654(constants).
GT_FUNCTION(0x08945664u, func_08945664, Void, (Game &game, u32 car, u32 control)) {
    constexpr u32 kRace = 0x08CDE508u;
    Frame frame(game, 0x60u);
    const u32 follower_slot = frame.at(0x4u);
    const u32 lead_slot = frame.at(0x8u);
    const u32 limit_slip_slot = frame.at(0x0u);
    const u32 constants = word(game, car + 8u);
    const u32 active = func_08945630(game, control);
    const u32 state = word(game, car + 0xCu);
    const s32 kind = s8_at(game, constants + 3u);
    put8(game, constants + 0x731u, active);
    const u32 drivetrain = state + 0x270u;
    const bool assisted = kind == 2 || u8_at(game, constants + 0xEu) != 0u;
    put(game, follower_slot, 0u);
    put(game, lead_slot, 0u);
    const u32 opponent = func_0894D050(game, word(game, car));
    if (!assisted) {
        const s32 result = static_cast<s32>(func_089445D8(game, car, 1u));
        put(game, lead_slot, opponent);
        put(game, follower_slot, 0u);
        if (result > 0) {
            const u32 follower = func_089444F8(game, car, 1, 0u, 0u);
            put(game, follower_slot, follower);
            put(game, lead_slot, opponent);
            if (follower == 0u) {
                put8(game, constants + 0x731u, 0u);
                put(game, lead_slot, opponent);
            }
        }
    }
    const bool manual = u8_at(game, constants + 0x5F8u) == 0u || (opponent == 0u && u8_at(game, constants + 0x69Du) == 4u);
    const u32 engaged = u8_at(game, constants + 0x731u);
    if ((engaged == 0u && !manual) || func_089557BC(game, car) != 0u) {
        frame.close();
        func_08945654(game, constants);
        return;
    }
    const u32 lead = word(game, lead_slot);  // reloaded from the frame after the call
    const bool limit_slip = lead == 0u && !manual && !assisted;
    put(game, limit_slip_slot, limit_slip ? 1u : 0u);
    if (float_at(game, constants + 0x57Cu) <= 0.0f) return;
    if (u8_at(game, constants + 0x5F9u) == 0u) {
        frame.close();
        func_08945654(game, constants);
        return;
    }
    if (!(0.0f < float_at(game, constants + 0x534u))) return;

    float grip = 1.0f;
    float tyre = 1.0f;
    float wheel_term = 1.0f;
    float slip = 0.0f;
    float torque = 0.0f;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 layout = u8_at(game, drivetrain);
        bool driven = true;
        if (layout == 1u) {
            driven = index < 2u;
        } else if (layout == 0u || layout - 5u <= 2u) {
            driven = index >= 2u;
        }
        if (!driven) continue;
        const u32 wheel = func_08955300(game, car, index);
        const u32 tyre_state = func_0894268C(game, state, index, u8_at(game, wheel + 0xE9u));
        const float ratio = float_at(game, wheel + 0x3Cu);
        bool loaded;
        if (word(game, limit_slip_slot) != 0u) {
            float speed;
            if (u8_at(game, tyre_state + 0x251u) == 0u) {
                const float factor = func_08B49CC8(game, float_at(game, wheel + 0x24u));
                const float target = static_cast<float>(u8_at(game, kRace + 0x167u));
                speed = times(times(target, float_of(0x3E8E38E4u)), factor);
            } else {
                const u32 velocity = func_089554A8(game, car, index);
                const float along = times(float_at(game, velocity + 0x10u), float_at(game, wheel + 0x2Cu));
                speed = plus(times(float_at(game, velocity + 0xCu), float_at(game, wheel + 0x30u)), along);
            }
            if (speed < 0.0f) speed = -speed;
            loaded = 0.0f < float_at(game, wheel + 0x54u);
            if (loaded && slip < speed) slip = speed;
        } else {
            loaded = 0.0f < float_at(game, wheel + 0x54u);
        }
        if (loaded && ratio < grip) {
            grip = ratio;
            tyre = float_at(game, tyre_state + 0x164u);
            wheel_term = float_at(game, wheel + 0x38u);
        }
        torque = plus(times(float_at(game, wheel + 0x58u), float_at(game, drivetrain + (index >> 1) * 4u + 0xA8u)), torque);
    }
    if (!manual) tyre = times(tyre, float_at(game, control + 0x2Cu));

    if (u8_at(game, kRace + 0x190u) != 0u) {
        const float unit = float_of(0x4031C71Du);
        const float speed = float_at(game, constants + 0x6C4u);
        const float start = times(static_cast<float>(u8_at(game, kRace + 0x191u)), unit);
        if (start < speed) {
            const float end = times(static_cast<float>(u8_at(game, kRace + 0x192u)), unit);
            float boost = times(static_cast<float>(u8_at(game, kRace + 0x193u)), float_of(0x3C23D70Au));
            if (speed < end) boost = times(boost, (speed - start) / (end - start));
            tyre = times(boost + 1.0f, tyre);
        }
    }

    const u32 gear = u8_at(game, drivetrain + 2u);
    const float base = float_at(game, constants + 0x6ACu);
    const u32 gear_side = u8_at(game, constants + 0x5F8u);
    float drive = plus(times(base, float_at(game, drivetrain + gear * 4u + 0xA8u)), torque);
    if (gear_side == 0u) drive = -drive;
    float force = drive / float_at(game, drivetrain + gear_side * 4u + 0x58u);
    if (func_0895BBC4(game, drivetrain) != 0u && u8_at(game, constants + 0x5F8u) != 0u) {
        force = drive / times(float_at(game, drivetrain + 0x5Cu), float_at(game, constants + 0x5F0u));
    }
    const float limit = float_at(game, constants + 0x57Cu);
    const float demand = force / limit;
    const float gain = times(manual ? 3.0f : float_at(game, control + 0x20u), wheel_term);
    float cut;
    if (word(game, lead_slot) != 0u) {
        const u32 rpm = u16_at(game, state + 0x23Cu);
        const s32 excess = static_cast<s32>((rpm + u16_at(game, drivetrain + 0x36u)) >> 1) - s16_at(game, constants + 0x58Eu);
        cut = times(times(float_at(game, control + 0x20u), 5.0f), static_cast<float>(excess)) / static_cast<float>(rpm);
    } else {
        cut = plus(times(grip - tyre, gain), demand);
    }
    if (cut < 0.0f) {
        cut = 0.0f;
    } else if (1.0f < cut) {
        cut = 1.0f;
    }
    const float reserve = float_at(game, constants + 0x580u);
    const float lowest = reserve / plus(limit, reserve);
    const float span = 1.0f - lowest;
    float factor = plus(times(span, cut), lowest);

    if (word(game, limit_slip_slot) != 0u) {
        const float threshold = float_at(game, control + 0x28u);
        float capped = 1.0f;
        if (threshold < slip) {
            float scale;
            if (word(game, follower_slot) != 0u) {
                const float follower_gain = func_0894F1A0(game, word(game, follower_slot));
                scale = 1.0f - times(slip - threshold, follower_gain);
            } else {
                scale = 1.0f - times(slip - threshold, float_at(game, control + 0x24u));
            }
            if (scale < 0.0f) scale = 0.0f;
            float part = times(scale, span);
            if (word(game, 0x08CF2EA0u) != 0u) {
                scale = times(times(demand, float_at(game, 0x08CF2E9Cu)), scale);
                if (1.0f < scale) scale = 1.0f;
                part = times(scale, span);
            }
            capped = plus(lowest, part);
        }
        if (capped < factor) factor = capped;
    }

    if (float_at(game, constants + 0x6C4u) < float_of(0x41DE38E4u)) {
        if (factor < 1.0f && u8_at(game, constants + 0x731u) != 0u) put8(game, constants + 0x731u, 2u);
        put_float(game, constants + 0x534u, times(factor, float_at(game, constants + 0x534u)));
        frame.close();
        func_08945654(game, constants);
        return;
    }

    const float throttle = float_at(game, constants + 0x534u);
    float position = float_at(game, constants + 0x570u);
    float velocity = float_at(game, constants + 0x574u);
    const float sixtieth = float_of(0x3C88AB7Cu);
    const float wanted = times(times(factor, throttle), 1.1f);
    velocity = plus(times(plus(times(wanted - position, 500.0f), times(velocity, -50.0f)), sixtieth), velocity);
    put_float(game, constants + 0x574u, velocity);
    position = plus(position, times(velocity, sixtieth));
    put_float(game, constants + 0x570u, position);
    if (throttle < position) {
        put_float(game, constants + 0x570u, throttle);
        put(game, constants + 0x574u, 0u);
    } else if (position < 0.0f) {
        put_float(game, constants + 0x574u, 0.0f);
        put_float(game, constants + 0x570u, 0.0f);
    }
    if (float_at(game, constants + 0x570u) < throttle) {
        if (u8_at(game, constants + 0x731u) != 0u) put8(game, constants + 0x731u, 2u);
        put_float(game, constants + 0x534u, float_at(game, constants + 0x570u));
    }
}

} // namespace gt::game
