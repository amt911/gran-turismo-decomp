// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 copy_element(Runtime &rt, u32 destination, u32 source) {
    constexpr u32 kElementBytes = 0x30u;
    u32 first_of_round = 0u;
    for (u32 offset = 0u; offset != kElementBytes; offset += 0x10u) {
        const u32 w0 = word(rt, source + offset), w1 = word(rt, source + offset + 4u);
        const u32 w2 = word(rt, source + offset + 8u), w3 = word(rt, source + offset + 0xCu);
        first_of_round = w0;
        put(rt, destination + offset, w0);
        put(rt, destination + offset + 4u, w1);
        put(rt, destination + offset + 8u, w2);
        put(rt, destination + offset + 0xCu, w3);
    }
    return first_of_round;
}

} // namespace

GT_FUNCTION(0x0896108Cu, func_0896108C, Word, (Game &game, u32 self, u32 source)) {
    const s32 count = static_cast<s32>(word(game, self + 8u));
    const u32 begin = word(game, self);

    if (count == 0) {
        copy_element(game, word(game, begin), source);
        put(game, self + 0xCu, 1u);
        put(game, self + 8u, 1u);
        return 1u;
    }

    const u32 end = begin + (static_cast<u32>(count) << 2);
    // The first element whose float is above the new one's. position == end when there is none; a count whose byte size
    // wraps the address (end <= begin) never enters the walk and leaves position at begin, as the original does.
    u32 first = 0u;
    u32 position = begin;
    bool found = false;
    if (begin < end) {
        first = word(game, begin);  // the original loads it in the delay slot of the jump into the walk
        const float wanted = float_at(game, source + 0xCu);
        if (wanted < float_at(game, first + 0xCu)) {
            found = true;
        } else {
            for (position = begin + 4u; position < end; position += 4u) {
                if (wanted < float_at(game, word(game, position) + 0xCu)) {
                    found = true;
                    break;
                }
            }
        }
    }

    const bool room = count < static_cast<s32>(word(game, self + 4u));

    if (room) {
        // Found: the free element is the pointer past the live ones (word(end)) and [position, end) shifts up one slot;
        // not found: it is the pointer at position.
        const u32 free_element = word(game, found ? end : position);
        if (found) {
            for (u32 at = end; at != position; at -= 4u) put(game, at, word(game, at - 4u));
            put(game, position, free_element);
        }
        copy_element(game, free_element, source);
        const u32 next = static_cast<u32>(count) + 1u;
        put(game, self + 0xCu, next);
        put(game, self + 8u, next);
        return next;
    }

    if (found && position == begin) {
        return 0u;
    }

    // Full: [begin, position - 4) shifts down, the old first pointer lands at position - 4 and takes the element.
    if (!found) first = word(game, begin);
    const u32 last = position - 4u;
    for (u32 at = begin; at != last; at += 4u) put(game, at, word(game, at + 4u));
    put(game, last, first);
    return copy_element(game, first, source);
}

} // namespace gt::game
