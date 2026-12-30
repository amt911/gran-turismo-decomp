// Structured rewrites of functions from 089B02F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Update of the object in a0 with f12 stored at +0x110: under lock 0x08CF4A7C applies a pending change (byte +0x3C), then
// runs 0x089A8978 on the elements of the list at +0x24 (unless byte +0x6D) and refreshes the holder if its value changed.
GT_FUNCTION(0x089B02F0u, func_089B02F0, Word, (Game &game, Ptr<Object_08809BB0_1> self, float value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    self->f110 = value;
    if (func_08B3453C(game, data_08CF4A7C) != 0u) {
        if (self->f18.f24 != 0u) {
            self->f18.f24 = 0u;
            const Ptr<Object_08968668> before = func_089AAC8C(game, self);
            gt_libc_page_heap_heap_lock(game, data_08CF4A54);
            func_08BFBB38(game, self + 0x24u, address_of(self->f18));
            gt_libc_page_heap_heap_unlock(game, data_08CF4A54);
            const Ptr<Object_08968668> after = func_089AAC8C(game, self);
            if (before != after) {
                const Ptr<Object_089771F4> owner = self->f14;
                const u32 shared = mKeyEvent_the_class(game);
                func_0897BB18(game, owner, shared);
                owner->f1B0 = 0u;
                const u32 bits = self->f70;
                if ((bits & 1u) != 0u) func_08977390(game, owner, 0u);
                if ((bits & 2u) != 0u) func_08977390(game, owner, 1u);
                if (after != 0u) {
                    const u32 inverted = bit_field(word(game, after + 0x138u), 7u, 1u) ^ 1u;
                    self->fF8 = inverted;
                    self->fF9 = inverted;
                    const u32 mode = after->f120;
                    if (mode == 1u) {
                        func_089AF5E8(game, self, 0u);
                    } else if (mode == 2u) {
                        func_089AF5E8(game, self, 1u);
                    }
                }
                func_089AFF3C(game, self, 0u);
                func_089B0284(game, self, 0u);
                func_089B00BC(game, self);
            }
        }
        gt_libc_page_heap_heap_unlock(game, data_08CF4A7C);
    }
    if (u8_at(game, self + 0x6Du) == 0u) {
        Ptr<u32> cursor = pointer_cast<u32>(self->f18.fC);
        const u32 end = self->f18.f10;
        for (; cursor != end; ++cursor) {
            func_089A8978(game, self, *cursor);
        }
    }
    const u32 found = func_089AB0C8(game, self);
    if (found != 0u) {
        const u32 expected = func_089BD4DC(game, found);
        const Ptr<Object_08968668> current = func_089AAC8C(game, self);
        if (expected != current) {
            const Ptr<Object_089771F4> owner = self->f14;
            func_08A0BE48(game, address_of(local_0), self, found);
            func_0897783C(game, owner, &local_0);
            gt_core_holder_destroy(game, &local_0);
            func_089AB114(game, self, 0u);
        }
    }
    return func_089AB274(game, self);
}

// Tail call of 0x089B25B4 on the global object at 0x08CF49D4.
GT_FUNCTION(0x089B2E88u, mRenderContext_fill_class, Word, (Game &game)) {
    return mRenderContext_register_members(game, g_08CF49D4);
}

// 0x089B30F8 fills a zeroed four-float block from a1 (also given the output a0); the block is then copied to a0.
GT_FUNCTION(0x089B3190u, func_089B3190, Void, (Game &game, Ptr<Vector4> out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    bits(local_0.x) = 0u;
    bits(local_0.y) = 0u;
    bits(local_0.z) = 0u;
    bits(local_0.w) = 0u;
    func_089B30F8(game, &local_0, source, out);
    if (out == address_of(local_0)) return;
    const float first = local_0.x;
    const float last = local_0.w;
    out->x = first;
    out->w = last;
    const float second = local_0.y;
    const float third = local_0.z;
    out->y = second;
    out->z = third;
}

// Tail call of 0x089B35BC with the arguments (1, 0xFFFF).
GT_FUNCTION(0x089B367Cu, mProject_enlist_at_start, Word, (Game &game)) {
    return mProject_enlist_class(game, 1u, 0xFFFFu);
}

// Unless the word at +0x14 of what 0x08BFD278 returns is set, hands the object in a0 to 0x08A027C8.
GT_FUNCTION(0x089B3A18u, mProject_property_map, Word, (Game &game, Ptr<Object_089B3448> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089B3A18_state> state = func_08BFD278(game);
        if (state->f14 != 0u) return state;
    }
    return mComposite_property_map(game, self);
}

// Tail call of 0x089B3BB0 on the global object at 0x08CF4B8C.
GT_FUNCTION(0x089B3CD8u, mProject_fill_class, Word, (Game &game)) {
    return mProject_register_members(game, g_08CF4B8C);
}

// Tail call of 0x089B4840 with the arguments (1, 0xFFFF).
GT_FUNCTION(0x089B4890u, mProgressFace_enlist_at_start, Word, (Game &game)) {
    return mProgressFace_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call of 0x089B4E2C on the global object at 0x08CF4BB8.
GT_FUNCTION(0x089B4FB8u, mProgressFace_fill_class, Word, (Game &game)) {
    return mProgressFace_register_members(game, g_08CF4BB8);
}

// Tail call of 0x089B50E4 with the arguments (1, 0xFFFF).
GT_FUNCTION(0x089B5134u, mParallelActor_enlist_at_start, Word, (Game &game)) {
    return mParallelActor_enlist_class(game, 1u, 0xFFFFu);
}

// For each node of the list at a0+0x84 (link +0x54): virtual +0x19C, then +0x1B4 if bit 19 of a0+0x60 is set, else +0x1B0.
GT_FUNCTION(0x089B527Cu, func_089B527C, Void, (Game &game, Ptr<Object_089B5008> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_089B5098_child> node = self->f84;
    if (node == 0u) return;
    do {
        call_virtual(game, node, 0x19Cu, {node});
        const bool alternate = (self->f60 & 0x00080000u) != 0u;
        call_virtual(game, node, alternate ? 0x1B4u : 0x1B0u, {node});
        node = node->f54;
    } while (node != 0u);
}

// Tail call of 0x089B56F8 on the global object at 0x08CF4BD4.
GT_FUNCTION(0x089B57D8u, mParallelActor_fill_class, Word, (Game &game)) {
    return mParallelActor_register_members(game, g_08CF4BD4);
}

// Tail call of 0x089B5A3C with the arguments (1, 0xFFFF).
GT_FUNCTION(0x089B5B30u, mOptionMenu_enlist_at_start, Word, (Game &game)) {
    return mOptionMenu_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
