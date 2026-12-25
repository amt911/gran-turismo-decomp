// Structured rewrites of functions from 089AA708 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AA708 {

using namespace gt::game::structured;

// Updates self's position channels (x at +0x74, y at +0x80, z at +0x8C) toward the targets at +0xE4/+0xE8/+0xEC with a step from dt,
// under the mutex 0x08CF4A2C; +0xC0, +0xFC, +0xFD, +0xFA must be set and +0x6D clear. z moves only once x and y arrived, then +0xFB is set.
void func_089AA708(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float dt = float_argument(ctx, 0);
    const u32 lock = 0x08CF4A2Cu;
    {
        GuestFrame frame(ctx, 0x30u);
        call(rt, ctx, 0x089A8920u, {self});
        const u32 source = word(rt, self + 0xC0u);
        if (source == 0u) {
            give(ctx, source);
            return;
        }
        if (u8_at(rt, self + 0xFCu) == 0u || u8_at(rt, self + 0xFDu) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 blocked = u8_at(rt, self + 0x6Du);
        if (blocked != 0u) {
            give(ctx, blocked);
            return;
        }
        const u32 active = u8_at(rt, self + 0xFAu);
        if (active == 0u) {
            give(ctx, active);
            return;
        }

        give(ctx, active);
        call(rt, ctx, 0x08B344E0u, {lock});
        const u32 x_channel = self + 0x74u;
        const u32 y_channel = self + 0x80u;
        const float target_x = float_at(rt, self + 0xE4u);
        const float current_x = float_at(rt, x_channel + 8u);
        const float one = 1.0f;
        const float step = (dt * 60.0f) * float_of(0x3E666667u);
        const float target_y = float_at(rt, self + 0xE8u);
        const float current_y = float_at(rt, y_channel + 8u);
        const float distance_x = std::fabs(target_x - current_x);
        const float distance_y = std::fabs(target_y - current_y);

        if (distance_x < one) {
            put_float(rt, x_channel + 8u, target_x);
        } else {
            const float moved = call_float(rt, ctx, 0x089A94ECu, {}, {target_x, current_x, 8.0f, step});
            put_float(rt, x_channel + 8u, moved);
        }
        put(rt, x_channel, 0u);
        put(rt, x_channel + 4u, 0u);

        if (distance_y < one) {
            const float arrived = float_at(rt, self + 0xE8u);
            put(rt, y_channel, 0u);
            put_float(rt, y_channel + 8u, arrived);
            put(rt, y_channel + 4u, 0u);
        } else {
            const float from = float_at(rt, self + 0xE8u);
            const float moved = call_float(rt, ctx, 0x089A94ECu, {}, {from, float_at(rt, y_channel + 8u), 8.0f, step});
            put_float(rt, y_channel + 8u, moved);
            put(rt, y_channel, 0u);
            put(rt, y_channel + 4u, 0u);
        }

        if (distance_x < one && distance_y < one) {
            const u32 z_channel = self + 0x8Cu;
            const float target_z = float_at(rt, self + 0xECu);
            const float current_z = float_at(rt, z_channel + 8u);
            if (std::fabs(target_z - current_z) < one) {
                put_float(rt, z_channel + 8u, target_z);
                put(rt, z_channel + 4u, 0u);
                put(rt, z_channel, 0u);
                put8(rt, self + 0xFAu, 0u);
            } else {
                call(rt, ctx, 0x08B29034u, {z_channel}, {target_z, step});
            }
            give(ctx, 1u);
            put8(rt, self + 0xFBu, 1u);
        }
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// When flag 0x200 of the word at self+0x60 is set: stores the result of 0x08A0F8C8 (which reads the function's own arguments) at self+0x78,
// then runs 0x089C1A1C(self, self+0x80) with f12 = 1.0f if the byte at self+0xC8 is set, else (self, self+0x90) with f12 = the float at +0xA0.
void func_089C1E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flags = word(rt, self + 0x60u) & 0x200u;
    give(ctx, flags);
    if (flags == 0u) return;
    bool from_offset = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 value = call(rt, ctx, 0x08A0F8C8u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3),
                                                      argument(ctx, 4), argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
        from_offset = u8_at(rt, self + 0xC8u) != 0u;
        put(rt, self + 0x78u, value);
    }
    const u32 source = from_offset ? self + 0x80u : self + 0x90u;
    const float amount = from_offset ? 1.0f : float_at(rt, self + 0xA0u);
    call_full(rt, ctx, 0x089C1A1Cu, {self, source}, {amount});
}

// Runs 0x08A3A480 on the object held at self+0x1C with the float argument, after the null-object report when it is null.
void func_08A35040(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float amount = float_argument(ctx, 0);
    const u32 member = word(rt, self + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x20u);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
    }
    call_full(rt, ctx, 0x08A3A480u, {member}, {amount});
}

} // namespace st_089AA708
} // namespace gt::game

GT_DECOMP(0x089AA708u, gt::game::st_089AA708::func_089AA708, gt::ReturnKind::Word);
GT_DECOMP(0x089C1E34u, gt::game::st_089AA708::func_089C1E34, gt::ReturnKind::Word);
GT_DECOMP(0x08A35040u, gt::game::st_089AA708::func_08A35040, gt::ReturnKind::Word);
