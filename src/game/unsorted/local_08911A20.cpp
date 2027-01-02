// Functions that share the helpers of this file.
#include "gt/types/0891.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 vcall(Game &game, u32 object, u32 slot) {
    const u32 target = word(game, word(game, object) + slot);
    return call_pointer(game, target, {object}).v0;
}

u32 add_word(Game &game, u32 address, u32 delta) {
    const u32 old = word(game, address);
    put(game, address, old + delta);
    return old;
}

} // namespace

// `dst` = `src`, a shared-pointer assignment
GT_FUNCTION(0x08911A20u, assign_shared_pointer_refcount, Word, (Game &game, Ptr<Object_08911A20> src, Ptr<Object_08911A20_1> dst)) {
    u32 result = 0u;
    Ptr<Object_08911A20_s0> block = 0u;
    bool destroy = false;
    {
        GT_FRAME(0x10u);
        const u32 pointer = src->f0;
        block = src->block;
        if (block != 0u) add_word(game, block + 4u, 1u);
        const u32 previous = dst->f4.previous_block;
        u32 last_word = previous;
        dst->f0 = pointer;
        const Ptr<Object_08911A20_s2> held = address_of(dst->f4);
        if (block != previous) {
            if (block != 0u) {
                add_word(game, block + 4u, 1u);
                last_word = 1u;
            }
            const Ptr<Object_08911A20_s0> previous_block = held->previous_block;
            if (previous_block != 0u) {
                const u32 uses = add_word(game, previous_block + 4u, 0xFFFFFFFFu);
                last_word = 1u;
                if (uses == 1u) {
                    last_word = vcall(game, previous_block, 8u);
                    const u32 weak_uses = add_word(game, previous_block + 8u, 0xFFFFFFFFu);
                    last_word = 1u;
                    if (weak_uses == 1u) last_word = vcall(game, previous_block, 0xCu);
                }
            }
            held->previous_block = block;
        }
        if (block != 0u) {
            const u32 own_uses = add_word(game, block + 4u, 0xFFFFFFFFu);
            last_word = 1u;
            if (own_uses == 1u) {
                last_word = vcall(game, block, 8u);
                const u32 own_weak_uses = add_word(game, block + 8u, 0xFFFFFFFFu);
                last_word = 1u;
                destroy = (own_weak_uses == 1u);
            }
        }
        low_word_before(game, last_word); result = last_word;
    }
    if (destroy) return call_slot(game, block, 0xCu, {block}).v0;
    return result;
}

} // namespace gt::game
