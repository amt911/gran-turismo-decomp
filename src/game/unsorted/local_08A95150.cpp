// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Allocates 0x24 bytes, constructs with (0, arg, 0x10), stores the block on the stack and calls func_08A76AB4(out, slot).
GT_FUNCTION(0x08A95150u, func_08A95150, Word, (Game &game, u32 out, u32 arg)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x24u, 4u);
    func_08A94564(game, block, 0u, arg, 0x10u);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, out, frame.at(0u));
}

// Constructor: base func_08AD7CC0, vtable 0x08CD6EA0, member at +0x48 (func_08C3E0BC), two empty id pairs (+0x54..+0x60)
// linked from +0x4 / +0x14, 32 cleared slots (bytes +0x64.., words +0x84.. = -1), scale +0x104 = 1; returns self+0x80.
GT_FUNCTION(0x08AD5B80u, func_08AD5B80, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AD7CC0(game, self);
    put(game, self, 0x08CD6EA0u);
    func_08C3E0BC(game, self + 72u, self);
    put8(game, self + 268u, 0u);
    for (u32 k = 0u; k < 2u; ++k) {
        put(game, self + 84u + 8u * k, 0xFFFFFFFFu);
        put(game, self + 88u + 8u * k, 0xFFFFFFFFu);
        put(game, self + 16u * k + 4u, self + 84u + 8u * k);
    }
    for (u32 j = 0u; j < 32u; ++j) {
        put8(game, self + 100u + j, 0u);
        put(game, self + 132u + 4u * j, 0xFFFFFFFFu);
    }
    put_float(game, self + 260u, 1.0f);
    put(game, self + 264u, 0u);
    return self + 0x80u;
}

// Merges the sorted ranges of 8-byte {object, order} elements [first, first_end) and [second, second_end) into out, by the
// signed key at object+0x134 and then the order word, the first range winning ties. Returns the end of the output.
GT_FUNCTION(0x08BF9F3Cu, func_08BF9F3C, Word, (Game &game, u32 first, u32 first_end, u32 second, u32 second_end, u32 out)) {
    if (second != second_end) {
        // The merge loop sits before this entry point and comes back here for its end test.
        low_word_before(game, first_end - first);
        return call_address(game, 0x08BF9ED4u, {first, first_end, second, second_end, out}).v0;
    }
    for (s32 count = static_cast<s32>(first_end - first) >> 3; count > 0; --count) {
        const u32 low = word(game, first);
        const u32 high = word(game, first + 4u);
        put(game, out, low);
        put(game, out + 4u, high);
        first += 8u;
        out += 8u;
    }
    for (s32 count = static_cast<s32>(second_end - second) >> 3; count > 0; --count) {
        const u32 low = word(game, second);
        const u32 high = word(game, second + 4u);
        put(game, out, low);
        put(game, out + 4u, high);
        second += 8u;
        out += 8u;
    }
    return out;
}

// When value is -1, calls 0x08B7807C(word at object+0x20) and returns 0 if its result is 0, else value; otherwise
// tail-calls 0x08B7A340(value, word at object+0x20) with v0 = -1.
GT_FUNCTION(0x08C6F660u, func_08C6F660, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    if (value != 0xFFFFFFFFu) {
        frame.close();
        low_word_before(game, 0xFFFFFFFFu);
        return func_08B7A340(game, value, word(game, object + 0x20u));
    }
    const u32 result = func_08B7807C(game, word(game, object + 0x20u));
    return result == 0u ? 0u : value;
}

} // namespace gt::game
