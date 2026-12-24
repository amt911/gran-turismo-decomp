// Structured rewrites of functions from 089408D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089408D0 {

using namespace gt::game::structured;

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
    const u32 result = call(rt, ctx, 0x089426C4u,
                            {owner_c, record, static_cast<u32>(s8_at(rt, block + 3u)), 0u, flag, object + 0xE0u, arg6});
    call(rt, ctx, 0x08940290u, {owner, arg5});
    if (call(rt, ctx, 0x0894D050u, {object}) == 2u) {
        put8(rt, record + 0x1F5u, saved_byte);
        put8(rt, entry_b + 0x279u, saved_b);
        put8(rt, entry_c + 0x279u, saved_c);
    }
    call(rt, ctx, 0x08940218u, {owner, arg5, 1u});
    give(ctx, result);
}

// Fills the section output (a0) from the packed record (a1), the percentage byte (a2), the mode (a3) and the config object
// (arg4); f12 is a scale. Writes the height, two vector pairs and the scalar parameters, and returns byte +2 of the record.
void func_089419D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 percentage = argument(ctx, 2) & 0xFFu;
    const s32 mode = signed_of(argument(ctx, 3));
    const u32 config = argument(ctx, 4);
    const float scale_in = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const float factor = psp_mul(static_cast<float>(static_cast<s32>(percentage)), 0.01f);
    const s32 first_angle = s16_at(rt, record + 0x12u);
    if ((mode == 1 || mode == 3) && first_angle > 0) {
        call_full(rt, ctx, 0x0895EDD8u, {frame.at(0x28u), frame.at(0x2Cu)},
                  {scale_in, factor, static_cast<float>(first_angle) / 100.0f});
        put_float(rt, output + 0x14u, float_at(rt, frame.at(0x2Cu)));
    } else {
        const float other = static_cast<float>(s16_at(rt, record + 0x10u));
        put_float(rt, output + 0x14u, psp_mul(factor, psp_mul(factor, other * 980.0f)));
    }
    const float scale = call_float(rt, ctx, 0x089416B8u, {percentage});
    const bool spline = mode == 1 || mode == 2;
    bool vectors_from_floats = false;
    if (spline) {
        const s32 high = s16_at(rt, record + 0x14u);
        if (high > 0) {
            const s32 second_angle = s16_at(rt, record + 0x16u);
            if (second_angle > 0) {
                call_full(rt, ctx, 0x0895EE04u,
                          {frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u),
                           frame.at(0x24u)},
                          {scale_in, float_at(rt, output + 0x14u), factor, static_cast<float>(high) / 100.0f,
                           static_cast<float>(second_angle) / 100.0f});
                put_float(rt, frame.at(0x0u), float_at(rt, frame.at(0x20u)));
                put_float(rt, frame.at(0x4u), float_at(rt, frame.at(0x24u)));
                put_float(rt, frame.at(0x8u), float_at(rt, frame.at(0x10u)));
                put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x18u)));
                vectors_from_floats = true;
            }
        }
    }
    if (!vectors_from_floats) {
        call(rt, ctx, 0x089416D4u,
             {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), u8_at(rt, record + 4u),
              u8_at(rt, record + 5u), u8_at(rt, record + 6u), u8_at(rt, record + 7u)});
    }
    call_full(rt, ctx, 0x08941750u, {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu)}, {factor, scale});
    if (u8_at(rt, 0x08CDE655u) != 0u) {
        put_float(rt, output + 0x18u, float_at(rt, frame.at(0x0u)));
        put_float(rt, output + 0x1Cu, float_at(rt, frame.at(0x8u)));
        put_float(rt, output + 0x20u, float_at(rt, frame.at(0x4u)));
        put_float(rt, output + 0x24u, float_at(rt, frame.at(0xCu)));
    } else {
        call_full(rt, ctx, 0x08941784u, {output + 0x18u, output + 0x1Cu, output + 0x20u, config, 0x08CA2288u},
                  {float_at(rt, frame.at(0x0u)), float_at(rt, frame.at(0x8u)), float_at(rt, frame.at(0x4u)),
                   float_at(rt, frame.at(0xCu))});
    }
    if (vectors_from_floats) {
        put_float(rt, frame.at(0x0u), float_at(rt, frame.at(0x20u)));
        put_float(rt, frame.at(0x4u), float_at(rt, frame.at(0x24u)));
        put_float(rt, frame.at(0x8u), float_at(rt, frame.at(0x14u)));
        put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x1Cu)));
    } else {
        call(rt, ctx, 0x089416D4u,
             {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), u8_at(rt, record + 8u),
              u8_at(rt, record + 9u), u8_at(rt, record + 0xAu), u8_at(rt, record + 0xBu)});
    }
    call_full(rt, ctx, 0x08941750u, {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu)}, {factor, scale});
    if (u8_at(rt, 0x08CDE655u) != 0u) {
        put_float(rt, output + 0x28u, float_at(rt, frame.at(0x0u)));
        put_float(rt, output + 0x2Cu, float_at(rt, frame.at(0x8u)));
        put_float(rt, output + 0x30u, float_at(rt, frame.at(0x4u)));
        put_float(rt, output + 0x34u, float_at(rt, frame.at(0xCu)));
    } else {
        call_full(rt, ctx, 0x08941784u, {output + 0x28u, output + 0x2Cu, output + 0x30u, config, 0x08CA2290u},
                  {float_at(rt, frame.at(0x0u)), float_at(rt, frame.at(0x8u)), float_at(rt, frame.at(0x4u)),
                   float_at(rt, frame.at(0xCu))});
    }
    put(rt, output + 0x38u, 0u);
    put(rt, output + 0x50u, 0u);
    put8(rt, output + 0x5Cu, 0u);
    put_float(rt, output + 0x38u, psp_mul(psp_mul(static_cast<float>(u8_at(rt, record + 1u)), 10.0f), 9.8f));
    const u32 second_byte = u8_at(rt, record + 2u);
    put_float(rt, output + 0x3Cu, psp_mul(psp_mul(static_cast<float>(second_byte), 10000.0f), 9.8f));
    put_float(rt, output + 0x48u, psp_mul(psp_mul(static_cast<float>(u8_at(rt, record + 0xDu)), 10.0f), 9.8f));
    give(ctx, second_byte);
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
        sum = sum + weight * (x * x + y * y);
    }
    give_float(ctx, psp_mul(target - sum, scale) + sum);
}

// A signed limit for the object (a0): a magnitude from the state's (+8) speed, capped by twice a curve value of the record
// that 0x0894268C picks, with the sign of the state's float +0x520.
void func_089481FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 state = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    const float input = float_at(rt, state + 0x520u);
    const float speed = float_at(rt, state + 0x6C4u);
    const float response = call_float(rt, ctx, 0x08B49F68u, {object}, {input});
    float magnitude = speed * response;
    magnitude = magnitude / float_at(rt, table + 0x18u);
    magnitude = magnitude * float_at(rt, state + 0x6C4u);
    if (magnitude < 0.0f) magnitude = -magnitude;

    const u32 side = 0.0f < float_at(rt, state + 0x520u) ? 1u : 0u;
    const u32 wheel = call(rt, ctx, 0x08955300u, {object, side});
    const u32 target = call(rt, ctx, 0x0894268Cu, {table, side, u8_at(rt, wheel + 0xE9u)});
    float slip = float_at(rt, state + 0x520u) * 1.5f;
    if (slip < 0.0f) slip = -slip;
    const float curve = call_float(rt, ctx, 0x089467ACu, {target + 0x6Cu}, {slip});
    float bound = curve * float_at(rt, target);
    bound = bound + bound;
    if (bound < 0.0f) bound = -bound;
    if (bound < magnitude) magnitude = bound;
    if (float_at(rt, state + 0x520u) < 0.0f) magnitude = -magnitude;
    give_float(ctx, magnitude);
}

// Moves a damped spring (position +0x594, speed +0x598 of the car at a0 + 8) towards the s16 at +0x58E; a1 (a byte) selects
// the soft constants, zero the stiff ones. The time step comes from 0x0895549C.
void func_08949DE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 soft = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 car = word(rt, object + 8u);
    const float target = static_cast<float>(s16_at(rt, car + 0x58Eu));
    const u32 position = car + 0x594u;
    const u32 speed = car + 0x598u;
    float stiffness = 100.0f, damping = 20.0f;
    if (soft == 0u) {
        stiffness = 1000.0f;
        damping = 50.0f;
    }
    const float offset = target - float_at(rt, position);
    const float drag = damping * float_at(rt, speed);
    const float acceleration = stiffness * offset - drag;
    const float step = call_float(rt, ctx, 0x0895549Cu, {object, soft});
    const float new_speed = float_at(rt, speed) + acceleration * step;
    put_float(rt, speed, new_speed);
    const float moved = step * new_speed;
    put_float(rt, position, float_at(rt, position) + moved);
}

} // namespace st_089408D0
} // namespace gt::game

GT_DECOMP(0x089408D0u, gt::game::st_089408D0::func_089408D0, gt::ReturnKind::Word);
GT_DECOMP(0x089419D8u, gt::game::st_089408D0::func_089419D8, gt::ReturnKind::Word);
GT_DECOMP(0x089424ECu, gt::game::st_089408D0::func_089424EC, gt::ReturnKind::Float);
GT_DECOMP(0x089481FCu, gt::game::st_089408D0::func_089481FC, gt::ReturnKind::Float);
GT_DECOMP(0x08949DE0u, gt::game::st_089408D0::func_08949DE0, gt::ReturnKind::Word);
