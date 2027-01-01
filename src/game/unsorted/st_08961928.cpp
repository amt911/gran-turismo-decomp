// Structured rewrites of functions from 08961928 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961928 {

using namespace gt::game::structured;

} // namespace st_08961928
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08961928;

// Sets the vtable 0x08CC6970 at self, destroys the object at self+0x20 (0x08A5B930) when there is one, then tail-calls
// 0x089BA380 with self.
GT_FUNCTION(0x08965A80u, mWidgetEvent_destroy, Word, (Game &game, Ptr<Object_08965984> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        self->method_table = methods_of_mWidgetEvent;
        const u32 member = self->member;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_089BA380(game, pointer_cast<mNodeEvent>(self));
}

// Tail-calls the virtual +0x20C of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
GT_FUNCTION(0x089660A0u, func_089660A0, Word, (Game &game, Ptr<Object_089660A0> self, u32 a1)) {
    const Ptr<Object_089660A0_table> table = self->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {self, a1}).v0;
}

// Tail-calls the virtual +0x214 of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
GT_FUNCTION(0x089660C0u, func_089660C0, Word, (Game &game, Ptr<Object_089660C0> self)) {
    const Ptr<Object_089660C0_table> table = self->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {self}).v0;
}

// Returns 1 (in v0 and v1) when 0x08966168(self) is nonzero, else 1 when 0x08965CE8(self) is nonzero, else 0.
GT_FUNCTION(0x08966174u, mWidget_get_packing, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    u32 found = 1u;
    if (mWidget_get_packable(game, self) == 0u) found = mWidget_get_pack_children(game, self) != 0u ? 1u : 0u;
    return found;
}

// (self, out0, out1, out2, out3): when 0x08966174(self) allows, stores the transform block's four signed halfwords
// (+0x28..+0x2E) in the non-null outputs, else stores 0 in each.
GT_FUNCTION(0x08966B20u, get_padding, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u32> out0, Ptr<u32> out1, Ptr<u32> out2, Ptr<u32> out3)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}});
    if (mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self)) != 0u) {
        if (out0 != 0u) *out0 = static_cast<u32>(self->pack_options->padding[0u]);
        if (out1 != 0u) *out1 = static_cast<u32>(self->pack_options->padding[1u]);
        if (out2 != 0u) *out2 = static_cast<u32>(self->pack_options->padding[2u]);
        if (out3 != 0u) *out3 = static_cast<u32>(self->pack_options->padding[3u]);
    } else {
        if (out0 != 0u) *out0 = 0u;
        if (out1 != 0u) *out1 = 0u;
        if (out2 != 0u) *out2 = 0u;
        if (out3 != 0u) *out3 = 0u;
    }
}

// Tail-calls the virtual +0x1B4 of `self`; v0 holds the vtable on entry to the callee, as the original leaves it.
GT_FUNCTION(0x089674D8u, func_089674D8, Word, (Game &game, Ptr<Object_089674D8> self)) {
    const Ptr<Object_089674D8_table> table = self->method_table;
    low_word_before(game, table);
    return call_address(game, table->f1B4, {self}).v0;
}

// When self (a0) is not null, destroys the holder at self+0x24 (0x08A5B9EC) and tail-calls 0x08A5BC54(self, 0x2C, 4);
// a null self returns.
GT_FUNCTION(0x08968F98u, destroy_widget_member_and_free, Void, (Game &game, Ptr<Object_08968F98> self)) {
    if (self == 0u) return;
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    free_memory(game, self);
}

} // namespace gt::game

