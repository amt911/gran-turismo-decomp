// Functions that share the helpers of this file.
#include "gt/functions/08A1.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// a + b, where a NaN in `a` wins and comes out quiet, as the console gives it.
float add_in_order(float a, float b) { return std::isnan(a) ? a + a : a + b; }

} // namespace

// Lays out object `object` for `self`: six helpers fill position, size, margins and flags into the frame; the child at self[0]
// and the edges at self+8..+0x14 adjust them, and 0x08A1845C gets the resulting x, y, width and height.
GT_FUNCTION(0x08A18494u, func_08A18494, Void, (Game &game, u32 self, u32 object)) {
    VisibleRegisters visible(game);
    Frame frame(game, 0x50u);
    visible.set(0u, self);
    visible.set(1u, object);
    const u32 x_slot = frame.at(4u), y_slot = frame.at(8u), width_slot = frame.at(0xCu), height_slot = frame.at(0x10u);
    func_08A1804C(game, self, object, x_slot, y_slot);
    func_08A17CAC(game, self, object, width_slot, height_slot);
    func_08A17CD8(game, self, object, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u));
    func_08A17D24(game, self, object, frame.at(0x24u), frame.at(0x28u));
    func_08A17D50(game, self, object, frame.at(0u), frame.at(1u));
    func_08A17E90(game, self, object, frame.at(2u), frame.at(3u));

    const float margin_width = static_cast<float>(signed_of(word(game, frame.at(0x14u)) + word(game, frame.at(0x18u))));
    const float margin_height = static_cast<float>(signed_of(word(game, frame.at(0x1Cu)) + word(game, frame.at(0x20u))));
    const u32 child = word(game, self);
    const bool fixed_width = u8_at(game, child + 4u) != 0u;
    const float total_height = margin_height + float_at(game, height_slot);
    float total_width = margin_width + float_at(game, width_slot);
    if (fixed_width) {
        total_width = float_at(game, child + 0x10u);
        put_float(game, width_slot, total_width - margin_width);
    }
    if (u8_at(game, frame.at(0u)) != 0u) total_width = add_in_order(float_at(game, self + 4u), total_width);

    const u32 kind = func_08A17B38(game, self, object);
    const float left = static_cast<float>(s32_at(game, frame.at(0x14u)));
    if (kind == 2u) {
        const float far_edge = float_at(game, self + 0xCu);
        const u32 layout = word(game, self);
        put_float(game, x_slot, (far_edge - total_width) + left);
        put_float(game, self + 0xCu, far_edge - (total_width + static_cast<float>(s32_at(game, layout + 8u))));
    } else {
        const float near_edge = float_at(game, self + 8u);
        const u32 layout = word(game, self);
        put_float(game, x_slot, near_edge + left);
        put_float(game, self + 8u, add_in_order(total_width + static_cast<float>(s32_at(game, layout + 8u)), near_edge));
    }

    if (u8_at(game, frame.at(0u)) != 0u) {
        if (u8_at(game, frame.at(2u)) != 0u) {
            put_float(game, width_slot, add_in_order(float_at(game, self + 4u), float_at(game, width_slot)));
        } else {
            const float scale = float_at(game, self + 4u);
            put_float(game, x_slot, add_in_order(psp_mul(scale, float_at(game, frame.at(0x24u))), float_at(game, x_slot)));
        }
    }

    if (u8_at(game, frame.at(1u)) != 0u) {
        const float top = float_at(game, self + 0x10u);
        const float spare = (float_at(game, self + 0x14u) - top) - total_height;
        const bool stretch = u8_at(game, frame.at(3u)) != 0u;
        const float margin_top = static_cast<float>(s32_at(game, frame.at(0x1Cu)));
        if (stretch) {
            put_float(game, height_slot, add_in_order(float_at(game, height_slot), spare));
            put_float(game, y_slot, top + margin_top);
        } else {
            put_float(game, y_slot, add_in_order(top + margin_top, psp_mul(spare, float_at(game, frame.at(0x28u)))));
        }
    } else {
        const float bottom = float_at(game, self + 0x14u);
        const float top = float_at(game, self + 0x10u);
        if (0.0f < (bottom - top) - total_height) {
            const float lowest = top + static_cast<float>(s32_at(game, frame.at(0x1Cu)));
            if (float_at(game, y_slot) < lowest) {
                put_float(game, y_slot, lowest);
            } else {
                const float highest = (bottom - static_cast<float>(s32_at(game, frame.at(0x20u)))) - float_at(game, height_slot);
                if (highest < float_at(game, y_slot)) put_float(game, y_slot, highest);
            }
        } else {
            put_float(game, y_slot, top + static_cast<float>(s32_at(game, frame.at(0x1Cu))));
        }
    }
    func_08A1845C(game, self, object, float_at(game, x_slot), float_at(game, y_slot), float_at(game, width_slot),
                  float_at(game, height_slot));
}

} // namespace gt::game
