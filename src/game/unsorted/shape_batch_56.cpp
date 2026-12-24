// shape_batch_56: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_56 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace


// float->int as trunc.w.s does it.
[[maybe_unused]] s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// Copies 12 words from the object's +0x94 field block into the output.
void func_08C5A034(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = word(rt, ctx.gpr[4] + 0x8u);
    const u32 out = ctx.gpr[5];
    for (u32 offset = 0x0u; offset <= 0x2Cu; offset += 0x4u) put(rt, out + offset, word(rt, source + 0x94u + offset));
}

// Writes a 4x4 matrix derived from a quaternion (x, y, z, w) to the output.
void func_08B4B3F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 q = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float x = float_at(rt, q + 0x0u);
    const float y = float_at(rt, q + 0x4u);
    const float z = float_at(rt, q + 0x8u);
    const float w = float_at(rt, q + 0xCu);
    const float x2 = x + x;
    const float y2 = y + y;
    const float z2 = z + z;
    const float xx = psp_mul(x, x2);
    const float yy = psp_mul(y, y2);
    const float zz = psp_mul(z, z2);
    const float xw = psp_mul(x2, w);
    const float wy = psp_mul(w, y2);
    const float xy = psp_mul(x2, y);
    const float wz = psp_mul(w, z2);
    const float xz = psp_mul(x2, z);
    const float yz = psp_mul(z, y2);
    const float one = std::bit_cast<float>(0x3F800000u);
    put_float(rt, out + 0x2Cu, ctx.fpr[14]);
    put_float(rt, out + 0x0u, one - yy - zz);
    put_float(rt, out + 0x4u, xy - wz);
    put_float(rt, out + 0x8u, xz + wy);
    put_float(rt, out + 0xCu, ctx.fpr[12]);
    put_float(rt, out + 0x10u, xy + wz);
    put_float(rt, out + 0x14u, one - zz - xx);
    put_float(rt, out + 0x18u, yz - xw);
    put_float(rt, out + 0x1Cu, ctx.fpr[13]);
    put_float(rt, out + 0x20u, xz - wy);
    put_float(rt, out + 0x24u, xw + yz);
    put_float(rt, out + 0x28u, one - xx - yy);
}

// Clamps two floats to [c1, c2], scales by c3 and calls 0x08AE22E8 with the truncated values.
void func_08AE24B0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), ctx.gpr[31]);
    const float highest = float_at(rt, 0x08CB6114u);
    const float lowest = float_at(rt, 0x08CB6118u);
    const float scale = float_at(rt, 0x08CB611Cu);
    // A NaN fails the first comparison, so it becomes the highest value.
    const auto clamped = [&](float value) {
        if (!(value < highest)) return highest;
        return value < lowest ? lowest : value;
    };
    const float second = psp_mul(clamped(ctx.fpr[13]), scale);
    const float first = psp_mul(clamped(ctx.fpr[12]), scale);
    call(rt, ctx, 0x08AE22E8u, {ctx.gpr[4], static_cast<u32>(trunc_w_s(first)), static_cast<u32>(trunc_w_s(second))});
    ctx.gpr[31] = word(rt, frame.at(0x0u));
}

// Thunk that tail-calls 0x08BAE598 with a0 - 4.
void func_08BAE590(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08BAE598u, {ctx.gpr[4] - 0x4u});
}

} // namespace shape_batch_56
} // namespace gt::game

#define SHAPE56(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_56::name, gt::ReturnKind::kind)

SHAPE56(0x08C5A034u, func_08C5A034, Void);
SHAPE56(0x08B4B3F4u, func_08B4B3F4, Void);
SHAPE56(0x08AE24B0u, func_08AE24B0, Void);
SHAPE56(0x08BAE590u, func_08BAE590, Void);
