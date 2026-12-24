// Structured rewrites of functions from 089A50A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A50A0 {

using namespace gt::game::structured;

// Fills the holder `out` with the value object for `text` of `owner` and returns `out`: a1 owner, a2 text, a3 and t0 two
// byte flags stored at +0x10 / +0x11 of the object, t1 whether to look it up first and register it afterwards.
void func_089A50A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    const u32 flag_a = argument(ctx, 3) & 0xFFu;
    const u32 flag_b = argument(ctx, 4) & 0xFFu;
    u32 cached = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    call(rt, ctx, 0x089E4C14u, {out, 0x08CF6ED8u});
    if (cached != 0u) {
        if (call(rt, ctx, 0x089A41A8u, {owner, out, text}) != 0u || call(rt, ctx, 0x089A4284u, {owner, out, text}) != 0u) {
            give(ctx, out);
            return;
        }
    }
    u32 saved_state = 0u;
    if ((word(rt, owner + 0x138u) & 2u) != 0u) {
        put(rt, frame.at(0x20u), 0u);
        saved_state = call(rt, ctx, 0x08B3544Cu, {0xFFFFFFF0u});
        put(rt, frame.at(0x20u), saved_state);
    }

    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CA4EF8u, frame.at(1u)});
    const u32 chars = word(rt, text);
    const u32 other = word(rt, frame.at(4u));
    const u32 length = word(rt, chars - 0xCu);
    const u32 other_length = word(rt, other - 0xCu);
    u32 difference = length - other_length;
    const u32 order = call(rt, ctx, 0x08B36170u, {chars, other, other_length < length ? other_length : length});
    if (order != 0u) difference = order;
    const u32 other_header = other - 0xCu;
    if (other_header != 0x08D74FD0u && call(rt, ctx, 0x08B60804u, {other - 4u, 0xFFFFFFFFu}) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {other_header, 0u});
    }

    u32 temporary;
    if (difference == 0u) {
        temporary = frame.at(0x10u);
        call(rt, ctx, 0x089F52BCu, {temporary, owner});
    } else {
        temporary = frame.at(0xCu);
        call(rt, ctx, 0x089E4C2Cu, {temporary, owner});
    }
    if (out != temporary) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});

    u32 object = word(rt, out);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA4F08u});
    put8(rt, object + 0x10u, flag_a);
    object = word(rt, out);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA4F08u});
    put8(rt, object + 0x11u, flag_b);
    object = word(rt, out);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA4F08u});
    if (call_virtual(rt, ctx, object, 0x18u, {object, text}) == 0u) {
        const u32 fallback = frame.at(8u);
        call(rt, ctx, 0x089E4C14u, {fallback, 0x08CF6ED8u});
        if (out != fallback) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, fallback)});
        call(rt, ctx, 0x08A5B9ECu, {fallback});
        cached = 0u;
    }
    if ((word(rt, owner + 0x138u) & 2u) != 0u) call(rt, ctx, 0x08B3544Cu, {saved_state});
    if (cached != 0u) call(rt, ctx, 0x089A4EFCu, {owner, text, out});
    give(ctx, out);
}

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

// Object (argument 0), rows of 8-byte entries (1), row count (2), a value for 0x08B4AC54 (3), a holder (4), a scale (float 0): draws the
// count - 1 strips between adjacent rows with 0x089A9E58, between virtual +0x150 and virtual +0x154.
void func_089AA1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 rows = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 holder = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    u32 block = 0u;
    const u32 resource = word(rt, holder);
    if (resource != 0u) {
        call(rt, ctx, 0x089E4BC4u, {resource, frame.at(0x10u), 0u});
        put8(rt, self + 0x118u, 1u);
        block = frame.at(0x10u);
        put(rt, frame.at(0x30u), block);
        put(rt, self + 0x11Cu, word(rt, holder));
    }
    const s32 strips = signed_of(count - 1u);
    call_virtual(rt, ctx, self, 0x150u, {self});
    if (strips > 0) {
        u32 row = rows;
        s32 index = 0;
        do {
            for (u32 column = 0u; column != 2u; ++column) {
                if (index != 0 && column == 0u) {
                    // The first edge of this strip is the second edge of the previous one.
                    const float x = float_at(rt, frame.at(8u));
                    const float y = float_at(rt, frame.at(0xCu));
                    put_float(rt, frame.at(0u), x);
                    put_float(rt, frame.at(4u), y);
                } else {
                    call(rt, ctx, 0x08B4AC54u, {frame.at(column * 8u), row + column * 8u, value});
                }
            }
            call(rt, ctx, 0x089A9E58u, {self, frame.at(0u), block}, {scale});
            ++index;
            row += 8u;
        } while (index != strips);
    }
    call_virtual(rt, ctx, self, 0x154u, {self});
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

GT_DECOMP(0x089A50A0u, gt::game::st_089A50A0::func_089A50A0, gt::ReturnKind::Word);
GT_DECOMP(0x089A94ECu, gt::game::st_089A50A0::func_089A94EC, gt::ReturnKind::Float);
GT_DECOMP(0x089AA1C0u, gt::game::st_089A50A0::func_089AA1C0, gt::ReturnKind::Word);
GT_DECOMP(0x089AA708u, gt::game::st_089A50A0::func_089AA708, gt::ReturnKind::Word);
GT_DECOMP(0x089B30F8u, gt::game::st_089A50A0::func_089B30F8, gt::ReturnKind::Word);
