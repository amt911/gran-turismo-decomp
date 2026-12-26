// Functions that share the helpers of this file.
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// 0x08ADE3A8 (a0 = output array, a1 = argument, a2 = flag): walks the list that starts at the global 0x08D4067C (skipped when
// its +8 is negative) through +4, and for each node whose +0x8B has bit 1 clear (and, when a2 == 0, whose signed byte +0xE9
// is <= 0) with a nonzero +0x94, calls the selector (0x08AD8AF0 or 0x08AD8A84, by 0x08AD8BD0(a1) != 0) with (a1, +0x94);
// a nonzero result stores the node in the output array. v0 = the number of stored nodes.
GT_FUNCTION(0x08ADE3A8u, func_08ADE3A8, Word, (Game &game, u32 out, u32 arg, u32 flag)) {
    Frame frame(game, 0x20u);
    const u32 selector = func_08AD8BD0(game, arg) != 0u ? 0x08AD8AF0u : 0x08AD8A84u;
    const u32 head = word(game, 0x08D4067Cu);
    u32 node = static_cast<s32>(word(game, head + 0x8u)) < 0 ? 0u : head;
    u32 count = 0u;
    u32 dest = out;
    if (node != 0u) {
        do {
            if ((u8_at(game, node + 0x8Bu) & 2u) == 0u) {
                bool test = true;
                if (flag == 0u) test = static_cast<s32>(sext(u8_at(game, node + 0xE9u), 8)) <= 0;
                if (test) {
                    const u32 hook = word(game, node + 0x94u);
                    if (hook != 0u && call_address(game, selector, {arg, hook}).v0 != 0u) {
                        put(game, dest, node);
                        dest += 4u;
                        count += 1u;
                    }
                }
            }
            const u32 next = word(game, node + 0x4u);
            node = static_cast<s32>(word(game, next + 0x8u)) < 0 ? 0u : next;
        } while (node != 0u);
    }
    return count;
}

} // namespace gt::game
