// Functions that share the helpers of this file.
#include "gt/types/08A0.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls the object's hook at vtable + offset when self's flag is set and x's alpha is at least 1.
void opaque_hook(Game &game, u32 self, u32 x, u32 flag, u32 offset) {
    if ((word(game, self + 416u) & flag) == 0u) return;
    if (mRenderContext_get_opacity(game, x) < 1.0f) return;
    call_virtual(game, x, offset, {x});
}

} // namespace

// draw_back_border(this, x): with flag 2 (+0x1A0), draws x's back pass: alpha squared (mRenderContext_get_opacity /
// mRenderContext_set_opacity), the matrix offset by +0x150 / +0x154 (translate_matrix), the hooks, draw_rounded_gradient_border with the
// blocks +0x160 / +0x180 at +0x158, then everything undone.
GT_FUNCTION(0x08A07B70u, draw_back_border, Void, (Game &game, Ptr<Object_08A076B4> self, Ptr<Object_08809BB0_1> x)) {
    if ((self->flags & 2u) == 0u) return;
    GT_FRAME(0x20u);
    const float alpha = mRenderContext_get_opacity(game, x);
    (void)mRenderContext_set_opacity(game, x, psp_mul(alpha, alpha));
    translate_matrix(game, func_089A8B20(game, x), self->translate_x, self->translate_y);
    opaque_hook(game, self, x, 16u, 336u);
    (void)call_virtual(game, x, 272u, {x, 0u});
    draw_rounded_gradient_border(game, self, x, address_of(self->back_block), self + 384u, self->back_radius);
    (void)call_virtual(game, x, 276u, {x});
    opaque_hook(game, self, x, 16u, 340u);
    translate_matrix(game, func_089A8B20(game, x), -self->translate_x, -self->translate_y);
    frame.close();
    mRenderContext_set_opacity(game, x, alpha);
}

// draw_front_border(this, x): with flag 1 (+0x1A0), draws x's front pass: alpha squared, the hooks (flag 8),
// draw_rounded_gradient_border with the block +0x130 and a local made from it (copy_vec4_over_default_2) at +0x120, alpha restored.
GT_FUNCTION(0x08A07CE0u, draw_front_border, Word, (Game &game, Ptr<Object_08A076B4> self, Ptr<Object_08809BB0_1> x)) {
    const Ptr<Object_08A076B4_2> block = address_of(self->front_block);
    if ((self->flags & 1u) == 0u) return 0u;
    GT_FRAME(0x40u);
    const float alpha = mRenderContext_get_opacity(game, x);
    (void)mRenderContext_set_opacity(game, x, psp_mul(alpha, alpha));
    opaque_hook(game, self, x, 8u, 336u);
    (void)call_virtual(game, x, 272u, {x, 1u});
    copy_vec4_over_default_2(game, frame.at(0u), block);
    put(game, frame.at(16u), block->f10);
    put(game, frame.at(12u), 0u);
    draw_rounded_gradient_border(game, self, x, block, frame.at(0u), self->front_radius);
    (void)call_virtual(game, x, 276u, {x});
    opaque_hook(game, self, x, 8u, 340u);
    return mRenderContext_set_opacity(game, x, alpha);
}

} // namespace gt::game
