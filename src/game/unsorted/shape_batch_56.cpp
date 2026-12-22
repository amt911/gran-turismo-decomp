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
    const float xx = x * x2;
    const float yy = y * y2;
    const float zz = z * z2;
    const float zw = x2 * w;
    const float wy = w * y2;
    const float xy = x2 * y;
    const float wz = w * z2;
    const float xz = x2 * z;
    const float yz = y * z2;
    const float one = std::bit_cast<float>(0x3F800000u);
    const float a = one - xx;
    const float b = one - yy;
    const float c = one - zz;
    const float m10 = xy + wy;
    const float m21 = zw + yz;
    put_float(rt, out + 0x2Cu, ctx.fpr[14]);
    put_float(rt, out + 0x0u, c - xx);
    put_float(rt, out + 0x4u, xy - wy);
    put_float(rt, out + 0x8u, xz + wz);
    put_float(rt, out + 0xCu, ctx.fpr[12]);
    put_float(rt, out + 0x10u, m10);
    put_float(rt, out + 0x14u, a - xx);
    put_float(rt, out + 0x18u, xz - wz);
    put_float(rt, out + 0x1Cu, ctx.fpr[13]);
    put_float(rt, out + 0x20u, c - yy);
    put_float(rt, out + 0x24u, m21);
    put_float(rt, out + 0x28u, b - yy);
    ctx.gpr[2] = out;
}

// Clamps two floats to [c1, c2], scales by c3 and calls 0x08AE22E8 with the truncated values.
void func_08AE24B0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), ctx.gpr[31]);
    const float low = float_at(rt, 0x08CB6114u);
    const float high = float_at(rt, 0x08CB6118u);
    const float scale = float_at(rt, 0x08CB611Cu);
    float f12 = ctx.fpr[12];
    float f13 = ctx.fpr[13];
    if (f12 < low) {
        f12 = low;
    } else if (f12 < high) {
        // keep
    } else {
        f12 = high;
    }
    if (f13 < low) {
        f13 = low;
    } else if (f13 < high) {
        // keep
    } else {
        f13 = high;
    }
    const float scaled = f13 * scale;
    const float scaled2 = f12 * scale;
    const s32 a1 = trunc_w_s(scaled2);
    const s32 a2 = trunc_w_s(scaled);
    ctx.gpr[5] = static_cast<u32>(a1);
    ctx.gpr[6] = static_cast<u32>(a2);
    call(rt, ctx, 0x08AE22E8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6]});
    ctx.gpr[31] = word(rt, frame.at(0x0u));
}

// Thunk that tail-calls 0x08BAE598 with a0 - 4.
void func_08BAE590(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    gt::tail_call(ctx, 0x08BAE598u, {ctx.gpr[4] - 0x4u});
}

// Destroys the arrays of objects at +0x114 and +0x114, then sets the base vtables.
void func_08BAE598(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), ctx.gpr[20]);
    put(rt, frame.at(0xCu), ctx.gpr[19]);
    put(rt, frame.at(0x14u), ctx.gpr[31]);
    put(rt, frame.at(0x8u), ctx.gpr[18]);
    put(rt, frame.at(0x4u), ctx.gpr[17]);
    put(rt, frame.at(0x0u), ctx.gpr[16]);
    put(rt, self + 0x0u, 0x08CC2CB8u);
    put(rt, self + 0x4u, 0x08CC2DDCu);
    const u32 arr1 = self + 0x114u;
    if (arr1 != 0u) {
        const u32 end1 = self + 0x144u;
        if (arr1 != end1) {
            u32 s1 = end1;
            u32 s0 = self + 0x138u;
            u32 count = 4u;
            do {
                const u32 obj = word(rt, s0);
                s1 -= 0xCu;
                --count;
                const u32 method = word(rt, obj);
                call_indirect(rt, ctx, method, {s1});
                s0 -= 0xCu;
            } while (count != 0u);
        }
    }
    const u32 arr2 = self + 0xA4u;
    if (arr2 != 0u) {
        if (arr2 != arr1) {
            u32 s1 = arr1;
            u32 s0 = self + 0xF8u;
            u32 count = 4u;
            do {
                const u32 obj = word(rt, s0);
                s1 -= 0x1Cu;
                --count;
                const u32 method = word(rt, obj);
                call_indirect(rt, ctx, method, {s1});
                s0 -= 0x1Cu;
            } while (count != 0u);
        }
    }
    put(rt, self + 0x0u, 0x08CBF428u);
    put(rt, self + 0x4u, 0x08CC16A0u);
    ctx.gpr[31] = word(rt, frame.at(0x14u));
    ctx.gpr[20] = word(rt, frame.at(0x10u));
    ctx.gpr[19] = word(rt, frame.at(0xCu));
    ctx.gpr[18] = word(rt, frame.at(0x8u));
    ctx.gpr[17] = word(rt, frame.at(0x4u));
    ctx.gpr[16] = word(rt, frame.at(0x0u));
}

} // namespace shape_batch_56
} // namespace gt::game

#define SHAPE56(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_56::name, gt::ReturnKind::kind)

SHAPE56(0x08C5A034u, func_08C5A034, Void);
SHAPE56(0x08B4B3F4u, func_08B4B3F4, Void);
SHAPE56(0x08AE24B0u, func_08AE24B0, Void);
SHAPE56(0x08BAE590u, func_08BAE590, Void);
SHAPE56(0x08BAE598u, func_08BAE598, Void);
