// Structured rewrites of functions from 08AACE40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the chain `dest` (a0) from the source (a1): writes dest's header (0x08D74FD0 + 0xC), then when a temporary of the
// source is not null, takes the next element, recurses on it, adds it to dest (0x08B89054), releases it (0x08B60804 /
// 0x08B8542C unless its block is 0x08D74FD0), releases the temporary and adds the tail (0x08BEED1C); finally takes the last
// element (0x08AAE224), adds and releases it the same way. Returns dest.
GT_FUNCTION(0x08AAECB0u, func_08AAECB0, Void, (Game &game, Ptr<u32> dest, Ptr<Object_08AAE224_1> source)) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    Frame frame(game, 0x40u);
    const u32 first_slot = frame.at(0x10u);
    const u32 tail_slot = frame.at(0x8u);
    const u32 element_slot = frame.at(0xCu);
    const u32 last_slot = frame.at(0x4u);

    // The shared-pointer release: the block sits at data-0xC; 0x08B60804(data-4, -1) drops the count and
    // 0x08B8542C(block, scratch) frees it at zero.
    auto release_element = [&](u32 data, u32 scratch) {
        const u32 block = data - 0xCu;
        if (block == kEmpty) return;
        if (s32(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
        func_08B8542C(game, block);
    };

    *dest = kEmpty + 0xCu;
    func_08AAE358(game, first_slot, pointer_cast<Object_08AAE358_1>(source));
    const u32 first = word(game, first_slot);
    gt_core_holder_destroy(game, first_slot);
    if (first != 0u) {
        func_08AAE358(game, tail_slot, pointer_cast<Object_08AAE358_1>(source));
        const Ptr<Object_08AAE224_1> tail = word(game, tail_slot);
        if (tail == 0u) gt_core_null_object_check(game);
        func_08AAECB0(game, element_slot, tail);
        func_08B89054(game, pointer_cast<Object_08B89054>(dest), element_slot);
        release_element(word(game, element_slot), frame.at(1u));
        gt_core_holder_destroy(game, tail_slot);
        func_08BEED1C(game, pointer_cast<Object_08BEED1C>(dest), 0x08CB39C8u, 2u);
    }
    func_08AAE224(game, last_slot, source);
    func_08B89054(game, pointer_cast<Object_08B89054>(dest), last_slot);
    release_element(word(game, last_slot), frame.at(0u));
}

// Resets the object at self: writes vtable 0x08CD4A58 to *self; unless the sub-object at word(self+0x24) - 0xC is the
// 0x08D74FD0 singleton, drops the count at inner-4 (0x08B60804) and, if that returned <= 0, frees it (0x08B8542C(inner-0xC, sp)).
// Then calls 0x08B1E9F0(self+0x14) and 0x08A780B0(self); returns what 0x08A780B0 returns.
GT_FUNCTION(0x08AB47A0u, func_08AB47A0, Word, (Game &game, Ptr<Object_08AB3D8C> self)) {
    Frame frame(game, 0x20u);
    const u32 inner = self->f24;
    const u32 sub = inner - 0xCu;
    self->f0 = 0x08CD4A58u;
    if (sub != 0x08D74FD0u) {
        const s32 result = static_cast<s32>(func_08B60804(game, inner - 4u, 0xFFFFFFFFu));
        if (result <= 0) func_08B8542C(game, sub);
    }
    func_08B1E9F0(game, address_of(self->f14));
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// object: if object and *object are set, calls the virtual slot +0x18 of *object with it and returns that call's result;
// returns 0 when either is null.
GT_FUNCTION(0x08ABBAE0u, func_08ABBAE0, Word, (Game &game, Ptr<Object_08ABBAE0> object, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    if (object == 0u) {
        return 0u;
    }
    const u32 inner = object->f0;
    if (inner == 0u) {
        return 0u;
    }
    return call_virtual(game, inner, 0x18u, {inner, a1, a2}).v0;
}

} // namespace gt::game
