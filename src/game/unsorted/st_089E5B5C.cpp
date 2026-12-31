// Structured rewrites of functions from 089E5B5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E5B5C {

using namespace gt::game::structured;

namespace {

// Empties a vector of 4-byte elements: clears its three pointers, destroys the elements (0x08C02614) and frees the block.
static void clear_word_vector_783(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 tag) {
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    give(ctx, begin);
    call(rt, ctx, 0x08C02614u, {begin, end, tag, capacity});
    const s32 count = signed_of(capacity - begin) >> 2;
    give(ctx, static_cast<u32>(count));
    if (begin != 0u) {
        call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(count) * 4u, 4u});
    }
}

} // namespace

} // namespace st_089E5B5C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089E5B5C;

// Next value on the way from `current` to `target`: a proportional step (delta * rate), or with flag 0x10 at object+0x150 and
// the gap within `limit`, a constant step of |limit| * rate. Snaps to the target when close enough.
GT_FUNCTION(0x089E5B5Cu, step_value_toward_target_2, Float, (Game &game, Ptr<Object_089699D8> self, float target, float current, float step_limit, float rate)) {
    const u32 flags = self->source.f0;
    const float limit = std::fabs(step_limit);
    const float delta = target - current;
    if ((flags & 0x10u) != 0u && !(limit < std::fabs(delta))) {
        const float step = limit * rate;
        float next = 0.0f < delta ? current + step : current - step;
        if (std::fabs(target - next) <= step) next = target;
        return next;
    }
    const float step = delta * rate;
    return std::fabs(step) < float_of(0x3C23D70Au) ? target : current + step;
}

// In mode 2 builds three temporary strings (from `name` and the two words at `source`), hands them to 0x089E63F0 on the object
// of the first, and destroys them. Arguments: a1 = name, a2 = mode, a3 = source.
GT_FUNCTION(0x089E6460u, MIconBox_enterDragMode, Word, (Game &game, u32, u32 name, u32 mode, Ptr<Object_089E6460_3> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode != 2u) return 2u;
    GT_LOCAL(u32, text_a, 8u);
    GT_LOCAL(u32, text_b, 0xCu);
    GT_LOCAL(u32, text_c, 0x10u);
    mIconBox_holder_from_2(game, address_of(text_a), name);
    const u32 first = source->f0;
    local_4 = first;
    func_089AB244(game, &text_b, address_of(local_4));
    const u32 second = source->f4;
    local_0 = second;
    func_08969188(game, &text_c, address_of(local_0));
    const Ptr<mIconBox> object = text_a;
    if (object == 0u) gt_core_null_object_check(game);
    enter_drag_mode(game, object, text_b, text_c);
    gt_core_holder_destroy(game, &text_c);
    gt_core_holder_destroy(game, &text_b);
    return gt_core_holder_destroy(game, &text_a);
}

// Calls 0x0899B180 on the object unless the record returned by 0x08C098CC has a non-zero word at +0x14.
GT_FUNCTION(0x089E6758u, mIconBox_property_map, Word, (Game &game, Ptr<mIconBox> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089E6758_record> record = get_m_2(game);
        if (record->f14 != 0u) return record;
    }
    return mScrollArea_property_map(game, pointer_cast<mScrollArea>(object));
}

// Number of 4-byte elements in the vector of the current entry (index at object+0x180, 12-byte entries from object+0x160).
GT_FUNCTION(0x089E6B00u, get_item_count, Word, (Game &game, Ptr<Object_089699D8> object)) {
    const u32 index = object->current_array_element;
    const u32 entry = object + index * 12u + 0x160u;
    const u32 begin = word(game, entry + 8u);
    return static_cast<u32>(signed_of(word(game, entry + 0xCu) - begin) >> 2);
}

// Calls 0x089E8CF4 on the object held in the global at 0x08CF564C.
GT_FUNCTION(0x089E94F8u, mIconBox_fill_class, Word, (Game &game)) {
    return mIconBox_register_members(game, g_m_icon_box_class);
}

// Constructor step: runs 0x08993DEC(object, 0), then sets the vtables at +0x38 and +0.
GT_FUNCTION(0x089ECFE0u, mHScrollbar_construct_2, Word, (Game &game, Ptr<mHScrollbar> object)) {
    GT_FRAME(0x10u);
    mScrollbar_construct(game, pointer_cast<mScrollbar>(object), 0u);
    object->secondary_method_table = methods_08CC8EA0;
    object->method_table = methods_of_mHScrollbar;
    return methods_08CC8EA0;
}

// Calls 0x089ED060(1, 0xFFFF).
GT_FUNCTION(0x089ED0B0u, mHScrollbar_enlist_at_start, Word, (Game &game)) {
    return mHScrollbar_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089ED3D4 on the object held in the global at 0x08CF579C.
GT_FUNCTION(0x089ED4B4u, mHScrollbar_fill_class, Word, (Game &game)) {
    return mHScrollbar_register_members(game, g_m_h_scrollbar_class);
}

// Calls 0x089ED584(1, 0xFFFF).
GT_FUNCTION(0x089ED5D4u, mHBox_enlist_at_start, Word, (Game &game)) {
    return mHBox_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089ED8F8 on the object held in the global at 0x08CF57B8.
GT_FUNCTION(0x089ED9D8u, mHBox_fill_class, Word, (Game &game)) {
    return mHBox_register_members(game, g_m_h_box_class);
}

// Calls 0x089EDC38(1, 0xFFFF).
GT_FUNCTION(0x089EDEC4u, mGraphFace_enlist_at_start, Void, (Game &game)) {
    mGraphFace_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
