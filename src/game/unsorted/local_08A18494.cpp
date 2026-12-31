// Functions that share the helpers of this file.
#include "gt/types/08A1.hpp"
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
GT_FUNCTION(0x08A18494u, place_item_in_line, Void, (Game &game, Ptr<Object_08A17B38> self, Ptr<Object_08808D54> object)) {
    VisibleRegisters visible(game);
    GT_FRAME(0x50u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u8, local_1, 1u);
    GT_LOCAL(u8, local_2, 2u);
    GT_LOCAL(u8, local_3, 3u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(float, local_24, 0x24u);
    visible.set(0u, self);
    visible.set(1u, object);
    GT_LOCAL(float, x_slot, 4u);
    GT_LOCAL(float, y_slot, 8u);
    GT_LOCAL(float, width_slot, 0xCu);
    GT_LOCAL(float, height_slot, 0x10u);
    get_position_maybe_transposed(game, self, object, &x_slot, &y_slot);
    get_size_oriented(game, pointer_cast<Object_08A17CAC>(self), object, &width_slot, &height_slot);
    get_padding_oriented(game, pointer_cast<Object_08A17CD8>(self), object, &local_14, &local_18, &local_1C, &local_20);
    get_optional_values_in_order(game, self, object, address_of(local_24), frame.at(0x28u));
    get_start_flags_in_order(game, pointer_cast<Object_08A17D50>(self), object, address_of(local_0), address_of(local_1));
    get_end_flags_in_order(game, self, object, address_of(local_2), address_of(local_3));

    const float margin_width = static_cast<float>(signed_of(local_14 + local_18));
    const float margin_height = static_cast<float>(signed_of(local_1C + local_20));
    const Ptr<Object_08A17D24_answer> child = self->answer;
    const bool fixed_width = child->fixed_width != 0u;
    const float total_height = margin_height + height_slot;
    float total_width = margin_width + width_slot;
    if (fixed_width) {
        total_width = child->width;
        width_slot = total_width - margin_width;
    }
    if (local_0 != 0u) total_width = add_in_order(self->width, total_width);

    const u32 kind = map_flag_bits_to_code(game, self, object);
    const float left = static_cast<float>(s32_at(game, address_of(local_14)));
    if (kind == 2u) {
        const float far_edge = self->far_edge;
        const Ptr<Object_08A17D24_answer> layout = self->answer;
        x_slot = (far_edge - total_width) + left;
        self->far_edge = far_edge - (total_width + static_cast<float>(layout->f8));
    } else {
        const float near_edge = self->near_edge;
        const Ptr<Object_08A17D24_answer> layout = self->answer;
        x_slot = near_edge + left;
        self->near_edge = add_in_order(total_width + static_cast<float>(layout->f8), near_edge);
    }

    if (local_0 != 0u) {
        if (local_2 != 0u) {
            width_slot = add_in_order(self->width, width_slot);
        } else {
            const float scale = self->width;
            x_slot = add_in_order(psp_mul(scale, local_24), x_slot);
        }
    }

    if (local_1 != 0u) {
        const float top = self->top;
        const float spare = (self->bottom - top) - total_height;
        const bool stretch = local_3 != 0u;
        const float margin_top = static_cast<float>(s32_at(game, address_of(local_1C)));
        if (stretch) {
            height_slot = add_in_order(height_slot, spare);
            y_slot = top + margin_top;
        } else {
            y_slot = add_in_order(top + margin_top, psp_mul(spare, float_at(game, frame.at(0x28u))));
        }
    } else {
        const float bottom = self->bottom;
        const float top = self->top;
        if (0.0f < (bottom - top) - total_height) {
            const float lowest = top + static_cast<float>(s32_at(game, address_of(local_1C)));
            if (y_slot < lowest) {
                y_slot = lowest;
            } else {
                const float highest = (bottom - static_cast<float>(s32_at(game, address_of(local_20)))) - height_slot;
                if (highest < y_slot) y_slot = highest;
            }
        } else {
            y_slot = top + static_cast<float>(s32_at(game, address_of(local_1C)));
        }
    }
    apply_rect_from_floats(game, self, object, x_slot, y_slot, width_slot, height_slot);
}

} // namespace gt::game
