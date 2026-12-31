// Functions that share the helpers of this file.
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 swap_half_bytes(u32 value) {
    return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
}

} // namespace

// Each of the three 16-bit values is byte-swapped into the object the holder points at, at +0x30, +0x32 and +0x34 (the pointer is
// reloaded before each store, so a store that changes it is seen); answers that pointer as read for the last store.
GT_FUNCTION(0x088D5AC8u, RaceParameter_set_packet_timeouts, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 first, u32 second, u32 third)) {
    const u32 low = swap_half_bytes(first & 0xFFFFu);
    const u32 middle = swap_half_bytes(second & 0xFFFFu);
    const u32 high = swap_half_bytes(third & 0xFFFFu);
    self->inner->f30 = low;
    self->inner->f32 = middle;
    const Ptr<Object_088D5AA8_result> target = self->inner;
    target->packet_timeout_high = high;
    return target;
}

// The halfwords at +0x30, +0x32 and +0x34 of the object the holder points at are byte-swapped out to the three outputs.
GT_FUNCTION(0x088D5D54u, RaceParameter_packet_timeouts, Void, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<u16> first, Ptr<u16> second, Ptr<u16> third)) {
    *first = swap_half_bytes(self->inner->f30);
    *second = swap_half_bytes(self->inner->f32);
    *third = swap_half_bytes(self->inner->packet_timeout_high);
}

} // namespace gt::game
