// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The shared body of 0x08B895E0 / 0x08C0DBBC (a0 = container with an end pointer at +4, a1 = destination, a2 = source):
// copies whole 0x20-byte elements of [source, word(a0+4)) (each copied through `element_copy` with its +0x10 word, and
// only when the two addresses differ), finishes the range through `finish` and shrinks the container's size by the
// copied byte count with the low five bits cleared. v0 = a1.
void copy_elements_and_shrink(Game &game, u32 self, u32 destination, u32 source, u32 element_copy, u32 finish) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(word(game, self + 4u) - source) >> 5;
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 index = 0; index < count; ++index) {
            if (from != out) {
                call_address(game, element_copy, {out, from});
                put(game, out + 0x10u, word(game, from + 0x10u));
            }
            from += 0x20u;
            out += 0x20u;
        }
    }
    call_address(game, finish, {out, word(game, self + 4u), frame.at(0u)});
    put(game, self + 4u, word(game, self + 4u) - ((source - destination) & ~31u));
}

} // namespace

// 0x212 (0x08B895E0) and 0x212 (0x08C0DBBC): the 0x20-byte element twin of 0x08C122C8.
GT_FUNCTION(0x08C0DBBCu, erase_vector4_element_range_2, Void, (Game &game, Ptr<Object_08C0DBBC> self, Ptr<Object_08C0DBBC_1> destination, Ptr<Object_08BE6028> source)) {
    copy_elements_and_shrink(game, self, destination, source, 0x089641C4u, 0x08C0D870u);
}

} // namespace gt::game
