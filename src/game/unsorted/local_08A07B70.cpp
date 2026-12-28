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
    if (func_089A8BF4(game, x) < 1.0f) return;
    call_virtual(game, x, offset, {x});
}

} // namespace

// func_08A07B70(this, x): with flag 2 (+0x1A0), draws x's back pass: alpha squared (func_089A8BF4 /
// func_089A8C0C), the matrix offset by +0x150 / +0x154 (func_089C3DA8), the hooks, func_08A076B4 with the
// blocks +0x160 / +0x180 at +0x158, then everything undone.
GT_FUNCTION(0x08A07B70u, func_08A07B70, Void, (Game &game, Ptr<Object_08A076B4> self, Ptr<Object_08809BB0_1> x)) {
    if ((self->f1A0 & 2u) == 0u) return;
    Frame frame(game, 0x20u);
    const float alpha = func_089A8BF4(game, x);
    (void)func_089A8C0C(game, x, psp_mul(alpha, alpha));
    func_089C3DA8(game, func_089A8B20(game, x), self->f150, self->f154);
    opaque_hook(game, self, x, 16u, 336u);
    (void)call_virtual(game, x, 272u, {x, 0u});
    func_08A076B4(game, self, x, address_of(self->f160), self + 384u, self->f158);
    (void)call_virtual(game, x, 276u, {x});
    opaque_hook(game, self, x, 16u, 340u);
    func_089C3DA8(game, func_089A8B20(game, x), -self->f150, -self->f154);
    frame.close();
    func_089A8C0C(game, x, alpha);
}

// func_08A07CE0(this, x): with flag 1 (+0x1A0), draws x's front pass: alpha squared, the hooks (flag 8),
// func_08A076B4 with the block +0x130 and a local made from it (func_0896418C) at +0x120, alpha restored.
GT_FUNCTION(0x08A07CE0u, func_08A07CE0, Word, (Game &game, Ptr<Object_08A076B4> self, Ptr<Object_08809BB0_1> x)) {
    const Ptr<Object_08A076B4_2> block = address_of(self->f130);
    if ((self->f1A0 & 1u) == 0u) return 0u;
    Frame frame(game, 0x40u);
    const float alpha = func_089A8BF4(game, x);
    (void)func_089A8C0C(game, x, psp_mul(alpha, alpha));
    opaque_hook(game, self, x, 8u, 336u);
    (void)call_virtual(game, x, 272u, {x, 1u});
    func_0896418C(game, frame.at(0u), block);
    put(game, frame.at(16u), block->f10);
    put(game, frame.at(12u), 0u);
    func_08A076B4(game, self, x, block, frame.at(0u), self->f120);
    (void)call_virtual(game, x, 276u, {x});
    opaque_hook(game, self, x, 8u, 340u);
    return func_089A8C0C(game, x, alpha);
}

} // namespace gt::game
