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

} // namespace gt::game
