// Structured rewrites of functions from 088A25A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A25A8 {

using namespace gt::game::structured;

// Draws the list item `index` of this with a state chosen from `forced` (low byte of a2) and the object `object`, calls
// 0x088A24D0 with `first` when this + 0x18 is set, then tail-calls 0x088A258C with `first` and `second` when set.
void func_088A25A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 forced = argument(ctx, 2) & 0xFFu;
    const u32 object = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 second = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x20u);
        u32 state = 0u;
        u32 extra = 0u;
        if (forced != 0u) {
            state = 4u;
            if (object != 0u) extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        } else if (object != 0u) {
            if (call_virtual(rt, ctx, object, 0x60u, {object}) != 0u) state = 2u;
            extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        }
        const u32 kind = static_cast<u32>(s16_at(rt, word(rt, self + 0x10u) + index * 2u));
        const u32 record = word(rt, self + 0x4Cu) + kind * 0x7B0u;
        call(rt, ctx, 0x0894D9D0u, {word(rt, self + 0x54u), index, state, extra, record});
        if (u8_at(rt, self + 0x18u) == 0u) return;
        call(rt, ctx, 0x088A24D0u, {word(rt, self + 0x3Cu), index, first});
        if (second == 0u) return;
    }
    tail_call(ctx, 0x088A258Cu, {word(rt, self + 0x3Cu), first, second});
}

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
    const float scaled_y = ratio * float_at(rt, first + 4u);
    const float scaled_x = ratio * float_at(rt, first);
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
    const float gain = speed_root * float_at(rt, 0x08CDD100u);
    const float cap = float_at(rt, object + 0x42Cu);
    float scale = inverse * gain;
    if (cap < scale) scale = cap;
    put_float(rt, out + 8u, scale * dz);
    put_float(rt, out, scale * dx);
    put_float(rt, out + 4u, scale * dy);
    give(ctx, 0x08CE0000u);
}

// a0 = self, a1 = an argument of 0x08B4AD90, a2/a3 = two vectors. Builds the vectors at self + 8 and at a3 + 8 from
// the record at +0x3D0 of self (0x08B4AD90, 0x08B4AC30, 0x08B4AC0C), measures the record at +0x3CC of self with
// 0x08B4ABCC and adds its +0x29C; when that total is above zero, runs 0x08B4A560 on the -0.5 scaled total and
// applies it to both vectors.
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

} // namespace st_088A25A8
} // namespace gt::game

GT_DECOMP(0x088A25A8u, gt::game::st_088A25A8::func_088A25A8, gt::ReturnKind::Word);
GT_DECOMP(0x088ACA78u, gt::game::st_088A25A8::func_088ACA78, gt::ReturnKind::Word);
GT_DECOMP(0x088ACBA0u, gt::game::st_088A25A8::func_088ACBA0, gt::ReturnKind::Word);
