// Structured rewrites of functions from 0887894C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0887.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object method (a0 = object): builds a pair of shared pointers and a temporary, converts the pair into the frame,
// frees the pair's first word when non-null, then runs 0x0896275C(object) and clears +0x30 and +0x2C.
GT_FUNCTION(0x0887B060u, func_0887B060, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 pair = frame.at(4u);
    func_08B9AB4C(game, pair);
    func_08B9A958(game, self + 0x10u, pair);
    func_08B8ED98(game, frame.at(0x10u));
    func_08B8FE44(game, word(game, frame.at(4u)), word(game, frame.at(8u)), frame.at(0u));
    const u32 pending = word(game, frame.at(4u));
    if (pending != 0u) gt_libc_free(game, pending);
    func_0896275C(game, self);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x2Cu, 0u);
}

// Object method (a0 = self, a1 = source, a2 = second): stores source and second at +0x2C/+0x30, builds two shared
// pointers through 0x08963418 and assigns them to self->+0/+4 and +8/+0xC (retain new block, release old), then
// releases the temporary and finishes with 0x0887B40C(self, 0, 0).
GT_FUNCTION(0x0887B980u, func_0887B980, Void, (Game &game, u32 self, u32 source, u32 second)) {
    Frame frame(game, 0x40u);
    put(game, self + 0x2Cu, source);
    put(game, self + 0x30u, second);
    put(game, frame.at(0u), source);
    put(game, frame.at(4u), second);
    func_08963418(game, frame.at(8u), frame.at(0u));
    const auto assign_slot = [&](u32 slot, u32 block) {
        if (block != word(game, slot)) {
            retain_block(game, block);
            release_block(game, word(game, slot));
            put(game, slot, block);
        }
    };
    put(game, self, word(game, frame.at(8u)));
    assign_slot(self + 4u, word(game, frame.at(0xCu)));
    put(game, self + 8u, word(game, frame.at(0x10u)));
    assign_slot(self + 0xCu, word(game, frame.at(0x14u)));
    func_08B8ED98(game, frame.at(8u));
    func_0887B40C(game, self, 0u, 0u);
}

// Object method (a0 = self, a1 = value): runs 0x0887BB3C(self->+4) and tail-calls 0x0887B768(self->+4, value).
GT_FUNCTION(0x0887BC90u, func_0887BC90, Word, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        func_0887BB3C(game, word(game, self + 4u));
    }
    return func_0887B768(game, word(game, self + 4u), value);
}

// Object method (a0 = object) returning float: the virtual +0x3C of object->+0x50 (tail call), or 0.0f when null.
GT_FUNCTION(0x0887D310u, func_0887D310, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x50u);
    if (object == 0u) return 0.0f;
    const u32 target = word(game, word(game, object) + 0x3Cu);
    return call_pointer(game, target, {object}).f0;
}

// Object method (a0 = object): the virtual +0x20 of object->+0x50 (tail call); nothing when it is null.
GT_FUNCTION(0x0887D33Cu, func_0887D33C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 child = word(game, a0 + 0x50u);
    if (child == 0u) return;
    const u32 target = word(game, word(game, child) + 0x20u);
    call_address(game, target, {child, a1});
}

} // namespace gt::game
