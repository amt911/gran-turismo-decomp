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

// Fills the object a0 from the records of the 64-bit id (a2, a3) and of the id that first record names. Answers 0 when a
// lookup fails or one of the pairs at +0x18..+0x60 is all ones, else whether 0x0892ED70 accepts the object.
void func_08935640(Runtime &rt, AllegrexContext &ctx) {
    // {offset in the object, offset in the second record}, in the order they are stored.
    static constexpr u32 kFields[][2] = {
        {0x1Cu, 0x04u}, {0x20u, 0x08u}, {0x24u, 0x0Cu}, {0x28u, 0x28u}, {0x2Cu, 0x2Cu}, {0x30u, 0x58u},
        {0x34u, 0x5Cu}, {0x38u, 0x48u}, {0x3Cu, 0x4Cu}, {0x40u, 0x50u}, {0x44u, 0x54u}, {0x48u, 0x10u},
        {0x4Cu, 0x14u}, {0x50u, 0xB8u}, {0x54u, 0xBCu}, {0x58u, 0xC0u}, {0x5Cu, 0xC4u}, {0x60u, 0xC8u},
        {0x64u, 0xCCu}, {0x68u, 0x40u}, {0x6Cu, 0x44u}, {0x70u, 0x38u}, {0x74u, 0x3Cu}, {0x78u, 0x30u},
        {0x7Cu, 0x34u}, {0x80u, 0x70u}, {0x84u, 0x74u}, {0x88u, 0x78u}, {0x8Cu, 0x7Cu}, {0x90u, 0x80u},
        {0x94u, 0x84u}, {0x98u, 0x88u}, {0x9Cu, 0x8Cu}, {0xA0u, 0x60u}, {0xA4u, 0x64u}, {0xA8u, 0x68u},
        {0xACu, 0x6Cu}, {0xB0u, 0xA8u}, {0xB4u, 0xACu}, {0xB8u, 0xA0u}, {0xBCu, 0xA4u}, {0xC0u, 0xB0u},
        {0xC4u, 0xB4u}, {0xC8u, 0x98u}, {0xCCu, 0x9Cu}, {0xD0u, 0x90u}, {0xD4u, 0x94u}, {0xD8u, 0x18u},
        {0xDCu, 0x1Cu}, {0xE0u, 0x20u}, {0xE4u, 0x24u},
    };
    const u32 object = argument(ctx, 0);
    const u32 id_low = argument(ctx, 2);
    const u32 id_high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x150u);
    const u32 first_record = frame.at(0u);
    const u32 second_record = frame.at(0x18u);
    put(rt, frame.at(0xF0u), id_low);
    put(rt, frame.at(0xF4u), id_high);

    const u32 holder = call(rt, ctx, 0x089363FCu, {object, argument(ctx, 1), id_low, id_high});
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 second_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {second_holder, 0u, id_low, id_high, first_record});
    if (word(rt, first_record + 8u) == 0xFFFFFFFFu && word(rt, first_record + 0xCu) == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 third_holder = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu,
             {third_holder, 0u, word(rt, first_record + 8u), word(rt, first_record + 0xCu)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 fourth_holder = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u,
         {fourth_holder, 0u, word(rt, first_record + 8u), word(rt, first_record + 0xCu), second_record});
    call(rt, ctx, 0x089322CCu, {object});

    // The original stages these pairs of the second record in its frame, where the later calls still see them.
    static constexpr u32 kStaged[] = {0x38u, 0x30u, 0x70u, 0x78u, 0x80u};
    u32 staged = 0xF8u;
    for (const u32 field : kStaged) {
        put(rt, frame.at(staged), word(rt, second_record + field));
        put(rt, frame.at(staged + 4u), word(rt, second_record + field + 4u));
        staged += 8u;
    }
    put(rt, object, word(rt, first_record));
    put(rt, object + 4u, word(rt, first_record + 4u));
    put(rt, object + 0x18u, word(rt, second_record));
    put(rt, object + 8u, id_low);
    put(rt, object + 0xCu, id_high);
    for (const auto &field : kFields) put(rt, object + field[0], word(rt, second_record + field[1]));
    put(rt, object + 0xE8u, 0xFFFFFFFFu);
    put(rt, object + 0xECu, 0xFFFFFFFFu);

    for (u32 offset = 0x18u; offset <= 0x60u; offset += 8u) {
        if (word(rt, object + offset) == 0xFFFFFFFFu && word(rt, object + offset + 4u) == 0xFFFFFFFFu) {
            give(ctx, 0u);
            return;
        }
    }
    // The pairs +0x64 and +0xA0..+0xAC of the second record are still in the argument registers here.
    call(rt, ctx, 0x08934238u,
         {object, word(rt, second_record + 0x64u), word(rt, second_record + 0x68u), word(rt, second_record + 0x6Cu),
          word(rt, second_record + 0xA8u), word(rt, second_record + 0xACu), word(rt, second_record + 0xA0u),
          word(rt, second_record + 0xA4u)});
    const u32 extra_low = word(rt, first_record + 0x10u);
    const u32 extra_high = word(rt, first_record + 0x14u);
    put8(rt, object + 0x10u, 0u);
    u32 accepted;
    if (extra_low != 0xFFFFFFFFu || extra_high != 0xFFFFFFFFu) {
        call(rt, ctx, 0x089354CCu, {object, 0u, extra_low, extra_high});
        accepted = call(rt, ctx, 0x0892ED70u, {object});
    } else {
        accepted = call(rt, ctx, 0x0892ED70u, {object, 0u, extra_low, extra_high});
    }
    give(ctx, accepted != 0u ? 1u : 0u);
}

// Picks a scale (*a2) and a value (*a3) from the curve at 0x08CF2990, using the input number key/2 (a1) of this and the distance at
// +0x34 of the entry 0x08955300(this) gives. An entry with mode byte 0 gets scale 0 and the flat value.
void func_0893B160(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 curve = 0x08CF2990u;
    const u32 self = argument(ctx, 0);
    const s32 key = signed_of(argument(ctx, 1));
    const u32 out_scale = argument(ctx, 2);
    const u32 out_value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 inputs = word(rt, self + 0xCu);
    const u32 entry = call(rt, ctx, 0x08955300u, {self, argument(ctx, 1)});
    if (u8_at(rt, entry + 0x10Cu) == 0u) {
        put(rt, out_value, word(rt, 0x08CF29D8u));
        put(rt, out_scale, 0u);
        give(ctx, 0x08CF0000u);
        return;
    }
    const float input = float_at(rt, inputs + static_cast<u32>(key >> 1) * 4u + 0x328u);
    const float low_edge = float_of(0x3E0A3D71u);
    float axis;
    if (input < low_edge) {
        axis = float_at(rt, curve + 0x34u);
    } else if (float_of(0x3EB5C290u) < input) {
        axis = float_at(rt, curve + 0x38u);
    } else {
        const float low = float_at(rt, curve + 0x34u);
        const float high = float_at(rt, curve + 0x38u);
        axis = add_r387(low, div_r387(mul_r387(sub_r387(input, low_edge), sub_r387(high, low)), float_of(0x3E6147AFu)));
    }
    float distance = float_at(rt, entry + 0x34u);
    if (distance < 0.0f) distance = -distance;
    const float normalized = distance / 100.0f;
    const float gain = float_at(rt, curve + 0x3Cu);
    const float near = float_at(rt, curve + 0x40u);
    float scale = mul_r387(axis, mul_r387(mul_r387(normalized, normalized), gain));
    float value;
    if (distance < near) {
        value = float_at(rt, curve + 0x48u);
    } else {
        const float far = float_at(rt, curve + 0x44u);
        if (far < distance) {
            value = float_at(rt, curve + 0x4Cu);
        } else {
            const float start = float_at(rt, curve + 0x48u);
            const float end = float_at(rt, curve + 0x4Cu);
            value = add_r387(start, div_r387(mul_r387(sub_r387(distance, near), sub_r387(end, start)), sub_r387(far, near)));
        }
    }
    const float cap = float_at(rt, curve + 0x50u);
    if (cap < scale) scale = cap;
    put_float(rt, out_value, value);
    put_float(rt, out_scale, scale);
    give(ctx, curve);
}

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

// Weighted sum of squares over `count` (byte at a0 + 0x149D) floats: sum of weight[i] * (x[i]^2 + y[i]^2), x = a1, y = a2,
// weight = a3. Returns (f13 - sum) * f12 + sum.
void func_089424EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u8_at(rt, argument(ctx, 0) + 0x149Du);
    const u32 xs = argument(ctx, 1), ys = argument(ctx, 2), weights = argument(ctx, 3);
    const float scale = float_argument(ctx, 0), target = float_argument(ctx, 1);
    float sum = 0.0f;
    for (u32 index = 0u; index < count; ++index) {
        const float x = float_at(rt, xs + index * 4u);
        const float y = float_at(rt, ys + index * 4u);
        const float weight = float_at(rt, weights + index * 4u);
        sum = add_r387(sum, mul_r387(weight, add_r387(mul_r387(x, x), mul_r387(y, y))));
    }
    give_float(ctx, add_r387(mul_r387(sub_r387(target, sum), scale), sum));
}

} // namespace st_08935640_r387
} // namespace gt::game

GT_DECOMP(0x08935640u, gt::game::st_08935640_r387::func_08935640, gt::ReturnKind::Word);
GT_DECOMP(0x0893B160u, gt::game::st_08935640_r387::func_0893B160, gt::ReturnKind::Word);
GT_DECOMP(0x0893C3E4u, gt::game::st_08935640_r387::func_0893C3E4, gt::ReturnKind::Void);
GT_DECOMP(0x0893C80Cu, gt::game::st_08935640_r387::func_0893C80C, gt::ReturnKind::Float);
GT_DECOMP(0x089408D0u, gt::game::st_08935640_r387::func_089408D0, gt::ReturnKind::Word);
GT_DECOMP(0x089424ECu, gt::game::st_08935640_r387::func_089424EC, gt::ReturnKind::Float);
