// Structured rewrites of functions from 088AD76C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AD76C {

using namespace gt::game::structured;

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
        const float cb = b * c;
        const float ab = a * b;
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

// Copies a transformed set of floats from the source at word(a1+4) into self: +0x28/+0x2C/+0x30 = (+0x10, +0x18, -+0x14),
// +0x34/+0x38/+0x3C = (-+0x28, -+0x30, +0x2C), +0x40/+0x44/+0x48 = (+0x1C, +0x24, -+0x20), +0x64..+0x6C = (+0x6CC, +0x6D4,
// -+0x6D0). Returns the source pointer in v0 and -source[0x6D0] in f0.
void func_088B5534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source_slot = argument(ctx, 1);
    const u32 source = word(rt, source_slot + 4u);
    put_float(rt, self + 0x28u, float_at(rt, source + 0x10u));
    put_float(rt, self + 0x2Cu, float_at(rt, source + 0x18u));
    put_float(rt, self + 0x30u, -float_at(rt, source + 0x14u));
    put_float(rt, self + 0x34u, -float_at(rt, source + 0x28u));
    put_float(rt, self + 0x38u, -float_at(rt, source + 0x30u));
    put_float(rt, self + 0x3Cu, float_at(rt, source + 0x2Cu));
    put_float(rt, self + 0x40u, float_at(rt, source + 0x1Cu));
    put_float(rt, self + 0x44u, float_at(rt, source + 0x24u));
    put_float(rt, self + 0x48u, -float_at(rt, source + 0x20u));
    put_float(rt, self + 0x64u, float_at(rt, source + 0x6CCu));
    put_float(rt, self + 0x68u, float_at(rt, source + 0x6D4u));
    const float last = -float_at(rt, source + 0x6D0u);
    put_float(rt, self + 0x6Cu, last);
    give_float(ctx, last);
    give(ctx, source);
}

// Scales the source vector at word(a1) into self: +0x4C = 0.5 * (+8), +0x50 = 0.9 * (+0xC), +0x54 = (+0),
// +0x58 = 0.5 * (+8), +0x5C = 0.1 * (+0xC), +0x60 = (+4). Then tail-calls 0x088B5534(self, a1).
void func_088B55EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source_slot = argument(ctx, 1);
    const u32 source = word(rt, source_slot);
    put_float(rt, self + 0x4Cu, float_at(rt, source + 0x8u) * 0.5f);
    put_float(rt, self + 0x50u, float_at(rt, source + 0xCu) * 0.9f);
    put_float(rt, self + 0x54u, float_at(rt, source + 0x0u));
    put_float(rt, self + 0x58u, float_at(rt, source + 0x8u) * 0.5f);
    put_float(rt, self + 0x5Cu, float_at(rt, source + 0xCu) * 0.1f);
    put_float(rt, self + 0x60u, float_at(rt, source + 0x4u));
    tail_call(ctx, 0x088B5534u, {self, source_slot});
}

} // namespace st_088AD76C
} // namespace gt::game

GT_DECOMP(0x088AD76Cu, gt::game::st_088AD76C::func_088AD76C, gt::ReturnKind::Word);
GT_DECOMP(0x088B5534u, gt::game::st_088AD76C::func_088B5534, gt::ReturnKind::Word);
GT_DECOMP(0x088B55ECu, gt::game::st_088AD76C::func_088B55EC, gt::ReturnKind::Word);
