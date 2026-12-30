// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// A temporary at sp+4 is built, converted and split by 0x088D5D54 into the three halfwords at sp+8, sp+0xA and
// sp+0xC. For a2 > 0 the member's virtual at +0x3C answers, the answer replaces the halfword at `slot` and all three
// halves go to 0x088D5AC8 with the converted value; for a2 <= 0 the halfword at `slot` becomes a string, a0's string is
// assigned from it and the temporary released.
// reread_after_call: the asm reloads the halves at sp+0xA and sp+0xC (`lhu`) after the member's virtual call, so a
// callee that writes them is seen; the cached values are only right when nothing can write them in between.
u32 set_three_halves(Game &game, u32 output, u32 source, s32 mode, u32 other, unsigned slot, bool reread_after_call = false) {
    u32 halves[3]{};
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u16, local_A, 0xAu);
    GT_LOCAL(u16, local_C, 0xCu);
    GT_LOCAL(u32, temporary, 4u);  // s3
    mRaceParameter_holder_from(game, &temporary, source);
    const u32 object = temporary;  // s0
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08846E50(game, object);
    gt_core_holder_destroy(game, &temporary);
    const u32 first = frame.at(8u);
    RaceParameter_packet_timeouts(game, converted, first, &local_A, &local_C);
    halves[0] = static_cast<u16>(u16_at(game, first));
    halves[1] = static_cast<u16>(u16_at(game, (address_of(local_A))));
    halves[2] = static_cast<u16>(u16_at(game, (address_of(local_C))));
    if (mode > 0) {
        const u32 target = word(game, other);
        if (target == 0u) gt_core_null_object_check(game);
        ;  // `lw v1, 0(s0)` before the `jalr`: the callee starts with v1 = its vtable
        const u32 answer = call_pointer(game, word(game, word(game, target) + 0x3Cu), {target}).v0 & 0xFFFFu;
        put16(game, first + slot * 2u, answer);  // the store sits in the call's delay slot
        halves[slot] = answer;
        if (reread_after_call) {
            halves[1] = static_cast<u16>(u16_at(game, (address_of(local_A))));
            halves[2] = static_cast<u16>(u16_at(game, (address_of(local_C))));
        }
        return RaceParameter_set_packet_timeouts(game, converted, halves[0], halves[1], halves[2]);
    } else {
        adhoc_new_integer_object(game, address_of(local_0), halves[slot]);
        if (output != address_of(local_0)) gt_core_holder_reset(game, output, local_0);
        return gt_core_holder_destroy(game, &local_0);
    }
}

} // namespace

GT_FUNCTION(0x0884AD3Cu, MRaceParameter_packet_timeout_interval, Word, (Game &game, u32 output, u32 source, s32 mode, Ptr<Object_0884AD3C_3> other)) {
    return set_three_halves(game, output, source, mode, other, 0u, true);
}

} // namespace gt::game
