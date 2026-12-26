// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 vcall(Game &game, u32 object, u32 slot) {
    const u32 target = word(game, word(game, object) + slot);
    return call_pointer(game, target, {object}).v0;
}

u32 add_word(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

} // namespace

GT_FUNCTION(0x08911A20u, func_08911A20, Word, (Game &game, u32 src, u32 dst)) {
    u32 result = 0u;
    u32 v0 = 0u;
    u32 s0 = 0u;
    bool tail = false;
    {
        Frame frame(game, 0x10u);
        const u32 p1 = word(game, src);
        s0 = word(game, src + 4u);
        if (s0 != 0u) add_word(game, s0 + 4u, 1u);
        const u32 old = word(game, dst + 4u);
        v0 = old;
        put(game, dst, p1);
        const u32 s2 = dst + 4u;
        if (s0 != old) {
            if (s0 != 0u) {
                add_word(game, s0 + 4u, 1u);
                v0 = 1u;
            }
            const u32 s1 = word(game, s2);
            if (s1 != 0u) {
                const u32 old1 = add_word(game, s1 + 4u, 0xFFFFFFFFu);
                v0 = 1u;
                if (old1 == 1u) {
                    v0 = vcall(game, s1, 8u);
                    const u32 old2 = add_word(game, s1 + 8u, 0xFFFFFFFFu);
                    v0 = 1u;
                    if (old2 == 1u) v0 = vcall(game, s1, 0xCu);
                }
            }
            put(game, s2, s0);
        }
        if (s0 != 0u) {
            const u32 old3 = add_word(game, s0 + 4u, 0xFFFFFFFFu);
            v0 = 1u;
            if (old3 == 1u) {
                v0 = vcall(game, s0, 8u);
                const u32 old4 = add_word(game, s0 + 8u, 0xFFFFFFFFu);
                v0 = 1u;
                tail = (old4 == 1u);
            }
        }
        low_word_before(game, v0); result = v0;
    }
    if (tail) return call_address(game, word(game, word(game, s0) + 0xCu), {s0}).v0;
    return result;
}

} // namespace gt::game
