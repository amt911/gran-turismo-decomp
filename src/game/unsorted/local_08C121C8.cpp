// Functions that share the helpers of this file.
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08C026FC, 0x08C121C8, 0x08C25298, 0x08C2DC4C and 0x08C30A6C (a0 = first, a1 = end, a2 = destination): every element of
// [a0, a1) — `stride` bytes each — is handed to `release` as (destination, element) when the destination is not null, both
// pointers advancing together. v0 ends as the advanced destination (a2 when the range is empty).
void copy_elements(Game &game, u32 begin, u32 end, u32 destination, u32 stride, u32 release) {
    if (begin != end) {
        Frame frame(game, 0x10u);
        u32 source = begin;
        do {
            if (destination != 0u) call_address(game, release, {destination, source});
            source += stride;
            destination += stride;
        } while (source != end);
    }
}

} // namespace

GT_FUNCTION(0x08C121C8u, func_08C121C8, Void, (Game &game, u32 begin, u32 end, u32 destination)) {
    copy_elements(game, begin, end, destination, 0x10u, 0x089FA280u);
}

} // namespace gt::game
