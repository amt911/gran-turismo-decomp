// Structured rewrites of functions from 088AD4C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AD4C4_zr444 {

using namespace gt::game::structured;

// Computes a pair of floats for out from the object (+0x3E0, +0x3E4, current 40-byte entry at +0x284, +0x42C, +0x430), a
// 4-float vector and a further record. Arguments: object, out, vector, record.
void func_088AD4C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    const u32 copy = frame.at(0u), pair = frame.at(8u), turned = frame.at(0x10u), pushed = frame.at(0x18u);
    const u32 quad = frame.at(0x20u);
    const float negated = -float_at(rt, object + 0x3E4u);
    const float vector_z = float_at(rt, vector + 8u);
    const float vector_y = float_at(rt, vector + 4u);
    const float vector_w = float_at(rt, vector + 0xCu);
    const float lateral = float_at(rt, object + 0x3E0u);
    const float vector_x = float_at(rt, vector);
    put_float(rt, quad + 8u, vector_z);
    put_float(rt, quad + 4u, vector_y);
    put_float(rt, quad + 0xCu, vector_w);
    put_float(rt, pair + 4u, lateral);
    put_float(rt, quad, vector_x);
    put_float(rt, pair, negated);
    const float constant = float_at(rt, 0x08CDD108u);
    give(ctx, 0x08CE0000u);  // left in v0 for a callee that does not write it
    call(rt, ctx, 0x08B4D0C8u, {quad});
    call(rt, ctx, 0x08B4AD90u, {turned, quad, pair});
    u32 index = word(rt, object + 0x3E8u);
    give(ctx, index * 32u);
    const float projected = call_float(rt, ctx, 0x08B4ABECu, {object + 0x284u + index * 40u, turned});
    const float divisor = float_at(rt, object + 0x430u);
    index = word(rt, object + 0x3E8u);
    const float scaled = -1.0f / divisor;
    give(ctx, index * 32u);
    call(rt, ctx, 0x088AB868u, {pushed, vector, object + 0x284u + index * 40u});
    const float product = psp_mul(projected, scaled);
    const float inverse = 1.0f / float_at(rt, object + 0x42Cu);
    const float along = call_float(rt, ctx, 0x08B4ABCCu, {pushed, pair});
    const float denominator = inverse + psp_mul(product, along);
    float factor = 0.0f;
    if (denominator != 0.0f) {  // a NaN denominator is divided by too
        const float cross = call_float(rt, ctx, 0x08B4ABCCu, {record, pair});
        factor = psp_mul(-(constant + 1.0f), cross) / denominator;
    }
    const float x = float_at(rt, pair);
    const float y = float_at(rt, pair + 4u);
    put_float(rt, copy, x);
    put_float(rt, copy + 4u, y);
    call(rt, ctx, 0x08B4A560u, {copy}, {factor});
    const float result_y = float_at(rt, copy + 4u);
    const float result_x = float_at(rt, copy);
    put_float(rt, out + 4u, result_y);
    put_float(rt, out, result_x);
}

// Classifies a state from the mode byte at *(self+0x24)+0xF using the flags a1-a3 and angles f12/f13; returns 0, 1 or
// 2, or for another mode possibly the mode byte.
// Mode 2 may query a virtual function and measure an angle (088DF13C, 088BC0C4, 0893C60C) against the thresholds.
void func_088C0DCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag_a = argument(ctx, 1);
    const u32 flag_b = argument(ctx, 2);
    const u32 flag_c = argument(ctx, 3);
    const float angle = float_argument(ctx, 0);
    const float angle2 = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 info = word(rt, self + 0x24u);
    const u32 mode = u8_at(rt, info + 0xFu);
    const float small = float_of(0x3E8E38E4u);
    const float small_neg = float_of(0xBE8E38E4u);
    const float third = float_of(0x3F860A92u);

    if (mode == 1u) {
        u32 result = 1u;  // the mode value is also the default answer (v0 = s4)
        if (angle < angle2) {
            if (float_of(0x3F555556u) < float_at(rt, word(rt, self + 8u) + 0x6C4u)) {
                result = 0u;
            } else {
                result = 2u;
            }
        } else if (flag_c != 0u) {
            result = 2u;
        }
        give(ctx, result);
        return;
    }
    if (mode == 2u) {
        if (!(float_of(0x3F32B8C2u) <= angle) && !(float_at(rt, word(rt, self + 8u) + 0x6C4u) <= float_of(0x41055556u))) {
            give(ctx, 0u);
            return;
        }
        if (flag_b == 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 owner = word(rt, self + 0x1Cu);
        call_virtual(rt, ctx, owner, 0x18u, {owner, u8_at(rt, info + 0x10u)});
        if (given(ctx) != 0u) {
            const u32 first = word(rt, self + 0xCu);
            const u32 second = word(rt, self + 0x10u);
            const u32 holder = word(rt, self + 0x1Cu);
            const u32 byte0 = u8_at(rt, info + 0x10u);
            const u32 byte1 = u8_at(rt, info + 0x11u);
            const u32 values = call(rt, ctx, 0x088DF13Cu, {first, second});
            const float measured_angle = call_float(rt, ctx, 0x088BC0C4u, {holder, byte0, byte1, 0u}, {float_at(rt, values)});
            const u32 model = word(rt, self + 8u);
            put_float(rt, frame.at(4u), measured_angle);
            put_float(rt, frame.at(0u), float_at(rt, model + 0x704u));
            const float measured = call_float(rt, ctx, 0x0893C60Cu, {frame.at(4u), frame.at(0u)});
            put_float(rt, frame.at(4u), measured);
            if (measured < 0.0f) put_float(rt, frame.at(4u), -measured);
            const float magnitude = float_at(rt, frame.at(4u));
            if (third < magnitude) {
                give(ctx, 1u);
                return;
            }
        }
        const float limit = float_at(rt, word(rt, self + 8u) + 0x6C4u);
        if (!(small <= limit) && !(limit <= small_neg)) {
            give(ctx, 1u);
            return;
        }
        if (flag_a != 0u) {
            give(ctx, 1u);
            return;
        }
        if (third < angle) {
            give(ctx, 1u);
            return;
        }
        give(ctx, 2u);
        return;
    }
    if (angle2 <= angle) {
        give(ctx, 2u);
        return;
    }
    if (flag_a != 0u) {
        give(ctx, 1u);
        return;
    }
    if (flag_b != 0u) {
        const float limit = float_at(rt, word(rt, self + 8u) + 0x6C4u);
        if (!(small <= limit) && !(limit <= small_neg)) {
            give(ctx, 1u);
            return;
        }
    }
    if (flag_c != 0u && !(angle <= float_of(0x3F490FDBu))) {
        give(ctx, 2u);
        return;
    }
    give(ctx, mode);
}

} // namespace st_088AD4C4_zr444
} // namespace gt::game

GT_DECOMP(0x088AD4C4u, gt::game::st_088AD4C4_zr444::func_088AD4C4, gt::ReturnKind::Word);
GT_DECOMP(0x088C0DCCu, gt::game::st_088AD4C4_zr444::func_088C0DCC, gt::ReturnKind::Word);
