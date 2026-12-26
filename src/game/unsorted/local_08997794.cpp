// Functions that share the helpers of this file.
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Walks the list given by func_08BF0BB0(0) (next node at +0xC): converts each node's name into two temporary strings on the
// frame, looks the name up in the tree at `self`, then releases both strings.
GT_FUNCTION(0x08997794u, func_08997794, Void, (Game &game, u32 self)) {
    constexpr u32 empty_string = 0x08D74FD0u;
    Frame frame(game, 0x50u);
    // Drops one reference of a string's cell (12 bytes before its text) and frees it at the last one.
    const auto release = [&](u32 text) {
        const u32 cell = text - 0xCu;
        if (cell == empty_string) return;
        const u32 references = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) func_08B8542C(game, cell);
    };
    func_08A02C2C(game, self);
    u32 node = func_08BF0BB0(game, 0u);
    while (node != 0u) {
        func_08B85EB8(game, frame.at(4u), word(game, node), frame.at(2u));
        func_08B88F44(game, frame.at(0x10u), frame.at(4u));
        put(game, frame.at(0x14u), node);
        const u64 found = func_08BE9D90(game, self, frame.at(0x10u));
        const u32 low = static_cast<u32>(found);
        const u32 high = static_cast<u32>(found >> 32);
        put(game, frame.at(0x24u), high);
        put(game, frame.at(0x8u), low);
        put8(game, frame.at(0xCu), high);
        put(game, frame.at(0x20u), low);
        release(word(game, frame.at(0x10u)));
        release(word(game, frame.at(4u)));
        node = word(game, node + 0xCu);
    }
}

// Equality of two objects of one class (1 equal, 0 at the first difference): slot 0x24 answers, words +0x18 and +0x1C, slot 0x114
// answers, the pointers at +0x24 (null when the word at pointer + 4 is zero), then words +0x28, +0x2C and +0x30.
GT_FUNCTION(0x089D5690u, func_089D5690, Word, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    const u32 first_kind = call_virtual(game, first, 0x24u, {first}).v0;
    const u32 second_kind = call_virtual(game, second, 0x24u, {second}).v0;
    if (first_kind != second_kind) return 0u;
    if (word(game, first + 0x18u) != word(game, second + 0x18u)) return 0u;
    if (word(game, first + 0x1Cu) != word(game, second + 0x1Cu)) return 0u;
    const u32 first_answer = call_virtual(game, first, 0x114u, {first}).v0;
    const u32 second_answer = call_virtual(game, second, 0x114u, {second}).v0;
    if (first_answer != second_answer) return 0u;
    const auto counted = [&](u32 pointer) { return pointer != 0u && word(game, pointer + 4u) != 0u ? pointer : 0u; };
    const u32 first_pointer = counted(word(game, first + 0x24u));
    const u32 second_pointer = counted(word(game, second + 0x24u));
    if (first_pointer != second_pointer) return 0u;
    if (word(game, first + 0x28u) != word(game, second + 0x28u)) return 0u;
    if (word(game, first + 0x2Cu) != word(game, second + 0x2Cu)) return 0u;
    return word(game, first + 0x30u) == word(game, second + 0x30u) ? 1u : 0u;
}

} // namespace gt::game
