// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Runs the member-function callback of `object` (this adjustment and flags at +0x34, base at +0x28, function at +0x30) while
// holding its shared block (+0x2C), then finishes the object unless +0xE is set, and drops the hold.
u32 run_callback_r515(Game &game, u32 object) {
    u32 left = 1u;
    u32 dying = 0u;
    {
        GT_FRAME(0x10u);
        const u32 block = word(game, object + 0x2Cu);
        retain_block(game, block);
        const u32 flags = word(game, object + 0x34u);
        const u32 base = word(game, object + 0x28u);
        const u32 adjusted = base + static_cast<u32>(signed_of(flags) >> 1);
        u32 function = word(game, object + 0x30u);
        if ((flags & 1u) != 0u) {
            function = word(game, word(game, adjusted) + function);
            low_word_before(game, adjusted);
        } else {
            low_word_before(game, 0u);
        }
        call_address(game, function, {adjusted, flags, base});
        u32 kept = u8_at(game, object + 0xEu);
        if (kept == 0u) {
            kept = clear_child_four_words(game, object);
            put(game, object + 8u, 0u);
        }
        if (block == 0u) return kept;
        if (count_down(game, block + 4u)) {
            call_virtual(game, block, 8u, {block});
            if (count_down(game, block + 8u)) dying = block;
        }
    }
    if (dying != 0u) {
        const u32 table = word(game, dying);
        low_word_before(game, table);
        left = call_address(game, word(game, table + 0xCu), {dying}).v0;
    }
    return left;
}

} // namespace

// Runs the member-function callback of `object` under a hold of its shared block, then finishes it unless +0xE is set.
GT_FUNCTION(0x08BBFF84u, run_held_callback, Word, (Game &game, Ptr<Object_088AFBA4> object)) {
    return run_callback_r515(game, object);
}

// Runs the member-function callback of `object` under a hold of its shared block, then finishes it unless +0xE is set.
GT_FUNCTION(0x08BE0EB8u, run_held_callback_2, Word, (Game &game, Ptr<Object_088AFBA4> object)) {
    return run_callback_r515(game, object);
}

} // namespace gt::game
