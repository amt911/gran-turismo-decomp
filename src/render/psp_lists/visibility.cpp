// How big something is on the screen, and whether it is on it.
#include "gt/functions/08B5.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;
using namespace gt::vfpu;

namespace {

inline u32 read_scalar_bits(auto &context, u32 index) { return context.vfpu_scalar_bits(index); }

} // namespace

// PspLists_set_size_scale(x): the float at 0x08CE0DD0 = x * K, K the float at 0x08CB6190.
GT_FUNCTION(0x08B540E0u, PspLists_set_size_scale, Void, (Game &game, float scale)) {
    const float size_scale = hot::psp_mul(scale, g_size_scale_factor);
    g_size_scale = size_scale;
}

GT_FUNCTION(0x08B540F8u, func_08B540F8, Float, (Game &game)) {
    return g_size_scale;
}

// Distance between two points made from the 3-vector at `vector` by the two 4x4 matrices (VFPU), times `scale`.
// The original and the old C differ here only in the bits of a NaN left in the VFPU registers.
GT_FUNCTION(0x08B54104u, compute_projected_distance, Float, (Game &game, u32 vector, u32 first_matrix, u32 second_matrix, float scale)) {
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, first_matrix + 0x10u * column);
    vfpu::move_to(game.ctx, unaligned_word(game, vector), 0x01u);
    vfpu::move_to(game.ctx, unaligned_word(game, vector + 4u), 0x21u);
    vfpu::move_to(game.ctx, unaligned_word(game, vector + 8u), 0x41u);
    vfpu::transform(game.ctx, 2u, 0x28u, 1u, 4u, 3u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, second_matrix + 0x10u * column);
    vfpu::transform(game.ctx, 1u, 0x24u, 2u, 4u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 2u, 2u, 0u, 4u);
    vfpu::unary(game.ctx, 16u, 3u, 0x61u, 1u);
    vfpu::transform(game.ctx, 0u, 0x24u, 2u, 4u, 4u);
    vfpu::scale(game.ctx, 1u, 1u, 3u, 3u);
    vfpu::scale(game.ctx, 0u, 0u, 3u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 1u, 1u, 0u, 3u);
    vfpu::dot(game.ctx, 1u, 1u, 1u, 3u);
    vfpu::unary(game.ctx, 22u, 1u, 1u, 1u);
    return psp_mul(scale, float_of(read_scalar_bits(game.ctx, 1u)));
}

// Loads the vector at 0x08CB6A40 and tail calls 0x08B54104 with the state block's words +0xFE0 / +0xFE4 and the
// state's signed halfword +0x136 times the float at 0x08CB6194.
GT_FUNCTION(0x08B54180u, get_projected_height_in_view, Float, (Game &game, u32 vector)) {
    const u32 half = static_cast<u32>(render_state->view_height);
    const u32 projection_matrix = render_state->matrices.projection;
    const u32 world_matrix = render_state->matrices.world;
    vfpu::load_quad(game.rt, game.ctx, 0x00u, data_projected_height_view_constants);
    const float count = static_cast<float>(static_cast<s32>(half));
    const float scaled_height = hot::psp_mul(count, g_projected_height_scale);
    return compute_projected_distance(game, vector, world_matrix, projection_matrix, scaled_height);
}

// PspLists_size_on_screen_with with other constants:
GT_FUNCTION(0x08B541B4u, compute_size_on_screen, Float, (Game &game, u32 self, u32 selector)) {
    u32 handle = 0u;
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        handle = render_state->matrices.world;
        result = get_matrix_by_selector(game, address_of(render_state->matrices), selector);
    }
    const float size_scale = g_size_scale;
    vfpu::load_quad(game.rt, game.ctx, 0u, data_size_on_screen_constants);
    return compute_projected_distance(game, self, handle, result, size_scale);
}

// 0x08B5420C (a0 = an object): 0x08B56E20(0x08D6D0E0) after taking the global handle at 0x08D6DDE0, then the constant at
// 0x08CE0DD0 into f12, four words of 0x08CB6A60 into C000, and a tail call 0x08B54104(object, handle, result).
GT_FUNCTION(0x08B5420Cu, PspLists_size_on_screen_with, Float, (Game &game, u32 point, u32 projection)) {
    u32 handle = 0u;
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        handle = render_state->matrices.world;
        result = get_matrix_by_selector(game, address_of(render_state->matrices), projection);
    }
    const float size_scale = g_size_scale;
    vfpu::load_quad(game.rt, game.ctx, 0u, data_list_size_with_constants);
    return compute_projected_distance(game, point, handle, result, size_scale);
}

// PspLists_size_on_screen with other constants:
GT_FUNCTION(0x08B54264u, get_size_on_screen, Float, (Game &game, u32 vector)) {
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, data_screen_size_column_constants);
    const u32 projection_matrix = render_state->matrices.projection;
    const float size_scale = g_size_scale;
    const u32 world_matrix = render_state->matrices.world;
    return compute_projected_distance(game, vector, world_matrix, projection_matrix, size_scale);
}

// PspLists_size_on_screen: loads the vector at 0x08CB6A80 into VFPU C000 and tail-calls compute_projected_distance(a0, the words at
// 0x08D6DDE0 / 0x08D6DDE4, f12 = the float at 0x08CE0DD0).
GT_FUNCTION(0x08B54288u, PspLists_size_on_screen, Float, (Game &game, u32 point)) {
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, data_list_size_column_constants);
    const u32 projection_matrix = render_state->matrices.projection;
    const float size_scale = g_size_scale;
    const u32 world_matrix = render_state->matrices.world;
    return compute_projected_distance(game, point, world_matrix, projection_matrix, size_scale);
}

// Tests `count` points (3 floats each) against the view volume of the matrix at 0x08D6E090: the per-plane flags are folded with
// vmax / vmin. Returns 1 as soon as condition bit 4 is clear, else 0 (the meaning is inferred).
GT_FUNCTION(0x08B542ACu, are_points_in_view, Word, (Game &game, u32 count, u32 points)) {
    const auto frustum_step = [&] {
        vfpu::prefix(game.ctx, 1u, 0xFFu);
        vfpu::compare3(game.ctx, 0x07u, 0x08u, 0x08u, 4u, 7u);
        vfpu::prefix(game.ctx, 1u, 0x700FFu);
        vfpu::compare3(game.ctx, 0x06u, 0x08u, 0x08u, 4u, 6u);
        vfpu::min_max(game.ctx, 0x05u, 0x05u, 0x07u, 3u, true);
    };
    const auto load_point = [&](u32 point) {
        vfpu::load_scalar(game.rt, game.ctx, 0x09u, point);
        vfpu::load_scalar(game.rt, game.ctx, 0x29u, point + 4u);
        vfpu::load_scalar(game.rt, game.ctx, 0x49u, point + 8u);
    };
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, address_of(render_state->seen.column[column]));
    load_point(points);
    vfpu::compare(game.ctx, 0x05u, 0x05u, 1u, 4u);              // vcmp.s tr, S110, S110
    vfpu::vector_init(game.ctx, 0x05u, 4u, false);              // vzero.q C110
    vfpu::transform(game.ctx, 0x08u, 0x20u, 0x09u, 4u, 3u);     // vhtfm4.q C200, E000, C210
    u32 left = count - 2u;
    vfpu::vector_init(game.ctx, 0x04u, 4u, false);              // vzero.q C100
    if (signed_of(left) >= 0) {
        bool more = true;
        while (more) {
            if (!vfpu::condition(game.ctx, 4u)) return 1u;
            frustum_step();
            vfpu::load_scalar(game.rt, game.ctx, 0x09u, points + 0xCu);
            vfpu::min_max(game.ctx, 0x04u, 0x04u, 0x06u, 3u, true);   // vmax.t C100, C100, C120
            vfpu::load_scalar(game.rt, game.ctx, 0x29u, points + 0x10u);
            vfpu::load_scalar(game.rt, game.ctx, 0x49u, points + 0x14u);
            vfpu::min_max(game.ctx, 0x08u, 0x05u, 0x04u, 3u, false);  // vmin.t C200, C110, C100
            points += 0xCu;
            vfpu::compare(game.ctx, 0x08u, 0x08u, 3u, 8u);            // vcmp.t ez, C200, C200
            vfpu::transform(game.ctx, 0x08u, 0x20u, 0x09u, 4u, 3u);   // vhtfm4.q C200, E000, C210
            more = left != 0u;
            left -= 1u;
        }
        if (!vfpu::condition(game.ctx, 4u)) return 1u;
    }
    frustum_step();
    vfpu::min_max(game.ctx, 0x04u, 0x04u, 0x06u, 3u, true);     // vmax.t C100, C100, C120
    vfpu::min_max(game.ctx, 0x08u, 0x05u, 0x04u, 3u, false);    // vmin.t C200, C110, C100
    vfpu::compare(game.ctx, 0x08u, 0x08u, 3u, 8u);              // vcmp.t ez, C200, C200
    return vfpu::condition(game.ctx, 4u) ? 0u : 1u;
}

// PspLists_keep_view: copies the 4x4 matrix get_projection_world_matrix(0x08D6D0E0) returns to the state block's +0x1290, through VFPU
// M000 (left loaded); v0 = the state block (0x08D6CE00).
GT_FUNCTION(0x08B5436Cu, PspLists_keep_view, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 matrix = get_projection_world_matrix(game, address_of(render_state->matrices));
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, matrix + 0x10u * column);
    for (u32 column = 0u; column < 4u; ++column)
        vfpu::store_quad(game.rt, game.ctx, column, address_of(render_state->seen.column[column]));
}

// Can any of `count` points (x y z each, at any alignment) be inside the view? 0 when all of them are outside
// one same plane of the view volume, by the matrix 0x08B56C34 gives.
GT_FUNCTION(0x08B543B4u, PspLists_any_point_visible, Word, (Game &game, u32 count, u32 points)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 matrix = get_projection_world_matrix(game, address_of(render_state->matrices));
    for (u32 column = 0u; column < 4u; ++column)
        vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + column * 0x10u);
    // One sign bit for each axis: every points so far is outside of that plane.
    u32 all_below = 0x00808080u;
    u32 all_above = 0x00808080u;
    do {
        const u32 x = unaligned_word(game, points);
        const u32 y = unaligned_word(game, points + 4u);
        const u32 z = unaligned_word(game, points + 8u);
        vfpu::move_to(game.ctx, x, 0x00u);
        vfpu::move_to(game.ctx, y, 0x20u);
        vfpu::move_to(game.ctx, z, 0x40u);
        vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 3u);
        vfpu::prefix(game.ctx, 1u, 0xF00FFu);  // the target reads as -w, -w, -w, -w
        vfpu::compare3(game.ctx, 0u, 1u, 1u, 4u, 5u);
        vfpu::prefix(game.ctx, 0u, 0xFFu);  // the source reads as w, w, w, w
        vfpu::compare3(game.ctx, 1u, 1u, 1u, 4u, 5u);
        vfpu::pack_ints(game.ctx, 1u, 0x00u, 0u, 4u);
        vfpu::pack_ints(game.ctx, 1u, 0x20u, 1u, 4u);
        vfpu::store_scalar(game.rt, game.ctx, 0x00u, address_of(local_C));
        all_below &= local_C;
        vfpu::store_scalar(game.rt, game.ctx, 0x20u, address_of(local_C));
        all_above &= local_C;
        if ((all_below | all_above) == 0u) return 1u;
        points += 0xCu;
        --count;
    } while (count != 0u);
    return 0u;
}

// PspLists_box_visible(a, b): a in VFPU C000 (S000..S002), b in C010 (S010..S012), then is_box_visible(0x08D6D0E0).
GT_FUNCTION(0x08B54474u, PspLists_box_visible, Word, (Game &game, u32 lowest, u32 highest)) {
    GT_FRAME(0x10u);
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, lowest + 4u * row);
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, 1u + row * 0x20u, highest + 4u * row);
    return is_box_visible(game, address_of(render_state->matrices));
}

} // namespace gt::game
