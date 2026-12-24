// Structured rewrites of functions from 08882DC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08882DC0 {

using namespace gt::game::structured;

// Draws the widget at self+0xB84 (self = a0) with the graphics context (a1): clips to a centred box at the top of the
// viewport, lets the widget draw itself through virtual slot 0, restores the state and draws the box edges.
// Leaves v0 = 0 when the widget is missing.
void func_0889973C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 graphics = argument(ctx, 1);
    if (word(rt, self + 0xB84u) == 0u) {
        give(ctx, 0u);
        return;
    }
    GuestFrame frame(ctx, 0xE0u);
    const u32 viewport = frame.at(0u);
    const u32 saved_matrix = frame.at(0x10u);
    const u32 matrix = frame.at(0x50u);
    const u32 first_state = call(rt, ctx, 0x08AF2924u, {graphics});
    const u32 second_state = call(rt, ctx, 0x08AF2834u, {graphics});
    const u32 third_state = call(rt, ctx, 0x08AF2840u, {graphics});
    put(rt, frame.at(0x90u), third_state);
    call(rt, ctx, 0x08AF284Cu, {graphics, 0u});
    call(rt, ctx, 0x08AF2858u, {graphics, 0u});
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B567F4u, {matrix});
    float scale = float_at(rt, matrix) * float_of(0x3FE38E39u);  // 16 / 9
    scale = scale / float_at(rt, matrix + 0x14u);
    const float margin_ratio = float_of(0x3DF5C28Fu);  // 0.12
    scale = scale * float_of(0x3EB33333u);             // 0.35
    call(rt, ctx, 0x08B551D0u, {viewport, viewport + 4u, viewport + 8u, viewport + 0xCu});
    const float full_width = static_cast<float>(s32_at(rt, viewport + 8u));
    const float full_height = static_cast<float>(s32_at(rt, viewport + 0xCu));
    const u32 x = word(rt, viewport), y = word(rt, viewport + 4u);
    const u32 width = x + static_cast<u32>(gt::trunc_word(psp_mul(scale, full_width)));
    u32 left = x + static_cast<u32>(gt::trunc_word(psp_mul(scale * -0.5f + 0.5f, full_width)));
    const u32 height = y + static_cast<u32>(gt::trunc_word(psp_mul(full_height, margin_ratio)));
    const u32 top = y;
    give(ctx, 0u);
    call(rt, ctx, 0x08B58A54u, {left, top, width, height});
    call(rt, ctx, 0x08B58978u, {left, top, width, height});
    u32 bottom = top + height;
    const u32 right = left + width;
    call(rt, ctx, 0x08B562E0u, {}, {psp_mul(margin_ratio / scale, 2.5f), 2.5f, 1.0f});
    call(rt, ctx, 0x08B540E0u, {}, {float_of(0x3DAC0831u)});  // 0.084
    call(rt, ctx, 0x08B56A00u, {0u});
    call(rt, ctx, 0x08B587F8u, {1u});
    call(rt, ctx, 0x08B567F4u, {saved_matrix});
    call(rt, ctx, 0x08B56510u);
    call(rt, ctx, 0x08B562E0u, {}, {1.0f, 1.0f, -1.0f});
    call(rt, ctx, 0x08B566BCu, {saved_matrix});
    call(rt, ctx, 0x08AF2930u, {graphics, 2u});
    call(rt, ctx, 0x08B58218u, {4u});
    const u32 widget = word(rt, self + 0xB84u);
    call_virtual(rt, ctx, widget, 0u, {widget, graphics});
    call(rt, ctx, 0x08B587F8u, {0u});
    call(rt, ctx, 0x08B58874u, {0x70u});
    call(rt, ctx, 0x08B58A74u, {1u});
    call(rt, ctx, 0x08B581BCu, {}, {0.0f});
    call(rt, ctx, 0x08B58218u, {4u});
    call(rt, ctx, 0x08B581BCu, {}, {1.0f});
    call(rt, ctx, 0x08B540E0u, {}, {1.0f});
    call(rt, ctx, 0x08B58A54u,
         {word(rt, viewport), word(rt, viewport + 4u), word(rt, viewport + 8u), word(rt, viewport + 0xCu)});
    call(rt, ctx, 0x08B58978u,
         {word(rt, viewport), word(rt, viewport + 4u), word(rt, viewport + 8u), word(rt, viewport + 0xCu)});
    call(rt, ctx, 0x08AFBF3Cu);
    call(rt, ctx, 0x08B54FB8u, {2u});
    call(rt, ctx, 0x08B5A838u, {}, {0.0f, 0.0f, 0.0f, 1.0f});
    call(rt, ctx, 0x08B5547Cu, {left, bottom, left, top});
    call(rt, ctx, 0x08B5547Cu, {right - 1u, bottom, right - 1u, top});
    bottom -= 1u;
    call(rt, ctx, 0x08B5547Cu, {left, bottom, right, bottom});
    call(rt, ctx, 0x08AF2930u, {graphics, first_state});
    call(rt, ctx, 0x08AF284Cu, {graphics, second_state});
    call(rt, ctx, 0x08AF2858u, {graphics, word(rt, frame.at(0x90u))});
    call(rt, ctx, 0x08AF2864u, {graphics});
}

} // namespace st_08882DC0
} // namespace gt::game

GT_DECOMP(0x0889973Cu, gt::game::st_08882DC0::func_0889973C, gt::ReturnKind::Word);
