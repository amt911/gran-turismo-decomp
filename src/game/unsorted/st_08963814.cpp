// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// No arguments: returns the old value of the counter at 0x08CF3664 and increments it.
GT_FUNCTION(0x08963D70u, func_08963D70, Word, (Game &game)) {
    const u32 old = g_08CF3664;
    g_08CF3664 = old + 1u;
    return old;
}

// No arguments: tail call to 0x08964124(1, 0xFFFF).
GT_FUNCTION(0x08964148u, func_08964148, Word, (Game &game)) {
    return set_default_parameters_on_request(game, 1u, 0xFFFFu);
}

// No arguments: tail call to 0x08965558(1, 0xFFFF).
GT_FUNCTION(0x089655A8u, mWidgetEvent_enlist_at_start, Word, (Game &game)) {
    return mWidgetEvent_enlist_class(game, 1u, 0xFFFFu);
}

// No arguments: tail call to 0x089655B4 with the word at 0x08CF3A4C; v0 holds 0x08CF0000 when the callee starts.
GT_FUNCTION(0x08965698u, mWidgetEvent_fill_class, Word, (Game &game)) {
    return mWidgetEvent_register_members(game, g_08CF3A4C);
}

// (self, arg, value): base constructor 0x089B9EA4(self, arg, value), then the vtable 0x08CC6970 at self+0 and value at
// self+0x20; a non-zero value is retained with the weak count (tail call to 0x08A5BA08). v0 = the vtable.
GT_FUNCTION(0x08965984u, mWidgetEvent_construct, Void, (Game &game, Ptr<Object_08965984> self, u32 arg, u32 value)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        mNodeEvent_construct(game, pointer_cast<Object_089B9EA4>(self), arg);
    }
    self->method_table = methods_of_mWidgetEvent;
    self->member = value;
    if (value != 0u) gt_core_object_retain_weak(game, value);
}

// (self, arg, value): base constructor 0x089B9EA4(self, arg, value), then the vtable 0x08CC6970 at self+0 and value at
// self+0x20; a non-zero value is retained with the weak count (tail call to 0x08A5BA08). v0 = the vtable.
GT_FUNCTION(0x089659E0u, mWidgetEvent_construct_2, Word, (Game &game, Ptr<Object_08965984> self, u32 arg, u32 value)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        mNodeEvent_construct(game, pointer_cast<Object_089B9EA4>(self), arg);
    }
    self->method_table = methods_of_mWidgetEvent;
    self->member = value;
    if (value != 0u) return gt_core_object_retain_weak(game, value);
    return methods_of_mWidgetEvent;
}

// (object): a non-null object tail-calls 0x08A5BC54(object, 0x34, 4); a null one returns.
GT_FUNCTION(0x08965B78u, free_if_not_null, Void, (Game &game, u32 object)) {
    if (object == 0u) return;
    free_memory(game, object);
}

// (object; f12 = value): clamps value below 0 to 0, f0 = the float at object+0x78 read before the store; when value differs
// from it, stores value there and sets bits 0x00100000 / 4 in the flag words object+0xE0 / object+0xE4 (v0 = 0x00100000).
GT_FUNCTION(0x08965C40u, set_width, Void, (Game &game, Ptr<Object_08808D54> object, float value)) {
    if (value < 0.0f) value = 0.0f;  // NaN keeps its value
    const float old = object->rect.f8;
    if (value == old) return;
    {
        const u32 low = object->state_flags | 0x00100000u;
        const Ptr<Object_0896B0E4_result> high = object->layout_flags | 4u;
        object->rect.f8 = value;
        object->layout_flags = high;
        object->state_flags = low;
    }
}

// (object; f12 = value): clamps value below 0 to 0, f0 = the float at object+0x7C read before the store; when value differs
// from it, stores value there and sets bits 0x00100000 / 4 in the flag words object+0xE0 / object+0xE4 (v0 = 0x00100000).
GT_FUNCTION(0x08965C90u, set_height, Void, (Game &game, Ptr<Object_08808D54> object, float value)) {
    if (value < 0.0f) value = 0.0f;  // NaN keeps its value
    const float old = object->rect.fC;
    if (value == old) return;
    {
        const u32 low = object->state_flags | 0x00100000u;
        const Ptr<Object_0896B0E4_result> high = object->layout_flags | 4u;
        object->rect.fC = value;
        object->layout_flags = high;
        object->state_flags = low;
    }
}

// (object, value): replaces the low four bits of the flag word at object+0xE0 by ((value & 0xFF) | (old & 0xE)) & 0xF
// and stores the result (v0 = the new word).
GT_FUNCTION(0x08965DDCu, set_low_flag_bits_2, Word, (Game &game, Ptr<Object_08808D54> object, u32 value)) {
    const u32 old = object->state_flags;
    const u32 merged = (value & 0xFFu) | (old & 0xEu);
    const u32 result = with_bit_field(old, merged, 0u, 4u);
    object->state_flags = result;
    return result;
}

// (object, on): sets bit 1 of the flag word at object+0xE0 to on != 0, keeping bits 0, 2 and 3; returns the new low four bits.
GT_FUNCTION(0x0896601Cu, set_flag_bit_one, Void, (Game &game, Ptr<Object_08808D54> object, u32 on)) {
    const u32 flags = object->state_flags;
    const u32 low = ((on & 0xFFu) != 0u ? 2u : 0u) | (flags & 0xDu);
    const u32 updated = with_bit_field(flags, low, 0u, 4u);
    object->state_flags = updated;
}

} // namespace gt::game
