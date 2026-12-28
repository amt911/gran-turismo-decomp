// Functions that share the helpers of this file.
#include "gt/globals/08CA5.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Shape 1 (34 instructions, frame 0x20): `producer(frame+0)` leaves the object at frame+0; `getter(object)`'s word goes
// through 0x08A85B1C into the string at frame+4; the string is assigned to a0 unless a0 is that string; both released.
u32 string_of_getter(Game &game, u32 target, u32 a1, u32 producer, u32 getter, u32 message) {
    u32 kept_s0 = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, object_slot, 0u);
    GT_LOCAL(u32, string_slot, 4u);
    call_address(game, producer, {address_of(object_slot), a1});
      // the `bnez` delay slot
    kept_s0 = object_slot;
    if (kept_s0 == 0u) gt_core_null_object_check(game);
    const u32 value = call_address(game, getter, {kept_s0}).v0;
    adhoc_new_integer_object(game, address_of(string_slot), value);
    if (target != address_of(string_slot)) gt_core_holder_reset(game, target, string_slot);
    gt_core_holder_destroy(game, &string_slot);
    return gt_core_holder_destroy(game, &object_slot);
}

} // namespace

GT_FUNCTION(0x089C01E8u, MMovieFace_isSeek, Word, (Game &game, u32 target, u32 a1)) {
    return string_of_getter(game, target, a1, 0x089BEE4Cu, 0x089BF4FCu, text_08CA5EB4);
}

} // namespace gt::game
