// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/0897.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Runs `first(object, 0x08CF6ED8)` inside a 0x10-byte frame, then ends with `second(object, argument)`.
template <typename First, typename Second>
u32 call_then_tail(Game &game, u32 object, u32 argument, First first, Second second) {
    {
        GT_FRAME(0x10u);
        first(game, object, &g_empty_holder);
    }
    return second(game, object, argument);
}

static float add_single_r479(float a, float b) {
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return a + b;
}

} // namespace

// Calls 0x08A2A218 on the object, then returns 0x088296FC(object, source).
GT_FUNCTION(0x0882A690u, mOrganizer_holder_from_2, Word, (Game &game, u32 object, u32 source)) {
    return call_then_tail(game, object, source, with_words<func_08A2A218>, with_words<mOrganizer_take_or_empty>);
}

// Updates the object: saves the float at +0x13C to +0xE8, classifies 0x088CEF88's result over it into a mode at +0xE0,
// stores 0x088CEF98's float at +0xEC + 4 * 0x088CF6D0(), and adds +0xD4 into +0xD0.
GT_FUNCTION(0x088CF6D8u, update_ratio_level_and_history, Void, (Game &game, Ptr<Object_088CEA34> object)) {
    GT_FRAME(0x20u);
    const float saved_value = object->short_divisor;
    const float ratio = func_088CEF88(game, object) / saved_value;
    object->default_divisor = saved_value;
    if (ratio < float_of(0x3D4CCCCDu)) {
        object->fE0 = 0u;
    } else {
        u32 mode = 4u;
        if (ratio < float_of(0x3DCCCCCDu)) mode = 1u;
        else if (ratio < float_of(0x3E19999Au)) mode = 2u;
        else if (ratio < float_of(0x3E4CCCCDu)) mode = 3u;
        object->fE0 = mode;
    }
    const u32 index = func_088CF6D0(game, object);
    const float value = get_scaled_ratio(game, object);
    const float first = object->accumulated_value;
    const float second = object->increment_value;
    object->value_history[index] = value;
    object->increment_value = 0.0f;
    object->accumulated_value = add_single_r479(first, second);
}

// A temporary at sp+8 comes from 0x0897E844(source_value), the virtual +0xC of *source fills sp+4, 0x0897F34C combines them,
// the head at sp+4 drops its count and the temporary is destroyed.
GT_FUNCTION(0x0897F474u, set_tooltip_text_from_source, Word, (Game &game, u32, u32 source_value, u32, Ptr<Object_0897F474_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    mToolTipFace_holder_from(game, address_of(local_8), source_value);
    const Ptr<mToolTipFace> first = local_8;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {frame.at(4u), object});
    set_localized_text(game, first, frame.at(4u));
    const u32 temporary = word(game, frame.at(4u));
    const u32 head = temporary - 0xCu;
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
    return gt_core_holder_destroy(game, &local_8);
}

// Calls 0x089948F4 on the object, then returns 0x089953B4(object, source).
GT_FUNCTION(0x08995594u, mScrollRange_holder_from_2, Word, (Game &game, u32 object, u32 source)) {
    return call_then_tail(game, object, source, func_089948F4, with_words<mScrollRange_take_or_empty>);
}

// Calls 0x089A274C on the object, then returns 0x089A34A0(object, source).
GT_FUNCTION(0x089A3704u, mRootWindow_holder_from_2, Word, (Game &game, u32 object, u32 source)) {
    return call_then_tail(game, object, source, func_089A274C, with_words<mRootWindow_take_or_empty>);
}

// Calls 0x08A76AB4 on the object, then returns 0x089AB2C4(object, source).
GT_FUNCTION(0x089AB62Cu, mRenderContext_holder_from_2, Word, (Game &game, u32 object, u32 source)) {
    return call_then_tail(game, object, source, with_words<Holder_copy>, with_words<mRenderContext_take_or_empty>);
}

// Calls 0x089E119C on the object, then returns 0x089BEDA0(object, source).
GT_FUNCTION(0x089BEF20u, mMovieFace_holder_from_2, Word, (Game &game, u32 object, u32 source)) {
    return call_then_tail(game, object, source, func_089E119C, with_words<mMovieFace_take_or_empty>);
}

// Calls 0x08A0D868 on the object, then returns 0x089CACF4(object, source).
GT_FUNCTION(0x089CAE00u, mMBox_holder_from_2, Word, (Game &game, u32 object, u32 source)) {
    return call_then_tail(game, object, source, func_08A0D868, mMBox_take_or_empty);
}

// Calls 0x0899537C on the object, then returns 0x089CD580(object, source).
GT_FUNCTION(0x089CD66Cu, mListBox_holder_from_2, Word, (Game &game, u32 object, u32 source)) {
    return call_then_tail(game, object, source, func_0899537C, with_words<mListBox_take_or_empty>);
}

} // namespace gt::game
