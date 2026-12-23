// Structured rewrites of functions from 08B4BB74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4BB74 {

using namespace gt::game::structured;

// out (a0, 12 bytes): writes the unit quaternion (0, 0, 0, 1) if the length of the 3-float vector a1 is below 1e-6,
// else 0x08B4A5E8 scales the vector into the frame by 1 / length and 0x08B4BB00 writes out from it.
void func_08B4BB74(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const float length = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {vector}));
    if (length < float_of(0x358637BEu)) {
        put_float(rt, out + 0xCu, 1.0f);
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put(rt, out + 8u, 0u);
    } else {
        const float scale = 1.0f / length;
        put_float(rt, frame.at(0u), float_at(rt, vector));
        put_float(rt, frame.at(4u), float_at(rt, vector + 4u));
        put_float(rt, frame.at(8u), float_at(rt, vector + 8u));
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0u)}, {scale});
        call(rt, ctx, 0x08B4BB00u, {out, frame.at(0u)}, {length});
    }
}

// object (a0): calls 0x08B498AC with f12 / 2 to get two floats; stores them at +0 and +0xC, zeros at +4 and +8.
void func_08B4BDB0(Runtime &rt, AllegrexContext &ctx) {
    const float half_angle = psp_mul(float_argument(ctx, 0), 0.5f);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {half_angle});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    put(rt, object + 4u, 0u);
    put_float(rt, object + 0xCu, second);
    put_float(rt, object + 0u, first);
    put(rt, object + 8u, 0u);
}

// object (a0): calls 0x08B498AC with f12 / 2; stores the two floats at +4 and +0xC, zeros at +0 and +8.
void func_08B4BEC8(Runtime &rt, AllegrexContext &ctx) {
    const float half_angle = psp_mul(float_argument(ctx, 0), 0.5f);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {half_angle});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    put(rt, object + 0u, 0u);
    put_float(rt, object + 0xCu, second);
    put_float(rt, object + 4u, first);
    put(rt, object + 8u, 0u);
}

// object (a0): calls 0x08B498AC with f12 / 2; stores the two floats at +8 and +0xC, zeros at +0 and +4.
void func_08B4BFE0(Runtime &rt, AllegrexContext &ctx) {
    const float half_angle = psp_mul(float_argument(ctx, 0), 0.5f);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {half_angle});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    put(rt, object + 0u, 0u);
    put_float(rt, object + 0xCu, second);
    put_float(rt, object + 8u, first);
    put(rt, object + 4u, 0u);
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a cos b, cos a sin b, sin a sin b, cos a cos b) at out+0/+4/+8/+0xC.
void func_08B4C1F0(Runtime &rt, AllegrexContext &ctx) {
    const float half = 0.5f;
    const float angle_a = float_argument(ctx, 0);
    const float angle_b = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle_a * half});
    call(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)}, {angle_b * half});
    const float sine_a = float_at(rt, frame.at(0u));
    const float cosine_a = float_at(rt, frame.at(4u));
    const float sine_b = float_at(rt, frame.at(8u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    put_float(rt, out + 0u, sine_a * cosine_b);
    put_float(rt, out + 4u, cosine_a * sine_b);
    put_float(rt, out + 8u, sine_a * sine_b);
    put_float(rt, out + 0xCu, cosine_a * cosine_b);
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a sin b, sin a cos b, sin b cos a, cos b cos a) at out+0/+4/+8/+0xC.
void func_08B4C3DC(Runtime &rt, AllegrexContext &ctx) {
    const float half = 0.5f;
    const float angle_a = float_argument(ctx, 0);
    const float angle_b = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle_a * half});
    call(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)}, {angle_b * half});
    const float sine_a = float_at(rt, frame.at(0u));
    const float cosine_a = float_at(rt, frame.at(4u));
    const float sine_b = float_at(rt, frame.at(8u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    put_float(rt, out + 0u, sine_a * sine_b);
    put_float(rt, out + 4u, sine_a * cosine_b);
    put_float(rt, out + 8u, sine_b * cosine_a);
    put_float(rt, out + 0xCu, cosine_b * cosine_a);
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a cos b, sin a sin b, sin b cos a, cos b cos a) at out+0/+4/+8/+0xC.
void func_08B4C5C8(Runtime &rt, AllegrexContext &ctx) {
    const float half = 0.5f;
    const float angle_a = float_argument(ctx, 0);
    const float angle_b = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle_a * half});
    call(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)}, {angle_b * half});
    const float sine_a = float_at(rt, frame.at(0u));
    const float cosine_a = float_at(rt, frame.at(4u));
    const float sine_b = float_at(rt, frame.at(8u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    put_float(rt, out + 0u, sine_a * cosine_b);
    put_float(rt, out + 4u, sine_a * sine_b);
    put_float(rt, out + 8u, sine_b * cosine_a);
    put_float(rt, out + 0xCu, cosine_b * cosine_a);
}

// Inverts the 4x4 matrix given as f12-f19 (rows 0-1) and the eight stack floats at sp+0x20..0x3C (rows 2-3); the 16
// inverse entries go to the pointers a0-a3, t0-t3 and the eight pointers in the caller's frame at sp+0x10..0x2C.
// f0 returns the determinant (0: outputs untouched, f0 = 0).
void func_08B50EFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const float in0 = float_at(rt, frame.at(0xA0u));
    const float in1 = float_at(rt, frame.at(0xA4u));
    const float in2 = float_at(rt, frame.at(0xA8u));
    const float in3 = float_at(rt, frame.at(0xACu));
    const float in4 = float_at(rt, frame.at(0xB0u));
    const float in5 = float_at(rt, frame.at(0xB4u));
    const float in6 = float_at(rt, frame.at(0xB8u));
    const float in7 = float_at(rt, frame.at(0xBCu));

    float slot[32] = {};
    const auto at = [&slot](u32 offset) -> float & { return slot[offset / 4u]; };
    float f[28];
    for (unsigned i = 0; i < 20u; ++i) f[i] = float_argument(ctx, i);

    f[8] = in1;
    f[9] = in0;
    at(0x28) = f[17];
    f[5] = psp_mul(f[16], f[13]);
    f[7] = psp_mul(f[12], f[17]);
    f[0] = in2;
    f[17] = in6;
    f[1] = in7;
    f[2] = in6;
    f[4] = in3;
    at(0x5C) = f[19];
    f[19] = f[16];
    f[3] = psp_mul(f[2], f[4]);
    f[16] = in7;
    f[6] = psp_mul(f[0], f[1]);
    f[4] = psp_mul(f[12], f[8]);
    f[1] = psp_mul(f[13], f[9]);
    f[0] = psp_mul(f[17], f[19]);
    f[2] = psp_mul(f[16], f[18]);
    at(0x58) = f[18];
    f[6] = f[6] - f[3];
    f[4] = f[4] - f[1];
    f[18] = in2;
    at(0x54) = f[17];
    f[2] = f[2] - f[0];
    f[1] = psp_mul(f[18], f[19]);
    f[17] = in3;
    f[16] = in5;
    at(0x50) = f[16];
    f[3] = psp_mul(f[17], f[18]);
    f[7] = f[7] - f[5];
    f[16] = in4;
    at(0x10) = f[2];
    f[3] = f[3] - f[1];
    f[2] = psp_mul(f[12], f[16]);
    at(0x60) = f[20];
    f[0] = psp_mul(f[13], f[16]);
    f[1] = psp_mul(f[17], f[15]);
    f[20] = at(0x28);
    at(0x1C) = f[7];
    f[16] = f[2] - f[0];
    f[5] = psp_mul(f[20], f[9]);
    at(0x18) = f[6];
    f[6] = psp_mul(f[19], f[8]);
    f[7] = f[15];
    at(0x14) = f[4];
    f[6] = f[6] - f[5];
    at(0x64) = f[21];
    f[5] = psp_mul(f[19], f[16]);
    f[21] = in7;
    f[2] = at(0x18);
    f[8] = at(0x10);
    at(0x6C) = f[23];
    f[4] = psp_mul(f[21], f[14]);
    at(0x0C) = f[3];
    f[4] = f[4] - f[1];
    f[3] = at(0x14);
    f[23] = at(0x1C);
    at(0x7C) = f[27];
    f[0] = psp_mul(f[23], f[2]);
    f[2] = psp_mul(f[3], f[8]);
    at(0x78) = f[26];
    f[26] = f[14];
    at(0x74) = f[25];
    f[0] = f[0] - f[2];
    f[2] = psp_mul(f[18], f[15]);
    at(0x70) = f[24];
    at(0x68) = f[22];
    at(0x20) = f[12];
    at(0x24) = f[13];
    at(0x08) = f[6];
    f[9] = in4;
    f[15] = at(0x0C);
    at(0x04) = f[4];
    f[1] = psp_mul(f[20], f[9]);
    f[4] = psp_mul(f[17], f[14]);
    f[3] = psp_mul(f[16], f[15]);
    f[18] = at(0x08);
    f[17] = in0;
    f[21] = in1;
    f[20] = at(0x04);
    f[27] = f[4] - f[2];
    f[8] = f[5] - f[1];
    f[0] = f[0] + f[3];
    f[1] = psp_mul(f[21], f[9]);
    f[3] = psp_mul(f[18], f[20]);
    f[6] = psp_mul(f[17], f[16]);
    f[4] = psp_mul(f[19], f[14]);
    f[2] = psp_mul(f[18], f[7]);
    f[5] = psp_mul(f[8], f[27]);
    f[18] = f[6] - f[1];
    f[0] = f[0] + f[3];
    f[4] = f[4] - f[2];
    f[0] = f[0] - f[5];
    f[1] = psp_mul(f[18], f[4]);
    f[0] = f[0] + f[1];
    at(0x00) = f[0];

    f[0] = 0.0f;
    f[21] = at(0x00);
    f[25] = f[18];
    if (f[21] != f[0]) {
        f[23] = psp_mul(f[17], f[4]);
        f[1] = at(0x08);
        f[6] = in4;
        f[2] = at(0x14);
        f[24] = psp_mul(f[16], f[4]);
        f[22] = psp_mul(f[21], f[4]);
        f[17] = psp_mul(f[1], f[7]);
        f[21] = psp_mul(f[25], f[16]);
        f[2] = psp_mul(f[2], f[25]);
        f[4] = psp_mul(f[6], f[4]);
        f[0] = 1.0f;
        f[0] = f[0] / f[21];
        f[3] = at(0x28);
        f[5] = at(0x18);
        at(0x34) = f[23];
        f[11] = psp_mul(f[19], f[20]);
        f[13] = psp_mul(f[12], f[15]);
        f[20] = at(0x0C);
        f[21] = in1;
        f[23] = at(0x04);
        at(0x48) = f[2];
        f[10] = psp_mul(f[12], f[5]);
        f[2] = psp_mul(f[21], f[23]);
        at(0x2C) = f[4];
        f[9] = psp_mul(f[3], f[27]);
        f[4] = psp_mul(f[3], f[5]);
        f[15] = at(0x14);
        f[5] = at(0x10);
        at(0x3C) = f[17];
        f[18] = psp_mul(f[1], f[14]);
        f[12] = psp_mul(f[15], f[19]);
        at(0x40) = f[21];
        f[21] = psp_mul(f[16], f[20]);
        f[15] = psp_mul(f[16], f[27]);
        f[3] = at(0x24);
        f[6] = in0;
        f[17] = at(0x18);
        f[20] = in4;
        f[21] = in3;
        f[23] = in3;
        f[16] = psp_mul(f[19], f[17]);
        f[1] = psp_mul(f[3], f[5]);
        f[17] = psp_mul(f[20], f[27]);
        f[3] = psp_mul(f[6], f[5]);
        f[20] = psp_mul(f[21], f[8]);
        f[6] = psp_mul(f[19], f[18]);
        f[21] = psp_mul(f[7], f[18]);
        f[5] = psp_mul(f[23], f[16]);
        f[19] = psp_mul(f[19], f[16]);
        f[7] = psp_mul(f[7], f[8]);
        f[14] = psp_mul(f[14], f[18]);
        f[18] = psp_mul(f[25], f[18]);
        f[25] = in2;
        f[26] = psp_mul(f[26], f[8]);
        f[4] = f[4] + f[21];
        f[16] = psp_mul(f[25], f[16]);
        f[6] = f[6] - f[20];
        f[5] = f[5] - f[21];
        f[7] = f[7] - f[19];
        f[21] = at(0x10);
        f[19] = at(0x40);
        f[17] = at(0x1C);
        f[20] = at(0x20);
        f[26] = f[19] - f[26];
        f[17] = psp_mul(f[17], f[25]);
        f[20] = psp_mul(f[20], f[21]);
        f[8] = psp_mul(f[25], f[8]);
        f[19] = psp_mul(f[19], f[27]);
        f[2] = f[2] - f[15];
        f[3] = f[3] - f[16];
        f[15] = at(0x2C);
        f[16] = at(0x34);
        f[10] = f[10] + f[17];
        f[14] = f[14] - f[16];
        f[17] = at(0x3C);
        f[16] = at(0x48);
        f[11] = f[11] - f[15];
        f[13] = f[13] + f[16];
        at(0x38) = f[19];
        f[12] = f[12] - f[17];
        f[8] = f[8] - f[18];
        f[19] = at(0x0C);
        f[18] = at(0x24);
        at(0x44) = f[26];
        f[18] = f[18] - f[16];
        f[1] = f[1] + f[24];
        at(0x4C) = f[17];
        f[9] = f[9] - f[22];
        f[22] = psp_mul(f[18], f[19]);
        at(0x30) = f[20];
        f[25] = in7;
        f[23] = at(0x1C);
        f[15] = in3;
        f[16] = at(0x1C);
        f[17] = in6;
        f[19] = in1;
        f[20] = at(0x18);
        f[21] = at(0x28);
        f[24] = psp_mul(f[23], f[25]);
        f[26] = psp_mul(f[16], f[17]);
        f[23] = psp_mul(f[23], f[15]);
        f[16] = psp_mul(f[18], f[20]);
        f[15] = psp_mul(f[19], f[21]);
        f[18] = at(0x04);
        f[21] = in0;
        f[20] = in4;
        f[17] = psp_mul(f[21], f[18]);
        f[21] = psp_mul(f[21], f[18]);
        f[18] = at(0x08);
        f[19] = psp_mul(f[20], f[19]);
        f[4] = f[4] - f[15];
        f[20] = psp_mul(f[25], f[18]);
        f[19] = at(0x14);
        f[15] = at(0x30);
        f[2] = f[2] - f[16];
        f[16] = at(0x38);
        f[18] = psp_mul(f[25], f[19]);
        f[1] = f[1] - f[17];
        f[3] = f[3] - f[19];
        f[9] = f[9] - f[22];
        f[10] = f[10] - f[21];
        f[11] = f[11] - f[15];
        f[13] = f[13] - f[16];
        f[6] = f[6] + f[20];
        f[4] = psp_mul(f[0], f[4]);
        f[2] = psp_mul(f[0], f[2]);
        f[1] = psp_mul(f[0], f[1]);
        f[9] = psp_mul(f[0], f[9]);
        f[3] = psp_mul(f[0], f[3]);
        f[10] = psp_mul(f[0], f[10]);
        f[11] = psp_mul(f[0], f[11]);
        f[13] = psp_mul(f[0], f[13]);
        f[6] = psp_mul(f[0], f[6]);
        f[5] = f[5] - f[18];
        put_float(rt, argument(ctx, 0), f[4]);
        f[7] = f[7] + f[24];
        f[5] = psp_mul(f[0], f[5]);
        put_float(rt, argument(ctx, 1), f[2]);
        f[12] = f[12] - f[23];
        f[7] = psp_mul(f[0], f[7]);
        put_float(rt, argument(ctx, 2), f[1]);
        f[12] = psp_mul(f[0], f[12]);
        put_float(rt, argument(ctx, 3), f[9]);
        f[25] = in6;
        put_float(rt, argument(ctx, 4), f[3]);
        f[23] = at(0x08);
        put_float(rt, argument(ctx, 5), f[10]);
        f[20] = psp_mul(f[25], f[23]);
        f[17] = at(0x44);
        f[19] = at(0x4C);
        put_float(rt, argument(ctx, 6), f[11]);
        f[25] = psp_mul(f[25], f[19]);
        f[8] = f[8] - f[20];
        put_float(rt, argument(ctx, 7), f[13]);
        f[26] = f[17] - f[26];
        f[14] = f[14] + f[25];
        put_float(rt, word(rt, frame.at(0x80u)), f[6]);
        f[8] = psp_mul(f[0], f[8]);
        f[18] = f[18] + f[19];
        put_float(rt, word(rt, frame.at(0x84u)), f[5]);
        f[14] = psp_mul(f[0], f[14]);
        f[18] = psp_mul(f[0], f[18]);
        f[0] = psp_mul(f[0], f[26]);
        put_float(rt, word(rt, frame.at(0x88u)), f[7]);
        put_float(rt, word(rt, frame.at(0x8Cu)), f[12]);
        put_float(rt, word(rt, frame.at(0x90u)), f[8]);
        put_float(rt, word(rt, frame.at(0x94u)), f[14]);
        put_float(rt, word(rt, frame.at(0x98u)), f[0]);
        put_float(rt, word(rt, frame.at(0x9Cu)), f[18]);
    }
    give_float(ctx, at(0x00));
}

// self (a0), a1, a2: stores the vtable 0x08CDAC58 at self+0, func_08B51508(self) at self+0x14, allocates a 0x28-byte
// block (0x08B62344) kept at self+0xC20 and filled by 0x08B52238(block, a1, a2, first); zeros self+4/+8/+0xC.
void func_08B515FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CDAC58u);
    const u32 first = call(rt, ctx, 0x08B51508u, {self});
    put(rt, self + 0x14u, first);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x28u});
    call(rt, ctx, 0x08B52238u, {block, second, third, first});
    put(rt, self + 0xC20u, block);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
}

// phase (a0) and priority (a1): if priority is 0xFFFF, phase 1 tail-calls 0x08B5BB0C and phase 0 tail-calls 0x08B5B714
// with the object 0x08D695A8; otherwise returns 0xFFFF.
void func_08B51898(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B5BB0Cu, {0x08D695A8u});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B5B714u, {0x08D695A8u});
}

// Calls 0x08B51EE8 on a0: a nonzero result returns a0 + 4; a zero one sets byte +0x24 to 1 and returns 0.
void func_08B51F38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B51EE8u, {object});
    if (result == 0u) {
        put8(rt, object + 0x24u, 1u);
        give(ctx, 0u);
        return;
    }
    give(ctx, object + 4u);
}

} // namespace st_08B4BB74
} // namespace gt::game

GT_DECOMP(0x08B4BB74u, gt::game::st_08B4BB74::func_08B4BB74, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BDB0u, gt::game::st_08B4BB74::func_08B4BDB0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BEC8u, gt::game::st_08B4BB74::func_08B4BEC8, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BFE0u, gt::game::st_08B4BB74::func_08B4BFE0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4C1F0u, gt::game::st_08B4BB74::func_08B4C1F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4C3DCu, gt::game::st_08B4BB74::func_08B4C3DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B4C5C8u, gt::game::st_08B4BB74::func_08B4C5C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B50EFCu, gt::game::st_08B4BB74::func_08B50EFC, gt::ReturnKind::Float);
GT_DECOMP(0x08B515FCu, gt::game::st_08B4BB74::func_08B515FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B51898u, gt::game::st_08B4BB74::func_08B51898, gt::ReturnKind::Word);
GT_DECOMP(0x08B51F38u, gt::game::st_08B4BB74::func_08B51F38, gt::ReturnKind::Word);
