// Structured rewrites of functions from 089A1CC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/089A.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards the object held in the global at 0x08CF47C8 to 0x089A1AFC.
GT_FUNCTION(0x089A1CC4u, mScalarInterpolator_fill_class, Word, (Game &game)) {
    return mScalarInterpolator_register_members(game, g_scalar_interpolator_class);
}

// Calls 0x089A2650 with the constants (1, 0xFFFF).
GT_FUNCTION(0x089A26A0u, mSBox_enlist_at_start, Word, (Game &game)) {
    return mSBox_enlist_class(game, 1u, 0xFFFFu);
}

// Sets the two vtable pointers of the object (+0x38 and +0), then runs 0x08A0DD40 on it.
GT_FUNCTION(0x089A29E4u, mSBox_destroy_2, Word, (Game &game, Ptr<mSBox> object)) {
    object->second_method_table = methods_08CBAD00;
    object->method_table = methods_of_mSBox;
    return mBox_destroy_2(game, pointer_cast<mBox>(object));
}

// Sets the two vtable pointers of the object (+0x38 and +0), then runs 0x08A0DD40 on it.
GT_FUNCTION(0x089A2A00u, mSBox_destroy, Word, (Game &game, Ptr<mSBox> object)) {
    object->second_method_table = methods_08CBAD00;
    object->method_table = methods_of_mSBox;
    return mBox_destroy_2(game, pointer_cast<mBox>(object));
}

// Forwards the object held in the global at 0x08CF4834 to 0x089A2A64.
GT_FUNCTION(0x089A2B44u, mSBox_fill_class, Word, (Game &game)) {
    return mSBox_register_members(game, g_sbox_class);
}

// Calls 0x089A2C00 with the constants (1, 0xFFFF).
GT_FUNCTION(0x089A2FB4u, mRootWindow_enlist_at_start, Word, (Game &game)) {
    return mRootWindow_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089A2C00 with the constants (0, 0xFFFF).
GT_FUNCTION(0x089A2FC0u, mRootWindow_enlist_at_end, Word, (Game &game)) {
    return mRootWindow_enlist_class(game, 0u, 0xFFFFu);
}

// Forwards the object held in the global at 0x08CF4860 to 0x089A4648.
GT_FUNCTION(0x089A4AD8u, mRootWindow_fill_class, Word, (Game &game)) {
    return mRootWindow_register_members(game, g_root_window_class);
}

// Runs 0x08A0E050 on the object unless field +0x14 of what 0x08BF6DC0 returns is set.
GT_FUNCTION(0x089A4C18u, mRootWindow_property_map, Word, (Game &game, Ptr<Object_08968668> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089A4C18_state> state = get_root_window_property_map(game);
        if (state->f14 != 0u) return state;
    }
    return mBox_property_map(game, object);
}

// Calls 0x089A698C with the constants (1, 0xFFFF).
GT_FUNCTION(0x089A6A1Cu, mRootTransition_enlist_at_start, Word, (Game &game)) {
    return mRootTransition_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089A698C with the constants (0, 0xFFFF).
GT_FUNCTION(0x089A6A28u, mRootTransition_enlist_at_end, Word, (Game &game)) {
    return mRootTransition_enlist_class(game, 0u, 0xFFFFu);
}

// Stores the value (argument 1) in field +0x18 of the object, under the heap lock at 0x08CF4994.
GT_FUNCTION(0x089A6EF0u, set_first_state, Void, (Game &game, Ptr<mRootTransition> object, u32 value)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
        object->first_state = value;
    }
    gt_libc_page_heap_heap_unlock(game, data_root_transition_lock);
}

} // namespace gt::game
