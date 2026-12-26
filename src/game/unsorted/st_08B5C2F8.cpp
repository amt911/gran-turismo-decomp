// Structured rewrites of functions from 08B5C2F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reference-counted pointer assignment: retains *other through 0x08B6085C(*other, 1), drops the old *self with
// 0x08B60804(old, -1) and, when that answers 1 and old is non-null, releases it with 0x08B5CC1C/0x08B64654; then
// *self = *other and returns self.
GT_FUNCTION(0x08B5D1E0u, func_08B5D1E0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 self = a0, other = a1;
    Frame frame(game, 0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    func_08B6085C(game, word(game, other), 1u);
    const u32 old = word(game, self);
    if (func_08B60804(game, old, 0xFFFFFFFFu) == 1u && old != 0u) {
        func_08B5CC1C(game, old);
        func_08B64654(game, old);
    }
    put(game, self, word(game, other));
    return self;
}

// Drops a reference on the word *a0 with 0x08B60804(*a0, -1); when that answers 1 and the word is non-null, calls
// 0x08B5CC1C and tail-calls 0x08B64654 with it.
GT_FUNCTION(0x08B5D2BCu, func_08B5D2BC, Void, (Game &game, u32 a0)) {
    const u32 pointer = word(game, a0);
    {
        Frame frame(game, 0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (func_08B60804(game, pointer, 0xFFFFFFFFu) != 1u || pointer == 0u) return;
        func_08B5CC1C(game, pointer);
    }
    func_08B64654(game, pointer);
}

// Calls 0x08B5D6B0(a0, a1, element) for every word of the zero-terminated list at a2.
GT_FUNCTION(0x08B5D72Cu, func_08B5D72C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, value = a1, list = a2;
    Frame frame(game, 0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    u32 element = word(game, list);
    if (element == 0u) return;
    u32 cursor = list + 4u;
    do {
        func_08B5D6B0(game, self, value, element);
        element = word(game, cursor);
        cursor += 4u;
    } while (element != 0u);
}

// Initialises self with 0x08B5DE48(self, pointer), stores 0x08C7A888's answer at 0x08D6E134, retains *pointer and
// replaces the word at 0x08D6E120 with it; builds a smart pointer at sp+4 with 0x08B5C4B0, runs 0x08B79794(0) when
// 0x08C73E84 finds it unequal to 0x08CB57CC, releases the pointed block, then 0x08C7A8A8 and 0x08B5C14C close and
// returns self.
GT_FUNCTION(0x08B5DF40u, func_08B5DF40, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 self = a0, pointer = a1;
    Frame frame(game, 0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    func_08B5DE48(game);
    put(game, 0x08D6E134u, call_address(game, 0x08C7A888u, {}).v0);
    const u32 previous = word(game, 0x08D6E120u);
    func_08B6085C(game, word(game, pointer), 1u);
    put(game, 0x08D6E120u, word(game, pointer));
    func_08B5C4B0(game, frame.at(4u), pointer);
    if (func_08C73E84(game, frame.at(4u), 0x08CB57CCu) != 0u) {
        func_08B79794(game, 0u, word(game, frame.at(4u)));
    }
    const u32 object = word(game, frame.at(4u));
    if (object - 0xCu != 0x08D77498u) {
        if (static_cast<s32>(func_08B60804(game, object - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08C74884(game, object - 0xCu);
        }
    }
    call_address(game, 0x08C7A8A8u, {word(game, 0x08D6E134u)});
    func_08B5C14C(game, self, previous);
    return self;
}

// Clears self's first word, calls 0x08B5DE48(self), keeps 0x08C7A888's answer at 0x08D6E134, retains *(0x08D6E120)
// with 0x08B6085C and stores *(0x08D6E120) to self, then calls 0x08C7A8A8 with the kept answer.
GT_FUNCTION(0x08B5E0ECu, func_08B5E0EC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    put(game, self, 0u);
    func_08B5DE48(game);
    put(game, 0x08D6E134u, call_address(game, 0x08C7A888u, {}).v0);
    func_08B6085C(game, word(game, 0x08D6E120u), 1u);
    const u32 current = word(game, 0x08D6E120u);
    put(game, self, current);
    call_address(game, 0x08C7A8A8u, {word(game, 0x08D6E134u)});
}

// Clears self's first word, calls 0x08B5DE48(self), keeps 0x08C7A888's answer at 0x08D6E134, retains *(0x08D6E120)
// with 0x08B6085C and stores *(0x08D6E120) to self, then calls 0x08C7A8A8 with the kept answer.
GT_FUNCTION(0x08B5E1DCu, func_08B5E1DC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    put(game, self, 0u);
    func_08B5DE48(game);
    put(game, 0x08D6E134u, call_address(game, 0x08C7A888u, {}).v0);
    func_08B6085C(game, word(game, 0x08D6E120u), 1u);
    const u32 current = word(game, 0x08D6E120u);
    put(game, self, current);
    call_address(game, 0x08C7A8A8u, {word(game, 0x08D6E134u)});
}

// Sets the vtable word of self to 0x08CDAEE0; unlinks the node behind self (link at +4, less 0xC) unless it is the
// list head 0x08D77498 with 0x08B60804(link - 4, -1) and, on an answer <= 0, 0x08C74884(node, sp); then 0x08B640F4 and
// 0x08B64654 on self.
GT_FUNCTION(0x08B5E950u, func_08B5E950, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 link = word(game, self + 4u);
    const u32 node = link - 0xCu;
    put(game, self, 0x08CDAEE0u);
    if (node != 0x08D77498u && static_cast<s32>(func_08B60804(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08C74884(game, node);
    }
    func_08B640F4(game, self);
    func_08B64654(game, self);
}

// Sets the vtable word of self to 0x08CDAEC8; unlinks the node behind self (link at +4, less 0xC) unless it is the
// list head 0x08D77498 with 0x08B60804(link - 4, -1) and, on an answer <= 0, 0x08C74884(node, sp); then 0x08B640F4 and
// 0x08B64654 on self.
GT_FUNCTION(0x08B5ED58u, func_08B5ED58, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 link = word(game, self + 4u);
    const u32 node = link - 0xCu;
    put(game, self, 0x08CDAEC8u);
    if (node != 0x08D77498u && static_cast<s32>(func_08B60804(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08C74884(game, node);
    }
    func_08B640F4(game, self);
    func_08B64654(game, self);
}

} // namespace gt::game
