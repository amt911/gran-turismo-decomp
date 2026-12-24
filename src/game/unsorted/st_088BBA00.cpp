// Structured rewrites of functions from 088BBA00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BBA00 {

using namespace gt::game::structured;

namespace {

// Loads s0-s7, fp, ra and f20-f25 back from the frame of 088CC988, as its epilogue does.
static void reload_saved_registers_r379(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0xA0u + i * 4u));
    ctx.gpr[30] = word(rt, frame.at(0xC0u));
    ctx.gpr[31] = word(rt, frame.at(0xC4u));
    for (u32 i = 0u; i < 6u; ++i) ctx.fpr[20u + i] = float_at(rt, frame.at(0xD0u + i * 4u));
}

} // namespace

// a0 = argument, a1 = owner (block = owner[0x24], object = owner[0x1C]). For each of block+0x58 / +0x5C above 5.0 calls the
// object's virtual slots 0x28 / 0x2C twice (first with the argument, then with the answer), keeping the second answer when
// it is not negative. Picks the result by block byte 0x13 (1 -> slot 0x28 answer, 2 -> slot 0x2C answer, else the first
// valid one, with byte 0x96 != 3/4 and byte 0x12 filters) or -1.
void func_088BBA00(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 block = word(rt, owner + 0x24u);
    const u32 object = word(rt, owner + 0x1Cu);
    GuestFrame frame(ctx, 0x20u);
    s32 first = -1;
    if (5.0f < float_at(rt, block + 0x58u)) {
        first = signed_of(call_virtual(rt, ctx, object, 0x28u, {object, arg}));
        const s32 again = signed_of(call_virtual(rt, ctx, object, 0x28u, {object, static_cast<u32>(first)}));
        if (again >= 0) first = again;
    }
    s32 second = -1;
    if (5.0f < float_at(rt, block + 0x5Cu)) {
        second = signed_of(call_virtual(rt, ctx, object, 0x2Cu, {object, arg}));
        const s32 again = signed_of(call_virtual(rt, ctx, object, 0x2Cu, {object, static_cast<u32>(second)}));
        if (again >= 0) second = again;
    }
    const u32 kind = u8_at(rt, block + 0x13u);
    if (kind == 1u) {
        if (first >= 0) return give(ctx, static_cast<u32>(first));
    } else {
        if (kind == 2u && second >= 0) return give(ctx, static_cast<u32>(second));
        if (first >= 0 && s8_at(rt, block + 0x96u) != 3 && u8_at(rt, block + 0x12u) != 2u) {
            return give(ctx, static_cast<u32>(first));
        }
    }
    if (second < 0) return give(ctx, static_cast<u32>(-1));
    if (s8_at(rt, block + 0x96u) == 4) return give(ctx, static_cast<u32>(-1));
    if (u8_at(rt, block + 0x12u) != 1u) return give(ctx, static_cast<u32>(second));
    give(ctx, static_cast<u32>(-1));
}

// a0 = self (sub = self[0x24], q = self[8], r = self[0x18]), f12 = target: moves sub+0x24 toward target by
// q[0x4F4] * r[0x34] (clamped at target), stores target at sub+0x34, damps the delta into sub+4 and stores the result at
// sub+0x24 (also returned in f0). v0 ends as self[8].
void func_088BC000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float target = float_argument(ctx, 0);
    const u32 sub = word(rt, self + 0x24u);
    const u32 q = word(rt, self + 8u);
    const u32 r = word(rt, self + 0x18u);
    const float original = float_at(rt, sub + 0x24u);
    const float step = psp_mul(float_at(rt, q + 0x4F4u), float_at(rt, r + 0x34u));
    put_float(rt, sub + 0x34u, target);
    float value = original;
    if (original < target) {
        value = step + original;
        if (target < value) {
            value = target;
        }
        put_float(rt, sub + 0x24u, value);
    } else if (target < original) {
        value = original - step;
        if (value < target) {
            value = target;
        }
        put_float(rt, sub + 0x24u, value);
    }
    value = value - original;
    const float previous = float_at(rt, sub + 4u);
    const float difference = value - previous;
    const float damped = psp_mul(psp_mul(difference, difference), float_of(0x3A83126Fu));
    const float next = 0.0f < difference ? value - damped : value + damped;
    const float result = next + original;
    put_float(rt, sub + 4u, next);
    put_float(rt, sub + 0x24u, result);
    give(ctx, q);
    give_float(ctx, result);
}

// Fills entry a3 (40 bytes each) of object a0 with a placement for mode a1 / word a2 (f12 = scale, f13 = height); t2,
// when not null, may adjust it. t0 and t1 are stored in the entry and returned.
void func_088CC988(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 descriptor = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    u32 first_tag = argument(ctx, 4);
    u32 second_tag = argument(ctx, 5);
    const u32 adjuster = argument(ctx, 6);
    const float scale = float_argument(ctx, 0);
    const float height = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0xF0u);
    Saved saved(rt, ctx, frame, {{16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}, {19u, 0xACu}, {20u, 0xB0u},
                                     {21u, 0xB4u}, {22u, 0xB8u}, {23u, 0xBCu}, {30u, 0xC0u}, {31u, 0xC4u}});
    for (u32 i = 0u; i < 6u; ++i) put_float(rt, frame.at(0xD0u + i * 4u), float_argument(ctx, 8u + i));  // the saved f20-f25
    const u32 unit = frame.at(0x0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const float raised = height + 1.0f;
    const u32 state = word(rt, object + 0x63Cu);
    put_float(rt, request + 0x10u, scale);
    put(rt, request + 0xCu, descriptor);
    put(rt, request + 0x8u, mode);
    put(rt, request, 3u);
    put(rt, request + 0x4u, mode == 4u ? 2u : 0u);
    put(rt, request + 0x14u, 0u);
    const u32 inner = call_virtual(rt, ctx, state, 0x1Cu, {state});
    call_virtual(rt, ctx, inner, 0x8u, {inner, word(rt, object + 0x63Cu), request});
    const float mirrored = -float_at(rt, request + 0x2Cu);
    const float across = float_at(rt, request + 0x28u);
    const float upward = float_at(rt, request + 0x30u);
    call(rt, ctx, 0x089545BCu, {matrix});
    const u32 offset = index * 40u;
    const u32 entry = object + offset + 0x30u;
    const u32 record = object + offset;
    const u32 position = entry + 0x8u;
    const u32 direction = entry + 0x14u;
    put8(rt, frame.at(0x3Cu), 1u);
    put_float(rt, matrix + 0x4u, raised);
    put_float(rt, matrix, across);
    put_float(rt, matrix + 0x8u, mirrored);
    put_float(rt, position, across);
    put_float(rt, position + 0x8u, mirrored);
    put_float(rt, record + 0x58u, scale);
    put(rt, frame.at(0x40u), first_tag);
    put(rt, frame.at(0x44u), second_tag);
    if (adjuster != 0u) call_virtual(rt, ctx, adjuster, 0x18u, {adjuster, matrix});
    if (u8_at(rt, frame.at(0x3Cu)) != 0u) {
        put_float(rt, position + 0x4u, upward);
        put(rt, record + 0x50u, first_tag);
        put(rt, record + 0x54u, second_tag);
        put(rt, direction, 0u);
        put_float(rt, direction + 0x4u, 1.0f);
        put(rt, direction + 0x8u, 0u);
    } else {
        put_float(rt, position + 0x4u, float_at(rt, matrix + 0xCu));
        first_tag = word(rt, frame.at(0x40u));
        second_tag = word(rt, frame.at(0x44u));
        const float y = float_at(rt, frame.at(0x2Cu));
        const float z = float_at(rt, frame.at(0x30u));
        const float x = float_at(rt, frame.at(0x28u));
        put(rt, record + 0x50u, first_tag);
        put(rt, record + 0x54u, second_tag);
        put_float(rt, direction, x);
        put_float(rt, direction + 0x4u, y);
        put_float(rt, direction + 0x8u, z);
        const float squared = call_float(rt, ctx, 0x08B4A720u, {direction});
        call(rt, ctx, 0x08B4A5E8u, {direction}, {1.0f / std::sqrt(squared)});
    }
    put_float(rt, unit, float_at(rt, direction));
    put_float(rt, unit + 0x4u, float_at(rt, direction + 0x4u));
    put_float(rt, unit + 0x8u, float_at(rt, direction + 0x8u));
    call(rt, ctx, 0x08B4A5E8u, {unit}, {float_of(0x3D23D70Au)});
    call(rt, ctx, 0x08B4AA34u, {position, position, unit});
    give_pair(ctx, first_tag, second_tag);
    reload_saved_registers_r379(rt, ctx, frame);  // a callee may have written over the slots
}

// Returns 1.0f when the float argument is at or below the float at a0+0x2C, 0.0f when it is at or above the one at
// a0+0x30, else the linear fraction between the two bounds.
void func_088CF4AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float low = float_at(rt, self + 0x2Cu);
    const float value = float_argument(ctx, 0);
    if (value <= low) {
        give_float(ctx, 1.0f);
        return;
    }
    const float high = float_at(rt, self + 0x30u);
    if (high <= value) {
        give_float(ctx, 0.0f);
        return;
    }
    const float span = high - low;
    give_float(ctx, psp_mul(high - value, 1.0f / span));
}

// Copies the 0x1CC-byte record from src to dst (unaligned-safe), resets fields when flag & 0xFF == 1, then returns
// src + 0x088D06A4(word[src + 0x1C4], word[src + 0x1BC], flag, src + 0x1C0).
void func_088D06AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    u32 last_of_block = 0u;  // the word from +0x1BC, still in a1 at the call
    for (u32 offset = 0u; offset < 0x1C0u; offset += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = unaligned_word(rt, src + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(rt, dst + offset + i * 4u, words[i]);
        last_of_block = words[3];
    }
    const u32 tail_0 = unaligned_word(rt, src + 0x1C0u);
    const u32 tail_1 = unaligned_word(rt, src + 0x1C4u);
    const u32 tail_2 = unaligned_word(rt, src + 0x1C8u);
    put(rt, dst + 0x1C0u, tail_0);
    put(rt, dst + 0x1C8u, tail_2);
    put(rt, dst + 0x1C4u, tail_1);
    if (flag == 1u) {
        put(rt, dst + 0x78u, 0x481907FFu);
        put(rt, dst + 0x18u, flag);
        put(rt, dst + 0x10u, 0u);
        put(rt, dst + 0x14u, flag);
    }
    const u32 size = call(rt, ctx, 0x088D06A4u, {tail_1, last_of_block, flag, src + 0x1C0u, dst + 0x1C0u, src + 0x1C0u, dst});
    give(ctx, src + size);
}

// Resets the animation state at `self` (+0x19C..+0x1CC, +0x24/+0x34/+0x5A/+0x5B/+0x28/+0x5C) from `vector`, runs the
// transform 0x08B4A8D4 on a copy of it and the step functions 0x088D0B0C, 0x088D0A14, 0x088D0A60, 0x088D12AC,
// 0x088D0AB4 (and 0x088DB0AC when it answers), 0x088D13E0, 0x088D0D78, 0x088D0DC4, 0x088D0CCC; unless byte +0x27 or
// +0x25 is 1, ends with 0x088D10E4, 0x088D1034, 0x088D0AD8. a2 = context, a3 = clock, t0 = converter, t1 = source.
void func_088D1858(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    const u32 context = argument(ctx, 2);
    const u32 clock = argument(ctx, 3);
    const u32 converter = argument(ctx, 4);
    const u32 source = argument(ctx, 5);
    GuestFrame frame(ctx, 0x50u);
    const u32 from = self + 0x19Cu;
    const u32 target = self + 0x1ACu;
    const u32 result = self + 0x1BCu;
    put_float(rt, target, float_at(rt, self + 0x19Cu));
    put(rt, self + 0x10u, word(rt, self + 0x14u));
    put_float(rt, self + 4u, float_at(rt, self));
    put_float(rt, target + 4u, float_at(rt, from + 4u));
    put_float(rt, target + 8u, float_at(rt, from + 8u));
    put_float(rt, target + 0xCu, float_at(rt, from + 0xCu));
    put8(rt, self + 0x24u, 0u);
    put8(rt, self + 0x34u, 0u);
    put(rt, self + 0x28u, 0u);
    put8(rt, self + 0x5Au, 0u);
    put8(rt, self + 0x5Bu, 0u);
    put(rt, self + 0x5Cu, 0u);
    const u32 saved = word(rt, self + 0x2Cu);
    put_float(rt, from, float_at(rt, vector));
    put_float(rt, from + 4u, float_at(rt, vector + 4u));
    put_float(rt, frame.at(0x14u), float_at(rt, vector + 4u));
    put_float(rt, from + 8u, float_at(rt, vector + 8u));
    put_float(rt, frame.at(0x18u), float_at(rt, vector + 8u));
    put_float(rt, from + 0xCu, float_at(rt, vector + 0xCu));
    put_float(rt, frame.at(0x1Cu), float_at(rt, vector + 0xCu));
    put_float(rt, frame.at(0x10u), float_at(rt, self + 0x19Cu));
    call(rt, ctx, 0x08B4A8D4u, {frame.at(0x10u), frame.at(0x10u), target});
    put_float(rt, self + 0x1BCu, float_at(rt, frame.at(0x10u)));
    put_float(rt, result + 4u, float_at(rt, frame.at(0x14u)));
    put_float(rt, result + 8u, float_at(rt, frame.at(0x18u)));
    put_float(rt, result + 0xCu, float_at(rt, frame.at(0x1Cu)));
    put_float(rt, frame.at(0u), float_at(rt, vector));
    put_float(rt, frame.at(4u), float_at(rt, vector + 4u));
    put_float(rt, frame.at(8u), float_at(rt, vector + 8u));
    put_float(rt, frame.at(0xCu), float_at(rt, vector + 0xCu));
    call(rt, ctx, 0x088D0B0Cu, {self, frame.at(0u), clock});
    call(rt, ctx, 0x088D0A14u, {self, clock});
    call(rt, ctx, 0x088D0A60u, {self, clock});
    call(rt, ctx, 0x088D12ACu, {self, converter, source, clock});
    if (call(rt, ctx, 0x088D0AB4u, {self}) != 0u) call(rt, ctx, 0x088DB0ACu, {converter, source});
    call(rt, ctx, 0x088D13E0u, {self, source, converter, clock});
    call(rt, ctx, 0x088D0D78u, {self, source, converter});
    call(rt, ctx, 0x088D0DC4u, {self, source, converter, context, clock});
    call(rt, ctx, 0x088D0CCCu, {self, source, converter});
    if (u8_at(rt, self + 0x27u) == 1u) return give(ctx, 1u);
    const u32 halted = u8_at(rt, self + 0x25u);
    give(ctx, halted);  // stays in v0 if the callees leave it alone
    if (halted == 1u) return;
    call(rt, ctx, 0x088D10E4u, {self, context, converter, source, saved});
    call(rt, ctx, 0x088D1034u, {self, context, clock, saved});
    call(rt, ctx, 0x088D0AD8u, {self});
}

} // namespace st_088BBA00
} // namespace gt::game

GT_DECOMP(0x088BBA00u, gt::game::st_088BBA00::func_088BBA00, gt::ReturnKind::Word);
GT_DECOMP(0x088BC000u, gt::game::st_088BBA00::func_088BC000, gt::ReturnKind::Word);
GT_DECOMP(0x088CC988u, gt::game::st_088BBA00::func_088CC988, gt::ReturnKind::Word);
GT_DECOMP(0x088CF4ACu, gt::game::st_088BBA00::func_088CF4AC, gt::ReturnKind::Float);
GT_DECOMP(0x088D06ACu, gt::game::st_088BBA00::func_088D06AC, gt::ReturnKind::Word);
GT_DECOMP(0x088D1858u, gt::game::st_088BBA00::func_088D1858, gt::ReturnKind::Word);
