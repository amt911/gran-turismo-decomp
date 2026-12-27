// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Asks the source that matches `kind` (0, 1 or 2; other values stand for themselves) for a number and, unless it is
// negative (then -9), hands it with p and q to the function at `final_callee`.
u32 dispatch_by_kind(Game &game, u32 kind, u32 p, u32 q, u32 final_callee) {
    u32 number = kind;
    if (kind == 1u) {
        number = call_address(game, 0x08C7A918u, {kind, p, q}).v0;
    } else if (kind == 0u) {
        number = call_address(game, 0x08C7A910u, {kind, 2u, q}).v0;
    } else if (kind == 2u) {
        number = call_address(game, 0x08C7A920u, {kind, 2u, q}).v0;
    }
    if (static_cast<s32>(number) < 0) return 0xFFFFFFF7u;
    return call_address(game, final_callee, {number, p, q}).v0;
}

} // namespace

// After func_08916A3C(self), every (key, value) of every group of the list (virtuals +0x8 count, +0xC item; a group's
// +0xC key / +0x10 value) updates its cached node; the dirty flag +0x18 collects the nodes' +0x15.
GT_FUNCTION(0x08916EFCu, func_08916EFC, Word, (Game &game, Ptr<Object_08916A3C> self, u32 source, Ptr<Object_08867D0C_1> flag, Ptr<Object_08867DE8_2> list)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(4u), source);
    put(game, frame.at(8u), flag);
    const Ptr<Object_08916AC0> prepared = func_08916A3C(game, self);
    if (list == 0u) return prepared;
    self->f18 = 0u;
    const u32 groups = call_virtual(game, list, 8u, {list}).v0;
    put(game, frame.at(0u), groups);
    if (static_cast<s32>(groups) <= 0) return groups;
    u32 group_index = 0u;
    do {
        const u32 group = call_virtual(game, list, 0xCu, {list, group_index, 0u}).v0;
        const u32 count = call_virtual(game, group, 8u, {group}).v0;
        if (static_cast<s32>(count) > 0) {
            u32 index = 0u;
            do {
                const Ptr<Object_08916AC0_1> key = call_virtual(game, group, 0xCu, {group, index}).v0;
                const Ptr<Object_08916D48_4> value = call_virtual(game, group, 0x10u, {group, index}).v0;
                ++index;
                const Ptr<Object_08916AC0> node = func_08916C58(game, self, key);
                if (node != 0u) {
                    func_08916D48(game, node, word(game, frame.at(4u)), word(game, frame.at(8u)), key, value, self->f19);
                    const u32 node_dirty = node->f15;
                    self->f18 = (self->f18 | node_dirty) != 0u ? 1u : 0u;
                }
            } while (index != count);
        }
        ++group_index;
    } while (group_index != word(game, frame.at(0u)));
    return word(game, frame.at(0u));
}

// Unless the byte +0x1FCF is set: +0x1FB8 = item, func_08927148(self, item), the virtual +0x18 of the object +0x1FA4
// with argument, and the byte +0x1FC5 = 1.
GT_FUNCTION(0x08927550u, func_08927550, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08927148_1> item, u32 argument)) {
    const u32 blocked = self->f1FCF;
    if (blocked != 0u) return blocked;
    Frame frame(game, 0x10u);
    self->f1FB8 = item;
    func_08927148(game, self, item);
    const Ptr<Object_0891FC34_3> object = self->f1FA4;
    const u32 answer = call_virtual(game, object, 0x18u, {object, argument}).v0;
    self->f1FC5 = 1u;
    return answer;
}

// With flag 0x10000 (+0xE0) and a visible, active item: mode 1 hands it to self's virtual +0x210 when flag 0x8000 is
// set; mode 2 draws it through its own virtuals and self's, the set chosen by flag 0x2000.
GT_FUNCTION(0x089699D8u, func_089699D8, Word, (Game &game, Ptr<Object_089699D8> self, Ptr<Object_08809BB0_1> item)) {
    u32 mode = 0u;
    {
        Frame frame(game, 0x10u);
        if ((self->fE0 & 0x10000u) == 0u) return 0u;
        if (item->f120 == 0u) return 0u;
        if (func_089AD60C(game, item) == 0u) return 0u;
        const GuestResult opacity = call_address(game, 0x089A8BF4u, {item});
        if (opacity.f0 <= 0.0f) return opacity.v0;
        mode = func_089A91CC(game, item);
        if (mode == 2u) {
            call_slot(game, item, 0x11Cu, {item});
            const bool front = (self->fE0 & 0x2000u) != 0u;
            call_virtual(game, item, front ? 0x128u : 0x130u, {item});
            call_virtual(game, self, front ? 0x218u : 0x214u, {self, item});
            call_virtual(game, item, front ? 0x12Cu : 0x134u, {item});
        }
    }
    if (mode == 2u) return call_slot(game, item, 0x120u, {item}).v0;
    if (mode != 1u) return 2u;  // v0 still holds the 2 it was compared with
    if ((self->fE0 & 0x8000u) == 0u) return 0u;
    return call_slot(game, self, 0x210u, {self, item}).v0;
}

// The 64-bit answer of the object func_08B0C43C finds (virtual +0x88 with first, second and the 64-bit low:high);
// -1 without one.
GT_FUNCTION(0x08B0C5C0u, func_08B0C5C0, DoubleWord, (Game &game, Ptr<Object_08AC0290_1> first, u32 second, u32 low, u32 high)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x20u);
        object = func_08B0C43C(game, pointer_cast<Object_08B0C43C>(first));
    }
    if (object == 0u) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    const GuestResult answer = call_virtual(game, object, 0x88u, {object, first, second, high, low, high});
    return pair(answer.v0, answer.v1);
}

// Dispatches on kind to one source, then hands the result with p and q to 08C7A830; -9 when the result is negative.
GT_FUNCTION(0x08B7780Cu, func_08B7780C, Word, (Game &game, u32 kind, u32 p, u32 q)) {
    Frame frame(game, 0x10u);
    return dispatch_by_kind(game, kind, p, q, 0x08C7A830u);
}

// As 08B7780C, with 08C7A818 as the final callee.
GT_FUNCTION(0x08B778B0u, func_08B778B0, Word, (Game &game, u32 kind, u32 p, u32 q)) {
    Frame frame(game, 0x10u);
    return dispatch_by_kind(game, kind, p, q, 0x08C7A818u);
}

} // namespace gt::game
