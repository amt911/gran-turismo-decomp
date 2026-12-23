// New batch main 1075: one large vehicle-state update (0x088C12B0, 4112 bytes), handwritten structured C from
// tools.disasm. Draft only: the differential gate runs later.
//
// 0x088C12B0(a0 = vehicle/controller, a1 = input block, a2 & 0xFF = mode, f12 = a per-frame factor (f23),
// f13 = a blend factor (f22)). s3 = a0, s4 = a1, s5 = a0 + 4, fp = a2 & 0xFF, s2 = word(a0 + 0x24) (the per-state
// block), s6 = word(a0 + 0x18) (the configuration block). word(a1 + 0xC) == 1 selects the long body and -1 the short
// one; inside the long body the byte at s2 + 0x10 (4 / 3 / else) picks a sub-path, the byte at s2 + 0xF picks the
// follow-up, the byte at s2 + 0x6E is checked against 0x3C, and the five-way jump table at 0x08C89DFC (index s7, the
// byte at s2 + 0x12 re-assigns it) finishes with s2 + 0x28 *= f23. The tail clamps s2 + 0x28 and reports bit 8 of the
// halfword at s2 + 2 in v0.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1075 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr float f32(u32 bits) { return std::bit_cast<float>(bits); }

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A callee with float arguments ($f12, $f13) and a float result ($f0).
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 load16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x088C12B0.
void func_088C12B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 mode = ctx.gpr[6] & 0xFFu;
    const float entry_factor = ctx.fpr[12];  // $f23
    const float blend = ctx.fpr[13];         // $f22
    GuestFrame frame(ctx, 0x70u);

    const u32 s5 = self + 4u;
    const u32 s2 = word(rt, self + 0x24u);
    const u32 s6 = word(rt, self + 0x18u);

    float f20 = 0.0f;
    float f21 = 0.0f;
    u32 a1 = 0u;
    u32 s7 = 0u;
    u32 counter = 0u;

    if (word(rt, arg + 0x0Cu) == 1u) {
        // ---- the long body, 0x088C1328 .. 0x088C1E18 ----
        if (word(rt, arg + 0x10u) == 1u) put_float(rt, s2 + 0x2Cu, f32(0x3DB851ECu));  // 0x088C1334
        const u32 state = load8(rt, s2 + 0x10u);
        put8(rt, s2 + 0x14u, 0u);  // 0x088C1350, the delay slot of the state check: runs for every state

        // The byte at s2 + 0xF selects the follow-up block: path A (the "else" below) reaches the dispatch through
        // 0x088C1458, which pre-selects s2's own factors for a +0xF byte of 2; paths B (states 3 and 4) enter at
        // 0x088C1648 and keep f20 as their block left it.
        bool from_1458 = false;

        if (state == 4u) {
            // 0x088C1354: f20 = f21 = 6.944…, the +0xF byte, s7 = 3, and s2 + 0x14 = 1.
            f20 = f32(0x40DE38E4u);
            f21 = f20;
            a1 = load8(rt, s2 + 0x0Fu);
            s7 = 3u;
            put8(rt, s2 + 0x14u, 1u);
        } else if (state == 3u) {
            // ---- 0x088C14D8 .. 0x088C1644 ----
            const u32 object = word(rt, self + 0x1Cu);
            f20 = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
            const u32 entry = call(rt, ctx, 0x088DF13Cu, {word(rt, self + 0x0Cu), word(rt, self + 0x10u)});
            f21 = float_at(rt, entry);
            if (f21 < psp_mul(f20, f32(0x3F000000u))) f21 = f21 + f20;
            const u32 answered =
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object, frame.at(8u)}, {}).v0;
            if (answered == 0u) {
                put(rt, frame.at(8u), 0u);  // 0x088C1534, the delay slot of the `beql` at 0x088C1530
                put(rt, frame.at(0x10u), 0u);
                put(rt, frame.at(0x0Cu), 0u);
            } else {
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x34u), {object, frame.at(0x0Cu)}, {});
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x38u), {object, frame.at(0x10u)}, {});
            }
            const float limit = float_at(rt, frame.at(0x0Cu));
            if (f21 < limit) {
                // 0x088C1580
                f20 = float_at(rt, s2 + 0x18u);
                s7 = load8(rt, s2 + 0x12u);
                f21 = float_at(rt, s2 + 0x1Cu);
                a1 = load8(rt, s2 + 0x0Fu);
            } else {
                const float blended = psp_mul(float_at(rt, frame.at(0x10u)), f32(0x3F19999Au)) +
                                      psp_mul(limit, f32(0x3ECCCCCDu));
                if (f21 < blended) {
                    // 0x088C15BC
                    f20 = float_at(rt, s2 + 0x18u);
                    s7 = load8(rt, s2 + 0x12u);
                    f21 = float_at(rt, s2 + 0x1Cu);
                    a1 = load8(rt, s2 + 0x0Fu);
                } else if (!(f21 < float_at(rt, frame.at(8u)))) {
                    // 0x088C163C
                    f20 = float_at(rt, s2 + 0x18u);
                    f21 = float_at(rt, s2 + 0x1Cu);
                    s7 = load8(rt, s2 + 0x12u);
                    a1 = load8(rt, s2 + 0x0Fu);
                } else {
                    // 0x088C15E0..0x088C1644: s2 + 0x14 = 1, then s7 = 1 unless s2's own factor is smaller.
                    const float global = float_at(rt, 0x08CE304Cu);
                    const float rate = float_at(rt, s6 + 0x38u);
                    f20 = rate + global;
                    put8(rt, s2 + 0x14u, 1u);
                    s7 = 1u;
                    if (float_at(rt, s2 + 0x18u) < f20) {
                        f20 = float_at(rt, s2 + 0x18u);
                        s7 = load8(rt, s2 + 0x12u);
                        put8(rt, s2 + 0x14u, 0u);
                    }
                    f21 = float_at(rt, s2 + 0x1Cu);
                    const float sum = global + rate;
                    if (f21 >= sum) f21 = sum;
                    a1 = load8(rt, s2 + 0x0Fu);
                }
            }
        } else {
            // ---- 0x088C1380: neither state 3 nor 4 ----
            from_1458 = true;
            const s32 at_51 = signed_byte(rt, s2 + 0x51u);
            f20 = float_at(rt, s2 + 0x18u);
            f21 = float_at(rt, s2 + 0x1Cu);
            s7 = load8(rt, s2 + 0x12u);
            if (at_51 != -1 && signed_half(rt, s2 + 0x0Cu) < 0x78 && mode == 0u) {
                // 0x088C13AC: a1 still holds the signed byte at s2 + 0x51 — both `lbu a1, 0xF(s2)` delay slots
                // (0x088C13A0, 0x088C13A8) belong to likely branches that leave for 0x088C1458.
                const u32 engine = call(rt, ctx, 0x088B29FCu, {word(rt, self), static_cast<u32>(at_51)});
                float speed = 0.0f;
                if (engine != 0u) speed = float_at(rt, word(rt, engine + 0x0Cu) + 0x6C4u);
                float limit;
                if (signed_byte(rt, s2 + 0x96u) == 0) {
                    limit = (f32(0x3F000000u) < float_at(rt, arg + 0x14u)) ? speed - f32(0x4031C71Du)
                                                                         : speed - f32(0x3FB1C71Du);
                } else {
                    limit = speed - f32(0x40B1C71Du);
                }
                if (limit < f32(0x41055556u)) limit = f32(0x41055556u);
                s7 = 4u;
                if (limit < f21) f21 = limit;
            }
            a1 = load8(rt, s2 + 0x0Fu);
        }

        // ---- 0x088C1648 / 0x088C1458: the byte at s2 + 0xF picks the follow-up ----
        bool direct = false;
        if ((a1 & 0xFFu) == 2u) {
            if (from_1458) {
                // 0x088C1468: the only path that replaces f20 here.
                f20 = (std::fabs(float_at(rt, arg + 8u)) < f32(0x3FB2B8C2u)) ? f32(0x415E38E4u)
                                                                             : f32(0x40B1C71Du);
            }
            direct = true;
        } else if (load8(rt, s2 + 0x6Eu) >= 0x3Cu) {
            // 0x088C14A8: the same clamp, then the same call as the +0xF == 2 path.
            if (f32(0x41B1C71Du) < f20) f20 = f32(0x41B1C71Du);
            direct = true;
        }

        if (direct) {
            // 0x088C1670: skip the counter clamp entirely (0x088C1684 jumps to 0x088C1BF0).
            call_float(rt, ctx, 0x088BE83Cu, {self, arg}, {f20, f32(0xBF000000u)});
            put16(rt, s2 + 0x16u, 0u);
        } else {
            // ---- 0x088C2230: the jump table at 0x08C89DFC, case = s7, s7 >= 5 falls through the switch ----
            switch (s7) {
            case 0u: {
                // 0x088C1B78
                put_float(rt, s2 + 0x28u, 1.0f);
                put16(rt, s2 + 0x16u, 0u);
                const u32 scratch = frame.at(0x14u);
                call(rt, ctx, 0x088C50B8u, {scratch, word(rt, self + 0x1Cu), load8(rt, s2 + 0x10u)});
                const u32 base = word(rt, scratch);
                const u32 index = load8(rt, s2 + 0x11u);
                // 0x088C1BB4, the `movn a1, v0, v1` in the call's delay slot.
                const u32 slot = (index != 0u) ? (index - 1u) : (base - 1u);
                const u32 found = call(rt, ctx, 0x088C50C4u, {scratch, slot});
                if (load8(rt, found) == 0u) {
                    // 0x088C1BC8: the sign of the next byte picks whether the byte at s2 + 0x95 is replaced.
                    const s32 following = signed_byte(rt, found + 1u);
                    if (following > 0) put8(rt, s2 + 0x95u, static_cast<u32>(following));
                }
                counter = load16(rt, s2 + 0x16u);
                break;
            }
            case 1u:
            case 2u: {
                // ---- 0x088C16DC .. 0x088C1B74 ----
                const float magnitude = std::fabs(float_at(rt, arg + 8u));
                const float range = float_at(rt, s6 + 0x50u);
                bool proceed = false;
                float proximity = 0.0f;  // $f27
                if (magnitude < range) {
                    proximity = (range - magnitude) / range;
                    proceed = !(proximity <= 0.0f) && load8(rt, s2 + 0x11u) != 0u && !(f21 <= f20) &&
                              word(rt, arg + 0x18u) == 0u;
                }
                if (!proceed) {
                    f21 = f20;  // 0x088C1704 and friends: the delay slot of every early exit
                } else {
                    // 0x088C1748: the two neighbouring entries of the table at word(a0 + 0x1C)
                    const u32 scratch = frame.at(0x14u);
                    call(rt, ctx, 0x088C50B8u, {scratch, word(rt, self + 0x1Cu), load8(rt, s2 + 0x10u)});
                    const u32 base = word(rt, scratch);
                    const u32 index = load8(rt, s2 + 0x11u);
                    const u32 picked = ((base ^ index) == 0u) ? 0u : index;  // 0x088C1770, `movz a1, zero, v0`
                    const u32 first = call(rt, ctx, 0x088C5324u, {scratch, picked});
                    const u32 first_slot = call(rt, ctx, 0x088C50C4u, {scratch, first});
                    float lower = float_at(rt, first_slot + 0x14u);  // $f26
                    const u32 back = load8(rt, s2 + 0x11u) - 1u;
                    // 0x088C179C, the `movn a1, s0, v0` in the call's delay slot.
                    const u32 wrapped = (static_cast<s32>(back) < 0) ? (back + base) : back;
                    const u32 second = call(rt, ctx, 0x088C52A0u, {scratch, wrapped});
                    const u32 second_slot = call(rt, ctx, 0x088C50C4u, {scratch, second});
                    const float upper = float_at(rt, second_slot + 0x14u);  // $f24
                    if (lower < upper) {
                        const u32 object = word(rt, self + 0x1Cu);
                        lower = lower + call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object}, {}).f0;
                    }
                    bool boost = false;
                    if (!(lower <= upper)) {
                        const u32 at = call(rt, ctx, 0x088DF13Cu, {word(rt, self + 0x0Cu), word(rt, self + 0x10u)});
                        boost = !(float_at(rt, at) < upper);
                    }
                    if (!boost) {
                        f21 = f20;
                    } else {
                        const u32 at = call(rt, ctx, 0x088DF13Cu, {word(rt, self + 0x0Cu), word(rt, self + 0x10u)});
                        const float position = (float_at(rt, at) - upper) / (lower - upper);  // $f0
                        float weight;  // $f1
                        if (f32(0x3F800000u) < position) {
                            weight = f32(0x3E99999Au) / f32(0x3E99999Au);  // 0x088C1868: `div.s $f1, $f3, $f0`, 0.3 / 0.3
                        } else if (position < f32(0x3F333333u)) {
                            weight = 0.0f;
                        } else {
                            weight = (position - f32(0x3F333333u)) / f32(0x3E99999Au);
                        }
                        f21 = f20 + psp_mul(psp_mul(weight, proximity), f21 - f20);
                    }
                }

                // ---- 0x088C1888: the speed blend ----
                const u32 entry = call(rt, ctx, 0x088DF13Cu, {word(rt, self + 0x0Cu), word(rt, self + 0x10u)});
                const u32 extra = word(rt, arg + 0x18u);
                if (word(rt, entry + 0x54u) != 0u) {
                    // 0x088C1910 -> 0x088C1918
                    if (extra != 0u) f21 = psp_mul(f21, f32(0x3F733333u));
                } else if (static_cast<s32>(load16(rt, s2 + 0x16u)) < static_cast<s32>(word(rt, s6 + 0x3Cu)) ||
                           extra != 0u) {  // 0x088C18B4: a set +0x18 word takes the scaling, never the addition
                    if (extra != 0u) f21 = psp_mul(f21, f32(0x3F733333u));
                } else {
                    // 0x088C18BC
                    f21 = f21 + float_at(rt, s6 + 0x30u);
                    if (load8(rt, s6 + 0x4Cu) != 0u) {
                        const float travel = std::fabs(float_at(rt, arg + 8u));
                        const float limit = float_at(rt, s6 + 0x50u);
                        if (travel < limit) {
                            f21 = f21 + psp_mul(float_at(rt, s6 + 0x54u), limit - travel) / limit;
                        }
                    }
                }
                const float gain = f21 - f20;  // $f25

                if (!(gain <= 0.0f) && load8(rt, s6 + 0x97u) != 0u) {
                    // ---- 0x088C194C: the wheel-slip correction ----
                    const u32 engine = call(rt, ctx, 0x088B29FCu, {word(rt, self), word(rt, self + 0x10u)});
                    const u32 lane = ((load8(rt, engine + 0x3FCu) ^ 1u) != 0u ? 1u : 0u) << 1;
                    const u32 table = word(rt, self + 8u);
                    const u32 wheel0 = table + lane * 280u + 0x70u;
                    const u32 wheel1 = table + (lane + 1u) * 280u + 0x70u;
                    const float product0 = psp_mul(float_at(rt, wheel0 + 0x58u), float_at(rt, wheel0 + 0x68u));
                    const float product1 = psp_mul(float_at(rt, wheel1 + 0x58u), float_at(rt, wheel1 + 0x68u));
                    const float spin0 = std::fabs(float_at(rt, table + lane * 280u + 0xE4u));
                    const float spin1 = std::fabs(float_at(rt, table + (lane + 1u) * 280u + 0xE4u));
                    float slip0 = 0.0f;
                    float slip1 = 0.0f;
                    if (0.0f < product0) slip0 = spin0 / product0;
                    if (0.0f < product1) slip1 = spin1 / product1;
                    const u32 body = word(rt, self + 0x14u);
                    const float slip = psp_mul(slip0 + slip1, f32(0xBF000000u)) + 1.0f;  // $f24
                    if (slip < float_at(rt, body + 0x258u)) {
                        const u32 steps = load8(rt, s6 + 0x97u) - 1u;
                        const float curve = call_float(rt, ctx, 0x089468C0u, {body + 0x240u},
                                                       {static_cast<float>(steps) / 100.0f});
                        const float current = float_at(rt, body + 0x258u);
                        float value = curve + psp_mul(slip / current, psp_mul(curve - 1.0f, f32(0xC0000000u)));
                        value = psp_mul(curve, value);
                        f21 = f20 + psp_mul(gain, value);
                    }
                }
                // 0x088C1A84: f12 = f21 on every path here.
                call_float(rt, ctx, 0x088BE83Cu, {self, arg}, {f21, f32(0xBF000000u)});

                if (load8(rt, s2 + 0x96u) != 0u) {
                    counter = load16(rt, s2 + 0x16u) + 1u;
                } else {
                    // 0x088C1AA4: four wheel entries, s2 + 0x96 from their average against the table's value.
                    float total = 0.0f;
                    u32 index = 0u;
                    u32 offset = 0x70u;
                    do {
                        const u32 node = word(rt, self + 8u) + offset;
                        const u32 value =
                            call(rt, ctx, 0x0894268Cu, {word(rt, self + 4u), index, load8(rt, node + 0xE9u)});
                        index += 1u;
                        offset += 0x118u;
                        total = total + float_at(rt, value);
                    } while (index != 4u);
                    const u32 table = word(rt, self + 8u);
                    float ratio = float_at(rt, table + 0x720u) / psp_mul(total, f32(0x3E800000u));  // 0.25
                    if (ratio < 0.0f) ratio = -ratio;
                    if (f32(0x3F666666u) < ratio) put8(rt, s2 + 0x96u, 5u);
                    else if (f32(0x3F000000u) < ratio) put8(rt, s2 + 0x96u, (s7 == 1u) ? 4u : 3u);
                    counter = load16(rt, s2 + 0x16u) + 1u;
                }
                put16(rt, s2 + 0x16u, counter);
                break;
            }
            case 3u: {
                // 0x088C168C
                call_float(rt, ctx, 0x088BE83Cu, {self, arg}, {f21, f32(0xC0000000u)});
                put16(rt, s2 + 0x16u, 0u);
                counter = 0u;  // 0x088C16A4, the `v1 = 0` before the jump
                break;
            }
            case 4u: {
                // 0x088C16B0
                call_float(rt, ctx, 0x088BE83Cu, {self, arg}, {f21, f32(0xBF800000u)});
                counter = load16(rt, s2 + 0x16u) + 1u;
                put16(rt, s2 + 0x16u, counter);
                break;
            }
            default:
                // 0x088C2230: s7 >= 5 skips the jump table and only keeps the counter.
                counter = load16(rt, s2 + 0x16u);
                break;
            }
            // ---- 0x088C1BD8: the counter clamp ----
            if ((counter & 0xFFFFu) >= 0x1771u) put16(rt, s2 + 0x16u, 0x1770u);
        }

        // ---- 0x088C1BF0 ----
        put_float(rt, s2 + 0x28u, psp_mul(float_at(rt, s2 + 0x28u), entry_factor));

        // ---- 0x088C1BFC ----
        if (load8(rt, s6 + 0x97u) != 0u) {
            const u32 steps = load8(rt, s6 + 0x97u) - 1u;
            put_float(rt, s2 + 0xA8u,
                      call_float(rt, ctx, 0x089468C0u, {word(rt, self + 0x14u) + 0x24Cu},
                                 {static_cast<float>(steps) / 100.0f}));
        }
        // ---- 0x088C1C34: five gates, then the "extend" block ----
        bool extend = false;
        if (load8(rt, s2 + 0x0Fu) == 0u && load8(rt, s2 + 0x6Du) == 0u &&
            float_at(rt, s2 + 0x20u) == 0.0f && load8(rt, s2 + 0x96u) != 0u &&
            ((load8(rt, s2 + 0x10u) - 3u) & 0xFFu) >= 2u) {
            extend = true;
        }
        if (extend) {
            // 0x088C1C70
            const u32 result = call(rt, ctx, 0x088C4A08u, {self});
            // 0x088C1C88 uses the unsigned conversion (`bgez` + the srl trick), so the value is (float)(u32)result.
            float limit = f32(0x41200000u);  // 10.0
            if (result != 0u) {
                limit = psp_mul(psp_mul(static_cast<float>(result), f32(0x3C23D70Au)), f32(0x41200000u)) +
                        f32(0x41200000u);
            }
            const u32 at_12 = load8(rt, s2 + 0x12u);
            if (at_12 == 2u) {
                // 0x088C1CDC
                const float held = float_at(rt, s2 + 0x5Cu);
                if (!(f32(0x40A00000u) <= held)) {
                    const s32 bound = gt::trunc_word(limit + psp_mul(held, f32(0x41F00000u)));
                    if (!(static_cast<s32>(load8(rt, s2 + 0x4Bu)) < bound)) {
                        const u32 at_10 = load8(rt, s2 + 0x10u);
                        if (at_10 == 1u) call(rt, ctx, 0x088BF978u, {6u, 0u, self});
                        else if (at_10 == 6u) call(rt, ctx, 0x088BF978u, {2u, 0u, self});  // 0x088C1D38: a0 = 2
                    }
                }
            } else if (at_12 == 1u) {
                // 0x088C1D44
                const float held = float_at(rt, s2 + 0x58u);
                if (held < f32(0x40A00000u)) {
                    const s32 bound = gt::trunc_word(limit + psp_mul(held, f32(0x41F00000u)));
                    if (!(static_cast<s32>(load8(rt, s2 + 0x4Au)) < bound)) {
                        const u32 at_10 = load8(rt, s2 + 0x10u);
                        if (at_10 == 2u) call(rt, ctx, 0x088BF978u, {6u, 0u, self});
                        else if (at_10 == 6u) call(rt, ctx, 0x088BF978u, {1u, 0u, self});
                    }
                }
            }
        }

        // ---- 0x088C1DBC ----
        {
            const s32 divided = static_cast<s32>(word(rt, s2 + 8u)) / 3;  // 0x088C1DC4: the 0x55555556 multiply
            const u32 result = call(rt, ctx, 0x088DA1C8u, {word(rt, self + 0x0Cu), word(rt, self + 0x10u)});
            const u32 threshold = (result + 1u) * 100u + 0x1388u;
            if (static_cast<s32>(threshold) < divided) call(rt, ctx, 0x088BFA4Cu, {self, mode});
        }
    } else {
        // ---- 0x088C1E1C .. 0x088C1E58: the short path (word(a1 + 0xC) == -1 fills s2 + 0x3A) ----
        if (word(rt, arg + 0x0Cu) == 0xFFFFFFFFu) {
            put8(rt, s2 + 0x3Au, 1u);
            put_float(rt, s2 + 0x28u, 1.0f);
        } else {
            put(rt, s2 + 0x28u, 0u);
        }
        if (word(rt, arg + 0x10u) == 0u) put(rt, s2 + 0x2Cu, 0u);
        else put_float(rt, s2 + 0x2Cu, 1.0f);
        put16(rt, s2 + 0x16u, 0u);
    }

    // ---- 0x088C1E5C: blend the two factors, then the rate damping ----
    if (!(blend <= 0.0f)) {  // 0x088C1E60: `c.le.s $f22, $f1` then `bc1tl`, so only f22 <= 0 leaves here
        if (load8(rt, word(rt, self + 8u) + 0x5F8u) >= 2u) {
            const float t = blend - 1.0f;  // $f13
            float keep = 1.0f - psp_mul(t, float_at(rt, s6 + 0x18u));
            if (keep < 0.0f) keep = 0.0f;
            put_float(rt, s2 + 0x28u, psp_mul(keep, float_at(rt, s2 + 0x28u)));
            const float rise = psp_mul(t, float_at(rt, s6 + 0x1Cu)) + float_at(rt, s2 + 0x2Cu);
            put_float(rt, s2 + 0x2Cu, rise);
            if (1.0f < rise) put_float(rt, s2 + 0x2Cu, 1.0f);
        }
    }

    // ---- 0x088C1EE0: the timer / recovery states ----
    const u32 timer_state = load8(rt, s2 + 0xA5u);
    if (timer_state == 5u) {
        const u32 value = load8(rt, s2 + 0xA7u);
        const bool instant = (value ^ 0xFFu) < 1u;
        float rate = f32(0x41B1C71Du);  // 22.22
        if (!instant) rate = psp_mul(static_cast<float>(value), f32(0x3E8E38E4u));
        float scale = 1.0f;  // $f20
        const u32 held = load8(rt, s2 + 0x52u);
        if (held != 0u) {
            if (!instant) {
                put8(rt, s2 + 0x52u, held - 1u);
            } else {
                // 0x088C1F5C
                const u32 body = word(rt, self + 8u);
                rate = float_at(rt, body + 0x6C4u) - f32(0x3E8E38E4u);
                if (held < 0x1Eu) scale = psp_mul(static_cast<float>(held), f32(0x3D08AB7Cu));
                put8(rt, s2 + 0x52u, held - 1u);
            }
        }
        const float answered = call_float(rt, ctx, 0x088BCB80u, {s5, 0u}, {rate});
        const float bounded = psp_mul(scale, answered);
        if (bounded < float_at(rt, s2 + 0x28u)) put_float(rt, s2 + 0x28u, bounded);
    } else if (timer_state == 6u || load8(rt, s2 + 0x6Fu) != 0u) {
        call_float(rt, ctx, 0x088BD0C4u, {self}, {0.0f});
    }

    // ---- 0x088C1FE4: only two kinds of caller continue, and only with the block free ----
    const u32 kind = call(rt, ctx, 0x088B1A0Cu, {word(rt, self)});
    if (!(kind - 2u < 2u)) {
        ctx.gpr[2] = 0u;  // 0x088C2274 with v0 = the `sltiu` answer
        return;
    }
    const u32 block = word(rt, self + 4u);
    if (load8(rt, block + 0x270u) != 0u) {
        ctx.gpr[2] = block;
        return;
    }
    if (word(rt, arg + 0x1Cu) == 0u || word(rt, arg + 0x0Cu) != 1u) {
        const u32 bits = load16(rt, s2 + 2u) & ~0x100u;  // 0x088C2224, `ins v0, zero, 8, 1`
        put16(rt, s2 + 2u, bits);
        ctx.gpr[2] = bits;
        return;
    }

    // ---- 0x088C2028: bit 8 of the halfword at s2 + 2 tracks the stability test ----
    const u32 tag = load16(rt, s2 + 2u);
    const u32 body = word(rt, self + 8u);
    bool flag = ((tag >> 8) & 1u) != 0u;  // 0x088C2040, `ext s0, v0, 8, 1` in the delay slot: always taken
    float f20b = float_at(rt, body + 0x2DCu);
    const float other = float_at(rt, body + 0x3F4u);
    if (!(f20b < other)) f20b = other;  // 0x088C2044
    put_float(rt, frame.at(4u), float_at(rt, body + 0x704u));
    put_float(rt, frame.at(0u), float_at(rt, body + 0x6D8u));
    const float measured = call_float(rt, ctx, 0x0893C60Cu, {frame.at(4u), frame.at(0u)}, {});
    const float magnitude = std::fabs(measured);  // $f2

    const bool guard = (f32(0xBECCCCCDu) <= f20b) || (magnitude <= f32(0x3E32B8C2u));
    float f4 = float_at(rt, s2 + 0x28u);  // $f4, the running value of the field (0x088C20A0 / 0x088C20F8 / 0x088C2114)
    if (!guard || flag) {
        // ---- 0x088C20A8: the damping ----
        const u32 rate_body = word(rt, self + 8u);
        const float wheel_rate = float_at(rt, rate_body + 0x520u);
        const float push = psp_mul(wheel_rate, float_at(rt, rate_body + 0x6F8u));  // $f1
        bool damp = false;
        if (f20b < f32(0xBD4CCCCDu)) damp = true;
        else if (f32(0x3E860A92u) <= magnitude) damp = true;
        else {
            // 0x088C20EC: the branch's delay slot (`addu s0, zero, zero`) belongs to the branch, so a `push` that
            // is not negative leaves the flag at 0 all the way to 0x088C2210.
            damp = push < 0.0f;
            if (!damp) flag = false;
        }
        if (damp) {
            if (f20b < f32(0xBECCCCCDu)) {
                f4 = f4 - (f32(0xBECCCCCDu) - f20b);
                put_float(rt, s2 + 0x28u, f4);
            }
            // 0x088C2128: the average of the two sensor values, damped by the first threshold
            const u32 body2 = word(rt, self + 8u);
            const float average =
                std::fabs(psp_mul(float_at(rt, body2 + 0x2C4u) + float_at(rt, body2 + 0x3DCu), f32(0x3F000000u)));
            if (f32(0x3E32B8C2u) < average) {
                f4 = f4 - (average - f32(0x3E32B8C2u)) / f32(0x3DB2B8C2u);
                put_float(rt, s2 + 0x28u, f4);
            }
            const float gain = float_at(rt, body2 + 0x6F8u);
            const float signed_push = psp_mul(gain, float_at(rt, body2 + 0x520u));
            flag = true;  // 0x088C219C, the delay slot of `bc1f`
            if (signed_push < 0.0f) {
                float speed = gain;
                if (speed < 0.0f) speed = -speed;
                const float excess = speed - f32(0x3DB2B8C2u);
                flag = true;  // 0x088C21CC
                if (excess > 0.0f) {
                    f4 = f4 - excess / f32(0x3E32B8C2u);
                    put_float(rt, s2 + 0x28u, f4);
                }
            }
        }
    }

    // ---- 0x088C21DC: clamp the value into [0, 1] (both stores are delay slots of likely branches, so each
    // one runs only with its branch: 0x088C21F8 when 1 < f4, 0x088C220C when f4 < 0) ----
    if (1.0f < f4) {
        f4 = 1.0f;  // 0x088C21F4, `mov.s $f4, $f0` with $f0 = the 1.0 loaded at 0x088C21DC
        put_float(rt, s2 + 0x28u, 1.0f);
    }
    if (f4 < 0.0f) put_float(rt, s2 + 0x28u, 0.0f);
    u32 bits = load16(rt, s2 + 2u);
    if (flag) bits |= 0x100u;  // 0x088C2218
    else bits &= ~0x100u;      // 0x088C2224
    put16(rt, s2 + 2u, bits);
    ctx.gpr[2] = bits;
}

} // namespace
} // namespace new_batch_main_1075
} // namespace gt::game

#define MAIN1075(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1075::name, gt::ReturnKind::kind)
MAIN1075(0x088C12B0u, func_088C12B0, Word);
