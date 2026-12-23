// Structured rewrites of functions from 088A2B1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A2B1C {

using namespace gt::game::structured;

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
    const float step = float_at(rt, q + 0x4F4u) * float_at(rt, r + 0x34u);
    put_float(rt, sub + 0x34u, target);
    float value = original;
    if (original < target) {
        value = original + step;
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
    const float damped = difference * difference * float_of(0x3A83126Fu);
    const float next = 0.0f < difference ? value - damped : value + damped;
    const float result = next + original;
    put_float(rt, sub + 4u, next);
    put_float(rt, sub + 0x24u, result);
    give(ctx, q);
    give_float(ctx, result);
}

// a0 = self: resets the record at self[0x24]: +0xA8 = 1.0, +0x34 and +0x24 = float at self[8]+0x520, zero words at
// +0x28/+0x2C/+0x30, zero bytes at +0x95 and +0x3A. v0 ends as the record pointer.
void func_088BCA5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self + 8u);
    const u32 record = word(rt, self + 0x24u);
    const float value = float_at(rt, table + 0x520u);
    put_float(rt, record + 0xA8u, 1.0f);
    put_float(rt, record + 0x34u, value);
    put8(rt, record + 0x95u, 0u);
    put_float(rt, record + 0x24u, value);
    put(rt, record + 0x28u, 0u);
    put(rt, record + 0x2Cu, 0u);
    put(rt, record + 0x30u, 0u);
    put8(rt, record + 0x3Au, 0u);
    give(ctx, record);
}

} // namespace st_088A2B1C
} // namespace gt::game

GT_DECOMP(0x088BC000u, gt::game::st_088A2B1C::func_088BC000, gt::ReturnKind::Word);
GT_DECOMP(0x088BCA5Cu, gt::game::st_088A2B1C::func_088BCA5C, gt::ReturnKind::Word);
