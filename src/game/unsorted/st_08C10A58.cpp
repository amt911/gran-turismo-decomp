// Structured rewrites of functions from 08C10A58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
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
GT_FUNCTION(0x08C10A58u, Class_08CCFFD8_get_indexed_color, Word, (Game &game, Ptr<Object_08C10A58> self, u32 destination, Ptr<Object_08C10A58_2> source, u32, u32 context)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 extra = get_held_integer(game, context);

    const u32 object = source->f0;
    const u32 first_code = self->first_code;
    const u32 first_member = self->first_member;
    const Ptr<Object_08C10A58_first_this> first_this = object + static_cast<u32>(signed_of(first_code) >> 1);
    u32 first_target = first_member;
    if ((first_code & 1u) != 0u) {
        const Ptr<Object_08C10A58_entry> entry = first_this->f0 + first_member;
        first_target = entry->f0;
        low_word_before(game, entry.address);
    }
    const u32 middle = call_address(game, first_target, {first_this, first_code, first_member, first_target}).v0;

    const u32 second_code = self->second_code;
    const Ptr<Object_08C10A58_second_this> second_this = middle + static_cast<u32>(signed_of(second_code) >> 1);
    u32 second_target;
    if ((second_code & 1u) != 0u) {
        const u32 offset = self->f1C;
        second_target = word(game, second_this->base + offset);
    } else {
        second_target = self->f1C;
    }
    const Ptr<Object_08C10A58_answer> answer = call_pointer(game, second_target, {second_this, extra}).v0;

    GT_LOCAL(Object_08BEFE64_1, local, 0x10u);
    copy_vec4_over_default_2(game, address_of(local), answer);
    local.color = answer->color;
    make_color_object(game, address_of(local_0), &local);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
