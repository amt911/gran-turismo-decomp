// Structured rewrites of functions from 088F8BAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Asks the two objects of each of the four slots of self (virtual +0x24) and returns how many answered yes; the first
// `limit` of them are stored in the array `out`, when there is one. A set bit of the mask at self + 0x2C skips a slot.
GT_FUNCTION(0x088F8BACu, collect_answered_slot_objects, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<u32> out, u32 max_count)) {
    GT_FRAME(0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                        {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    put(game, frame.at(0x0u), max_count);
    put(game, frame.at(0x4u), self + 0x2Cu);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<u32> mask = word(game, frame.at(0x4u));
        if ((mask[index >> 5] >> (index & 31u)) & 1u) continue;
        Ptr<u32> destination = address_of(out[count]);
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(game, self + index * 8u + 4u + side * 4u);
            if (object == 0u || call_virtual(game, object, 0x24u, {object}).v0 == 0u) continue;
            const s32 limit = s32_at(game, frame.at(0x0u));
            if (out != 0u && signed_of(count) < limit) *destination = object;
            ++count;
            ++destination;
        }
    }
    return count;
}

// Collects into the array `out` (at most `limit`) the objects of the four slots of self that accept `subject` (virtual
// +0x28); returns how many. A set bit of the mask at self + 0x2C skips a slot.
GT_FUNCTION(0x088F8EE8u, collect_accepting_objects, Word, (Game &game, u32 self, u32 subject, u32 value, u32 max_count)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                        {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    local_0 = value;
    put(game, frame.at(0x4u), max_count);
    put(game, frame.at(0x8u), self + 0x2Cu);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<u32> mask = word(game, frame.at(0x8u));
        if ((mask[index >> 5] >> (index & 31u)) & 1u) continue;
        Ptr<u32> destination = local_0 + count * 4u;
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(game, self + index * 8u + 4u + side * 4u);
            if (object == 0u || call_virtual(game, object, 0x28u, {object, subject}).v0 == 0u) continue;
            const s32 limit = s32_at(game, frame.at(0x4u));
            if (signed_of(count) >= limit) continue;
            *destination = object;
            ++count;
            ++destination;
        }
    }
    return count;
}

// Copies the two words at `from` (any alignment) to self + 0x24 and self + 0x28, one after the other; v0 = from + 8.
GT_FUNCTION(0x088F9420u, set_selection_bytes, Word, (Game &game, Ptr<Object_088988B4> self, u32 from)) {
    const u32 first = unaligned_word(game, from);
    put_unaligned(game, self + 0x24u, first);
    const u32 second = unaligned_word(game, from + 4u);
    put_unaligned(game, self + 0x28u, second);
    return from + 8u;
}

} // namespace gt::game
