// Structured rewrites of functions from 08945664 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08945664_r2228 {

using namespace gt::game::structured;

// Traction control of a car (argument 0; argument 1 is its controller with the gains at +0x20..+0x2C). The driven wheels'
// grip, slip and torque give a cut factor that scales the throttle at constants+0x534 (above 100 km/h through a spring
// filter). Always ends in the tail call 0x08945654(constants).
void func_08945664(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kRace = 0x08CDE508u;
    const u32 car = argument(ctx, 0);
    const u32 control = argument(ctx, 1);
    u32 constants = 0u;
    // Returns true: the function ends in the jump to 0x08945654, taken after the frame is closed.
    const bool forward = [&]() -> bool {
        GuestFrame frame(ctx, 0x60u);
        const u32 follower_slot = frame.at(0x4u);
        const u32 lead_slot = frame.at(0x8u);
        const u32 limit_slip_slot = frame.at(0x0u);
        constants = word(rt, car + 8u);
        const u32 active = call(rt, ctx, 0x08945630u, {control});
        const u32 state = word(rt, car + 0xCu);
        const s32 kind = s8_at(rt, constants + 3u);
        put8(rt, constants + 0x731u, active);
        const u32 drivetrain = state + 0x270u;
        const bool assisted = kind == 2 || u8_at(rt, constants + 0xEu) != 0u;
        put(rt, follower_slot, 0u);
        put(rt, lead_slot, 0u);
        const u32 opponent = call(rt, ctx, 0x0894D050u, {word(rt, car)});
        u32 follower = 0u;
        u32 lead = 0u;
        if (!assisted) {
            const u32 previous = opponent;
            const s32 result = signed_of(call(rt, ctx, 0x089445D8u, {car, 1u}));
            lead = previous;
            put(rt, lead_slot, previous);
            put(rt, follower_slot, 0u);
            if (result > 0) {
                follower = call(rt, ctx, 0x089444F8u, {car, 1u, 0u, 0u});
                put(rt, follower_slot, follower);
                put(rt, lead_slot, previous);
                if (follower == 0u) {
                    put8(rt, constants + 0x731u, 0u);
                    put(rt, lead_slot, previous);
                }
            }
        }
        const bool manual = u8_at(rt, constants + 0x5F8u) == 0u || (opponent == 0u && u8_at(rt, constants + 0x69Du) == 4u);
        const u32 engaged = u8_at(rt, constants + 0x731u);
        if (engaged == 0u && !manual) {
            give(ctx, engaged);
            return true;
        }
        if (call(rt, ctx, 0x089557BCu, {car}) != 0u) {
            give(ctx, word(rt, lead_slot));
            return true;
        }
        lead = word(rt, lead_slot);  // reloaded from the frame after the call
        const bool limit_slip = lead == 0u && !manual && !assisted;
        put(rt, limit_slip_slot, limit_slip ? 1u : 0u);
        give(ctx, lead);
        if (float_at(rt, constants + 0x57Cu) <= 0.0f) return false;
        const u32 enabled = u8_at(rt, constants + 0x5F9u);
        give(ctx, enabled);
        if (enabled == 0u) return true;
        if (!(0.0f < float_at(rt, constants + 0x534u))) return false;

        float grip = 1.0f;
        float tyre = 1.0f;
        float wheel_term = 1.0f;
        float slip = 0.0f;
        float torque = 0.0f;
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 layout = u8_at(rt, drivetrain);
            bool driven = true;
            if (layout == 1u) {
                driven = index < 2u;
            } else if (layout == 0u || layout - 5u <= 2u) {
                driven = index >= 2u;
            }
            if (!driven) continue;
            const u32 wheel = call(rt, ctx, 0x08955300u, {car, index});
            const u32 tyre_state = call(rt, ctx, 0x0894268Cu, {state, index, u8_at(rt, wheel + 0xE9u)});
            const float ratio = float_at(rt, wheel + 0x3Cu);
            bool loaded;
            if (word(rt, limit_slip_slot) != 0u) {
                float speed;
                if (u8_at(rt, tyre_state + 0x251u) == 0u) {
                    const float factor = call_float(rt, ctx, 0x08B49CC8u, {car}, {float_at(rt, wheel + 0x24u)});
                    const float target = static_cast<float>(u8_at(rt, kRace + 0x167u));
                    speed = psp_mul(factor, psp_mul(target, float_of(0x3E8E38E4u)));
                } else {
                    const u32 velocity = call(rt, ctx, 0x089554A8u, {car, index});
                    speed = float_at(rt, velocity + 0x10u) * float_at(rt, wheel + 0x2Cu) +
                            float_at(rt, velocity + 0xCu) * float_at(rt, wheel + 0x30u);
                }
                if (speed < 0.0f) speed = -speed;
                loaded = 0.0f < float_at(rt, wheel + 0x54u);
                if (loaded && slip < speed) slip = speed;
            } else {
                loaded = 0.0f < float_at(rt, wheel + 0x54u);
            }
            if (loaded && ratio < grip) {
                grip = ratio;
                tyre = float_at(rt, tyre_state + 0x164u);
                wheel_term = float_at(rt, wheel + 0x38u);
            }
            torque = torque + float_at(rt, wheel + 0x58u) * float_at(rt, drivetrain + (index >> 1) * 4u + 0xA8u);
        }
        if (!manual) tyre = tyre * float_at(rt, control + 0x2Cu);

        if (u8_at(rt, kRace + 0x190u) != 0u) {
            const float unit = float_of(0x4031C71Du);
            const float speed = float_at(rt, constants + 0x6C4u);
            const float start = static_cast<float>(u8_at(rt, kRace + 0x191u)) * unit;
            if (start < speed) {
                const float end = static_cast<float>(u8_at(rt, kRace + 0x192u)) * unit;
                float boost = static_cast<float>(u8_at(rt, kRace + 0x193u)) * float_of(0x3C23D70Au);
                if (speed < end) boost = boost * ((speed - start) / (end - start));
                tyre = tyre * (boost + 1.0f);
            }
        }

        const u32 gear = u8_at(rt, drivetrain + 2u);
        const float base = float_at(rt, constants + 0x6ACu);
        const u32 gear_side = u8_at(rt, constants + 0x5F8u);
        float drive = base * float_at(rt, drivetrain + gear * 4u + 0xA8u) + torque;
        if (gear_side == 0u) drive = -drive;
        float force = drive / float_at(rt, drivetrain + gear_side * 4u + 0x58u);
        if (call(rt, ctx, 0x0895BBC4u, {drivetrain}) != 0u && u8_at(rt, constants + 0x5F8u) != 0u) {
            force = drive / (float_at(rt, drivetrain + 0x5Cu) * float_at(rt, constants + 0x5F0u));
        }
        const float limit = float_at(rt, constants + 0x57Cu);
        const float demand = force / limit;
        const float gain = (manual ? 3.0f : float_at(rt, control + 0x20u)) * wheel_term;
        float cut;
        if (word(rt, lead_slot) != 0u) {
            const u32 rpm = u16_at(rt, state + 0x23Cu);
            const s32 excess = signed_of((rpm + u16_at(rt, drivetrain + 0x36u)) >> 1) - s16_at(rt, constants + 0x58Eu);
            cut = (float_at(rt, control + 0x20u) * 5.0f) * static_cast<float>(excess) / static_cast<float>(rpm);
        } else {
            cut = demand + gain * (grip - tyre);
        }
        if (cut < 0.0f) {
            cut = 0.0f;
        } else if (1.0f < cut) {
            cut = 1.0f;
        }
        const float reserve = float_at(rt, constants + 0x580u);
        const float floor = reserve / (limit + reserve);
        const float span = 1.0f - floor;
        float factor = floor + cut * span;

        give(ctx, word(rt, limit_slip_slot));
        if (word(rt, limit_slip_slot) != 0u) {
            const float threshold = float_at(rt, control + 0x28u);
            float capped = 1.0f;
            if (threshold < slip) {
                float scale;
                if (word(rt, follower_slot) != 0u) {
                    const float follower_gain = call_float(rt, ctx, 0x0894F1A0u, {word(rt, follower_slot)});
                    scale = 1.0f - (slip - threshold) * follower_gain;
                } else {
                    scale = 1.0f - (slip - threshold) * float_at(rt, control + 0x24u);
                }
                if (scale < 0.0f) scale = 0.0f;
                float part = scale * span;
                give(ctx, 0x08CF0000u);  // lui $v0, 0x1
                if (word(rt, 0x08CF2EA0u) != 0u) {
                    scale = scale * (demand * float_at(rt, 0x08CF2E9Cu));
                    give(ctx, 0x08CF0000u);  // lui $v0, 0x1
                    if (1.0f < scale) scale = 1.0f;
                    part = scale * span;
                }
                capped = floor + part;
            }
            if (capped < factor) factor = capped;
        }

        if (float_at(rt, constants + 0x6C4u) < float_of(0x41DE38E4u)) {
            if (factor < 1.0f) {
                const u32 flag = u8_at(rt, constants + 0x731u);
                give(ctx, flag);
                if (flag != 0u) {
                    give(ctx, 2u);
                    put8(rt, constants + 0x731u, 2u);
                }
            }
            put_float(rt, constants + 0x534u, factor * float_at(rt, constants + 0x534u));
            return true;
        }

        const float throttle = float_at(rt, constants + 0x534u);
        float position = float_at(rt, constants + 0x570u);
        float velocity = float_at(rt, constants + 0x574u);
        const float sixtieth = float_of(0x3C88AB7Cu);
        const float wanted = (factor * throttle) * 1.1f;
        velocity = velocity + ((wanted - position) * 500.0f + velocity * -50.0f) * sixtieth;
        put_float(rt, constants + 0x574u, velocity);
        position = position + velocity * sixtieth;
        put_float(rt, constants + 0x570u, position);
        if (throttle < position) {
            put_float(rt, constants + 0x570u, throttle);
            put(rt, constants + 0x574u, 0u);
        } else if (position < 0.0f) {
            put_float(rt, constants + 0x574u, 0.0f);
            put_float(rt, constants + 0x570u, 0.0f);
        }
        if (float_at(rt, constants + 0x570u) < throttle) {
            const u32 flag = u8_at(rt, constants + 0x731u);
            give(ctx, flag);
            if (flag != 0u) {
                give(ctx, 2u);
                put8(rt, constants + 0x731u, 2u);
            }
            put_float(rt, constants + 0x534u, float_at(rt, constants + 0x570u));
        }
        return false;
    }();
    if (forward) tail_call(ctx, 0x08945654u, {constants});
}

// Formats a number (a0, a1 = its two words; a3 = decimals) into the buffer (t0, size t1), then rewrites it with a '.' before the
// decimals and, when a group size (a2) is given, a ',' between groups; the text is built backwards on the stack and copied back.
void func_08ABE3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    const s32 group = signed_of(argument(ctx, 2));
    const s32 decimals = signed_of(argument(ctx, 3));
    const u32 buffer = argument(ctx, 4);
    const u32 size = argument(ctx, 5);
    GuestFrame frame(ctx, 0xA0u);
    // The caller's registers stay in the frame: a text buffer that reaches up here reads them.
    const Saved saved(rt, ctx, frame, {{19u, 0x8Cu}, {18u, 0x88u}, {17u, 0x84u}, {31u, 0x90u}, {16u, 0x80u}});
    call(rt, ctx, 0x08B3767Cu, {buffer, size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
    const s32 length = signed_of(call(rt, ctx, 0x08B35F60u, {buffer}));
    put8(rt, frame.at(0x7Fu), 0u);
    s32 position = 0x7E;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length) - 1u;
        s32 index = 1 - decimals;
        s32 copied = 0;
        do {
            put8(rt, frame.at(static_cast<u32>(position)), u8_at(rt, source));
            ++copied;
            s32 next = position - 1;
            if (copied < length && s8_at(rt, source - 1u) != '-') {
                if (decimals != 0 && decimals == copied) {
                    put8(rt, frame.at(static_cast<u32>(next)), '.');
                    next = position - 2;
                } else if (group != 0 && remainder(index, group) == 0) {
                    put8(rt, frame.at(static_cast<u32>(next)), ',');
                    next = position - 2;
                }
            }
            position = next;
            --source;
            ++index;
        } while (length != copied);
    }
    // Not more digits than decimals: pad with zeros and put "0." in front.
    if (decimals >= length) {
        for (s32 zeros = decimals - length; zeros > 0; --zeros) {
            put8(rt, frame.at(static_cast<u32>(position)), '0');
            --position;
        }
        put8(rt, frame.at(static_cast<u32>(position - 1)), '0');
        put8(rt, frame.at(static_cast<u32>(position)), '.');
        position -= 2;
    }
    call(rt, ctx, 0x08B7C830u, {buffer, frame.at(static_cast<u32>(position + 1)), size});
}

} // namespace st_08945664_r2228
} // namespace gt::game

GT_DECOMP(0x08945664u, gt::game::st_08945664_r2228::func_08945664, gt::ReturnKind::Word);
GT_DECOMP(0x08ABE3A4u, gt::game::st_08945664_r2228::func_08ABE3A4, gt::ReturnKind::Word);
