// Structured rewrites of functions from 08935640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08935640_r387 {

using namespace gt::game::structured;

namespace {

// One FPU instruction each, kept out of line so the operand order and the sign of a NaN stay as the original's.
[[gnu::noinline]] static float mul_r387(float fs, float ft) { return psp_mul(fs, ft); }
[[gnu::noinline]] static float add_r387(float fs, float ft) { return fs + ft; }
[[gnu::noinline]] static float sub_r387(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float div_r387(float fs, float ft) { return fs / ft; }
[[gnu::noinline]] static float neg_r387(float fs) { return -fs; }

} // namespace

// The three axes (x, y, z, three floats each) of the rotation by the angles *a, *b, *c (sin / cos from 0x08B498AC).
void func_0893C3E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 x_axis = argument(ctx, 0), y_axis = argument(ctx, 1), z_axis = argument(ctx, 2);
    const u32 angle_a = argument(ctx, 3), angle_b = argument(ctx, 4), angle_c = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {float_at(rt, angle_a)});
    call(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(12u)}, {float_at(rt, angle_b)});
    call(rt, ctx, 0x08B498ACu, {frame.at(16u), frame.at(20u)}, {float_at(rt, angle_c)});
    const float sin_a = float_at(rt, frame.at(0u)), cos_a = float_at(rt, frame.at(4u));
    const float sin_b = float_at(rt, frame.at(8u)), cos_b = float_at(rt, frame.at(12u));
    const float sin_c = float_at(rt, frame.at(16u)), cos_c = float_at(rt, frame.at(20u));
    const float sin_a_cos_b = mul_r387(sin_a, cos_b), sin_a_sin_b = mul_r387(sin_a, sin_b);
    const float y0 = sub_r387(mul_r387(cos_c, cos_b), mul_r387(sin_a_sin_b, sin_c));
    const float y1 = add_r387(mul_r387(sin_c, cos_b), mul_r387(sin_a_sin_b, cos_c));
    const float z1 = sub_r387(mul_r387(sin_c, sin_b), mul_r387(sin_a_cos_b, cos_c));
    const float z0 = add_r387(mul_r387(cos_c, sin_b), mul_r387(sin_a_cos_b, sin_c));
    put_float(rt, y_axis + 0u, y0);
    put_float(rt, y_axis + 8u, mul_r387(neg_r387(cos_a), sin_b));
    put_float(rt, y_axis + 4u, y1);
    put_float(rt, x_axis + 0u, mul_r387(neg_r387(sin_c), cos_a));
    put_float(rt, x_axis + 4u, mul_r387(cos_c, cos_a));
    put_float(rt, x_axis + 8u, sin_a);
    put_float(rt, z_axis + 8u, mul_r387(cos_a, cos_b));
    put_float(rt, z_axis + 0u, z0);
    put_float(rt, z_axis + 4u, z1);
}

// Blend over the slot at (word(self + 8) + index * 4): 0x08955300(self, index, f12) gives an offset whose float is added
// to the slot's +0x10; the result adds the slot's +0x34 times f12.
void func_0893C80C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}, {53u, 0x14u}});
    const u32 self = argument(ctx, 0), index = argument(ctx, 2);
    const float scale = float_argument(ctx, 0);
    const u32 scaled_index = index * 4u;
    const u32 slot = word(rt, self + 8u) + scaled_index;
    const float base = float_at(rt, slot + 0x10u);
    const u32 offset = call(rt, ctx, 0x08955300u, {self, argument(ctx, 1), index});
    const float sum = add_r387(base, float_at(rt, scaled_index + offset));
    give_float(ctx, add_r387(sum, mul_r387(float_at(rt, slot + 0x34u), scale)));
}

// Runs the record pipeline on the owner (argument 0) with the record (argument 1), the block bytes (arguments 2-5), the
// reset kind (argument 6) and a flag byte (argument 7). Returns the answer of 0x089426C4.
void func_089408D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    const u32 arg5 = argument(ctx, 5);
    const u32 arg6 = argument(ctx, 6);
    const u32 flag = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    const u32 owner_c = word(rt, owner + 0xCu);
    const u32 block = word(rt, owner + 8u);
    const u32 object = word(rt, owner);
    put(rt, frame.at(0x10u), flag);
    put(rt, frame.at(0xCu), owner_c);
    if (arg6 != 0u) {
        call(rt, ctx, 0x08945E80u, {owner, arg6, arg2, arg3, arg4, arg5, arg6, flag});
        give(ctx, 0x7Fu);
    } else {
        const u32 answer = call(rt, ctx, 0x08945ECCu, {owner, arg6, arg2, arg3, arg4, arg5, arg6, flag});
        call(rt, ctx, 0x089582F8u, {answer});
        give(ctx, 0x7Fu);
    }
    put8(rt, block + 1u, given(ctx));
    call(rt, ctx, 0x0894052Cu, {owner, arg5});
    put8(rt, block, arg4);
    put8(rt, block + 2u, arg3);
    put8(rt, block + 3u, arg2);
    put8(rt, block + 0xEu, 0u);
    call(rt, ctx, 0x08944484u, {owner});
    call(rt, ctx, 0x08940328u, {owner, arg5, record});
    const u32 index = u8_at(rt, record + 0x1FFu);
    const u32 saved_byte = u8_at(rt, record + 0x1F5u);
    const u32 entry_b = index * 192u + record;
    const u32 entry_c = (index + 3u) * 192u + record;
    const u32 saved_b = u8_at(rt, entry_b + 0x279u);
    const u32 saved_c = u8_at(rt, entry_c + 0x279u);
    put(rt, frame.at(0x8u), saved_byte);
    put(rt, frame.at(0x0u), saved_b);
    put(rt, frame.at(0x4u), saved_c);
    if (call(rt, ctx, 0x0894D050u, {object, (index + 3u) * 192u, index * 64u}) == 2u) {
        put8(rt, record + 0x1F5u, index);
        put8(rt, entry_b + 0x279u, u8_at(rt, entry_b + 0x283u));
        put8(rt, entry_c + 0x279u, u8_at(rt, entry_c + 0x283u));
    }
    // The owner's word and the flag byte are read back from the frame, as are the three saved bytes below.
    const u32 result = call(rt, ctx, 0x089426C4u,
                            {word(rt, frame.at(0xCu)), record, static_cast<u32>(s8_at(rt, block + 3u)), 0u,
                             word(rt, frame.at(0x10u)), object + 0xE0u, arg6});
    call(rt, ctx, 0x08940290u, {owner, arg5});
    if (call(rt, ctx, 0x0894D050u, {object}) == 2u) {
        put8(rt, record + 0x1F5u, word(rt, frame.at(0x8u)));
        put8(rt, entry_b + 0x279u, word(rt, frame.at(0x0u)));
        put8(rt, entry_c + 0x279u, word(rt, frame.at(0x4u)));
    }
    call(rt, ctx, 0x08940218u, {owner, arg5, 1u});
    give(ctx, result);
}

} // namespace st_08935640_r387
} // namespace gt::game

GT_DECOMP(0x0893C3E4u, gt::game::st_08935640_r387::func_0893C3E4, gt::ReturnKind::Void);
GT_DECOMP(0x0893C80Cu, gt::game::st_08935640_r387::func_0893C80C, gt::ReturnKind::Float);
GT_DECOMP(0x089408D0u, gt::game::st_08935640_r387::func_089408D0, gt::ReturnKind::Word);
