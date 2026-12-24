// Structured rewrites of functions from 088ACFD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088ACFD8 {

using namespace gt::game::structured;

// Slice through the plane set by the +0x42C / +0x430 scales of a0 and of the third matrix (t0); a2 and a3 are the two other
// matrices. Writes the resulting point (two floats) to a1 and returns the interpolation ratio.
void func_088ACFD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 matrix_a = argument(ctx, 2);
    const u32 matrix_b = argument(ctx, 3);
    const u32 other = argument(ctx, 4);
    GuestFrame frame(ctx, 0xF0u);
    const u32 band = self + 0x3F0u;
    const u32 entries_a = self + 0x294u;
    const u32 entries_b = other + 0x284u;
    const float bend = float_at(rt, 0x08CDD10Cu);
    call(rt, ctx, 0x08B4D080u, {frame.at(0x88u), matrix_b});
    call(rt, ctx, 0x08B4AD90u, {frame.at(0x40u), matrix_a, entries_a + word(rt, self + 0x3CCu) * 0x28u});
    call(rt, ctx, 0x088AB868u, {frame.at(0x50u), matrix_a, band});
    put_float(rt, frame.at(0x30u), float_at(rt, frame.at(0x50u)));
    put_float(rt, frame.at(0x34u), float_at(rt, frame.at(0x54u)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0x30u)}, {float_at(rt, self + 0x48u)});
    put_float(rt, frame.at(0x3Cu), float_at(rt, self + 0x40u));
    put_float(rt, frame.at(0x38u), float_at(rt, self + 0x3Cu));
    call(rt, ctx, 0x08B4AC30u, {frame.at(0x38u), frame.at(0x38u), frame.at(0x30u)});
    const float edge_x = float_at(rt, frame.at(0x38u));
    const u32 index = word(rt, self + 0x3D0u);
    const float edge_y = float_at(rt, frame.at(0x3Cu));
    call(rt, ctx, 0x088AB868u, {frame.at(0x58u), matrix_b, entries_b + index * 0x28u});
    put_float(rt, frame.at(0x20u), float_at(rt, frame.at(0x58u)));
    put_float(rt, frame.at(0x24u), float_at(rt, frame.at(0x5Cu)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0x20u)}, {float_at(rt, other + 0x48u)});
    put_float(rt, frame.at(0x28u), float_at(rt, other + 0x3Cu));
    put_float(rt, frame.at(0x2Cu), float_at(rt, other + 0x40u));
    call(rt, ctx, 0x08B4AC30u, {frame.at(0x28u), frame.at(0x28u), frame.at(0x20u)});
    put_float(rt, frame.at(0x4Cu), float_at(rt, frame.at(0x2Cu)));
    put_float(rt, frame.at(0x48u), float_at(rt, frame.at(0x28u)));
    const float dot_a = call_float(rt, ctx, 0x08B4ABECu, {band, entries_a + word(rt, self + 0x3CCu) * 0x28u});
    const float weight_a = psp_mul(dot_a, -1.0f / float_at(rt, self + 0x430u));
    call(rt, ctx, 0x088AB868u, {frame.at(0x60u), matrix_a, band});
    call(rt, ctx, 0x08B4AD90u, {frame.at(0x68u), frame.at(0x88u), frame.at(0x40u)});
    const float dot_b =
        call_float(rt, ctx, 0x08B4ABECu, {entries_b + word(rt, self + 0x3D0u) * 0x28u, frame.at(0x68u)});
    const float weight_b = psp_mul(dot_b, -1.0f / float_at(rt, other + 0x430u));
    call(rt, ctx, 0x088AB868u, {frame.at(0x70u), matrix_b, entries_b + word(rt, self + 0x3D0u) * 0x28u});
    put_float(rt, frame.at(0x10u), float_at(rt, frame.at(0x60u)));
    put_float(rt, frame.at(0x14u), float_at(rt, frame.at(0x64u)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0x10u)}, {weight_a});
    put_float(rt, frame.at(8u), float_at(rt, frame.at(0x70u)));
    put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x74u)));
    call(rt, ctx, 0x08B4A560u, {frame.at(8u)}, {weight_b});
    put_float(rt, frame.at(0x18u), float_at(rt, frame.at(0x10u)));
    put_float(rt, frame.at(0x1Cu), float_at(rt, frame.at(0x14u)));
    call(rt, ctx, 0x08B4AC0Cu, {frame.at(0x18u), frame.at(0x18u), frame.at(8u)});
    const float inverse_a = 1.0f / float_at(rt, self + 0x42Cu);
    const float inverse_b = 1.0f / float_at(rt, other + 0x42Cu);
    put_float(rt, frame.at(0x7Cu), float_at(rt, frame.at(0x1Cu)));
    put_float(rt, frame.at(0x78u), float_at(rt, frame.at(0x18u)));
    const float inverse_sum = inverse_a + inverse_b;
    const float coupling = call_float(rt, ctx, 0x08B4ABCCu, {frame.at(0x78u), frame.at(0x40u)});
    const float total = inverse_sum + coupling;
    put_float(rt, frame.at(0x80u), edge_x);
    put_float(rt, frame.at(0x84u), edge_y);
    call(rt, ctx, 0x08B4AC30u, {frame.at(0x80u), frame.at(0x80u), frame.at(0x48u)});
    float ratio = 0.0f;
    if (total != 0.0f) {
        const float along = call_float(rt, ctx, 0x08B4ABCCu, {frame.at(0x80u), frame.at(0x40u)});
        ratio = psp_mul(-(bend + 1.0f), along) / total;
    }
    put_float(rt, frame.at(0u), float_at(rt, frame.at(0x40u)));
    put_float(rt, frame.at(4u), float_at(rt, frame.at(0x44u)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0u)}, {ratio});
    put_float(rt, out + 4u, float_at(rt, frame.at(4u)));
    put_float(rt, out, float_at(rt, frame.at(0u)));
    give_float(ctx, ratio);
}

} // namespace st_088ACFD8
} // namespace gt::game

GT_DECOMP(0x088ACFD8u, gt::game::st_088ACFD8::func_088ACFD8, gt::ReturnKind::Float);
