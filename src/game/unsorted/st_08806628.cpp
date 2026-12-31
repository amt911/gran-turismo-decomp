// Structured rewrites of functions from 08806628 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE2.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// For a positive count, adds it to the record (+8, capped at 10000) that the object held at *holder leads to for `key`,
// and stores a new integer object with the total in *out. Arguments: out holder, key, count, holder pointer.
GT_FUNCTION(0x08806628u, adhoc_init_0021D8_addExperiencePoint, Void, (Game &game, u32 out, u32 key, u32 count, Ptr<Object_08806628_3> holder)) {
    GT_FRAME(0x30u);
    if (signed_of(count) <= 0) return;
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    GT_LOCAL(u32, found, 4u);
    stRecord_holder_from_2(game, &found, key);
    const Ptr<Object_08806628_block> block = found;
    if (block == 0u) gt_core_null_object_check(game);
    Ptr<Object_08806628_record> record = block->record;
    if (record == 0u) {
        const Ptr<Object_08806628_inner> inner = block->inner;
        if (inner == 0u) gt_core_null_object_check(game);
        record = inner->record;
    }
    gt_core_holder_destroy(game, &found);
    s32 total = signed_of(answer + record->experience_points);
    const bool within_cap = total < 10001;
    record->experience_points = static_cast<u32>(total);
    if (!within_cap) {
        total = 10000;
        record->experience_points = static_cast<u32>(total);
    }
    GT_LOCAL(u32, number, 0u);
    adhoc_new_integer_object(game, address_of(number), static_cast<u32>(total));
    const u32 value = number;
    if (out != address_of(number)) gt_core_holder_reset(game, out, value);
    gt_core_holder_destroy(game, &number);
}

// Forwards to 0x0880855C with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x088085ACu, hMapArray_enlist_at_start, Word, (Game &game)) {
    return hMapArray_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x08808D54 with the object held in the global at 0x08CE28FC.
GT_FUNCTION(0x08808E54u, hMapArray_fill_class, Word, (Game &game)) {
    return hMapArray_register_members(game, g_hmap_array_class);
}

// Forwards to 0x08809B30 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x08809B80u, mRenderControl_enlist_at_start, Word, (Game &game)) {
    return mRenderControl_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x0880A130 with the object held in the global at 0x08CE2940.
GT_FUNCTION(0x0880A240u, mRenderControl_fill_class, Word, (Game &game)) {
    return mRenderControl_register_members(game, g_render_control_class);
}

// Forwards to 0x0880A5B0 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x0880A600u, mRenderControlFace_enlist_at_start, Word, (Game &game)) {
    return mRenderControlFace_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x0880A924 with the object held in the global at 0x08CE295C.
GT_FUNCTION(0x0880AA04u, mRenderControlFace_fill_class, Word, (Game &game)) {
    return mRenderControlFace_register_members(game, g_render_control_face_class);
}

// Forwards to 0x0880AAB8 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x0880AB08u, mSpectatorDisplayFace_enlist_at_start, Word, (Game &game)) {
    return mSpectatorDisplayFace_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x0880AFAC with the object held in the global at 0x08CE2978.
GT_FUNCTION(0x0880B0ECu, mSpectatorDisplayFace_fill_class, Word, (Game &game)) {
    return mSpectatorDisplayFace_register_members(game, g_spectator_display_face_class);
}

// Forwards to 0x0880B678 with the constant arguments 1 and 0xFFFF.
GT_FUNCTION(0x0880B714u, mSceneFace_enlist_at_start, Word, (Game &game)) {
    return mSceneFace_enlist_class(game, 1u, 0xFFFFu);
}

// Forwards to 0x0880B678 with the constant arguments 0 and 0xFFFF.
GT_FUNCTION(0x0880B720u, mSceneFace_enlist_at_end, Word, (Game &game)) {
    return mSceneFace_enlist_class(game, 0u, 0xFFFFu);
}

// Calls 0x088693C4 on the member at object+0x30 with the low byte of `flag`, holding the object's lock (at its start).
GT_FUNCTION(0x0880BBF4u, set_clear_color_buffer, Void, (Game &game, Ptr<Object_0880BBF4> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, object);
        func_088693C4(game, address_of(object->member), flag);
    }
    gt_libc_page_heap_heap_unlock(game, object);
}

} // namespace gt::game
