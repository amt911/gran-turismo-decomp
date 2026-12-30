// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared helper for the two flag-dispatch functions: handles one flag-selected item when its bit is set.
inline bool flag_object_call(Game &game, Frame &frame, u32 self, u32 item, u32 value, u32 literal, u32 empty_result, u32 &result) {
    const u32 first = frame.at(0x14u);
    const u32 second = frame.at(0x18u);
    const u32 array = frame.at(0x1Cu);
    const u32 array_end = frame.at(0x24u);
    (void)Holder_make_empty(game, first);
    (void)Symbol_from_text(game, frame.at(0x10u), literal);
    (void)func_08A7BFD0(game, self, first, frame.at(0x10u));
    (void)Symbol_release(game, frame.at(0x10u));
    const u32 made = word(game, first);
    if (made == 0u) return false;
    (void)Holder_make_empty(game, second);
    (void)Holder_make_empty(game, array);
    (void)Holder_make_empty(game, array + 4u);
    put(game, frame.at(8u), item);
    (void)Holder_copy_2(game, frame.at(0xCu), frame.at(8u));
    if (array != frame.at(0xCu)) (void)gt_core_holder_reset(game, array, word(game, frame.at(0xCu)));
    (void)gt_core_holder_destroy(game, frame.at(0xCu));
    put(game, frame.at(0u), value);
    (void)Holder_copy_2(game, frame.at(4u), frame.at(0u));
    if (frame.at(0x20u) != frame.at(4u)) (void)gt_core_holder_reset(game, frame.at(0x20u), word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    const u32 object = word(game, first);
    if (object == 0u) gt_core_null_object_check(game);
    (void)call_virtual(game, object, 0xCCu, {object, second, 2u, array});
    const u32 child = word(game, second);
    if (child == 0u) {
        result = empty_result;
        for (u32 cursor = array_end - 4u;; cursor -= 4u) {
            (void)gt_core_holder_destroy(game, cursor);
            if (cursor == array) break;
        }
        (void)gt_core_holder_destroy(game, second);
        (void)gt_core_holder_destroy(game, first);
        return true;
    }
    result = call_virtual(game, child, 0x3Cu, {child}).v0;
    for (u32 cursor = array_end - 4u;; cursor -= 4u) {
        (void)gt_core_holder_destroy(game, cursor);
        if (cursor == array) break;
    }
    (void)gt_core_holder_destroy(game, second);
    (void)gt_core_holder_destroy(game, first);
    return true;
}
// Dispatches an item/value pair through the selected flag bit; returns the made object's result or zero.
inline u32 flag_dispatch_a(Game &game, u32 self, u32 item, u32 value, u32 mask, u32 literal) {
    Frame frame(game, 0x50u);
    if ((word(game, self + 0x60u) & 4u) == 0u || (word(game, self + 0xE0u) & mask) == 0u) {
        put(game, self + 0xE0u, word(game, self + 0xE0u) & ~mask);
        return 0u;
    }
    u32 result = 0u;
    if (!flag_object_call(game, frame, self, item, value, literal, 0u, result)) {
        (void)gt_core_holder_destroy(game, frame.at(0x14u));
        result = 0u;
    }
    return result;
}

} // namespace

// Flag dispatch for mask 0x40000000 and literal 0x08CA2AE4 on self with item and value; returns result or zero.
GT_FUNCTION(0x0896ED94u, mWidget_key_pressed, Word, (Game &game, Ptr<Object_0896ED94> self, u32 item, u32 value)) {
    return flag_dispatch_a(game, self, item, value, 0x40000000u, text_08CA2AE4);
}

// Flag dispatch for mask 0x80000000 and literal 0x08CA2AF0 on self with item and value; returns result or zero.
GT_FUNCTION(0x0896EFACu, mWidget_dispatch_top_bit_event, Word, (Game &game, Ptr<Object_0896ED94> self, u32 item, u32 value)) {
    return flag_dispatch_a(game, self, item, value, 0x80000000u, text_08CA2AF0);
}

} // namespace gt::game
