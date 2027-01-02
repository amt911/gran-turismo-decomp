// Structured rewrites of functions from 0896E0EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A5.hpp"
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

// The event dispatch shared by 0x0896F5AC and 0x0897006C: asks the target named `name` for a handler and runs it with the two
// values boxed. Returns the handler's result, or `unhandled`; with no target the `flag` bit of object+0xE0 is cleared.
static u32 dispatch_event_r508(Game &game, GuestFrame &frame, u32 object, u32 first, u32 second,
                               u32 name, u32 flag, u32 unhandled) {
    const u32 target_ref = frame.at(0x14u);
    const u32 name_ref = frame.at(0x10u);
    const u32 method_ref = frame.at(0x18u);
    const u32 boxed_first = frame.at(0x1Cu);
    const u32 boxed_second = frame.at(0x20u);
    Holder_make_empty(game, target_ref);
    Symbol_from_text(game, name_ref, name);
    lookup_named_value_by_key(game, object, target_ref, name_ref);
    Symbol_release(game, name_ref);
    if (word(game, target_ref) == 0u) {
        put(game, object + 0xE0u, word(game, object + 0xE0u) & ~flag);
        gt_core_holder_destroy(game, target_ref);
        return unhandled;
    }
    Holder_make_empty(game, method_ref);
    for (u32 slot = boxed_first; slot != frame.at(0x24u); slot += 4u) Holder_make_empty(game, slot);

    put(game, frame.at(8u), first);
    Holder_copy_2(game, frame.at(0xCu), frame.at(8u));
    gt_core_holder_reset(game, boxed_first, word(game, frame.at(0xCu)));
    gt_core_holder_destroy(game, frame.at(0xCu));
    put(game, frame.at(0u), second);
    Holder_copy_2(game, frame.at(4u), frame.at(0u));
    gt_core_holder_reset(game, boxed_second, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));

    const u32 target = word(game, target_ref);
    if (target == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, target);
    const u32 lookup = word(game, table + 0xCCu);
    low_word_before(game, table);
    call_address(game, lookup, {target, method_ref, 2u, boxed_first});

    u32 result = unhandled;
    const u32 method = word(game, method_ref);
    if (method != 0u) result = call_virtual(game, method, 0x3Cu, {method}).v0;
    gt_core_holder_destroy(game, boxed_second);
    gt_core_holder_destroy(game, boxed_first);
    gt_core_holder_destroy(game, method_ref);
    gt_core_holder_destroy(game, target_ref);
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
    return dispatch_event_r508(game, frame, object, first, second, text_08CA2B20, 0x04000000u, 1u);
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
    return dispatch_event_r508(game, frame, object, child, sender, text_08CA2B54, 0x10000000u, 0u);
}

} // namespace gt::game
