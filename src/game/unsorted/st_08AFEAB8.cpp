// Structured rewrites of functions from 08AFEAB8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFEAB8 {

using namespace gt::game::structured;

namespace {

// Quaternion product a * b of two float4 records (x, y, z, w): the vector part is the cross product plus the mixed
// scalar terms, the scalar part w = aw*bw - (ax*bx + ay*by + az*bz). Result goes to out.
static void quat_product_115(Runtime &rt, u32 out, u32 a, u32 b) {
    const float aw = float_at(rt, a);
    const float ax = float_at(rt, a + 4u);
    const float ay = float_at(rt, a + 8u);
    const float az = float_at(rt, a + 0xCu);
    const float bw = float_at(rt, b);
    const float bx = float_at(rt, b + 4u);
    const float by = float_at(rt, b + 8u);
    const float bz = float_at(rt, b + 0xCu);
    const float x = ax * bw + aw * bx + (ay * bz - az * by);
    const float y = ay * bw + aw * by + (az * bx - ax * bz);
    const float z = az * bw + aw * bz + (ax * by - ay * bx);
    const float w = aw * bw - ax * bx - ay * by - az * bz;
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    put_float(rt, out + 8u, z);
    put_float(rt, out + 0xCu, w);
}

} // namespace

// One update step of the object (a0 = self, a1 = input transform, a2 = state): copies the three floats at
// self->[0xD8]+0x24, runs 0x08BAE278 on them, feeds the pair through 0x08C45F6C and 0x08BAC284 into a 3-word result via
// 0x08BAE2FC, stores it at self+0x20..+0x28, and finishes with 0x08AFEA94(self, a2).
void func_08AFEAB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const u32 state = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    const u32 position = word(rt, self + 0xD8u) + 0x24u;
    put(rt, frame.at(0x10u), word(rt, position));
    put(rt, frame.at(0x14u), word(rt, position + 4u));
    put(rt, frame.at(0x18u), word(rt, position + 8u));
    const u64 sampled = call_wide(rt, ctx, 0x08BAE278u, {state, frame.at(0x10u)});
    const u32 sampled_low = static_cast<u32>(sampled);
    const u32 sampled_high = static_cast<u32>(sampled >> 32);
    put(rt, frame.at(0u), sampled_low);
    put(rt, frame.at(4u), sampled_high);
    put(rt, frame.at(0x40u), sampled_low);
    put(rt, frame.at(0x44u), sampled_high);
    const u64 result = call_wide(rt, ctx, 0x08C45F6Cu, {input, frame.at(0u)});
    const u32 result_low = static_cast<u32>(result);
    const u32 result_high = static_cast<u32>(result >> 32);
    put(rt, frame.at(8u), result_low);
    put(rt, frame.at(0x40u), result_low);
    put(rt, frame.at(0x44u), result_high);
    put(rt, frame.at(0xCu), result_high);
    const u32 pair_low = word(rt, result_high);
    const u32 pair_high = word(rt, result_high + 4u);
    call(rt, ctx, 0x08BAC284u, {frame.at(0x28u), pair_low, pair_high});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x1Cu), word(rt, frame.at(8u)), frame.at(0x28u)});
    const u32 x = word(rt, frame.at(0x1Cu));
    const u32 y = word(rt, frame.at(0x20u));
    const u32 z = word(rt, frame.at(0x24u));
    put(rt, self + 0x20u, x);
    put(rt, self + 0x24u, y);
    put(rt, self + 0x28u, z);
    call(rt, ctx, 0x08AFEA94u, {self, state});
}

// Initialises the vehicle state (self = a0): stores the quad (a3) at self+0..0xC, pair (a2) at self+0x20, triple (t0) or
// zeros at self+0x38, zeroes +0x80..+0x94, fills flags and counters (+0xE2, +0xE0, +0xD0..+0xEC) from record (a1) and the
// flags (t2, t3) and caller stack bytes, then runs the setup calls and ends with 0x08AFFCF4(self).
void func_08B0029C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 quad = argument(ctx, 3);
    const u32 triple = argument(ctx, 4);
    const u32 triple_b = argument(ctx, 5);
    const u32 flag_a = argument(ctx, 6) & 0xFFu;
    const u32 flag_b = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    put_float(rt, self, float_at(rt, quad));
    put_float(rt, self + 4u, float_at(rt, quad + 4u));
    const float quad_z = float_at(rt, quad + 8u);
    const u32 stack_first = u8_at(rt, frame.at(0x60u));
    put_float(rt, self + 8u, quad_z);
    const float quad_w = float_at(rt, quad + 0xCu);
    const u32 stack_third = u8_at(rt, frame.at(0x68u));
    put_float(rt, self + 0xCu, quad_w);
    put_float(rt, self + 0x20u, float_at(rt, pair));
    put_float(rt, self + 0x24u, float_at(rt, pair + 4u));
    put_float(rt, self + 0x28u, float_at(rt, pair + 8u));
    if (triple != 0u) {
        put_float(rt, self + 0x38u, float_at(rt, triple));
        put_float(rt, self + 0x3Cu, float_at(rt, triple + 4u));
        put_float(rt, self + 0x40u, float_at(rt, triple + 8u));
    } else {
        put(rt, self + 0x38u, 0u);
        put(rt, self + 0x40u, 0u);
        put(rt, self + 0x3Cu, 0u);
    }
    put(rt, self + 0x80u, 0u);
    put(rt, self + 0x88u, 0u);
    put(rt, self + 0x84u, 0u);
    put(rt, self + 0x8Cu, 0u);
    put(rt, self + 0x94u, 0u);
    put(rt, self + 0x90u, 0u);
    const u32 flags = flag_a | (flag_b != 0u ? 0x10u : 0u) | (stack_first != 0u ? 0x20u : 0u) |
                      (stack_third != 0u ? 0u : 0x80u);
    const u32 stack_second = word(rt, frame.at(0x64u));
    put(rt, self + 0xD8u, record);
    put16(rt, self + 0xE2u, flags);
    put16(rt, self + 0xECu, 0xFFFFu);
    put(rt, self + 0xD0u, 0xFFFFFFFFu);
    put16(rt, self + 0xEAu, 0xFFFFu);
    put16(rt, self + 0xE0u, stack_second & 0xFFFFu);
    put(rt, self + 0xD4u, 0u);
    put(rt, self + 0xDCu, 0u);
    const u32 member = record + 0x24u;
    put_float(rt, frame.at(0x14u), float_at(rt, member));
    put_float(rt, frame.at(0x18u), float_at(rt, member + 4u));
    put_float(rt, frame.at(0x1Cu), float_at(rt, member + 8u));
    const u64 forwarded = call_wide(rt, ctx, 0x08BAE278u, {self, frame.at(0x14u)});
    put(rt, frame.at(0u), static_cast<u32>(forwarded));
    put(rt, frame.at(4u), static_cast<u32>(forwarded >> 32));
    put(rt, frame.at(0x30u), static_cast<u32>(forwarded));
    put(rt, frame.at(0x34u), static_cast<u32>(forwarded >> 32));
    call(rt, ctx, 0x08BAC284u, {frame.at(0x20u), static_cast<u32>(forwarded), static_cast<u32>(forwarded >> 32)});
    call(rt, ctx, 0x08C46508u, {self + 0x20u, frame.at(0x20u)});
    put16(rt, self + 0xE6u, 0x7FFFu);
    call(rt, ctx, 0x08AFEA88u, {self});
    if (triple_b != 0u) {
        const float third_z = float_at(rt, triple_b + 8u);
        const float third_x = float_at(rt, triple_b);
        const float third_y = float_at(rt, triple_b + 4u);
        put_float(rt, frame.at(0x10u), third_z);
        put_float(rt, frame.at(8u), third_x);
        put_float(rt, frame.at(0xCu), third_y);
    } else {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        put(rt, frame.at(0x10u), 0u);
    }
    call(rt, ctx, 0x08AFEB98u, {self, frame.at(8u)});
    call(rt, ctx, 0x08B055ECu, {self + 0xB0u});
    call(rt, ctx, 0x08AFFCF4u, {self});
}

} // namespace st_08AFEAB8
} // namespace gt::game

GT_DECOMP(0x08AFEAB8u, gt::game::st_08AFEAB8::func_08AFEAB8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0029Cu, gt::game::st_08AFEAB8::func_08B0029C, gt::ReturnKind::Word);
