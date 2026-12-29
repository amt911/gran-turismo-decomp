// Structured rewrites of functions from 08882DC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/transforms.hpp"
#include "gt/render/visibility.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Draws the widget at self+0xB84 (self = a0) with the graphics context (a1): clips to a centred box at the top of the
// viewport, lets the widget draw itself through virtual slot 0, restores the state and draws the box edges.
// Leaves v0 = 0 when the widget is missing.
GT_FUNCTION(0x0889973Cu, func_0889973C, Word, (Game &game, Ptr<Object_0889973C> self, Ptr<Object_0889973C_1> graphics)) {
    if (self->fB84 == 0u) {
        return 0u;
    }
    GT_FRAME(0xE0u);
    GT_LOCAL(u32[4], viewport, 0u);
    const u32 saved_matrix = frame.at(0x10u);
    const u32 matrix = frame.at(0x50u);
    const u32 first_state = func_08AF2924(game, pointer_cast<Object_08AF2924>(graphics));
    const u32 second_state = func_08AF2834(game, pointer_cast<Object_08AF2834>(graphics));
    const u32 third_state = func_08AF2840(game, pointer_cast<Object_08AF2840>(graphics));
    put(game, frame.at(0x90u), third_state);
    func_08AF284C(game, graphics, 0u);
    func_08AF2858(game, graphics, 0u);
    render::select_matrices(game, 1u);
    render::store_matrix(game, matrix);
    float scale = float_at(game, matrix) * float_of(0x3FE38E39u);  // 16 / 9
    scale = scale / float_at(game, matrix + 0x14u);
    const float margin_ratio = float_of(0x3DF5C28Fu);  // 0.12
    scale = scale * float_of(0x3EB33333u);             // 0.35
    render::get_viewport(game, address_of(viewport[0]), address_of(viewport[1]), address_of(viewport[2]), address_of(viewport[3]));
    const float full_width = static_cast<float>(s32_at(game, address_of(viewport[2])));
    const float full_height = static_cast<float>(s32_at(game, address_of(viewport[3])));
    const u32 x = viewport[0];
    const u32 y = viewport[1];
    const u32 width = x + static_cast<u32>(gt::trunc_word(psp_mul(scale, full_width)));
    u32 left = x + static_cast<u32>(gt::trunc_word(psp_mul(scale * -0.5f + 0.5f, full_width)));
    const u32 height = y + static_cast<u32>(gt::trunc_word(psp_mul(full_height, margin_ratio)));
    const u32 top = y;
    render::set_viewport(game, left, top, width, height);
    render::set_scissor(game, left, top, width, height);
    u32 bottom = top + height;
    const u32 right = left + width;
    render::scale(game, psp_mul(margin_ratio / scale, 2.5f), 2.5f, 1.0f);
    render::set_size_scale(game, float_of(0x3DAC0831u));  // 0.084
    render::select_matrices(game, 0u);
    render::set_front_face(game, 1u);
    render::store_matrix(game, saved_matrix);
    render::load_identity(game);
    render::scale(game, 1.0f, 1.0f, -1.0f);
    render::multiply_matrix(game, saved_matrix);
    func_08AF2930(game, graphics, 2u);
    render::clear(game, 4u);
    const u32 widget = self->fB84;
    call_virtual(game, widget, 0u, {widget, graphics});
    render::set_front_face(game, 0u);
    render::enable(game, 0x70u);
    render::set_depth_written(game, 1u);
    render::set_clear_depth(game, 0.0f);
    render::clear(game, 4u);
    render::set_clear_depth(game, 1.0f);
    render::set_size_scale(game, 1.0f);
    render::set_viewport(game, viewport[0], viewport[1], viewport[2], viewport[3]);
    render::set_scissor(game, viewport[0], viewport[1], viewport[2], viewport[3]);
    func_08AFBF3C(game);
    render::disable(game, 2u);
    render::set_colour_from(game, 0.0f, 0.0f, 0.0f, 1.0f);
    render::fill_rectangle(game, left, bottom, left, top);
    render::fill_rectangle(game, right - 1u, bottom, right - 1u, top);
    bottom -= 1u;
    render::fill_rectangle(game, left, bottom, right, bottom);
    func_08AF2930(game, graphics, first_state);
    func_08AF284C(game, graphics, second_state);
    func_08AF2858(game, graphics, word(game, frame.at(0x90u)));
    return func_08AF2864(game, pointer_cast<Object_08AF2864>(graphics));
}

} // namespace gt::game
