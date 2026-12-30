// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08C15F9C / 0x08C16084: copy 16-byte blocks from a0 up to a1 into a2 (the destination is advanced by 0x10 on every pass,
// and copied only when it is non-null, as the asm's first test leaves it). v0 = the final destination.
u32 copy_blocks(Game &game, u32 cur, u32 end, u32 dst) {
    u32 result = 0u;
    result = dst;
    if (cur == end) return result;
    u32 next;
    do {
        next = cur + 0x10u;
        if (dst != 0u) {
            for (u32 k = 0; k < 4u; ++k) put(game, dst + 4u * k, word(game, cur + 4u * k));
        }
        cur = next;
        dst += 0x10u;
    } while (next != end);
    return dst;
}

} // namespace

GT_FUNCTION(0x08C15F9Cu, copy_block_range, Word, (Game &game, Ptr<Object_08C15F9C> cur, u32 end, u32 dst)) {
    return copy_blocks(game, cur, end, dst);
}

GT_FUNCTION(0x08C16084u, copy_block_range_2, Word, (Game &game, Ptr<Object_08C15F9C> cur, Ptr<Object_08C15F9C> end, Ptr<Object_08C15F9C> dst)) {
    return copy_blocks(game, cur, end, dst);
}

} // namespace gt::game
