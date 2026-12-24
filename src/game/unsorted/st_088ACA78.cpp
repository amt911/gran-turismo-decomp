// Structured rewrites of functions from 088ACA78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088ACA78 {

using namespace gt::game::structured;

// Scales the pair (argument 3) into out by a factor from 0x08B4ABEC(argument 4, pair), the object's +0x42C / +0x430 and
// 0x08B4ABCC(vector, pair). Arguments: object, out, vector, pair, other.
void func_088AD680(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 other = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const float constant = float_at(rt, 0x08CDD108u);
    give(ctx, 0x08CE0000u);
    const float projected = call_float(rt, ctx, 0x08B4ABECu, {other, pair});
    const float second_divisor = float_at(rt, object + 0x430u);
    const float first_divisor = float_at(rt, object + 0x42Cu);
    const float denominator = 1.0f / first_divisor + psp_mul(projected * projected, 1.0f / second_divisor);
    float factor = 0.0f;
    if (denominator != 0.0f) {
        const float along = call_float(rt, ctx, 0x08B4ABCCu, {vector, pair}, {0.0f});
        factor = psp_mul(-(constant + 1.0f), along) / denominator;
    }
    const float y = float_at(rt, pair + 4u);
    const float x = float_at(rt, pair);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(0u), x);
    call(rt, ctx, 0x08B4A560u, {frame.at(0u)}, {factor});
    const float result_y = float_at(rt, frame.at(4u));
    const float result_x = float_at(rt, frame.at(0u));
    put_float(rt, out + 4u, result_y);
    put_float(rt, out, result_x);
}

// Rebuilds the object's eight box corners (0x44-byte elements at +0x60) and edge records (0x28 bytes at +0x280) from the
// values at +0x41C..+0x428, stores the largest corner distance at +0x3C4, then continues in 0x088AB45C. Argument: the object.
void func_088AD76C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x40u);
        const float a = float_at(rt, object + 0x41Cu);
        const float b = float_at(rt, object + 0x428u);
        const float c = float_at(rt, object + 0x420u);
        const float half_d = float_at(rt, object + 0x424u) * 0.5f;
        const float cb = psp_mul(b, c);
        const float ab = psp_mul(a, b);
        put_float(rt, object + 0x68u, a - ab);
        put_float(rt, object + 0xA8u, half_d - ab);
        put_float(rt, object + 0xACu, a);
        put_float(rt, object + 0xECu, ab - half_d);
        put_float(rt, object + 0xF0u, a);
        put_float(rt, object + 0x134u, a - ab);
        put_float(rt, object + 0x174u, -half_d);
        put_float(rt, object + 0x178u, cb - c);
        put_float(rt, object + 0x1B8u, cb - half_d);
        put_float(rt, object + 0x1BCu, -c);
        put_float(rt, object + 0x1FCu, half_d - cb);
        put_float(rt, object + 0x200u, -c);
        put_float(rt, object + 0x240u, half_d);
        put_float(rt, object + 0x244u, cb - c);
        put_float(rt, object + 0x64u, half_d);
        put_float(rt, object + 0x130u, -half_d);
        float largest = 0.0f;
        for (u32 index = 0u; index < 8u; ++index) {
            const u32 element = object + 0x60u + index * 0x44u;
            const u32 record = object + 0x280u + index * 0x28u;
            const u32 next = object + 0x60u + ((index + 1u) & 7u) * 0x44u;
            const float y = float_at(rt, element + 8u);
            const float x = float_at(rt, element + 4u);
            put_float(rt, element + 0x10u, y);
            put_float(rt, element + 0x0Cu, x);
            const float length_squared = call_float(rt, ctx, 0x08B4A708u, {element + 0x0Cu});
            call(rt, ctx, 0x08B4A560u, {element + 0x0Cu}, {1.0f / std::sqrt(length_squared)});
            put(rt, element + 0x44u, 0xFFFFFFFFu);
            put(rt, element + 0x24u, 0u);
            put(rt, element + 0x38u, 0u);
            put(rt, element + 0x40u, 0u);
            put8(rt, element + 0x3Cu, 0u);
            put8(rt, record + 0x20u, 0u);
            put(rt, record + 4u, word(rt, element + 4u));
            put(rt, record + 8u, word(rt, element + 8u));
            put(rt, record + 0x0Cu, word(rt, next + 4u));
            put(rt, record + 0x10u, word(rt, next + 8u));
            const float dx = float_at(rt, next + 4u) - float_at(rt, element + 4u);
            const float dy = float_at(rt, next + 8u) - float_at(rt, element + 8u);
            put_float(rt, record + 0x14u, dy);
            put_float(rt, record + 0x18u, -dx);
            const float edge_squared = call_float(rt, ctx, 0x08B4A708u, {record + 0x14u});
            call(rt, ctx, 0x08B4A560u, {record + 0x14u}, {1.0f / std::sqrt(edge_squared)});
            const float cross = psp_mul(-float_at(rt, record + 0x14u), float_at(rt, element + 4u)) -
                                psp_mul(float_at(rt, record + 0x18u), float_at(rt, element + 8u));
            put_float(rt, record + 0x1Cu, cross);
            const float side = call_float(rt, ctx, 0x08B4A708u, {element + 4u});
            if (largest < side) largest = side;
        }
        put8(rt, object + 0x43Eu, 1u);
        put8(rt, object + 0x438u, 0u);
        put_float(rt, object + 0x3C4u, std::sqrt(largest));
        give(ctx, 1u);
    }
    tail_call(ctx, 0x088AB45Cu, {object});
}

} // namespace st_088ACA78
} // namespace gt::game

GT_DECOMP(0x088AD680u, gt::game::st_088ACA78::func_088AD680, gt::ReturnKind::Word);
GT_DECOMP(0x088AD76Cu, gt::game::st_088ACA78::func_088AD76C, gt::ReturnKind::Word);
