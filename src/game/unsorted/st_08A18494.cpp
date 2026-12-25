// Structured rewrites of functions from 08A18494 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A18494 {

using namespace gt::game::structured;

namespace {

// a + b where the NaN of `a` wins over the NaN of `b`, whatever order the host compiler adds them in.
static float add_in_order_r3076(float a, float b) { return std::isnan(a) ? a : a + b; }

} // namespace

// Lays out object `object` for `self`: six helpers fill position, size, margins and flags into the frame; the child at self[0]
// and the edges at self+8..+0x14 adjust them, and 0x08A1845C gets the resulting x, y, width and height.
void func_08A18494(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    VisibleRegisters registers(ctx);
    GuestFrame frame(ctx, 0x50u);
    registers.set(0, self);
    registers.set(1, object);
    const u32 x_slot = frame.at(4u), y_slot = frame.at(8u), width_slot = frame.at(0xCu), height_slot = frame.at(0x10u);
    call(rt, ctx, 0x08A1804Cu, {self, object, x_slot, y_slot});
    call(rt, ctx, 0x08A17CACu, {self, object, width_slot, height_slot});
    call(rt, ctx, 0x08A17CD8u, {self, object, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});
    call(rt, ctx, 0x08A17D24u, {self, object, frame.at(0x24u), frame.at(0x28u)});
    call(rt, ctx, 0x08A17D50u, {self, object, frame.at(0u), frame.at(1u)});
    call(rt, ctx, 0x08A17E90u, {self, object, frame.at(2u), frame.at(3u)});

    const float margin_width = static_cast<float>(signed_of(word(rt, frame.at(0x14u)) + word(rt, frame.at(0x18u))));
    const float margin_height = static_cast<float>(signed_of(word(rt, frame.at(0x1Cu)) + word(rt, frame.at(0x20u))));
    const u32 child = word(rt, self);
    const bool fixed_width = u8_at(rt, child + 4u) != 0u;
    const float total_height = margin_height + float_at(rt, height_slot);
    float total_width = margin_width + float_at(rt, width_slot);
    if (fixed_width) {
        total_width = float_at(rt, child + 0x10u);
        put_float(rt, width_slot, total_width - margin_width);
    }
    if (u8_at(rt, frame.at(0u)) != 0u) total_width = add_in_order_r3076(float_at(rt, self + 4u), total_width);

    const u32 kind = call(rt, ctx, 0x08A17B38u, {self, object});
    const float left = static_cast<float>(s32_at(rt, frame.at(0x14u)));
    if (kind == 2u) {
        const float far_edge = float_at(rt, self + 0xCu);
        const u32 layout = word(rt, self);
        put_float(rt, x_slot, (far_edge - total_width) + left);
        put_float(rt, self + 0xCu, far_edge - (total_width + static_cast<float>(s32_at(rt, layout + 8u))));
    } else {
        const float near_edge = float_at(rt, self + 8u);
        const u32 layout = word(rt, self);
        put_float(rt, x_slot, near_edge + left);
        put_float(rt, self + 8u, add_in_order_r3076(total_width + static_cast<float>(s32_at(rt, layout + 8u)), near_edge));
    }

    if (u8_at(rt, frame.at(0u)) != 0u) {
        if (u8_at(rt, frame.at(2u)) != 0u) {
            put_float(rt, width_slot, add_in_order_r3076(float_at(rt, self + 4u), float_at(rt, width_slot)));
        } else {
            const float scale = float_at(rt, self + 4u);
            put_float(rt, x_slot, add_in_order_r3076(psp_mul(scale, float_at(rt, frame.at(0x24u))), float_at(rt, x_slot)));
        }
    }

    if (u8_at(rt, frame.at(1u)) != 0u) {
        const float top = float_at(rt, self + 0x10u);
        const float spare = (float_at(rt, self + 0x14u) - top) - total_height;
        const bool stretch = u8_at(rt, frame.at(3u)) != 0u;
        const float margin_top = static_cast<float>(s32_at(rt, frame.at(0x1Cu)));
        if (stretch) {
            put_float(rt, height_slot, add_in_order_r3076(float_at(rt, height_slot), spare));
            put_float(rt, y_slot, top + margin_top);
        } else {
            put_float(rt, y_slot, add_in_order_r3076(top + margin_top, psp_mul(spare, float_at(rt, frame.at(0x28u)))));
        }
    } else {
        const float bottom = float_at(rt, self + 0x14u);
        const float top = float_at(rt, self + 0x10u);
        if (0.0f < (bottom - top) - total_height) {
            const float lowest = top + static_cast<float>(s32_at(rt, frame.at(0x1Cu)));
            if (float_at(rt, y_slot) < lowest) {
                put_float(rt, y_slot, lowest);
            } else {
                const float highest =
                    (bottom - static_cast<float>(s32_at(rt, frame.at(0x20u)))) - float_at(rt, height_slot);
                if (highest < float_at(rt, y_slot)) put_float(rt, y_slot, highest);
            }
        } else {
            put_float(rt, y_slot, top + static_cast<float>(s32_at(rt, frame.at(0x1Cu))));
        }
    }
    call_full(rt, ctx, 0x08A1845Cu, {self, object},
              {float_at(rt, x_slot), float_at(rt, y_slot), float_at(rt, width_slot), float_at(rt, height_slot)});
}

} // namespace st_08A18494
} // namespace gt::game

GT_DECOMP(0x08A18494u, gt::game::st_08A18494::func_08A18494, gt::ReturnKind::Word);
