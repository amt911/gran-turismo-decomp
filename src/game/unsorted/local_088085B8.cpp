// Functions that share the helpers of this file.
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
GT_FUNCTION(0x088085B8u, func_088085B8, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u64 value = func_08931014(game, word(game, source));
    adhoc_new_long_object(game, frame.at(0u), source, static_cast<u32>(value), static_cast<u32>(value >> 32));
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

// func_088085B8 with other constants:
GT_FUNCTION(0x08808640u, func_08808640, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u64 value = func_08930170(game, word(game, source));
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
    const u32 found = func_08846E50(game, object);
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
GT_FUNCTION(0x089CE1F4u, func_089CE1F4, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 count = word(game, self + 0x178u);
    const u32 entry = self + ((count << 4) - (count << 2) + 0x160u);
    low_word_before(game, count << 2);
    const u32 result = func_089CE170(game, self, static_cast<s32>(index));
    const u32 table = word(game, entry) + (result << 2);
    return word(game, table);
}

// Same as 089CE1F4 (a second registration of the same body).
GT_FUNCTION(0x089CEFE8u, func_089CEFE8, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 count = word(game, self + 0x178u);
    const u32 entry = self + ((count << 4) - (count << 2) + 0x160u);
    low_word_before(game, count << 2);
    const u32 result = func_089CE170(game, self, static_cast<s32>(index));
    const u32 table = word(game, entry) + (result << 2);
    return word(game, table);
}

// Clears the object's byte at +0xAC and its words +4..+0x28, resets it through 0x08B08450, and returns 1.
GT_FUNCTION(0x08B084A8u, func_08B084A8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put8(game, self + 0xACu, 0u);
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
GT_FUNCTION(0x08B40F28u, func_08B40F28, Word, (Game &game, u32 self, u32 handler)) {
    Frame frame(game, 0x20u);
    const u32 source = word(game, self + 0xB0u);
    const GuestResult key = call_virtual(game, source, 0x3Cu, {source});
    const u32 key_low = key.v0;
    const u32 key_high = key.v1;
    u32 node = func_08B3F360(game, self + 0x8DCu);
    while (node != 0u) {
        const u32 entry = word(game, node);
        if (word(game, entry + 0x38u) == key_low && word(game, entry + 0x3Cu) == key_high) {
            func_08B3E7FC(game, handler, entry);
            return 1u;
        }
        node = word(game, node + 8u);
    }
    return 0u;
}

} // namespace gt::game
