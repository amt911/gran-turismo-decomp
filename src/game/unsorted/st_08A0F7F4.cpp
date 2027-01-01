// Structured rewrites of functions from 08A0F7F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to 0x08A0F5D4 with the constants (0, 0xFFFF).
GT_FUNCTION(0x08A0F7F4u, mActor_enlist_at_end, Word, (Game &game)) {
    return mActor_enlist_class(game, 0u, 0xFFFFu);
}

// Calls 0x08C149AC on object; unless the result has a non-zero word at +0x14, tail-calls 0x089BCC58 with object.
GT_FUNCTION(0x08A10154u, mActor_property_map, Word, (Game &game, Ptr<mNode> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A10154_found> found = get_mactor_property_map(game);
        if (found->f14 != 0u) return found;
    }
    return mNode_property_map(game, object);
}

// Sets bit 19 of the flags at object+0x60; if bit 18 was set, clears it and tail-calls 0x08A10A88 with object and the
// child at +0x74 (0 unless the child has a non-zero word at +4).
GT_FUNCTION(0x08A10C54u, mActor_set_flag_clear_lower_flag, Word, (Game &game, Ptr<Object_08A10A88> object)) {
    const u32 flags = object->flags | 0x80000u;
    const u32 cleared = flags & ~0x40000u;
    object->flags = flags;
    if ((flags & 0x40000u) == 0u) return flags;
    Ptr<Object_08809BB0_1> child = object->child;
    object->flags = cleared;
    if (child != 0u) {
        const u32 state = child->f4;
        if (state == 0u) child = 0u;
    }
    return func_08A10A88(game, object, child);
}

// Forwards to 0x08A11180 with the word of the global at 0x08CF6140.
GT_FUNCTION(0x08A11700u, mActor_fill_class, Word, (Game &game)) {
    return mActor_register_members(game, g_m_actor_class);
}

// Forwards to 0x08A117B0 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A11800u, mActivateEvent_enlist_at_start, Word, (Game &game)) {
    return mActivateEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x08A11D04 with the word of the global at 0x08CF61EC.
GT_FUNCTION(0x08A11DFCu, mActivateEvent_fill_class, Word, (Game &game)) {
    return mActivateEvent_register_members(game, g_m_activate_event_class);
}

// Forwards to 0x08A11FA4 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A11FF4u, mStream_enlist_at_start, Word, (Game &game)) {
    return mStream_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x08A123E8 with the word of the global at 0x08CF620C.
GT_FUNCTION(0x08A124F0u, mStream_fill_class, Word, (Game &game)) {
    return mStream_register_members(game, g_m_stream_class);
}

// Calls 0x08B6F518 with the 64-bit unsigned product record.field_0C * 1000000 (low, high), record.field_10 and 0.
GT_FUNCTION(0x08A12944u, get_fraction_in_microseconds, Word, (Game &game, Ptr<Object_08A12944> record)) {
    GT_FRAME(0x10u);
    const u32 field_0C = record->fC;
    const u64 product = static_cast<u64>(field_0C) * 1000000u;
    const u32 field_10 = record->f10;
    return static_cast<u32>(divide_signed_int64(game, static_cast<u32>(product), static_cast<u32>(product >> 32), field_10, 0u));
}

// Forwards to 0x08ACCC80 with the member at object+0x240 and 0.
GT_FUNCTION(0x08A12C28u, func_08A12C28, DoubleWord, (Game &game, Ptr<Object_08A12AE0> self)) {
    return func_08ACCC80(game, address_of(self->stream_control));
}

// Forwards to 0x08ACCC8C with the member at object+0x240 and 0.
GT_FUNCTION(0x08A12C34u, func_08A12C34, DoubleWord, (Game &game, Ptr<Object_08A12AE0> self)) {
    return func_08ACCC8C(game, address_of(self->stream_control));
}

// Forwards to 0x08A1425C with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A142ACu, mMenuGameObjectManager_enlist_at_start, Word, (Game &game)) {
    return mMenuGameObjectManager_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
