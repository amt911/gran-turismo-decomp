// Structured rewrites of functions from 0882B744 on, in address order (each was a register-style body before; same address, same behaviour).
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
// The shared body of 0x0882FF98 and 0x08830100, which differ only in the `lookup` that finds the C string.
static void assign_looked_up_string_009(Runtime &rt, AllegrexContext &ctx, u32 lookup) {
    const u32 out = argument(ctx, 0), context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x40u);
    if (argc <= 0) return;
    const u32 key = ask_object_009(rt, ctx, args, 0x3Cu);
    const u32 holder = frame.at(0x10u);
    const u32 owner = context_value_009(rt, ctx, holder, context);
    const u32 characters = call(rt, ctx, lookup, {owner, key});
    call(rt, ctx, guest::holder_destroy, {holder});
    if (characters == 0u) {
        const u32 empty = frame.at(4u);
        call(rt, ctx, 0x08A76AACu, {empty, 0x08CF6ED8u});
        if (out != empty) call(rt, ctx, guest::holder_reset, {out, word(rt, empty)});
        call(rt, ctx, guest::holder_destroy, {empty});
        return;
    }
    const u32 text = frame.at(8u);
    const u32 object = frame.at(0xCu);
    call(rt, ctx, 0x08B85EB8u, {text, characters, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {object, text});
    if (out != object) call(rt, ctx, guest::holder_reset, {out, word(rt, object)});
    call(rt, ctx, guest::holder_destroy, {object});
    // Release the temporary string unless it is the shared empty one.
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

} // namespace

// Script native (out, context, argc, args): with two arguments or more, calls 0x0885EC80 on the context's object
// with the values of args[0] and args[1].
void func_0882B744(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (argc < 2) return;
    const u32 holder = frame.at(4u);
    const u32 target = context_value_009(rt, ctx, holder, context);
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 first = ask_object_009(rt, ctx, args, 0x3Cu);
    const u32 second_holder = frame.at(0u);
    const u32 second = source_value_009(rt, ctx, second_holder, args + 4u);
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, 0x0885EC80u, {target, first, second});
}

// Script native (out, context, argc, args): as 0x0882B744, but the pair of values goes to 0x0885EC8C.
void func_0882B834(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (argc < 2) return;
    const u32 holder = frame.at(4u);
    const u32 target = context_value_009(rt, ctx, holder, context);
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 first = ask_object_009(rt, ctx, args, 0x3Cu);
    const u32 second_holder = frame.at(0u);
    const u32 second = source_value_009(rt, ctx, second_holder, args + 4u);
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, 0x0885EC8Cu, {target, first, second});
}

// Script native (out, context, argc, args): copies bit 0 of args[0]'s value into bit 1 of the flags at +0x638 of the context's object.
void func_0882BD10(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (argc <= 0) return;
    const u32 holder = frame.at(0u);
    const u32 owner = call(rt, ctx, 0x0885EDF8u, {context_value_009(rt, ctx, holder, context)});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 value = ask_object_009(rt, ctx, args, 0x3Cu);
    put(rt, owner + 0x638u, with_bit_field(word(rt, owner + 0x638u), value, 1u, 1u));
}

// Script native (out, context, argc, args): out = integer object of 0x0885E65C(context's object, value of args[0]).
void func_0882DF7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (argc <= 0) return;
    const u32 holder = frame.at(4u);
    const u32 owner = context_value_009(rt, ctx, holder, context);
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 value = ask_object_009(rt, ctx, args, 0x3Cu);
    const u32 answer = call(rt, ctx, 0x0885E65Cu, {owner, value});
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, answer});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Script native (out, context, argc, args): out = bool object of 0x08860FD8(context's object, value of args[0], value of args[1] or 0).
void func_0882E134(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (argc <= 0) return;
    const u32 holder = frame.at(8u);
    const u32 owner = context_value_009(rt, ctx, holder, context);
    call(rt, ctx, guest::holder_destroy, {holder});
    u32 second = 0u;
    if (argc >= 2) {
        const u32 second_holder = frame.at(4u);
        second = source_value_009(rt, ctx, second_holder, args + 4u);
        call(rt, ctx, guest::holder_destroy, {second_holder});
    }
    const u32 first = ask_object_009(rt, ctx, args, 0x3Cu);
    const u32 answer = call(rt, ctx, 0x08860FD8u, {owner, first, second});
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {result, answer});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Script property (out, context, argc, args) of the context's object: with an argument sets the member from it, otherwise returns it in out.
void func_0882EC60(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (argc > 0) {
        const u32 holder = frame.at(8u);
        const u32 owner = context_value_009(rt, ctx, holder, context);
        call(rt, ctx, guest::holder_destroy, {holder});
        const u32 member = call(rt, ctx, 0x0885EE58u, {owner});
        const u32 value = ask_object_009(rt, ctx, args, 0x3Cu);
        call(rt, ctx, 0x0889367Cu, {member, value});
        return;
    }
    const u32 holder = frame.at(4u);
    const u32 owner = context_value_009(rt, ctx, holder, context);
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 member = call(rt, ctx, 0x0885EE4Cu, {owner});
    const u32 value = call(rt, ctx, 0x08893674u, {member});
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, value});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Script getter (out, context): out = array of three float objects made from the three floats of the context's object.
void func_0882EE14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), context = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = frame.at(4u);
    const u32 owner = context_value_009(rt, ctx, holder, context);
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 source = call(rt, ctx, 0x0885E710u, {owner});
    const u32 values = frame.at(0xCu);
    call(rt, ctx, 0x08917F78u, {values, source, 0u});
    const u32 array = frame.at(8u);
    call(rt, ctx, 0x08A98C1Cu, {array, 3u});
    const u32 item = frame.at(0u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 body = word(rt, array);
        give(ctx, body);
        const u32 element = word(rt, body + 0x14u) + i * 4u;
        call(rt, ctx, guest::new_float_object, {item}, {float_at(rt, values + i * 4u)});
        if (element != item) call(rt, ctx, guest::holder_reset, {element, word(rt, item)});
        call(rt, ctx, guest::holder_destroy, {item});
    }
    const u32 body = word(rt, array);
    give(ctx, body);
    if (out != array) call(rt, ctx, guest::holder_reset, {out, body});
    call(rt, ctx, guest::holder_destroy, {array});
}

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

// Script native (out, context, argc, args): out = the string that 0x0885E524 finds for args[0] in the context's object, or an empty one.
void func_0882FF98(Runtime &rt, AllegrexContext &ctx) {
    assign_looked_up_string_009(rt, ctx, 0x0885E524u);
}

// Script native (out, context, argc, args): out = the string that 0x0885E54C finds for args[0] in the context's object, or an empty one.
void func_08830100(Runtime &rt, AllegrexContext &ctx) {
    assign_looked_up_string_009(rt, ctx, 0x0885E54Cu);
}

// Script native (out, context, argc, args): out = integer object of 0x088D6D58(context's object, value of args[0]).
void func_08830268(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), context = argument(ctx, 1), args = argument(ctx, 3);
    const s32 argc = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x30u);
    if (argc <= 0) return;
    const u32 key = ask_object_009(rt, ctx, args, 0x3Cu);
    const u32 holder = frame.at(4u);
    const u32 owner = call(rt, ctx, 0x0885EDF8u, {context_value_009(rt, ctx, holder, context)});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 answer = call(rt, ctx, 0x088D6D58u, {owner, key});
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, answer});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_0882B744
} // namespace gt::game

GT_DECOMP(0x0882B744u, gt::game::st_0882B744::func_0882B744, gt::ReturnKind::Word);
GT_DECOMP(0x0882B834u, gt::game::st_0882B744::func_0882B834, gt::ReturnKind::Word);
GT_DECOMP(0x0882BD10u, gt::game::st_0882B744::func_0882BD10, gt::ReturnKind::Word);
GT_DECOMP(0x0882DF7Cu, gt::game::st_0882B744::func_0882DF7C, gt::ReturnKind::Word);
GT_DECOMP(0x0882E134u, gt::game::st_0882B744::func_0882E134, gt::ReturnKind::Word);
GT_DECOMP(0x0882EC60u, gt::game::st_0882B744::func_0882EC60, gt::ReturnKind::Word);
GT_DECOMP(0x0882EE14u, gt::game::st_0882B744::func_0882EE14, gt::ReturnKind::Word);
GT_DECOMP(0x0882FBDCu, gt::game::st_0882B744::func_0882FBDC, gt::ReturnKind::Word);
GT_DECOMP(0x0882FF98u, gt::game::st_0882B744::func_0882FF98, gt::ReturnKind::Word);
GT_DECOMP(0x08830100u, gt::game::st_0882B744::func_08830100, gt::ReturnKind::Word);
GT_DECOMP(0x08830268u, gt::game::st_0882B744::func_08830268, gt::ReturnKind::Word);
