// Functions that share the helpers of this file.
#include "gt/globals/08CC3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies count elements of 0xAC bytes from source to first (unaligned-safe), skipping null elements.
void construct_element_array(Game &game, u32 first, u32 count, u32 source) {
    if (count == 0u) return;
    u32 element = first;
    for (u32 index = 0u; index != count; ++index, element += 0xACu) {
        if (element == 0u) continue;
        const bool unaligned = ((source | element) & 3u) != 0u;
        for (u32 offset = 0u; offset <= 0xA0u; offset += 4u) {
            const u32 value = word(game, source + offset);
            if (unaligned) {
                for (u32 byte = 0u; byte < 4u; ++byte) put8(game, element + offset + byte, value >> (8u * byte));
            } else {
                put(game, element + offset, value);
            }
        }
        put(game, element + 0xA4u, methods_08CC3528);
        put(game, element + 0xA8u, word(game, source + 0xA8u));
    }
}

} // namespace

// Copies count elements (0xAC bytes each) from source to first, skipping null destinations.
GT_FUNCTION(0x08BAACA0u, construct_record_copies, Void, (Game &game, Ptr<Object_08BAA4E0_1> first, u32 count, Ptr<Object_08BAACA0_2> source)) {
    construct_element_array(game, first, count, source);
}

// Copies count elements (0xAC bytes each) from source to first, skipping null destinations.
GT_FUNCTION(0x08BAAEF0u, construct_record_copies_skip_null, Void, (Game &game, Ptr<Object_08BAA4E0> first, u32 count, Ptr<Object_08BAACA0_2> source)) {
    construct_element_array(game, first, count, source);
}

} // namespace gt::game
