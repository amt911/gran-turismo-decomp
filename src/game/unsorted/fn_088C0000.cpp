// Functions from 088C0000 on, in address order.
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// One step of the direction light toward `target` {x, y, ..., passed word at +0x18}. `self` holds the scene (+0), parameters (+4),
// car (+8), input object (+0x1C), gate (+0x18) and state record (+0x24, countdown bytes +0x6D..+0x6F, phase bytes +0xF/+0x10).
GT_FUNCTION(0x088C0738u, func_088C0738, Void, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0xB0u);
    const u32 state = word(game, self + 0x24u);
    const float small_bearing = float_of(0x3EB2B8C2u);  // 0.34906584
    const float half_bearing = float_of(0x3F490FDBu);   // 0.7853982
    {
        const u32 car = word(game, self + 8u);
        if (s8_at(game, car + 3u) != 2 && u8_at(game, car + 0xEu) == 0u) {
            put8(game, state + 0x6Fu, 0u);
            put8(game, state + 0x6Du, 0u);
            put8(game, state + 0x6Eu, 0u);
            return;
        }
    }
    const u32 phase = u8_at(game, state + 0x10u);
    if (phase == 3u || phase == 4u) {
        put8(game, state + 0x6Fu, 0u);
        put8(game, state + 0x6Du, 0u);
        put8(game, state + 0x6Eu, 0u);
        return;
    }

    // The bearing of the target from the car, then how many of the four wheels are not raised.
    const float turn = func_08B4A430(game, -float_at(game, target), float_at(game, target + 4u));
    put_float(game, frame.at(8u), turn);
    const float bearing = func_0893C60C(game, frame.at(8u), word(game, self + 0x2Cu) + 0x10u);
    const float bearing_abs = std::fabs(bearing);
    u32 grounded = 4u;
    const u32 wheels = word(game, self + 8u);
    for (u32 wheel = 0u; wheel < 4u; ++wheel) {
        if (u8_at(game, wheels + 0x15Du + wheel * 0x118u) != 0u) --grounded;
    }

    // Common end: one tick off +0x6F, from a counter of 60 on keep it alive, then hand the light (-1: none) to the input object.
    const auto finish = [&](u32 light, u32 flag, u32 counter) {
        const u32 tick = u8_at(game, state + 0x6Fu);
        if (tick != 0u) put8(game, state + 0x6Fu, tick - 1u);
        if ((counter & 0xFFu) >= 0x3Cu) {
            const u32 scene_now = func_088B1A0C(game, word(game, self));
            if (!((scene_now - 2u) < 2u) && 0.0f < float_at(game, state + 0x44u)) {
                const u32 input = word(game, self + 0x1Cu);
                if (call_virtual(game, input, 0x18u, {input, 6u}).v0 != 0u) {
                    const u32 block = frame.at(0x10u);
                    put(game, block, 5u);
                    put(game, block + 8u, 6u);
                    put(game, block + 4u, 0u);
                    const u32 element_count = word(game, self + 0x10u);
                    const u32 element_table = word(game, self + 0xCu);
                    put(game, block + 0xCu, u8_at(game, state + 0x11u));
                    const u32 element = func_088DF13C(game, element_table, element_count);
                    const float element_value = float_at(game, element);
                    put_float(game, block + 0x14u, 0.0f);
                    put_float(game, block + 0x10u, element_value);
                    put_float(game, frame.at(0x40u), 0.0f);
                    put_float(game, frame.at(0x3Cu), 0.0f);
                    put_float(game, frame.at(0x38u), 0.0f);
                    put_float(game, frame.at(0x44u), 1.0f);
                    put_float(game, frame.at(0x4Cu), 0.0f);
                    put_float(game, frame.at(0x48u), 0.0f);
                    const u32 outer = call_virtual(game, input, 0x1Cu, {input}).v0;
                    call_virtual(game, outer, 8u, {outer, input, block});
                    const u32 car_now = word(game, self + 8u);
                    const float offset_y = float_at(game, frame.at(0x38u)) - float_at(game, car_now + 0x10u);
                    const float offset_z = float_at(game, frame.at(0x3Cu)) - float_at(game, car_now + 0x14u);
                    const float distance = psp_mul(offset_y, offset_y) + psp_mul(offset_z, offset_z);
                    const float first = func_08B4A430(game, -float_at(game, frame.at(0x44u)), float_at(game, frame.at(0x48u)));
                    const u32 car_second = word(game, self + 8u);
                    put_float(game, frame.at(4u), first);
                    const float second = func_08B4A430(game, -float_at(game, car_second + 0x1Cu), float_at(game, car_second + 0x20u));
                    put_float(game, frame.at(0u), second);
                    const float difference = func_0893C60C(game, frame.at(4u), frame.at(0u));
                    const u32 parameters = word(game, self + 4u);
                    float angle = float_at(game, parameters + 0x78u);
                    if (angle <= 0.0f) angle = half_bearing;
                    const float span = float_at(game, parameters + 0x18u);
                    const float share = span / func_08B49CC8(game, angle);
                    const float shaped = func_08B499B8(game, difference);
                    const u32 car_last = word(game, self + 8u);
                    const float remaining = 1.0f - shaped;
                    const float speed = float_at(game, car_last + 0x6C4u);
                    const float squared = psp_mul(speed, speed);
                    const float margin = psp_mul(squared, 0.08f);
                    const float reached = psp_mul(share, remaining) + 4.0f;
                    const float limit = reached + margin;
                    if (distance <= 4.0f) {
                        put8(game, state + 0x6Fu, 0u);
                    } else if (distance <= psp_mul(limit, limit)) {
                        float ticks = psp_mul(squared, 0.005f);
                        ticks += 1.0f;
                        ticks = psp_mul(ticks, 60.0f);
                        const float two_power_31 = float_of(0x4F000000u);
                        u32 count = truncated_word(ticks);
                        if (two_power_31 <= ticks) count = truncated_word(ticks - two_power_31) | 0x80000000u;
                        put8(game, state + 0x6Fu, count);
                    }
                }
            }
        }
        if (light == 0xFFFFFFFFu) return;
        const u32 input = word(game, self + 0x1Cu);
        const u32 handler = call_virtual(game, input, 0x24u, {input, light}).v0;
        func_088BF978(game, handler, flag, self);
    };

    // Scenes 2 and 3 reset the countdown and end with no light.
    const u32 scene = func_088B1A0C(game, word(game, self));
    if ((scene - 2u) < 2u) {
        put8(game, state + 0x6Eu, 0u);
        put8(game, state + 0x6Du, 0u);
        finish(0xFFFFFFFFu, 0u, 0u);
        return;
    }
    // Countdown running: the counter at +0x6E advances (past 59 it wraps to 180).
    if (u8_at(game, state + 0x6Du) != 0u) {
        const u32 current = u8_at(game, state + 0x6Eu);
        u32 counter = current;
        if (current != 0xFFu) {
            counter = (current + 1u) & 0xFFu;
            put8(game, state + 0x6Eu, counter);
            if (counter >= 0x3Cu) {
                counter = 0xFFFFFFB4u;
                put8(game, state + 0x6Eu, counter);
            }
        }
        u32 light = 0xFFFFFFFFu;
        if (grounded == 4u && !(small_bearing <= bearing_abs) && u8_at(game, state + 0xFu) != 1u) {
            const u32 next_phase = u8_at(game, state + 0x10u);
            put8(game, state + 0x6Du, 0u);
            light = next_phase == 9u ? 2u : next_phase == 8u ? 1u : 6u;
        }
        finish(light, 0u, counter);
        return;
    }
    // No countdown: the light stays off unless the car is far from the target with a large bearing.
    put8(game, state + 0x6Eu, 0u);
    if (grounded != 0u) {
        if (s32_at(game, state + 8u) < 0x3A98 || bearing_abs <= small_bearing) {
            finish(0xFFFFFFFFu, 0u, 0u);
            return;
        }
        const float y = float_at(game, target + 4u);
        const float x = float_at(game, target);
        if (!(400.0f < psp_mul(x, x) + psp_mul(y, y))) {
            finish(0xFFFFFFFFu, 0u, 0u);
            return;
        }
    }
    // Two points from the input object decide `inside`; a near enough pass at the gate marks the target as passed.
    u32 inside = bearing < 0.0f ? 1u : 0u;
    const u32 input = word(game, self + 0x1Cu);
    if (call_virtual(game, input, 0x18u, {input, 9u}).v0 != 0u && call_virtual(game, input, 0x18u, {input, 8u}).v0 != 0u) {
        const u32 block = frame.at(0x10u);
        put(game, block + 8u, 9u);
        put(game, block, 1u);
        put(game, block + 4u, 0u);
        const u32 element_count = word(game, self + 0x10u);
        const u32 element_table = word(game, self + 0xCu);
        put(game, block + 0xCu, u8_at(game, state + 0x11u));
        const u32 element = func_088DF13C(game, element_table, element_count);
        const float element_value = float_at(game, element);
        put_float(game, block + 0x14u, 0.0f);
        put_float(game, block + 0x10u, element_value);
        put_float(game, frame.at(0x40u), 0.0f);
        put_float(game, frame.at(0x3Cu), 0.0f);
        put_float(game, frame.at(0x38u), 0.0f);
        const u32 outer = call_virtual(game, input, 0x1Cu, {input}).v0;
        call_virtual(game, outer, 8u, {outer, input, block});
        const u32 car_near = word(game, self + 8u);
        const float near_y = float_at(game, frame.at(0x38u)) - float_at(game, car_near + 0x10u);
        const float near_z = float_at(game, frame.at(0x3Cu)) - float_at(game, car_near + 0x14u);
        put(game, block + 8u, 8u);
        const u32 outer_second = call_virtual(game, input, 0x1Cu, {input}).v0;
        call_virtual(game, outer_second, 8u, {outer_second, input, block});
        const u32 car_far = word(game, self + 8u);
        const float far_z = float_at(game, frame.at(0x3Cu)) - float_at(game, car_far + 0x14u);
        const float far_y = float_at(game, frame.at(0x38u)) - float_at(game, car_far + 0x10u);
        const float near_distance = psp_mul(near_y, near_y) + psp_mul(near_z, near_z);
        const float far_distance = psp_mul(far_y, far_y) + psp_mul(far_z, far_z);
        inside = near_distance < far_distance ? 1u : 0u;
        const u32 gate = word(game, self + 0x18u);
        if (1.0f < float_at(game, gate + 8u)) {
            if (0.0f < psp_mul(near_y, far_y) + psp_mul(near_z, far_z)) put(game, target + 0x18u, 1u);
        }
    }
    // The light only comes on past 45 degrees of bearing; the side picks 9 or 8.
    if (!(half_bearing < bearing_abs)) {
        finish(0xFFFFFFFFu, 0u, u8_at(game, state + 0x6Eu));
        return;
    }
    const u32 marker = inside != 0u ? 1u : 2u;
    put8(game, state + 0x6Du, marker);
    finish(marker == 1u ? 9u : 8u, 1u, u8_at(game, state + 0x6Eu));
}

// 0x088C10B0 (a0 = a wheel-like object: +8 is a settings block, +0x24 a state block; a1 = an output block: word +0xC
// and +0x10 cleared, the float answer at +8): 0x08B4A430(self, out, -a1[0], a1[4]) answers a float that 0x0893C60C
// (sp + 4, sp) turns into the stored value. With the state block's byte +0xF equal to 1 the settings' +0x6C4 picks a
// steering angle (0.1745, or 0.1745 - x*0.8727/8.3333 when it is below -8.3333, with the output word at +0xC = -1 or
// the settings pointer); otherwise the magnitude of the answer against 1.0472 and the byte +0xF == 2 select a branch
// that sets +0xC / +0x10 from the same value's sign. A non-zero counter at state +0x6C is decremented and returned;
// else 0x088C0DCC(self, 0, state[0x97] & 1, state[0x97] & 2) with the angle in f13 decides, and v0 = -0x4C.
GT_FUNCTION(0x088C10B0u, func_088C10B0, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x30u);
    const u32 state = word(game, self + 0x24u);
    const float input = float_at(game, out);
    const float other = float_at(game, out + 4u);
    put(game, out + 0xCu, 0u);
    put(game, out + 0x10u, 0u);
    const float accumulated = func_08B4A430(game, -input, other);
    put_float(game, frame.at(4u), accumulated);
    put_float(game, frame.at(0u),
              float_at(game, word(game, self + 8u) + 0x704u));
    const float answer_3 = func_0893C60C(game, frame.at(4u), frame.at(0u));
    const float answer = answer_3;
    put_float(game, out + 8u, answer);
    const float magnitude = std::fabs(answer);
    const u32 settings = word(game, self + 8u);
    const u32 mode = u8_at(game, state + 0xFu);
    const float measured = float_at(game, settings + 0x6C4u);
    const float kHigh = std::bit_cast<float>(0x3F860A92u);
    const float kLow = std::bit_cast<float>(0x3E32B8C2u);
    float angle;
    if (mode == 1u) {
        // v0 = -1 is set in the delay slot at 0x088C1144 and stays through the whole branch.
        if (0.0f <= measured) {
            angle = kLow;
            put(game, out + 0xCu, 0xFFFFFFFFu);
        } else if (!(std::bit_cast<float>(0xC1055556u) < measured)) {
            angle = kHigh;  // mtc1 at 0x088C115C runs before the likely branch
            put(game, out + 0xCu, 0xFFFFFFFFu);
        } else {
            angle = kLow - hot::psp_mul(measured, std::bit_cast<float>(0x3F5F66F3u)) / std::bit_cast<float>(0x41055556u);
            put(game, out + 0xCu, 0xFFFFFFFFu);
        }
    } else {
        angle = kHigh;  // mtc1 at 0x088C11A8
        if (!(magnitude < kHigh) && mode != 2u) {
            if (std::bit_cast<float>(0x3F0E38E4u) < measured) {
                put(game, out + 0x10u, 1u);
            } else {
                put(game, out + 0xCu, 0xFFFFFFFFu);
            }
        } else if (!(std::bit_cast<float>(0xBF0E38E4u) < measured)) {
            put(game, out + 0x10u, 1u);
        } else {
            put(game, out + 0xCu, 1u);  // the delay slot of the next test, always
            if (!(0.0f <= measured) && u8_at(game, word(game, self + 8u) + 0x5F9u) == 0u) put(game, out + 0x10u, 1u);
        }
    }
    const u32 counter = u8_at(game, state + 0x6Cu);
    if (counter != 0u) {
        put8(game, state + 0x6Cu, counter - 1u);
        return counter - 1u;
    }
    const u32 bits = u8_at(game, state + 0x97u);
    const u32 answer_2 = func_088C0DCC(game, self, 0u, bits & 1u, bits & 2u, magnitude, angle);
    const u32 verdict = answer_2;
    const u32 previous = u8_at(game, state + 0xFu);
    if (verdict != previous) {
        put8(game, state + 0x6Cu, 0xFFFFFFB4u);  // the asm's v0 = -0x4C, stored as a byte
        put8(game, state + 0xFu, verdict);
    }
    return 0xFFFFFFB4u;
}

GT_FUNCTION(0x088C12A8u, func_088C12A8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088C10B0(game, a0, a1);
}

// 0x088C12B0.
GT_FUNCTION(0x088C12B0u, func_088C12B0, Word, (Game &game, u32 self, u32 arg, u32 a2, float f0_given, float f1)) {
    const u32 mode = a2 & 0xFFu;
    const float entry_factor = f0_given;  // $f23
    const float blend = f1;         // $f22
    Frame frame(game, 0x70u);

    const u32 s5 = self + 4u;
    const u32 s2 = word(game, self + 0x24u);
    const u32 s6 = word(game, self + 0x18u);

    float f20 = 0.0f;
    float f21 = 0.0f;
    u32 a1 = 0u;
    u32 s7 = 0u;
    u32 counter = 0u;

    if (word(game, arg + 0x0Cu) == 1u) {
        // ---- the long body, 0x088C1328 .. 0x088C1E18 ----
        if (word(game, arg + 0x10u) == 1u) put_float(game, s2 + 0x2Cu, float_of(0x3DB851ECu));  // 0x088C1334
        const u32 state = u8_at(game, s2 + 0x10u);
        put8(game, s2 + 0x14u, 0u);  // 0x088C1350, the delay slot of the state check: runs for every state

        // The byte at s2 + 0xF selects the follow-up block: path A (the "else" below) reaches the dispatch through
        // 0x088C1458, which pre-selects s2's own factors for a +0xF byte of 2; paths B (states 3 and 4) enter at
        // 0x088C1648 and keep f20 as their block left it.
        bool from_1458 = false;

        if (state == 4u) {
            // 0x088C1354: f20 = f21 = 6.944…, the +0xF byte, s7 = 3, and s2 + 0x14 = 1.
            f20 = float_of(0x40DE38E4u);
            f21 = f20;
            a1 = u8_at(game, s2 + 0x0Fu);
            s7 = 3u;
            put8(game, s2 + 0x14u, 1u);
        } else if (state == 3u) {
            // ---- 0x088C14D8 .. 0x088C1644 ----
            const u32 object = word(game, self + 0x1Cu);
            f20 = call_pointer(game, word(game, word(game, object) + 0x14u), {object}).f0;
            const u32 entry = func_088DF13C(game, word(game, self + 0x0Cu), word(game, self + 0x10u));
            f21 = float_at(game, entry);
            if (f21 < hot::psp_mul(f20, float_of(0x3F000000u))) f21 = f21 + f20;
            const u32 answered =
                call_pointer(game, word(game, word(game, object) + 0x3Cu), {object, frame.at(8u)}).v0;
            if (answered == 0u) {
                put(game, frame.at(8u), 0u);  // 0x088C1534, the delay slot of the `beql` at 0x088C1530
                put(game, frame.at(0x10u), 0u);
                put(game, frame.at(0x0Cu), 0u);
            } else {
                call_pointer(game, word(game, word(game, object) + 0x34u), {object, frame.at(0x0Cu)});
                call_pointer(game, word(game, word(game, object) + 0x38u), {object, frame.at(0x10u)});
            }
            const float limit = float_at(game, frame.at(0x0Cu));
            if (f21 < limit) {
                // 0x088C1580
                f20 = float_at(game, s2 + 0x18u);
                s7 = u8_at(game, s2 + 0x12u);
                f21 = float_at(game, s2 + 0x1Cu);
                a1 = u8_at(game, s2 + 0x0Fu);
            } else {
                const float blended = hot::psp_mul(float_at(game, frame.at(0x10u)), float_of(0x3F19999Au)) +
                                      hot::psp_mul(limit, float_of(0x3ECCCCCDu));
                if (f21 < blended) {
                    // 0x088C15BC
                    f20 = float_at(game, s2 + 0x18u);
                    s7 = u8_at(game, s2 + 0x12u);
                    f21 = float_at(game, s2 + 0x1Cu);
                    a1 = u8_at(game, s2 + 0x0Fu);
                } else if (!(f21 < float_at(game, frame.at(8u)))) {
                    // 0x088C163C
                    f20 = float_at(game, s2 + 0x18u);
                    f21 = float_at(game, s2 + 0x1Cu);
                    s7 = u8_at(game, s2 + 0x12u);
                    a1 = u8_at(game, s2 + 0x0Fu);
                } else {
                    // 0x088C15E0..0x088C1644: s2 + 0x14 = 1, then s7 = 1 unless s2's own factor is smaller.
                    const float global = float_at(game, 0x08CE304Cu);
                    const float rate = float_at(game, s6 + 0x38u);
                    f20 = rate + global;
                    put8(game, s2 + 0x14u, 1u);
                    s7 = 1u;
                    if (float_at(game, s2 + 0x18u) < f20) {
                        f20 = float_at(game, s2 + 0x18u);
                        s7 = u8_at(game, s2 + 0x12u);
                        put8(game, s2 + 0x14u, 0u);
                    }
                    f21 = float_at(game, s2 + 0x1Cu);
                    const float sum = global + rate;
                    if (f21 >= sum) f21 = sum;
                    a1 = u8_at(game, s2 + 0x0Fu);
                }
            }
        } else {
            // ---- 0x088C1380: neither state 3 nor 4 ----
            from_1458 = true;
            const s32 at_51 = s8_at(game, s2 + 0x51u);
            f20 = float_at(game, s2 + 0x18u);
            f21 = float_at(game, s2 + 0x1Cu);
            s7 = u8_at(game, s2 + 0x12u);
            if (at_51 != -1 && s16_at(game, s2 + 0x0Cu) < 0x78 && mode == 0u) {
                // 0x088C13AC: a1 still holds the signed byte at s2 + 0x51 — both `lbu a1, 0xF(s2)` delay slots
                // (0x088C13A0, 0x088C13A8) belong to likely branches that leave for 0x088C1458.
                const u32 engine = func_088B29FC(game, word(game, self), static_cast<u32>(at_51));
                float speed = 0.0f;
                if (engine != 0u) speed = float_at(game, word(game, engine + 0x0Cu) + 0x6C4u);
                float limit;
                if (s8_at(game, s2 + 0x96u) == 0) {
                    limit = (float_of(0x3F000000u) < float_at(game, arg + 0x14u)) ? speed - float_of(0x4031C71Du)
                                                                         : speed - float_of(0x3FB1C71Du);
                } else {
                    limit = speed - float_of(0x40B1C71Du);
                }
                if (limit < float_of(0x41055556u)) limit = float_of(0x41055556u);
                s7 = 4u;
                if (limit < f21) f21 = limit;
            }
            a1 = u8_at(game, s2 + 0x0Fu);
        }

        // ---- 0x088C1648 / 0x088C1458: the byte at s2 + 0xF picks the follow-up ----
        bool direct = false;
        if ((a1 & 0xFFu) == 2u) {
            if (from_1458) {
                // 0x088C1468: the only path that replaces f20 here.
                f20 = (std::fabs(float_at(game, arg + 8u)) < float_of(0x3FB2B8C2u)) ? float_of(0x415E38E4u)
                                                                             : float_of(0x40B1C71Du);
            }
            direct = true;
        } else if (u8_at(game, s2 + 0x6Eu) >= 0x3Cu) {
            // 0x088C14A8: the same clamp, then the same call as the +0xF == 2 path.
            if (float_of(0x41B1C71Du) < f20) f20 = float_of(0x41B1C71Du);
            direct = true;
        }

        if (direct) {
            // 0x088C1670: skip the counter clamp entirely (0x088C1684 jumps to 0x088C1BF0).
            func_088BE83C(game, self, f20, float_of(0xBF000000u));
            put16(game, s2 + 0x16u, 0u);
        } else {
            // ---- 0x088C2230: the jump table at 0x08C89DFC, case = s7, s7 >= 5 falls through the switch ----
            switch (s7) {
            case 0u: {
                // 0x088C1B78
                put_float(game, s2 + 0x28u, 1.0f);
                put16(game, s2 + 0x16u, 0u);
                const u32 scratch = frame.at(0x14u);
                func_088C50B8(game, scratch, word(game, self + 0x1Cu), u8_at(game, s2 + 0x10u));
                const u32 base = word(game, scratch);
                const u32 index = u8_at(game, s2 + 0x11u);
                // 0x088C1BB4, the `movn a1, v0, v1` in the call's delay slot.
                const u32 slot = (index != 0u) ? (index - 1u) : (base - 1u);
                const u32 found = func_088C50C4(game, scratch, slot);
                if (u8_at(game, found) == 0u) {
                    // 0x088C1BC8: the sign of the next byte picks whether the byte at s2 + 0x95 is replaced.
                    const s32 following = s8_at(game, found + 1u);
                    if (following > 0) put8(game, s2 + 0x95u, static_cast<u32>(following));
                }
                counter = u16_at(game, s2 + 0x16u);
                break;
            }
            case 1u:
            case 2u: {
                // ---- 0x088C16DC .. 0x088C1B74 ----
                const float magnitude = std::fabs(float_at(game, arg + 8u));
                const float range = float_at(game, s6 + 0x50u);
                bool proceed = false;
                float proximity = 0.0f;  // $f27
                if (magnitude < range) {
                    proximity = (range - magnitude) / range;
                    proceed = !(proximity <= 0.0f) && u8_at(game, s2 + 0x11u) != 0u && !(f21 <= f20) &&
                              word(game, arg + 0x18u) == 0u;
                }
                if (!proceed) {
                    f21 = f20;  // 0x088C1704 and friends: the delay slot of every early exit
                } else {
                    // 0x088C1748: the two neighbouring entries of the table at word(a0 + 0x1C)
                    const u32 scratch = frame.at(0x14u);
                    func_088C50B8(game, scratch, word(game, self + 0x1Cu), u8_at(game, s2 + 0x10u));
                    const u32 base = word(game, scratch);
                    const u32 index = u8_at(game, s2 + 0x11u);
                    const u32 picked = ((base ^ index) == 0u) ? 0u : index;  // 0x088C1770, `movz a1, zero, v0`
                    const u32 first = func_088C5324(game, scratch, picked);
                    const u32 first_slot = func_088C50C4(game, scratch, first);
                    float lower = float_at(game, first_slot + 0x14u);  // $f26
                    const u32 back = u8_at(game, s2 + 0x11u) - 1u;
                    // 0x088C179C, the `movn a1, s0, v0` in the call's delay slot.
                    const u32 wrapped = (static_cast<s32>(back) < 0) ? (back + base) : back;
                    const u32 second = func_088C52A0(game, scratch, wrapped);
                    const u32 second_slot = func_088C50C4(game, scratch, second);
                    const float upper = float_at(game, second_slot + 0x14u);  // $f24
                    if (lower < upper) {
                        const u32 object = word(game, self + 0x1Cu);
                        lower = lower + call_pointer(game, word(game, word(game, object) + 0x14u), {object}).f0;
                    }
                    bool boost = false;
                    if (!(lower <= upper)) {
                        const u32 at = func_088DF13C(game, word(game, self + 0x0Cu), word(game, self + 0x10u));
                        boost = !(float_at(game, at) < upper);
                    }
                    if (!boost) {
                        f21 = f20;
                    } else {
                        const u32 at = func_088DF13C(game, word(game, self + 0x0Cu), word(game, self + 0x10u));
                        const float position = (float_at(game, at) - upper) / (lower - upper);  // $f0
                        float weight;  // $f1
                        if (float_of(0x3F800000u) < position) {
                            weight = float_of(0x3E99999Au) / float_of(0x3E99999Au);  // 0x088C1868: `div.s $f1, $f3, $f0`, 0.3 / 0.3
                        } else if (position < float_of(0x3F333333u)) {
                            weight = 0.0f;
                        } else {
                            weight = (position - float_of(0x3F333333u)) / float_of(0x3E99999Au);
                        }
                        f21 = f20 + hot::psp_mul(hot::psp_mul(weight, proximity), f21 - f20);
                    }
                }

                // ---- 0x088C1888: the speed blend ----
                const u32 entry = func_088DF13C(game, word(game, self + 0x0Cu), word(game, self + 0x10u));
                const u32 extra = word(game, arg + 0x18u);
                if (word(game, entry + 0x54u) != 0u) {
                    // 0x088C1910 -> 0x088C1918
                    if (extra != 0u) f21 = hot::psp_mul(f21, float_of(0x3F733333u));
                } else if (static_cast<s32>(u16_at(game, s2 + 0x16u)) < static_cast<s32>(word(game, s6 + 0x3Cu)) ||
                           extra != 0u) {  // 0x088C18B4: a set +0x18 word takes the scaling, never the addition
                    if (extra != 0u) f21 = hot::psp_mul(f21, float_of(0x3F733333u));
                } else {
                    // 0x088C18BC
                    f21 = f21 + float_at(game, s6 + 0x30u);
                    if (u8_at(game, s6 + 0x4Cu) != 0u) {
                        const float travel = std::fabs(float_at(game, arg + 8u));
                        const float limit = float_at(game, s6 + 0x50u);
                        if (travel < limit) {
                            f21 = f21 + hot::psp_mul(float_at(game, s6 + 0x54u), limit - travel) / limit;
                        }
                    }
                }
                const float gain = f21 - f20;  // $f25

                if (!(gain <= 0.0f) && u8_at(game, s6 + 0x97u) != 0u) {
                    // ---- 0x088C194C: the wheel-slip correction ----
                    const u32 engine = func_088B29FC(game, word(game, self), word(game, self + 0x10u));
                    const u32 lane = ((u8_at(game, engine + 0x3FCu) ^ 1u) != 0u ? 1u : 0u) << 1;
                    const u32 table = word(game, self + 8u);
                    const u32 wheel0 = table + lane * 280u + 0x70u;
                    const u32 wheel1 = table + (lane + 1u) * 280u + 0x70u;
                    const float product0 = hot::psp_mul(float_at(game, wheel0 + 0x58u), float_at(game, wheel0 + 0x68u));
                    const float product1 = hot::psp_mul(float_at(game, wheel1 + 0x58u), float_at(game, wheel1 + 0x68u));
                    const float spin0 = std::fabs(float_at(game, table + lane * 280u + 0xE4u));
                    const float spin1 = std::fabs(float_at(game, table + (lane + 1u) * 280u + 0xE4u));
                    float slip0 = 0.0f;
                    float slip1 = 0.0f;
                    if (0.0f < product0) slip0 = spin0 / product0;
                    if (0.0f < product1) slip1 = spin1 / product1;
                    const u32 body = word(game, self + 0x14u);
                    const float slip = hot::psp_mul(slip0 + slip1, float_of(0xBF000000u)) + 1.0f;  // $f24
                    if (slip < float_at(game, body + 0x258u)) {
                        const u32 steps = u8_at(game, s6 + 0x97u) - 1u;
                        const float curve = func_089468C0(game, body + 0x240u, static_cast<float>(steps) / 100.0f);
                        const float current = float_at(game, body + 0x258u);
                        float value = curve + hot::psp_mul(slip / current, hot::psp_mul(curve - 1.0f, float_of(0xC0000000u)));
                        value = hot::psp_mul(curve, value);
                        f21 = f20 + hot::psp_mul(gain, value);
                    }
                }
                // 0x088C1A84: f12 = f21 on every path here.
                func_088BE83C(game, self, f21, float_of(0xBF000000u));

                if (u8_at(game, s2 + 0x96u) != 0u) {
                    counter = u16_at(game, s2 + 0x16u) + 1u;
                } else {
                    // 0x088C1AA4: four wheel entries, s2 + 0x96 from their average against the table's value.
                    float total = 0.0f;
                    u32 index = 0u;
                    u32 offset = 0x70u;
                    do {
                        const u32 node = word(game, self + 8u) + offset;
                        const u32 value =
                            func_0894268C(game, word(game, self + 4u), index, u8_at(game, node + 0xE9u));
                        index += 1u;
                        offset += 0x118u;
                        total = total + float_at(game, value);
                    } while (index != 4u);
                    const u32 table = word(game, self + 8u);
                    float ratio = float_at(game, table + 0x720u) / hot::psp_mul(total, float_of(0x3E800000u));  // 0.25
                    if (ratio < 0.0f) ratio = -ratio;
                    if (float_of(0x3F666666u) < ratio) put8(game, s2 + 0x96u, 5u);
                    else if (float_of(0x3F000000u) < ratio) put8(game, s2 + 0x96u, (s7 == 1u) ? 4u : 3u);
                    counter = u16_at(game, s2 + 0x16u) + 1u;
                }
                put16(game, s2 + 0x16u, counter);
                break;
            }
            case 3u: {
                // 0x088C168C
                func_088BE83C(game, self, f21, float_of(0xC0000000u));
                put16(game, s2 + 0x16u, 0u);
                counter = 0u;  // 0x088C16A4, the `v1 = 0` before the jump
                break;
            }
            case 4u: {
                // 0x088C16B0
                func_088BE83C(game, self, f21, float_of(0xBF800000u));
                counter = u16_at(game, s2 + 0x16u) + 1u;
                put16(game, s2 + 0x16u, counter);
                break;
            }
            default:
                // 0x088C2230: s7 >= 5 skips the jump table and only keeps the counter.
                counter = u16_at(game, s2 + 0x16u);
                break;
            }
            // ---- 0x088C1BD8: the counter clamp ----
            if ((counter & 0xFFFFu) >= 0x1771u) put16(game, s2 + 0x16u, 0x1770u);
        }

        // ---- 0x088C1BF0 ----
        put_float(game, s2 + 0x28u, hot::psp_mul(float_at(game, s2 + 0x28u), entry_factor));

        // ---- 0x088C1BFC ----
        if (u8_at(game, s6 + 0x97u) != 0u) {
            const u32 steps = u8_at(game, s6 + 0x97u) - 1u;
            put_float(game, s2 + 0xA8u,
                      func_089468C0(game, word(game, self + 0x14u) + 0x24Cu, static_cast<float>(steps) / 100.0f));
        }
        // ---- 0x088C1C34: five gates, then the "extend" block ----
        bool extend = false;
        if (u8_at(game, s2 + 0x0Fu) == 0u && u8_at(game, s2 + 0x6Du) == 0u &&
            float_at(game, s2 + 0x20u) == 0.0f && u8_at(game, s2 + 0x96u) != 0u &&
            ((u8_at(game, s2 + 0x10u) - 3u) & 0xFFu) >= 2u) {
            extend = true;
        }
        if (extend) {
            // 0x088C1C70
            const u32 result = func_088C4A08(game, self);
            // 0x088C1C88 uses the unsigned conversion (`bgez` + the srl trick), so the value is (float)(u32)result.
            float limit = float_of(0x41200000u);  // 10.0
            if (result != 0u) {
                limit = hot::psp_mul(hot::psp_mul(static_cast<float>(result), float_of(0x3C23D70Au)), float_of(0x41200000u)) +
                        float_of(0x41200000u);
            }
            const u32 at_12 = u8_at(game, s2 + 0x12u);
            if (at_12 == 2u) {
                // 0x088C1CDC
                const float held = float_at(game, s2 + 0x5Cu);
                if (!(float_of(0x40A00000u) <= held)) {
                    const s32 bound = gt::trunc_word(limit + hot::psp_mul(held, float_of(0x41F00000u)));
                    if (!(static_cast<s32>(u8_at(game, s2 + 0x4Bu)) < bound)) {
                        const u32 at_10 = u8_at(game, s2 + 0x10u);
                        if (at_10 == 1u) func_088BF978(game, 6u, 0u, self);
                        else if (at_10 == 6u) func_088BF978(game, 2u, 0u, self);  // 0x088C1D38: a0 = 2
                    }
                }
            } else if (at_12 == 1u) {
                // 0x088C1D44
                const float held = float_at(game, s2 + 0x58u);
                if (held < float_of(0x40A00000u)) {
                    const s32 bound = gt::trunc_word(limit + hot::psp_mul(held, float_of(0x41F00000u)));
                    if (!(static_cast<s32>(u8_at(game, s2 + 0x4Au)) < bound)) {
                        const u32 at_10 = u8_at(game, s2 + 0x10u);
                        if (at_10 == 2u) func_088BF978(game, 6u, 0u, self);
                        else if (at_10 == 6u) func_088BF978(game, 1u, 0u, self);
                    }
                }
            }
        }

        // ---- 0x088C1DBC ----
        {
            const s32 divided = static_cast<s32>(word(game, s2 + 8u)) / 3;  // 0x088C1DC4: the 0x55555556 multiply
            const u32 result = func_088DA1C8(game, word(game, self + 0x0Cu), word(game, self + 0x10u));
            const u32 threshold = (result + 1u) * 100u + 0x1388u;
            if (static_cast<s32>(threshold) < divided) func_088BFA4C(game, self, mode);
        }
    } else {
        // ---- 0x088C1E1C .. 0x088C1E58: the short path (word(a1 + 0xC) == -1 fills s2 + 0x3A) ----
        if (word(game, arg + 0x0Cu) == 0xFFFFFFFFu) {
            put8(game, s2 + 0x3Au, 1u);
            put_float(game, s2 + 0x28u, 1.0f);
        } else {
            put(game, s2 + 0x28u, 0u);
        }
        if (word(game, arg + 0x10u) == 0u) put(game, s2 + 0x2Cu, 0u);
        else put_float(game, s2 + 0x2Cu, 1.0f);
        put16(game, s2 + 0x16u, 0u);
    }

    // ---- 0x088C1E5C: blend the two factors, then the rate damping ----
    if (!(blend <= 0.0f)) {  // 0x088C1E60: `c.le.s $f22, $f1` then `bc1tl`, so only f22 <= 0 leaves here
        if (u8_at(game, word(game, self + 8u) + 0x5F8u) >= 2u) {
            const float t = blend - 1.0f;  // $f13
            float keep = 1.0f - hot::psp_mul(t, float_at(game, s6 + 0x18u));
            if (keep < 0.0f) keep = 0.0f;
            put_float(game, s2 + 0x28u, hot::psp_mul(keep, float_at(game, s2 + 0x28u)));
            const float rise = hot::psp_mul(t, float_at(game, s6 + 0x1Cu)) + float_at(game, s2 + 0x2Cu);
            put_float(game, s2 + 0x2Cu, rise);
            if (1.0f < rise) put_float(game, s2 + 0x2Cu, 1.0f);
        }
    }

    // ---- 0x088C1EE0: the timer / recovery states ----
    const u32 timer_state = u8_at(game, s2 + 0xA5u);
    if (timer_state == 5u) {
        const u32 value = u8_at(game, s2 + 0xA7u);
        const bool instant = (value ^ 0xFFu) < 1u;
        float rate = float_of(0x41B1C71Du);  // 22.22
        if (!instant) rate = hot::psp_mul(static_cast<float>(value), float_of(0x3E8E38E4u));
        float scale = 1.0f;  // $f20
        const u32 held = u8_at(game, s2 + 0x52u);
        if (held != 0u) {
            if (!instant) {
                put8(game, s2 + 0x52u, held - 1u);
            } else {
                // 0x088C1F5C
                const u32 body = word(game, self + 8u);
                rate = float_at(game, body + 0x6C4u) - float_of(0x3E8E38E4u);
                if (held < 0x1Eu) scale = hot::psp_mul(static_cast<float>(held), float_of(0x3D08AB7Cu));
                put8(game, s2 + 0x52u, held - 1u);
            }
        }
        const float answered = func_088BCB80(game, s5, 0u, rate);
        const float bounded = hot::psp_mul(scale, answered);
        if (bounded < float_at(game, s2 + 0x28u)) put_float(game, s2 + 0x28u, bounded);
    } else if (timer_state == 6u || u8_at(game, s2 + 0x6Fu) != 0u) {
        func_088BD0C4(game, self, 0.0f);
    }

    // ---- 0x088C1FE4: only two kinds of caller continue, and only with the block free ----
    const u32 kind = func_088B1A0C(game, word(game, self));
    if (!(kind - 2u < 2u)) {
        return 0u;  // 0x088C2274 with v0 = the `sltiu` answer
    }
    const u32 block = word(game, self + 4u);
    if (u8_at(game, block + 0x270u) != 0u) {
        return block;
    }
    if (word(game, arg + 0x1Cu) == 0u || word(game, arg + 0x0Cu) != 1u) {
        const u32 bits = u16_at(game, s2 + 2u) & ~0x100u;  // 0x088C2224, `ins v0, zero, 8, 1`
        put16(game, s2 + 2u, bits);
        return bits;
    }

    // ---- 0x088C2028: bit 8 of the halfword at s2 + 2 tracks the stability test ----
    const u32 tag = u16_at(game, s2 + 2u);
    const u32 body = word(game, self + 8u);
    bool flag = ((tag >> 8) & 1u) != 0u;  // 0x088C2040, `ext s0, v0, 8, 1` in the delay slot: always taken
    float f20b = float_at(game, body + 0x2DCu);
    const float other = float_at(game, body + 0x3F4u);
    if (!(f20b < other)) f20b = other;  // 0x088C2044
    put_float(game, frame.at(4u), float_at(game, body + 0x704u));
    put_float(game, frame.at(0u), float_at(game, body + 0x6D8u));
    const float measured = func_0893C60C(game, frame.at(4u), frame.at(0u));
    const float magnitude = std::fabs(measured);  // $f2

    const bool guard = (float_of(0xBECCCCCDu) <= f20b) || (magnitude <= float_of(0x3E32B8C2u));
    float f4 = float_at(game, s2 + 0x28u);  // $f4, the running value of the field (0x088C20A0 / 0x088C20F8 / 0x088C2114)
    if (!guard || flag) {
        // ---- 0x088C20A8: the damping ----
        const u32 rate_body = word(game, self + 8u);
        const float wheel_rate = float_at(game, rate_body + 0x520u);
        const float push = hot::psp_mul(wheel_rate, float_at(game, rate_body + 0x6F8u));  // $f1
        bool damp = false;
        if (f20b < float_of(0xBD4CCCCDu)) damp = true;
        else if (float_of(0x3E860A92u) <= magnitude) damp = true;
        else {
            // 0x088C20EC: the branch's delay slot (`addu s0, zero, zero`) belongs to the branch, so a `push` that
            // is not negative leaves the flag at 0 all the way to 0x088C2210.
            damp = push < 0.0f;
            if (!damp) flag = false;
        }
        if (damp) {
            if (f20b < float_of(0xBECCCCCDu)) {
                f4 = f4 - (float_of(0xBECCCCCDu) - f20b);
                put_float(game, s2 + 0x28u, f4);
            }
            // 0x088C2128: the average of the two sensor values, damped by the first threshold
            const u32 body2 = word(game, self + 8u);
            const float average =
                std::fabs(hot::psp_mul(float_at(game, body2 + 0x2C4u) + float_at(game, body2 + 0x3DCu), float_of(0x3F000000u)));
            if (float_of(0x3E32B8C2u) < average) {
                f4 = f4 - (average - float_of(0x3E32B8C2u)) / float_of(0x3DB2B8C2u);
                put_float(game, s2 + 0x28u, f4);
            }
            const float gain = float_at(game, body2 + 0x6F8u);
            const float signed_push = hot::psp_mul(gain, float_at(game, body2 + 0x520u));
            flag = true;  // 0x088C219C, the delay slot of `bc1f`
            if (signed_push < 0.0f) {
                float speed = gain;
                if (speed < 0.0f) speed = -speed;
                const float excess = speed - float_of(0x3DB2B8C2u);
                flag = true;  // 0x088C21CC
                if (excess > 0.0f) {
                    f4 = f4 - excess / float_of(0x3E32B8C2u);
                    put_float(game, s2 + 0x28u, f4);
                }
            }
        }
    }

    // ---- 0x088C21DC: clamp the value into [0, 1] (both stores are delay slots of likely branches, so each
    // one runs only with its branch: 0x088C21F8 when 1 < f4, 0x088C220C when f4 < 0) ----
    if (1.0f < f4) {
        f4 = 1.0f;  // 0x088C21F4, `mov.s $f4, $f0` with $f0 = the 1.0 loaded at 0x088C21DC
        put_float(game, s2 + 0x28u, 1.0f);
    }
    if (f4 < 0.0f) put_float(game, s2 + 0x28u, 0.0f);
    u32 bits = u16_at(game, s2 + 2u);
    if (flag) bits |= 0x100u;  // 0x088C2218
    else bits &= ~0x100u;      // 0x088C2224
    put16(game, s2 + 2u, bits);
    return bits;
}

// Forwards with the third argument cut to a byte.
GT_FUNCTION(0x088C22C0u, func_088C22C0, Word, (Game &game, u32 a0, u32 a1, u32 a2, float f0, float f1)) {
    const u32 next_a2 = a2 & (0xFFu);
    return func_088C12B0(game, a0, a1, next_a2, f0, f1);
}

// func_08837498 with other constants:
GT_FUNCTION(0x088C2A94u, func_088C2A94, Void, (Game &game, u32, u32 a1)) {
    func_088C2724(game, a1);
}

// The per-frame state machine of a track/camera object: self+4 holds two words and self+0x24 the state
// object (its +2 halfword is the flag word, +0xA5 the state). The state picks one of the ten handlers,
// which run the object's virtuals (slots 0x14 / 0x48 / 0x4C) and the 088BF978 callback; everything ends
// by clearing flag bits 4 and 6, storing the state back and returning the new flags.
GT_FUNCTION(0x088C2A9Cu, func_088C2A9C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 state = word(game, self + 0x24u);
    const u32 holder = word(game, self + 8u);
    const u32 entry_state = u8_at(game, state + 0xA5u);
    const auto finish = [&](u32 flags, u32 value) {
        flags &= 0xFFAFu;
        put16(game, state + 2u, flags);
        put8(game, state + 0xA5u, value);
    };
    u32 object;
    u32 new_state = entry_state;
    if (u8_at(game, holder + 0xEu) == 0u) {
        const u32 initial = u16_at(game, state + 2u);
        if ((initial & 4u) == 0u) {
            finish(initial & ~8u, 0u);
            return;
        }
        object = word(game, self + 0x1Cu);
    } else {
        object = word(game, self + 0x1Cu);
    }
    // 08AC2DC4: object's virtual at +0x14 gives the height; the two 088DF13C lookups (word(a0+0xC) and
    // word(a0+0x10), since the original's s0 is a0 + 4) give the coordinates that the wrap test may
    // push by that height.
    const GuestResult level = call_virtual(game, object, 0x14u, {object});
    const float height = level.f0;
    const u32 first = word(game, self + 0xCu);
    const u32 second = word(game, self + 0x10u);
    const u32 first_point = func_088DF13C(game, first, second);
    float first_coord = float_at(game, first_point);
    const u32 second_point = func_088DF13C(game, word(game, self + 0xCu), word(game, self + 0x10u));
    float second_coord = float_at(game, second_point + 4u);
    const float half = height * 0.5f;
    if (first_coord < half) first_coord += height;
    if (second_coord < half) second_coord += height;
    const u32 flags = u16_at(game, state + 2u);
    // 08C2B24: with bit 0x40 set and bit 8 clear, bit 0x80 picks between state 6 (and 0x52 = 0x78, the
    // same code as case 6 below) and pre-setting 0x94 so case 7 closes with state 7.
    if ((flags & 0x40u) != 0u && (flags & 8u) == 0u) {
        if ((flags & 0x80u) != 0u) {
            put8(game, state + 0x52u, 0x78u);
            finish(flags, 6u);
            return;
        }
        put8(game, state + 0x94u, 1u);
        finish(flags, 7u);
        return;
    }
    if (new_state >= 10u) {
        finish(flags, new_state);
        return;
    }
    // The jump table at 0x08C89E24 for states 0..9.
    switch (new_state) {
    case 0u:
    case 1u: {
        // 08B94: the flag block, then either 088BF978(3, 1, self) or the 0xA7 flag.
        if ((flags & 0x10u) == 0u) {
            if (u8_at(game, state + 0xA7u) == 0u) {
                finish(flags, 1u);
                return;
            }
            put8(game, state + 0x52u, 0x78u);
            finish(flags, 5u);
            return;
        }
        u32 value = 2u;
        // movz s0, v0, v1 sits in the jal's delay slot: it runs before the callee, with v0 = 4.
        if ((flags & 0x20u) == 0u) value = 4u;
        func_088BF978(game, 3u, 1u, self);
        finish(u16_at(game, state + 2u), value);
        return;
    }
    case 2u: {
        // CBE4: with flag 0x20, the object's virtuals at +0x48 (range) and +0x4C (height) gate it.
        if ((flags & 0x20u) == 0u) {
            finish(flags, 4u);
            return;
        }
        const GuestResult range = call_virtual(game, object, 0x48u, {object});
        if (static_cast<s32>(range.v0) <= 0) {
            finish(u16_at(game, state + 2u), 4u);
            return;
        }
        const GuestResult level_result =
            call_virtual(game, object, 0x4Cu, {object, static_cast<u32>(s8_at(game, state + 0xA6u))});
        const float adjusted = level_result.f0 - 25.0f;  // 0x41C8
        if (!(second_coord < adjusted) || !(adjusted <= first_coord)) {
            finish(u16_at(game, state + 2u), 2u);
            return;
        }
        const float limit = float_at(game, word(game, self + 8u) + 0x6C4u);
        if (float_of(0x41DE38E4u) <= limit) {
            finish(u16_at(game, state + 2u), 4u);
            return;
        }
        func_088BF978(game, 4u, 1u, self);
        finish(u16_at(game, state + 2u), 3u);
        return;
    }
    case 3u: {
        // C88: the height virtual at +0x4C (v0 = the slot, v1 = the table); a small result takes
        // 088BF978(3, 1, self).
        const GuestResult level_result =
            call_virtual(game, object, 0x4Cu, {object, static_cast<u32>(s8_at(game, state + 0xA6u))});
        const float value = level_result.f0;
        if (value <= second_coord || first_coord < value) {  // both branches reach 08C2CCC
            if (value + 0.5f <= first_coord) {
                func_088BF978(game, 3u, 1u, self);
                finish(u16_at(game, state + 2u), 4u);
                return;
            }
            finish(u16_at(game, state + 2u), 3u);
            return;
        }
        put8(game, state + 0x94u, 1u);
        finish(u16_at(game, state + 2u), 9u);
        return;
    }
    case 4u:
        finish(flags, 4u);
        return;
    case 5u:
        if (u8_at(game, state + 0xA7u) != 0u) {
            finish(flags, 5u);
            return;
        }
        put8(game, state + 0x52u, 0u);
        finish(flags, 1u);
        return;
    case 6u:
        if ((flags & 8u) == 0u) {
            finish(flags, 6u);
            return;
        }
        put8(game, state + 0x94u, 1u);
        finish(flags, 8u);
        return;
    case 7u:
    case 8u: {
        // D28: clear bits 3 and 6 unless 0x94 is set.
        if (u8_at(game, state + 0x94u) != 0u) {
            finish(flags, new_state);
            return;
        }
        const u32 cleared = flags & ~8u & ~0x40u;
        put16(game, state + 2u, cleared);
        finish(cleared, 1u);
        return;
    }
    case 9u: {
        // D50: clear bit 3, then the same 088BF978(3, 1, self) path as 08C2CCC.
        if (u8_at(game, state + 0x94u) != 0u) {
            finish(flags, 9u);
            return;
        }
        const u32 cleared = flags & ~8u;
        put16(game, state + 2u, cleared);
        func_088BF978(game, 3u, 1u, self);
        finish(u16_at(game, state + 2u), 4u);
        return;
    }
    default:
        // States >= 10 (and anything the table does not name) close the frame as they are.
        finish(u16_at(game, state + 2u), new_state);
        return;
    }
}

GT_FUNCTION(0x088C2E18u, func_088C2E18, Void, (Game &game, u32 a0)) {
    func_088C2A9C(game, a0);
}

// func_088C3088(this, other): unless the byte (other[2]->[3]) says kind 4 (v0 = other[2], v1 = 4): func_088C2E18(other); when other[9]->[2] > 0 also
// func_088C2E20(other); then func_088C22C8(other) when the byte other[9]->[0x94] is 0, else func_088C066C(other); the tail call func_088BCA94(other) ends it.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the byte being 4 (the `beq` lands on the epilogue with v0 = other[2], v1 = 4; its
// delay slot only restores ra).
GT_FUNCTION(0x088C3088u, func_088C3088, Word, (Game &game, u32, u32 other)) {
    {
        Frame frame(game, 0x10u);
        const u32 pointer = word(game, other + 8u);
        if (static_cast<s8>(u8_at(game, (pointer + 3u))) == 4) {
            return pointer;
        }
        func_088C2E18(game, other);
        if (static_cast<s32>(word(game, word(game, other + 0x24u) + 8u)) > 0) (void)func_088C2E20(game, other);
        if (u8_at(game, word(game, other + 0x24u) + 0x94u) == 0u) {
            func_088C22C8(game, other);
        } else {
            func_088C066C(game, other);
        }
    }
    return func_088BCA94(game, other);
}

// func_088C3118(unused, obj, out): float result f0 = f20 and *out = f21 - f20 (when out is set). With obj->+0x24 (path), +0x1C
// (a), +0x18 (b), obj->+4 (world), obj->+8 / +0xC and the parameter block at obj + 4 all set: f21 = block->+4->+0x6C4 and, when
// one of the path bytes +0xF / +0x6D / +0xA5 is set, f20 = world->+0x1360. Otherwise f20 = path->+0x18 and for kind byte
// +0x12 of 3 or 4 a walk over the path's stretches (func_088C50B8 / 088C5324 / 088C50C4 on a frame list, func_088B1A0C,
// func_088BD288, func_088BD23C, func_08B49D7C) lowers f20 to min(f20, f12) with f12 the position reached, f20 + ...
// for other kinds the stretch ends (func_088C52A0, func_088DF13C) interpolate f20 += ratio * (path->+0x1C - path->+0x18).
// Zero when any pointer is missing.
GT_FUNCTION(0x088C3118u, func_088C3118, Float, (Game &game, u32, u32 obj, u32 out)) {
    u32 answer = 0u;
    Frame frame(game, 0x60u);
    const u32 params = obj + 4u;
    const u32 path = word(game, obj + 0x24u);
    const u32 list = word(game, obj + 0x1Cu);
    const u32 second = word(game, obj + 0x18u);
    float f20 = 0.0f;
    float f21 = 0.0f;
    bool usable = path != 0u && list != 0u && second != 0u;
    u32 world = 0u;
    u32 block = 0u;
    if (usable) {
        world = word(game, obj + 4u);
        usable = world != 0u;
    }
    if (usable) {
        block = word(game, params + 4u);
        usable = block != 0u;
    }
    if (usable) {
        answer = word(game, params + 8u);
        usable = answer != 0u;
    }
    if (usable) {
        f21 = float_at(game, block + 0x6C4u);
        u32 flag = u8_at(game, path + 0xFu);
        bool plain = flag != 0u;
        if (!plain) {
            flag = u8_at(game, path + 0x6Du);
            if (flag != 0u) {
                plain = true;
            } else {
                flag = u8_at(game, path + 0xA5u);
                plain = flag != 0u;
            }
        }
        if (plain) {
            f20 = float_at(game, world + 0x1360u);
        } else {
            const u32 kind = u8_at(game, path + 0x12u);
            f20 = float_at(game, path + 0x18u);
            const bool walk = ((kind - 3u) & 0xFFu) < 2u;
            const u32 scratch = frame.at(0u);
            if (walk) {
                func_088C50B8(game, scratch, list, u8_at(game, path + 0x10u));
                u32 selector = u8_at(game, path + 0x11u);
                if ((word(game, scratch) ^ selector) == 0u) selector = 0u;
                const u32 cursor = func_088C5324(game, scratch, selector);
                const u32 first = func_088C50C4(game, scratch, cursor);
                f20 = float_at(game, first + 4u);
                f20 = f20 - float_at(game, word(game, params + 4u) + 0x10u);
                const u32 again = func_088C50C4(game, scratch, cursor);
                float f12 = float_at(game, again + 8u);
                f20 = hot::psp_mul(f20, f20);
                f12 = f12 - float_at(game, word(game, params + 4u) + 0x14u);
                f12 = hot::psp_mul(f12, f12);
                float f23 = func_08B49D7C(game, f20 + f12);
                const float f26 = float_at(game, path + 0x1Cu);
                if (!(0.0f < f23)) {
                    f12 = f26;
                } else {
                    const float f27 = 0.0f;
                    float f24 = f26;
                    const float f25 = std::bit_cast<float>(0x4031C71Du);
                    for (;;) {
                        const u32 previous = func_088C50C4(game, scratch, cursor);
                        const float f22 = f24 + f25;
                        const u32 owner = word(game, obj);
                        const u32 extra = word(game, obj + 0x14u);
                        const u32 what = func_088B1A0C(game, owner);
                        const u32 t0 = what == 2u ? 1u : (what == 3u ? 2u : 0u);
                        f20 = func_088BD288(game, previous, params, second, extra, t0, f22, f24);
                        const u32 item = func_088C50C4(game, scratch, cursor);
                        const float f0 = func_088BD23C(game, item, f20);
                        if (f0 < f23) {
                            f23 = f23 - f0;
                            const bool more = f27 < f23;
                            f24 = f22;
                            if (more) continue;
                            f12 = f26;
                            break;
                        }
                        f12 = f22;
                        if (0.0f < f0) f12 = f24 + hot::psp_mul(f23, f25) / f0;
                        break;
                    }
                }
                f20 = float_at(game, path + 0x18u);
                if (!(f20 < f12)) f20 = f12;
            } else if (f20 < float_at(game, path + 0x1Cu)) {
                func_088C50B8(game, scratch, list, u8_at(game, path + 0x10u));
                u32 s0 = word(game, scratch);
                u32 selector = u8_at(game, path + 0x11u);
                if ((s0 ^ selector) == 0u) selector = 0u;
                const u32 cursor = func_088C5324(game, scratch, selector);
                const u32 first = func_088C50C4(game, scratch, cursor);
                u32 previous_index = u8_at(game, path + 0x11u);
                float f23 = float_at(game, first + 0x14u);
                previous_index -= 1u;
                const bool negative = signed_of(previous_index) < 0;
                s0 += previous_index;
                const u32 wrapped = func_088C52A0(game, scratch, negative ? s0 : previous_index);
                const u32 last = func_088C50C4(game, scratch, wrapped);
                const float f22 = float_at(game, last + 0x14u);
                if (f23 < f22) {
                    const float answer_2 = call_virtual(game, list, 0x14u, {list}).f0;
                    f23 = f23 + answer_2;
                }
                bool adjust = !(f23 <= f22);
                if (adjust) {
                    const u32 entry = func_088DF13C(game, word(game, params + 8u), word(game, params + 0xCu));
                    if (float_at(game, entry) < f22) adjust = false;
                }
                if (adjust) {
                    const u32 entry = func_088DF13C(game, word(game, params + 8u), word(game, params + 0xCu));
                    const float span = f23 - f22;
                    const float one = 1.0f;
                    float ratio = float_at(game, entry) - f22;
                    float f3 = std::bit_cast<float>(0x3E99999Au);
                    ratio = ratio / span;
                    float f2 = 0.0f;
                    bool scale = true;
                    if (!(one < ratio)) {
                        const float seven_tenths = std::bit_cast<float>(0x3F333333u);
                        if (ratio < seven_tenths) scale = false;
                        else f3 = ratio - seven_tenths;
                    }
                    if (scale) f2 = f3 / std::bit_cast<float>(0x3E99999Au);
                    const float f0 = float_at(game, path + 0x1Cu) - float_at(game, path + 0x18u);
                    f20 = f20 + hot::psp_mul(f2, f0);
                }
            }
        }
    } else {
        f21 = f20;
    }
    if (out != 0u) put_float(game, out, f21 - f20);
    return f20;
}

// func_088C36E4(state): +0x24's byte +0x50 = how many cars precede this one in the chain (func_088B29FC from
// +0x10, next car's byte +0x51, up to func_088B16D4 steps); its counter +0xA2 counts up to 255 (reset while
// byte +0xA1 is -1).
GT_FUNCTION(0x088C36E4u, func_088C36E4, Void, (Game &game, u32 self)) {
    const u32 race = word(game, self), car = word(game, self + 36u);
    u32 key = word(game, self + 16u);
    u32 ahead = 0u;
    {
        Frame frame(game, 0x20u);
        const auto steps = static_cast<s32>(func_088B16D4(game, race));
        for (s32 i = 0; i < steps; ++i) {
            const u32 found = func_088B29FC(game, race, key);
            if (found == 0u) continue;
            key = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, word(game, found + 40u) + 81u))));
            if (key == 0xFFFFFFFFu) break;
            ++ahead;
        }
    }
    put8(game, car + 80u, static_cast<u8>(ahead));
    if (s8_at(game, car + 161u) == -1) {
        put8(game, car + 162u, 0u);
    } else if (const u32 count = u8_at(game, car + 162u); count != 255u) {
        put8(game, car + 162u, static_cast<u8>(count + 1u));
    }
}

// func_088C37C0(this): resets this->ptr24's tracking state (ids to 0xFF, distances to 1000.0f,
// counters cleared).
GT_FUNCTION(0x088C37C0u, func_088C37C0, Void, (Game &game, u32 a0)) {
    const u32 q = word(game, a0 + 0x24u);
    constexpr u32 kThousand = 0x447A0000u;  // 1000.0f
    put8(game, q + 0xA1u, 0xFFu);
    put(game, q + 0x9Cu, kThousand);
    put(game, q + 0x44u, 0u);
    put16(game, q + 0x48u, 0u);
    put8(game, q + 0x4Au, 0u);
    put8(game, q + 0x4Bu, 0u);
    put8(game, q + 0x50u, 0u);
    put8(game, q + 0x51u, 0xFFu);
    put(game, q + 0x58u, kThousand);
    put(game, q + 0x5Cu, kThousand);
    put(game, q + 0x60u, kThousand);
    put(game, q + 0x98u, kThousand);
    put8(game, q + 0xA0u, 0xFFu);
}

// func_088C3808(a, b) -> |(b.x - a.x) * a.dx + (b.y - a.y) * a.dy|: b's distance along a's direction
// (positions at +0x10/+0x14 and direction at +0x1C/+0x20 of each ptr8).
GT_FUNCTION(0x088C3808u, func_088C3808, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 a = word(game, a0 + 0x8u);
    const u32 b = word(game, a1 + 0x8u);
    float dx = float_at(game, b + 0x10u) - float_at(game, a + 0x10u);
    float dy = float_at(game, b + 0x14u) - float_at(game, a + 0x14u);
    dy = dy * float_at(game, a + 0x20u);
    dx = dx * float_at(game, a + 0x1Cu);
    float along = dx + dy;
    if (along < 0.0f) along = -along;
    return along;
}

// func_088C3858(this, other): keeps the nearest — when func_088C3808(this, other) is below
// this->ptr24's float at +0x98, stores it there and other's id byte (+0x10) at +0xA0.
GT_FUNCTION(0x088C3858u, func_088C3858, Void, (Game &game, u32 a0, u32 other)) {
    const u32 best = word(game, a0 + 0x24u);
    Frame frame(game, 0x10u);
    const float distance = func_088C3808(game, a0, other);
    if (distance < float_at(game, best + 0x98u)) {
        put(game, best + 0x98u, std::bit_cast<u32>(distance));
        put8(game, best + 0xA0u, static_cast<u8>(word(game, other + 0x10u)));
    }
}

// Leaf over two car-like records p and q: projects q - p on p's axes, takes the clearances between the boxes and either keeps
// the smallest in out +0x58/+0x5C/+0x60 with a byte at +0x4A/+0x4B, or raises out+0x44 (tag at +0x51 unless -1);
// quiet & 0xFF suppresses some of the raises.
GT_FUNCTION(0x088C3D5Cu, func_088C3D5C, Void, (Game &game, u32 p, u32 q, u32 tag, u32 quiet, u32 out)) {
    const bool silent = (quiet & 0xFFu) != 0u;
    const float dx = float_at(game, q + 0x28u) - float_at(game, p + 0x28u);
    const float dy = float_at(game, q + 0x2Cu) - float_at(game, p + 0x2Cu);
    const float dz = float_at(game, q + 0x30u) - float_at(game, p + 0x30u);
    const float ax = float_at(game, p + 0x34u);
    const float ay = float_at(game, p + 0x38u);
    const float az = float_at(game, p + 0x3Cu);
    const float bx = float_at(game, p + 0x40u);
    const float by = float_at(game, p + 0x44u);
    const float bz = float_at(game, p + 0x48u);
    const float along = dx * ax + dy * ay + dz * az;
    const float side = dx * bx + dy * by + dz * bz;
    float along_gap;
    if (0.0f < along) along_gap = along - (float_at(game, p + 0x4Cu) + float_at(game, q + 0x58u));
    else along_gap = -along - (float_at(game, p + 0x58u) + float_at(game, q + 0x4Cu));
    float side_gap;
    if (0.0f < side) side_gap = side - (float_at(game, p + 0x54u) + float_at(game, q + 0x60u));
    else side_gap = -side - (float_at(game, p + 0x60u) + float_at(game, q + 0x54u));
    const float closing = bx * (float_at(game, q + 0x64u) - float_at(game, p + 0x64u)) +
                          by * (float_at(game, q + 0x68u) - float_at(game, p + 0x68u)) +
                          bz * (float_at(game, q + 0x6Cu) - float_at(game, p + 0x6Cu));
    float predicted_gap = side_gap;
    if (-0.1f < along_gap) {
        if (0.0f < side) {
            if (closing < 0.0f) predicted_gap = side_gap + closing;
        } else if (0.0f < closing) {
            predicted_gap = side_gap + closing * -0.1f;
        }
    }
    if (predicted_gap < 0.3f && -0.1f < along_gap) {
        const u32 slot = 0.0f < along ? 0x58u : 0x5Cu;
        if (!(along_gap < float_at(game, out + slot))) return;
        put_float(game, out + slot, along_gap);
        u32 value = 0u;
        if (side_gap < 0.0f) {
            const u32 depth = truncated_word(side_gap * -100.0f);
            value = 0xFAu;
            if (depth < 0xFBu) value = depth & 0xFFu;
        }
        put8(game, out + (slot == 0x58u ? 0x4Au : 0x4Bu), value);
        return;
    }
    if (side < 0.0f) return;
    if (0.2f < along_gap) return;
    if (side_gap < float_at(game, out + 0x60u)) put_float(game, out + 0x60u, side_gap);
    const auto raise = [&](float limit) {
        if (!(float_at(game, out + 0x44u) < limit)) return;
        if (tag != 0xFFFFFFFFu) put8(game, out + 0x51u, tag);
        put_float(game, out + 0x44u, limit);
    };
    float limit = 0.0f;
    if (side_gap < 0.5f && along < 0.5f) {
        limit = 1.0f;
        if (-0.5f < along) {
            if (!silent) raise(limit);
            return;
        }
    }
    if (0.0f < closing) {
        if (side_gap < 0.5f) limit = 0.08f;
        else if (side_gap < 4.0f) limit = 0.02f;
        raise(limit);
        return;
    }
    float gap = side_gap;
    if (gap < 0.05f) gap = 0.05f;
    const float speed = -closing;
    const float time = gap / speed;
    if (5.0f < time) {
        limit = 0.1f;
        if (!(gap < 0.5f)) {
            limit = 0.05f;
            if (!(gap < 4.0f)) limit = 0.0f;
        }
    } else {
        limit = 1.0f;
        if (!(time < 1.0f) && !(5.55f < speed)) limit = 0.5f;
    }
    if (!silent) raise(limit);
}

} // namespace gt::game
