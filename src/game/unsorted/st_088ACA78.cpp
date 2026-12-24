// Structured rewrites of functions from 088ACA78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088ACA78 {

using namespace gt::game::structured;

// Writes to out (argument 3) a capped, speed-scaled 3D direction from the second point to the first point scaled by the
// projection ratio; the third component is the negated float at object+0x44. Arguments: object, first, second, out.
void func_088ACA78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 out = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float length_squared = call_float(rt, ctx, 0x08B4A708u, {first});
    float ratio = 0.0f;
    if (length_squared != 0.0f) ratio = call_float(rt, ctx, 0x08B4ABCCu, {second, first}) / length_squared;
    const float scaled_y = psp_mul(ratio, float_at(rt, first + 4u));
    const float scaled_x = psp_mul(ratio, float_at(rt, first));
    const float dy = scaled_y - float_at(rt, second + 4u);
    const float dx = scaled_x - float_at(rt, second);
    const float dz = -float_at(rt, object + 0x44u);
    const float speed_root = std::sqrt(length_squared);
    const float squared = dx * dx + dy * dy + dz * dz;
    if (squared == 0.0f) {
        put_float(rt, out + 8u, 0.0f);
        put_float(rt, out, 0.0f);
        put_float(rt, out + 4u, 0.0f);
        return;
    }
    const float inverse = 1.0f / std::sqrt(squared);
    const float gain = psp_mul(speed_root, float_at(rt, 0x08CDD100u));
    const float cap = float_at(rt, object + 0x42Cu);
    float scale = psp_mul(inverse, gain);
    if (cap < scale) scale = cap;
    put_float(rt, out + 8u, psp_mul(scale, dz));
    put_float(rt, out, psp_mul(scale, dx));
    put_float(rt, out + 4u, psp_mul(scale, dy));
    give(ctx, 0x08CE0000u);
}

// a0 = self, a1 = an argument of 0x08B4AD90, a2/a3 = two vectors. Builds the vectors at self + 8 and at a3 + 8 from
// the record at +0x3D0 of self (0x08B4AD90, 0x08B4AC30, 0x08B4AC0C), measures the record at +0x3CC of self with
// 0x08B4ABCC and adds its +0x29C; when that total is above zero, runs 0x08B4A560 on the -0.5 scaled total and
// applies it to both vectors. v0 is the address of self's record (self + index * 0x28) unless a later call changes it.
void func_088ACBA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_argument = argument(ctx, 1);
    const u32 vector_a = argument(ctx, 2);
    const u32 vector_b = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 index = word(rt, self + 0x3D0u);
    call(rt, ctx, 0x08B4AD90u, {frame.at(0x20u), vector_a, vector_b + index * 0x28u + 0x284u});
    put_float(rt, frame.at(0u), float_at(rt, vector_b + 8u));
    put_float(rt, frame.at(4u), float_at(rt, vector_b + 0xCu));
    call(rt, ctx, 0x08B4AC30u, {frame.at(0u), frame.at(0u), self + 8u});
    put_float(rt, frame.at(8u), float_at(rt, frame.at(0u)));
    put_float(rt, frame.at(0xCu), float_at(rt, frame.at(4u)));
    call(rt, ctx, 0x08B4AC0Cu, {frame.at(8u), frame.at(8u), frame.at(0x20u)});
    const u32 other = word(rt, self + 0x3CCu);
    put_float(rt, frame.at(0x14u), float_at(rt, frame.at(0xCu)));
    put_float(rt, frame.at(0x10u), float_at(rt, frame.at(8u)));
    call(rt, ctx, 0x08B4AD90u, {frame.at(0x18u), first_argument, self + other * 0x28u + 0x294u});
    const float measured = call_float(rt, ctx, 0x08B4ABCCu, {frame.at(0x18u), frame.at(0x10u)});
    const u32 other_index = word(rt, self + 0x3CCu);
    const float total = measured + float_at(rt, self + other_index * 0x28u + 0x29Cu);
    const float scale = -total * 0.5f;
    give(ctx, self + other_index * 0x28u);
    if (total <= 0.0f) return;  // NaN goes on
    put_float(rt, frame.at(0x28u), float_at(rt, frame.at(0x18u)));
    put_float(rt, frame.at(0x2Cu), float_at(rt, frame.at(0x1Cu)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0x28u)}, {scale});
    call(rt, ctx, 0x08B4AC0Cu, {vector_b + 8u, vector_b + 8u, frame.at(0x28u)});
    call(rt, ctx, 0x08B4AC30u, {self + 8u, self + 8u, frame.at(0x28u)});
}

// Two-sided slice through the plane defined by the object's (a0) +0x42C / +0x430 scales and the matrices a2, a3 and t0:
// builds the endpoints, the direction and the intersection ratio and writes the resulting point to a1 (two floats);
// returns the ratio in f0.
void func_088ACFD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 matrix_a = argument(ctx, 2);
    const u32 matrix_b = argument(ctx, 3);
    const u32 matrix_c = argument(ctx, 4);
    GuestFrame frame(ctx, 0xF0u);
    const u32 band = self + 0x3F0u;
    const u32 entries_a = self + 0x294u;
    const u32 entries_b = matrix_c + 0x284u;
    const float bend = float_at(rt, 0x08CDD10Cu);
    call(rt, ctx, 0x08B4D080u, {frame.at(0x88u), matrix_b});
    call(rt, ctx, 0x08B4AD90u, {frame.at(0x40u), matrix_a, entries_a + word(rt, self + 0x3CCu) * 0x28u});
    call(rt, ctx, 0x088AB868u, {frame.at(0x50u), matrix_a, band});
    put_float(rt, frame.at(0x30u), float_at(rt, frame.at(0x50u)));
    put_float(rt, frame.at(0x34u), float_at(rt, frame.at(0x54u)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0x30u)}, {float_at(rt, self + 0x48u)});
    put_float(rt, frame.at(0x38u), float_at(rt, self + 0x3Cu));
    put_float(rt, frame.at(0x3Cu), float_at(rt, self + 0x40u));
    call(rt, ctx, 0x08B4AC30u, {frame.at(0x38u), frame.at(0x38u), frame.at(0x30u)});
    const float edge_a = float_at(rt, frame.at(0x38u));
    const float edge_b = float_at(rt, frame.at(0x3Cu));
    call(rt, ctx, 0x088AB868u, {frame.at(0x58u), matrix_b, entries_b + word(rt, self + 0x3D0u) * 0x28u});
    put_float(rt, frame.at(0x20u), float_at(rt, frame.at(0x58u)));
    put_float(rt, frame.at(0x24u), float_at(rt, frame.at(0x5Cu)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0x20u)}, {float_at(rt, matrix_c + 0x48u)});
    put_float(rt, frame.at(0x28u), float_at(rt, matrix_c + 0x3Cu));
    put_float(rt, frame.at(0x2Cu), float_at(rt, matrix_c + 0x40u));
    call(rt, ctx, 0x08B4AC30u, {frame.at(0x28u), frame.at(0x28u), frame.at(0x20u)});
    put_float(rt, frame.at(0x48u), float_at(rt, frame.at(0x28u)));
    put_float(rt, frame.at(0x4Cu), float_at(rt, frame.at(0x2Cu)));
    const float scaled_a = call_float(rt, ctx, 0x08B4ABECu, {band, entries_a + word(rt, self + 0x3CCu) * 0x28u});
    const float weight_a = psp_mul(scaled_a, -1.0f / float_at(rt, self + 0x430u));
    call(rt, ctx, 0x088AB868u, {frame.at(0x60u), matrix_a, band});
    call(rt, ctx, 0x08B4AD90u, {frame.at(0x68u), frame.at(0x88u), frame.at(0x40u)});
    const float scaled_b = call_float(rt, ctx, 0x08B4ABECu, {entries_b + word(rt, self + 0x3D0u) * 0x28u, frame.at(0x68u)});
    const float weight_b = psp_mul(scaled_b, -1.0f / float_at(rt, matrix_c + 0x430u));
    const u32 index_b = word(rt, self + 0x3D0u);
    give(ctx, index_b * 32u);  // left in v0 if no later callee writes it
    call(rt, ctx, 0x088AB868u, {frame.at(0x70u), matrix_b, entries_b + index_b * 0x28u});
    put_float(rt, frame.at(0x10u), float_at(rt, frame.at(0x60u)));
    put_float(rt, frame.at(0x14u), float_at(rt, frame.at(0x64u)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0x10u)}, {weight_a});
    put_float(rt, frame.at(8u), float_at(rt, frame.at(0x70u)));
    put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x74u)));
    call(rt, ctx, 0x08B4A560u, {frame.at(8u)}, {weight_b});
    put_float(rt, frame.at(0x18u), float_at(rt, frame.at(0x10u)));
    put_float(rt, frame.at(0x1Cu), float_at(rt, frame.at(0x14u)));
    call(rt, ctx, 0x08B4AC0Cu, {frame.at(0x18u), frame.at(0x18u), frame.at(8u)});
    put_float(rt, frame.at(0x7Cu), float_at(rt, frame.at(0x1Cu)));
    put_float(rt, frame.at(0x78u), float_at(rt, frame.at(0x18u)));
    const float scaled = call_float(rt, ctx, 0x08B4ABCCu, {frame.at(0x78u), frame.at(0x40u)});
    const float sum = 1.0f / float_at(rt, self + 0x42Cu) + 1.0f / float_at(rt, matrix_c + 0x42Cu);
    put_float(rt, frame.at(0x80u), edge_a);
    put_float(rt, frame.at(0x84u), edge_b);
    const float total = sum + scaled;
    call(rt, ctx, 0x08B4AC30u, {frame.at(0x80u), frame.at(0x80u), frame.at(0x48u)});
    float ratio = 0.0f;
    if (total != 0.0f) {  // NaN divides too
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

} // namespace st_088ACA78
} // namespace gt::game

GT_DECOMP(0x088ACA78u, gt::game::st_088ACA78::func_088ACA78, gt::ReturnKind::Word);
GT_DECOMP(0x088ACBA0u, gt::game::st_088ACA78::func_088ACBA0, gt::ReturnKind::Word);
GT_DECOMP(0x088ACFD8u, gt::game::st_088ACA78::func_088ACFD8, gt::ReturnKind::Float);
