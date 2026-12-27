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

// 0x088D5AC8 (a0 = holder, a1-a3 = three 16-bit values): each value is byte-swapped into the word the holder points at, at
// +0x30, +0x32 and +0x34 (the word is reloaded before each store, so a store that changes it is seen); v0 = the last word.
GT_FUNCTION(0x088D5AC8u, RaceParameter_set_packet_timeouts, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 a1, u32 a2, u32 a3)) {
    const u32 first = swap_half_bytes(a1 & 0xFFFFu);
    const u32 second = swap_half_bytes(a2 & 0xFFFFu);
    const u32 third = swap_half_bytes(a3 & 0xFFFFu);
    self->f0->f30 = first;
    self->f0->f32 = second;
    const Ptr<Object_088D5AA8_result> holder = self->f0;
    holder->f34 = third;
    return holder;
}

// 0x088D5D54 (a0 = holder, a1-a3 = three outputs): the halfwords at +0x30, +0x32 and +0x34 of the word the holder points at
// are byte-swapped out to a1, a2 and a3; v0 = the last one.
GT_FUNCTION(0x088D5D54u, RaceParameter_packet_timeouts, Void, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<u16> a1, Ptr<u16> a2, Ptr<u16> a3)) {
    u32 answer = 0u;
    *a1 = swap_half_bytes(self->f0->f30);
    *a2 = swap_half_bytes(self->f0->f32);
    answer = swap_half_bytes(self->f0->f34);
    *a3 = answer;
}

} // namespace gt::game
