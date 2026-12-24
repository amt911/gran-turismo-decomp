// Structured rewrites of functions from 089A50A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A50A0 {

using namespace gt::game::structured;

// Moves current toward target by at most step: returns target when |target - current| < snap, otherwise adds or
// subtracts step depending on which side current is (small differences of the wrong side snap to target).
void func_089A94EC(Runtime &rt, AllegrexContext &ctx) {
    const float target = float_argument(ctx, 0);
    const float initial = float_argument(ctx, 1);
    float current = initial;
    const float snap = float_argument(ctx, 2);
    const float step = float_argument(ctx, 3);
    const float diff = target - initial;
    const float delta = diff * step;
    if (!(std::fabs(diff) < snap)) {
        const float small = float_of(0x3C23D70Au);
        const float magnitude = std::fabs(delta);
        if (!(magnitude < small)) current = current + delta;
        else current = target;
        give_float(ctx, current);
        return;
    }
    const float grown = snap * step;
    if (0.0f < diff)
        current = current + grown;
    else
        current = current - grown;
    if (std::fabs(target - current) <= grown) current = target;
    give_float(ctx, current);
}

// Updates self's position channels (x at +0x7C, y at +0x88, z at +0x94) toward targets at +0xE4/+0xE8/+0xEC by a step
// from dt (60 per second, scaled by 0x3E666667), under the mutex 0x08CF4A2C; flags at +0xC0, +0xFC, +0xFD, +0xFA must be set
// and +0x6D clear. z only moves once x and y have both arrived, and then sets +0xFB.
void func_089AA708(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089A8920u, {self});
    give(ctx, word(rt, self + 0xC0u));
    if (given(ctx) == 0u) return;
    give(ctx, u8_at(rt, self + 0xFCu));
    if (given(ctx) == 0u) return;
    give(ctx, u8_at(rt, self + 0xFDu));
    if (given(ctx) == 0u) return;
    give(ctx, u8_at(rt, self + 0x6Du));
    if (given(ctx) != 0u) return;
    give(ctx, u8_at(rt, self + 0xFAu));
    if (given(ctx) == 0u) return;

    const u32 lock = 0x08CF4A2Cu;
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 x_channel = self + 0x74u;
    const u32 y_channel = self + 0x80u;
    const float target_x = float_at(rt, self + 0xE4u);
    const float current_x = float_at(rt, x_channel + 8u);
    const float one = 1.0f;
    const float step = psp_mul(psp_mul(dt, 60.0f), float_of(0x3E666667u));
    const float target_y = float_at(rt, self + 0xE8u);
    const float current_y = float_at(rt, y_channel + 8u);
    const float d1 = std::fabs(target_x - current_x);
    const float d2 = std::fabs(target_y - current_y);

    if (d1 < one) {
        put_float(rt, x_channel + 8u, target_x);
        put(rt, self + 0x74u, 0u);
        put(rt, x_channel + 4u, 0u);
    } else {
        const float moved = call_float(rt, ctx, 0x089A94ECu, {}, {target_x, current_x, 8.0f, step});
        put_float(rt, x_channel + 8u, moved);
        put(rt, self + 0x74u, 0u);
        put(rt, x_channel + 4u, 0u);
    }

    if (d2 < one) {
        put(rt, y_channel, 0u);
        put_float(rt, y_channel + 8u, target_y);
        put(rt, y_channel + 4u, 0u);
    } else {
        const float moved = call_float(rt, ctx, 0x089A94ECu, {}, {target_y, current_y, 8.0f, step});
        put_float(rt, y_channel + 8u, moved);
        put(rt, y_channel, 0u);
        put(rt, y_channel + 4u, 0u);
    }

    if (d1 < one && d2 < one) {
        const u32 z_channel = self + 0x8Cu;
        const float target_z = float_at(rt, self + 0xECu);
        const float current_z = float_at(rt, z_channel + 8u);
        if (std::fabs(target_z - current_z) < one) {
            put_float(rt, z_channel + 8u, target_z);
            put(rt, z_channel + 4u, 0u);
            put(rt, self + 0x8Cu, 0u);
            put8(rt, self + 0xFAu, 0u);
        } else {
            call(rt, ctx, 0x08B29034u, {z_channel}, {target_z, step});
        }
        give(ctx, 1u);
        put8(rt, self + 0xFBu, 1u);
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// Transforms the box at `box` (x, y, width, height) by `transform`: both corners go through 0x08B4AD64 and `result` gets the
// new origin and extent.
void func_089B30F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 transform = argument(ctx, 1);
    const u32 box = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 near_corner = frame.at(0u);
    const u32 far_corner = frame.at(8u);
    const float top = float_at(rt, box + 4u);
    const float left = float_at(rt, box);
    const float width = float_at(rt, box + 8u);
    const float height = float_at(rt, box + 0xCu);
    put_float(rt, near_corner, left);
    put_float(rt, far_corner, left + width);
    put_float(rt, far_corner + 4u, top + height);
    put_float(rt, near_corner + 4u, top);
    call(rt, ctx, 0x08B4AD64u, {near_corner, transform, near_corner});
    call(rt, ctx, 0x08B4AD64u, {far_corner, transform, far_corner});
    const float x = float_at(rt, near_corner);
    const float y = float_at(rt, near_corner + 4u);
    const float right = float_at(rt, far_corner);
    const float bottom = float_at(rt, far_corner + 4u);
    put_float(rt, result, x);
    put_float(rt, result + 4u, y);
    put_float(rt, result + 0xCu, bottom - y);
    put_float(rt, result + 8u, right - x);
}

} // namespace st_089A50A0
} // namespace gt::game

GT_DECOMP(0x089A94ECu, gt::game::st_089A50A0::func_089A94EC, gt::ReturnKind::Float);
GT_DECOMP(0x089AA708u, gt::game::st_089A50A0::func_089AA708, gt::ReturnKind::Word);
GT_DECOMP(0x089B30F8u, gt::game::st_089A50A0::func_089B30F8, gt::ReturnKind::Word);
