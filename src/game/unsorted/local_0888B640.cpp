// Functions that share the helpers of this file.
#include "gt/types/08A3.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Sends the message `id` (word +0 of the buffer, the payload already behind it) to the object at self+0x18.
u32 post_message(Game &game, u32 self, u32 message, u32 id) {
    put(game, message, id);
    low_word_before(game, id);
    return invoke_object_callback(game, word(game, self + 0x18u), message);
}

} // namespace

// Sends message 0xF to the object at self+0x18: word +8 = first, word +0xC = second.
GT_FUNCTION(0x0888B640u, Class_08CC1B78_post_message_15, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    return post_message(game, self, frame.at(0u), 0xFu);
}

// Sends message 0x17 to the object at self+0x18: word +0x10 = first, +8 = second, +0xC = third.
GT_FUNCTION(0x0888B828u, Class_08CC1B78_post_message_23, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(0x10u), first);
    put(game, frame.at(8u), second);
    put(game, frame.at(0xCu), third);
    return post_message(game, self, frame.at(0u), 0x17u);
}

// Sends message 0x16 to the object at self+0x18: word +8 = first, word +0xC = second.
GT_FUNCTION(0x0888BAC0u, Class_08CC1B78_post_message_22, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    return post_message(game, self, frame.at(0u), 0x16u);
}

// Sends message 0x20 to the object at self+0x18: word +8 = value.
GT_FUNCTION(0x0888C0B8u, Class_08CC1B78_post_message_32, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 value)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(8u), value);
    return post_message(game, self, frame.at(0u), 0x20u);
}

// Looks up `key` with tag 0, then tag 0x26; on a found pair hands it to dispatch_by_lookup_key and returns its result, else 0.
GT_FUNCTION(0x08935B88u, find_key_and_dispatch, Word, (Game &game, u32 target, Ptr<Object_08838DA8_1> key)) {
    GT_FRAME(0x10u);
    u64 found = find_value_in_slot(game, SpecDB_instance(game), key, 0u);
    if (found == ~u64{0}) {
        found = find_value_in_slot(game, SpecDB_instance(game), key, 0x26u);
        if (found == ~u64{0}) return 0u;
    }
    return dispatch_by_lookup_key(game, target, key, static_cast<u32>(found), static_cast<u32>(found >> 32));
}

// Builds a temporary object from `source`; the 64-bit answer of 0x08B1B668 for it becomes a new value that the holder `target` takes.
GT_FUNCTION(0x08A33BD4u, MTime_getBySecond, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, value, 0u);
    GT_LOCAL(u32, temporary, 4u);
    mTime_holder_from(game, &temporary, source);
    const Ptr<Object_08A33BD4_object> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u64 answer = get_total_seconds(game, address_of(object->time));
    // a1 is passed on as the destructor of the temporary left it.
    const u32 leftover = call_address(game, 0x08A5B9ECu, {address_of(temporary)}).a1;
    new_long_holder_from_words(game, &value, leftover, static_cast<u32>(answer), static_cast<u32>(answer >> 32));
    if (target != address_of(value)) gt_core_holder_reset(game, target, value);
    return gt_core_holder_destroy(game, &value);
}

// Stores in the holder `target` a new integer object: the signed byte at source+0x14 combined by 0x08B67720 with the number
// that virtual +0x34 of the object *object_slot returns, truncated.
GT_FUNCTION(0x08A9661Cu, raise_byte_to_power, Word, (Game &game, Ptr<Object_08A9661C> source, u32 target, u32, Ptr<Object_08A9661C_3> object_slot)) {
    GT_FRAME(0x30u);
    const float number = static_cast<float>(source->f14);
    const u32 object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const s32 factor = signed_of(call_virtual(game, object, 0x34u, {object}).v0);
    const float answer = raise_to_power_checked(game, number, static_cast<float>(factor));
    GT_LOCAL(u32, value, 0u);
    adhoc_new_integer_object(game, address_of(value), truncated_word(answer));
    if (target != address_of(value)) gt_core_holder_reset(game, target, value);
    return gt_core_holder_destroy(game, &value);
}

// Marks `item` (bit 0x4000 of +0xE2) and puts its index in `list` at the head of `link`, counting it; returns `link`.
// An item already marked goes to merge_chains_of_two_objects instead.
GT_FUNCTION(0x08B02FD4u, add_item_to_chain, Word, (Game &game, Ptr<Object_08AFD994_1> list, Ptr<Object_08B02F64_4> link, Ptr<Object_08AFD524> other, Ptr<Object_08AFD524> item)) {
    if (link == 0u) return link;
    const u32 flags = item->flags;
    if ((flags & 0x4000u) != 0u) return merge_chains_of_two_objects(game, list, other, item, item, link, flags | 0x4000u, other, list);
    const u32 inherited = other->slot_index;
    item->flags = flags | 0x4000u;
    item->slot_index = inherited;
    item->link_index = link->link_index;
    // Items are 0xF0 bytes: / 16, then exactly / 15 by the inverse.
    const u32 units = static_cast<u32>(signed_of(item - list->record_array.begin) >> 4);
    const u32 count = link->count;
    const u32 bumped = static_cast<u32>(signed_of(count << 18) >> 18) + 1u;
    link->link_index = units * 0xEEEEEEEFu;
    link->count = (count & ~0x3FFFu) | (bumped & 0x3FFFu);
    return link;
}

} // namespace gt::game
