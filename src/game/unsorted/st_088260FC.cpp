// Structured rewrites of functions from 088260FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088260FC {

using namespace gt::game::structured;

namespace {

// The object, or the engine's null check reported with the class name when it is missing (execution goes on either way).
static u32 checked_303(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}
// The value at +0x14 of the record 0x088248E4 puts in the temporary holder for `source`; the holder is destroyed.
static u32 record_value_303(Runtime &rt, AllegrexContext &ctx, u32 temporary, u32 source) {
    call(rt, ctx, 0x088248E4u, {temporary, source});
    const u32 record = checked_303(rt, ctx, word(rt, temporary), 0x08C99B4Cu);
    const u32 value = word(rt, record + 0x14u);
    call(rt, ctx, guest::holder_destroy, {temporary});
    return value;
}
// What 0x088294D0 gives for the object 0x088297A8 puts in the temporary holder for `source`; the holder is destroyed.
static u32 opened_value_303(Runtime &rt, AllegrexContext &ctx, u32 temporary, u32 source) {
    call(rt, ctx, 0x088297A8u, {temporary, source});
    const u32 object = checked_303(rt, ctx, word(rt, temporary), 0x08C9A2F8u);
    const u32 value = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, guest::holder_destroy, {temporary});
    return value;
}
// Moves the object of the temporary holder into `destination` (unless they are the same holder) and destroys the temporary.
static void hand_over_303(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

// With a positive count (argument 2): asks the object held by argument 3 (virtual +0x50) for a 64-bit value, passes it with the
// record value of argument 1 to 0x0885C848 and returns the answer to argument 0 as a new Adhoc bool.
void func_088260FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 inner = record_value_303(rt, ctx, frame.at(4u), argument(ctx, 1));
    const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C99B24u);
    const u32 low = call_virtual(rt, ctx, object, 0x50u, {object});
    const u32 high = given_high(ctx);
    const u32 answer = call(rt, ctx, 0x0885C848u, {inner, 0u, low, high});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), answer});
    hand_over_303(rt, ctx, destination, frame.at(0u));
}

// With a positive count (argument 2): gets the account car parameter named by the object held by argument 3 (virtual +0x3C);
// when there is one, wraps it with 0x08857EE4 and moves it into the holder of argument 0.
void func_08826628(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 inner = record_value_303(rt, ctx, frame.at(4u), argument(ctx, 1));
    const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C99B24u);
    const u32 key = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 parameter = call(rt, ctx, guest::get_account_car_parameter, {inner, key});
    if (parameter == 0u) return;
    call(rt, ctx, 0x08857EE4u, {frame.at(0u), parameter, 0u});
    hand_over_303(rt, ctx, destination, frame.at(0u));
}

// With a positive count (argument 2): gets the account fixed car parameter named by the object held by argument 3 (virtual +0x3C),
// wraps it with 0x08857EE4 and moves it into the holder of argument 0.
void func_08826B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 inner = record_value_303(rt, ctx, frame.at(4u), argument(ctx, 1));
    const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C99B24u);
    const u32 key = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 parameter = call(rt, ctx, guest::get_account_fixed_car_parameter, {inner, key});
    call(rt, ctx, 0x08857EE4u, {frame.at(0u), parameter, 0u});
    hand_over_303(rt, ctx, destination, frame.at(0u));
}

// With a positive count (argument 2): passes to 0x0885EE1C the value opened from argument 1 and what 0x08845798 gives for the
// object 0x088458D0 makes from argument 3.
void func_08829B94(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 found = opened_value_303(rt, ctx, frame.at(4u), argument(ctx, 1));
    call(rt, ctx, 0x088458D0u, {frame.at(0u), key});
    const u32 object = checked_303(rt, ctx, word(rt, frame.at(0u)), 0x08C9A31Cu);
    const u32 part = call(rt, ctx, 0x08845798u, {object});
    call(rt, ctx, 0x0885EE1Cu, {found, part});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// With a positive count (argument 2): passes to 0x0885E83C the value opened from argument 1 and the 64-bit value of the object
// held by argument 3 (virtual +0x50).
void func_0882B31C(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 handle = opened_value_303(rt, ctx, frame.at(0u), argument(ctx, 1));
    const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C9A2B4u);
    const u32 low = call_virtual(rt, ctx, object, 0x50u, {object});
    const u32 high = given_high(ctx);
    call(rt, ctx, 0x0885E83Cu, {handle, 0u, low, high});
}

// With a positive count (argument 2): passes to 0x088DAD9C the target of argument 1 and whether the object held by argument 3
// answers nonzero (virtual +0x3C).
void func_0882B460(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 found = opened_value_303(rt, ctx, frame.at(0u), argument(ctx, 1));
    const u32 target = call(rt, ctx, 0x0885EDF8u, {found});
    const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C9A2B4u);
    const u32 flag = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x088DAD9Cu, {target, flag != 0u ? 1u : 0u});
}

// Fills the record (argument 0) from three keys (arguments 1-3) through a temporary string and value holder, then drops the
// string's reference, freeing it on the last one; the shared empty string is left alone.
void func_0882D4BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 value = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {text, second, frame.at(1u), third});
    call(rt, ctx, 0x0899C764u, {value, record, first, text, third});
    call(rt, ctx, 0x089A9324u, {record, value});
    call(rt, ctx, guest::holder_destroy, {value});
    const u32 data = word(rt, text);
    const u32 block = data - 0xCu;
    const u32 empty_block = 0x08D74FD0u;
    give(ctx, empty_block);
    if (block == empty_block) return;
    const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    if (references <= 0) call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
}

// With a positive count (argument 2): calls 0x088D76EC on the target of argument 1 with the answer of the object held by
// argument 3 (virtual +0x3C), then returns the Adhoc integer 0 to argument 0.
void func_0882DE9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 found = opened_value_303(rt, ctx, frame.at(4u), argument(ctx, 1));
    const u32 target = call(rt, ctx, 0x0885EDF8u, {found});
    const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C9A2B4u);
    const u32 chosen = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x088D76ECu, {target, chosen});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), 0u});
    hand_over_303(rt, ctx, destination, frame.at(0u));
}

// With a positive count (argument 2): sets the byte at +0x5BE of the target of argument 1 to the inverse of the answer of the
// object held by argument 3 (virtual +0x30), then returns the Adhoc integer 0 to argument 0.
void func_0882E548(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 found = opened_value_303(rt, ctx, frame.at(4u), argument(ctx, 1));
    const u32 target = call(rt, ctx, 0x0885EDF8u, {found});
    const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C9A2B4u);
    const u32 inverse = call_virtual(rt, ctx, object, 0x30u, {object}) ^ 1u;
    put8(rt, target + 0x5BEu, inverse);
    give(ctx, inverse);
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), 0u});
    hand_over_303(rt, ctx, destination, frame.at(0u));
}

// Only when the count (argument 2) is not positive: returns to argument 0, as an Adhoc integer, what 0x0885E4B8 gives for the
// value opened from argument 1.
void func_0882ED78(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) return;
    const u32 handle = opened_value_303(rt, ctx, frame.at(4u), argument(ctx, 1));
    const u32 number = call(rt, ctx, 0x0885E4B8u, {handle});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), number});
    hand_over_303(rt, ctx, destination, frame.at(0u));
}

// Returns to argument 0, as an Adhoc bool, what 0x088D7794 gives for the target of argument 1 and an index: the answer of the
// object held by argument 3 (virtual +0x3C) when argument 2 is 1, else -1.
void func_0882F97C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 selector = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(0u);
    const u32 result = frame.at(4u);
    u32 index = 0xFFFFFFFFu;
    give(ctx, 1u);
    if (selector == 1u) {
        const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C9A2B4u);
        index = call_virtual(rt, ctx, object, 0x3Cu, {object});
    }
    call(rt, ctx, 0x088297A8u, {temporary, source});
    const u32 value = checked_303(rt, ctx, word(rt, temporary), 0x08C9A2F8u);
    const u32 found = call(rt, ctx, 0x088294D0u, {value});
    const u32 target = call(rt, ctx, 0x0885EDF8u, {found});
    const u32 answer = call(rt, ctx, 0x088D7794u, {target, index});
    call(rt, ctx, guest::new_bool_object, {result, answer});
    hand_over_303(rt, ctx, destination, result);
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// With a positive count (argument 2): stores at +0x5BA of the target of argument 1 the answer of the object held by argument 3
// (virtual +0x30), then returns the Adhoc integer 0 to argument 0.
void func_0882FA68(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 object = checked_303(rt, ctx, word(rt, holder), 0x08C9A2B4u);
    const u32 flag = call_virtual(rt, ctx, object, 0x30u, {object});
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {temporary, source});
    const u32 value = checked_303(rt, ctx, word(rt, temporary), 0x08C9A2F8u);
    const u32 found = call(rt, ctx, 0x088294D0u, {value});
    const u32 target = call(rt, ctx, 0x0885EDF8u, {found});
    call(rt, ctx, guest::holder_destroy, {temporary});
    put8(rt, target + 0x5BAu, flag);
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), 0u});
    hand_over_303(rt, ctx, destination, frame.at(0u));
}

} // namespace st_088260FC
} // namespace gt::game

GT_DECOMP(0x088260FCu, gt::game::st_088260FC::func_088260FC, gt::ReturnKind::Word);
GT_DECOMP(0x08826628u, gt::game::st_088260FC::func_08826628, gt::ReturnKind::Word);
GT_DECOMP(0x08826B80u, gt::game::st_088260FC::func_08826B80, gt::ReturnKind::Word);
GT_DECOMP(0x08829B94u, gt::game::st_088260FC::func_08829B94, gt::ReturnKind::Word);
GT_DECOMP(0x0882B31Cu, gt::game::st_088260FC::func_0882B31C, gt::ReturnKind::Word);
GT_DECOMP(0x0882B460u, gt::game::st_088260FC::func_0882B460, gt::ReturnKind::Word);
GT_DECOMP(0x0882D4BCu, gt::game::st_088260FC::func_0882D4BC, gt::ReturnKind::Word);
GT_DECOMP(0x0882DE9Cu, gt::game::st_088260FC::func_0882DE9C, gt::ReturnKind::Word);
GT_DECOMP(0x0882E548u, gt::game::st_088260FC::func_0882E548, gt::ReturnKind::Word);
GT_DECOMP(0x0882ED78u, gt::game::st_088260FC::func_0882ED78, gt::ReturnKind::Word);
GT_DECOMP(0x0882F97Cu, gt::game::st_088260FC::func_0882F97C, gt::ReturnKind::Word);
GT_DECOMP(0x0882FA68u, gt::game::st_088260FC::func_0882FA68, gt::ReturnKind::Word);
