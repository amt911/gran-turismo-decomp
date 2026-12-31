// Structured rewrites of functions from 08827890 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C99.hpp"
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0882.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08827890 {

using namespace gt::game::structured;

namespace {

// The object a shared-pointer holder points at, after the engine's empty "null object" check with the given class name.
static u32 checked_object_008(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 class_name) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}
// The word at +0x14 of the object 0x088248E4 puts in the temporary holder, read before the holder is destroyed.
static u32 operation_target_008(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 context) {
    call(rt, ctx, 0x088248E4u, {holder, context});
    const u32 target = word(rt, checked_object_008(rt, ctx, holder, text_08C99B4C) + 0x14u);
    call(rt, ctx, guest::holder_destroy, {holder});
    return target;
}
// Copies the temporary holder into the destination holder (unless they are the same) and destroys the temporary.
static void move_holder_008(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    const u32 value = word(rt, temporary);
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, value});
    call(rt, ctx, guest::holder_destroy, {temporary});
}
// What 0x088294D0 gives for the object 0x088297A8 puts in the temporary holder.
static u32 current_handle_008(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 context) {
    call(rt, ctx, 0x088297A8u, {holder, context});
    const u32 object = checked_object_008(rt, ctx, holder, text_08C9A2F8);
    const u32 handle = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    return handle;
}

} // namespace

} // namespace st_08827890
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08827890;

// Only for a positive count (count): the text the object in the slot at a3 gives (virtual +0x3C) is looked up in the operation of
// context a1; the account car parameter found (or an empty value for index -1) goes into the holder a0.
GT_FUNCTION(0x08827890u, MRaceOperator_getSlotCarParameter, Void, (Game &game, u32 output, u32 context, u32 count, u32 slot)) {
    if (signed_of(count) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_0885C2C0> operation = operation_target_008(game.rt, game.ctx, frame.at(8u), context);
    const u32 source = checked_object_008(game.rt, game.ctx, slot, text_08C99B24);
    const u32 name = call_virtual(game, source, 0x3Cu, {source}).v0;
    const u32 index = func_0885C2C0(game, operation, name);
    if (index == 0xFFFFFFFFu) {
        Holder_make_empty(game, frame.at(0u));
        move_holder_008(game.rt, game.ctx, output, frame.at(0u));
        return;
    }
    const Ptr<Object_08857B24_1> found = RaceOperator_get_account_car_parameter(game, operation, index);
    if (found == 0u) return;
    make_car_parameter_holder(game, address_of(local_4), found, 0u);
    move_holder_008(game.rt, game.ctx, output, address_of(local_4));
}

// Like 0x08827890 with the fixed car parameter, which is used without a null test: only for a positive count (count), the
// parameter named by the object in the slot at a3 (or an empty value for index -1) goes into the holder a0.
GT_FUNCTION(0x088279A4u, MRaceOperator_getSlotFixedCarParameter, Void, (Game &game, u32 output, u32 context, u32 count, u32 slot)) {
    if (signed_of(count) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_0885C2C0> operation = operation_target_008(game.rt, game.ctx, frame.at(8u), context);
    const u32 source = checked_object_008(game.rt, game.ctx, slot, text_08C99B24);
    const u32 name = call_virtual(game, source, 0x3Cu, {source}).v0;
    const u32 index = func_0885C2C0(game, operation, name);
    if (index == 0xFFFFFFFFu) {
        Holder_make_empty(game, frame.at(0u));
        move_holder_008(game.rt, game.ctx, output, frame.at(0u));
        return;
    }
    const Ptr<Object_08857B24_1> found = RaceOperator_get_account_fixed_car_parameter(game, operation, index);
    make_car_parameter_holder(game, address_of(local_4), found, 0u);
    move_holder_008(game.rt, game.ctx, output, address_of(local_4));
}

// Static constructor / destructor of this unit's globals: a0 is 1 to build or 0 to tear down, a1 must be the priority
// 0xFFFF. Any other request returns 0xFFFF.
GT_FUNCTION(0x08829370u, mOrganizer_enlist_class, Word, (Game &game, u32 build, u32 priority)) {
    if (build == 1u && priority == 0xFFFFu) {
        {
            GT_FRAME(0x10u);
            LightMutex_create(game, &g_organizer_callback_mutex);
        }
        g_first_event_callback_2 = 0u;
        g_second_event_callback_2 = 0u;
        return ClassRecord_enlist(game, &g_organizer_class_record, text_08C9A29C, 0x20u, 0x088292DCu, 0x0882D3D8u, 0x08829300u);
    }
    if (build == 0u && priority == 0xFFFFu) {
        {
            GT_FRAME(0x10u);
            const u32 first = g_second_event_callback_2;
            if (first != 0u) gt_core_object_release_weak(game, first);
            const u32 second = g_first_event_callback_2;
            if (second != 0u) gt_core_object_release_weak(game, second);
        }
        return LightMutex_delete_mutex(game, &g_organizer_callback_mutex);
    }
    return 0xFFFFu;
}

// With two or more arguments (a2 = count, a3 = the argument array): converts the first two and hands them to 0x08829598 and
// 0x08829604, then calls 0x0885E758 on the handle of context a1 with the function at 0x08831648.
GT_FUNCTION(0x08829CC4u, MOrganizer_setEventCallback, Void, (Game &game, u32, u32 context, s32 count, Ptr<Object_08829CC4_3> arguments)) {
    if (count < 2) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    mRenderContext_holder_from(game, &first, pointer_cast<Object_089AB2C4_1>(arguments));
    set_first_event_callback_2(game, first);
    mWidget_holder_from(game, address_of(second), address_of(arguments->widget));
    set_second_event_callback_2(game, second);
    const u32 handle = current_handle_008(game.rt, game.ctx, frame.at(0u), context);
    func_0885E758(game, handle, 0x08831648u, 0u);
    gt_core_holder_destroy(game, &second);
    gt_core_holder_destroy(game, &first);
}

// With a count (a2) of at least 2: passes to 0x0885E68C the handle of context a1 and three values asked of the two objects in
// the array a3 (virtual +0x3C of the first, +0xDC with 0 and +0xD8 of the second).
GT_FUNCTION(0x0882A84Cu, MOrganizer_applyReplayBufferToCarAsGhost, Void, (Game &game, u32, u32 context, s32 count, u32 array)) {
    if (count < 2) return;
    GT_FRAME(0x30u);
    const Ptr<Object_0885E430> handle = current_handle_008(game.rt, game.ctx, frame.at(0u), context);
    u32 object = checked_object_008(game.rt, game.ctx, array, text_08C9A2B4);
    const u32 first = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = checked_object_008(game.rt, game.ctx, array + 4u, text_08C9A2B4);
    const u32 second = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = checked_object_008(game.rt, game.ctx, array + 4u, text_08C9A2B4);
    const u32 third = call_virtual(game, object, 0xD8u, {object}).v0;
    load_replay_from_buffer(game, handle, first, second, third);
}

// With a count (a2) of at least 3: passes to 0x08860FF8 the handle of context a1, the values (virtual +0x3C) of the first two
// objects in the array a3 and what 0x0884D3D8 gives for its third entry.
GT_FUNCTION(0x0882AB54u, MOrganizer_copyDriverParameter, Void, (Game &game, u32, u32 context, s32 count, u32 array)) {
    if (count < 3) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08860FF8> handle = current_handle_008(game.rt, game.ctx, frame.at(4u), context);
    mCarDriverParameter_holder_from(game, &local_0, array + 8u);
    const u32 converted = checked_object_008(game.rt, game.ctx, address_of(local_0), text_08C9A32C);
    const Ptr<Object_0885C1D0_3> third = func_0884D3D8(game, converted);
    gt_core_holder_destroy(game, &local_0);
    u32 object = checked_object_008(game.rt, game.ctx, array, text_08C9A2B4);
    const u32 first = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = checked_object_008(game.rt, game.ctx, array + 4u, text_08C9A2B4);
    const u32 second = call_virtual(game, object, 0x3Cu, {object}).v0;
    set_entry_driver_parameter_2(game, handle, first, second, third);
}

// With a count (a2) of at least 3: passes to 0x0885F6EC the handle of context a1 and the values of the three objects in the
// array a3 (virtual +0x3C of the first, +0x30 of the others).
GT_FUNCTION(0x0882AC68u, MOrganizer_setPitMode, Void, (Game &game, u32, u32 context, s32 count, u32 array)) {
    if (count < 3) return;
    GT_FRAME(0x30u);
    const Ptr<Object_0885F66C> handle = current_handle_008(game.rt, game.ctx, frame.at(0u), context);
    u32 object = checked_object_008(game.rt, game.ctx, array, text_08C9A2B4);
    const u32 first = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = checked_object_008(game.rt, game.ctx, array + 4u, text_08C9A2B4);
    const u32 second = call_virtual(game, object, 0x30u, {object}).v0;
    object = checked_object_008(game.rt, game.ctx, array + 8u, text_08C9A2B4);
    const u32 third = call_virtual(game, object, 0x30u, {object}).v0;
    notify_slot_selected_object(game, handle, first, second, third);
}

// With a count (a2) of at least 3: passes to 0x0885E6F8 the handle of context a1 and the values (virtual +0x30) of the three
// objects in the array a3.
GT_FUNCTION(0x0882B13Cu, MOrganizer_initializeCameraMode, Void, (Game &game, u32, u32 context, s32 count, u32 array)) {
    if (count < 3) return;
    GT_FRAME(0x30u);
    const Ptr<Object_0885E6F8> handle = current_handle_008(game.rt, game.ctx, frame.at(0u), context);
    u32 object = checked_object_008(game.rt, game.ctx, array, text_08C9A2B4);
    const u32 first = call_virtual(game, object, 0x30u, {object}).v0;
    object = checked_object_008(game.rt, game.ctx, array + 4u, text_08C9A2B4);
    const u32 second = call_virtual(game, object, 0x30u, {object}).v0;
    object = checked_object_008(game.rt, game.ctx, array + 8u, text_08C9A2B4);
    const u32 third = call_virtual(game, object, 0x30u, {object}).v0;
    func_0885E6F8(game, handle, first, second, third);
}

} // namespace gt::game

