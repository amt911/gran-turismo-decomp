// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds an object from the holder at self+0x60, fills it with item, value and self, and calls its 0xCC slot.
// self, item and value are the three arguments; literal is the text used to create the object.
u32 object_call(Game &game, u32 self, u32 item, u32 value, u32 literal) {
    Frame frame(game, 0x60u);
    if ((word(game, self + 0x60u) & 4u) == 0u) return 0u;
    const u32 first = frame.at(0x1Cu);
    const u32 second = frame.at(0x20u);
    const u32 array = frame.at(0x24u);
    const u32 array_end = frame.at(0x30u);
    (void)func_08A76AA0(game, first);
    func_08A69B3C(game, frame.at(0x18u), literal);
    (void)func_08A7BFD0(game, self, first, frame.at(0x18u));
    func_08A69D68(game, frame.at(0x18u));
    if (word(game, first) == 0u) {
        (void)gt_core_holder_destroy(game, first);
        return 0u;
    }
    (void)func_08A76AA0(game, second);
    (void)func_08A76AA0(game, array);
    (void)func_08A76AA0(game, array + 4u);
    (void)func_08A76AA0(game, array + 8u);
    put(game, frame.at(0x10u), item);
    (void)func_08A76AAC(game, frame.at(0x14u), frame.at(0x10u));
    if (array != frame.at(0x14u)) (void)gt_core_holder_reset(game, array, word(game, frame.at(0x14u)));
    (void)gt_core_holder_destroy(game, frame.at(0x14u));
    put(game, frame.at(8u), value);
    (void)func_08A76AAC(game, frame.at(0xCu), frame.at(8u));
    if (frame.at(0x28u) != frame.at(0xCu)) (void)gt_core_holder_reset(game, frame.at(0x28u), word(game, frame.at(0xCu)));
    (void)gt_core_holder_destroy(game, frame.at(0xCu));
    put(game, frame.at(0u), self);
    (void)func_08A76AAC(game, frame.at(4u), frame.at(0u));
    if (frame.at(0x2Cu) != frame.at(4u)) (void)gt_core_holder_reset(game, frame.at(0x2Cu), word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    const u32 object = word(game, first);
    if (object == 0u) gt_core_null_object_check(game);
    (void)call_virtual(game, object, 0xCCu, {object, second, 3u, array});
    const u32 child = word(game, second);
    u32 result = 0u;
    if (child != 0u) result = call_virtual(game, child, 0x3Cu, {child}).v0;
    for (u32 cursor = array_end - 4u;; cursor -= 4u) {
        (void)gt_core_holder_destroy(game, cursor);
        if (cursor == array) break;
    }
    (void)gt_core_holder_destroy(game, second);
    (void)gt_core_holder_destroy(game, first);
    return result;
}

} // namespace

// Builds the object from the holder at self+0x60 with the given literal and invokes its 0xCC slot; returns child result.
GT_FUNCTION(0x0896F9DCu, func_0896F9DC, Word, (Game &game, Ptr<Object_0896F9DC> self, u32 item, u32 value)) {
    return object_call(game, self, item, value, 0x08CA2B30u);
}

// Builds the object from the holder at self+0x60 with the given literal and invokes its 0xCC slot; returns child result.
GT_FUNCTION(0x0896FE3Cu, func_0896FE3C, Word, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_08809BB0_1> item, u32 value)) {
    return object_call(game, self, item, value, 0x08CA2B48u);
}

} // namespace gt::game
