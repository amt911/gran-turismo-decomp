// Structured rewrites of functions from 08966E24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the float at *first into object+0 and the float at *second into object+4 (object = this[0x80]) when each differs from
// what is there (NaN differs), setting bit 2 of this[0xE4]; a null pointer skips its float. Returns 0 when func_08966174(this) is 0,
// else the object pointer or the last flag word.
GT_FUNCTION(0x08966E24u, func_08966E24, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<float> first, Ptr<float> second)) {
    Ptr<Object_0896B0E4_result> result = 0u;
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    if ((result = func_08966174(game, pointer_cast<Object_08965BE0>(self))) == 0u) return result;
    if (first != 0u) {
        const Ptr<Object_0896B0E4_result> object = self->f80;
        result = object;
        const float value = *first;
        if (!(object->f0 == value)) {
            object->f0 = value;
            const Ptr<Object_0896B0E4_result> flags = self->fE4 | 4u;
            result = flags;
            self->fE4 = flags;
        }
    }
    if (second == 0u) return result;
    const Ptr<Object_0896B0E4_result> object = self->f80;
    result = object;
    const float value = *second;
    if (object->f4 == value) return result;
    object->f4 = value;
    const Ptr<Object_0896B0E4_result> flags = self->fE4 | 4u;
    result = flags;
    self->fE4 = flags;
    return result;
}

// Returns 1 when func_08966174(this) is non-zero and the word at word(this+0x80)+0x30 has bit 0x400 set; else 0.
GT_FUNCTION(0x0896716Cu, func_0896716C, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}});
    if (func_08966174(game, self) != 0u) {
        const Ptr<Object_08966CF0_block> object = self->f80;
        if ((object->f30 & 0x400u) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

// Returns 1 when func_08966174(this) is non-zero and the word at word(this+0x80)+0x30 has bit 0x800 set; else 0.
GT_FUNCTION(0x089671B4u, func_089671B4, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}});
    if (func_08966174(game, self) != 0u) {
        const Ptr<Object_08966CF0_block> object = self->f80;
        if ((object->f30 & 0x800u) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

// Tail call to 0x089675C8(1, 0xFFFF).
GT_FUNCTION(0x0896852Cu, func_0896852C, Word, (Game &game)) {
    return func_089675C8(game, 1u, 0xFFFFu);
}

// Tail call to 0x089675C8(0, 0xFFFF).
GT_FUNCTION(0x08968538u, func_08968538, Word, (Game &game)) {
    return func_089675C8(game, 0u, 0xFFFFu);
}

// Calls func_08965DDC(this, flag & 0xFF) (twice when bit 12 of this[0xE0] is set), then follows the chain func_08965CE0 returns while non-null.
GT_FUNCTION(0x089687D8u, func_089687D8, Void, (Game &game, Ptr<Object_08808D54> self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    for (;;) {
        Ptr<Object_08808D54> next = 0u;
        {
            Frame frame(game, 0x10u);
            Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
            func_08965DDC(game, self, flag);
            if ((self->fE0 & 0x1000u) == 0u) return;
            func_08965DDC(game, self, flag);
            next = func_08965CE0(game, self);
        }
        if (next == 0u) return;
        self = next;
    }
}

// Calls func_08966050(this, flag & 0xFF), then follows the chain func_08965CE0 returns while bit 12 of this[0xE0] is set.
GT_FUNCTION(0x08968850u, func_08968850, Void, (Game &game, Ptr<Object_08808D54> self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    for (;;) {
        Ptr<Object_08808D54> next = 0u;
        {
            Frame frame(game, 0x10u);
            Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
            func_08966050(game, self, flag);
            if ((self->fE0 & 0x1000u) == 0u) return;
            next = func_08965CE0(game, self);
        }
        if (next == 0u) return;
        self = next;
    }
}

// count 1: fetches a block at sp+4 (0x08969244), calls 0x08A0FD80(sp, holder), calls block->vtable[0x1C8/4](block, 0, sp), destroys both slots.
// count 2: fills three slots (0x08969244; 0x089AB370(holder); 0x08A0FD80(holder+4)) and calls the virtual with
// (block, slot1, slot2), destroying them in reverse.
// Any other count does nothing and returns 2.
GT_FUNCTION(0x08969658u, MWidget_appendActor, Word, (Game &game, u32, Ptr<Object_0880B184_2> a1, u32 count, Ptr<Object_08969500_3> holder)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    if (count == 1u) {
        func_08969244(game, frame.at(0x4u), a1);
        func_08A0FD80(game, frame.at(0x0u), holder);
        const u32 block = word(game, frame.at(0x4u));
        if (block == 0u) gt_core_null_object_check(game);
        call_virtual(game, block, 0x1C8u, {block, 0u, word(game, frame.at(0x0u))});
        gt_core_holder_destroy(game, frame.at(0x0u));
        return gt_core_holder_destroy(game, frame.at(0x4u));
    }
    if (count != 2u) return 2u;
    func_08969244(game, frame.at(0x0u), a1);
    func_089AB370(game, frame.at(0x4u), pointer_cast<Object_089AB2C4_1>(holder));
    func_08A0FD80(game, frame.at(0x8u), holder + 4u);
    const u32 block = word(game, frame.at(0x0u));
    if (block == 0u) gt_core_null_object_check(game);
    call_virtual(game, block, 0x1C8u, {block, word(game, frame.at(0x4u)), word(game, frame.at(0x8u))});
    gt_core_holder_destroy(game, frame.at(0x8u));
    gt_core_holder_destroy(game, frame.at(0x4u));
    return gt_core_holder_destroy(game, frame.at(0x0u));
}

// Returns when the word at 0x08BE9C08()->+0x14 is non-zero; otherwise tail-calls 0x089BCC58(this).
GT_FUNCTION(0x0896BA38u, func_0896BA38, Word, (Game &game, Ptr<Object_0896BA38> self)) {
    {
        Frame frame(game, 0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}});
        const Ptr<Object_0896BA38_object> object = func_08BE9C08(game);
        if (object->f14 != 0u) return object;
    }
    return func_089BCC58(game, self);
}

// Tail call to 0x0896C088(word at 0x08CF3A78), leaving v0 = 0x08CF0000 for the callee.
GT_FUNCTION(0x0896D650u, func_0896D650, Word, (Game &game)) {
    return func_0896C088(game, word(game, 0x08CF3A78u));
}

// Tail call to 0x08973CD0(1, 0xFFFF).
GT_FUNCTION(0x08973D20u, func_08973D20, Word, (Game &game)) {
    return func_08973CD0(game, 1u, 0xFFFFu);
}

} // namespace gt::game
