// Structured rewrites of functions from 08824DA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08824DA0 {

using namespace gt::game::structured;

namespace {

// Fills the holder at `slot` through 0x088248E4 (which also gets the caller's second argument), reads the word at +0x14 of the
// held object and releases the holder.
static u32 take_context_field_007(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    call(rt, ctx, 0x088248E4u, {slot, argument(ctx, 1)});
    const u32 held = word(rt, slot);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B4Cu});
    const u32 field = word(rt, held + 0x14u);
    call(rt, ctx, guest::holder_destroy, {slot});
    return field;
}

// The answer of the virtual function +0x3C of the object the holder at `holder` points to.
static u32 holder_value_007(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

// Assigns the temporary holder to `destination` (unless they are the same one) and releases the temporary.
static void move_holder_007(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

// When the third argument is positive, sets the replay mode from the value (virtual +0x30) of the object held at a3.
void func_08824DA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(argument(ctx, 2)) <= 0) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(0u));
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    const u32 mode = call_virtual(rt, ctx, object, 0x30u, {object});
    call(rt, ctx, guest::set_replay_mode, {operator_object, mode});
}

// With at least 3 arguments (a2) in the array at a3, calls 0x0885CCDC with their values and stores its answer in the holder at a0
// as a new bool object.
void func_08825960(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(argument(ctx, 2)) < 3) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(8u));
    const u32 first = holder_value_007(rt, ctx, arguments);

    call(rt, ctx, 0x088418B4u, {frame.at(4u), arguments + 4u});
    const u32 handle = word(rt, frame.at(4u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A174u});
    const u32 handle_value = call(rt, ctx, 0x0884177Cu, {handle});

    const u32 object = word(rt, arguments + 8u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    const u32 second = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});

    const u32 reloaded = word(rt, arguments + 8u);
    if (reloaded == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    const u32 third = call_virtual(rt, ctx, reloaded, 0xD8u, {reloaded});

    const u32 answer = call(rt, ctx, 0x0885CCDCu, {operator_object, first, handle_value, second, third});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), answer});
    move_holder_007(rt, ctx, result, frame.at(0u));
}

// With at least 2 arguments (a2) in the array at a3, passes their values to 0x0885C978 and stores a new integer object 0 in the
// holder at a0.
void func_0882650C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(argument(ctx, 2)) < 2) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(8u));
    const u32 first = holder_value_007(rt, ctx, arguments);

    call(rt, ctx, 0x088547C4u, {frame.at(4u), arguments + 4u});
    const u32 handle = word(rt, frame.at(4u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A184u});
    const u32 second = call(rt, ctx, 0x08854678u, {handle});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});

    call(rt, ctx, 0x0885C978u, {operator_object, first, second});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), 0u});
    move_holder_007(rt, ctx, result, frame.at(0u));
}

// With at least 2 arguments (a2) in the array at a3: finds the target slot of the first and, if there is one, passes it with the
// second argument's value to 0x0885C978. The holder at a0 gets a bool object: whether a slot was found.
void func_08826A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(argument(ctx, 2)) < 2) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(8u));
    const u32 target = holder_value_007(rt, ctx, arguments);
    const s32 slot = signed_of(call(rt, ctx, guest::get_target_slot, {operator_object, target}));
    if (slot >= 0) {
        call(rt, ctx, 0x088547C4u, {frame.at(4u), arguments + 4u});
        const u32 handle = word(rt, frame.at(4u));
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A184u});
        const u32 value = call(rt, ctx, 0x08854678u, {handle});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        call(rt, ctx, 0x0885C978u, {operator_object, static_cast<u32>(slot), value});
    }
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), slot >= 0 ? 1u : 0u});
    move_holder_007(rt, ctx, result, frame.at(0u));
}

// Builds an array object with up to 4 entries, one per account fixed car parameter of the operator, and stores it in the holder
// at a0.
void func_08826C50(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(4u));
    const u32 count = call(rt, ctx, 0x0885C2B4u, {operator_object});
    call(rt, ctx, 0x08A98C1Cu, {frame.at(8u), count});
    for (s32 index = 0; index < signed_of(count) && index < 4; ++index) {
        const u32 parameter = call(rt, ctx, guest::get_account_fixed_car_parameter, {operator_object, static_cast<u32>(index)});
        call(rt, ctx, 0x08A98C1Cu, {frame.at(0xCu), 2u});
        const u32 array = word(rt, frame.at(8u));
        const u32 destination = word(rt, array + 0x14u) + static_cast<u32>(index) * 4u;
        give(ctx, array);
        call(rt, ctx, 0x08857EE4u, {frame.at(0u), parameter, 0u});
        move_holder_007(rt, ctx, destination, frame.at(0u));
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
    }
    move_holder_007(rt, ctx, result, frame.at(8u));
}

// With at least 3 arguments (a2) in the array at a3, passes their values to 0x0885C1D0 and stores a new integer object 0 in the
// holder at a0.
void func_08826E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(argument(ctx, 2)) < 3) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(8u));
    const u32 first = holder_value_007(rt, ctx, arguments);
    const u32 second = holder_value_007(rt, ctx, arguments + 4u);

    call(rt, ctx, 0x0884D660u, {frame.at(4u), arguments + 8u});
    const u32 handle = word(rt, frame.at(4u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A194u});
    const u32 third = call(rt, ctx, 0x0884D3D8u, {handle});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});

    call(rt, ctx, 0x0885C1D0u, {operator_object, first, second, third});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), 0u});
    move_holder_007(rt, ctx, result, frame.at(0u));
}

// With at least 2 arguments (a2) in the array at a3: stores in the holder at a0 the account driver parameter they select, or
// what 0x08A76AA0 makes when there is none.
void func_08826FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(argument(ctx, 2)) < 2) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(8u));
    const u32 first = holder_value_007(rt, ctx, arguments);
    const u32 second = holder_value_007(rt, ctx, arguments + 4u);
    const u32 parameter = call(rt, ctx, guest::get_account_driver_parameter, {operator_object, first, second});
    if (parameter != 0u) {
        call(rt, ctx, 0x0884F674u, {frame.at(4u), parameter});
        move_holder_007(rt, ctx, result, frame.at(4u));
    } else {
        call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
        move_holder_007(rt, ctx, result, frame.at(0u));
    }
}

// With at least 3 arguments (a2) in the array at a3, passes their values to 0x0885C250 and stores its answer in the holder at a0
// as a new bool object.
void func_0882736C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(argument(ctx, 2)) < 3) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(8u));
    const u32 first = holder_value_007(rt, ctx, arguments);
    const u32 second = holder_value_007(rt, ctx, arguments + 4u);

    call(rt, ctx, 0x0884D660u, {frame.at(4u), arguments + 8u});
    const u32 handle = word(rt, frame.at(4u));
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A194u});
    const u32 third = call(rt, ctx, 0x0884D3D8u, {handle});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});

    const u32 answer = call(rt, ctx, 0x0885C250u, {operator_object, first, second, third});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), answer});
    move_holder_007(rt, ctx, result, frame.at(0u));
}

// With at least 2 arguments (a2) in the array at a3, checks whether their values name a valid driver and stores the answer in
// the holder at a0 as a new bool object.
void func_08827658(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(argument(ctx, 2)) < 2) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(4u));
    const u32 first = holder_value_007(rt, ctx, arguments);
    const u32 second = holder_value_007(rt, ctx, arguments + 4u);
    const u32 valid = call(rt, ctx, guest::check_valid_driver, {operator_object, first, second});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), valid});
    move_holder_007(rt, ctx, result, frame.at(0u));
}

// With at least 2 arguments (a2) in the array at a3: looks up the first with 0x0885C2C0 and, unless that gives -1, passes the
// index with the second argument's value to 0x0885C978. The holder at a0 gets a bool object: whether it was found.
void func_08827758(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(argument(ctx, 2)) < 2) return;
    const u32 operator_object = take_context_field_007(rt, ctx, frame.at(8u));
    const u32 key = holder_value_007(rt, ctx, arguments);
    const u32 index = call(rt, ctx, 0x0885C2C0u, {operator_object, key});
    give(ctx, 0xFFFFFFFFu);  // the "not found" constant is still in v0 at the next call
    if (index != 0xFFFFFFFFu) {
        call(rt, ctx, 0x088547C4u, {frame.at(4u), arguments + 4u});
        const u32 handle = word(rt, frame.at(4u));
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A184u});
        const u32 value = call(rt, ctx, 0x08854678u, {handle});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        call(rt, ctx, 0x0885C978u, {operator_object, index, value});
    }
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), index + 1u != 0u ? 1u : 0u});
    move_holder_007(rt, ctx, result, frame.at(0u));
}

} // namespace st_08824DA0
} // namespace gt::game

GT_DECOMP(0x08824DA0u, gt::game::st_08824DA0::func_08824DA0, gt::ReturnKind::Word);
GT_DECOMP(0x08825960u, gt::game::st_08824DA0::func_08825960, gt::ReturnKind::Word);
GT_DECOMP(0x0882650Cu, gt::game::st_08824DA0::func_0882650C, gt::ReturnKind::Word);
GT_DECOMP(0x08826A4Cu, gt::game::st_08824DA0::func_08826A4C, gt::ReturnKind::Word);
GT_DECOMP(0x08826C50u, gt::game::st_08824DA0::func_08826C50, gt::ReturnKind::Word);
GT_DECOMP(0x08826E68u, gt::game::st_08824DA0::func_08826E68, gt::ReturnKind::Word);
GT_DECOMP(0x08826FB8u, gt::game::st_08824DA0::func_08826FB8, gt::ReturnKind::Word);
GT_DECOMP(0x0882736Cu, gt::game::st_08824DA0::func_0882736C, gt::ReturnKind::Word);
GT_DECOMP(0x08827658u, gt::game::st_08824DA0::func_08827658, gt::ReturnKind::Word);
GT_DECOMP(0x08827758u, gt::game::st_08824DA0::func_08827758, gt::ReturnKind::Word);
