// Structured rewrites of functions from 08961928 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961928 {

using namespace gt::game::structured;

// Destructor body: drops the member at self+0x40, the list at self+8, then the shared block at self+4 (the last destroy
// is a tail call). a0 = self.
void func_08962980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block = 0u;
    u32 destroy = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08B28BE0u, {self + 0x40u});
        call(rt, ctx, 0x08BE4084u, {self + 8u});
        block = word(rt, self + 4u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        const u32 table = word(rt, block);
        destroy = word(rt, table + 0xCu);
        give(ctx, table);
    }
    tail_call(ctx, destroy, {block});
}

} // namespace st_08961928
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08961928;

// Sets the vtable 0x08CC6970 at self, destroys the object at self+0x20 (0x08A5B930) when there is one, then tail-calls
// 0x089BA380 with self.
GT_FUNCTION(0x08965A80u, func_08965A80, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(game, self, 0x08CC6970u);
        const u32 member = word(game, self + 0x20u);
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_089BA380(game, self);
}

// Tail-calls the virtual +0x20C of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
GT_FUNCTION(0x089660A0u, func_089660A0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, self);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x20Cu), {self, a1}).v0;
}

// Tail-calls the virtual +0x214 of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
GT_FUNCTION(0x089660C0u, func_089660C0, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x214u), {self}).v0;
}

// Returns 1 (in v0 and v1) when 0x08966168(self) is nonzero, else 1 when 0x08965CE8(self) is nonzero, else 0.
GT_FUNCTION(0x08966174u, func_08966174, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    u32 found = 1u;
    if (func_08966168(game, self) == 0u) found = func_08965CE8(game, self) != 0u ? 1u : 0u;
    return found;
}

// (self, out0, out1, out2, out3): when 0x08966174(self) allows, stores the transform block's four signed halfwords
// (+0x28..+0x2E) in the non-null outputs, else stores 0 in each.
GT_FUNCTION(0x08966B20u, func_08966B20, Void, (Game &game, u32 self, u32 out0, u32 out1, u32 out2, u32 out3)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}});
    if (func_08966174(game, self) != 0u) {
        if (out0 != 0u) put(game, out0, static_cast<u32>(s16_at(game, word(game, self + 0x80u) + 0x28u)));
        if (out1 != 0u) put(game, out1, static_cast<u32>(s16_at(game, word(game, self + 0x80u) + 0x2Au)));
        if (out2 != 0u) put(game, out2, static_cast<u32>(s16_at(game, word(game, self + 0x80u) + 0x2Cu)));
        if (out3 != 0u) put(game, out3, static_cast<u32>(s16_at(game, word(game, self + 0x80u) + 0x2Eu)));
    } else {
        if (out0 != 0u) put(game, out0, 0u);
        if (out1 != 0u) put(game, out1, 0u);
        if (out2 != 0u) put(game, out2, 0u);
        if (out3 != 0u) put(game, out3, 0u);
    }
}

// Tail-calls the virtual +0x1B4 of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
GT_FUNCTION(0x089674D8u, func_089674D8, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x1B4u), {self}).v0;
}

// When self (a0) is not null, destroys the holder at self+0x24 (0x08A5B9EC) and tail-calls 0x08A5BC54(self, 0x2C, 4);
// a null self returns.
GT_FUNCTION(0x08968F98u, func_08968F98, Void, (Game &game, u32 self)) {
    if (self == 0u) return;
    {
        Frame frame(game, 0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        gt_core_holder_destroy(game, self + 0x24u);
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game

GT_DECOMP(0x08962980u, gt::game::st_08961928::func_08962980, gt::ReturnKind::Word);
