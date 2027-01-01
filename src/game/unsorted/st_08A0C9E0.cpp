// Structured rewrites of functions from 08A0C9E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A0.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x08A0C990 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A0C9E0u, mButtonEvent_enlist_at_start, Word, (Game &game)) {
    return mButtonEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A0CDA4 with a0 = the word at 0x08CF602C; no arguments of its own.
GT_FUNCTION(0x08A0CF74u, mButtonEvent_fill_class, Word, (Game &game)) {
    return mButtonEvent_register_members(game, g_m_button_event_class);
}

// Constructor of self (a0): calls 0x08A02B98(self), installs the vtables at +0 and +0x38, sets bit 0 of self+0x110,
// clears the four halfwords at +0x118..+0x11E and tail calls 0x0896A824(self, 1).
GT_FUNCTION(0x08A0CFC4u, mBox_construct, Void, (Game &game, Ptr<mBox> self)) {
    {
        Frame frame(game, 0x10u);
        Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        mComposite_construct_2(game, pointer_cast<mComposite>(self));
    }
    self->method_table = methods_of_mBox;
    self->secondary_method_table = methods_08CBAA88;
    self->flags |= 1u;
    self->f118 = 0u;
    self->f11A = 0u;
    self->f11C = 0u;
    self->f11E = 0u;
    mWidget_set_packing(game, pointer_cast<Object_08808D54>(self), 1u);
}

// Tail call to 0x08A0D214 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A0D4A4u, mBox_enlist_at_start, Word, (Game &game)) {
    return mBox_enlist_class(game, 1u, 0xFFFFu);
}

// Constructor of self (a0): stores vtable 0x08CBAA88 at +0x38 and vtable 0x08CBA830 at +0, then tail calls
// 0x08A0298C(self).
GT_FUNCTION(0x08A0DD40u, mBox_destroy_2, Word, (Game &game, Ptr<mBox> self)) {
    self->secondary_method_table = methods_08CBAA88;
    self->method_table = methods_of_mBox;
    return mComposite_destroy_2(game, pointer_cast<mComposite>(self));
}

// Constructor of self (a0), same as 0x08A0DD40: vtable 0x08CBAA88 at +0x38, vtable 0x08CBA830 at +0, tail call
// 0x08A0298C(self).
GT_FUNCTION(0x08A0DD5Cu, mBox_destroy, Word, (Game &game, Ptr<mBox> self)) {
    self->secondary_method_table = methods_08CBAA88;
    self->method_table = methods_of_mBox;
    return mComposite_destroy_2(game, pointer_cast<mComposite>(self));
}

// Tail call to 0x08A0DDC0 with a0 = the word at 0x08CF6058; no arguments of its own.
GT_FUNCTION(0x08A0DF10u, mBox_fill_class, Word, (Game &game)) {
    return mBox_register_members(game, g_m_box_class);
}

// If 0x08C14764() returns a pointer whose +0x14 word is nonzero, returns (v0 = that pointer); otherwise tail calls
// 0x08A027C8(self) with self = a0.
GT_FUNCTION(0x08A0E050u, mBox_property_map, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const Ptr<Object_08A0E050_answer> answer = func_08C14764(game);
        if (answer->property_map != 0u) return answer;
    }
    return mComposite_property_map(game, self);
}

// Constructor of self (a0): calls 0x08A76ACC(self), then stores vtable 0x08CC6BD0 at +0, 1.0f at +0x18, 0 at +0x14 and
// clears the bytes at +0x1C and +0x1D.
GT_FUNCTION(0x08A0E8D0u, mAdjustment_construct, Void, (Game &game, Ptr<mAdjustment> self)) {
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mAdjustment;
    self->f18 = 1.0f;
    self->f1D = 0u;
    self->f14 = 0u;
    self->f1C = 0u;
}

// Tail call to 0x08A0E9E0 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A0EA30u, mAdjustment_enlist_at_start, Word, (Game &game)) {
    return mAdjustment_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A0EF38 with a0 = the word at 0x08CF6114; no arguments of its own.
GT_FUNCTION(0x08A0F030u, mAdjustment_fill_class, Word, (Game &game)) {
    return mAdjustment_register_members(game, g_m_adjustment_class);
}

// Tail call to 0x08A0F5D4 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A0F7E8u, mActor_enlist_at_start, Word, (Game &game)) {
    return mActor_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
