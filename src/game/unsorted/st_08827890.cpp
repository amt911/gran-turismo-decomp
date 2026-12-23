// Structured rewrites of functions from 08827890 on, in address order (each was a register-style body before; same address, same behaviour).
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
    const u32 target = word(rt, checked_object_008(rt, ctx, holder, 0x08C99B4Cu) + 0x14u);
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
    const u32 object = checked_object_008(rt, ctx, holder, 0x08C9A2F8u);
    const u32 handle = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {holder});
    return handle;
}

} // namespace

// Only for a positive count (a2): the text the object in the slot at a3 gives (virtual +0x3C) is looked up in the operation of
// context a1; the account car parameter found (or an empty value for index -1) goes into the holder a0.
void func_08827890(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 slot = argument(ctx, 3);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 operation = operation_target_008(rt, ctx, frame.at(8u), context);
    const u32 source = checked_object_008(rt, ctx, slot, 0x08C99B24u);
    const u32 name = call_virtual(rt, ctx, source, 0x3Cu, {source});
    const u32 index = call(rt, ctx, 0x0885C2C0u, {operation, name});
    give(ctx, 0xFFFFFFFFu);
    if (index == 0xFFFFFFFFu) {
        call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
        move_holder_008(rt, ctx, output, frame.at(0u));
        return;
    }
    const u32 found = call(rt, ctx, guest::get_account_car_parameter, {operation, index});
    if (found == 0u) return;
    call(rt, ctx, 0x08857EE4u, {frame.at(4u), found, 0u});
    move_holder_008(rt, ctx, output, frame.at(4u));
}

// Like 0x08827890 with the fixed car parameter, which is used without a null test: only for a positive count (a2), the
// parameter named by the object in the slot at a3 (or an empty value for index -1) goes into the holder a0.
void func_088279A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 slot = argument(ctx, 3);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 operation = operation_target_008(rt, ctx, frame.at(8u), context);
    const u32 source = checked_object_008(rt, ctx, slot, 0x08C99B24u);
    const u32 name = call_virtual(rt, ctx, source, 0x3Cu, {source});
    const u32 index = call(rt, ctx, 0x0885C2C0u, {operation, name});
    give(ctx, 0xFFFFFFFFu);
    if (index == 0xFFFFFFFFu) {
        call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
        move_holder_008(rt, ctx, output, frame.at(0u));
        return;
    }
    const u32 found = call(rt, ctx, guest::get_account_fixed_car_parameter, {operation, index});
    call(rt, ctx, 0x08857EE4u, {frame.at(4u), found, 0u});
    move_holder_008(rt, ctx, output, frame.at(4u));
}

// Handler of attribute personal_id: with a positive count (a2) sets it on the operation of context a1 from the object in the
// slot at a3; otherwise reads the 64-bit id into the holder a0.
void func_08828374(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 operation = operation_target_008(rt, ctx, frame.at(8u), context);
    if (count <= 0) {
        const u64 id = call_wide(rt, ctx, guest::personal_id, {operation});
        call(rt, ctx, guest::new_long_object, {frame.at(0u), 0u, static_cast<u32>(id), static_cast<u32>(id >> 32)});
        move_holder_008(rt, ctx, output, frame.at(0u));
        return;
    }
    call(rt, ctx, 0x08847008u, {frame.at(4u), slot});
    const u32 held = checked_object_008(rt, ctx, frame.at(4u), 0x08C9A1B4u);
    call(rt, ctx, 0x08846E50u, {held});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    const u32 source = checked_object_008(rt, ctx, slot, 0x08C99B24u);
    const u32 low = call_virtual(rt, ctx, source, 0x50u, {source});
    const u32 high = given_high(ctx);
    call(rt, ctx, guest::set_personal_id, {operation, 0u, low, high});
}

// Handler of attribute game_condition of the operation of context a1: a2 == 0 reads it as text into the holder a0, otherwise
// it is set by parsing the value a3.
void func_088285AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 is_set = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (is_set == 0u) {
        const u32 operation = operation_target_008(rt, ctx, frame.at(0xCu), context);
        const u32 condition = call(rt, ctx, guest::game_condition, {operation});
        call(rt, ctx, 0x0884642Cu, {frame.at(8u), condition});
        move_holder_008(rt, ctx, output, frame.at(8u));
        return;
    }
    const u32 operation = operation_target_008(rt, ctx, frame.at(4u), context);
    call(rt, ctx, 0x088458D0u, {frame.at(0u), value});
    const u32 parsed = checked_object_008(rt, ctx, frame.at(0u), 0x08C9A1C4u);
    const u32 condition = call(rt, ctx, 0x08845798u, {parsed});
    call(rt, ctx, guest::set_game_condition, {operation, condition});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Handler of attribute gadget_condition of the operation of context a1: a2 == 0 reads it as text into the holder a0, otherwise
// it is set by parsing the value a3.
void func_088286B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 is_set = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (is_set == 0u) {
        const u32 operation = operation_target_008(rt, ctx, frame.at(0xCu), context);
        const u32 condition = call(rt, ctx, guest::gadget_condition, {operation});
        call(rt, ctx, 0x08845694u, {frame.at(8u), condition});
        move_holder_008(rt, ctx, output, frame.at(8u));
        return;
    }
    const u32 operation = operation_target_008(rt, ctx, frame.at(4u), context);
    call(rt, ctx, 0x088447E8u, {frame.at(0u), value});
    const u32 parsed = checked_object_008(rt, ctx, frame.at(0u), 0x08C9A1D4u);
    const u32 condition = call(rt, ctx, 0x08844634u, {parsed});
    call(rt, ctx, guest::set_gadget_condition, {operation, condition});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Handler of attribute race_build_parameter of the operation of context a1: a positive a2 sets it from the value in the slot
// at a3 (an empty slot clears it), otherwise it is read as text into the holder a0.
void func_088287C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 operation = operation_target_008(rt, ctx, frame.at(8u), context);
    if (count <= 0) {
        const u32 parameter = call(rt, ctx, guest::race_build_parameter, {operation});
        call(rt, ctx, 0x08844530u, {frame.at(0u), parameter});
        move_holder_008(rt, ctx, output, frame.at(0u));
        return;
    }
    const u32 held = word(rt, slot);
    give(ctx, held);
    if (held == 0u) {
        call(rt, ctx, guest::set_race_build_parameter, {operation, 0u});
        return;
    }
    call(rt, ctx, 0x088435A8u, {frame.at(4u), slot});
    const u32 converted = checked_object_008(rt, ctx, frame.at(4u), 0x08C9A1E8u);
    const u32 parameter = call(rt, ctx, 0x08843404u, {converted});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::set_race_build_parameter, {operation, parameter});
}

// Static constructor / destructor of this unit's globals: a0 is 1 to build or 0 to tear down, a1 must be the priority
// 0xFFFF. Any other request returns 0xFFFF.
void func_08829370(Runtime &rt, AllegrexContext &ctx) {
    const u32 build = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    if (build == 1u && priority == 0xFFFFu) {
        {
            GuestFrame frame(ctx, 0x10u);
            call(rt, ctx, 0x08B28DCCu, {0x08CE2B64u});
        }
        put(rt, 0x08CE2B60u, 0u);
        put(rt, 0x08CE2B5Cu, 0u);
        give(ctx, 0x08CE0000u);
        tail_call(ctx, 0x08A92114u, {0x08CE2B40u, 0x08C9A29Cu, 0x20u, 0x088292DCu, 0x0882D3D8u, 0x08829300u});
        return;
    }
    if (build == 0u && priority == 0xFFFFu) {
        {
            GuestFrame frame(ctx, 0x10u);
            give(ctx, 0x08CE0000u);
            const u32 first = word(rt, 0x08CE2B5Cu);
            if (first != 0u) call(rt, ctx, guest::object_release_weak, {first});
            give(ctx, 0x08CE0000u);
            const u32 second = word(rt, 0x08CE2B60u);
            if (second != 0u) call(rt, ctx, guest::object_release_weak, {second});
        }
        tail_call(ctx, 0x08B28DC4u, {0x08CE2B64u});
        return;
    }
    give(ctx, 0xFFFFu);
}

// With two or more arguments (a2 = count, a3 = the argument array): converts the first two and hands them to 0x08829598 and
// 0x08829604, then calls 0x0885E758 on the handle of context a1 with the function at 0x08831648.
void func_08829CC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    if (count < 2) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x089AB370u, {first, arguments});
    call(rt, ctx, 0x08829598u, {word(rt, first)});
    call(rt, ctx, 0x08969244u, {second, arguments + 4u});
    call(rt, ctx, 0x08829604u, {word(rt, second)});
    const u32 handle = current_handle_008(rt, ctx, frame.at(0u), context);
    call(rt, ctx, 0x0885E758u, {handle, 0x08831648u, 0u});
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, guest::holder_destroy, {first});
}

// With a count (a2) of at least 2: passes to 0x0885E68C the handle of context a1 and three values asked of the two objects in
// the array a3 (virtual +0x3C of the first, +0xDC with 0 and +0xD8 of the second).
void func_0882A84C(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 array = argument(ctx, 3);
    if (count < 2) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 handle = current_handle_008(rt, ctx, frame.at(0u), context);
    u32 object = checked_object_008(rt, ctx, array, 0x08C9A2B4u);
    const u32 first = call_virtual(rt, ctx, object, 0x3Cu, {object});
    object = checked_object_008(rt, ctx, array + 4u, 0x08C9A2B4u);
    const u32 second = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    object = checked_object_008(rt, ctx, array + 4u, 0x08C9A2B4u);
    const u32 third = call_virtual(rt, ctx, object, 0xD8u, {object});
    call(rt, ctx, 0x0885E68Cu, {handle, first, second, third});
}

// With a count (a2) of at least 3: passes to 0x08860FF8 the handle of context a1, the values (virtual +0x3C) of the first two
// objects in the array a3 and what 0x0884D3D8 gives for its third entry.
void func_0882AB54(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 array = argument(ctx, 3);
    if (count < 3) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 handle = current_handle_008(rt, ctx, frame.at(4u), context);
    call(rt, ctx, 0x0884D660u, {frame.at(0u), array + 8u});
    const u32 converted = checked_object_008(rt, ctx, frame.at(0u), 0x08C9A32Cu);
    const u32 third = call(rt, ctx, 0x0884D3D8u, {converted});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    u32 object = checked_object_008(rt, ctx, array, 0x08C9A2B4u);
    const u32 first = call_virtual(rt, ctx, object, 0x3Cu, {object});
    object = checked_object_008(rt, ctx, array + 4u, 0x08C9A2B4u);
    const u32 second = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08860FF8u, {handle, first, second, third});
}

// With a count (a2) of at least 3: passes to 0x0885F6EC the handle of context a1 and the values of the three objects in the
// array a3 (virtual +0x3C of the first, +0x30 of the others).
void func_0882AC68(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 array = argument(ctx, 3);
    if (count < 3) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 handle = current_handle_008(rt, ctx, frame.at(0u), context);
    u32 object = checked_object_008(rt, ctx, array, 0x08C9A2B4u);
    const u32 first = call_virtual(rt, ctx, object, 0x3Cu, {object});
    object = checked_object_008(rt, ctx, array + 4u, 0x08C9A2B4u);
    const u32 second = call_virtual(rt, ctx, object, 0x30u, {object});
    object = checked_object_008(rt, ctx, array + 8u, 0x08C9A2B4u);
    const u32 third = call_virtual(rt, ctx, object, 0x30u, {object});
    call(rt, ctx, 0x0885F6ECu, {handle, first, second, third});
}

// With a count (a2) of at least 3: passes to 0x0885E6F8 the handle of context a1 and the values (virtual +0x30) of the three
// objects in the array a3.
void func_0882B13C(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 array = argument(ctx, 3);
    if (count < 3) return;
    GuestFrame frame(ctx, 0x30u);
    const u32 handle = current_handle_008(rt, ctx, frame.at(0u), context);
    u32 object = checked_object_008(rt, ctx, array, 0x08C9A2B4u);
    const u32 first = call_virtual(rt, ctx, object, 0x30u, {object});
    object = checked_object_008(rt, ctx, array + 4u, 0x08C9A2B4u);
    const u32 second = call_virtual(rt, ctx, object, 0x30u, {object});
    object = checked_object_008(rt, ctx, array + 8u, 0x08C9A2B4u);
    const u32 third = call_virtual(rt, ctx, object, 0x30u, {object});
    call(rt, ctx, 0x0885E6F8u, {handle, first, second, third});
}

} // namespace st_08827890
} // namespace gt::game

GT_DECOMP(0x08827890u, gt::game::st_08827890::func_08827890, gt::ReturnKind::Word);
GT_DECOMP(0x088279A4u, gt::game::st_08827890::func_088279A4, gt::ReturnKind::Word);
GT_DECOMP(0x08828374u, gt::game::st_08827890::func_08828374, gt::ReturnKind::Word);
GT_DECOMP(0x088285ACu, gt::game::st_08827890::func_088285AC, gt::ReturnKind::Word);
GT_DECOMP(0x088286B8u, gt::game::st_08827890::func_088286B8, gt::ReturnKind::Word);
GT_DECOMP(0x088287C4u, gt::game::st_08827890::func_088287C4, gt::ReturnKind::Word);
GT_DECOMP(0x08829370u, gt::game::st_08827890::func_08829370, gt::ReturnKind::Word);
GT_DECOMP(0x08829CC4u, gt::game::st_08827890::func_08829CC4, gt::ReturnKind::Word);
GT_DECOMP(0x0882A84Cu, gt::game::st_08827890::func_0882A84C, gt::ReturnKind::Word);
GT_DECOMP(0x0882AB54u, gt::game::st_08827890::func_0882AB54, gt::ReturnKind::Word);
GT_DECOMP(0x0882AC68u, gt::game::st_08827890::func_0882AC68, gt::ReturnKind::Word);
GT_DECOMP(0x0882B13Cu, gt::game::st_08827890::func_0882B13C, gt::ReturnKind::Word);
