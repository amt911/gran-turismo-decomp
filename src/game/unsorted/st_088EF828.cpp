// Structured rewrites of functions from 088EF828 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EF828 {

using namespace gt::game::structured;

// Copies the 0x90-byte halfword table at 0x08CDD650 to a0 (16-byte word blocks when both are 4-aligned, else 8-byte
// halfword blocks), then writes the halfword just past the table at a0 + 0x90 and returns it.
void func_088EF828(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 table = 0x08CDD650u;
    const u32 end = table + 0x90u;
    u32 out = dst;
    if (((dst | table) & 3u) != 0u) {
        for (u32 in = table; in != end; in += 8u, out += 8u) {
            put16(rt, out, u16_at(rt, in));
            put16(rt, out + 2u, u16_at(rt, in + 2u));
            put16(rt, out + 4u, u16_at(rt, in + 4u));
            put16(rt, out + 6u, u16_at(rt, in + 6u));
        }
    } else {
        for (u32 in = table; in != end; in += 0x10u, out += 0x10u) {
            put(rt, out, word(rt, in));
            put(rt, out + 4u, word(rt, in + 4u));
            put(rt, out + 8u, word(rt, in + 8u));
            put(rt, out + 0xCu, word(rt, in + 0xCu));
        }
    }
    const u32 tail = u16_at(rt, end);
    put16(rt, out, tail);
    give(ctx, tail);
}

// Forwards (a1, a2, a3, t0 & 0xFF) to 0x088DA6A8.
void func_088F0F24(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088DA6A8u, {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4) & 0xFFu});
}

// a0 = self, a1 = object, a2 = extra, f12 = scale: asks object->vtable[0x1C]() for a handle, has the handle's virtual
// slot 8 fill a 0x44-tagged descriptor in the frame, then calls 0x08B4A430(-frame[0x34], frame[0x38]).
void func_088F1000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    const Saved saved(rt, ctx, frame, {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {20u, 0x70u}, {31u, 0x6Cu}});
    const u32 handle = call_virtual(rt, ctx, object, 0x1Cu, {object});
    put(rt, frame.at(0x0u), 0x44u);
    put(rt, frame.at(0x4u), 0u);
    put(rt, frame.at(0x8u), extra);
    put(rt, frame.at(0xCu), self);
    put_float(rt, frame.at(0x10u), scale);
    put(rt, frame.at(0x14u), 0u);
    call_virtual(rt, ctx, handle, 0x8u, {handle, object, frame.at(0x0u)});
    call_full(rt, ctx, 0x08B4A430u, {}, {-float_at(rt, frame.at(0x34u)), float_at(rt, frame.at(0x38u))});
}

// a0 = object: fills two floats at frame[0] and frame[4] with 0x08B498AC(frame + 4, frame, object->0x34), then returns
// f0 = object->0x24 * frame[0] + object->0x28 * frame[4].
void func_088F121C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    call_full(rt, ctx, 0x08B498ACu, {frame.at(4u), frame.at(0u)}, {float_at(rt, self + 0x34u)});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    give_float(ctx, float_at(rt, self + 0x24u) * first + float_at(rt, self + 0x28u) * second);
}

// a0 = object: installs the vtable 0x08CC3B48, calls 0x088F1C98(object), destroys the held member at +0xC through its
// first virtual slot (passing +8) and clears +8/+0xC, then installs 0x08CBF518 and tail-calls 0x08B64654(object).
void func_088F1CC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, self, 0x08CC3B48u);
        call(rt, ctx, 0x088F1C98u, {self});
        const u32 held = word(rt, self + 0xCu);
        if (held != 0u) {
            call_virtual(rt, ctx, held, 0u, {held, word(rt, self + 8u)});
            put(rt, self + 0xCu, 0u);
            put(rt, self + 8u, 0u);
        }
        put(rt, self, 0x08CBF518u);
        give(ctx, 0x08CBF518u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// a0 = object: installs the vtable 0x08CC3B48, calls 0x088F1C98(object), destroys the held member at +0xC through its
// first virtual slot (passing +8) and clears +8/+0xC, then installs 0x08CBF518 (also the result).
void func_088F200C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    put(rt, self, 0x08CC3B48u);
    call(rt, ctx, 0x088F1C98u, {self});
    const u32 held = word(rt, self + 0xCu);
    if (held != 0u) {
        call_virtual(rt, ctx, held, 0u, {held, word(rt, self + 8u)});
        put(rt, self + 8u, 0u);
        put(rt, self + 0xCu, 0u);
    }
    put(rt, self, 0x08CBF518u);
    give(ctx, 0x08CBF518u);
}

// a1 = record: rotates its six floats at +0x18..+0x2C back by two, then tail-calls 0x088F2F90(a0, a1, 0x08C8A2A0 +
// (a3 << 5), a2, a2, 4) with a3 as the new table base.
void func_088F3254(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 1);
    const u32 old_a2 = argument(ctx, 2);
    const u32 table = 0x08C8A2A0u + (argument(ctx, 3) << 5);
    const float at_18 = float_at(rt, record + 0x18u);
    const float at_1c = float_at(rt, record + 0x1Cu);
    const float at_20 = float_at(rt, record + 0x20u);
    const float at_24 = float_at(rt, record + 0x24u);
    const float at_28 = float_at(rt, record + 0x28u);
    const float at_2c = float_at(rt, record + 0x2Cu);
    put_float(rt, record + 0x2Cu, at_20);
    put_float(rt, record + 0x18u, at_24);
    put_float(rt, record + 0x1Cu, at_28);
    put_float(rt, record + 0x20u, at_2c);
    put_float(rt, record + 0x24u, at_18);
    put_float(rt, record + 0x28u, at_1c);
    tail_call(ctx, 0x088F2F90u, {argument(ctx, 0), record, table, old_a2, old_a2, 4u});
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

// (a0, a1, a2, a3, t0): calls 0x088F4AB8(a0, a1, a2, a3, t0), then tail-calls 0x088F4C70(a0, a1, a2, t0).
void func_088F553C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        call(rt, ctx, 0x088F4AB8u, {self, first, second, third, fourth});
    }
    tail_call(ctx, 0x088F4C70u, {self, first, second, fourth});
}

// a0 = out (two words): allocates a 0x828-byte object with 0x08B62344, initialises its vtable and self-pointers, stores
// it at out[0] and its static companion at out[1] (initialising the guarded static once), then tail-calls 0x088F574C.
void func_088F5670(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 guard = 0x08D76128u, holder = 0x08D76130u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 p = call(rt, ctx, 0x08B62344u, {0x828u});
        put(rt, p + 0x404u, 0u);
        put(rt, p + 0x80Cu, 0u);
        put(rt, p + 0x810u, 0x08CC3DF0u);
        put(rt, p + 0x408u, 0x08CC3BA8u);
        put(rt, p, 0x08CC3BA8u);
        put(rt, p + 0x81Cu, 0x12345678u);
        put(rt, p + 0x814u, p + 0x408u);
        put(rt, p + 0x820u, 0u);
        put(rt, p + 0x818u, p);
        put8(rt, p + 0x824u, 1u);
        put(rt, out, p);
        give(ctx, u8_at(rt, guard));
        if (u8_at(rt, guard) == 0u) {
            if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
                put(rt, holder, 0x08CC3E20u);
                call(rt, ctx, 0x08B64494u, {guard});
            }
        }
        put(rt, out + 4u, holder);
    }
    tail_call(ctx, 0x088F574Cu, {guard});
}

// a0 = vector: writes the normalised direction of (x, y, z) from +0..+8 into +0x10..+0x18; when the horizontal length
// sqrt(x*x + z*z) is zero it writes (1, 0, 0) and returns f0 = x*x + z*z + y*y, otherwise it derives the turn from
// 0x088F7A88(x, z) and 0x08B662C4 / 0x08B66524 of that angle.
void func_088F6AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vec = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u},
                                        {23u, 0x1Cu}, {24u, 0x20u}, {25u, 0x24u}});
    const float x = float_at(rt, vec);
    const float y = float_at(rt, vec + 4u);
    const float z = float_at(rt, vec + 8u);
    const float planar = std::sqrt(x * x + z * z);
    const float sum = planar * planar + y * y;
    const float length = std::sqrt(sum);

    float out_10 = 1.0f;
    float out_14 = 0.0f;
    float out_18 = 0.0f;
    if (planar != 0.0f) {
        const float angle = call_float(rt, ctx, 0x088F7A88u, {}, {x, z});
        const float first_part = call_float(rt, ctx, 0x08B662C4u, {}, {angle});
        const float second_part = call_float(rt, ctx, 0x08B66524u, {}, {angle});
        if (planar < y) {
            const float d = y / length;
            const float s = std::sqrt(1.0f - d * d);
            out_10 = d;
            out_14 = first_part * s;
            out_18 = second_part * s;
        } else {
            const float e = planar / length;
            const float s = std::sqrt(1.0f - e * e);
            out_10 = y < 0.0f ? -s : s;
            out_14 = first_part * e;
            out_18 = second_part * e;
        }
    }
    give_float(ctx, sum);
    put_float(rt, vec + 0x18u, out_18);
    put_float(rt, vec + 0x10u, out_10);
    put_float(rt, vec + 0x14u, out_14);
}

// a0 = vector, a1 / a2 = push records, a3 = scale pointer, t0 = table, f12 = scale, f13 = step: clears y, shrinks the
// horizontal (x, z) by the limit [a3] * f12 * [t0+0x10] * f13, pushes it along the records, and returns 1 when the
// vector is at rest or reset to zero, else 0.
void func_088F6C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 push_a = argument(ctx, 1);
    const u32 push_b = argument(ctx, 2);
    const u32 scale_pointer = argument(ctx, 3);
    const u32 table = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    const float step = float_argument(ctx, 1);
    const float x = float_at(rt, vector);
    const float z = float_at(rt, vector + 8u);
    const float gain = float_at(rt, scale_pointer);
    const float limit = (gain * scale) * float_at(rt, table + 0x10u);
    put_float(rt, vector + 4u, 0.0f);
    const float length = std::sqrt(x * x + z * z);
    if (length == 0.0f) {
        give(ctx, 1u);
        return;
    }
    const float threshold = limit * step;
    if (length < threshold) {
        put_float(rt, vector, 0.0f);
        put_float(rt, vector + 8u, 0.0f);
        give(ctx, 1u);
        return;
    }
    float shrunk_x = x - step * ((limit * x) / length);
    float shrunk_z = z - step * ((limit * z) / length);
    float square_x = 0.0f;
    float square_z = 0.0f;
    if (x * shrunk_x < 0.0f) shrunk_x = 0.0f;
    else square_x = shrunk_x * shrunk_x;
    if (z * shrunk_z < 0.0f) shrunk_z = 0.0f;
    else square_z = shrunk_z * shrunk_z;
    if (std::sqrt(square_x + square_z) < threshold) {
        give(ctx, 1u);
        put_float(rt, vector, 0.0f);
        put_float(rt, vector + 8u, 0.0f);
        put_float(rt, vector + 4u, 0.0f);
        return;
    }
    give(ctx, 0u);
    put_float(rt, vector, shrunk_x);
    put_float(rt, vector + 8u, shrunk_z);
    const float ratio = float_at(rt, push_b + 0xCu) / float_at(rt, push_b + 8u);
    const float base_x = gain * float_at(rt, table + 0x14u) + ratio * float_at(rt, push_a);
    put_float(rt, vector, shrunk_x + step * base_x);
    const float base_z = gain * float_at(rt, table + 0x18u) + ratio * float_at(rt, push_a + 8u);
    put_float(rt, vector + 8u, shrunk_z + step * base_z);
}

} // namespace st_088EF828
} // namespace gt::game

GT_DECOMP(0x088EF828u, gt::game::st_088EF828::func_088EF828, gt::ReturnKind::Word);
GT_DECOMP(0x088F0F24u, gt::game::st_088EF828::func_088F0F24, gt::ReturnKind::Word);
GT_DECOMP(0x088F1000u, gt::game::st_088EF828::func_088F1000, gt::ReturnKind::Word);
GT_DECOMP(0x088F121Cu, gt::game::st_088EF828::func_088F121C, gt::ReturnKind::Word);
GT_DECOMP(0x088F1CC0u, gt::game::st_088EF828::func_088F1CC0, gt::ReturnKind::Word);
GT_DECOMP(0x088F200Cu, gt::game::st_088EF828::func_088F200C, gt::ReturnKind::Word);
GT_DECOMP(0x088F3254u, gt::game::st_088EF828::func_088F3254, gt::ReturnKind::Word);
GT_DECOMP(0x088F3304u, gt::game::st_088EF828::func_088F3304, gt::ReturnKind::Word);
GT_DECOMP(0x088F553Cu, gt::game::st_088EF828::func_088F553C, gt::ReturnKind::Void);
GT_DECOMP(0x088F5670u, gt::game::st_088EF828::func_088F5670, gt::ReturnKind::Word);
GT_DECOMP(0x088F6AE4u, gt::game::st_088EF828::func_088F6AE4, gt::ReturnKind::Word);
GT_DECOMP(0x088F6C78u, gt::game::st_088EF828::func_088F6C78, gt::ReturnKind::Word);
