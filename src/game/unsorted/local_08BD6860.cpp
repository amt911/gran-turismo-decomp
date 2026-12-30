// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Runs the bound method of the object once, holding its shared block (+0x2C) during the call; unless the byte at +0xE is set,
// it then calls clear_child_four_words and clears +8. The method is at +0x30 (a table offset when bit 0 of +0x34 is set), on +0x28.
static u32 run_once(Game &game, u32 object) {
    u32 block;
    u32 result;
    {
        GT_FRAME(0x10u);
        block = word(game, object + 0x2Cu);
        retain_block(game, block);
        const u32 adjust = word(game, object + 0x34u);
        const bool is_virtual = (adjust & 1u) != 0u;
        const u32 target = word(game, object + 0x28u);
        const u32 self = target + static_cast<u32>(signed_of(adjust) >> 1);
        u32 method;
        if (is_virtual) {
            const u32 table = word(game, self);
            method = word(game, table + word(game, object + 0x30u));
        } else {
            method = word(game, object + 0x30u);
        }
        low_word_before(game, is_virtual ? self : 0u);
        high_word_before(game, method);
        call_address(game, method, {self, adjust, target});
        result = u8_at(game, object + 0xEu);
        if (result == 0u) {
            result = clear_child_four_words(game, object);
            put(game, object + 8u, 0u);
        }
        if (block == 0u) return result;
        if (!count_down(game, block + 4u)) return 1u;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return 1u;
    }
    const u32 table = word(game, block);
    low_word_before(game, table);
    high_word_before(game, block + 8u);
    return call_address(game, word(game, table + 0xCu), {block}).v0;
}

} // namespace

// Runs the bound method of the object once (see run_once).
GT_FUNCTION(0x08BD6860u, run_bound_method_once, Word, (Game &game, Ptr<Object_088AFBA4> object)) {
    return run_once(game, object);
}

// Runs the bound method of the object once (see run_once).
GT_FUNCTION(0x08BD6E64u, run_bound_method_once_2, Word, (Game &game, Ptr<Object_088AFBA4> object)) {
    return run_once(game, object);
}

} // namespace gt::game
