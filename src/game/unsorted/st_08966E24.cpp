// Structured rewrites of functions from 08966E24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF3.hpp"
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
// what is there (NaN differs), setting bit 2 of this[0xE4]; a null pointer skips its float. Returns 0 when Class_08C8B5E0_passes_either_check(this) is 0,
// else the object pointer or the last flag word.
GT_FUNCTION(0x08966E24u, set_size_2, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<float> first, Ptr<float> second)) {
    Ptr<Object_0896B0E4_result> result = 0u;
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    if ((result = Class_08C8B5E0_passes_either_check(game, pointer_cast<Object_08965BE0>(self))) == 0u) return result;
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

// Returns 1 when Class_08C8B5E0_passes_either_check(this) is non-zero and the word at word(this+0x80)+0x30 has bit 0x400 set; else 0.
GT_FUNCTION(0x0896716Cu, Class_08C8B5E0_has_flag_bit_ten, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}});
    if (Class_08C8B5E0_passes_either_check(game, self) != 0u) {
        const Ptr<Object_08966CF0_block> object = self->f80;
        if ((object->f30 & 0x400u) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

// Returns 1 when Class_08C8B5E0_passes_either_check(this) is non-zero and the word at word(this+0x80)+0x30 has bit 0x800 set; else 0.
GT_FUNCTION(0x089671B4u, Class_08C8B5E0_has_flag_bit_eleven, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}});
    if (Class_08C8B5E0_passes_either_check(game, self) != 0u) {
        const Ptr<Object_08966CF0_block> object = self->f80;
        if ((object->f30 & 0x800u) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

// Tail call to 0x089675C8(1, 0xFFFF).
GT_FUNCTION(0x0896852Cu, mWidget_enlist_at_start, Word, (Game &game)) {
    return mWidget_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x089675C8(0, 0xFFFF).
GT_FUNCTION(0x08968538u, mWidget_enlist_at_end, Word, (Game &game)) {
    return mWidget_enlist_class(game, 0u, 0xFFFFu);
}

// Calls set_low_flag_bits_2(this, flag & 0xFF) (twice when bit 12 of this[0xE0] is set), then follows the chain func_08965CE0 returns while non-null.
GT_FUNCTION(0x089687D8u, set_low_flag_bits_on_chain, Void, (Game &game, Ptr<Object_08808D54> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    for (;;) {
        Ptr<Object_08808D54> next = 0u;
        {
            GT_FRAME(0x10u);
            Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
            set_low_flag_bits_2(game, self, flag);
            if ((self->fE0 & 0x1000u) == 0u) return;
            set_low_flag_bits_2(game, self, flag);
            next = func_08965CE0(game, self);
        }
        if (next == 0u) return;
        self = next;
    }
}

// Calls set_flag_bit_three(this, flag & 0xFF), then follows the chain func_08965CE0 returns while bit 12 of this[0xE0] is set.
GT_FUNCTION(0x08968850u, set_flag_bit_three_on_chain, Void, (Game &game, Ptr<Object_08808D54> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    for (;;) {
        Ptr<Object_08808D54> next = 0u;
        {
            GT_FRAME(0x10u);
            Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
            set_flag_bit_three(game, self, flag);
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
GT_FUNCTION(0x08969658u, MWidget_appendActor, Word, (Game &game, u32, Ptr<Object_0880B184_2> source, u32 count, Ptr<Object_08969500_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    if (count == 1u) {
        mWidget_holder_from(game, address_of(local_4), source);
        mActor_holder_from_2(game, address_of(local_0), holder);
        const u32 block = local_4;
        if (block == 0u) gt_core_null_object_check(game);
        call_virtual(game, block, 0x1C8u, {block, 0u, local_0});
        gt_core_holder_destroy(game, &local_0);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (count != 2u) return 2u;
    mWidget_holder_from(game, address_of(local_0), source);
    mRenderContext_holder_from(game, &local_4, pointer_cast<Object_089AB2C4_1>(holder));
    mActor_holder_from_2(game, address_of(local_8), holder + 4u);
    const u32 block = local_0;
    if (block == 0u) gt_core_null_object_check(game);
    call_virtual(game, block, 0x1C8u, {block, local_4, local_8});
    gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

// Returns when the word at 0x08BE9C08()->+0x14 is non-zero; otherwise tail-calls 0x089BCC58(this).
GT_FUNCTION(0x0896BA38u, mWidget_property_map, Word, (Game &game, Ptr<mNode> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}});
        const Ptr<Object_0896BA38_object> object = func_08BE9C08(game);
        if (object->f14 != 0u) return object;
    }
    return mNode_property_map(game, self);
}

// Tail call to 0x0896C088(word at 0x08CF3A78), leaving v0 = 0x08CF0000 for the callee.
GT_FUNCTION(0x0896D650u, mWidget_fill_class, Word, (Game &game)) {
    return mWidget_register_members(game, g_08CF3A78);
}

// Tail call to 0x08973CD0(1, 0xFFFF).
GT_FUNCTION(0x08973D20u, mWatcher_enlist_at_start, Word, (Game &game)) {
    return mWatcher_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
