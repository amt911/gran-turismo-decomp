// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 copy_element(Game &game, u32 destination, u32 source) {
    constexpr u32 kElementBytes = 0x30u;
    u32 first_of_round = 0u;
    for (u32 offset = 0u; offset != kElementBytes; offset += 0x10u) {
        const u32 w0 = word(game, source + offset);
        const u32 w1 = word(game, source + offset + 4u);
        const u32 w2 = word(game, source + offset + 8u);
        const u32 w3 = word(game, source + offset + 0xCu);
        first_of_round = w0;
        put(game, destination + offset, w0);
        put(game, destination + offset + 4u, w1);
        put(game, destination + offset + 8u, w2);
        put(game, destination + offset + 0xCu, w3);
    }
    return first_of_round;
}

} // namespace

GT_FUNCTION(0x0896108Cu, insert_sorted_by_float, Word, (Game &game, Ptr<Object_0896108C> self, Ptr<Object_0896108C_1> source)) {
    const s32 count = static_cast<s32>(self->count);
    const Ptr<Object_088A7F1C_holder> begin = self->items;

    if (count == 0) {
        copy_element(game, begin->f0[0u], source);
        self->fC = 1u;
        self->count = 1u;
        return 1u;
    }

    const Ptr<u32> end = address_of(begin->f0[count]);
    // The first element whose float is above the new one's. position == end when there is none; a count whose byte size
    // wraps the address (end <= begin) never enters the walk and leaves position at begin, as the original does.
    Ptr<Object_088A7F1C_table> first = 0u;
    Ptr<Object_088A7F1C_holder> position = begin;
    bool found = false;
    if (begin < end) {
        first = begin->f0[0u];  // the original loads it in the delay slot of the jump into the walk
        const float wanted = source->fC;
        if (wanted < first->sort_key) {
            found = true;
        } else {
            for (position = begin + 4u; position < end; ++position) {
                if (wanted < float_at(game, position->f0[0u] + 0xCu)) {
                    found = true;
                    break;
                }
            }
        }
    }

    const bool room = count < static_cast<s32>(self->capacity);

    if (room) {
        // Found: the free element is the pointer past the live ones (word(end)) and [position, end) shifts up one slot;
        // not found: it is the pointer at position.
        const u32 free_element = word(game, found ? end.address : position.address);
        if (found) {
            for (Ptr<u32> at = end; at != position; --at) *at = word(game, at - 4u);
            position->f0[0u] = free_element;
        }
        copy_element(game, free_element, source);
        const u32 next = static_cast<u32>(count) + 1u;
        self->fC = next;
        self->count = next;
        return next;
    }

    if (found && position == begin) {
        return 0u;
    }

    // Full: [begin, position - 4) shifts down, the old first pointer lands at position - 4 and takes the element.
    if (!found) first = begin->f0[0u];
    const Ptr<Object_0896108C_last> last = position - 4u;
    for (Ptr<Object_088A7F1C_holder> at = begin; at != last; ++at) at->f0[0u] = word(game, at + 4u);
    last->next = first;
    return copy_element(game, first, source);
}

} // namespace gt::game
