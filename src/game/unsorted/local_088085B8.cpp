// Functions that share the helpers of this file.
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


namespace gt::game {

using namespace structured;

namespace {

// Sends a value to a handle (request 0x03416102) and returns the call result; a failure sets 0x08D68CF8 to 7.
u32 send_value_636(Game &game, u32 handle, u32 value) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), value);
    low_word_before(game, value);
    const GuestResult answer = call_address(game, 0x08C7A828u, {handle, 0x03416102u, frame.at(0u), 4u, 0u, 0u});
    if (signed_of(answer.v0) < 0) put(game, 0x08D68CF8u, 7u);
    return answer.v0;
}

} // namespace

// Builds a temporary from the 64-bit value of *a1, makes the a0 result from it and releases it.
GT_FUNCTION(0x088085B8u, func_088085B8, Word, (Game &game, u32 self, Ptr<Object_088085B8_1> source)) {
    Frame frame(game, 0x20u);
    const u64 value = func_08931014(game, source->f0);
    adhoc_new_long_object(game, frame.at(0u), source, static_cast<u32>(value), static_cast<u32>(value >> 32));
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

// func_088085B8 with other constants:
GT_FUNCTION(0x08808640u, func_08808640, Word, (Game &game, u32 self, Ptr<Object_08808640_1> source)) {
    Frame frame(game, 0x20u);
    const u64 value = func_08930170(game, source->f0);
    adhoc_new_long_object(game, frame.at(0u), source, static_cast<u32>(value), static_cast<u32>(value >> 32));
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

// Creates a temporary object from source, looks up its conversion pair, assigns the result to destination,
// and releases both temporaries; returns what the last destroy left in v0.
GT_FUNCTION(0x0884BA94u, MRaceParameter_getHashCode, Word, (Game &game, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 slot = frame.at(4u);
    func_08847008(game, temporary, source);
    const u32 object = word(game, temporary);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D47F4> found = func_08846E50(game, object);
    const u64 value = func_088D47F4(game, found);
    const u32 low = static_cast<u32>(value);
    const u32 high = static_cast<u32>(value >> 32);
    adhoc_new_long_object(game, slot, source, low, high);
    if (destination != slot) gt_core_holder_reset(game, destination, word(game, slot));
    gt_core_holder_destroy(game, slot);
    return gt_core_holder_destroy(game, temporary);
}

// Element of the array at word(self + entry) with index word(self + 0x178) << 2 (entry = self + 12 * count + 0x160),
// after 0x089CE170: word(word(entry) + (result << 2)).
GT_FUNCTION(0x089CE1F4u, func_089CE1F4, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 count = self->fF0.f88;
    const Ptr<Object_089CE1F4_entry> entry = self + ((count << 4) - (count << 2) + 0x160u);
    low_word_before(game, count << 2);
    const u32 result = func_089CE170(game, self, static_cast<s32>(index));
    const Ptr<Object_089CE1F4_table> table = entry->f0 + (result << 2);
    return table->f0;
}

// Same as 089CE1F4 (a second registration of the same body).
GT_FUNCTION(0x089CEFE8u, func_089CEFE8, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 count = self->fF0.f88;
    const Ptr<Object_089CEFE8_entry> entry = self + ((count << 4) - (count << 2) + 0x160u);
    low_word_before(game, count << 2);
    const u32 result = func_089CE170(game, self, static_cast<s32>(index));
    const Ptr<Object_089CEFE8_table> table = entry->f0 + (result << 2);
    return table->f0;
}

// Clears the object's byte at +0xAC and its words +4..+0x28, resets it through 0x08B08450, and returns 1.
GT_FUNCTION(0x08B084A8u, func_08B084A8, Word, (Game &game, Ptr<Object_08B08450> self)) {
    Frame frame(game, 0x10u);
    self->fAC = 0u;
    for (u32 offset = 4u; offset < 0x2Cu; offset += 4u) put(game, self + offset, 0u);
    func_08B08450(game, self);
    return 1u;
}

// Sends the value 1 to the handle a0 (request 0x03416102); a failure sets the state 0x08D68CF8 to 7.
GT_FUNCTION(0x08B2D78Cu, func_08B2D78C, Word, (Game &game, u32 handle)) {
    return send_value_636(game, handle, 1u);
}

// Sends the value 2 to the handle a0 (request 0x03416102); a failure sets the state 0x08D68CF8 to 7.
GT_FUNCTION(0x08B2D7D8u, func_08B2D7D8, Word, (Game &game, u32 handle)) {
    return send_value_636(game, handle, 2u);
}

// Looks up the source object's key in the self list and applies handler to the matching entry; returns 1 on match, 0 otherwise.
GT_FUNCTION(0x08B40F28u, func_08B40F28, Word, (Game &game, Ptr<Object_08B40F28> self, Ptr<Object_08B3E788> handler)) {
    Frame frame(game, 0x20u);
    const u32 source = self->fB0;
    const GuestResult key = call_virtual(game, source, 0x3Cu, {source});
    const u32 key_low = key.v0;
    const u32 key_high = key.v1;
    Ptr<Object_08B40F28_node> node = func_08B3F360(game, address_of(self->f8DC));
    while (node != 0u) {
        const Ptr<Object_08B40F28_entry> entry = node->f0;
        if (entry->f38 == key_low && entry->f3C == key_high) {
            func_08B3E7FC(game, handler, pointer_cast<Object_08B3E7FC_1>(entry));
            return 1u;
        }
        node = node->f8;
    }
    return 0u;
}

} // namespace gt::game
