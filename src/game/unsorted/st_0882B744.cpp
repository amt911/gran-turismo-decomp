// Structured rewrites of functions from 0882B744 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0882B744 {

using namespace gt::game::structured;

namespace {

// The object, or the (empty) release-build null check for `class_name` first.
static u32 checked_object_009(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}
// Fills the smart pointer at `holder` from the context and returns what 0x088294D0 makes of its object.
static u32 context_value_009(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 context) {
    call(rt, ctx, 0x088297A8u, {holder, context});
    return call(rt, ctx, 0x088294D0u, {checked_object_009(rt, ctx, word(rt, holder), 0x08C9A2F8u)});
}
// Fills the smart pointer at `holder` from `source` and returns what 0x08854678 makes of its object.
static u32 source_value_009(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 source) {
    call(rt, ctx, 0x088547C4u, {holder, source});
    return call(rt, ctx, 0x08854678u, {checked_object_009(rt, ctx, word(rt, holder), 0x08C9A340u)});
}
// The virtual `slot` of the object that `pointer` holds.
static u32 ask_object_009(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 slot) {
    const u32 object = checked_object_009(rt, ctx, word(rt, pointer), 0x08C9A2B4u);
    return call_virtual(rt, ctx, object, slot, {object});
}
} // namespace

// Script native (out, context, argc, args): formats the 64-bit value of args[0] through the context's object
// (0x0885E41C) into a new string object in out.
void func_0882FBDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (argc <= 0) return;
    const u32 holder = frame.at(4u);
    const u32 owner = context_value_009(rt, ctx, holder, context);
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 low = ask_object_009(rt, ctx, args, 0x50u);
    const u32 high = given_high(ctx);
    const u32 formatted = call(rt, ctx, 0x0885E41Cu, {owner, 0u, low, high});
    const u32 text = frame.at(8u);
    call(rt, ctx, 0x08829490u, {text});
    const u32 builder = checked_object_009(rt, ctx, word(rt, text), 0x08C9B1D4u);
    const u32 result = frame.at(0u);
    call(rt, ctx, 0x08A52AB8u, {result, builder, formatted, 0xFFFFFFFFu, 0u, 0u});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {text});
}

} // namespace st_0882B744
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0882B744;

// The shared body of 0x0882FF98 and 0x08830100, which differ only in the `lookup` that finds the C string.
static void assign_looked_up_string_009(Game &game, u32 a0, u32 a1, s32 argc, u32 a3, u32 lookup) {
    const u32 out = a0, context = a1, args = a3;
    Frame frame(game, 0x40u);
    if (argc <= 0) return;
    const u32 key = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    const u32 holder = frame.at(0x10u);
    const u32 owner = context_value_009(game.rt, game.ctx, holder, context);
    const u32 characters = call_address(game, lookup, {owner, key}).v0;
    gt_core_holder_destroy(game, holder);
    if (characters == 0u) {
        const u32 empty = frame.at(4u);
        func_08A76AAC(game, empty, 0x08CF6ED8u);
        if (out != empty) gt_core_holder_reset(game, out, word(game, empty));
        gt_core_holder_destroy(game, empty);
        return;
    }
    const u32 text = frame.at(8u);
    const u32 object = frame.at(0xCu);
    func_08B85EB8(game, text, characters, frame.at(1u));
    func_08A6D2D4(game, object, text);
    if (out != object) gt_core_holder_reset(game, out, word(game, object));
    gt_core_holder_destroy(game, object);
    // Release the temporary string unless it is the shared empty one.
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, header);
    }
}

// Script native (out, context, argc, args): with two arguments or more, calls 0x0885EC80 on the context's object
// with the values of args[0] and args[1].
GT_FUNCTION(0x0882B744u, MOrganizer_setChangeableCarParameterAtBeginningOfSession, Void, (Game &game, u32, u32 a1, s32 argc, u32 a3)) {
    const u32 context = a1, args = a3;
    Frame frame(game, 0x30u);
    if (argc < 2) return;
    const u32 holder = frame.at(4u);
    const u32 target = context_value_009(game.rt, game.ctx, holder, context);
    gt_core_holder_destroy(game, holder);
    const u32 first = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    const u32 second_holder = frame.at(0u);
    const u32 second = source_value_009(game.rt, game.ctx, second_holder, args + 4u);
    gt_core_holder_destroy(game, second_holder);
    func_0885EC80(game, target, first, second);
}

// Script native (out, context, argc, args): as 0x0882B744, but the pair of values goes to 0x0885EC8C.
GT_FUNCTION(0x0882B834u, MOrganizer_setChangeableCarParameterAtPitWork, Void, (Game &game, u32, u32 a1, s32 argc, u32 a3)) {
    const u32 context = a1, args = a3;
    Frame frame(game, 0x30u);
    if (argc < 2) return;
    const u32 holder = frame.at(4u);
    const u32 target = context_value_009(game.rt, game.ctx, holder, context);
    gt_core_holder_destroy(game, holder);
    const u32 first = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    const u32 second_holder = frame.at(0u);
    const u32 second = source_value_009(game.rt, game.ctx, second_holder, args + 4u);
    gt_core_holder_destroy(game, second_holder);
    func_0885EC8C(game, target, first, second);
}

// Script native (out, context, argc, args): copies bit 0 of args[0]'s value into bit 1 of the flags at +0x638 of the context's object.
GT_FUNCTION(0x0882BD10u, MOrganizer_setSceneQualityInRaceNoCrowd, Void, (Game &game, u32, u32 a1, s32 argc, u32 a3)) {
    const u32 context = a1, args = a3;
    Frame frame(game, 0x20u);
    if (argc <= 0) return;
    const u32 holder = frame.at(0u);
    const u32 owner = func_0885EDF8(game, context_value_009(game.rt, game.ctx, holder, context));
    gt_core_holder_destroy(game, holder);
    const u32 value = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    put(game, owner + 0x638u, with_bit_field(word(game, owner + 0x638u), value, 1u, 1u));
}

// Script native (out, context, argc, args): out = integer object of 0x0885E65C(context's object, value of args[0]).
GT_FUNCTION(0x0882DF7Cu, MOrganizer_getRemainMSecToStart, Void, (Game &game, u32 a0, u32 a1, s32 argc, u32 a3)) {
    const u32 out = a0, context = a1, args = a3;
    Frame frame(game, 0x30u);
    if (argc <= 0) return;
    const u32 holder = frame.at(4u);
    const u32 owner = context_value_009(game.rt, game.ctx, holder, context);
    gt_core_holder_destroy(game, holder);
    const u32 value = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    const u32 answer = func_0885E65C(game, owner, value);
    const u32 result = frame.at(0u);
    adhoc_new_integer_object(game, result, answer);
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
    gt_core_holder_destroy(game, result);
}

// Script native (out, context, argc, args): out = bool object of 0x08860FD8(context's object, value of args[0], value of args[1] or 0).
GT_FUNCTION(0x0882E134u, MOrganizer_entryRace, Void, (Game &game, u32 a0, u32 a1, s32 argc, u32 a3)) {
    const u32 out = a0, context = a1, args = a3;
    Frame frame(game, 0x30u);
    if (argc <= 0) return;
    const u32 holder = frame.at(8u);
    const u32 owner = context_value_009(game.rt, game.ctx, holder, context);
    gt_core_holder_destroy(game, holder);
    u32 second = 0u;
    if (argc >= 2) {
        const u32 second_holder = frame.at(4u);
        second = source_value_009(game.rt, game.ctx, second_holder, args + 4u);
        gt_core_holder_destroy(game, second_holder);
    }
    const u32 first = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    const u32 answer = func_08860FD8(game, owner, first, second);
    const u32 result = frame.at(0u);
    adhoc_new_bool_object(game, result, answer);
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
    gt_core_holder_destroy(game, result);
}

// Script property (out, context, argc, args) of the context's object: with an argument sets the member from it, otherwise returns it in out.
GT_FUNCTION(0x0882EC60u, MOrganizer_race_display_window_num, Void, (Game &game, u32 a0, u32 a1, s32 argc, u32 a3)) {
    const u32 out = a0, context = a1, args = a3;
    Frame frame(game, 0x20u);
    if (argc > 0) {
        const u32 holder = frame.at(8u);
        const u32 owner = context_value_009(game.rt, game.ctx, holder, context);
        gt_core_holder_destroy(game, holder);
        const u32 member = func_0885EE58(game, owner);
        const u32 value = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
        func_0889367C(game, member, value);
        return;
    }
    const u32 holder = frame.at(4u);
    const u32 owner = context_value_009(game.rt, game.ctx, holder, context);
    gt_core_holder_destroy(game, holder);
    const u32 member = func_0885EE4C(game, owner);
    const u32 value = func_08893674(game, member);
    const u32 result = frame.at(0u);
    adhoc_new_integer_object(game, result, value);
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
    gt_core_holder_destroy(game, result);
}

// Script getter (out, context): out = array of three float objects made from the three floats of the context's object.
GT_FUNCTION(0x0882EE14u, MOrganizer_getCameraSubjectPosition, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 out = a0, context = a1;
    Frame frame(game, 0x40u);
    const u32 holder = frame.at(4u);
    const u32 owner = context_value_009(game.rt, game.ctx, holder, context);
    gt_core_holder_destroy(game, holder);
    const u32 source = func_0885E710(game, owner);
    const u32 values = frame.at(0xCu);
    func_08917F78(game, values, source, 0u);
    const u32 array = frame.at(8u);
    func_08A98C1C(game, array, 3u);
    const u32 item = frame.at(0u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 body = word(game, array);
        const u32 element = word(game, body + 0x14u) + i * 4u;
        adhoc_new_float_object(game, item, float_at(game, values + i * 4u));
        if (element != item) gt_core_holder_reset(game, element, word(game, item));
        gt_core_holder_destroy(game, item);
    }
    const u32 body = word(game, array);
    if (out != array) gt_core_holder_reset(game, out, body);
    return gt_core_holder_destroy(game, array);
}

// Script native (out, context, argc, args): out = the string that 0x0885E524 finds for args[0] in the context's object, or an empty one.
GT_FUNCTION(0x0882FF98u, MOrganizer_getEntryName, Void, (Game &game, u32 a0, u32 a1, s32 argc, u32 a3)) {
    assign_looked_up_string_009(game, a0, a1, argc, a3, 0x0885E524u);
}

// Script native (out, context, argc, args): out = the string that 0x0885E54C finds for args[0] in the context's object, or an empty one.
GT_FUNCTION(0x08830100u, MOrganizer_getEntryCountry, Void, (Game &game, u32 a0, u32 a1, s32 argc, u32 a3)) {
    assign_looked_up_string_009(game, a0, a1, argc, a3, 0x0885E54Cu);
}

// Script native (out, context, argc, args): out = integer object of 0x088D6D58(context's object, value of args[0]).
GT_FUNCTION(0x08830268u, MOrganizer_checkAcceptRaceRequest, Void, (Game &game, u32 a0, u32 a1, s32 argc, u32 a3)) {
    const u32 out = a0, context = a1, args = a3;
    Frame frame(game, 0x30u);
    if (argc <= 0) return;
    const u32 key = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    const u32 holder = frame.at(4u);
    const u32 owner = func_0885EDF8(game, context_value_009(game.rt, game.ctx, holder, context));
    gt_core_holder_destroy(game, holder);
    const u32 answer = func_088D6D58(game, owner, key);
    const u32 result = frame.at(0u);
    adhoc_new_integer_object(game, result, answer);
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
    gt_core_holder_destroy(game, result);
}

} // namespace gt::game

GT_DECOMP(0x0882FBDCu, gt::game::st_0882B744::func_0882FBDC, gt::ReturnKind::Word);
