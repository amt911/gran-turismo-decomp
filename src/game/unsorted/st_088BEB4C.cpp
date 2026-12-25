// Structured rewrites of functions from 088BEB4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BEB4C {

using namespace gt::game::structured;

namespace {

// The extents of the box at `matrix` (its 3x3 rotation part at +0x0C..+0x38), centered on (origin_x, origin_z).
struct BoxExtents_532 {
    float hi_x, lo_x, hi_z, lo_z;
};
static float larger_532(float a, float b) { return a < b ? b : a; }
static float smaller_532(float a, float b) { return a < b ? a : b; }
static BoxExtents_532 box_extents_532(Runtime &rt, u32 matrix, float origin_x, float origin_z) {
    const float m38 = -float_at(rt, matrix + 0x38u);
    const float m24 = float_at(rt, matrix + 0x24u);
    const float m0c = float_at(rt, matrix + 0x0Cu);
    const float m2c = float_at(rt, matrix + 0x2Cu);
    const float m18 = float_at(rt, matrix + 0x18u);
    const float m30 = -float_at(rt, matrix + 0x30u);
    const float m14 = float_at(rt, matrix + 0x14u);
    const float m20 = float_at(rt, matrix + 0x20u);
    const float p24_0c = m24 * m0c;
    const float p18_38 = m18 * m38;
    const float p2c_18 = m2c * m18;
    const float sum_b = p24_0c + p18_38;
    const float sum_a = p24_0c + p2c_18;
    const float p14_30 = m14 * m30;
    const float p0c_30 = m0c * m30;
    const float p2c_20 = m2c * m20;
    const float p24_14 = m24 * m14;
    const float p20_38 = m20 * m38;
    const float sum_h = p2c_20 + p14_30;
    const float sum_d = p2c_18 + p0c_30;
    const float sum_e = p24_14 + p20_38;
    const float sum_c = p18_38 + p0c_30;
    const float sum_g = p20_38 + p14_30;
    const float sum_f = p24_14 + p2c_20;
    BoxExtents_532 out;
    out.hi_x = larger_532(larger_532(sum_a, sum_b), larger_532(sum_c, sum_d)) + origin_x;
    out.lo_x = smaller_532(smaller_532(sum_a, sum_b), smaller_532(sum_c, sum_d)) + origin_x;
    out.hi_z = larger_532(larger_532(sum_f, sum_e), larger_532(sum_g, sum_h)) + origin_z;
    out.lo_z = smaller_532(smaller_532(sum_f, sum_e), smaller_532(sum_g, sum_h)) + origin_z;
    return out;
}

} // namespace

// Scale factor of the object `self` (a0) for `scale` (f12): asks 0x088BE9C4(self, frame.at(0)); when it answers 0 the
// scale is added to 0x088BB5C4(self->0x24, f(inner+0xE4), f(inner+0xF0)) with inner = self->0x14, otherwise
// 0x088BB5EC(self->0x24, frame.at(0)) is clamped to [-1, 1], multiplied by inner->0x28C and added to scale (min 0.1).
void func_088BEB4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 inner = word(rt, self + 0x14u);
    const u32 flag = call(rt, ctx, 0x088BE9C4u, {self, frame.at(0u)}, {scale});
    if (flag == 0u) {
        const float first = call_float(rt, ctx, 0x089468C0u, {inner + 0xE4u}, {scale});
        const float second = call_float(rt, ctx, 0x089468C0u, {inner + 0xF0u}, {scale});
        const float sum = call_float(rt, ctx, 0x088BB5C4u, {word(rt, self + 0x24u)}, {first, second});
        give_float(ctx, scale + sum);
        return;
    }
    const float value = call_float(rt, ctx, 0x088BB5ECu, {word(rt, self + 0x24u)}, {float_at(rt, frame.at(0u))});
    float clamped = value;
    if (clamped < -1.0f) clamped = -1.0f;
    else if (1.0f < clamped) clamped = 1.0f;
    float result = clamped * float_at(rt, inner + 0x28Cu) + scale;
    if (result < 0.1f) result = 0.1f;
    give_float(ctx, result);
}

// 0.01 times byte 0 of the 4-byte table entry (v0 from 0x088C49F0(self) + 4 * byte at record->0x96, record = self->0x18).
void func_088C4A40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 base = call(rt, ctx, 0x088C49F0u, {self});
    const u32 record = word(rt, self + 0x18u);
    const u32 value = u8_at(rt, base + u8_at(rt, record + 0x96u) * 4u);
    give(ctx, value);
    give_float(ctx, static_cast<float>(static_cast<s32>(value)) * 0.01f);
}

// 0.01 times byte 1 of the 4-byte table entry (v0 from 0x088C49F0(self) + 4 * byte at record->0x96, record = self->0x18).
void func_088C4A90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 base = call(rt, ctx, 0x088C49F0u, {self});
    const u32 record = word(rt, self + 0x18u);
    const u32 value = u8_at(rt, base + u8_at(rt, record + 0x96u) * 4u + 1u);
    give(ctx, value);
    give_float(ctx, static_cast<float>(static_cast<s32>(value)) * 0.01f);
}

// 0.01 times byte 2 of the 4-byte table entry (v0 from 0x088C49F0(self) + 4 * byte at record->0x96, record = self->0x18).
void func_088C4AE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 base = call(rt, ctx, 0x088C49F0u, {self});
    const u32 record = word(rt, self + 0x18u);
    const u32 value = u8_at(rt, base + u8_at(rt, record + 0x96u) * 4u + 2u);
    give(ctx, value);
    give_float(ctx, static_cast<float>(static_cast<s32>(value)) * 0.01f);
}

// Calls the virtual function at slot 0x50 of the object in a1, with (object, a2, a0, 8): a0 goes to the third
// argument, a2 to the first.
void func_088C5088(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    tail_call(ctx, word(rt, word(rt, object) + 0x50u), {object, second, first, 8u});
}

} // namespace st_088BEB4C
} // namespace gt::game

GT_DECOMP(0x088BEB4Cu, gt::game::st_088BEB4C::func_088BEB4C, gt::ReturnKind::Float);
GT_DECOMP(0x088C4A40u, gt::game::st_088BEB4C::func_088C4A40, gt::ReturnKind::Float);
GT_DECOMP(0x088C4A90u, gt::game::st_088BEB4C::func_088C4A90, gt::ReturnKind::Float);
GT_DECOMP(0x088C4AE0u, gt::game::st_088BEB4C::func_088C4AE0, gt::ReturnKind::Float);
GT_DECOMP(0x088C5088u, gt::game::st_088BEB4C::func_088C5088, gt::ReturnKind::Word);
