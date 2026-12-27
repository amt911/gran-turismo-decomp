// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08945664u, func_08945664, Void, (Game &game, Ptr<Car> car, Ptr<Object_08945630> control)) {
    constexpr u32 kRace = 0x08CDE508u;
    Frame frame(game, 0x60u);
    const u32 follower_slot = frame.at(0x4u);
    const u32 lead_slot = frame.at(0x8u);
    const u32 limit_slip_slot = frame.at(0x0u);
    const Ptr<CarState> constants = car->state;
    const u32 active = func_08945630(game, control);
    const Ptr<CarRecord> state = car->record;
    const s32 kind = constants->f3;
    constants->f731 = active;
    const Ptr<Object_0893EB08> drivetrain = address_of(state->f270);
    const bool assisted = kind == 2 || constants->fE != 0u;
    put(game, follower_slot, 0u);
    put(game, lead_slot, 0u);
    const u32 opponent = func_0894D050(game, car->world);
    if (!assisted) {
        const s32 result = static_cast<s32>(func_089445D8(game, car, 1u));
        put(game, lead_slot, opponent);
        put(game, follower_slot, 0u);
        if (result > 0) {
            const u32 follower = func_089444F8(game, car, 1, 0u, 0u);
            put(game, follower_slot, follower);
            put(game, lead_slot, opponent);
            if (follower == 0u) {
                constants->f731 = 0u;
                put(game, lead_slot, opponent);
            }
        }
    }
    const bool manual = constants->f5F8 == 0u || (opponent == 0u && constants->f69D == 4u);
    const u32 engaged = constants->f731;
    if ((engaged == 0u && !manual) || func_089557BC(game, car) != 0u) {
        frame.close();
        func_08945654(game, constants);
        return;
    }
    const u32 lead = word(game, lead_slot);  // reloaded from the frame after the call
    const bool limit_slip = lead == 0u && !manual && !assisted;
    put(game, limit_slip_slot, limit_slip ? 1u : 0u);
    if (constants->f57C <= 0.0f) return;
    if (constants->f5F9 == 0u) {
        frame.close();
        func_08945654(game, constants);
        return;
    }
    if (!(0.0f < constants->f534)) return;

    float grip = 1.0f;
    float tyre = 1.0f;
    float wheel_term = 1.0f;
    float slip = 0.0f;
    float torque = 0.0f;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 layout = drivetrain->f0;
        bool driven = true;
        if (layout == 1u) {
            driven = index < 2u;
        } else if (layout == 0u || layout - 5u <= 2u) {
            driven = index >= 2u;
        }
        if (!driven) continue;
        const Ptr<Object_08945664_wheel> wheel = func_08955300(game, car, index);
        const Ptr<Object_08945664_tyre_state> tyre_state = func_0894268C(game, state, index, wheel->fE9);
        const float ratio = wheel->f3C;
        bool loaded;
        if (word(game, limit_slip_slot) != 0u) {
            float speed;
            if (tyre_state->f251 == 0u) {
                const float factor = func_08B49CC8(game, wheel->f24);
                const float target = static_cast<float>(u8_at(game, kRace + 0x167u));
                speed = times(times(target, float_of(0x3E8E38E4u)), factor);
            } else {
                const u32 velocity = func_089554A8(game, car, index);
                const float along = times(Ptr<Object_08945664_velocity>(velocity)->f10, wheel->f2C);
                speed = plus(times(Ptr<Object_08945664_velocity>(velocity)->fC, wheel->f30), along);
            }
            if (speed < 0.0f) speed = -speed;
            loaded = 0.0f < wheel->f54;
            if (loaded && slip < speed) slip = speed;
        } else {
            loaded = 0.0f < wheel->f54;
        }
        if (loaded && ratio < grip) {
            grip = ratio;
            tyre = tyre_state->f164;
            wheel_term = wheel->f38;
        }
        torque = plus(times(wheel->f58, drivetrain->fA8[index >> 1]), torque);
    }
    if (!manual) tyre = times(tyre, control->f2C);

    if (u8_at(game, kRace + 0x190u) != 0u) {
        const float unit = float_of(0x4031C71Du);
        const float speed = constants->speed;
        const float start = times(static_cast<float>(u8_at(game, kRace + 0x191u)), unit);
        if (start < speed) {
            const float end = times(static_cast<float>(u8_at(game, kRace + 0x192u)), unit);
            float boost = times(static_cast<float>(u8_at(game, kRace + 0x193u)), float_of(0x3C23D70Au));
            if (speed < end) boost = times(boost, (speed - start) / (end - start));
            tyre = times(boost + 1.0f, tyre);
        }
    }

    const u32 gear = drivetrain->f2;
    const float base = constants->f6AC;
    const u32 gear_side = constants->f5F8;
    float drive = plus(times(base, drivetrain->fA8[gear]), torque);
    if (gear_side == 0u) drive = -drive;
    float force = drive / drivetrain->f58[gear_side];
    if (func_0895BBC4(game, drivetrain) != 0u && constants->f5F8 != 0u) {
        force = drive / times(drivetrain->f58[1u], constants->f5F0);
    }
    const float limit = constants->f57C;
    const float demand = force / limit;
    const float gain = times(manual ? 3.0f : float(control->f20), wheel_term);
    float cut;
    if (word(game, lead_slot) != 0u) {
        const u32 rpm = state->f170.fCC;
        const s32 excess = static_cast<s32>((rpm + drivetrain->f36[0u]) >> 1) - constants->f58E;
        cut = times(times(control->f20, 5.0f), static_cast<float>(excess)) / static_cast<float>(rpm);
    } else {
        cut = plus(times(grip - tyre, gain), demand);
    }
    if (cut < 0.0f) {
        cut = 0.0f;
    } else if (1.0f < cut) {
        cut = 1.0f;
    }
    const float reserve = constants->f580;
    const float lowest = reserve / plus(limit, reserve);
    const float span = 1.0f - lowest;
    float factor = plus(times(span, cut), lowest);

    if (word(game, limit_slip_slot) != 0u) {
        const float threshold = control->f28;
        float capped = 1.0f;
        if (threshold < slip) {
            float scale;
            if (word(game, follower_slot) != 0u) {
                const float follower_gain = func_0894F1A0(game, word(game, follower_slot));
                scale = 1.0f - times(slip - threshold, follower_gain);
            } else {
                scale = 1.0f - times(slip - threshold, control->f24);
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

    if (constants->speed < float_of(0x41DE38E4u)) {
        if (factor < 1.0f && constants->f731 != 0u) constants->f731 = 2u;
        constants->f534 = times(factor, constants->f534);
        frame.close();
        func_08945654(game, constants);
        return;
    }

    const float throttle = constants->f534;
    float position = constants->f570;
    float velocity = constants->f574;
    const float sixtieth = float_of(0x3C88AB7Cu);
    const float wanted = times(times(factor, throttle), 1.1f);
    velocity = plus(times(plus(times(wanted - position, 500.0f), times(velocity, -50.0f)), sixtieth), velocity);
    constants->f574 = velocity;
    position = plus(position, times(velocity, sixtieth));
    constants->f570 = position;
    if (throttle < position) {
        constants->f570 = throttle;
        constants->f574 = 0.0f;
    } else if (position < 0.0f) {
        constants->f574 = 0.0f;
        constants->f570 = 0.0f;
    }
    if (constants->f570 < throttle) {
        if (constants->f731 != 0u) constants->f731 = 2u;
        constants->f534 = constants->f570;
    }
}

} // namespace gt::game
