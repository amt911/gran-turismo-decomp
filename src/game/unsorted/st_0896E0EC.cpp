// Structured rewrites of functions from 0896E0EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896E0EC {

using namespace gt::game::structured;

namespace {

// The body shared by 0x0896E0EC and 0x0896E380: they differ only in the functions that read and write the four floats.
static void four_floats_property_r508(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 writer) {
    const u32 out = argument(ctx, 0);
    const u32 self_ref = argument(ctx, 1);
    const u32 argc = argument(ctx, 2);
    const u32 argv = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 object_ref = frame.at(0x10u);
    const u32 array_ref = frame.at(0x14u);
    const u32 values = frame.at(0x18u);
    call(rt, ctx, 0x08969244u, {object_ref, self_ref, argc, argv});
    if (argc == 0u) {
        const u32 object = word(rt, object_ref);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {text_08CA2880});
        call(rt, ctx, reader, {values, object});
        call(rt, ctx, 0x08A98C1Cu, {array_ref, 4u});
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 array = word(rt, array_ref);
            const float value = float_at(rt, values + i * 4u);
            const u32 slot = word(rt, array + 0x14u) + i * 4u;
            const u32 boxed = frame.at(0xCu - i * 4u);
            call(rt, ctx, 0x08A87EECu, {boxed}, {value});
            if (slot != boxed) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, boxed)});
            call(rt, ctx, 0x08A5B9ECu, {boxed});
        }
        if (out != array_ref) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, array_ref)});
        call(rt, ctx, 0x08A5B9ECu, {array_ref});
    } else if (argc == 1u) {
        call(rt, ctx, 0x08A98674u, {array_ref, argv});
        for (u32 i = 0u; i < 4u; ++i) put(rt, values + i * 4u, 0u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 array = word(rt, array_ref);
            const u32 element = word(rt, word(rt, array + 0x14u) + i * 4u);
            if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {text_08CA2878});
            const u32 to_float = word(rt, word(rt, element) + 0x54u);
            give(ctx, to_float);
            put_float(rt, values + i * 4u, call_float(rt, ctx, to_float, {element}));
        }
        const u32 object = word(rt, object_ref);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {text_08CA2880});
        call(rt, ctx, writer, {object, values});
        call(rt, ctx, 0x08A5B9ECu, {array_ref});
    } else {
        give(ctx, 1u);
    }
    call(rt, ctx, 0x08A5B9ECu, {object_ref});
}

// The event dispatch shared by 0x0896F5AC and 0x0897006C: asks the target named `name` for a handler and runs it with the two
// values boxed. Returns the handler's result, or `unhandled`; with no target the `flag` bit of object+0xE0 is cleared.
static u32 dispatch_event_r508(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 object, u32 first, u32 second,
                               u32 name, u32 flag, u32 unhandled) {
    const u32 target_ref = frame.at(0x14u);
    const u32 name_ref = frame.at(0x10u);
    const u32 method_ref = frame.at(0x18u);
    const u32 boxed_first = frame.at(0x1Cu);
    const u32 boxed_second = frame.at(0x20u);
    call(rt, ctx, 0x08A76AA0u, {target_ref});
    call(rt, ctx, 0x08A69B3Cu, {name_ref, name});
    call(rt, ctx, 0x08A7BFD0u, {object, target_ref, name_ref});
    call(rt, ctx, 0x08A69D68u, {name_ref});
    if (word(rt, target_ref) == 0u) {
        put(rt, object + 0xE0u, word(rt, object + 0xE0u) & ~flag);
        call(rt, ctx, 0x08A5B9ECu, {target_ref});
        return unhandled;
    }
    call(rt, ctx, 0x08A76AA0u, {method_ref});
    for (u32 slot = boxed_first; slot != frame.at(0x24u); slot += 4u) call(rt, ctx, 0x08A76AA0u, {slot});

    put(rt, frame.at(8u), first);
    call(rt, ctx, 0x08A76AACu, {frame.at(0xCu), frame.at(8u)});
    call(rt, ctx, 0x08A5BAD8u, {boxed_first, word(rt, frame.at(0xCu))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    put(rt, frame.at(0u), second);
    call(rt, ctx, 0x08A76AACu, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A5BAD8u, {boxed_second, word(rt, frame.at(4u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});

    const u32 target = word(rt, target_ref);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {text_08CA2878});
    const u32 table = word(rt, target);
    const u32 lookup = word(rt, table + 0xCCu);
    give(ctx, table);
    call(rt, ctx, lookup, {target, method_ref, 2u, boxed_first});

    u32 result = unhandled;
    const u32 method = word(rt, method_ref);
    if (method != 0u) result = call_virtual(rt, ctx, method, 0x3Cu, {method});
    call(rt, ctx, 0x08A5B9ECu, {boxed_second});
    call(rt, ctx, 0x08A5B9ECu, {boxed_first});
    call(rt, ctx, 0x08A5B9ECu, {method_ref});
    call(rt, ctx, 0x08A5B9ECu, {target_ref});
    return result;
}

} // namespace

} // namespace st_0896E0EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0896E0EC;

// Sends the event named at 0x08CA2B20 to the object (a0) with the values a1 and a2, when its two enable bits are set.
// Returns the handler's result, or 1.
GT_FUNCTION(0x0896F5ACu, mWidget_send_event_if_enabled, Word, (Game &game, Ptr<mWidget> object, u32 first, u32 second)) {
    Frame frame(game, 0x50u);
    if ((object->event_flags & 4u) == 0u || (object->fE0 & 0x04000000u) == 0u) {
        return 1u;
    }
    return dispatch_event_r508(game.rt, game.ctx, frame, object, first, second, text_08CA2B20, 0x04000000u, 1u);
}

// Notifies the object (a0) about `sender` (a2) and `child` (a1), then sends it the event named at 0x08CA2B54 when its two
// enable bits are set. Returns the handler's result, or 0.
GT_FUNCTION(0x0897006Cu, mWidget_notify_object_of_child, Word, (Game &game, Ptr<Object_08808D54> object, Ptr<Object_08809BB0_1> child, u32 sender)) {
    Frame frame(game, 0x50u);
    if (call_virtual(game, sender, 0x118u, {sender}).v0 == object && child != 0u) {
        const Ptr<Object_08968668> found = mRenderContext_getRootWindow(game, child);
        if (found != 0u) update_tooltip_label(game, found);
        visit_tree_attachments_first(game, child, object);
    }
    if ((object->flags & 4u) == 0u || (object->state_flags & 0x10000000u) == 0u) {
        return 0u;
    }
    return dispatch_event_r508(game.rt, game.ctx, frame, object, child, sender, text_08CA2B54, 0x10000000u, 0u);
}

} // namespace gt::game
