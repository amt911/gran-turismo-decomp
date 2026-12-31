// Structured rewrites of functions from 0882B744 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0882.hpp"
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
    return call(rt, ctx, 0x088294D0u, {checked_object_009(rt, ctx, word(rt, holder), text_08C9A2F8)});
}
// Fills the smart pointer at `holder` from `source` and returns what 0x08854678 makes of its object.
static u32 source_value_009(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 source) {
    call(rt, ctx, 0x088547C4u, {holder, source});
    return call(rt, ctx, 0x08854678u, {checked_object_009(rt, ctx, word(rt, holder), text_08C9A340)});
}
// The virtual `slot` of the object that `pointer` holds.
static u32 ask_object_009(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 slot) {
    const u32 object = checked_object_009(rt, ctx, word(rt, pointer), text_08C9A2B4);
    return call_virtual(rt, ctx, object, slot, {object});
}
} // namespace

} // namespace st_0882B744
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0882B744;

// The shared body of 0x0882FF98 and 0x08830100, which differ only in the `lookup` that finds the C string.
static void assign_looked_up_string_009(Game &game, u32 value, u32 script_context, s32 argc, u32 script_args, u32 lookup) {
    const u32 out = value;
    const u32 context = script_context;
    const u32 args = script_args;
    GT_FRAME(0x40u);
    if (argc <= 0) return;
    const u32 key = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    GT_LOCAL(u32, holder, 0x10u);
    const u32 owner = context_value_009(game.rt, game.ctx, address_of(holder), context);
    const u32 characters = call_address(game, lookup, {owner, key}).v0;
    gt_core_holder_destroy(game, &holder);
    if (characters == 0u) {
        GT_LOCAL(u32, empty, 4u);
        Holder_copy_2(game, address_of(empty), &g_empty_holder);
        if (out != address_of(empty)) gt_core_holder_reset(game, out, empty);
        gt_core_holder_destroy(game, &empty);
        return;
    }
    GT_LOCAL(u32, text, 8u);
    GT_LOCAL(u32, object, 0xCu);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), characters, frame.at(1u));
    StringObject_make(game, &object, &text);
    if (out != address_of(object)) gt_core_holder_reset(game, out, object);
    gt_core_holder_destroy(game, &object);
    // Release the temporary string unless it is the shared empty one.
    const u32 data = text;
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
}

// Script native (out, context, argc, args): with two arguments or more, calls 0x0885EC80 on the context's object
// with the values of args[0] and args[1].
GT_FUNCTION(0x0882B744u, MOrganizer_setChangeableCarParameterAtBeginningOfSession, Void, (Game &game, u32, u32 value, s32 argc, u32 script_args)) {
    const u32 context = value;
    const u32 args = script_args;
    GT_FRAME(0x30u);
    if (argc < 2) return;
    GT_LOCAL(u32, holder, 4u);
    const Ptr<Object_0885E4D0> target = context_value_009(game.rt, game.ctx, address_of(holder), context);
    gt_core_holder_destroy(game, &holder);
    const u32 first = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    GT_LOCAL(u32, second_holder, 0u);
    const Ptr<Object_0881AFA0_1> second = source_value_009(game.rt, game.ctx, address_of(second_holder), args + 4u);
    gt_core_holder_destroy(game, &second_holder);
    func_0885EC80(game, target, first, second);
}

// Script native (out, context, argc, args): as 0x0882B744, but the pair of values goes to 0x0885EC8C.
GT_FUNCTION(0x0882B834u, MOrganizer_setChangeableCarParameterAtPitWork, Void, (Game &game, u32, u32 value, s32 argc, u32 script_args)) {
    const u32 context = value;
    const u32 args = script_args;
    GT_FRAME(0x30u);
    if (argc < 2) return;
    GT_LOCAL(u32, holder, 4u);
    const Ptr<Object_0885E4D0> target = context_value_009(game.rt, game.ctx, address_of(holder), context);
    gt_core_holder_destroy(game, &holder);
    const u32 first = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    GT_LOCAL(u32, second_holder, 0u);
    const Ptr<Object_0881AFA0_1> second = source_value_009(game.rt, game.ctx, address_of(second_holder), args + 4u);
    gt_core_holder_destroy(game, &second_holder);
    func_0885EC8C(game, target, first, second);
}

// Script native (out, context, argc, args): copies bit 0 of args[0]'s value into bit 1 of the flags at +0x638 of the context's object.
GT_FUNCTION(0x0882BD10u, MOrganizer_setSceneQualityInRaceNoCrowd, Void, (Game &game, u32, u32 script_context, s32 argc, u32 script_args)) {
    const u32 context = script_context;
    const u32 args = script_args;
    GT_FRAME(0x20u);
    if (argc <= 0) return;
    GT_LOCAL(u32, holder, 0u);
    const Ptr<Object_0882BD10_owner> owner = func_0885EDF8(game, context_value_009(game.rt, game.ctx, address_of(holder), context));
    gt_core_holder_destroy(game, &holder);
    const u32 value = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    owner->scene_quality_bits = with_bit_field(owner->scene_quality_bits, value, 1u, 1u);
}

// Script native (out, context, argc, args): out = integer object of 0x0885E65C(context's object, value of args[0]).
GT_FUNCTION(0x0882DF7Cu, MOrganizer_getRemainMSecToStart, Void, (Game &game, u32 destination, u32 script_context, s32 argc, u32 script_args)) {
    const u32 out = destination;
    const u32 context = script_context;
    const u32 args = script_args;
    GT_FRAME(0x30u);
    if (argc <= 0) return;
    GT_LOCAL(u32, holder, 4u);
    const Ptr<Object_0885E65C> owner = context_value_009(game.rt, game.ctx, address_of(holder), context);
    gt_core_holder_destroy(game, &holder);
    const u32 value = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    const u32 answer = func_0885E65C(game, owner, value);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), answer);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
}

// Script native (out, context, argc, args): out = bool object of 0x08860FD8(context's object, value of args[0], value of args[1] or 0).
GT_FUNCTION(0x0882E134u, MOrganizer_entryRace, Void, (Game &game, u32 value, u32 script_context, s32 argc, u32 script_args)) {
    const u32 out = value;
    const u32 context = script_context;
    const u32 args = script_args;
    GT_FRAME(0x30u);
    if (argc <= 0) return;
    GT_LOCAL(u32, holder, 8u);
    const Ptr<Object_08860FD8> owner = context_value_009(game.rt, game.ctx, address_of(holder), context);
    gt_core_holder_destroy(game, &holder);
    Ptr<Object_0881AFA0_1> second = 0u;
    if (argc >= 2) {
        GT_LOCAL(u32, second_holder, 4u);
        second = source_value_009(game.rt, game.ctx, address_of(second_holder), args + 4u);
        gt_core_holder_destroy(game, &second_holder);
    }
    const u32 first = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    const u32 answer = build_entry_car_without_partner(game, owner, first, second);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_bool_object(game, address_of(result), answer);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
}

// Script property (out, context, argc, args) of the context's object: with an argument sets the member from it, otherwise returns it in out.
GT_FUNCTION(0x0882EC60u, MOrganizer_race_display_window_num, Void, (Game &game, u32 output, u32 script_context, s32 argc, u32 arguments)) {
    const u32 out = output;
    const u32 context = script_context;
    const u32 args = arguments;
    GT_FRAME(0x20u);
    if (argc > 0) {
        GT_LOCAL(u32, holder, 8u);
        const u32 owner = context_value_009(game.rt, game.ctx, address_of(holder), context);
        gt_core_holder_destroy(game, &holder);
        const Ptr<Object_0889367C> member = func_0885EE58(game, owner);
        const u32 value = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
        func_0889367C(game, member, value);
        return;
    }
    GT_LOCAL(u32, holder, 4u);
    const Ptr<Object_0885EE4C> owner = context_value_009(game.rt, game.ctx, address_of(holder), context);
    gt_core_holder_destroy(game, &holder);
    const u32 member = func_0885EE4C(game, owner);
    const u32 value = func_08893674(game, member);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), value);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
}

// Script getter (out, context): out = array of three float objects made from the three floats of the context's object.
GT_FUNCTION(0x0882EE14u, MOrganizer_getCameraSubjectPosition, Word, (Game &game, u32 value, u32 script_context)) {
    const u32 out = value;
    const u32 context = script_context;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, holder, 4u);
    const Ptr<Object_0885E710> owner = context_value_009(game.rt, game.ctx, address_of(holder), context);
    gt_core_holder_destroy(game, &holder);
    const Ptr<Object_08917F78_1> source = func_0885E710(game, owner);
    const u32 values = frame.at(0xCu);
    get_indexed_three_floats(game, values, source, 0u);
    GT_LOCAL(u32, array, 8u);
    ArrayObject_make(game, &array, 3u);
    GT_LOCAL(u32, item, 0u);
    for (u32 i = 0u; i < 3u; ++i) {
        const Ptr<Object_0882EE14_body> body = array;
        const u32 element = body->camera_subject_positions + i * 4u;
        adhoc_new_float_object(game, address_of(item), float_at(game, values + i * 4u));
        if (element != address_of(item)) gt_core_holder_reset(game, element, item);
        gt_core_holder_destroy(game, &item);
    }
    const u32 body = array;
    if (out != address_of(array)) gt_core_holder_reset(game, out, body);
    return gt_core_holder_destroy(game, &array);
}

// Script native (out, context, argc, args): out = the string that 0x0885E524 finds for args[0] in the context's object, or an empty one.
GT_FUNCTION(0x0882FF98u, MOrganizer_getEntryName, Void, (Game &game, u32 out, u32 context, s32 argc, u32 args)) {
    assign_looked_up_string_009(game, out, context, argc, args, 0x0885E524u);
}

// Script native (out, context, argc, args): out = the string that 0x0885E54C finds for args[0] in the context's object, or an empty one.
GT_FUNCTION(0x08830100u, MOrganizer_getEntryCountry, Void, (Game &game, u32 out, u32 context, s32 argc, u32 args)) {
    assign_looked_up_string_009(game, out, context, argc, args, 0x0885E54Cu);
}

// Script native (out, context, argc, args): out = integer object of 0x088D6D58(context's object, value of args[0]).
GT_FUNCTION(0x08830268u, MOrganizer_checkAcceptRaceRequest, Void, (Game &game, u32 value, u32 script_context, s32 argc, u32 arguments)) {
    const u32 out = value;
    const u32 context = script_context;
    const u32 args = arguments;
    GT_FRAME(0x30u);
    if (argc <= 0) return;
    const u32 key = ask_object_009(game.rt, game.ctx, args, 0x3Cu);
    GT_LOCAL(u32, holder, 4u);
    const Ptr<Object_08865F04_2> owner = func_0885EDF8(game, context_value_009(game.rt, game.ctx, address_of(holder), context));
    gt_core_holder_destroy(game, &holder);
    const u32 answer = is_entry_set_or_count_reached(game, owner, key);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), answer);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
}

} // namespace gt::game

