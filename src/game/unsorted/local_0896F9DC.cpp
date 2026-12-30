// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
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
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(Object_08A69B3C, local_18, 0x18u);
    GT_LOCAL(Object_08A5BAD8, local_28, 0x28u);
    GT_LOCAL(Object_08A5BAD8, local_2C, 0x2Cu);
    if ((word(game, self + 0x60u) & 4u) == 0u) return 0u;
    GT_LOCAL(u32, first, 0x1Cu);
    GT_LOCAL(u32, second, 0x20u);
    GT_LOCAL(Object_08A5BAD8, array, 0x24u);
    const u32 array_end = frame.at(0x30u);
    (void)Holder_make_empty(game, address_of(first));
    Symbol_from_text(game, &local_18, literal);
    (void)lookup_named_value_by_key(game, self, address_of(first), address_of(local_18));
    Symbol_release(game, &local_18.symbol);
    if (first == 0u) {
        (void)gt_core_holder_destroy(game, &first);
        return 0u;
    }
    (void)Holder_make_empty(game, address_of(second));
    (void)Holder_make_empty(game, address_of(array));
    (void)Holder_make_empty(game, address_of(local_28));
    (void)Holder_make_empty(game, address_of(local_2C));
    local_10 = item;
    (void)Holder_copy_2(game, address_of(local_14), address_of(local_10));
    if (address_of(array) != address_of(local_14)) (void)gt_core_holder_reset(game, &array, local_14);
    (void)gt_core_holder_destroy(game, &local_14);
    local_8 = value;
    (void)Holder_copy_2(game, address_of(local_C), address_of(local_8));
    if (address_of(local_28) != address_of(local_C)) (void)gt_core_holder_reset(game, &local_28, local_C);
    (void)gt_core_holder_destroy(game, &local_C);
    local_0 = self;
    (void)Holder_copy_2(game, address_of(local_4), address_of(local_0));
    if (address_of(local_2C) != address_of(local_4)) (void)gt_core_holder_reset(game, &local_2C, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    const u32 object = first;
    if (object == 0u) gt_core_null_object_check(game);
    (void)call_virtual(game, object, 0xCCu, {object, address_of(second), 3u, address_of(array)});
    const u32 child = second;
    u32 result = 0u;
    if (child != 0u) result = call_virtual(game, child, 0x3Cu, {child}).v0;
    for (u32 cursor = array_end - 4u;; cursor -= 4u) {
        (void)gt_core_holder_destroy(game, cursor);
        if (cursor == address_of(array)) break;
    }
    (void)gt_core_holder_destroy(game, &second);
    (void)gt_core_holder_destroy(game, &first);
    return result;
}

} // namespace

// Builds the object from the holder at self+0x60 with the given literal and invokes its 0xCC slot; returns child result.
GT_FUNCTION(0x0896F9DCu, func_0896F9DC, Word, (Game &game, Ptr<Object_0896F9DC> self, u32 item, u32 value)) {
    return object_call(game, self, item, value, text_08CA2B30);
}

// Builds the object from the holder at self+0x60 with the given literal and invokes its 0xCC slot; returns child result.
GT_FUNCTION(0x0896FE3Cu, func_0896FE3C, Word, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_08809BB0_1> item, u32 value)) {
    return object_call(game, self, item, value, text_08CA2B48);
}

} // namespace gt::game
