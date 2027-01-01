// Functions that share the helpers of this file.
#include "gt/globals/08D68.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Sends a value to a handle (request 0x03416102) and returns the call result; a failure sets 0x08D68CF8 to 7.
u32 send_value_636(Game &game, u32 handle, u32 value) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    low_word_before(game, value);
    const s32 answer = platform::ioctl(game, handle, 0x03416102u, frame.at(0u), 4, 0u, 0);
    if (answer < 0) g_usb_send_state = 7u;
    return answer;
}

} // namespace

// Builds a temporary from the 64-bit value of *a1, makes the a0 result from it and releases it.
GT_FUNCTION(0x088085B8u, make_long_object_2, Word, (Game &game, u32 self, Ptr<Object_088085B8_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u64 value = get_specdb_slot_34_value(game, source->f0);
    adhoc_new_long_object(game, &local_0, source, static_cast<u32>(value), static_cast<u32>(value >> 32));
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

// make_long_object_2 with other constants:
GT_FUNCTION(0x08808640u, make_long_from_name, Word, (Game &game, u32 self, Ptr<Object_08808640_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u64 value = find_value_with_fallback(game, source->f0);
    adhoc_new_long_object(game, &local_0, source, static_cast<u32>(value), static_cast<u32>(value >> 32));
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

// Creates a temporary object from source, looks up its conversion pair, assigns the result to destination,
// and releases both temporaries; returns what the last destroy left in v0.
GT_FUNCTION(0x0884BA94u, MRaceParameter_getHashCode, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, slot, 4u);
    mRaceParameter_holder_from(game, &temporary, source);
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D47F4> found = func_08846E50(game, object);
    const u64 value = func_088D47F4(game, found);
    const u32 low = static_cast<u32>(value);
    const u32 high = static_cast<u32>(value >> 32);
    adhoc_new_long_object(game, &slot, source, low, high);
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

// Element of the array at word(self + entry) with index word(self + 0x178) << 2 (entry = self + 12 * count + 0x160),
// after 0x089CE170: word(word(entry) + (result << 2)).
GT_FUNCTION(0x089CE1F4u, get_active_array_element, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 index)) {
    GT_FRAME(0x10u);
    const u32 count = self->style.f88;
    const Ptr<Object_089CE1F4_entry> entry = self + ((count << 4) - (count << 2) + 0x160u);
    low_word_before(game, count << 2);
    const u32 result = normalize_entry_index(game, self, static_cast<s32>(index));
    const Ptr<Object_089CE1F4_table> table = entry->table + (result << 2);
    return table->active_element;
}

// Same as 089CE1F4 (a second registration of the same body).
GT_FUNCTION(0x089CEFE8u, get_active_array_element_copy, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 index)) {
    GT_FRAME(0x10u);
    const u32 count = self->style.f88;
    const Ptr<Object_089CEFE8_entry> entry = self + ((count << 4) - (count << 2) + 0x160u);
    low_word_before(game, count << 2);
    const u32 result = normalize_entry_index(game, self, static_cast<s32>(index));
    const Ptr<Object_089CEFE8_table> table = entry->table + (result << 2);
    return table->active_element;
}

// Clears the object's byte at +0xAC and its words +4..+0x28, resets it through 0x08B08450, and returns 1.
GT_FUNCTION(0x08B084A8u, reset_and_clear_handlers, Word, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x10u);
    self->record_type = 0u;
    for (u32 offset = 4u; offset < 0x2Cu; offset += 4u) put(game, self + offset, 0u);
    clear_all_handlers(game, self);
    return 1u;
}

// Sends the value 1 to the handle a0 (request 0x03416102); a failure sets the state 0x08D68CF8 to 7.
GT_FUNCTION(0x08B2D78Cu, send_value_one, Word, (Game &game, u32 handle)) {
    return send_value_636(game, handle, 1u);
}

// Sends the value 2 to the handle a0 (request 0x03416102); a failure sets the state 0x08D68CF8 to 7.
GT_FUNCTION(0x08B2D7D8u, send_value_two, Word, (Game &game, u32 handle)) {
    return send_value_636(game, handle, 2u);
}

// Looks up the source object's key in the self list and applies handler to the matching entry; returns 1 on match, 0 otherwise.
GT_FUNCTION(0x08B40F28u, copy_record_matching_key, Word, (Game &game, Ptr<Object_08B40F28> self, Ptr<Object_08B3E788> handler)) {
    GT_FRAME(0x20u);
    const u32 source = self->source;
    const GuestResult key = call_virtual(game, source, 0x3Cu, {source});
    const u32 key_low = key.v0;
    const u32 key_high = key.v1;
    Ptr<Object_08B40F28_node> node = get_first_occupied_head(game, address_of(self->f8DC));
    while (node != 0u) {
        const Ptr<Object_08B40F28_entry> entry = node->entry;
        if (entry->key_low == key_low && entry->key_high == key_high) {
            copy_record_fields(game, handler, pointer_cast<Object_08B3E7FC_1>(entry));
            return 1u;
        }
        node = node->f8;
    }
    return 0u;
}

} // namespace gt::game
