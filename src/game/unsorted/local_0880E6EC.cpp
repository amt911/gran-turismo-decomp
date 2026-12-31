// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"

#include <array>

namespace gt::game {

using namespace structured;

namespace {

// Sets up cell `index` of a window: its rectangle (089DAEA0), its second rectangle (089DB078) and, from the owner's word
// at +0x23C plus `offset`, what 089DB204 gives to cell index + 1.
void set_up_cell(Game &game, u32 window, u32 owner, u32 index, const std::array<float, 4> &first, const std::array<float, 4> &second, u32 offset) {
    set_vertex_rect(game, window, index, first[0], first[1], first[2], first[3]);
    set_texcoord_rect(game, window, index, second[0], second[1], second[2], second[3]);
    set_vertex_color(game, window, index + 1u, word(game, owner + 0x23Cu) + offset);
}

} // namespace

// Positions the five cells of the window at owner+0x24 (nothing when null), preparing it first unless get_vertex_count gives 0xA.
// x, a and b are fractions that set the cell sizes.
GT_FUNCTION(0x0880E6ECu, layout_five_window_cells, Void, (Game &game, Ptr<Object_0880E6EC> owner, float x, float a, float b)) {
    GT_FRAME(0x30u);
    const Ptr<mImageShape> window = owner->five_window;
    if (window == 0u) return;
    if (get_vertex_count(game, window) != 0xAu) {
        window->digit_count = 6u;
        resize_vector4_list(game, window, 0xAu);
        resize_vertices(game, window, 0xAu);
        resize_texture_coords(game, window, 0xAu);
        for (Ptr<Object_0880E6EC_index> index = 0u; index != 10u; ++index) {
            const bool narrow = index == 0u || index == 4u;
            const u32 offset = index < 4u ? 0xA0u : (index < 8u ? 0x40u : 0x80u);
            set_up_cell(game, window, owner, index, {narrow ? 2.0f : 17.0f, 0.0f, narrow ? 21.0f : 22.0f, 25.0f}, {0.0f, 0.0f, 1.0f, 1.0f}, offset);
        }
    }
    const float rest_x = 1.0f - x;
    const float width_x = psp_mul(rest_x, 25.0f);
    set_vertex_pair(game, window, 0u, 2.0f, 0.0f, 21.0f, width_x);
    set_texcoord_pair(game, window, 0u, 0.0f, 0.0f, 1.0f, rest_x);
    set_vertex_pair(game, window, 4u, 2.0f, width_x + 0.0f, 21.0f, 25.0f);
    set_texcoord_pair(game, window, 4u, 0.0f, rest_x, 1.0f, 1.0f);
    const float rest_b = 1.0f - b;
    const float rest_lower = a < b ? rest_b : 1.0f - a;
    const float first_edge = psp_mul(rest_lower, 25.0f) + 0.0f;
    const float second_edge = psp_mul(rest_b, 25.0f) + 0.0f;
    set_vertex_pair(game, window, 2u, 17.0f, 0.0f, 39.0f, first_edge);
    set_texcoord_pair(game, window, 2u, 0.0f, 0.0f, 1.0f, rest_lower);
    set_vertex_pair(game, window, 6u, 17.0f, first_edge, 39.0f, second_edge);
    set_texcoord_pair(game, window, 6u, 0.0f, rest_lower, 1.0f, rest_b);
    set_vertex_pair(game, window, 8u, 17.0f, second_edge, 39.0f, 25.0f);
    frame.close();
    set_texcoord_pair(game, window, 8u, 0.0f, rest_b, 1.0f, 1.0f);
}

// Positions the five cells of the window at owner+0x38 (nothing when null), preparing it first unless get_vertex_count gives 0xA.
// x / d and y / d set the cell sizes.
GT_FUNCTION(0x0880EB34u, layout_ratio_window_cells, Void, (Game &game, Ptr<Object_0880E6EC> owner, float x, float y, float d)) {
    GT_FRAME(0x30u);
    const Ptr<mImageShape> window = owner->ratio_window;
    if (window == 0u) return;
    const float ratio_y = y / d;
    const float ratio_x = x / d;
    if (get_vertex_count(game, window) != 0xAu) {
        window->digit_count = 6u;
        resize_vertices(game, window, 0xAu);
        resize_texture_coords(game, window, 0xAu);
        resize_vector4_list(game, window, 0xAu);
        put(game, window + 0x140u, word(game, window + 0x140u) | 0x60u);
        set_up_cell(game, window, owner, 0u, {1.0f, 4.0f, 80.0f, 4.0f}, {0.0f, 0.0f, 2.5f, 1.0f}, 0xA0u);
        set_up_cell(game, window, owner, 2u, {1.0f, 4.0f, 0.0f, 4.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, 0x40u);
        set_up_cell(game, window, owner, 4u, {1.0f, 4.0f, 0.0f, 4.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, 0x80u);
        set_up_cell(game, window, owner, 6u, {2.0f, 2.0f, 80.0f, 1.0f}, {0.0f, 0.0f, 2.5f, 1.0f}, 0x40u);
        set_up_cell(game, window, owner, 8u, {1.0f, 9.0f, 80.0f, 1.0f}, {0.0f, 0.0f, 2.5f, 1.0f}, 0x80u);
    }
    const float smaller = ratio_y < ratio_x ? ratio_y : ratio_x;
    const float edge_x = psp_mul(ratio_x, 80.0f) + 1.0f;
    const float scaled_smaller = psp_mul(smaller, 2.5f);
    const float scaled_x = psp_mul(ratio_x, 2.5f);
    const float edge_smaller = psp_mul(smaller, 80.0f) + 1.0f;
    set_vertex_pair(game, window, 0u, edge_x, 4.0f, 81.0f, 8.0f);
    set_texcoord_pair(game, window, 0u, scaled_x, 0.0f, 2.5f, 1.0f);
    set_vertex_pair(game, window, 2u, edge_smaller, 4.0f, edge_x, 8.0f);
    set_texcoord_pair(game, window, 2u, scaled_smaller, 0.0f, scaled_x, 1.0f);
    set_vertex_pair(game, window, 4u, 1.0f, 4.0f, edge_smaller, 8.0f);
    set_texcoord_pair(game, window, 4u, 0.0f, 0.0f, scaled_smaller, 1.0f);
    set_vertex_pair(game, window, 6u, psp_mul(ratio_y, 80.0f) + 2.0f, 2.0f, 82.0f, 3.0f);
    frame.close();
    set_texcoord_pair(game, window, 6u, psp_mul(ratio_y, 2.5f), 0.0f, 2.5f, 1.0f);
}

} // namespace gt::game
