// Structured rewrites of functions from 08974298 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Hands the object held in the global at 0x08CF3F7C to 0x08974180.
GT_FUNCTION(0x08974298u, mWatcher_fill_class, Word, (Game &game)) {
    return mWatcher_register_members(game, g_watcher_class);
}

// Calls 0x08974388 with 1 and 0xFFFF.
GT_FUNCTION(0x0897454Cu, mVectorInterpolator_enlist_at_start, Word, (Game &game)) {
    return mVectorInterpolator_enlist_class(game, 1u, 0xFFFFu);
}

// Copies the two floats at `source` to +0x20/+0x24 of every 0x30-byte row (table at object+0xA8); the row count is virtual +0x1C8. Returns 0.
GT_FUNCTION(0x08974618u, set_all_start_values, Word, (Game &game, Ptr<Object_08974618> object, Ptr<Object_08974618_1> source)) {
    GT_FRAME(0x20u);
    for (s32 index = 0; index < signed_of(call_virtual(game, object, 0x1C8u, {object}).v0); ++index) {
        const Ptr<Object_08974618_row> row = object->rows + static_cast<u32>(index) * 0x30u;
        row->f20 = source->start_x;
        row->f24 = source->start_y;
    }
    return 0u;
}

// Copies the two floats at `source` to +0x28/+0x2C of every 0x30-byte row (table at object+0xA8); the row count is virtual +0x1C8. Returns 0.
GT_FUNCTION(0x08974698u, set_all_end_values, Word, (Game &game, Ptr<Object_08974698> object, Ptr<Object_08974698_1> source)) {
    GT_FRAME(0x20u);
    for (s32 index = 0; index < signed_of(call_virtual(game, object, 0x1C8u, {object}).v0); ++index) {
        const Ptr<Object_08974698_row> row = object->rows + static_cast<u32>(index) * 0x30u;
        row->f28 = source->end_x;
        row->f2C = source->end_y;
    }
    return 0u;
}

// Passes the object to 0x089D7D14 unless the word at +0x14 of what 0x08BECDA4 returns is set.
GT_FUNCTION(0x089751CCu, Class_08CCDE00_forward_unless_container_flag_set, Word, (Game &game, Ptr<Object_0897434C> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089751CC_state> state = get_listed_names_tree(game);
        if (state->container_flag != 0u) return state;
    }
    return func_089D7D14(game, address_of(object->elements[0u].f0));
}

// Hands the object held in the global at 0x08CF3FB8 to 0x089757A4.
GT_FUNCTION(0x0897596Cu, mVectorInterpolator_fill_class, Word, (Game &game)) {
    return mVectorInterpolator_register_members(game, g_vector_interpolator_class);
}

// Calls 0x08976870 with 1 and 0xFFFF.
GT_FUNCTION(0x089768C0u, mVScrollbar_enlist_at_start, Word, (Game &game)) {
    return mVScrollbar_enlist_class(game, 1u, 0xFFFFu);
}

// Hands the object held in the global at 0x08CF4028 to 0x08976BE4.
GT_FUNCTION(0x08976CC4u, mVScrollbar_fill_class, Word, (Game &game)) {
    return mVScrollbar_register_members(game, g_vscrollbar_class);
}

// Calls 0x08976D94 with 1 and 0xFFFF.
GT_FUNCTION(0x08976DE4u, mVBox_enlist_at_start, Word, (Game &game)) {
    return mVBox_enlist_class(game, 1u, 0xFFFFu);
}

// Hands the object held in the global at 0x08CF4044 to 0x08977108.
GT_FUNCTION(0x089771E8u, mVBox_fill_class, Word, (Game &game)) {
    return mVBox_register_members(game, g_vbox_class);
}

// Returns float `column` of row `row` (0x58 bytes per row) of the table at object+0x94.
GT_FUNCTION(0x089771F4u, get_current_value, Float, (Game &game, Ptr<Object_089771F4> object, u32 row, u32 column)) {
    return float_at(game, object + row * 0x58u + column * 4u + 0x94u);
}

// Returns float `column` of row `row` (0x58 bytes per row) of the table at object+0xEC.
GT_FUNCTION(0x08977290u, get_previous_value, Float, (Game &game, u32 object, u32 row, u32 column)) {
    return float_at(game, object + row * 0x58u + column * 4u + 0xECu);
}

} // namespace gt::game
