// Structured rewrites of functions from 089C10C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF4.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When count (a2) is 2 or more, builds three smart pointers (one by itself, one from source (a3), one from source+4), checks
// the first and third for null, passes them to 0x089C1440 and destroys them.
GT_FUNCTION(0x089C151Cu, MMovieFace_load, Void, (Game &game, u32, u32 receiver, s32 count, Ptr<Object_089C151C_3> source)) {
    if (count < 2) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first_holder, 0u);
    GT_LOCAL(u32, second_holder, 4u);
    GT_LOCAL(u32, third_holder, 8u);
    mMovieFace_holder_from(game, address_of(first_holder), receiver);
    mRenderContext_holder_from(game, &second_holder, pointer_cast<Object_089AB2C4_1>(source));
    convert_to_string(game, &third_holder, address_of(source->f4));
    const Ptr<Object_089C1440> first = first_holder;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A6BFFC> third = third_holder;
    const u32 second = second_holder;
    if (third == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08A6BFFC(game, third);
    set_source_name(game, first, second, converted);
    gt_core_holder_destroy(game, &third_holder);
    gt_core_holder_destroy(game, &second_holder);
    gt_core_holder_destroy(game, &first_holder);
}

// Jumps to 0x089C17B4 with (1, 0xFFFF).
GT_FUNCTION(0x089C19DCu, mMoveActor_enlist_at_start, Word, (Game &game)) {
    return mMoveActor_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x089C1A1C on the object (a0) with its field at +0x90 and the float at +0xA0.
GT_FUNCTION(0x089C1AD4u, func_089C1AD4, Void, (Game &game, Ptr<mMoveActor> object)) {
    set_box_and_reset_state(game, object, address_of(object->scaled_box), object->factor);
}

// Asks 0x08C00754 for its record; when the record's word at +0x14 is zero, jumps to 0x08A10154 with the object (a0).
GT_FUNCTION(0x089C2CA8u, mMoveActor_property_map, Word, (Game &game, Ptr<mMoveActor> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089C2CA8_record> record = get_move_actor_property_map(game);
        if (record->f14 != 0u) return record;
    }
    return mActor_property_map(game, pointer_cast<mNode>(object));
}

// Jumps to 0x089C2D2C with the global object at 0x08CF4DA4.
GT_FUNCTION(0x089C2FA0u, mMoveActor_fill_class, Word, (Game &game)) {
    return mMoveActor_register_members(game, g_move_actor_class);
}

// Jumps to 0x089C3754 with (1, 0xFFFF).
GT_FUNCTION(0x089C37A4u, mMotionEvent_enlist_at_start, Word, (Game &game)) {
    return mMotionEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Jumps to 0x089C37B0 with the global object at 0x08CF4E40.
GT_FUNCTION(0x089C38B0u, mMotionEvent_fill_class, Word, (Game &game)) {
    return mMotionEvent_register_members(game, g_motion_event_class);
}

// Runs the call sequence for mode (a1): 0 and 1 use 0x08B58874 / 0x08B584D0 / 0x08B58744, 2 uses 0x08B54FB8; both finish by
// jumping with 0x6F. Any other mode returns 2.
GT_FUNCTION(0x089C4810u, set_blend_mode, Word, (Game &game, Ptr<Object_08809BB0_1>, u32 mode)) {
    u32 last_function = 0u;
    {
        GT_FRAME(0x10u);
        if (mode == 1u) {
        } else {
            if (mode != 2u && mode != 0u) return 2u;
        }
        if (mode == 2u) {
            render::disable(game, 0x8002u);
            last_function = 0x08B54FB8u;
        } else {
            render::enable(game, 0x8002u);
            render::set_blend(game, 0x400u, 0x302u, mode == 1u ? 1u : 0x303u);
            render::set_alpha_test(game, 6u, 0u, 0xFFu);
            last_function = 0x08B58874u;
        }
    }
    return call_address(game, last_function, {0x6Fu}).v0;
}

// Recurses into every item of every group in the object's list at +0x44 (groups link at +0x18, items start at group+0xC and
// link at +0x54), then jumps to 0x08A7D24C with the object (a0).
GT_FUNCTION(0x089C4BB0u, clear_caches_recursively, Void, (Game &game, Ptr<Object_089675A0> object)) {
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_089C4BB0_group> group = word(game, object + 0x44u); group != 0u; group = group->next_group) {
            for (Ptr<Object_089675A0> item = group->first_item; item != 0u; item = word(game, item + 0x54u)) {
                clear_caches_recursively(game, item);
            }
        }
    }
    clear_entries_and_evict_cache(game, object);
}

// Jumps to 0x089C4CD0 with (1, 0xFFFF).
GT_FUNCTION(0x089C4DC0u, func_089C4DC0, Word, (Game &game)) {
    return init_static_objects(game, 1u, 0xFFFFu);
}

} // namespace gt::game
