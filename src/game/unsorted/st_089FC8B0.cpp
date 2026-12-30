// Structured rewrites of functions from 089FC8B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089F.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tails into 0x089FC7D0 with the global pointer at 0x08CF5B5C; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089FC8B0u, mFBox_fill_class, Word, (Game &game)) {
    return mFBox_register_members(game, g_m_f_box_class);
}

// Tails into 0x089FC944 with the constants 1 and 0xFFFF.
GT_FUNCTION(0x089FCA04u, mExternalNode_enlist_at_start, Word, (Game &game)) {
    return mExternalNode_enlist_class(game, 1u, 0xFFFFu);
}

// Tails into 0x089FD1BC with the global pointer at 0x08CF5B88; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089FD2B4u, mExternalNode_fill_class, Word, (Game &game)) {
    return mExternalNode_register_members(game, g_m_external_node_class);
}

// Creates an object with 0x08C0ECFC and, unless its field at +0x14 is set, forwards the call to 0x089BCC58 with the self pointer.
GT_FUNCTION(0x089FD3F4u, mExternalNode_property_map, Word, (Game &game, Ptr<Object_08808D54> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089FD3F4_object> object = get_external_node_property_map(game);
        if (object->f14 != 0u) return object;
    }
    return mNode_property_map(game, pointer_cast<mNode>(self));
}

// Tails into 0x089FD9E8 with the constants 1 and 0xFFFF.
GT_FUNCTION(0x089FDA38u, mEvent_enlist_at_start, Word, (Game &game)) {
    return mEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Tails into 0x089FDE5C with the global pointer at 0x08CF5BBC; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089FDF74u, mEvent_fill_class, Word, (Game &game)) {
    return mEvent_register_members(game, g_m_event_class);
}

// Tails into 0x089FDFF0 with the constants 1 and 0xFFFF.
GT_FUNCTION(0x089FE040u, mEnterEvent_enlist_at_start, Word, (Game &game)) {
    return mEnterEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Tails into 0x089FE04C with the global pointer at 0x08CF5BD8; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089FE114u, mEnterEvent_fill_class, Word, (Game &game)) {
    return mEnterEvent_register_members(game, g_m_enter_event_class);
}

// Tails into 0x089FE61C with the constants 1 and 0xFFFF.
GT_FUNCTION(0x089FE710u, mDBox_enlist_at_start, Word, (Game &game)) {
    return mDBox_enlist_class(game, 1u, 0xFFFFu);
}

// Constructor: installs the vtables 0x08CC8738 at +0x38 and 0x08CC84E0 at +0, then calls the base constructor 0x08A0DD40(self).
GT_FUNCTION(0x089FE990u, mDBox_destroy_2, Word, (Game &game, Ptr<mDBox> self)) {
    self->secondary_method_table = methods_08CC8738;
    self->method_table = methods_of_mDBox;
    return mBox_destroy_2(game, pointer_cast<mBox>(self));
}

// Constructor: installs the vtables 0x08CC8738 at +0x38 and 0x08CC84E0 at +0, then calls the base constructor 0x08A0DD40(self).
GT_FUNCTION(0x089FE9ACu, mDBox_destroy, Word, (Game &game, Ptr<mDBox> self)) {
    self->secondary_method_table = methods_08CC8738;
    self->method_table = methods_of_mDBox;
    return mBox_destroy_2(game, pointer_cast<mBox>(self));
}

// Tails into 0x089FEA10 with the global pointer at 0x08CF5C08; v0 holds 0x08CF0000 on entry.
GT_FUNCTION(0x089FEAD8u, mDBox_fill_class, Word, (Game &game)) {
    return mDBox_register_members(game, g_m_d_box_class);
}

} // namespace gt::game
