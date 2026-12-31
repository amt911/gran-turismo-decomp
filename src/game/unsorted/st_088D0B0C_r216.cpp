// Structured rewrites of functions from 088D0B0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D0B0C_r216 {

using namespace gt::game::structured;

} // namespace st_088D0B0C_r216
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088D0B0C_r216;

// Advances an animation clock: `object` (+0 current, +4 rate, +0x28 level, +0xC / +0x14 / +0x18 words, +0x24 / +0x27 bytes),
// `first` (a vector the frame fills), `context` (the animation state). Uses 0x088FAC80, 0x088FB000, 0x088FB144,
// 0x088FB028, 0x088FB17C and 0x088FB100; returns as the asm leaves v0.
GT_FUNCTION(0x088D0B0Cu, advance_track_position_and_count, Void, (Game &game, Ptr<Object_0888C228_1> object, u32 first, Ptr<Object_08898918_1> context)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_088FAC80, local_0, 0u);
    locate_point_on_track_pair(game, &local_0, context, first, object->current_position);
    const float value = local_0.track_position;
    if (value < 0.0f) return;
    object->current_position = value;
    const float clock = get_third_header_float(game, context);
    const s32 steps = signed_of(get_turn_orientation_2(game, pointer_cast<Object_088FB144>(context), clock, object->previous_position, object->current_position));
    bool advance = false;
    if (steps > 0) {
        const float rate = object->previous_position;
        const float level = get_first_header_float(game, pointer_cast<Object_088FB028>(context));
        advance = (level - 10.0f) <= rate;
    } else if (steps < 0) {
        advance = true;
    }
    if (advance) {
        const u32 count = static_cast<u32>(steps) + object->f18;
        object->f18 = count;
        const float clock_again = get_third_header_float(game, context);
        const float level = get_crossing_ratio_3(game, context, clock_again, object->previous_position, object->current_position);
        const u32 current = object->f18;
        const u32 stored = object->current_lap;
        object->tick_offset = level;
        const bool passed = signed_of(stored) < signed_of(current);
        if (passed) {
            const u32 held = object->is_flagged;
            if (held == 0u) {
                object->current_lap = current;
                object->f24 = 1u;
            }
            object->limit_position = 0.0f;
        }
    }
    const float limit = object->current_position;
    if (limit <= object->limit_position) return;
    const float reached = get_wrapped_difference_2(game, pointer_cast<Object_088FB100>(context), 0u, limit, object->previous_position);
    if (reached <= 0.0f) return;
    const u32 target = object->current_lap;
    const u32 current = object->f18;
    if (target != current) return;
    object->limit_position = object->current_position;
}

// (self, index): tail-calls 0x088E845C with slot `index` (0x2F8 bytes each) of the array at self + 0xC0.
GT_FUNCTION(0x088DAA64u, forward_slot_query, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const u32 offset = index * 0x2F8u;
    return func_088E845C(game, self->slot_table + offset);
}

// Walks the 0x2F8-byte slots of `object` (count from 0x088D9F80, asked every step) and sets up the trackers:
// kind 4 with a clear flag byte at word(object + 0x598) + index * 8 takes the slot over (0x088E8A44, virtual +0x98 on
// the 0x134 object, virtual +0x64 on the 0x148 object, tracker virtual +0x10 with 1); kind 3 with bytes slot + 0x2A2 and
// tracker + 9 set calls the tracker's virtual +0x10 with 0. Returns 0.
GT_FUNCTION(0x088DF63Cu, update_slot_trackers, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x20u);
    if (func_088D9E58(game, object) == 0u) {
        return;
    }
    if (word(game, object + 0x134u) == 0u) {
        return;
    }
    for (u32 index = 0u; signed_of(index) < signed_of(func_088D9F80(game, object)); ++index) {
        const Ptr<Object_088D9B9C_table> slots = object->slot_table;
        const Ptr<Object_088E7E94> slot = address_of(slots->entries[index]);
        const Ptr<Object_088DF63C_tracker> tracker = get_selected_slot_object(game, word(game, object + 0x14Cu), index);
        const u32 kind = get_effective_mode(game, slot);
        if (kind == 4u) {
            const Ptr<Object_088E4B6C_2> flag = object->entry_flags + index * 8u;
            if (flag->f0 == 0u) {
                set_mode(game, slot, 5u);
                const Ptr<Object_0888B208> first = word(game, object + 0x134u);
                call_virtual(game, first, 0x98u, {first, index, flag});
                flag->f0 = 1u;
                const Ptr<Object_08891080_2> second = word(game, object + 0x148u);
                call_virtual(game, second, 0x64u, {second, index, flag});
                call_virtual(game, tracker, 0x10u, {tracker, 1u});
            }
        } else if (kind == 3u) {
            if (slot->mode_flag != 0u && tracker->f9 != 0u)
                call_virtual(game, tracker, 0x10u, {tracker, 0u, index * 8u});
        }
    }
}

// Forwards to the virtual at +0x84 of the object the holder points at, with the fourth argument masked to a byte; v0 holds
// the object's table when the target starts.
GT_FUNCTION(0x088E46F0u, func_088E46F0, Word, (Game &game, Ptr<Object_088DE24C_2> holder, u32 first, u32 second, u32 flag)) {
    const Ptr<Object_088EB410> object = holder->f0;
    const Ptr<Object_088E444C_table> table = object->method_table;
    const u32 target = table->f84;
    low_word_before(game, table);
    return call_address(game, target, {object, first, second, flag & 0xFFu}).v0;
}

} // namespace gt::game

