// Functions that share the helpers of this file.
#include "gt/types/0882.hpp"
#include "gt/types/08BF.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Script native (out, context, argc, args): formats the 64-bit value of args[0] through the context's object
// (0x0885E41C) into a new string object in out.
GT_FUNCTION(0x0882FBDCu, MOrganizer_getPersonalStatus, Void, (Game &game, u32 out, u32 context, u32 argc, Ptr<Object_0882FBDC_3> args)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(argc) <= 0) return;
    const u32 holder = frame.at(4u);
    func_088297A8(game, holder, context);
    const Ptr<Object_0881B068> context_object = word(game, holder);
    if (context_object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885E41C> owner = func_088294D0(game, context_object);
    gt_core_holder_destroy(game, holder);
    const u32 argument_object = args->f0;
    if (argument_object == 0u) gt_core_null_object_check(game);
    const GuestResult number = call_virtual(game, argument_object, 0x50u, {argument_object});
    const Ptr<u8> formatted = func_0885E41C(game, owner, 0u, number.v0, number.v1);
    const u32 text = frame.at(8u);
    func_08829490(game, text);
    const u32 builder = word(game, text);
    if (builder == 0u) gt_core_null_object_check(game);
    const u32 result = frame.at(0u);
    func_08A52AB8(game, result, builder, formatted, 0xFFFFFFFFu, 0u, 0u);
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
    gt_core_holder_destroy(game, result);
    gt_core_holder_destroy(game, text);
}

// Bound member invoker: calls the first member (+0x14 function, +0x18 tagged this offset) on *index, converts second_value
// (0x08B8C590), then jumps to the second member (+0x24, +0x28) with the first one's result as object and the converted value.
GT_FUNCTION(0x08BFDA8Cu, func_08BFDA8C, Word, (Game &game, Ptr<Object_08BFDA8C> invoker, Ptr<Object_08BFDA8C_1> index_address, u32 second_value)) {
    Frame frame(game, 0x10u);
    const u32 tag = invoker->f18;
    const u32 index = index_address->f0;
    const u32 base = invoker->f14;
    const Ptr<Object_08BFDA8C_at_> at = index + static_cast<u32>(static_cast<s32>(tag) >> 1);
    u32 function = base;
    if ((tag & 1u) != 0u) function = word(game, at->f0 + base);
    high_word_before(game, tag & 1u);
    const u32 result = call_pointer(game, function, {at, index, base, tag}).v0;

    const u32 second_tag = invoker->f28;
    const u32 half = static_cast<u32>(static_cast<s32>(second_tag) >> 1);
    const Ptr<Object_08BFDA8C_object> object = result + half;
    u32 method;
    Ptr<Object_08BFDA8C_left_low> left_low = 0u;
    u32 left_high = half;
    if ((second_tag & 1u) == 0u) {
        method = invoker->f24;
    } else {
        left_high = invoker->f24;
        left_low = object->f0 + left_high;
        method = left_low->f0;
    }
    low_word_before(game, left_low);
    high_word_before(game, left_high);
    const u32 value = func_08B8C590(game, second_value);
    frame.close();
    return call_address(game, method, {object, value}).v0;
}

} // namespace gt::game
