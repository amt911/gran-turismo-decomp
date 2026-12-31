// Structured rewrites of functions from 08A34EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08A34EAC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A34EFCu, mSound_enlist_at_start, Word, (Game &game)) {
    return mSound_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A35C30 with a0 = the pointer stored at 0x08CF66F4; v0 is set to 0x08CF0000.
GT_FUNCTION(0x08A35EE0u, mSound_fill_class, Word, (Game &game)) {
    return mSound_register_members(game, g_msound_class);
}

// Tail-calls 0x08A36DE8 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A36E38u, mRText_enlist_at_start, Word, (Game &game)) {
    return mRText_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A37258 with a0 = the pointer stored at 0x08CF6710; v0 is set to 0x08CF0000.
GT_FUNCTION(0x08A37398u, mRText_fill_class, Word, (Game &game)) {
    return mRText_register_members(game, g_mrtext_class);
}

// Tail-calls 0x08A37654 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A376A4u, mRecorder_enlist_at_start, Word, (Game &game)) {
    return mRecorder_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A37998 with a0 = the pointer stored at 0x08CF672C; v0 is set to 0x08CF0000.
GT_FUNCTION(0x08A37AD8u, mRecorder_fill_class, Word, (Game &game)) {
    return mRecorder_register_members(game, g_mrecorder_class);
}

// Tail-calls 0x08A37E34 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A37E84u, mRandom_enlist_at_start, Word, (Game &game)) {
    return mRandom_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A388AC with a0 = the pointer stored at 0x08CF6748; v0 is set to 0x08CF0000.
GT_FUNCTION(0x08A38A20u, mRandom_fill_class, Word, (Game &game)) {
    return mRandom_register_members(game, g_mrandom_class);
}

// Returns a float from the fields of the object in a0: 1.0 when field+0x18 <= field+0x14, otherwise
// (field+0x20 + field+0x1C - field+0x14) / (field+0x18 - field+0x14).
GT_FUNCTION(0x08A38BE0u, get_progress_ratio, Float, (Game &game, Ptr<Object_08A38BE0> object)) {
    const float base = object->base;
    const float span = object->span;
    float result = 1.0f;
    if (!(span <= base)) {
        const float offset = object->offset;
        const float top = object->top;
        result = (top + offset - base) / (span - base);
    }
    return result;
}

// Computes 0x08A38BE0(object) (nudging by 0x3A83126F when it equals the stored value at object+0xD4,
// otherwise storing it), then calls 0x08B29034(object+0x24, clamped value, scale) with scale 0x3E99999A
// (0.3), 0x3C23D70A (0.01) when value < 1.0, or the value clamped to 1.0; returns the float at object+0x2C.
GT_FUNCTION(0x08A38C1Cu, update_displayed_progress, Float, (Game &game, Ptr<Object_08A38BE0> object)) {
    {
        GT_FRAME(0x10u);
        const float computed = get_progress_ratio(game, object);
        float value = computed;
        if (computed == object->fD4) {
            value = computed + float_of(0x3A83126Fu);
        } else {
            object->fD4 = computed;
        }
        float shown = value;
        float scale = float_of(0x3E99999Au);
        if (1.0f < value) {
            shown = 1.0f;
        } else if (value < 1.0f) {
            scale = float_of(0x3C23D70Au);
        }
        blend_value_toward_target(game, address_of(object->displayed_progress), shown, scale);
    }
    return object->displayed_progress.z_position;
}

// Tail-calls 0x08A38CCC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A38D1Cu, mProgress_enlist_at_start, Word, (Game &game)) {
    return mProgress_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
