// Structured rewrites of functions from 08B4AB04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4AB04_r2151 {

using namespace gt::game::structured;

// Rotates the four-float vector `input` by the quaternion's matrix into `out`; the fourth float is copied.
void func_08B4B4A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    const float qx = float_at(rt, quaternion);
    const float qy = float_at(rt, quaternion + 4u);
    const float qz = float_at(rt, quaternion + 8u);
    const float qw = float_at(rt, quaternion + 0xCu);
    const float ix = float_at(rt, input);
    const float iy = float_at(rt, input + 4u);
    const float iz = float_at(rt, input + 8u);
    const float xx = qx * qx, yy = qy * qy, zz = qz * qz;
    const float xy = qx * qy, xz = qx * qz, yz = qy * qz;
    const float wx = qw * qx, wy = qw * qy, wz = qw * qz;
    const float m00 = 0.5f - yy - zz;
    const float m01 = xy - wz;
    const float m02 = xz + wy;
    put_float(rt, out, ((m00 * ix + m01 * iy) + m02 * iz) * 2.0f);
    const float m10 = xy + wz;
    const float m11 = 0.5f - xx - zz;
    const float m12 = yz - wx;
    put_float(rt, out + 4u, ((m10 * ix + m11 * iy) + m12 * iz) * 2.0f);
    const float m20 = xz - wy;
    const float m21 = yz + wx;
    const float m22 = 0.5f - xx - yy;
    put_float(rt, out + 8u, ((m20 * ix + m21 * iy) + m22 * iz) * 2.0f);
    put_float(rt, out + 0xCu, float_at(rt, input + 0xCu));
}

// Allocates (0x08B59AC8) unit * (width rounded up to 64) * height bytes, unit 4 for kind 3 else 2, and describes it in the
// object (a0 = object, a1 = width, a2 = height, a3 = kind). Returns 1 when the block was allocated, else 0.
void func_08B52870(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 width = argument(ctx, 1);
    const u32 height = argument(ctx, 2);
    const u32 kind = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 unit = kind == 3u ? 4u : 2u;
    const u32 stride = (width + 0x3Fu) & ~0x3Fu;
    const u32 block = call(rt, ctx, 0x08B59AC8u, {unit * stride * height, stride, height, kind ^ 3u});
    put(rt, object, block);
    u32 allocated = 0u;
    if (block != 0u) {
        put(rt, object + 0x1Cu, height);
        allocated = 1u;
        put(rt, object + 4u, kind);
        put(rt, object + 0x18u, width);
        put(rt, object + 8u, width);
        put(rt, object + 0xCu, height);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
    }
    give(ctx, allocated);
}

// Looks up `value` (index 0x08B5C2B0(value)) in the table at *(state + 4), bounded by the count at state + 8 minus one;
// a zero or out-of-range entry goes to the non-returning report 0x08B5AFDC(0x08CB57AC). Otherwise tail-calls
// 0x08B5D3DC(out, value, entry) after closing the frame.
void func_08B5D6B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), state = argument(ctx, 1), value = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 index = call(rt, ctx, 0x08B5C2B0u, {value});
        const u32 last = word(rt, state + 8u) - 1u;
        if (index > last) {
            give(ctx, 0x08CB57ACu);
            call(rt, ctx, 0x08B5AFDCu, {0x08CB57ACu});
            return;
        }
        const u32 entry = word(rt, word(rt, state + 4u) + index * 4u);
        if (entry == 0u) {
            give(ctx, 0x08CB57ACu);
            call(rt, ctx, 0x08B5AFDCu, {0x08CB57ACu});
            return;
        }
        give(ctx, entry);
        tail_call(ctx, 0x08B5D3DCu, {out, value, entry});
    }
}

} // namespace st_08B4AB04_r2151
} // namespace gt::game

GT_DECOMP(0x08B4B4A0u, gt::game::st_08B4AB04_r2151::func_08B4B4A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B52870u, gt::game::st_08B4AB04_r2151::func_08B52870, gt::ReturnKind::Word);
GT_DECOMP(0x08B5D6B0u, gt::game::st_08B4AB04_r2151::func_08B5D6B0, gt::ReturnKind::Word);
