// Structured rewrites of functions from 089AA708 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089A.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AA708 {

using namespace gt::game::structured;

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

namespace gt::game {

using namespace structured;
using namespace st_089AA708;

// Updates self's position channels (x at +0x74, y at +0x80, z at +0x8C) toward the targets at +0xE4/+0xE8/+0xEC with a step from dt,
// under the mutex 0x08CF4A2C; +0xC0, +0xFC, +0xFD, +0xFA must be set and +0x6D clear. z moves only once x and y arrived, then +0xFB is set.
GT_FUNCTION(0x089AA708u, func_089AA708, Void, (Game &game, u32 self, float dt)) {
    const u32 lock = 0x08CF4A2Cu;
    {
        Frame frame(game, 0x30u);
        func_089A8920(game, self, dt);
        const u32 source = word(game, self + 0xC0u);
        if (source == 0u) {
            return;
        }
        if (u8_at(game, self + 0xFCu) == 0u || u8_at(game, self + 0xFDu) == 0u) {
            return;
        }
        const u32 blocked = u8_at(game, self + 0x6Du);
        if (blocked != 0u) {
            return;
        }
        const u32 active = u8_at(game, self + 0xFAu);
        if (active == 0u) {
            return;
        }

        gt_libc_page_heap_heap_lock(game, lock);
        const u32 x_channel = self + 0x74u;
        const u32 y_channel = self + 0x80u;
        const float target_x = float_at(game, self + 0xE4u);
        const float current_x = float_at(game, x_channel + 8u);
        const float one = 1.0f;
        const float step = (dt * 60.0f) * float_of(0x3E666667u);
        const float target_y = float_at(game, self + 0xE8u);
        const float current_y = float_at(game, y_channel + 8u);
        const float distance_x = std::fabs(target_x - current_x);
        const float distance_y = std::fabs(target_y - current_y);

        if (distance_x < one) {
            put_float(game, x_channel + 8u, target_x);
        } else {
            const float moved = func_089A94EC(game, target_x, current_x, 8.0f, step);
            put_float(game, x_channel + 8u, moved);
        }
        put(game, x_channel, 0u);
        put(game, x_channel + 4u, 0u);

        if (distance_y < one) {
            const float arrived = float_at(game, self + 0xE8u);
            put(game, y_channel, 0u);
            put_float(game, y_channel + 8u, arrived);
            put(game, y_channel + 4u, 0u);
        } else {
            const float from = float_at(game, self + 0xE8u);
            const float moved = func_089A94EC(game, from, float_at(game, y_channel + 8u), 8.0f, step);
            put_float(game, y_channel + 8u, moved);
            put(game, y_channel, 0u);
            put(game, y_channel + 4u, 0u);
        }

        if (distance_x < one && distance_y < one) {
            const u32 z_channel = self + 0x8Cu;
            const float target_z = float_at(game, self + 0xECu);
            const float current_z = float_at(game, z_channel + 8u);
            if (std::fabs(target_z - current_z) < one) {
                put_float(game, z_channel + 8u, target_z);
                put(game, z_channel + 4u, 0u);
                put(game, z_channel, 0u);
                put8(game, self + 0xFAu, 0u);
            } else {
                func_08B29034(game, z_channel, target_z, step);
            }
            put8(game, self + 0xFBu, 1u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game

GT_DECOMP(0x089C1E34u, gt::game::st_089AA708::func_089C1E34, gt::ReturnKind::Word);
GT_DECOMP(0x08A35040u, gt::game::st_089AA708::func_08A35040, gt::ReturnKind::Word);
