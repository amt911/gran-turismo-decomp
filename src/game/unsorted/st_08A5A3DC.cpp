// Structured rewrites of functions from 08A5A3DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08A5A2FC on the object held in the global at 0x08CF6EB4.
GT_FUNCTION(0x08A5A3DCu, stByte_fill_class, Word, (Game &game)) {
      // left in v0 for the callee
    return stByte_register_members(game, g_stbyte_class);
}

// Calls 0x08A5A4E8 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A5A538u, stArray_enlist_at_start, Word, (Game &game)) {
    return stArray_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A5B8C0 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A5B8E0u, func_08A5B8E0, Word, (Game &game)) {
    return destroy_static_null_value(game, 1u, 0xFFFFu);
}

// Drops a strong reference of the control block that the pointer at argument 0 holds, if there is one.
GT_FUNCTION(0x08A5B9D0u, release_strong_control_block_reference, Word, (Game &game, Ptr<Object_08A5B9D0> self)) {
    const u32 block = self->control_block;
    if (block == 0u) return block;
    return gt_core_object_release(game, block);
}

// Calls 0x08A5BE8C with the fixed arguments (0, 0xFFFF).
GT_FUNCTION(0x08A5CB10u, func_08A5CB10, Void, (Game &game)) {
    init_or_destroy_static_symbols(game, 0u, 0xFFFFu);
}

// Calls 0x08A5BE8C with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A5CB1Cu, func_08A5CB1C, Void, (Game &game)) {
    init_or_destroy_static_symbols(game, 1u, 0xFFFFu);
}

// Calls 0x08A5D060 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A5D0B0u, hVariable_enlist_at_start, Word, (Game &game)) {
    return hVariable_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A5D0BC on the object held in the global at 0x08CFF17C.
GT_FUNCTION(0x08A5D184u, hVariable_fill_class, Word, (Game &game)) {
      // left in v0 for the callee
    return hVariable_register_members(game, g_hvariable_class);
}

// Tells whether the field at +0xC of the object (argument 0) differs from the global at 0x08CF6FDC.
GT_FUNCTION(0x08A5D4F4u, func_08A5D4F4, Word, (Game &game, Ptr<Object_08838DA8_1> object)) {
    return object->fC != g_empty_symbol ? 1u : 0u;
}

// Destructor of the object (argument 0): sets its vtable, drops the weak reference at +0x10, clears +0xC and runs 0x08A5BB5C.
GT_FUNCTION(0x08A5D684u, Class_08CD2578_destroy, Word, (Game &game, Ptr<Object_08A5D544> object)) {
    {
        GT_FRAME(0x10u);
        const u32 block = object->block;
        object->method_table = methods_08CD2578;
        if (block != 0u) gt_core_object_release_weak(game, block);
        Symbol_release(game, address_of(object->symbol));
    }
    return func_08A5BB5C(game, address_of(object->method_table));
}

// Calls 0x08A5DB74 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A5DBC4u, hULong_enlist_at_start, Word, (Game &game)) {
    return hULong_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A5F0A4 on the object held in the global at 0x08CFF19C.
GT_FUNCTION(0x08A5F244u, hULong_fill_class, Word, (Game &game)) {
      // left in v0 for the callee
    return hULong_register_members(game, g_hulong_class);
}

} // namespace gt::game
