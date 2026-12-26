// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Runs the shared side-effect sequence on an object and a value, selecting one of two paths.
void side_effect_sequence(Game &game, u32 self, u32 value, u32 selector) {
    Frame frame(game, 0x30u);
    const u32 temporary = frame.at(4u);
    func_08AB85F0(game, temporary, value);
    func_08AB856C(game, temporary);
    const u32 number = func_08AB856C(game, temporary);
    func_088757EC(game, self, number);
    func_08876188(game, self, value, selector, 0u);
    const u32 word_at = word(game, temporary);
    if (word_at - 0xCu != 0x08D75298u) {
        const u32 status = func_08B60804(game, word_at - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) {
            func_08B93554(game, word_at - 0xCu);
        }
    }
}

} // namespace

// Runs the side-effect sequence with selector 0.
GT_FUNCTION(0x08878A18u, func_08878A18, Void, (Game &game, u32 self, u32 value)) {
    side_effect_sequence(game, self, value, 0u);
}

// Runs the side-effect sequence with selector 1.
GT_FUNCTION(0x08878AC0u, func_08878AC0, Void, (Game &game, u32 self, u32 value)) {
    side_effect_sequence(game, self, value, 1u);
}

// Calls a member through a possibly adjusted this pointer, then releases the block at +0x2C.
GT_FUNCTION(0x08BAF064u, func_08BAF064, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 block = word(game, self + 0x2Cu);
    if (block != 0u) retain_block(game, block);
    const u32 adjustment = word(game, self + 0x34u);
    const u32 base = word(game, self + 0x28u);
    const u32 this_pointer = base + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
    u32 function = word(game, self + 0x30u);
    if ((adjustment & 1u) != 0u) {
        function = word(game, word(game, this_pointer) + function);
        low_word_before(game, this_pointer);
    } else {
        low_word_before(game, 0u);
    }
    call_address(game, function, {this_pointer});
    u32 result = u8_at(game, self + 0xEu);
    if (result == 0u) {
        result = func_08AC05F4(game, self);
        put(game, self + 8u, 0u);
    }
    if (block != 0u) {
        if (!count_down(game, block + 4u)) return 1u;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return 1u;
        frame.close();
        return call_virtual(game, block, 0xCu, {block}).v0;
    }
    return result;
}

} // namespace gt::game
