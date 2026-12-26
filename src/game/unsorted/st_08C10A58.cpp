// Structured rewrites of functions from 08C10A58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Chains two pointer-to-member calls (self+0x14 on *source, then self+0x1C on its answer) and builds a holder from the
// result and its word +0x10, which is stored into destination. context (t0) goes to 0x08AA2A30, whose value feeds the second call.
GT_FUNCTION(0x08C10A58u, func_08C10A58, Word, (Game &game, u32 self, u32 destination, u32 source, u32, u32 a4)) {
    Frame frame(game, 0x50u);
    const u32 extra = func_08AA2A30(game, a4);

    const u32 object = word(game, source);
    const u32 first_code = word(game, self + 0x18u);
    const u32 first_member = word(game, self + 0x14u);
    const u32 first_this = object + static_cast<u32>(signed_of(first_code) >> 1);
    u32 first_target = first_member;
    if ((first_code & 1u) != 0u) {
        const u32 entry = word(game, first_this) + first_member;
        first_target = word(game, entry);
    }
    const u32 middle = call_address(game, first_target, {first_this, first_code, first_member, first_target}).v0;

    const u32 second_code = word(game, self + 0x20u);
    const u32 second_this = middle + static_cast<u32>(signed_of(second_code) >> 1);
    u32 second_target;
    if ((second_code & 1u) != 0u) {
        const u32 offset = word(game, self + 0x1Cu);
        second_target = word(game, word(game, second_this) + offset);
    } else {
        second_target = word(game, self + 0x1Cu);
    }
    const u32 answer = call_pointer(game, second_target, {second_this, extra}).v0;

    const u32 local = frame.at(0x10u);
    func_0896418C(game, local, answer);
    put(game, frame.at(0x20u), word(game, answer + 0x10u));
    func_08BEFE64(game, frame.at(0u), local);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
