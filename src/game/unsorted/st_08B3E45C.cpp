// Structured rewrites of functions from 08B3E45C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3E45C {

using namespace gt::game::structured;

namespace {

// With two NaN operands the first argument's payload wins, whatever order the host compiler picks: keep the argument order.
static float mul_r304(float a, float b) { return std::isnan(a) ? a + a : psp_mul(a, b); }
static float add_r304(float a, float b) { return std::isnan(a) ? a + a : a + b; }

} // namespace

// Fills the record at a0: a1 kind (half), a2 name (may be null), a3 data to copy (null: zeroed), t0 data size, t1 word,
// t2 / t3 bytes; on the stack a half, a byte, a signed half and the heap the two data blocks come from.
void func_08B3E45C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 data = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    const u32 field_10 = argument(ctx, 5);
    const u32 field_14 = argument(ctx, 6) & 0xFFu;
    const u32 field_15 = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 field_28 = static_cast<u32>(s16_at(rt, frame.at(0x48u)));
    const u32 heap = word(rt, frame.at(0x4Cu));
    const u32 field_8 = u8_at(rt, frame.at(0x44u));
    const u32 field_16 = u16_at(rt, frame.at(0x40u));
    put(rt, frame.at(0u), field_14);
    put(rt, frame.at(4u), field_15);
    put(rt, frame.at(8u), field_28);
    call(rt, ctx, 0x08B3E280u, {object});
    put16(rt, object, kind);
    put8(rt, object + 8u, field_8);
    put(rt, object + 0xCu, size);
    const u32 block = call(rt, ctx, 0x08B2CB18u, {heap, size, 0x10u});
    put(rt, object + 4u, block);
    if (data != 0u) {
        call(rt, ctx, guest::memcpy, {block, data, word(rt, object + 0xCu)});
    } else {
        call(rt, ctx, guest::memset, {block, 0u, word(rt, object + 0xCu)});
    }
    put(rt, object + 0x10u, field_10);
    const u32 second_size = word(rt, object + 0xCu);
    put8(rt, object + 0x14u, word(rt, frame.at(0u)));
    put16(rt, object + 0x16u, field_16);
    put8(rt, object + 0x15u, word(rt, frame.at(4u)));
    put16(rt, object + 0x28u, word(rt, frame.at(8u)));
    const u32 second_block = call(rt, ctx, 0x08B2CB18u, {heap, second_size, 0x10u});
    const u32 length = word(rt, object + 0xCu);
    put(rt, object + 0x58u, second_block);
    call(rt, ctx, guest::memset, {second_block, 0u, length});
    if (name != 0u) call(rt, ctx, 0x08B7C830u, {object + 0x34u, name, 0x20u});
    put(rt, object + 0x5Cu, heap);
}

// Creates the voice described by the message (argument 3, size in argument 4), unless its sound already plays, inserts it in the
// ordered table at +0x454 and marks the sender's channel.
void func_08B452EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 descriptor = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x14u), self);
    if (size < 0x18u) {
        give(ctx, 1u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x08B3EBD0u,
                           {self + 0x154u, static_cast<u32>(s16_at(rt, descriptor + 0xAu))});
    if (entry == 0u) return;
    const u32 bank = word(rt, entry);
    if (bank == 0u) {
        give(ctx, self);
        return;
    }
    const u32 table = self + 0x454u;
    const u32 used = word(rt, table + 0x480u);
    const u32 sound = static_cast<u32>(s16_at(rt, descriptor + 8u));
    for (u32 i = 0u; i != used; ++i) {
        if (u8_at(rt, table + 0x400u + i) == 0u || word(rt, table + 0x200u + i * 4u) != sound) continue;
        if (word(rt, table + i * 4u) != 0u) {
            give(ctx, table + i * 4u);
            return;
        }
        break;
    }
    u32 stream = 0u;
    if (u8_at(rt, descriptor + 0xEu) != 0u && !(size < bank + 0x18u)) stream = descriptor + 0x18u;
    put(rt, frame.at(0x10u), stream);
    const u32 pool = self + 0xCCu;
    const u32 format = word(rt, entry + 4u);
    const u32 byte_8 = u8_at(rt, entry + 8u);
    const u32 byte_9 = u8_at(rt, entry + 9u);
    const u32 voice = call(rt, ctx, 0x08B2CB18u, {pool, 0x60u, 0x10u});
    if (voice != 0u) {
        const u32 voice_sound = static_cast<u32>(s16_at(rt, descriptor + 8u));
        put(rt, frame.at(0u), u16_at(rt, descriptor + 0xCu));
        put(rt, frame.at(4u), u8_at(rt, descriptor + 0xFu));
        put(rt, frame.at(8u), static_cast<u32>(s16_at(rt, descriptor + 0xAu)));
        put(rt, frame.at(0xCu), pool);
        call(rt, ctx, 0x08B3E45Cu, {voice, voice_sound, 0u, word(rt, frame.at(0x10u)), bank, format, byte_8, byte_9});
    }
    const u32 field_10 = word(rt, descriptor + 0x10u);
    const u32 field_14 = word(rt, descriptor + 0x14u);
    put(rt, voice + 0x18u, field_10);
    put(rt, voice + 0x1Cu, field_14);
    call(rt, ctx, 0x08B3E64Cu,
         {voice, word(rt, entry + 0xCu), word(rt, entry + 0x10u), word(rt, entry + 0x14u)});

    const u32 key = static_cast<u32>(s16_at(rt, voice));
    const u32 node = call(rt, ctx, 0x08B2CB18u, {pool, 0xCu, 0x10u});
    if (node != 0u) {
        put(rt, node, voice);
        put(rt, node + 4u, 0u);
        put(rt, node + 8u, 0u);
    }
    // Insert the node in the slot table, unless the key already has a list.
    const u32 count = word(rt, table + 0x480u);
    bool listed = false;
    for (u32 i = 0u; i != count; ++i) {
        if (u8_at(rt, table + 0x400u + i) == 0u || word(rt, table + 0x200u + i * 4u) != key) continue;
        listed = word(rt, table + i * 4u) != 0u;
        break;
    }
    if (!listed) {
        s32 slot = -1;
        if (count != 0u) {
            u32 free = 0u;
            while (free != count && u8_at(rt, table + 0x400u + free) != 0u) ++free;
            if (free != count) {
                slot = signed_of(free);
                put8(rt, table + free + 0x400u, 1u);
            }
        }
        const u32 cell = table + static_cast<u32>(slot) * 4u;
        const u32 total = word(rt, table + 0x484u) + 1u;
        put(rt, cell + 0x200u, key);
        put(rt, table + 0x484u, total);
        put(rt, cell, node);
        put(rt, node + 4u, 0u);
        // Link after the nearest list below the slot...
        if (slot > 0) {
            const s32 limit = s32_at(rt, table + 0x480u);
            for (s32 i = slot - 1; i >= 0; --i) {
                if (!(i < limit) || u8_at(rt, table + 0x400u + static_cast<u32>(i)) == 0u) continue;
                const u32 previous = word(rt, table + static_cast<u32>(i) * 4u);
                if (previous == 0u) continue;
                put(rt, previous + 8u, node);
                put(rt, node + 4u, previous);
                break;
            }
        }
        // ...and before the nearest one above it.
        const u32 above = static_cast<u32>(slot) + 1u;
        put(rt, node + 8u, 0u);
        if (above < 0x80u) {
            const s32 limit = s32_at(rt, table + 0x480u);
            for (u32 i = above; i != 0x80u; ++i) {
                if (!(signed_of(i) < limit) || u8_at(rt, table + 0x400u + i) == 0u) continue;
                const u32 following = word(rt, table + i * 4u);
                if (following == 0u) continue;
                put(rt, following + 4u, node);
                put(rt, node + 8u, following);
                break;
            }
        }
    }
    if (s16_at(rt, voice + 0x28u) >= 0 && word(rt, entry + 0xCu) != 0u) {
        call(rt, ctx, 0x08B3ED00u,
             {entry, static_cast<u32>(s16_at(rt, descriptor + 0xCu)), static_cast<u32>(s16_at(rt, voice))});
    }
    const s32 channel_key = s16_at(rt, voice + 0x16u);
    const u32 channel = call(rt, ctx, 0x08B3F098u,
                             {self + 0x8DCu, 0u, static_cast<u32>(channel_key), static_cast<u32>(channel_key >> 31)});
    if (channel == 0u) return;
    if (u8_at(rt, channel + 5u) == 0u) put8(rt, channel + 5u, 1u);
    give(ctx, 1u);
}

// Product of the two quaternions (four floats each, the scalar last) at `left` and `right`, written to `out`.
void func_08B4B7B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    const float left_x = float_at(rt, left), left_y = float_at(rt, left + 4u);
    const float left_z = float_at(rt, left + 8u), left_w = float_at(rt, left + 0xCu);
    const float right_x = float_at(rt, right), right_y = float_at(rt, right + 4u);
    const float right_z = float_at(rt, right + 8u), right_w = float_at(rt, right + 0xCu);
    float x = mul_r304(right_w, left_x);
    x = add_r304(x, mul_r304(left_w, right_x));
    x = x - mul_r304(right_y, left_z);
    x = add_r304(x, mul_r304(left_y, right_z));
    float y = mul_r304(left_y, right_w);
    y = add_r304(y, mul_r304(left_w, right_y));
    y = add_r304(y, mul_r304(right_x, left_z));
    y = y - mul_r304(left_x, right_z);
    float z = mul_r304(left_x, right_y);
    z = z - mul_r304(left_y, right_x);
    z = add_r304(z, mul_r304(right_w, left_z));
    z = add_r304(z, mul_r304(left_w, right_z));
    float w = mul_r304(right_w, left_w);
    w = w - mul_r304(left_x, right_x);
    w = w - mul_r304(left_y, right_y);
    w = w - mul_r304(left_z, right_z);
    put_float(rt, out + 0xCu, w);
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    put_float(rt, out + 8u, z);
}

// Writes to the three floats at `out` twice the product of the matrix built from the quaternion and the vector `input`.
// The vector is read again for each row, after the store of the row before: the output may be the input.
void func_08B4B86C(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    const float q1 = float_at(rt, quaternion + 4u);
    const float q0 = float_at(rt, quaternion);
    const float q2 = float_at(rt, quaternion + 8u);
    const float q3 = float_at(rt, quaternion + 0xCu);
    const float half = 0.5f;
    const float q1q1 = mul_r304(q1, q1), q0q1 = mul_r304(q1, q0), q2q3 = mul_r304(q2, q3), q2q2 = mul_r304(q2, q2);
    const float q1q3 = mul_r304(q1, q3), q0q2 = mul_r304(q0, q2), q0q0 = mul_r304(q0, q0);
    const float q1q2 = mul_r304(q1, q2), q0q3 = mul_r304(q0, q3);
    {  // row 0
        const float m0 = (half - q1q1) - q2q2, m1 = q0q1 - q2q3, m2 = add_r304(q0q2, q1q3);
        float sum = mul_r304(m0, float_at(rt, input));
        sum = add_r304(sum, mul_r304(m1, float_at(rt, input + 4u)));
        sum = add_r304(sum, mul_r304(m2, float_at(rt, input + 8u)));
        put_float(rt, out, sum + sum);
    }
    {  // row 1
        const float m0 = add_r304(q0q1, q2q3), m1 = (half - q2q2) - q0q0, m2 = q1q2 - q0q3;
        float sum = mul_r304(float_at(rt, input), m0);
        sum = add_r304(sum, mul_r304(m1, float_at(rt, input + 4u)));
        sum = add_r304(sum, mul_r304(float_at(rt, input + 8u), m2));
        put_float(rt, out + 4u, sum + sum);
    }
    {  // row 2
        const float m0 = q0q2 - q1q3, m1 = add_r304(q0q3, q1q2), m2 = (half - q0q0) - q1q1;
        float sum = mul_r304(float_at(rt, input), m0);
        sum = add_r304(sum, mul_r304(float_at(rt, input + 4u), m1));
        sum = add_r304(sum, mul_r304(m2, float_at(rt, input + 8u)));
        put_float(rt, out + 8u, sum + sum);
    }
}

// Inverts the 3x3 matrix given by f12-f19 (a..h) and the stack float at sp+4 (w) into the nine floats pointed to by
// a0-a3, t0-t3 and the stack word at sp+0; f0 returns the determinant (0: nothing written).
void func_08B50DD4(Runtime &rt, AllegrexContext &ctx) {
    const float a = float_argument(ctx, 0);
    const float b = float_argument(ctx, 1);
    const float c = float_argument(ctx, 2);
    const float d = float_argument(ctx, 3);
    const float e = float_argument(ctx, 4);
    const float f = float_argument(ctx, 5);
    const float g = float_argument(ctx, 6);
    const float h = float_argument(ctx, 7);
    GuestFrame frame(ctx, 0x10u);
    const float w = float_at(rt, frame.at(0x14u));
    const float minus_c = -c;
    const float bf = mul_r304(b, f);
    const float cd = mul_r304(c, d);
    const float fa = mul_r304(f, a);
    const float minus_ce = mul_r304(e, minus_c);
    const float gbf = mul_r304(g, bf);
    const float cdh = mul_r304(cd, h);
    const float first = mul_r304(minus_ce, g);
    const float bd = mul_r304(b, d);
    const float hfa = mul_r304(h, fa);
    const float ea = mul_r304(a, e);
    float determinant = add_r304(first, gbf);
    const float eg = mul_r304(e, g);
    const float minus_cg = mul_r304(g, minus_c);
    determinant = add_r304(determinant, cdh);
    const float bdw = mul_r304(bd, w);
    const float dw = mul_r304(d, w);
    const float ew = mul_r304(e, w);
    determinant = determinant - hfa;
    const float gf = mul_r304(f, g);
    const float bd2 = mul_r304(d, b);
    const float gb = mul_r304(g, b);
    const float bw = mul_r304(b, w);
    const float ha = mul_r304(h, a);
    determinant = determinant - bdw;
    const float aw = mul_r304(a, w);
    const float wea = mul_r304(w, ea);
    const float ch = mul_r304(c, h);
    const float fh = mul_r304(f, h);
    const float dh = mul_r304(h, d);
    determinant = add_r304(determinant, wea);
    const float m3 = ch - bw;
    const float m2 = ew - fh;
    const float m4 = add_r304(minus_ce, bf);
    const float m5 = gf - dw;
    const float m6 = add_r304(minus_cg, aw);
    const float m7 = cd - fa;
    const float m8 = dh - eg;
    const float m1 = gb - ha;
    const float m9 = ea - bd2;
    give_float(ctx, determinant);
    if (determinant == 0.0f) return;
    const float inverse = 1.0f / determinant;
    const u32 last = word(rt, frame.at(0x10u));
    put_float(rt, argument(ctx, 0), mul_r304(m2, inverse));
    put_float(rt, argument(ctx, 1), mul_r304(m3, inverse));
    put_float(rt, argument(ctx, 2), mul_r304(m4, inverse));
    put_float(rt, argument(ctx, 3), mul_r304(m5, inverse));
    put_float(rt, argument(ctx, 4), mul_r304(m6, inverse));
    put_float(rt, argument(ctx, 5), mul_r304(m7, inverse));
    put_float(rt, argument(ctx, 6), mul_r304(m8, inverse));
    put_float(rt, argument(ctx, 7), mul_r304(inverse, m1));
    put_float(rt, last, mul_r304(m9, inverse));
    give(ctx, last);
}

// (a0 = object, a1 = byte address, a2 / a3 / t0 = values): 0x08B79794(0, 0), 0x08B7BBF4(first), 0x08B79794(0, object+0x10),
// 0x08B7BC8C(byte address, a2, a3, t0), 0x08B79794(0, second) and 0x08B35254(second); clears the byte at the address when
// 0x08B7BC8C gave zero. Returns what 0x08B35254 leaves.
void func_08B61010(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), byte_address = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2), arg3 = argument(ctx, 3), arg4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}});
    const u32 first = call(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 second = call(rt, ctx, 0x08B7BBF4u, {first});
    call(rt, ctx, 0x08B79794u, {0u, word(rt, object + 0x10u)});
    const u32 result = call(rt, ctx, 0x08B7BC8Cu, {byte_address, arg2, arg3, arg4});
    call(rt, ctx, 0x08B79794u, {0u, second});
    call(rt, ctx, guest::free, {second});
    if (result == 0u) put8(rt, byte_address, 0u);
}

} // namespace st_08B3E45C
} // namespace gt::game

GT_DECOMP(0x08B3E45Cu, gt::game::st_08B3E45C::func_08B3E45C, gt::ReturnKind::Word);
GT_DECOMP(0x08B452ECu, gt::game::st_08B3E45C::func_08B452EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B4B7B4u, gt::game::st_08B3E45C::func_08B4B7B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B4B86Cu, gt::game::st_08B3E45C::func_08B4B86C, gt::ReturnKind::Word);
GT_DECOMP(0x08B50DD4u, gt::game::st_08B3E45C::func_08B50DD4, gt::ReturnKind::Float);
GT_DECOMP(0x08B61010u, gt::game::st_08B3E45C::func_08B61010, gt::ReturnKind::Word);
