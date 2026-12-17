// big functions batch 7: 0x08914268 (5284 bytes, 1321 instructions), the batch's only function, written by hand
// from `tools.disasm` as structured C. Shapes, since nothing here has a name with evidence:
//  - a0 (`self`) is the updated object. Bytes steer it: +0x28 "already initialised", +0x2A "update requested",
//    +0x2C..+0x2F mode selectors (a signed `kind` at +0x2D, a switch key at +0x2F) and +0x30 a child count. Floats live
//    at +0x114..+0x1B0, child objects at +0xD4, +0xDC..+0x10C and +0x1B0, three groups of four 0x40-byte slots run from
//    +0x800, and +0x120/+0x138/+0x150/+0x168/+0x180/+0x7E4/+0x7F0 hold floats the children are driven with.
//  - a1 (`helper`) is configured by the 0x08AB89xx calls (two rectangles and a centre through the stack) and read by the
//    0x08911Fxx calls.
//  - a2 (`owner`) is queried through its vtable (slots 0x10, 0x14, 0x18, 0x38, 0x40, 0x44, 0x7C, 0x8C, 0xA8, 0xAC,
//    0xB0, 0x110); the children at +0xD4..+0x10C and the ones the entries hold answer slots 0x28, 0x30, 0x34, 0x44,
//    0x48, 0x4C, 0x50 and 0x54.
//  Every exit ends with 0x08B3457C(self) and v0 is its result. Two loops read a table of 0x798-byte entries whose slot
//  index comes from a bit mask byte at +0x281. No name has evidence, so the function keeps its address.
// Verified by the hand-built recipes of config/synth_corpus/08914268.txt (the generated inputs never form a valid helper/owner pair).
// Fixed against the asm while shaping: the second body's three entries walk the stack array sp+0x48/+0x50/+0x58 (and the alphas at +0x4C/+0x54/+0x5C)
// through the pointer kept at sp+0xF0, which the draft read at index 0 every time.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08914268 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0, v1 and f0 keep the callee's values afterwards.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, target, arguments, floats).f0;
}

// `lw v1, (object); lw v0, slot(v1); jalr v0`: at the jalr v1 holds the table and v0 the target.
GuestResult on_table_in_v1(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                           std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same call issued the other way round: `lw v0, (object); lw v1, slot(v0); jalr v1`.
GuestResult on_table_in_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                           std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The `c.lt` / `bc1tl` pair that keeps a value between 0.05 and 4: below the floor it is the floor, and anything that is
// not below 4 (a NaN included, `c.lt` being false) becomes 4.
float clamp_0_05_4(float value) {
    if (value < 0.05f) return 0.05f;
    if (value < 4.0f) return value;
    return 4.0f;
}

// The FPU's neg.s flips the sign bit even of a NaN, and add.s/div.s keep the host's operand order for NaNs; kept out of
// line so the compiler cannot fold `a + -b` into `a - b` (that changes a NaN's sign).
[[gnu::noinline]] float neg_s(float value) {
    return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value) ^ 0x80000000u);
}
[[gnu::noinline]] float add_s(float a, float b) { return a + b; }
[[gnu::noinline]] float div_s(float a, float b) { return a / b; }

// A child the body turns off: `f12 = 0; lw v0, (child); lw v1, 0x48(v0); jalr v1` then slot 0x54.
void quench(Runtime &rt, AllegrexContext &ctx, u32 child) {
    if (child == 0u) return;
    on_table_in_v1(rt, ctx, child, 0x48u, {child}, {0.0f});
    on_table_in_v1(rt, ctx, child, 0x54u, {child});
}

// a1 and a2 are spilled at sp+0x10C / sp+0x110 and re-read from there at every use (a callee can change the slots).
u32 spilled_helper(Runtime &rt, GuestFrame &frame) { return word(rt, frame.at(0x10Cu)); }
u32 spilled_owner(Runtime &rt, GuestFrame &frame) { return word(rt, frame.at(0x110u)); }

// The callee-saved registers the prologue stores at sp+0x130.. and the epilogue (0x089156D0) reloads, ra and $f20-$f23.
struct FrameSaves {
    FrameSaves(Runtime &runtime, AllegrexContext &context, GuestFrame &stack_frame)
        : rt(runtime), ctx(context), frame(stack_frame) {
        put(rt, frame.at(0x154u), ctx.gpr[31]);
        put(rt, frame.at(0x150u), ctx.gpr[30]);
        put(rt, frame.at(0x14Cu), ctx.gpr[23]);
        put(rt, frame.at(0x148u), ctx.gpr[22]);
        put(rt, frame.at(0x144u), ctx.gpr[21]);
        put(rt, frame.at(0x140u), ctx.gpr[20]);
        put(rt, frame.at(0x13Cu), ctx.gpr[19]);
        put(rt, frame.at(0x138u), ctx.gpr[18]);
        put(rt, frame.at(0x134u), ctx.gpr[17]);
        put(rt, frame.at(0x130u), ctx.gpr[16]);
        put(rt, frame.at(0x16Cu), std::bit_cast<u32>(ctx.fpr[23]));
        put(rt, frame.at(0x168u), std::bit_cast<u32>(ctx.fpr[22]));
        put(rt, frame.at(0x164u), std::bit_cast<u32>(ctx.fpr[21]));
        put(rt, frame.at(0x160u), std::bit_cast<u32>(ctx.fpr[20]));
    }
    ~FrameSaves() {
        ctx.gpr[31] = word(rt, frame.at(0x154u));
        ctx.gpr[30] = word(rt, frame.at(0x150u));
        ctx.gpr[23] = word(rt, frame.at(0x14Cu));
        ctx.gpr[22] = word(rt, frame.at(0x148u));
        ctx.gpr[21] = word(rt, frame.at(0x144u));
        ctx.gpr[20] = word(rt, frame.at(0x140u));
        ctx.gpr[19] = word(rt, frame.at(0x13Cu));
        ctx.gpr[18] = word(rt, frame.at(0x138u));
        ctx.gpr[17] = word(rt, frame.at(0x134u));
        ctx.gpr[16] = word(rt, frame.at(0x130u));
        ctx.fpr[23] = std::bit_cast<float>(word(rt, frame.at(0x16Cu)));
        ctx.fpr[22] = std::bit_cast<float>(word(rt, frame.at(0x168u)));
        ctx.fpr[21] = std::bit_cast<float>(word(rt, frame.at(0x164u)));
        ctx.fpr[20] = std::bit_cast<float>(word(rt, frame.at(0x160u)));
    }
    Runtime &rt;
    AllegrexContext &ctx;
    GuestFrame &frame;
};

// 0x08914268 (a0 = the object, a1 = the helper object, a2 = the owner object): one update. Every exit ends with
// 0x08B3457C(a0); v0 is its result.
void func_08914268(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 helper = ctx.gpr[5];
    const u32 owner = ctx.gpr[6];
    GuestFrame frame(ctx, 0x170u);
    // The prologue's saves and spills; the epilogue reloads them through the frame (a callee can change them).
    FrameSaves saves(rt, ctx, frame);
    put(rt, frame.at(0x10Cu), helper);
    put(rt, frame.at(0x110u), owner);

    call(rt, ctx, 0x08B344E0u, {self});

    u32 requested = byte_at(rt, self + 0x28u);
    if (requested == 0u) {
        if (signed_byte(rt, self + 0x2Du) >= 3) {
            call(rt, ctx, 0x08B3457Cu, {self});
            return;
        }
        call_full(rt, ctx, 0x08911FACu, {self, spilled_helper(rt, frame), spilled_owner(rt, frame)});
        requested = byte_at(rt, self + 0x2Au);
    } else {
        requested = byte_at(rt, self + 0x2Au);
    }
    const u32 wave_a = self + 0x168u;
    const u32 wave_b = self + 0x180u;
    if (requested != 0u) {
        put_byte(rt, self + 0x2Au, 0u);
        put_byte(rt, self + 0x134u, 0u);
        put_byte(rt, self + 0x14Cu, 1u);
        put_byte(rt, self + 0x164u, 1u);
        put(rt, self + 0x138u, 0u);
        put_byte(rt, wave_a + 0x14u, 1u);
        put(rt, self + 0x150u, 0u);
        put_byte(rt, wave_b + 0x14u, 1u);
        put(rt, self + 0x168u, 0u);
        put_byte(rt, self + 0x2Eu, 0xFFu);
        put(rt, self + 0x180u, 0u);
    }

    // The helper's two rectangles and the centre, and the anchor the owner answers with.
    call(rt, ctx, 0x08AB89FCu, {spilled_helper(rt, frame)});
    call(rt, ctx, 0x08AB89BCu, {spilled_helper(rt, frame)});
    const u32 anchor = self + 0x1B0u;
    on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0x10u, {spilled_owner(rt, frame), frame.at(0x30u)});
    call_float(rt, ctx, 0x08AB89C4u, {spilled_helper(rt, frame)},
               {float_at(rt, frame.at(0x30u)), float_at(rt, frame.at(0x34u)), float_at(rt, frame.at(0x38u))});
    on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0x18u, {spilled_owner(rt, frame), anchor});
    const GuestResult answer = on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0x38u, {spilled_owner(rt, frame)});
    if (answer.v0 != 0u) {
        call(rt, ctx, 0x08911594u, {frame.at(0u), self});
    } else {
        put_float(rt, frame.at(0u), float_at(rt, anchor));
        put_float(rt, frame.at(4u), float_at(rt, anchor + 4u));
        put_float(rt, frame.at(8u), float_at(rt, anchor + 8u));  // lwc1 f0, 8(s0) in the beql's delay slot
    }
    call_float(rt, ctx, 0x08AB89CCu, {spilled_helper(rt, frame)},
               {float_at(rt, frame.at(0u)), float_at(rt, frame.at(4u)), float_at(rt, frame.at(8u))});
    const u32 centre = self + 0x120u;
    on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0x14u, {spilled_owner(rt, frame), frame.at(0x18u)});
    call(rt, ctx, 0x08AB89F4u, {spilled_helper(rt, frame), frame.at(0x18u)});
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put_float(rt, centre, on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0x7Cu, {spilled_owner(rt, frame)}).f0);
    on_table_in_v0(rt, ctx, spilled_owner(rt, frame), 0x8Cu, {spilled_owner(rt, frame), frame.at(0x18u)});

    // The angle from the rectangle's last two floats, its sign, and the rate the rest of the body is paced by.
    const float drop = float_at(rt, frame.at(0x20u));
    const float divisor = 0.0f <= drop ? float_at(rt, frame.at(0x24u)) : neg_s(float_at(rt, frame.at(0x28u)));
    float sign = 1.0f;
    float quotient = 0.0f;
    if (divisor != 0.0f) {
        quotient = div_s(drop, divisor);
        sign = quotient < 0.0f ? -1.0f : 1.0f;
    }
    const float shaped = psp_mul(sign, call_float(rt, ctx, 0x08B84A2Cu, {}, {std::fabs(quotient), 0.5f}));
    const float depth = float_at(rt, self + 0x1A0u);
    const float inside = float_at(rt, self + 0x128u);
    put_float(rt, self + 0x180u, shaped);
    put_float(rt, self + 0x168u, shaped);
    const float drop_after_call = float_at(rt, frame.at(0x20u));  // lwc1 f3, 0x20(sp) after the call (0x089144A4)
    const float held = drop_after_call < 0.0f ? 0.0f : drop_after_call;
    const float swing = neg_s(float_at(rt, frame.at(0x28u)));
    const float rate = psp_mul(psp_mul(float_at(rt, self + 0x198u), std::bit_cast<float>(0x411CE80Au)),
                               std::bit_cast<float>(0x44330CCDu)) /
                       depth;
    const float travel = add_s(held, swing);
    if (rate <= 0.0f) {
        ctx.fpr[12] = inside / depth;  // `div.s f12, f1, f4` at 0x089144C4 is still live at the branch to 0x089156B0
        call(rt, ctx, 0x08B3457Cu, {self});
        return;
    }
    put_float(rt, self + 0x138u, call_float(rt, ctx, 0x08B49D7Cu, {}, {inside / depth}));
    float step = div_s(travel, psp_mul(rate, 1.05f));
    if (step < 0.0f) step = 0.0f;
    put_float(rt, self + 0x150u, call_float(rt, ctx, 0x08B49D7Cu, {}, {step}));

    // The mode the body works in: 4 for a signed byte under +0x2D of 3 or more, else the switch on +0x2F decides.
    u32 mode = 4u;
    u32 target_table = self + 0x7C0u;
    if (signed_byte(rt, self + 0x2Du) < 3) {
        switch (signed_byte(rt, self + 0x2Fu)) {
        case 0:
        case 1:
            if (byte_at(rt, self + 0x2Cu) != 0u) {
                target_table = 0x08CF1BFCu;
                mode = 0u;
            } else {
                target_table = self + 0x7C0u;
                mode = 1u;
            }
            break;
        case 2:
        case 3:
            mode = byte_at(rt, self + 0x2Cu) == 0u ? 3u : 2u;
            break;
        default:
            break;
        }

        put(rt, frame.at(0x108u), mode);          // sw v1/a2/zero, 0x108(sp)
        put(rt, frame.at(0x104u), target_table);  // sw a3/v0, 0x104(sp)

        // Two scaled passes: the first drives the child at +0xD4, the second the one at +0xDC.
        const u32 row = 0x08CE9FA8u + (word(rt, frame.at(0x108u)) << 7) - (word(rt, frame.at(0x108u)) << 5);
        const float level_a = float_at(rt, wave_a + 8u);
        const float level_b = float_at(rt, self + 0x114u);
        const float level_c = float_at(rt, self + 0x140u);
        const float magnitude_a = std::fabs(level_a);
        const float squared_a = psp_mul(level_a, magnitude_a);
        const float weight_a = float_at(rt, row);
        const float scaled_a = psp_mul(psp_mul(level_c, level_b), weight_a);
        put_float(rt, frame.at(0x18u), 1.0f);
        put_float(rt, frame.at(0x1Cu), level_a);
        put_float(rt, frame.at(0x20u), squared_a);
        put_float(rt, frame.at(0x24u), magnitude_a);
        float amount_a = psp_mul(clamp_0_05_4(call_float(rt, ctx, 0x08B4A7ECu, {frame.at(0x18u), 0x08CF1B90u})),
                                 scaled_a);
        const float near_a = float_at(rt, self + 0x128u);
        u32 child = word(rt, self + 0xD4u);
        if (child != 0u) {
            on_table_in_v1(rt, ctx, child, 0x30u, {child, self + 0x7B4u});
            on_table_in_v1(rt, ctx, child, 0x34u, {child, word(rt, frame.at(0x104u))});
            on_table_in_v1(rt, ctx, child, 0x44u, {child}, {near_a});
            on_table_in_v1(rt, ctx, child, 0x48u, {child}, {amount_a});
            on_table_in_v1(rt, ctx, child, 0x50u, {child});
        }

        const float level_d = float_at(rt, wave_b + 8u);
        const float level_e = float_at(rt, self + 0x118u);
        const float level_f = float_at(rt, self + 0x150u + 8u);
        const float magnitude_b = std::fabs(level_d);
        const float squared_b = psp_mul(level_d, magnitude_b);
        const float weight_b = float_at(rt, row + 4u);
        const float scaled_b = psp_mul(psp_mul(level_f, level_e), weight_b);
        put_float(rt, frame.at(0x18u), 1.0f);
        put_float(rt, frame.at(0x1Cu), level_d);
        put_float(rt, frame.at(0x20u), squared_b);
        put_float(rt, frame.at(0x24u), magnitude_b);
        const float amount_b = psp_mul(clamp_0_05_4(call_float(rt, ctx, 0x08B4A7ECu, {frame.at(0x18u), 0x08CF1B58u})),
                                       scaled_b);
        const float near_b = float_at(rt, self + 0x128u);
        child = word(rt, self + 0xDCu);
        if (child != 0u) {
            on_table_in_v1(rt, ctx, child, 0x30u, {child, self + 0x7CCu});
            on_table_in_v1(rt, ctx, child, 0x34u, {child, self + 0x7D8u});
            on_table_in_v1(rt, ctx, child, 0x44u, {child}, {near_b});
            on_table_in_v1(rt, ctx, child, 0x48u, {child}, {amount_b});
            on_table_in_v1(rt, ctx, child, 0x50u, {child});
        }
    } else {
        put(rt, frame.at(0x108u), 4u);            // sw a2, 0x108(sp) at 0x089145BC
        put(rt, frame.at(0x104u), self + 0x7C0u);  // sw a3, 0x104(sp) in the delay slot of 0x089145C4
        if (signed_byte(rt, self + 0x2Eu) != signed_byte(rt, self + 0x2Du)) {
            // The signed byte under +0x2D of 3 or more: turn the object at +0xD4 and the counted ones at +0xDC off.
            quench(rt, ctx, word(rt, self + 0xD4u));
            ctx.fpr[12] = 0.0f;  // `mtc1 zero, f12` in the delay slot of the null test at 0x0891480C
            for (s32 index = 0; index < signed_byte(rt, self + 0x30u); ++index) {  // the count is re-read every pass
                quench(rt, ctx, word(rt, self + 0xDCu + 8u * static_cast<u32>(index)));
            }
        }
    }

    call(rt, ctx, 0x08911044u, {self + 0x120u});
    call(rt, ctx, 0x08911044u, {self + 0x138u});
    call(rt, ctx, 0x08911044u, {self + 0x150u});
    call(rt, ctx, 0x08911044u, {self + 0x168u});
    call(rt, ctx, 0x08911044u, {self + 0x180u});

    // One of two bodies, and the tails below; the byte at +0x2D is re-read because a virtual may have written it.
    if (signed_byte(rt, self + 0x2Du) < 2) {
        // --- first body: the helper's per-index lookup, five children and the best of the owner's entries
        on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0x110u, {spilled_owner(rt, frame), frame.at(0x60u)});
        const u32 row = 0x08CE9FA8u + (word(rt, frame.at(0x108u)) << 7) - (word(rt, frame.at(0x108u)) << 5);
        float blend = psp_mul(float_at(rt, frame.at(0x90u)), float_at(rt, row + 0x20u));
        if (word(rt, frame.at(0x108u)) == 0u) blend = psp_mul(blend, float_at(rt, self + 0x7B0u));
        put(rt, frame.at(0x30u), 0u);
        put_float(rt, frame.at(0x34u), std::bit_cast<float>(0x3F4CCCCDu));  // 0.8f (not 1.6f)
        put_float(rt, frame.at(0x38u), 1.5f);
        const float level_g = float_at(rt, frame.at(0x94u));
        u32 child = word(rt, self + 0xE4u);
        if (child != 0u) {
            on_table_in_v1(rt, ctx, child, 0x30u, {child, frame.at(0x30u)});
            on_table_in_v1(rt, ctx, child, 0x44u, {child}, {level_g});
            on_table_in_v1(rt, ctx, child, 0x48u, {child}, {blend});
            on_table_in_v1(rt, ctx, child, 0x50u, {child});
        }
        const u32 carrier = self + 0x7B4u;
        const float level_h = psp_mul(float_at(rt, frame.at(0x7Cu)), float_at(rt, row + 8u));
        const float level_i = float_at(rt, frame.at(0x80u));
        child = word(rt, self + 0xECu);
        if (child != 0u) {
            on_table_in_v1(rt, ctx, child, 0x30u, {child, carrier});
            on_table_in_v1(rt, ctx, child, 0x34u, {child, word(rt, frame.at(0x104u))});
            on_table_in_v1(rt, ctx, child, 0x44u, {child}, {level_i});
            on_table_in_v1(rt, ctx, child, 0x48u, {child}, {level_h});
            on_table_in_v1(rt, ctx, child, 0x50u, {child});
        }
        const float level_j = psp_mul(float_at(rt, frame.at(0x74u)), float_at(rt, row + 0x10u));
        const float level_k = float_at(rt, frame.at(0x78u));
        child = word(rt, self + 0xF4u);
        if (child != 0u) {
            on_table_in_v1(rt, ctx, child, 0x30u, {child, carrier});
            on_table_in_v1(rt, ctx, child, 0x34u, {child, word(rt, frame.at(0x104u))});
            on_table_in_v1(rt, ctx, child, 0x44u, {child}, {level_k});
            on_table_in_v1(rt, ctx, child, 0x48u, {child}, {level_j});
            on_table_in_v1(rt, ctx, child, 0x50u, {child});
        }
        float gate = float_at(rt, frame.at(0x84u));
        u32 holder = word(rt, self + 0xFCu);
        bool drive_holder = true;
        if (0.0f < gate) {
            gate = psp_mul(gate, float_at(rt, row + 0xCu));
            if (0.0f < gate) {
                if (holder != 0u) {
                    on_table_in_v1(rt, ctx, holder, 0x48u, {holder}, {gate});
                    on_table_in_v1(rt, ctx, holder, 0x44u, {holder}, {1.0f});
                    on_table_in_v1(rt, ctx, holder, 0x28u, {holder, 1u});
                    on_table_in_v1(rt, ctx, holder, 0x54u, {holder});
                    on_table_in_v1(rt, ctx, holder, 0x50u, {holder});
                    holder = word(rt, self + 0xFCu);
                } else {
                    drive_holder = false;
                }
            }
        }
        if (drive_holder && holder != 0u) {
            on_table_in_v1(rt, ctx, holder, 0x30u, {holder, carrier});
            on_table_in_v1(rt, ctx, holder, 0x34u, {holder, word(rt, frame.at(0x104u))});
        }
        put(rt, frame.at(0x18u), 0u);
        put_float(rt, frame.at(0x1Cu), 1.0f);
        put(rt, frame.at(0x20u), 0u);
        put_byte(rt, frame.at(0x24u), 0u);
        const s32 count = static_cast<s32>(on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0xACu, {spilled_owner(rt, frame)}).v0);
        float total = 0.0f;
        float best = 0.0f;
        s32 best_index = -1;
        if (count > 0) {
            for (s32 index = 0; index != count; ++index) {
                on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0xA8u, {spilled_owner(rt, frame), frame.at(0x18u), static_cast<u32>(index)});
                if (byte_at(rt, frame.at(0x24u)) != 0u) {
                    const float value = float_at(rt, frame.at(0x1Cu));
                    total = total + psp_mul(value, value);
                    if (best < value) {
                        best = value;
                        best_index = index;
                    }
                }
            }
        }
        if (best_index >= 0) {
            on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0xB0u, {spilled_owner(rt, frame), frame.at(0x30u), static_cast<u32>(best_index)});
            const u32 head = self + 0x7E4u;
            const u32 tail = self + 0x7F0u;
            put_float(rt, head, float_at(rt, frame.at(0x30u)));
            put_float(rt, head + 8u, float_at(rt, frame.at(0x38u)));
            put_float(rt, head + 4u, float_at(rt, frame.at(0x34u)));
            put_float(rt, tail, float_at(rt, frame.at(0x3Cu)));
            put_float(rt, tail + 4u, float_at(rt, frame.at(0x40u)));
            put_float(rt, tail + 8u, float_at(rt, frame.at(0x44u)));
            const float reach = psp_mul(psp_mul(__builtin_sqrtf(total), float_at(rt, self + 0x118u)),
                                        float_at(rt, row + 4u));
            call(rt, ctx, 0x08911F48u, {spilled_helper(rt, frame), self + 0x104u, 0x08CA1A04u});
            const float sized = call_float(rt, ctx, 0x08B1ECFCu, {}, {0.5f}) + 0.6f;
            if (0.0f < reach) {
                const u32 target = word(rt, self + 0x104u);
                if (target != 0u) {
                    on_table_in_v1(rt, ctx, target, 0x48u, {target}, {reach});
                    on_table_in_v1(rt, ctx, target, 0x44u, {target}, {sized});
                    on_table_in_v1(rt, ctx, target, 0x28u, {target, 1u});
                    on_table_in_v1(rt, ctx, target, 0x54u, {target});
                    on_table_in_v1(rt, ctx, target, 0x50u, {target});
                }
            }
        }
        child = word(rt, self + 0x104u);
        if (child != 0u) {
            on_table_in_v1(rt, ctx, child, 0x30u, {child, self + 0x7E4u});
            on_table_in_v1(rt, ctx, child, 0x34u, {child, self + 0x7F0u});
        }
        if (0.0f < float_at(rt, frame.at(0x98u))) {
            const u32 message = word(rt, frame.at(0x108u)) != 0u ? 0x08CA1A18u : 0x08CA1A10u;
            call(rt, ctx, 0x08911F48u, {spilled_helper(rt, frame), self + 0x10Cu, message});
            const u32 previous = byte_at(rt, 0x08CF1BA0u);
            const float amount = psp_mul(float_at(rt, frame.at(0x98u)), float_at(rt, row + 0x14u));
            const float fade = previous == 0u ? 1.05f : 0.95f;
            put_byte(rt, 0x08CF1BA0u, previous ^ 1u);
            if (0.0f < amount) {
                const u32 target = word(rt, self + 0x10Cu);
                if (target != 0u) {
                    on_table_in_v1(rt, ctx, target, 0x48u, {target}, {amount});
                    on_table_in_v1(rt, ctx, target, 0x44u, {target}, {fade});
                    on_table_in_v1(rt, ctx, target, 0x28u, {target, 1u});
                    on_table_in_v1(rt, ctx, target, 0x54u, {target});
                    on_table_in_v1(rt, ctx, target, 0x50u, {target});
                }
            }
        }
        child = word(rt, self + 0x10Cu);
        if (child != 0u) on_table_in_v1(rt, ctx, child, 0x30u, {child, frame.at(0xCu)});
    } else {
        if (signed_byte(rt, self + 0x2Eu) == signed_byte(rt, self + 0x2Du)) {
            put_byte(rt, self + 0x2Eu, byte_at(rt, self + 0x2Du));
            call(rt, ctx, 0x08B3457Cu, {self});
            return;
        }
        quench(rt, ctx, word(rt, self + 0xE4u));
        quench(rt, ctx, word(rt, self + 0xECu));
        quench(rt, ctx, word(rt, self + 0xF4u));
        quench(rt, ctx, word(rt, self + 0xFCu));
        quench(rt, ctx, word(rt, self + 0x104u));
        quench(rt, ctx, word(rt, self + 0x10Cu));
    }

    if (signed_byte(rt, self + 0x2Du) < 2) {
        // --- second body: four groups of three entries, each entry drawing what its mask byte names
        const u32 mode_7 = word(rt, frame.at(0x108u)) << 7;
        const u32 row = 0x08CE9FA8u + mode_7 - (word(rt, frame.at(0x108u)) << 5);
        const u32 mode_24 = (word(rt, frame.at(0x108u)) << 5) - (word(rt, frame.at(0x108u)) << 3);
        const u32 snapshot = word(rt, 0x08CDD91Cu);
        for (u32 group = 0; group != 4u; ++group) {
            const u32 block = self + 0x800u + (group << 6);
            put(rt, frame.at(0xFCu), 0x08CF1BA8u + 0xCu * group);
            const float phase = psp_mul(0.05f, static_cast<float>(group));
            const GuestResult first = on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0x44u, {spilled_owner(rt, frame), group});
            const float alpha = phase + 0.925f;
            const u32 object_a = first.v0;
            const u32 object_b = on_table_in_v1(rt, ctx, spilled_owner(rt, frame), 0x40u, {spilled_owner(rt, frame), group}).v0;
            const u32 object_c = on_table_in_v1(rt, ctx, object_b, 0x3Cu, {object_b}).v0;
            on_table_in_v1(rt, ctx, object_a, 0x18u, {object_a, frame.at(0x30u)});
            on_table_in_v1(rt, ctx, object_b, 0x44u, {object_b, frame.at(0x9Cu)});
            const float low = float_at(rt, frame.at(0x9Cu));
            const float high = float_at(rt, frame.at(0xA0u));
            const float limit = low < high ? high : low;
            const float half = float_at(rt, block + 0x38u);
            float reach = half + half;
            if (reach < 0.0f) reach = 0.0f;
            if (reach < limit) {
                const float across = psp_mul(low, float_at(rt, row + 0x3Cu));
                const u32 message = word(rt, frame.at(0x108u)) != 0u ? 0x08CA1A2Cu : 0x08CA1A20u;
                const float down = psp_mul(high, float_at(rt, row + 0x40u));
                call(rt, ctx, 0x08911F48u, {spilled_helper(rt, frame), block + 0x30u, message});
                const float amount = across < down ? down : across;
                if (0.0f < amount) {
                    const u32 target = word(rt, block + 0x30u);
                    if (target != 0u) {
                        on_table_in_v1(rt, ctx, target, 0x48u, {target}, {amount});
                        on_table_in_v1(rt, ctx, target, 0x44u, {target}, {1.0f});
                        on_table_in_v1(rt, ctx, target, 0x28u, {target, 1u});
                        on_table_in_v1(rt, ctx, target, 0x54u, {target});
                        on_table_in_v1(rt, ctx, target, 0x50u, {target});
                    }
                }
            }
            const u32 slot_owner = word(rt, block + 0x30u);
            if (slot_owner != 0u) on_table_in_v1(rt, ctx, slot_owner, 0x30u, {slot_owner, frame.at(0x30u)});
            put_float(rt, block + 0x38u, limit);  // after the call, as in the original

            on_table_in_v1(rt, ctx, object_b, 0x40u, {object_b, frame.at(0x18u), frame.at(0x48u)});
            const u32 entry_base = 0x08CEA190u + on_table_in_v1(rt, ctx, object_c, 0xCu, {object_c}).v0 * 0x798u;
            const float ax = float_at(rt, frame.at(0x18u));
            const float ay = float_at(rt, frame.at(0x1Cu));
            put(rt, frame.at(0x64u), std::bit_cast<u32>(float_at(rt, frame.at(0x20u))));
            put(rt, frame.at(0x68u), std::bit_cast<u32>(__builtin_sqrtf(psp_mul(ax, ax) + psp_mul(ay, ay))));
            put(rt, frame.at(0x6Cu), std::bit_cast<u32>(ax));
            put(rt, frame.at(0x70u), std::bit_cast<u32>(ay));
            put(rt, frame.at(0x74u), std::bit_cast<u32>(std::fabs(float_at(rt, frame.at(0x24u)))));
            put(rt, frame.at(0x60u), snapshot);
            put(rt, frame.at(0x78u), std::bit_cast<u32>(on_table_in_v1(rt, ctx, object_b, 0x34u, {object_b}).f0));
            put(rt, frame.at(0x7Cu), std::bit_cast<u32>(on_table_in_v1(rt, ctx, object_b, 0x38u, {object_b}).f0));
            put(rt, frame.at(0x5Cu), word(rt, 0x08CDD904u + 0x14u));
            put(rt, frame.at(0x50u), block + 0x10u);
            put(rt, frame.at(0x58u), block + 0x20u);
            put(rt, frame.at(0x48u), block);
            put_float(rt, frame.at(0x4Cu), alpha);
            put_float(rt, frame.at(0x54u), alpha);

            for (u32 slot_index = 0; slot_index != 3u; ++slot_index) {
                const u32 entry = entry_base + 0x288u * slot_index;
                put(rt, frame.at(0xF4u), slot_index);
                u32 mask = byte_at(rt, entry + 0x281u);
                float total = 0.0f;
                float product = 1.0f;
                float combined = 0.0f;
                while (mask != 0u) {
                    const u32 bit = (__builtin_clz(mask) - 0x18u) & 0xFFu;
                    const u32 item = entry + 0x20u + 76u * bit;
                    const float weight = float_at(rt, frame.at(0x60u) + 4u * byte_at(rt, item + 0x48u));
                    const u32 rest = ((1u << (7u - bit)) ^ mask) & 0xFFu;
                    const float influence = call_float(rt, ctx, 0x089109A0u, {item}, {weight});
                    switch (byte_at(rt, item + 0x49u)) {
                    case 0:
                        break;
                    case 1:
                        total = total + influence;
                        break;
                    case 2:
                        total = psp_mul(total, influence);
                        break;
                    case 3:
                        product = psp_mul(product, influence);
                        break;
                    case 4:
                        combined = combined == 0.0f ? influence : psp_mul(influence, combined);
                        break;
                    default:
                        break;
                    }
                    mask = rest;
                }

                const u32 key = entry + 0x10u;
                const u32 refer = word(rt, frame.at(0x48u + 8u * slot_index));  // sw a0,0xF0(sp) walks sp+0x48, +0x50, +0x58
                u32 child = word(rt, refer + 8u);
                if (word(rt, refer) != word(rt, key) || word(rt, refer + 4u) != word(rt, key + 4u)) {
                    put(rt, refer, word(rt, key));
                    put(rt, refer + 4u, word(rt, key + 4u));
                    if (signed_byte(rt, entry + word(rt, frame.at(0xF4u))) == 0) {
                        child = word(rt, refer + 8u);
                    } else if ((byte_at(rt, entry + 0xFu) & 1u) != 0u) {
                        const u32 made = call(rt, ctx, 0x08ABB924u, {entry});
                        if (made != 0u) {
                            call(rt, ctx, 0x08911D88u, {spilled_helper(rt, frame), refer + 8u});
                            child = word(rt, refer + 8u);
                            if (child != 0u) {
                                on_table_in_v1(rt, ctx, child, 0xCu, {child, 0u, 0u, word(rt, made + 4u)});
                            }
                        } else {
                            child = word(rt, refer + 8u);
                        }
                    } else {
                        call(rt, ctx, 0x08911F48u, {spilled_helper(rt, frame), refer + 8u, entry});
                        child = word(rt, refer + 8u);
                    }
                }
                if (child != 0u) {
                    const float span = __builtin_sqrtf(total);
                    const u32 index = mode_24 + byte_at(rt, entry + 0x280u);
                    const float wide = float_at(rt, 0x08CE9FA8u + 4u * index);  // the table itself: `index` already holds 24 * mode
                    const float scaled = psp_mul(psp_mul(float_at(rt, entry + 0x1Cu), product),
                                                 float_at(rt, frame.at(0x4Cu + 8u * slot_index)));
                    const float sized = psp_mul(psp_mul(wide, span), float_at(rt, entry + 0x18u));
                    on_table_in_v1(rt, ctx, child, 0x48u, {child}, {sized});
                    on_table_in_v1(rt, ctx, child, 0x44u, {child}, {scaled});
                    const u32 again = word(rt, refer + 8u);
                    on_table_in_v1(rt, ctx, again, 0x4Cu, {again, 0u}, {combined});
                    const u32 last = word(rt, refer + 8u);
                    if (last != 0u) {
                        on_table_in_v1(rt, ctx, last, 0x30u, {last, frame.at(0x30u)});
                        on_table_in_v1(rt, ctx, last, 0x34u, {last, word(rt, frame.at(0xFCu))});
                        on_table_in_v1(rt, ctx, last, 0x50u, {last});
                    }
                }
            }
        }
    } else {
        // --- the counted blocks at +0x800, four slots each
        const u32 mask_byte = byte_at(rt, self + 0x2Du);
        if (signed_byte(rt, self + 0x2Eu) == signed_byte(rt, self + 0x2Du)) {
            put_byte(rt, self + 0x2Eu, mask_byte);
            call(rt, ctx, 0x08B3457Cu, {self});
            return;
        }
        for (u32 group = 0; group != 4u; ++group) {
            const u32 block = self + 0x800u + (group << 6);
            const u32 first_child = word(rt, block + 0x30u);
            put_float(rt, block + 0x38u, 0.0f);
            quench(rt, ctx, first_child);
            quench(rt, ctx, word(rt, block + 8u));
            quench(rt, ctx, word(rt, block + 0x18u));
            quench(rt, ctx, word(rt, block + 0x28u));
        }
    }

    put_byte(rt, self + 0x2Eu, byte_at(rt, self + 0x2Du));
    call(rt, ctx, 0x08B3457Cu, {self});
}

} // namespace
} // namespace big_08914268
} // namespace gt::game

#define BIG08914268(address, name, kind) GT_DECOMP(address, gt::game::big_08914268::name, gt::ReturnKind::kind)
BIG08914268(0x08914268u, func_08914268, Word);
