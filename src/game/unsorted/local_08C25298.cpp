// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08C026FC, 0x08C25298 and 0x08C30A6C (a0 = first, a1 = end, a2 = destination): every element of [a0, a1) — `stride`
// bytes each — is handed to `release` as (destination, element) when the destination is not null, both pointers advancing
// together. v0 ends as the advanced destination (a2 itself when the range is empty).
u32 copy_elements(Game &game, u32 begin, u32 end, u32 destination, u32 stride, u32 release) {
    Frame frame(game, 0x10u);
    if (begin != end) {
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

GT_FUNCTION(0x08C25298u, func_08C25298, Word, (Game &game, Ptr<Object_08808608> begin, Ptr<Object_08808608> end, Ptr<Object_08808608> destination)) {
    return copy_elements(game, begin, end, destination, 4u, 0x08A6972Cu);
}

} // namespace gt::game
