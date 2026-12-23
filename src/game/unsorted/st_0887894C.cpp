// Structured rewrites of functions from 0887894C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887894C {

using namespace gt::game::structured;

// Object method (a0 = object): builds a pair of shared pointers and a temporary, converts the pair into the frame,
// frees the pair's first word when non-null, then runs 0x0896275C(object) and clears +0x30 and +0x2C.
void func_0887B060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 pair = frame.at(4u);
    call(rt, ctx, 0x08B9AB4Cu, {pair});
    call(rt, ctx, 0x08B9A958u, {self + 0x10u, pair});
    call(rt, ctx, 0x08B8ED98u, {frame.at(0x10u)});
    call(rt, ctx, 0x08B8FE44u, {word(rt, frame.at(4u)), word(rt, frame.at(8u)), frame.at(0u)});
    const u32 pending = word(rt, frame.at(4u));
    give(ctx, pending);
    if (pending != 0u) call(rt, ctx, 0x08B35254u, {pending});
    call(rt, ctx, 0x0896275Cu, {self});
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x2Cu, 0u);
}

// Object method (a0 = self, a1 = source, a2 = second): stores source and second at +0x2C/+0x30, builds two shared
// pointers through 0x08963418 and assigns them to self->+0/+4 and +8/+0xC (retain new block, release old), then
// releases the temporary and finishes with 0x0887B40C(self, 0, 0).
void func_0887B980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    put(rt, self + 0x2Cu, source);
    put(rt, self + 0x30u, second);
    put(rt, frame.at(0u), source);
    put(rt, frame.at(4u), second);
    call(rt, ctx, 0x08963418u, {frame.at(8u), frame.at(0u)});
    const auto assign_slot = [&](u32 slot, u32 block) {
        if (block != word(rt, slot)) {
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, slot));
            put(rt, slot, block);
        }
    };
    put(rt, self, word(rt, frame.at(8u)));
    assign_slot(self + 4u, word(rt, frame.at(0xCu)));
    put(rt, self + 8u, word(rt, frame.at(0x10u)));
    assign_slot(self + 0xCu, word(rt, frame.at(0x14u)));
    call(rt, ctx, 0x08B8ED98u, {frame.at(8u)});
    call(rt, ctx, 0x0887B40Cu, {self, 0u, 0u});
}

// Object method (a0 = self, a1 = value): runs 0x0887BB3C(self->+4) and tail-calls 0x0887B768(self->+4, value).
void func_0887BC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0887BB3Cu, {word(rt, self + 4u)});
    }
    tail_call(ctx, 0x0887B768u, {word(rt, self + 4u), value});
}

// Object method (a0 = object) returning float: the virtual +0x3C of object->+0x50 (tail call), or 0.0f when null.
void func_0887D310(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x50u);
    give_float(ctx, 0.0f);
    if (object == 0u) return;
    const u32 target = word(rt, word(rt, object) + 0x3Cu);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Object method (a0 = object): the virtual +0x20 of object->+0x50 (tail call); nothing when it is null.
void func_0887D33C(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, argument(ctx, 0) + 0x50u);
    if (child == 0u) return;
    const u32 target = word(rt, word(rt, child) + 0x20u);
    give(ctx, target);
    tail_call(ctx, target, {child});
}

} // namespace st_0887894C
} // namespace gt::game

GT_DECOMP(0x0887B060u, gt::game::st_0887894C::func_0887B060, gt::ReturnKind::Word);
GT_DECOMP(0x0887B980u, gt::game::st_0887894C::func_0887B980, gt::ReturnKind::Word);
GT_DECOMP(0x0887BC90u, gt::game::st_0887894C::func_0887BC90, gt::ReturnKind::Word);
GT_DECOMP(0x0887D310u, gt::game::st_0887894C::func_0887D310, gt::ReturnKind::Float);
GT_DECOMP(0x0887D33Cu, gt::game::st_0887894C::func_0887D33C, gt::ReturnKind::Word);
