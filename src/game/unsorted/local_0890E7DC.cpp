// Functions that share the helpers of this file.
#include "gt/functions/0890.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Which NaN two NaN operands leave depends on their order in the compiled original; a plain product or sum lets the compiler swap them.
inline float ordered_mul(float first, float second) { return std::isnan(first) ? first + first : psp_mul(first, second); }
inline float ordered_add(float first, float second) { return std::isnan(first) ? first + first : first + second; }
// Subdivides the line from (left, top) to (right, bottom) into as many pieces as the smaller scaled extent allows
// (one per 64 units of the wider extent), calling render::draw_textured_rectangle_scaled for each piece from start to end along the second axis.
void subdivide_pairs(Game &game, float left, float top, float right, float bottom, float start_u, float start_v, float end_u, float end_v) {
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const float scale = 0.015625f;
    const float width = right - left;
    const float height = end_u - start_u;
    const float scaled_width = ordered_mul(float_of(bits_of(width) & 0x7FFFFFFFu), scale);
    const float scaled_height = ordered_mul(float_of(bits_of(height) & 0x7FFFFFFFu), scale);
    const bool first_narrower = scaled_width < scaled_height;
    local_4 = scaled_width;
    local_0 = scaled_height;
    const float picked = first_narrower ? scaled_height : scaled_width;
    const float result = ceil_float_2(game, picked);
    const u32 steps = truncated_word(result);
    const float step = static_cast<float>(static_cast<s32>(steps));
    const float step_height = height / step;
    const float step_width = width / step;
    if (static_cast<s32>(steps) > 0) {
        float x = left;
        float u = start_u;
        u32 count = 0u;
        do {
            const float next_x = ordered_add(x, step_width);
            const float next_u = ordered_add(u, step_height);
            ++count;
            render::draw_textured_rectangle_scaled(game, x, top, next_x, bottom, u, start_v, next_u, end_v);
            x = next_x;
            u = next_u;
        } while (steps != count);
    }
}

} // namespace

// Steps between two line segments (see subdivide_pairs); takes the eight corner coordinates.
GT_FUNCTION(0x0890E7DCu, subdivide_quad_segments, Void, (Game &game, float left, float top, float right, float bottom, float start_u, float start_v, float end_u, float end_v)) {
    subdivide_pairs(game, left, top, right, bottom, start_u, start_v, end_u, end_v);
}

// Copy of 0890E7DC (see subdivide_pairs); takes the eight corner coordinates.
GT_FUNCTION(0x089C5394u, subdivide_pairs_2, Void, (Game &game, float left, float top, float right, float bottom, float start_u, float start_v, float end_u, float end_v)) {
    subdivide_pairs(game, left, top, right, bottom, start_u, start_v, end_u, end_v);
}

// Copy of 0890E7DC (see subdivide_pairs); takes the eight corner coordinates.
GT_FUNCTION(0x08AF5040u, subdivide_textured_rectangle, Void, (Game &game, float left, float top, float right, float bottom, float start_u, float start_v, float end_u, float end_v)) {
    subdivide_pairs(game, left, top, right, bottom, start_u, start_v, end_u, end_v);
}

} // namespace gt::game
