// Functions from 088C0000 on, in address order.
#include "gt/globals/08CE3.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088C0738u, func_088C0738, Void, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088C0738_1> target)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    const Ptr<Object_088BB57C> state = self->f24;
    const float small_bearing = float_of(0x3EB2B8C2u);  // 0.34906584
    const float half_bearing = float_of(0x3F490FDBu);   // 0.7853982
    {
        const Ptr<Object_088BC000_result> car = pointer_cast<Object_088BC000_result>(self->f4.f4);
        if (car->f3 != 2 && car->fE == 0u) {
            state->f6F = 0u;
            state->f6D = 0u;
            state->f6E = 0u;
            return;
        }
    }
    const u32 phase = state->f10;
    if (phase == 3u || phase == 4u) {
        state->f6F = 0u;
        state->f6D = 0u;
        state->f6E = 0u;
        return;
    }

    // The bearing of the target from the car, then how many of the four wheels are not raised.
    const float turn = func_08B4A430(game, -target->f0, target->f4);
    local_8 = turn;
    const float bearing = func_0893C60C(game, &local_8, address_of(self->f2C->f10));
    const float bearing_abs = std::fabs(bearing);
    u32 grounded = 4u;
    const Ptr<Object_088BC000_result> wheels = pointer_cast<Object_088BC000_result>(self->f4.f4);
    for (u32 wheel = 0u; wheel < 4u; ++wheel) {
        if (wheels->f70[wheel].fED != 0u) --grounded;
    }

    // Common end: one tick off +0x6F, from a counter of 60 on keep it alive, then hand the light (-1: none) to the input object.
    const auto finish = [&](u32 light, u32 flag, u32 counter) {
        const u32 tick = state->f6F;
        if (tick != 0u) state->f6F = tick - 1u;
        if ((counter & 0xFFu) >= 0x3Cu) {
            const u32 scene_now = func_088B1A0C(game, self->f0);
            if (!((scene_now - 2u) < 2u) && 0.0f < state->f44) {
                const Ptr<Object_088BBED4> input = self->f1C;
                if (call_virtual(game, input, 0x18u, {input, 6u}).v0 != 0u) {
                    const u32 block = frame.at(0x10u);
                    put(game, block, 5u);
                    put(game, block + 8u, 6u);
                    put(game, block + 4u, 0u);
                    const u32 element_count = self->f4.fC;
                    const Ptr<Object_08865F04_2> element_table = self->f4.f8;
                    put(game, block + 0xCu, state->f11);
                    const Ptr<float> element = func_088DF13C(game, element_table, element_count);
                    const float element_value = *element;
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
                    const Ptr<Object_088BC000_result> car_now = pointer_cast<Object_088BC000_result>(self->f4.f4);
                    const float offset_y = float_at(game, frame.at(0x38u)) - car_now->f10;
                    const float offset_z = float_at(game, frame.at(0x3Cu)) - car_now->f14;
                    const float distance = psp_mul(offset_y, offset_y) + psp_mul(offset_z, offset_z);
                    const float first = func_08B4A430(game, -float_at(game, frame.at(0x44u)), float_at(game, frame.at(0x48u)));
                    const Ptr<Object_088BC000_result> car_second = pointer_cast<Object_088BC000_result>(self->f4.f4);
                    local_4 = first;
                    const float second = func_08B4A430(game, -car_second->f1C, car_second->f20);
                    local_0 = second;
                    const float difference = func_0893C60C(game, &local_4, &local_0);
                    const Ptr<CarRecord> parameters = self->f4.f0;
                    float angle = parameters->f78;
                    if (angle <= 0.0f) angle = half_bearing;
                    const float span = parameters->wheel_base;
                    const float share = span / func_08B49CC8(game, angle);
                    const float shaped = func_08B499B8(game, difference);
                    const Ptr<Object_088BC000_result> car_last = pointer_cast<Object_088BC000_result>(self->f4.f4);
                    const float remaining = 1.0f - shaped;
                    const float speed = car_last->f6C4;
                    const float squared = psp_mul(speed, speed);
                    const float margin = psp_mul(squared, 0.08f);
                    const float reached = psp_mul(share, remaining) + 4.0f;
                    const float limit = reached + margin;
                    if (distance <= 4.0f) {
                        state->f6F = 0u;
                    } else if (distance <= psp_mul(limit, limit)) {
                        float ticks = psp_mul(squared, 0.005f);
                        ticks += 1.0f;
                        ticks = psp_mul(ticks, 60.0f);
                        const float two_power_31 = float_of(0x4F000000u);
                        u32 count = truncated_word(ticks);
                        if (two_power_31 <= ticks) count = truncated_word(ticks - two_power_31) | 0x80000000u;
                        state->f6F = count;
                    }
                }
            }
        }
        if (light == 0xFFFFFFFFu) return;
        const Ptr<Object_088BBED4> input = self->f1C;
        const u32 handler = call_virtual(game, input, 0x24u, {input, light}).v0;
        func_088BF978(game, handler, flag, self);
    };

    // Scenes 2 and 3 reset the countdown and end with no light.
    const u32 scene = func_088B1A0C(game, self->f0);
    if ((scene - 2u) < 2u) {
        state->f6E = 0u;
        state->f6D = 0u;
        finish(0xFFFFFFFFu, 0u, 0u);
        return;
    }
    // Countdown running: the counter at +0x6E advances (past 59 it wraps to 180).
    if (state->f6D != 0u) {
        const u32 current = state->f6E;
        u32 counter = current;
        if (current != 0xFFu) {
            counter = (current + 1u) & 0xFFu;
            state->f6E = counter;
            if (counter >= 0x3Cu) {
                counter = 0xFFFFFFB4u;
                state->f6E = counter;
            }
        }
        u32 light = 0xFFFFFFFFu;
        if (grounded == 4u && !(small_bearing <= bearing_abs) && state->fF != 1u) {
            const u32 next_phase = state->f10;
            state->f6D = 0u;
            light = next_phase == 9u ? 2u : next_phase == 8u ? 1u : 6u;
        }
        finish(light, 0u, counter);
        return;
    }
    // No countdown: the light stays off unless the car is far from the target with a large bearing.
    state->f6E = 0u;
    if (grounded != 0u) {
        if (signed_of(state->f8) < 0x3A98 || bearing_abs <= small_bearing) {
            finish(0xFFFFFFFFu, 0u, 0u);
            return;
        }
        const float y = target->f4;
        const float x = target->f0;
        if (!(400.0f < psp_mul(x, x) + psp_mul(y, y))) {
            finish(0xFFFFFFFFu, 0u, 0u);
            return;
        }
    }
    // Two points from the input object decide `inside`; a near enough pass at the gate marks the target as passed.
    u32 inside = bearing < 0.0f ? 1u : 0u;
    const Ptr<Object_088BBED4> input = self->f1C;
    if (call_virtual(game, input, 0x18u, {input, 9u}).v0 != 0u && call_virtual(game, input, 0x18u, {input, 8u}).v0 != 0u) {
        const u32 block = frame.at(0x10u);
        put(game, block + 8u, 9u);
        put(game, block, 1u);
        put(game, block + 4u, 0u);
        const u32 element_count = self->f4.fC;
        const Ptr<Object_08865F04_2> element_table = self->f4.f8;
        put(game, block + 0xCu, state->f11);
        const Ptr<float> element = func_088DF13C(game, element_table, element_count);
        const float element_value = *element;
        put_float(game, block + 0x14u, 0.0f);
        put_float(game, block + 0x10u, element_value);
        put_float(game, frame.at(0x40u), 0.0f);
        put_float(game, frame.at(0x3Cu), 0.0f);
        put_float(game, frame.at(0x38u), 0.0f);
        const u32 outer = call_virtual(game, input, 0x1Cu, {input}).v0;
        call_virtual(game, outer, 8u, {outer, input, block});
        const Ptr<Object_088BC000_result> car_near = pointer_cast<Object_088BC000_result>(self->f4.f4);
        const float near_y = float_at(game, frame.at(0x38u)) - car_near->f10;
        const float near_z = float_at(game, frame.at(0x3Cu)) - car_near->f14;
        put(game, block + 8u, 8u);
        const u32 outer_second = call_virtual(game, input, 0x1Cu, {input}).v0;
        call_virtual(game, outer_second, 8u, {outer_second, input, block});
        const Ptr<Object_088BC000_result> car_far = pointer_cast<Object_088BC000_result>(self->f4.f4);
        const float far_z = float_at(game, frame.at(0x3Cu)) - car_far->f14;
        const float far_y = float_at(game, frame.at(0x38u)) - car_far->f10;
        const float near_distance = psp_mul(near_y, near_y) + psp_mul(near_z, near_z);
        const float far_distance = psp_mul(far_y, far_y) + psp_mul(far_z, far_z);
        inside = near_distance < far_distance ? 1u : 0u;
        const Ptr<Object_088BB664_1> gate = self->f18;
        if (1.0f < gate->f8) {
            if (0.0f < psp_mul(near_y, far_y) + psp_mul(near_z, far_z)) target->f18 = 1u;
        }
    }
    // The light only comes on past 45 degrees of bearing; the side picks 9 or 8.
    if (!(half_bearing < bearing_abs)) {
        finish(0xFFFFFFFFu, 0u, state->f6E);
        return;
    }
    const u32 marker = inside != 0u ? 1u : 2u;
    state->f6D = marker;
    finish(marker == 1u ? 9u : 8u, 1u, state->f6E);
}

// 0x088C10B0 (a0 = a wheel-like object: +8 is a settings block, +0x24 a state block; a1 = an output block: word +0xC
// and +0x10 cleared, the float answer at +8): 0x08B4A430(self, out, -a1[0], a1[4]) answers a float that 0x0893C60C
// (sp + 4, sp) turns into the stored value. With the state block's byte +0xF equal to 1 the settings' +0x6C4 picks a
// steering angle (0.1745, or 0.1745 - x*0.8727/8.3333 when it is below -8.3333, with the output word at +0xC = -1 or
// the settings pointer); otherwise the magnitude of the answer against 1.0472 and the byte +0xF == 2 select a branch
// that sets +0xC / +0x10 from the same value's sign. A non-zero counter at state +0x6C is decremented and returned;
// else 0x088C0DCC(self, 0, state[0x97] & 1, state[0x97] & 2) with the angle in f13 decides, and v0 = -0x4C.
GT_FUNCTION(0x088C10B0u, func_088C10B0, Word, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088C10B0_1> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<Object_088BB57C> state = self->f24;
    const float input = out->f0;
    const float other = out->f4;
    out->fC = 0u;
    out->f10 = 0u;
    const float accumulated = func_08B4A430(game, -input, other);
    local_4 = accumulated;
    local_0 = self->f4.f4->f704;
    const float answer_3 = func_0893C60C(game, &local_4, &local_0);
    const float answer = answer_3;
    out->f8 = answer;
    const float magnitude = std::fabs(answer);
    const Ptr<Object_088BC000_result> settings = pointer_cast<Object_088BC000_result>(self->f4.f4);
    const u32 mode = state->fF;
    const float measured = settings->f6C4;
    const float kHigh = std::bit_cast<float>(0x3F860A92u);
    const float kLow = std::bit_cast<float>(0x3E32B8C2u);
    float angle;
    if (mode == 1u) {
        // v0 = -1 is set in the delay slot at 0x088C1144 and stays through the whole branch.
        if (0.0f <= measured) {
            angle = kLow;
            out->fC = 0xFFFFFFFFu;
        } else if (!(std::bit_cast<float>(0xC1055556u) < measured)) {
            angle = kHigh;  // mtc1 at 0x088C115C runs before the likely branch
            out->fC = 0xFFFFFFFFu;
        } else {
            angle = kLow - hot::psp_mul(measured, std::bit_cast<float>(0x3F5F66F3u)) / std::bit_cast<float>(0x41055556u);
            out->fC = 0xFFFFFFFFu;
        }
    } else {
        angle = kHigh;  // mtc1 at 0x088C11A8
        if (!(magnitude < kHigh) && mode != 2u) {
            if (std::bit_cast<float>(0x3F0E38E4u) < measured) {
                out->f10 = 1u;
            } else {
                out->fC = 0xFFFFFFFFu;
            }
        } else if (!(std::bit_cast<float>(0xBF0E38E4u) < measured)) {
            out->f10 = 1u;
        } else {
            out->fC = 1u;  // the delay slot of the next test, always
            if (!(0.0f <= measured) && u8_at(game, self->f4.f4 + 0x5F9u) == 0u) out->f10 = 1u;
        }
    }
    const u32 counter = state->f6C;
    if (counter != 0u) {
        state->f6C = counter - 1u;
        return counter - 1u;
    }
    const u32 bits = state->f97;
    const u32 answer_2 = func_088C0DCC(game, self, 0u, bits & 1u, bits & 2u, magnitude, angle);
    const u32 verdict = answer_2;
    const u32 previous = state->fF;
    if (verdict != previous) {
        state->f6C = 0xFFFFFFB4u;  // the asm's v0 = -0x4C, stored as a byte
        state->fF = verdict;
    }
    return 0xFFFFFFB4u;
}

GT_FUNCTION(0x088C12A8u, func_088C12A8, Word, (Game &game, Ptr<Object_088BBA00_1> a0, Ptr<Object_088C10B0_1> a1)) {
    return func_088C10B0(game, a0, a1);
}

// 0x088C12B0.
GT_FUNCTION(0x088C12B0u, func_088C12B0, Word, (Game &game, Ptr<Object_088BBA00_1> self, Ptr<Object_088C12B0_1> arg, u32 a2, float f0_given, float f1)) {
    const u32 mode = a2 & 0xFFu;
    const float entry_factor = f0_given;  // $f23
    const float blend = f1;         // $f22
    GT_FRAME(0x70u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);

    const Ptr<Object_088BC9A8> s5 = address_of(self->f4);
    const Ptr<Object_088BB57C> s2 = self->f24;
    const Ptr<Object_088BB664_1> s6 = self->f18;

    float f20 = 0.0f;
    float f21 = 0.0f;
    u32 a1 = 0u;
    u32 s7 = 0u;
    u32 counter = 0u;

    if (arg->fC == 1u) {
        // ---- the long body, 0x088C1328 .. 0x088C1E18 ----
        if (arg->f10 == 1u) s2->f2C = float_of(0x3DB851ECu);  // 0x088C1334
        const u32 state = s2->f10;
        s2->f14 = 0u;  // 0x088C1350, the delay slot of the state check: runs for every state

        // The byte at s2 + 0xF selects the follow-up block: path A (the "else" below) reaches the dispatch through
        // 0x088C1458, which pre-selects s2's own factors for a +0xF byte of 2; paths B (states 3 and 4) enter at
        // 0x088C1648 and keep f20 as their block left it.
        bool from_1458 = false;

        if (state == 4u) {
            // 0x088C1354: f20 = f21 = 6.944…, the +0xF byte, s7 = 3, and s2 + 0x14 = 1.
            f20 = float_of(0x40DE38E4u);
            f21 = f20;
            a1 = s2->fF;
            s7 = 3u;
            s2->f14 = 1u;
        } else if (state == 3u) {
            // ---- 0x088C14D8 .. 0x088C1644 ----
            const Ptr<Object_088BBED4> object = self->f1C;
            f20 = call_pointer(game, object->f0->f14, {object}).f0;
            const Ptr<float> entry = func_088DF13C(game, self->f4.f8, self->f4.fC);
            f21 = *entry;
            if (f21 < hot::psp_mul(f20, float_of(0x3F000000u))) f21 = f21 + f20;
            const u32 answered =
                call_pointer(game, object->f0->f3C, {object, address_of(local_8)}).v0;
            if (answered == 0u) {
                bits(local_8) = 0u;  // 0x088C1534, the delay slot of the `beql` at 0x088C1530
                bits(local_10) = 0u;
                bits(local_C) = 0u;
            } else {
                call_pointer(game, object->f0->f34, {object, address_of(local_C)});
                call_pointer(game, object->f0->f38, {object, address_of(local_10)});
            }
            const float limit = local_C;
            if (f21 < limit) {
                // 0x088C1580
                f20 = s2->f18;
                s7 = s2->f12;
                f21 = s2->f1C;
                a1 = s2->fF;
            } else {
                const float blended = hot::psp_mul(local_10, float_of(0x3F19999Au)) +
                                      hot::psp_mul(limit, float_of(0x3ECCCCCDu));
                if (f21 < blended) {
                    // 0x088C15BC
                    f20 = s2->f18;
                    s7 = s2->f12;
                    f21 = s2->f1C;
                    a1 = s2->fF;
                } else if (!(f21 < local_8)) {
                    // 0x088C163C
                    f20 = s2->f18;
                    f21 = s2->f1C;
                    s7 = s2->f12;
                    a1 = s2->fF;
                } else {
                    // 0x088C15E0..0x088C1644: s2 + 0x14 = 1, then s7 = 1 unless s2's own factor is smaller.
                    const float global = g_08CE304C;
                    const float rate = s6->f38;
                    f20 = rate + global;
                    s2->f14 = 1u;
                    s7 = 1u;
                    if (s2->f18 < f20) {
                        f20 = s2->f18;
                        s7 = s2->f12;
                        s2->f14 = 0u;
                    }
                    f21 = s2->f1C;
                    const float sum = global + rate;
                    if (f21 >= sum) f21 = sum;
                    a1 = s2->fF;
                }
            }
        } else {
            // ---- 0x088C1380: neither state 3 nor 4 ----
            from_1458 = true;
            const s32 at_51 = s2->f51;
            f20 = s2->f18;
            f21 = s2->f1C;
            s7 = s2->f12;
            if (at_51 != -1 && s16(s2->fC) < 0x78 && mode == 0u) {
                // 0x088C13AC: a1 still holds the signed byte at s2 + 0x51 — both `lbu a1, 0xF(s2)` delay slots
                // (0x088C13A0, 0x088C13A8) belong to likely branches that leave for 0x088C1458.
                const Ptr<Object_088C12B0_engine> engine = func_088B29FC(game, self->f0, static_cast<u32>(at_51));
                float speed = 0.0f;
                if (engine != 0u) speed = engine->fC->f6C4;
                float limit;
                if (s2->f96 == 0) {
                    limit = (float_of(0x3F000000u) < arg->f14) ? speed - float_of(0x4031C71Du)
                                                                         : speed - float_of(0x3FB1C71Du);
                } else {
                    limit = speed - float_of(0x40B1C71Du);
                }
                if (limit < float_of(0x41055556u)) limit = float_of(0x41055556u);
                s7 = 4u;
                if (limit < f21) f21 = limit;
            }
            a1 = s2->fF;
        }

        // ---- 0x088C1648 / 0x088C1458: the byte at s2 + 0xF picks the follow-up ----
        bool direct = false;
        if ((a1 & 0xFFu) == 2u) {
            if (from_1458) {
                // 0x088C1468: the only path that replaces f20 here.
                f20 = (std::fabs(float(arg->f8)) < float_of(0x3FB2B8C2u)) ? float_of(0x415E38E4u)
                                                                             : float_of(0x40B1C71Du);
            }
            direct = true;
        } else if (s2->f6E >= 0x3Cu) {
            // 0x088C14A8: the same clamp, then the same call as the +0xF == 2 path.
            if (float_of(0x41B1C71Du) < f20) f20 = float_of(0x41B1C71Du);
            direct = true;
        }

        if (direct) {
            // 0x088C1670: skip the counter clamp entirely (0x088C1684 jumps to 0x088C1BF0).
            func_088BE83C(game, self, f20, float_of(0xBF000000u));
            s2->f16 = 0u;
        } else {
            // ---- 0x088C2230: the jump table at 0x08C89DFC, case = s7, s7 >= 5 falls through the switch ----
            switch (s7) {
            case 0u: {
                // 0x088C1B78
                s2->f28 = 1.0f;
                s2->f16 = 0u;
                GT_LOCAL(Object_088C50B8, scratch, 0x14u);
                func_088C50B8(game, &scratch, self->f1C, s2->f10);
                const u32 base = scratch.f0;
                const u32 index = s2->f11;
                // 0x088C1BB4, the `movn a1, v0, v1` in the call's delay slot.
                const u32 slot = (index != 0u) ? (index - 1u) : (base - 1u);
                const Ptr<Object_088C12B0_found> found = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), slot);
                if (found->f0 == 0u) {
                    // 0x088C1BC8: the sign of the next byte picks whether the byte at s2 + 0x95 is replaced.
                    const s32 following = found->f1;
                    if (following > 0) s2->f95 = static_cast<u32>(following);
                }
                counter = s2->f16;
                break;
            }
            case 1u:
            case 2u: {
                // ---- 0x088C16DC .. 0x088C1B74 ----
                const float magnitude = std::fabs(float(arg->f8));
                const float range = s6->f50;
                bool proceed = false;
                float proximity = 0.0f;  // $f27
                if (magnitude < range) {
                    proximity = (range - magnitude) / range;
                    proceed = !(proximity <= 0.0f) && s2->f11 != 0u && !(f21 <= f20) &&
                              arg->f18 == 0u;
                }
                if (!proceed) {
                    f21 = f20;  // 0x088C1704 and friends: the delay slot of every early exit
                } else {
                    // 0x088C1748: the two neighbouring entries of the table at word(a0 + 0x1C)
                    GT_LOCAL(Object_088C50B8, scratch, 0x14u);
                    func_088C50B8(game, &scratch, self->f1C, s2->f10);
                    const u32 base = scratch.f0;
                    const u32 index = s2->f11;
                    const u32 picked = ((base ^ index) == 0u) ? 0u : index;  // 0x088C1770, `movz a1, zero, v0`
                    const u32 first = func_088C5324(game, &scratch.f0, picked);
                    const Ptr<Object_088C12B0_first_slot> first_slot = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), first);
                    float lower = first_slot->f14;  // $f26
                    const u32 back = s2->f11 - 1u;
                    // 0x088C179C, the `movn a1, s0, v0` in the call's delay slot.
                    const u32 wrapped = (static_cast<s32>(back) < 0) ? (back + base) : back;
                    const u32 second = func_088C52A0(game, &scratch.f0, wrapped);
                    const Ptr<Object_088C12B0_second_slot> second_slot = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), second);
                    const float upper = second_slot->f14;  // $f24
                    if (lower < upper) {
                        const Ptr<Object_088BBED4> object = self->f1C;
                        lower = lower + call_pointer(game, object->f0->f14, {object}).f0;
                    }
                    bool boost = false;
                    if (!(lower <= upper)) {
                        const Ptr<float> at = func_088DF13C(game, self->f4.f8, self->f4.fC);
                        boost = !(*at < upper);
                    }
                    if (!boost) {
                        f21 = f20;
                    } else {
                        const Ptr<float> at = func_088DF13C(game, self->f4.f8, self->f4.fC);
                        const float position = (*at - upper) / (lower - upper);  // $f0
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
                const Ptr<Object_088C12B0_entry_v2> entry = func_088DF13C(game, self->f4.f8, self->f4.fC);
                const u32 extra = arg->f18;
                if (entry->f54 != 0u) {
                    // 0x088C1910 -> 0x088C1918
                    if (extra != 0u) f21 = hot::psp_mul(f21, float_of(0x3F733333u));
                } else if (static_cast<s32>(s2->f16) < static_cast<s32>(s6->f3C) ||
                           extra != 0u) {  // 0x088C18B4: a set +0x18 word takes the scaling, never the addition
                    if (extra != 0u) f21 = hot::psp_mul(f21, float_of(0x3F733333u));
                } else {
                    // 0x088C18BC
                    f21 = f21 + s6->f30;
                    if (s6->f4C != 0u) {
                        const float travel = std::fabs(float(arg->f8));
                        const float limit = s6->f50;
                        if (travel < limit) {
                            f21 = f21 + hot::psp_mul(s6->f54, limit - travel) / limit;
                        }
                    }
                }
                const float gain = f21 - f20;  // $f25

                if (!(gain <= 0.0f) && s6->f97 != 0u) {
                    // ---- 0x088C194C: the wheel-slip correction ----
                    const Ptr<Object_088C12B0_engine_v2> engine = func_088B29FC(game, self->f0, self->f4.fC);
                    const u32 lane = ((engine->f3FC ^ 1u) != 0u ? 1u : 0u) << 1;
                    const Ptr<Object_088BC000_result> table = pointer_cast<Object_088BC000_result>(self->f4.f4);
                    const Ptr<Object_088C12B0_wheel0> wheel0 = address_of(table->f70[lane]);
                    const Ptr<Object_088C12B0_wheel0> wheel1 = address_of(table->f70[lane + 1u]);
                    const float product0 = hot::psp_mul(wheel0->f58, wheel0->f68);
                    const float product1 = hot::psp_mul(wheel1->f58, wheel1->f68);
                    const float spin0 = std::fabs(float(table->f70[lane].f74));
                    const float spin1 = std::fabs(float(table->f70[lane + 1u].f74));
                    float slip0 = 0.0f;
                    float slip1 = 0.0f;
                    if (0.0f < product0) slip0 = spin0 / product0;
                    if (0.0f < product1) slip1 = spin1 / product1;
                    const Ptr<Object_088BB4B8_1> body = self->f14;
                    const float slip = hot::psp_mul(slip0 + slip1, float_of(0xBF000000u)) + 1.0f;  // $f24
                    if (slip < body->f258) {
                        const u32 steps = s6->f97 - 1u;
                        const float curve = func_089468C0(game, address_of(body->f240), static_cast<float>(steps) / 100.0f);
                        const float current = body->f258;
                        float value = curve + hot::psp_mul(slip / current, hot::psp_mul(curve - 1.0f, float_of(0xC0000000u)));
                        value = hot::psp_mul(curve, value);
                        f21 = f20 + hot::psp_mul(gain, value);
                    }
                }
                // 0x088C1A84: f12 = f21 on every path here.
                func_088BE83C(game, self, f21, float_of(0xBF000000u));

                if (u8(s2->f96) != 0u) {
                    counter = s2->f16 + 1u;
                } else {
                    // 0x088C1AA4: four wheel entries, s2 + 0x96 from their average against the table's value.
                    float total = 0.0f;
                    u32 index = 0u;
                    u32 offset = 0x70u;
                    do {
                        const Ptr<Object_088C12B0_node> node = self->f4.f4 + offset;
                        const u32 value =
                            func_0894268C(game, self->f4.f0, index, node->fE9);
                        index += 1u;
                        offset += 0x118u;
                        total = total + float_at(game, value);
                    } while (index != 4u);
                    const Ptr<Object_088BC000_result> table = pointer_cast<Object_088BC000_result>(self->f4.f4);
                    float ratio = table->f720 / hot::psp_mul(total, float_of(0x3E800000u));  // 0.25
                    if (ratio < 0.0f) ratio = -ratio;
                    if (float_of(0x3F666666u) < ratio) s2->f96 = 5u;
                    else if (float_of(0x3F000000u) < ratio) s2->f96 = (s7 == 1u) ? 4u : 3u;
                    counter = s2->f16 + 1u;
                }
                s2->f16 = counter;
                break;
            }
            case 3u: {
                // 0x088C168C
                func_088BE83C(game, self, f21, float_of(0xC0000000u));
                s2->f16 = 0u;
                counter = 0u;  // 0x088C16A4, the `v1 = 0` before the jump
                break;
            }
            case 4u: {
                // 0x088C16B0
                func_088BE83C(game, self, f21, float_of(0xBF800000u));
                counter = s2->f16 + 1u;
                s2->f16 = counter;
                break;
            }
            default:
                // 0x088C2230: s7 >= 5 skips the jump table and only keeps the counter.
                counter = s2->f16;
                break;
            }
            // ---- 0x088C1BD8: the counter clamp ----
            if ((counter & 0xFFFFu) >= 0x1771u) s2->f16 = 0x1770u;
        }

        // ---- 0x088C1BF0 ----
        s2->f28 = hot::psp_mul(s2->f28, entry_factor);

        // ---- 0x088C1BFC ----
        if (s6->f97 != 0u) {
            const u32 steps = s6->f97 - 1u;
            s2->fA8 = func_089468C0(game, address_of(self->f14->f24C), static_cast<float>(steps) / 100.0f);
        }
        // ---- 0x088C1C34: five gates, then the "extend" block ----
        bool extend = false;
        if (s2->fF == 0u && s2->f6D == 0u &&
            s2->f20 == 0.0f && u8(s2->f96) != 0u &&
            ((s2->f10 - 3u) & 0xFFu) >= 2u) {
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
            const u32 at_12 = s2->f12;
            if (at_12 == 2u) {
                // 0x088C1CDC
                const float held = s2->f5C;
                if (!(float_of(0x40A00000u) <= held)) {
                    const s32 bound = gt::trunc_word(limit + hot::psp_mul(held, float_of(0x41F00000u)));
                    if (!(static_cast<s32>(s2->f4B) < bound)) {
                        const u32 at_10 = s2->f10;
                        if (at_10 == 1u) func_088BF978(game, 6u, 0u, self);
                        else if (at_10 == 6u) func_088BF978(game, 2u, 0u, self);  // 0x088C1D38: a0 = 2
                    }
                }
            } else if (at_12 == 1u) {
                // 0x088C1D44
                const float held = s2->f58;
                if (held < float_of(0x40A00000u)) {
                    const s32 bound = gt::trunc_word(limit + hot::psp_mul(held, float_of(0x41F00000u)));
                    if (!(static_cast<s32>(s2->f4A) < bound)) {
                        const u32 at_10 = s2->f10;
                        if (at_10 == 2u) func_088BF978(game, 6u, 0u, self);
                        else if (at_10 == 6u) func_088BF978(game, 1u, 0u, self);
                    }
                }
            }
        }

        // ---- 0x088C1DBC ----
        {
            const s32 divided = static_cast<s32>(s2->f8) / 3;  // 0x088C1DC4: the 0x55555556 multiply
            const u32 result = func_088DA1C8(game, self->f4.f8, self->f4.fC);
            const u32 threshold = (result + 1u) * 100u + 0x1388u;
            if (static_cast<s32>(threshold) < divided) func_088BFA4C(game, self, mode);
        }
    } else {
        // ---- 0x088C1E1C .. 0x088C1E58: the short path (word(a1 + 0xC) == -1 fills s2 + 0x3A) ----
        if (arg->fC == 0xFFFFFFFFu) {
            s2->f3A = 1u;
            s2->f28 = 1.0f;
        } else {
            s2->f28 = 0.0f;
        }
        if (arg->f10 == 0u) s2->f2C = 0.0f;
        else s2->f2C = 1.0f;
        s2->f16 = 0u;
    }

    // ---- 0x088C1E5C: blend the two factors, then the rate damping ----
    if (!(blend <= 0.0f)) {  // 0x088C1E60: `c.le.s $f22, $f1` then `bc1tl`, so only f22 <= 0 leaves here
        if (self->f4.f4->f5F8 >= 2u) {
            const float t = blend - 1.0f;  // $f13
            float keep = 1.0f - hot::psp_mul(t, s6->f18);
            if (keep < 0.0f) keep = 0.0f;
            s2->f28 = hot::psp_mul(keep, s2->f28);
            const float rise = hot::psp_mul(t, s6->f1C) + s2->f2C;
            s2->f2C = rise;
            if (1.0f < rise) s2->f2C = 1.0f;
        }
    }

    // ---- 0x088C1EE0: the timer / recovery states ----
    const u32 timer_state = s2->fA5;
    if (timer_state == 5u) {
        const u32 value = s2->fA7;
        const bool instant = (value ^ 0xFFu) < 1u;
        float rate = float_of(0x41B1C71Du);  // 22.22
        if (!instant) rate = hot::psp_mul(static_cast<float>(value), float_of(0x3E8E38E4u));
        float scale = 1.0f;  // $f20
        const u32 held = s2->f52;
        if (held != 0u) {
            if (!instant) {
                s2->f52 = held - 1u;
            } else {
                // 0x088C1F5C
                const Ptr<Object_088BC000_result> body = pointer_cast<Object_088BC000_result>(self->f4.f4);
                rate = body->f6C4 - float_of(0x3E8E38E4u);
                if (held < 0x1Eu) scale = hot::psp_mul(static_cast<float>(held), float_of(0x3D08AB7Cu));
                s2->f52 = held - 1u;
            }
        }
        const float answered = func_088BCB80(game, s5, 0u, rate);
        const float bounded = hot::psp_mul(scale, answered);
        if (bounded < s2->f28) s2->f28 = bounded;
    } else if (timer_state == 6u || s2->f6F != 0u) {
        func_088BD0C4(game, self, 0.0f);
    }

    // ---- 0x088C1FE4: only two kinds of caller continue, and only with the block free ----
    const u32 kind = func_088B1A0C(game, self->f0);
    if (!(kind - 2u < 2u)) {
        return 0u;  // 0x088C2274 with v0 = the `sltiu` answer
    }
    const Ptr<CarRecord> block = self->f4.f0;
    if (block->f270.f0 != 0u) {
        return block;
    }
    if (arg->f1C == 0u || arg->fC != 1u) {
        const u32 bits = s2->f2 & ~0x100u;  // 0x088C2224, `ins v0, zero, 8, 1`
        s2->f2 = bits;
        return bits;
    }

    // ---- 0x088C2028: bit 8 of the halfword at s2 + 2 tracks the stability test ----
    const u32 tag = s2->f2;
    const Ptr<Object_088BC000_result> body = pointer_cast<Object_088BC000_result>(self->f4.f4);
    bool flag = ((tag >> 8) & 1u) != 0u;  // 0x088C2040, `ext s0, v0, 8, 1` in the delay slot: always taken
    float f20b = body->f70[2u].f3C;
    const float other = body->f70[3u].f3C;
    if (!(f20b < other)) f20b = other;  // 0x088C2044
    local_4 = body->f704;
    local_0 = body->f6D8;
    const float measured = func_0893C60C(game, &local_4, &local_0);
    const float magnitude = std::fabs(measured);  // $f2

    const bool guard = (float_of(0xBECCCCCDu) <= f20b) || (magnitude <= float_of(0x3E32B8C2u));
    float f4 = s2->f28;  // $f4, the running value of the field (0x088C20A0 / 0x088C20F8 / 0x088C2114)
    if (!guard || flag) {
        // ---- 0x088C20A8: the damping ----
        const Ptr<Object_088BC000_result> rate_body = pointer_cast<Object_088BC000_result>(self->f4.f4);
        const float wheel_rate = rate_body->f520;
        const float push = hot::psp_mul(wheel_rate, rate_body->f6F8);  // $f1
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
                s2->f28 = f4;
            }
            // 0x088C2128: the average of the two sensor values, damped by the first threshold
            const Ptr<Object_088BC000_result> body2 = pointer_cast<Object_088BC000_result>(self->f4.f4);
            const float average =
                std::fabs(hot::psp_mul(body2->f70[2u].f24 + body2->f70[3u].f24, float_of(0x3F000000u)));
            if (float_of(0x3E32B8C2u) < average) {
                f4 = f4 - (average - float_of(0x3E32B8C2u)) / float_of(0x3DB2B8C2u);
                s2->f28 = f4;
            }
            const float gain = body2->f6F8;
            const float signed_push = hot::psp_mul(gain, body2->f520);
            flag = true;  // 0x088C219C, the delay slot of `bc1f`
            if (signed_push < 0.0f) {
                float speed = gain;
                if (speed < 0.0f) speed = -speed;
                const float excess = speed - float_of(0x3DB2B8C2u);
                flag = true;  // 0x088C21CC
                if (excess > 0.0f) {
                    f4 = f4 - excess / float_of(0x3E32B8C2u);
                    s2->f28 = f4;
                }
            }
        }
    }

    // ---- 0x088C21DC: clamp the value into [0, 1] (both stores are delay slots of likely branches, so each
    // one runs only with its branch: 0x088C21F8 when 1 < f4, 0x088C220C when f4 < 0) ----
    if (1.0f < f4) {
        f4 = 1.0f;  // 0x088C21F4, `mov.s $f4, $f0` with $f0 = the 1.0 loaded at 0x088C21DC
        s2->f28 = 1.0f;
    }
    if (f4 < 0.0f) s2->f28 = 0.0f;
    u32 bits = s2->f2;
    if (flag) bits |= 0x100u;  // 0x088C2218
    else bits &= ~0x100u;      // 0x088C2224
    s2->f2 = bits;
    return bits;
}

// Forwards with the third argument cut to a byte.
GT_FUNCTION(0x088C22C0u, func_088C22C0, Word, (Game &game, Ptr<Object_088BBA00_1> a0, Ptr<Object_088C12B0_1> a1, u32 a2, float f0, float f1)) {
    const u32 next_a2 = a2 & (0xFFu);
    return func_088C12B0(game, a0, a1, next_a2, f0, f1);
}

// func_08837498 with other constants:
GT_FUNCTION(0x088C2A94u, func_088C2A94, Void, (Game &game, Ptr<u32>, Ptr<Object_088BBA00_1> a1)) {
    func_088C2724(game, a1);
}

// The per-frame state machine of a track/camera object: self+4 holds two words and self+0x24 the state
// object (its +2 halfword is the flag word, +0xA5 the state). The state picks one of the ten handlers,
// which run the object's virtuals (slots 0x14 / 0x48 / 0x4C) and the 088BF978 callback; everything ends
// by clearing flag bits 4 and 6, storing the state back and returning the new flags.
GT_FUNCTION(0x088C2A9Cu, func_088C2A9C, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_088BB57C> state = self->f24;
    const Ptr<Object_088BC000_result> holder = pointer_cast<Object_088BC000_result>(self->f4.f4);
    const u32 entry_state = state->fA5;
    const auto finish = [&](u32 flags, u32 value) {
        flags &= 0xFFAFu;
        state->f2 = flags;
        state->fA5 = value;
    };
    u32 object;
    u32 new_state = entry_state;
    if (holder->fE == 0u) {
        const u32 initial = state->f2;
        if ((initial & 4u) == 0u) {
            finish(initial & ~8u, 0u);
            return;
        }
        object = self->f1C;
    } else {
        object = self->f1C;
    }
    // 08AC2DC4: object's virtual at +0x14 gives the height; the two 088DF13C lookups (word(a0+0xC) and
    // word(a0+0x10), since the original's s0 is a0 + 4) give the coordinates that the wrap test may
    // push by that height.
    const GuestResult level = call_virtual(game, object, 0x14u, {object});
    const float height = level.f0;
    const Ptr<Object_08865F04_2> first = self->f4.f8;
    const u32 second = self->f4.fC;
    const Ptr<float> first_point = func_088DF13C(game, first, second);
    float first_coord = *first_point;
    const Ptr<Object_088C2A9C_second_point> second_point = func_088DF13C(game, self->f4.f8, self->f4.fC);
    float second_coord = second_point->f4;
    const float half = height * 0.5f;
    if (first_coord < half) first_coord += height;
    if (second_coord < half) second_coord += height;
    const u32 flags = state->f2;
    // 08C2B24: with bit 0x40 set and bit 8 clear, bit 0x80 picks between state 6 (and 0x52 = 0x78, the
    // same code as case 6 below) and pre-setting 0x94 so case 7 closes with state 7.
    if ((flags & 0x40u) != 0u && (flags & 8u) == 0u) {
        if ((flags & 0x80u) != 0u) {
            state->f52 = 0x78u;
            finish(flags, 6u);
            return;
        }
        state->f94 = 1u;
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
            if (state->fA7 == 0u) {
                finish(flags, 1u);
                return;
            }
            state->f52 = 0x78u;
            finish(flags, 5u);
            return;
        }
        u32 value = 2u;
        // movz s0, v0, v1 sits in the jal's delay slot: it runs before the callee, with v0 = 4.
        if ((flags & 0x20u) == 0u) value = 4u;
        func_088BF978(game, 3u, 1u, self);
        finish(state->f2, value);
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
            finish(state->f2, 4u);
            return;
        }
        const GuestResult level_result =
            call_virtual(game, object, 0x4Cu, {object, static_cast<u32>(state->fA6)});
        const float adjusted = level_result.f0 - 25.0f;  // 0x41C8
        if (!(second_coord < adjusted) || !(adjusted <= first_coord)) {
            finish(state->f2, 2u);
            return;
        }
        const float limit = self->f4.f4->f6C4;
        if (float_of(0x41DE38E4u) <= limit) {
            finish(state->f2, 4u);
            return;
        }
        func_088BF978(game, 4u, 1u, self);
        finish(state->f2, 3u);
        return;
    }
    case 3u: {
        // C88: the height virtual at +0x4C (v0 = the slot, v1 = the table); a small result takes
        // 088BF978(3, 1, self).
        const GuestResult level_result =
            call_virtual(game, object, 0x4Cu, {object, static_cast<u32>(state->fA6)});
        const float value = level_result.f0;
        if (value <= second_coord || first_coord < value) {  // both branches reach 08C2CCC
            if (value + 0.5f <= first_coord) {
                func_088BF978(game, 3u, 1u, self);
                finish(state->f2, 4u);
                return;
            }
            finish(state->f2, 3u);
            return;
        }
        state->f94 = 1u;
        finish(state->f2, 9u);
        return;
    }
    case 4u:
        finish(flags, 4u);
        return;
    case 5u:
        if (state->fA7 != 0u) {
            finish(flags, 5u);
            return;
        }
        state->f52 = 0u;
        finish(flags, 1u);
        return;
    case 6u:
        if ((flags & 8u) == 0u) {
            finish(flags, 6u);
            return;
        }
        state->f94 = 1u;
        finish(flags, 8u);
        return;
    case 7u:
    case 8u: {
        // D28: clear bits 3 and 6 unless 0x94 is set.
        if (state->f94 != 0u) {
            finish(flags, new_state);
            return;
        }
        const u32 cleared = flags & ~8u & ~0x40u;
        state->f2 = cleared;
        finish(cleared, 1u);
        return;
    }
    case 9u: {
        // D50: clear bit 3, then the same 088BF978(3, 1, self) path as 08C2CCC.
        if (state->f94 != 0u) {
            finish(flags, 9u);
            return;
        }
        const u32 cleared = flags & ~8u;
        state->f2 = cleared;
        func_088BF978(game, 3u, 1u, self);
        finish(state->f2, 4u);
        return;
    }
    default:
        // States >= 10 (and anything the table does not name) close the frame as they are.
        finish(state->f2, new_state);
        return;
    }
}

GT_FUNCTION(0x088C2E18u, func_088C2E18, Void, (Game &game, Ptr<Object_088BBA00_1> a0)) {
    func_088C2A9C(game, a0);
}

// func_088C3088(this, other): unless the byte (other[2]->[3]) says kind 4 (v0 = other[2], v1 = 4): func_088C2E18(other); when other[9]->[2] > 0 also
// func_088C2E20(other); then func_088C22C8(other) when the byte other[9]->[0x94] is 0, else func_088C066C(other); the tail call func_088BCA94(other) ends it.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the byte being 4 (the `beq` lands on the epilogue with v0 = other[2], v1 = 4; its
// delay slot only restores ra).
GT_FUNCTION(0x088C3088u, func_088C3088, Word, (Game &game, Ptr<u32>, Ptr<Object_088BBA00_1> other)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088BC000_result> pointer = pointer_cast<Object_088BC000_result>(other->f4.f4);
        if (static_cast<s8>(u8(pointer->f3)) == 4) {
            return pointer;
        }
        func_088C2E18(game, other);
        if (static_cast<s32>(other->f24->f8) > 0) (void)func_088C2E20(game, other);
        if (other->f24->f94 == 0u) {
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
GT_FUNCTION(0x088C3118u, func_088C3118, Float, (Game &game, Ptr<u32>, Ptr<Object_088C3118_1> obj, Ptr<float> out)) {
    Ptr<Object_08865F04_2> answer = 0u;
    GT_FRAME(0x60u);
    const Ptr<Object_088BC9A8> params = address_of(obj->f4);
    const Ptr<Object_088C3118_path> path = obj->f24;
    const u32 list = obj->f1C;
    const Ptr<Object_088BB664_1> second = obj->f18;
    float f20 = 0.0f;
    float f21 = 0.0f;
    bool usable = path != 0u && list != 0u && second != 0u;
    Ptr<Object_088C3118_world> world = 0u;
    Ptr<Object_088BC31C_scale_object> block = 0u;
    if (usable) {
        world = pointer_cast<Object_088C3118_world>(obj->f4.f0);
        usable = world != 0u;
    }
    if (usable) {
        block = params->f4;
        usable = block != 0u;
    }
    if (usable) {
        answer = params->f8;
        usable = answer != 0u;
    }
    if (usable) {
        f21 = block->f6C4;
        u32 flag = path->fF;
        bool plain = flag != 0u;
        if (!plain) {
            flag = path->f6D;
            if (flag != 0u) {
                plain = true;
            } else {
                flag = path->fA5;
                plain = flag != 0u;
            }
        }
        if (plain) {
            f20 = world->f1360;
        } else {
            const u32 kind = path->f12;
            f20 = path->f18;
            const bool walk = ((kind - 3u) & 0xFFu) < 2u;
            GT_LOCAL(Object_088C50B8, scratch, 0u);
            if (walk) {
                func_088C50B8(game, &scratch, list, path->f10);
                u32 selector = path->f11;
                if ((scratch.f0 ^ selector) == 0u) selector = 0u;
                const u32 cursor = func_088C5324(game, &scratch.f0, selector);
                const Ptr<Object_088C3118_first> first = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                f20 = first->f4;
                f20 = f20 - params->f4->f10;
                const Ptr<Object_088C3118_again> again = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                float f12 = again->f8;
                f20 = hot::psp_mul(f20, f20);
                f12 = f12 - params->f4->f14;
                f12 = hot::psp_mul(f12, f12);
                float f23 = func_08B49D7C(game, f20 + f12);
                const float f26 = path->f1C;
                if (!(0.0f < f23)) {
                    f12 = f26;
                } else {
                    const float f27 = 0.0f;
                    float f24 = f26;
                    const float f25 = std::bit_cast<float>(0x4031C71Du);
                    for (;;) {
                        const Ptr<Object_088BD288> previous = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                        const float f22 = f24 + f25;
                        const Ptr<Object_088984E4> owner = obj->f0;
                        const Ptr<Object_088BB4B8_1> extra = obj->f14;
                        const u32 what = func_088B1A0C(game, owner);
                        const u32 t0 = what == 2u ? 1u : (what == 3u ? 2u : 0u);
                        f20 = func_088BD288(game, previous, params, second, extra, t0, f22, f24);
                        const u32 item = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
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
                f20 = path->f18;
                if (!(f20 < f12)) f20 = f12;
            } else if (f20 < path->f1C) {
                func_088C50B8(game, &scratch, list, path->f10);
                u32 s0 = scratch.f0;
                u32 selector = path->f11;
                if ((s0 ^ selector) == 0u) selector = 0u;
                const u32 cursor = func_088C5324(game, &scratch.f0, selector);
                const Ptr<Object_088C3118_first_v2> first = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), cursor);
                u32 previous_index = path->f11;
                float f23 = first->f14;
                previous_index -= 1u;
                const bool negative = signed_of(previous_index) < 0;
                s0 += previous_index;
                const u32 wrapped = func_088C52A0(game, &scratch.f0, negative ? s0 : previous_index);
                const Ptr<Object_088C3118_last> last = func_088C50C4(game, pointer_cast<Object_088C50C4>(&scratch), wrapped);
                const float f22 = last->f14;
                if (f23 < f22) {
                    const float answer_2 = call_virtual(game, list, 0x14u, {list}).f0;
                    f23 = f23 + answer_2;
                }
                bool adjust = !(f23 <= f22);
                if (adjust) {
                    const Ptr<float> entry = func_088DF13C(game, params->f8, params->fC);
                    if (*entry < f22) adjust = false;
                }
                if (adjust) {
                    const Ptr<float> entry = func_088DF13C(game, params->f8, params->fC);
                    const float span = f23 - f22;
                    const float one = 1.0f;
                    float ratio = *entry - f22;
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
                    const float f0 = path->f1C - path->f18;
                    f20 = f20 + hot::psp_mul(f2, f0);
                }
            }
        }
    } else {
        f21 = f20;
    }
    if (out != 0u) *out = f21 - f20;
    return f20;
}

// func_088C36E4(state): +0x24's byte +0x50 = how many cars precede this one in the chain (func_088B29FC from
// +0x10, next car's byte +0x51, up to func_088B16D4 steps); its counter +0xA2 counts up to 255 (reset while
// byte +0xA1 is -1).
GT_FUNCTION(0x088C36E4u, func_088C36E4, Void, (Game &game, Ptr<Object_088BBB98> self)) {
    const Ptr<Object_088984E4> race = self->f0;
    const Ptr<Object_088C38AC_2> car = self->f24;
    u32 key = self->f10;
    u32 ahead = 0u;
    {
        GT_FRAME(0x20u);
        const auto steps = static_cast<s32>(func_088B16D4(game, race));
        for (s32 i = 0; i < steps; ++i) {
            const Ptr<Object_088C36E4_found> found = func_088B29FC(game, race, key);
            if (found == 0u) continue;
            key = static_cast<u32>(static_cast<s32>(static_cast<s8>(found->f28->f51)));
            if (key == 0xFFFFFFFFu) break;
            ++ahead;
        }
    }
    car->f50 = static_cast<u8>(ahead);
    if (car->fA1 == -1) {
        car->fA2 = 0u;
    } else if (const u32 count = car->fA2; count != 255u) {
        car->fA2 = static_cast<u8>(count + 1u);
    }
}

// func_088C37C0(this): resets this->ptr24's tracking state (ids to 0xFF, distances to 1000.0f,
// counters cleared).
GT_FUNCTION(0x088C37C0u, func_088C37C0, Void, (Game &game, Ptr<Object_088C37C0> a0)) {
    const Ptr<Object_088C37C0_q> q = a0->f24;
    constexpr u32 kThousand = 0x447A0000u;  // 1000.0f
    q->fA1 = 0xFFu;
    q->f9C = kThousand;
    q->f44 = 0u;
    q->f48 = 0u;
    q->f4A = 0u;
    q->f4B = 0u;
    q->f50 = 0u;
    q->f51 = 0xFFu;
    q->f58 = kThousand;
    q->f5C = kThousand;
    q->f60 = kThousand;
    q->f98 = kThousand;
    q->fA0 = 0xFFu;
}

// func_088C3808(a, b) -> |(b.x - a.x) * a.dx + (b.y - a.y) * a.dy|: b's distance along a's direction
// (positions at +0x10/+0x14 and direction at +0x1C/+0x20 of each ptr8).
GT_FUNCTION(0x088C3808u, func_088C3808, Float, (Game &game, Ptr<Object_088BBB98> a0, Ptr<Object_088BBB98> a1)) {
    const Ptr<Object_088B476C_pointer> a = a0->f8;
    const Ptr<Object_088B476C_pointer> b = a1->f8;
    float dx = b->f10 - a->f10;
    float dy = b->f14 - a->f14;
    dy = dy * a->f20;
    dx = dx * a->f1C;
    float along = dx + dy;
    if (along < 0.0f) along = -along;
    return along;
}

// func_088C3858(this, other): keeps the nearest — when func_088C3808(this, other) is below
// this->ptr24's float at +0x98, stores it there and other's id byte (+0x10) at +0xA0.
GT_FUNCTION(0x088C3858u, func_088C3858, Void, (Game &game, Ptr<Object_088BBB98> a0, Ptr<Object_088BBB98> other)) {
    const Ptr<Object_088C38AC_2> best = a0->f24;
    GT_FRAME(0x10u);
    const float distance = func_088C3808(game, a0, other);
    if (distance < best->f98) {
        best->f98 = distance;
        best->fA0 = static_cast<u8>(other->f10);
    }
}

// Leaf over two car-like records p and q: projects q - p on p's axes, takes the clearances between the boxes and either keeps
// the smallest in out +0x58/+0x5C/+0x60 with a byte at +0x4A/+0x4B, or raises out+0x44 (tag at +0x51 unless -1);
// quiet & 0xFF suppresses some of the raises.
GT_FUNCTION(0x088C3D5Cu, func_088C3D5C, Void, (Game &game, Ptr<Object_088B7F74_1> p, Ptr<Object_088B7F74_1> q, u32 tag, u32 quiet, Ptr<Object_088C38AC_2> out)) {
    const bool silent = (quiet & 0xFFu) != 0u;
    const float dx = q->f28.f0 - p->f28.f0;
    const float dy = q->f28.f4 - p->f28.f4;
    const float dz = q->f28.f8 - p->f28.f8;
    const float ax = p->f28.fC.f0[0u].f0;
    const float ay = p->f28.fC.f0[0u].f4;
    const float az = p->f28.fC.f8;
    const float bx = p->f28.fC.fC;
    const float by = p->f28.fC.f10;
    const float bz = p->f28.fC.f14;
    const float along = dx * ax + dy * ay + dz * az;
    const float side = dx * bx + dy * by + dz * bz;
    float along_gap;
    if (0.0f < along) along_gap = along - (p->f28.fC.f18 + float_at(game, q + 0x58u));
    else along_gap = -along - (float_at(game, p + 0x58u) + q->f28.fC.f18);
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
    if (side_gap < out->f60) out->f60 = side_gap;
    const auto raise = [&](float limit) {
        if (!(out->f44 < limit)) return;
        if (tag != 0xFFFFFFFFu) out->f51 = tag;
        out->f44 = limit;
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
