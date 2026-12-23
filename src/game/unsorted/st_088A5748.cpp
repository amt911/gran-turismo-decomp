// Structured rewrites of functions from 088A5748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A5748 {

using namespace gt::game::structured;

// Releases the object held at self + 0x4C0: 0x0892FBE0 on it, then its second virtual function if it is still there, and clears the field.
void func_088A5748(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 0x4C0u);
    give(ctx, object);
    if (object == 0u) return;
    call(rt, ctx, 0x0892FBE0u, {object});
    const u32 current = word(rt, self + 0x4C0u);
    give(ctx, current);
    if (current != 0u) {
        const u32 table = word(rt, current);
        const u32 method = word(rt, table + 4u);
        give(ctx, table);  // v0 holds the table, not the target, when the method starts
        call(rt, ctx, method, {current});
    }
    put(rt, self + 0x4C0u, 0u);
}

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
    call(rt, ctx, 0x08B4D0C8u, {quad});
    call(rt, ctx, 0x08B4AD90u, {turned, quad, pair});
    u32 index = word(rt, object + 0x3E8u);
    const float projected = call_float(rt, ctx, 0x08B4ABECu, {object + 0x284u + index * 40u, turned});
    const float divisor = float_at(rt, object + 0x430u);
    index = word(rt, object + 0x3E8u);
    float term = psp_mul(projected, -1.0f / divisor);
    call(rt, ctx, 0x088AB868u, {pushed, vector, object + 0x284u + index * 40u});
    const float inverse = 1.0f / float_at(rt, object + 0x42Cu);
    term = psp_mul(term, call_float(rt, ctx, 0x08B4ABCCu, {pushed, pair}));
    const float denominator = inverse + term;
    float factor = 0.0f;
    if (denominator != 0.0f) {
        const float along = call_float(rt, ctx, 0x08B4ABCCu, {record, pair}, {0.0f});
        factor = psp_mul(-(constant + 1.0f), along) / denominator;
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
    give(ctx, index << 5);  // the last thing the original left in v0
}

} // namespace st_088A5748
} // namespace gt::game

GT_DECOMP(0x088A5748u, gt::game::st_088A5748::func_088A5748, gt::ReturnKind::Word);
GT_DECOMP(0x088AD4C4u, gt::game::st_088A5748::func_088AD4C4, gt::ReturnKind::Word);
