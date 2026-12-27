// Structured rewrites of functions from 08882DC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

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
    Frame frame(game, 0xE0u);
    const u32 viewport = frame.at(0u);
    const u32 saved_matrix = frame.at(0x10u);
    const u32 matrix = frame.at(0x50u);
    const u32 first_state = func_08AF2924(game, pointer_cast<Object_08AF2924>(graphics));
    const u32 second_state = func_08AF2834(game, pointer_cast<Object_08AF2834>(graphics));
    const u32 third_state = func_08AF2840(game, pointer_cast<Object_08AF2840>(graphics));
    put(game, frame.at(0x90u), third_state);
    func_08AF284C(game, graphics, 0u);
    func_08AF2858(game, graphics, 0u);
    func_08B56A00(game, 1u);
    func_08B567F4(game, matrix);
    float scale = float_at(game, matrix) * float_of(0x3FE38E39u);  // 16 / 9
    scale = scale / float_at(game, matrix + 0x14u);
    const float margin_ratio = float_of(0x3DF5C28Fu);  // 0.12
    scale = scale * float_of(0x3EB33333u);             // 0.35
    func_08B551D0(game, viewport, viewport + 4u, viewport + 8u, viewport + 0xCu);
    const float full_width = static_cast<float>(s32_at(game, viewport + 8u));
    const float full_height = static_cast<float>(s32_at(game, viewport + 0xCu));
    const u32 x = word(game, viewport);
    const u32 y = word(game, viewport + 4u);
    const u32 width = x + static_cast<u32>(gt::trunc_word(psp_mul(scale, full_width)));
    u32 left = x + static_cast<u32>(gt::trunc_word(psp_mul(scale * -0.5f + 0.5f, full_width)));
    const u32 height = y + static_cast<u32>(gt::trunc_word(psp_mul(full_height, margin_ratio)));
    const u32 top = y;
    func_08B58A54(game, left, top, width, height);
    func_08B58978(game, left, top, width, height);
    u32 bottom = top + height;
    const u32 right = left + width;
    func_08B562E0(game, psp_mul(margin_ratio / scale, 2.5f), 2.5f, 1.0f);
    func_08B540E0(game, float_of(0x3DAC0831u));  // 0.084
    func_08B56A00(game, 0u);
    func_08B587F8(game, 1u);
    func_08B567F4(game, saved_matrix);
    func_08B56510(game);
    func_08B562E0(game, 1.0f, 1.0f, -1.0f);
    func_08B566BC(game, saved_matrix);
    func_08AF2930(game, graphics, 2u);
    func_08B58218(game, 4u);
    const u32 widget = self->fB84;
    call_virtual(game, widget, 0u, {widget, graphics});
    func_08B587F8(game, 0u);
    func_08B58874(game, 0x70u);
    func_08B58A74(game, 1u);
    func_08B581BC(game, 0.0f);
    func_08B58218(game, 4u);
    func_08B581BC(game, 1.0f);
    func_08B540E0(game, 1.0f);
    func_08B58A54(game, word(game, viewport), word(game, viewport + 4u), word(game, viewport + 8u), word(game, viewport + 0xCu));
    func_08B58978(game, word(game, viewport), word(game, viewport + 4u), word(game, viewport + 8u), word(game, viewport + 0xCu));
    func_08AFBF3C(game);
    func_08B54FB8(game, 2u);
    func_08B5A838(game, 0.0f, 0.0f, 0.0f, 1.0f);
    func_08B5547C(game, left, bottom, left, top);
    func_08B5547C(game, right - 1u, bottom, right - 1u, top);
    bottom -= 1u;
    func_08B5547C(game, left, bottom, right, bottom);
    func_08AF2930(game, graphics, first_state);
    func_08AF284C(game, graphics, second_state);
    func_08AF2858(game, graphics, word(game, frame.at(0x90u)));
    return func_08AF2864(game, pointer_cast<Object_08AF2864>(graphics));
}

} // namespace gt::game
