// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08C026FC, 0x08C121C8, 0x08C25298, 0x08C2DC4C and 0x08C30A6C (a0 = first, a1 = end, a2 = destination): every element of
// [a0, a1) — `stride` bytes each — is handed to `release` as (destination, element) when the destination is not null, both
// pointers advancing together. v0 ends as the advanced destination (a2 when the range is empty).
u32 copy_elements(Game &game, u32 begin, u32 end, u32 destination, u32 stride, u32 release) {
    if (begin != end) {
        GT_FRAME(0x10u);
        u32 source = begin;
        do {
            if (destination != 0u) call_address(game, release, {destination, source});
            source += stride;
            destination += stride;
        } while (source != end);
    }
    return destination;
}

} // namespace

GT_FUNCTION(0x08C2DC4Cu, copy_holder_range_into_h, Word, (Game &game, Ptr<u8> begin, u32 end, u32 destination)) {
    return copy_elements(game, begin, end, destination, 4u, 0x08A76ABCu);
}

} // namespace gt::game
