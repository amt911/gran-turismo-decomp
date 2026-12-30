// Functions that share the helpers of this file.
#include "gt/globals/08CA5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Runs the script handler `name` of a widget, if it has one, with x as its argument; `pair` picks the function that wraps x.
// The result is what releasing the handler leaves.
u32 fire_widget_event(Game &game, u32 self, u32 x, u32 name, bool pair_wrap, u32 value_count, const Frame &frame) {
    const u32 argument_slot = frame.at(0u);
    const u32 made = frame.at(4u);
    const u32 key = frame.at(8u);
    const u32 handler = frame.at(12u);
    const u32 result = frame.at(16u);
    const u32 values = frame.at(20u);
    Holder_make_empty(game, handler);
    Symbol_from_text(game, key, name);
    lookup_named_value_by_key(game, self, handler, key);
    Symbol_release(game, key);
    if (word(game, handler) != 0u) {
        Holder_make_empty(game, result);
        for (u32 index = 0u; index < value_count; ++index) Holder_make_empty(game, values + 4u * index);
        put(game, argument_slot, x);
        if (pair_wrap) {
            Holder_copy_2(game, made, argument_slot);
        } else {
            func_08977AE4(game, made, argument_slot);
        }
        gt_core_holder_reset(game, values, word(game, made));
        gt_core_holder_destroy(game, made);
        const u32 object = word(game, handler);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 method = word(game, table + 204u);
        low_word_before(game, table);
        high_word_before(game, method);
        call_address(game, method, {object, result, 1u, values});
        for (u32 index = value_count; index-- > 0u;) gt_core_holder_destroy(game, values + 4u * index);
        gt_core_holder_destroy(game, result);
    }
    return gt_core_holder_destroy(game, handler);
}

// Calls the virtual function `slot` with x on every item of every group of the widget; `left` is v0 before and the result after.
u32 call_widget_items(Game &game, u32 self, u32 x, u32 slot, u32 left) {
    for (u32 group = word(game, self + 68u); group != 0u; group = word(game, group + 24u)) {
        for (u32 item = word(game, group + 12u); item != 0u; item = word(game, item + 84u)) {
            left = call_virtual(game, item, slot, {item, x}).v0;
        }
    }
    return left;
}

// Takes a widget out of the state held in flag `bit` of +0x60: script event (when flag 4 is set), items, then its own virtual.
u32 leave_widget_state(Game &game, u32 self, u32 x, u32 bit, u32 own, u32 items, u32 name, bool pair_wrap, u32 value_count, const Frame &frame) {
    const u32 flags = word(game, self + 96u);
    const bool set = ((flags >> bit) & 1u) != 0u;
    u32 left = flags;
    if (set) {
        left = 0u;
        if ((flags & 4u) != 0u) left = fire_widget_event(game, self, x, name, pair_wrap, value_count, frame);
    }
    left = call_widget_items(game, self, x, items, left);
    if (!set) return left;
    const u32 current = word(game, self + 96u);
    const u32 table = word(game, self);
    put(game, self + 96u, current & ~(1u << bit));
    high_word_before(game, table);
    return call_pointer(game, word(game, table + own), {self, x}).v0;
}

} // namespace

// The widget is destroyed: "onDestroy", virtuals +0x154 on the items and +0x13C on itself, flag 0x20.
GT_FUNCTION(0x089BC120u, mNode_destroy_with_event, Void, (Game &game, Ptr<Object_08968668> self, u32 x)) {
    Frame frame(game, 0x40u);
    leave_widget_state(game, self, x, 5u, 316u, 340u, text_08CA5D00, true, 1u, frame);
}

// The widget loads: flag 0x40, virtuals +0x140 on itself and +0x158 on the items, then the script event "onLoad" (when flag 4 is set).
GT_FUNCTION(0x089BC2CCu, mNode_load_with_event, Void, (Game &game, Ptr<Object_08968668> self, u32 x)) {
    Frame frame(game, 0x40u);
    const u32 flags = self->flags;
    const bool set = ((flags >> 6u) & 1u) != 0u;
    if (!set) {
        const Ptr<Object_089BC2CC_table> table = self->method_table;
        self->flags = flags | 0x40u;
        const u32 method = table->f140;
        low_word_before(game, table);
        high_word_before(game, flags | 0x40u);
        call_address(game, method, {self, x});
    }
    call_widget_items(game, self, x, 344u, 0u);
    if (!set && (self->flags & 4u) != 0u) fire_widget_event(game, self, x, text_08CA5D0C, false, 1u, frame);
}

// The widget unloads: "onUnload", virtuals +0x15C on the items and +0x144 on itself, flag 0x40.
GT_FUNCTION(0x089BC460u, mNode_unload_with_event, Void, (Game &game, Ptr<Object_08968668> self, u32 x)) {
    Frame frame(game, 0x40u);
    leave_widget_state(game, self, x, 6u, 324u, 348u, text_08CA5D14, false, 1u, frame);
}

// The widget is finalized: "onFinalize" (two values), virtuals +0x164 on the items and +0x14C on itself, flag 0x80.
GT_FUNCTION(0x089BC60Cu, mNode_finalize_with_event, Word, (Game &game, Ptr<Object_08968668> self, u32 x)) {
    Frame frame(game, 0x50u);
    return leave_widget_state(game, self, x, 7u, 332u, 356u, text_08CA5D20, true, 2u, frame);
}

} // namespace gt::game
