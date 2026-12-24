// Structured rewrites of functions from 088E77D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E77D0 {

using namespace gt::game::structured;

// When word(self + 0x10) equals wanted (a1): sets self+0x14 = 0xB4, calls 0x08917E80(owner->+0x5C8, 0xB, 2, 0) and
// 0x088DA788(owner, word(self + 0x10)), records a delta in a table and tail-calls the virtual +0x78 of word(self + 8)
// with (a1 = index, a2 = delta, a3 = 0). Else returns word(self + 0x10).
void func_088E77D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    u32 next;
    u32 difference;
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0x10u) != wanted) {
            give(ctx, word(rt, self + 0x10u));
            return;
        }
        put(rt, self + 0x14u, 0xB4u);
        const u32 owner = word(rt, self);
        call(rt, ctx, 0x08917E80u, {word(rt, owner + 0x5C8u), 0xBu, 2u, 0u});
        const u32 found = call(rt, ctx, 0x088DA788u, {word(rt, self), word(rt, self + 0x10u)});
        const u32 slot_index = word(rt, self + 0x1Cu);
        const u32 slot = self + 4u * slot_index;
        const u32 mark = word(rt, found + 0x74u);
        difference = mark - word(rt, self + 0x24u);
        put(rt, self + 0x28u, difference);
        put(rt, slot + 0x30u, difference);
        put(rt, self + 0x1Cu, slot_index + 1u);
        put(rt, self + 0x24u, word(rt, found + 0x74u));
        put8(rt, word(rt, word(rt, self) + 0x618u), 0u);
        next = word(rt, self + 8u);
        difference = word(rt, self + 0x28u);
    }
    const u32 table = word(rt, next);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x78u), {next, index, difference, 0u});
}

// Advances the connection self (a0) with flag (a1 & 0xFF): its virtual +0x34 marks it (sets +0x530 = 3 when clear)
// and returns 1; else the sink at +0x538 takes the pending object at +0xA8 through its virtual +0x3C and, on success,
// virtual +0x5C gets the data from 0x08B08AC0(pending) with its size from 0x088D4808 and the counters are cleared.
void func_088EB234(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual(rt, ctx, self, 0x34u, {self, flag}) != 0u) {
        if (word(rt, self + 0x530u) == 0u) put(rt, self + 0x530u, 3u);
        give(ctx, 1u);
        return;
    }
    const u32 sink = word(rt, self + 0x538u);
    if (call_virtual(rt, ctx, sink, 0x3Cu, {sink, word(rt, self + 0xA8u), flag}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 target = word(rt, self + 0x538u);
    const u32 pending = word(rt, self + 0xA8u);
    const u32 table = word(rt, target);
    const u32 send = word(rt, table + 0x5Cu);
    const u32 data = call(rt, ctx, 0x08B08AC0u, {pending});
    const u32 size = call(rt, ctx, 0x088D4808u, {data});
    call_pointer(rt, ctx, send, {target, data, size});
    put(rt, self + 0x574u, 0u);
    put(rt, self + 0x560u, 0u);
    put(rt, self + 0x564u, 0u);
    put(rt, self + 0x568u, 0u);
    put(rt, self + 0x570u, 0u);
    give(ctx, 1u);
}

// Increments the signed counter at self+0x53C modulo 32; returns the new value.
void func_088ECAA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 next = s32_at(rt, self + 0x53Cu) + 1;
    const u32 count = static_cast<u32>(next % 32);
    put(rt, self + 0x53Cu, count);
    give(ctx, count);
}

// Draws particle a1 of system a0 as a rotated quad: colour from 0x088F3084, corners from the rotation 0x08B580F0 gives
// for the record's angle, texture coordinates chosen by the top bits of the record's byte +2.
void func_088F3140(Runtime &rt, AllegrexContext &ctx) {
    const u32 system = argument(ctx, 0);
    const u32 particle = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = word(rt, system + 4u) + (word(rt, particle + 0xCu) << 6);
    const u32 colour = call(rt, ctx, 0x088F3084u, {system, particle});
    const float angle = float_at(rt, record + 0x14u);
    const u32 frame_index = u8_at(rt, record + 2u) >> 6;
    const u32 low_slot = frame.at(0u);
    const u32 high_slot = frame.at(4u);
    call(rt, ctx, 0x08B580F0u, {low_slot, high_slot}, {angle});
    const float low = float_at(rt, low_slot);
    const float high = float_at(rt, high_slot);
    const float size = float_at(rt, record + 8u);
    const float x = float_at(rt, particle);
    const float y = float_at(rt, particle + 4u);
    const float z = float_at(rt, particle + 8u);
    const float sum = size * (high + low);
    const float difference = (high - low) * size;
    const u32 corners = frame.at(8u);
    put_float(rt, corners, difference + x);
    put_float(rt, corners + 0x4u, sum + y);
    put_float(rt, corners + 0x8u, z);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x18u, sum + x);
    put_float(rt, corners + 0x1Cu, y - difference);
    put_float(rt, corners + 0x20u, z);
    put_float(rt, corners + 0x24u, x - difference);
    put_float(rt, corners + 0x28u, y - sum);
    put_float(rt, corners + 0x2Cu, z);
    put_float(rt, corners + 0x30u, z);
    put_float(rt, corners + 0x34u, z);
    call(rt, ctx, 0x088F2F90u, {system, corners, 0x08C8A2A0u + frame_index * 32u, colour, colour, 4u});
}

// a0 = owner, a1 = output (five floats), a2 = index i: interpolates the 12-byte point record i toward record (i+1) & 3
// using the coefficients at owner+0x1AC and the 8-byte scale records at owner+0x1A4, writing (x, y, z, scale x, scale y).
// v0 = scale record i, v1 = scale record (i+1) & 3, f0 = the parameter q.
void func_088F3304(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    const u32 table = word(rt, argument(ctx, 0) + 0x1A8u);
    const u32 coeff = word(rt, argument(ctx, 0) + 0x1ACu);
    const u32 scale = word(rt, argument(ctx, 0) + 0x1A4u);
    const u32 i = argument(ctx, 2);
    const u32 j = (i + 1u) & 3u;
    const u32 cur = table + 12u * i;
    const u32 next = table + 12u * j;
    const u32 scale_cur = scale + 8u * i;
    const u32 scale_next = scale + 8u * j;

    const float p0 = float_at(rt, cur);
    const float p4 = float_at(rt, cur + 4u);
    const float p8 = float_at(rt, cur + 8u);
    const float b0 = float_at(rt, coeff);
    const float b4 = float_at(rt, coeff + 4u);
    const float b8 = float_at(rt, coeff + 8u);
    const float b12 = float_at(rt, coeff + 0xCu);

    const float sum = -(((p0 * b0 + p4 * b4) + p8 * b8) + b12);
    const float dx = float_at(rt, next) - p0;
    const float dy = float_at(rt, next + 4u) - p4;
    const float q = sum / (dx * b0 + dy * b4);

    const float sx = float_at(rt, scale_cur);
    const float sy = float_at(rt, scale_cur + 4u);
    const float ex = float_at(rt, scale_next) - sx;
    const float ey = float_at(rt, scale_next + 4u) - sy;

    put_float(rt, out, p0 + dx * q);
    put_float(rt, out + 4u, float_at(rt, cur + 4u) + dy * q);
    put_float(rt, out + 8u, float_at(rt, cur + 8u));
    put_float(rt, out + 0xCu, sx + ex * q);
    put_float(rt, out + 0x10u, sy + ey * q);

    give_pair(ctx, scale_cur, scale_next);
    give_float(ctx, q);
}

// Normalises the 3-float vector at vec by d = |v| * (f12 * f14) + 1 (f14 first scaled by f13), stores the components
// divided by d when d is non-zero, then writes the y component minus the scaled f14 back as y and returns it in f0.
void func_088F6A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 vec = argument(ctx, 0);
    const float y = float_at(rt, vec + 4u);
    const float x = float_at(rt, vec);
    const float z = float_at(rt, vec + 8u);
    const float length = __builtin_sqrtf(x * x + y * y + z * z);
    const float d = float_argument(ctx, 0) * float_argument(ctx, 2) * length + 1.0f;
    const float scale = float_argument(ctx, 2) * float_argument(ctx, 1);
    float new_y = y;
    if (d != 0.0f) {
        put_float(rt, vec + 8u, z / d);
        put_float(rt, vec, x / d);
        new_y = y / d;
        put_float(rt, vec + 4u, new_y);
    }
    const float result = new_y - scale;
    put_float(rt, vec + 4u, result);
    give_float(ctx, result);
}

} // namespace st_088E77D0
} // namespace gt::game

GT_DECOMP(0x088E77D0u, gt::game::st_088E77D0::func_088E77D0, gt::ReturnKind::Word);
GT_DECOMP(0x088EB234u, gt::game::st_088E77D0::func_088EB234, gt::ReturnKind::Word);
GT_DECOMP(0x088ECAA4u, gt::game::st_088E77D0::func_088ECAA4, gt::ReturnKind::Word);
GT_DECOMP(0x088F3140u, gt::game::st_088E77D0::func_088F3140, gt::ReturnKind::Word);
GT_DECOMP(0x088F3304u, gt::game::st_088E77D0::func_088F3304, gt::ReturnKind::Word);
GT_DECOMP(0x088F6A74u, gt::game::st_088E77D0::func_088F6A74, gt::ReturnKind::Word);
