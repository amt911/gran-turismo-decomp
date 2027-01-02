// How big something is on the screen, and whether it is on it.
#include "gt/functions/08B5.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/vector_math.hpp"

namespace gt::game {

using namespace structured;

// PspLists_set_size_scale(x): the float at 0x08CE0DD0 = x * K, K the float at 0x08CB6190.
GT_FUNCTION(0x08B540E0u, PspLists_set_size_scale, Void, (Game &game, float scale)) {
    const float size_scale = hot::psp_mul(scale, g_size_scale_factor);
    g_size_scale = size_scale;
}

GT_FUNCTION(0x08B540F8u, func_08B540F8, Float, (Game &game)) {
    return g_size_scale;
}

// How far apart on the screen are the point at `vector` and another one at `offset` from it (after the first of the two matrices), times `scale`.
GT_FUNCTION(0x08B54104u, compute_projected_distance, Float, (Game &game, u32 vector, u32 first_matrix, u32 second_matrix, float scale, math::Vector offset)) {
    const math::Matrix first = math::load_matrix(game, first_matrix), second = math::load_matrix(game, second_matrix);
    const math::Vector point = math::transform(first, math::load_vector3(game, vector, 1.0f));
    const math::Vector one = math::transform(second, point), other = math::transform(second, point + offset);
    const float nearness = 1.0f / one.w;
    const math::Vector between = one * nearness - other * nearness;
    return psp_mul(scale, std::fabs(std::sqrt(math::dot3(between, between))));
}

// Loads the vector at 0x08CB6A40 and tail calls 0x08B54104 with the state block's words +0xFE0 / +0xFE4 and the
// state's signed halfword +0x136 times the float at 0x08CB6194.
GT_FUNCTION(0x08B54180u, get_projected_height_in_view, Float, (Game &game, u32 vector)) {
    const u32 half = static_cast<u32>(render_state->view_height);
    const u32 projection_matrix = render_state->matrices.projection;
    const u32 world_matrix = render_state->matrices.world;
    const math::Vector offset = math::load_vector(game, data_projected_height_view_constants);
    const float count = static_cast<float>(static_cast<s32>(half));
    const float scaled_height = hot::psp_mul(count, g_projected_height_scale);
    return compute_projected_distance(game, vector, world_matrix, projection_matrix, scaled_height, offset);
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
    const math::Vector offset = math::load_vector(game, data_size_on_screen_constants);
    return compute_projected_distance(game, self, handle, result, size_scale, offset);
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
    const math::Vector offset = math::load_vector(game, data_list_size_with_constants);
    return compute_projected_distance(game, point, handle, result, size_scale, offset);
}

// PspLists_size_on_screen with other constants:
GT_FUNCTION(0x08B54264u, get_size_on_screen, Float, (Game &game, u32 vector)) {
    const math::Vector offset = math::load_vector(game, data_screen_size_column_constants);
    const u32 projection_matrix = render_state->matrices.projection;
    const float size_scale = g_size_scale;
    const u32 world_matrix = render_state->matrices.world;
    return compute_projected_distance(game, vector, world_matrix, projection_matrix, size_scale, offset);
}

// PspLists_size_on_screen: with the vector at 0x08CB6A80, compute_projected_distance(a0, the words at
// 0x08D6DDE0 / 0x08D6DDE4, f12 = the float at 0x08CE0DD0).
GT_FUNCTION(0x08B54288u, PspLists_size_on_screen, Float, (Game &game, u32 point)) {
    const math::Vector offset = math::load_vector(game, data_list_size_column_constants);
    const u32 projection_matrix = render_state->matrices.projection;
    const float size_scale = g_size_scale;
    const u32 world_matrix = render_state->matrices.world;
    return compute_projected_distance(game, point, world_matrix, projection_matrix, size_scale, offset);
}

// Can any of `count` points (three floats each) be inside the view that PspLists_keep_view kept? 0 when all of them are beyond one same side of it.
GT_FUNCTION(0x08B542ACu, are_points_in_view, Word, (Game &game, u32 count, u32 points)) {
    const math::Matrix seen = math::load_matrix(game, address_of(render_state->seen.column[0u]));
    // For each of the three axes: is any point so far on the inner side of each of the two planes?
    bool under_top[3] = {}, over_bottom[3] = {};
    do {
        const math::Vector at = math::transform(seen, math::load_vector3(game, points, 1.0f));
        const float axes[3] = {at.x, at.y, at.z};
        bool all = true;
        for (u32 axis = 0u; axis < 3u; ++axis) {
            under_top[axis] |= axes[axis] < at.w;
            over_bottom[axis] |= axes[axis] >= -at.w;
            all &= under_top[axis] && over_bottom[axis];
        }
        if (all) return 1u;
        points += 0xCu;
        --count;
    } while (signed_of(count) > 0);
    return 0u;
}

// PspLists_keep_view: copies the 4x4 matrix get_projection_world_matrix(0x08D6D0E0) returns to the state block's +0x1290
// M000 (left loaded); v0 = the state block (0x08D6CE00).
GT_FUNCTION(0x08B5436Cu, PspLists_keep_view, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 matrix = get_projection_world_matrix(game, address_of(render_state->matrices));
    math::store(game, address_of(render_state->seen.column[0u]), math::load_matrix(game, matrix));
}

// Can any of `count` points (x y z each, at any alignment) be inside the view? 0 when all of them are outside
// one same plane of the view volume, by the matrix 0x08B56C34 gives.
GT_FUNCTION(0x08B543B4u, PspLists_any_point_visible, Word, (Game &game, u32 count, u32 points)) {
    GT_FRAME(0x10u);
    const math::Matrix matrix = math::load_matrix(game, get_projection_world_matrix(game, address_of(render_state->matrices)));
    // Before which of two numbers comes the other, also when one is not a number: then their bits say it, as the original does.
    const auto below = [](float a, float b) {
        if (!std::isnan(a - b)) return a - b < 0.0f;
        const auto order = [](float of) { const auto size = static_cast<s32>(bits_of(of) & 0x7FFFFFFFu); return std::signbit(of) ? -size : size; };
        return order(a) < order(b);
    };
    // For each of the three axes: is every point so far beyond that side of the view?
    bool all_below[3] = {true, true, true}, all_above[3] = {true, true, true};
    do {
        const math::Vector at = math::transform(matrix, math::load_vector3(game, points, 1.0f));
        const float axes[3] = {at.x, at.y, at.z};
        bool outside = false;
        for (u32 axis = 0u; axis < 3u; ++axis) {
            all_below[axis] &= below(axes[axis], -at.w);
            all_above[axis] &= below(at.w, axes[axis]);
            outside |= all_below[axis] || all_above[axis];
        }
        if (!outside) return 1u;
        points += 0xCu;
        --count;
    } while (count != 0u);
    return 0u;
}

// Is any part of the box between two corners inside the view?
GT_FUNCTION(0x08B54474u, PspLists_box_visible, Word, (Game &game, u32 lowest, u32 highest)) {
    GT_FRAME(0x10u);
    return is_box_visible(game, address_of(render_state->matrices), math::load_vector3(game, lowest, 0.0f), math::load_vector3(game, highest, 0.0f));
}

} // namespace gt::game
