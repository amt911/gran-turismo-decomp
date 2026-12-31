// Functions from 08828000 on, in address order.
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// MRaceOperator_race_parameter(holder *out, _, n, holder): on the list of the object mRaceOperator_holder_from gives (+0x14): n <= 0
// reads its selection (RaceOperator_race_parameter, mRaceParameter_new_object_for) into out; else selects the held index
// (func_08846E50 of mRaceParameter_holder_from) or none (RaceOperator_set_race_parameter).
GT_FUNCTION(0x08828494u, MRaceOperator_race_parameter, Void, (Game &game, u32 out, u32 source, u32 n, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)mRaceOperator_holder_from(game, &local_8, source);
    const Ptr<Object_08828494_owner> owner = local_8;
    if (owner == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885BE70> list = owner->list;
    (void)gt_core_holder_destroy(game, &local_8);
    if (static_cast<s32>(n) <= 0) {
        (void)mRaceParameter_new_object_for(game, address_of(local_0), RaceOperator_race_parameter(game, list));
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
        return;
    }
    if (*holder == 0u) {
        RaceOperator_set_race_parameter(game, list, 0u);
        return;
    }
    (void)mRaceParameter_holder_from(game, &local_4, holder);
    const u32 item = local_4;
    if (item == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885BE70_1> index = func_08846E50(game, item);
    (void)gt_core_holder_destroy(game, &local_4);
    RaceOperator_set_race_parameter(game, list, index);
}

GT_FUNCTION(0x088292D0u, mOrganizer_the_class, Word, (Game &game)) {
    return g_morganizer_class;
}

GT_FUNCTION(0x088292DCu, mOrganizer_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_morganizer_class = result;
    return result;
}

GT_FUNCTION(0x08829300u, mOrganizer_forget_class, Word, (Game &game)) {
    g_morganizer_class = 0u;
    return ((data_organizer_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0882930Cu, mOrganizer_holder_class, Word, (Game &game)) {
    return mOrganizer_the_class(game);
}

GT_FUNCTION(0x08829314u, func_08829314, Word, (Game &game, Ptr<Object_08829314> self)) {
    return self->f18 + 12u;
}

// 0x08829320: 0x08B0979C() makes an object, 0x08B0980C(object) prepares it and the result is handed to
// 0x08B08AE0 as a tail call (a0 = the second call's result; v0 = it as well when the tail target returns).
GT_FUNCTION(0x08829320u, MOrganizer_clearNetworkGameInformation, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B0980C> object = func_08B0979C(game);
    const Ptr<Object_08B08AE0> prepared = func_08B0980C(game, object);
    frame.close();
    return clear_network_game_information(game, prepared);
}

GT_FUNCTION(0x08829348u, func_08829348, Void, (Game &game, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08829350u, func_08829350, Void, (Game &game, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08829358u, MOrganizer_setForceReplayCameraSet, Void, (Game &)) {
}

GT_FUNCTION(0x08829360u, MOrganizer_setForceInCarModel, Void, (Game &)) {
}

GT_FUNCTION(0x08829368u, MOrganizer_setForceAllVisionList, Void, (Game &)) {
}

// func_0882214C with other constants:
GT_FUNCTION(0x08829458u, func_08829458, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), g_five_attribute_class);
    func_08A53224(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08829490u, create_personal_status, Void, (Game &game, u32 text)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = text;
        put(game, slot, g_personal_status_class);
        func_08A53224(game, self, slot);
    }
}

GT_FUNCTION(0x088294C8u, func_088294C8, Word, (Game &game, Ptr<Object_088294C8> self)) {
    return self->f18;
}

GT_FUNCTION(0x088294D0u, func_088294D0, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return self->interface_objects[1u].end;
}

GT_FUNCTION(0x08829598u, set_first_event_callback_2, Void, (Game &game, u32 event_callback)) {
    {
        GT_FRAME(0x10u);
        {
            u32 value = event_callback;
            gt_libc_page_heap_heap_lock(game, &g_organizer_callback_mutex);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = g_first_event_callback_2;
            if (old != 0u) gt_core_object_release_weak(game, old);
            g_first_event_callback_2 = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_organizer_callback_mutex);
}

GT_FUNCTION(0x08829604u, set_second_event_callback_2, Void, (Game &game, u32 event_callback)) {
    {
        GT_FRAME(0x10u);
        {
            u32 value = event_callback;
            gt_libc_page_heap_heap_lock(game, &g_organizer_callback_mutex);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = g_second_event_callback_2;
            if (old != 0u) gt_core_object_release_weak(game, old);
            g_second_event_callback_2 = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_organizer_callback_mutex);
}

GT_FUNCTION(0x08829670u, func_08829670, Word, (Game &game, u32 target, u32 source)) {
    return func_08A2A228(game, target, source);
}

GT_FUNCTION(0x08829678u, func_08829678, Word, (Game &game, u32 target, u32 source)) {
    return func_08A2A228(game, target, source);
}

GT_FUNCTION(0x08829680u, func_08829680, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A2A218(game, target, source);
}

GT_FUNCTION(0x08829688u, func_08829688, Word, (Game &game, u32 target, u32 source)) {
    return func_08A2A218(game, target, source);
}

GT_FUNCTION(0x08829690u, mOrganizer_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08829690_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mOrganizer_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x088296FCu, mOrganizer_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_088296FC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mOrganizer_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x088297A8u, mOrganizer_holder_from, Void, (Game &game, Ptr<u32> out, Ptr<Object_088296FC_1> source)) {
    func_08A2A218(game, out, &g_empty_holder);  // a holder that holds nothing
    mOrganizer_take_or_empty(game, out, source);
}

// 0x0882994C: 0x088297A8(scope), 0x088294D0(scope) -> 0x0885EEE0.
GT_FUNCTION(0x0882994Cu, MOrganizer_endExternalReplayBuffer, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885EEE0> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    func_0885EEE0(game, value);
}

GT_FUNCTION(0x08829D98u, MOrganizer_clearCourseGadget, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> found = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    const Ptr<Object_08865F04_2> answer = func_0885EDF8(game, found);
    return release_all_entries_locked(game, answer);
}

GT_FUNCTION(0x08829DF8u, MOrganizer_killAllGhosts, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 found = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    const Ptr<Object_08891574> answer = func_0885EE70(game, found);
    return reset_ghost_data(game, answer);
}

// 0x08829E58: the same scope and lookup, action 0x0885F46C.
GT_FUNCTION(0x08829E58u, MOrganizer_endSession, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885F46C> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return finish_race_and_wait(game, value);
}

// 0x08829EB0: action 0x0885EBB0.
GT_FUNCTION(0x08829EB0u, MOrganizer_setMatchingComplete, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885EBB0> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return func_0885EBB0(game, value);
}

// 0x08829F08: action 0x0885E414.
GT_FUNCTION(0x08829F08u, MOrganizer_clearPersonalStatus, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E414> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    func_0885E414(game, value);
}

// 0x08829F60: action 0x0885F460.
GT_FUNCTION(0x08829F60u, MOrganizer_finishTrackDay, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885F460> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return func_0885F460(game, value);
}

// 0x08829FB8: action 0x0885F444.
GT_FUNCTION(0x08829FB8u, MOrganizer_startTrackDay, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885F444> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return set_two_flags(game, value);
}

// 0x0882A010: action 0x0885EA48.
GT_FUNCTION(0x0882A010u, MOrganizer_setNetworkStartSync, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885EA48> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return func_0885EA48(game, value);
}

// 0x0882A068: action 0x0885E940.
GT_FUNCTION(0x0882A068u, MOrganizer_exitCourse, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E940> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    reset_on_course_exit(game, value);
}

// 0x0882A118: action 0x0885E8DC.
GT_FUNCTION(0x0882A118u, MOrganizer_loadCarSync, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E8DC> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return wait_until_slots_loaded(game, value);
}

// 0x0882A170: action 0x0885E878.
GT_FUNCTION(0x0882A170u, MOrganizer_loadCourseSync, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E878> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return wait_until_course_enterable(game, value);
}

GT_FUNCTION(0x0882A1C8u, MOrganizer_requestLoadingCourse, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0885E7DC> value = func_088294D0(game, object);
    (void)gt_core_holder_destroy(game, &local_0);
    return Organizer_request_loading_course(game, value);
}

// 0x0882A220: action 0x0885E7DC.
GT_FUNCTION(0x0882A220u, MOrganizer_buildRaceCompleteSync, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E7DC> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return wait_until_ready(game, value);
}

GT_FUNCTION(0x0882A278u, MOrganizer_resetForceCamera, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E710> found = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    const Ptr<Object_08917E90> answer = func_0885E710(game, found);
    return initialize_entries_and_clear_flag(game, answer);
}

GT_FUNCTION(0x0882A2D8u, MOrganizer_setForceCamera, Void, (Game &game, u32, u32 source, u32 argument_count)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    if (static_cast<s32>(argument_count) < 2) return;
    mOrganizer_holder_from(game, &slot, source);
    const u32 value = slot;
    if (value == 0u) gt_core_null_object_check(game);
    gt_core_holder_destroy(game, &slot);
}

// 0x0882A480: action 0x0885E764.
GT_FUNCTION(0x0882A480u, MOrganizer_syncGameObjectLoop, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E764> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return func_0885E764(game, value);
}

// 0x0882A4D8: action 0x0886006C.
GT_FUNCTION(0x0882A4D8u, MOrganizer_stopGameObjectLoop, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0886006C> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return func_0886006C(game, value);
}

// 0x0882A588: action 0x088622B8.
GT_FUNCTION(0x0882A588u, MOrganizer_enableSingleOnlineRace, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088622B8> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    return func_088622B8(game, value);
}

// 0x0882A5E0: action 0x08863340.
GT_FUNCTION(0x0882A5E0u, MOrganizer_finalize, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08863340> value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &local_0);
    func_08863340(game, value);
}

// MOrganizer_initialize() -> func_08863094(func_088294D0(the object a holder made by mOrganizer_holder_from gives)); the holder released.
GT_FUNCTION(0x0882A638u, MOrganizer_initialize, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mOrganizer_holder_from(game, &local_0, source);
    const Ptr<Object_0881B068> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08863094> value = func_088294D0(game, object);
    (void)gt_core_holder_destroy(game, &local_0);
    return func_08863094(game, value);
}

// With a positive count (a2): from two entries on, the object in the slot at a3 (+4, then its vtable's +0x3C method) gives
// the middle value. 0x088297A8 fills a temporary at sp+0 from a1, 0x088294D0 turns its word into a handle, and the slot's
// object (+0, then its +0x3C method) goes to 0x0885F82C with the handle, its result and the middle value.
GT_FUNCTION(0x0882A954u, MOrganizer_setCamera, Void, (Game &game, u32, u32 position, u32 count, Ptr<Object_0882A954_3> slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        u32 middle = 0u;
        if (static_cast<s32>(count) >= 2) {
            const Ptr<Object_0882A954_first> first = slot->f4;
            if (first == 0u) gt_core_null_object_check(game);
            middle = call_pointer(game, first->method_table->f3C, {first}).v0;
        }
        mOrganizer_holder_from(game, &local_0, position);
        const Ptr<Object_0881B068> result = local_0;
        if (result == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0885F82C> handle = func_088294D0(game, result);
        gt_core_holder_destroy(game, &local_0);
        const Ptr<Object_0882A954_target> target = slot->target;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, target->method_table->f3C, {target}).v0;
        func_0885F82C(game, handle, value, middle);
    }
}

// MOrganizer_setCameraWithMount(a0, key, count, args): nothing when count < 2. With w the word of the value object mOrganizer_holder_from(temp, key)
// fills (gt_core_null_object_check(0x08C9A2F8) when 0; destroyed after): func_0885F838(func_088294D0(w), slot(args->+0),
// slot(args->+4), count >= 3 ? slot(args->+8) : 0), slot being an object's virtual slot 0x3C (gt_core_null_object_check(0x08C9A2B4)
// first when the object is 0; the third is asked first).
GT_FUNCTION(0x0882AA38u, MOrganizer_setCameraWithMount, Word, (Game &game, u32, u32 key, u32 count, Ptr<Object_0882AA38_3> args)) {
    if (signed_of(count) < 2) {
        return 1u;  // the original's v0 there: its `slti v0, a2, 2` (synthetic cases)
    }
    GT_FRAME(0x30u);
    const auto slot = [&](Ptr<Object_0882AA38_3> address) {
        const u32 object = address->f0;
        if (object == 0u) gt_core_null_object_check(game);
        return call_virtual(game, object, 0x3Cu, {object}).v0;
    };
    const u32 third = signed_of(count) < 3 ? 0u : slot(args + 8u);
    GT_LOCAL(u32, temporary, 0u);
    mOrganizer_holder_from(game, &temporary, key);
    const Ptr<Object_0881B068> value = temporary;
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885F838> found = func_088294D0(game, value);
    gt_core_holder_destroy(game, &temporary);
    const u32 first = slot(args);
    const u32 second = slot(args + 4u);
    return func_0885F838(game, found, first, second, third);
}

GT_FUNCTION(0x0882AF64u, MOrganizer_setOverRideMipMapLv, Void, (Game &game, u32, u32, u32 count, Ptr<Object_0882AF64_3> arguments)) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_0882AF64_object> object = arguments->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
        g_mipmap_override_level->f0 = value;
    }
}

GT_FUNCTION(0x0882B698u, MOrganizer_entryRaceRequest, Void, (Game &game, u32, u32 argument_value, u32 count, Ptr<Object_0882B698_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, text, 0u);
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_0882B698_target> target = holder->target;
        {
            if (target == 0u) {
                                  gt_core_null_object_check(game);
                              }
        }
        const u32 result = call_pointer(game, target->method_table->f3C, {target}).v0;
        mOrganizer_holder_from(game, &text, argument_value);
        const Ptr<Object_0881B068> source = text;
        {
            if (source == 0u) {
                                  gt_core_null_object_check(game);
                              }
        }
        const Ptr<Object_0881B068> converted = func_088294D0(game, source);
        const Ptr<Object_08865F04_2> value = func_0885EDF8(game, converted);
        gt_core_holder_destroy(game, &text);
        enter_car_into_race(game, value, result);
    }
}

// Sets bit 0 of the word +0x638 of the object that a0's table returns (0x0885EDF8) from the virtual +0x3C of the
// object in a3, after the text at sp+0 is converted (0x088294D0) and released; the object's pointer may be 0x08C9A2B4-checked.
GT_FUNCTION(0x0882BC68u, MOrganizer_setSceneQualityInRaceNoInterior, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0882BC68_3> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 0u);
    if (static_cast<s32>(count) > 0) {
        mOrganizer_holder_from(game, &temp, source);
        const Ptr<Object_0881B068> text = temp;
        if (text == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881B068> converted = func_088294D0(game, text);
        const Ptr<Object_0882BC68_target> target = func_0885EDF8(game, converted);
        gt_core_holder_destroy(game, &temp);
        const Ptr<Object_0882BC68_object> object = slot->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->method_table->f3C;
        const u32 flag = call_pointer(game, method, {object}).v0;
        const u32 bits = target->scene_quality_bits;
        target->scene_quality_bits = ((bits & ~(1u << 0u)) | ((flag & 1u) << 0u));
    }
}

// Sets bit 2 of the word +0x638 of the object that a0's table returns (0x0885EDF8) from the virtual +0x3C of the
// object in a3, after the text at sp+0 is converted (0x088294D0) and released; the object's pointer may be 0x08C9A2B4-checked.
GT_FUNCTION(0x0882BDB8u, MOrganizer_setSceneQualityInRaceSimpleSmoke, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0882BDB8_3> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temp, 0u);
    if (static_cast<s32>(count) > 0) {
        mOrganizer_holder_from(game, &temp, source);
        const Ptr<Object_0881B068> text = temp;
        if (text == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881B068> converted = func_088294D0(game, text);
        const Ptr<Object_0882BDB8_target> target = func_0885EDF8(game, converted);
        gt_core_holder_destroy(game, &temp);
        const Ptr<Object_0882BDB8_object> object = slot->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->method_table->f3C;
        const u32 flag = call_pointer(game, method, {object}).v0;
        const u32 bits = target->scene_quality_bits;
        target->scene_quality_bits = ((bits & ~(1u << 2u)) | ((flag & 1u) << 2u));
    }
}

} // namespace gt::game
