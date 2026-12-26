// Functions from 08C60000 on, in address order.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Calls 08C5FBAC on copies of two stream positions (stream, character; `left` and `right`) and returns the pair it gives.
// Sets bit 1 of *status when both or neither of that result and `right` are at the end (character -1).
GT_FUNCTION(0x08C60DE8u, func_08C60DE8, DoubleWord, (Game &game, u32 self, u32 left, u32 right, u32 context, u32 status, u32 extra_argument)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x30u), status);
    const u32 left_stream = word(game, left);
    const u32 left_character = word(game, left + 4u);
    const u32 right_stream = word(game, right);
    const u32 right_character = word(game, right + 4u);
    const u32 index = func_08B5C2B0(game, 0x08D77478u);
    const u32 table = word(game, context + 0x6Cu);
    u32 entry = 0u;
    if (index < word(game, table + 8u)) entry = word(game, word(game, table + 4u) + index * 4u);
    if (entry == 0u) {
        // 08B5A9FC is not meant to return (no facet). If it does, the code falls into the read of `right`, with the high word
        // of its result as the read position, and gives back `context` and `self`.
        const u32 position = static_cast<u32>(func_08B5A9FC(game) >> 32);
        u32 last = 0u;
        if (position < word(game, right_stream + 0xCu)) {
            last = u8_at(game, position);
        } else {
            last = call_virtual(game, right_stream, 0x24u, {right_stream}).v0;
        }
        if ((extra_argument == 0xFFFFFFFFu) == (last == 0xFFFFFFFFu)) {
            put(game, word(game, frame.at(0x30u)), word(game, word(game, frame.at(0x30u))) | 2u);
        }
        return pair(context, self);
    }
    const u32 facet = word(game, word(game, entry + 8u) + 8u);
    put(game, frame.at(0x14u), left_character);
    put(game, frame.at(0x10u), left_stream);
    put(game, frame.at(0xCu), right_character);
    put(game, frame.at(8u), right_stream);
    const u64 result = func_08C5FBAC(game, self, frame.at(0x10u), frame.at(8u), context, word(game, frame.at(0x30u)), extra_argument, facet);
    const u32 result_low = static_cast<u32>(result);
    const u32 result_high = static_cast<u32>(result >> 32);
    u32 stream = result_low;
    u32 character = result_high;
    put(game, frame.at(0x20u), result_low);
    put(game, frame.at(0x24u), result_high);
    put(game, frame.at(0x10u), result_low);
    put(game, frame.at(0x14u), result_high);
    const auto peek = [&](u32 state) -> u32 {
        if (word(game, state + 8u) < word(game, state + 0xCu)) return u8_at(game, word(game, state + 8u));
        return call_virtual(game, state, 0x24u, {state}).v0;
    };
    u32 result_character = 0xFFFFFFFFu;
    if (result_low != 0u) {
        result_character = result_high;
        if (result_high == 0xFFFFFFFFu) {
            result_character = peek(result_low);
            character = result_character;
            if (result_character == 0xFFFFFFFFu) {
                stream = 0u;
                character = 0xFFFFFFFFu;
            }
        }
    }
    u32 other_character = right_character;
    if (right_stream == 0u) {
        other_character = 0xFFFFFFFFu;
    } else if (other_character == 0xFFFFFFFFu) {
        other_character = peek(right_stream);
    }
    const bool other_at_end = other_character == 0xFFFFFFFFu;
    const bool result_at_end = result_character == 0xFFFFFFFFu;
    if (result_at_end == other_at_end) put(game, word(game, frame.at(0x30u)), word(game, word(game, frame.at(0x30u))) | 2u);
    return pair(stream, character);
}

// Batch 155 rows (tools.family_rows).
GT_FUNCTION(0x08C61238u, func_08C61238, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x8u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61274u, func_08C61274, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x14u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C612B0u, func_08C612B0, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x1Cu), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C612ECu, func_08C612EC, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x24u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61328u, func_08C61328, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x8u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61364u, func_08C61364, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x14u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C613A0u, func_08C613A0, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x1Cu), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C613DCu, func_08C613DC, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x24u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61418u, func_08C61418, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x8u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61454u, func_08C61454, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x14u), frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C61490u, func_08C61490, Word, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    answer = word(game, a1 + 8u);
    func_08C74A68(game, self, word(game, answer + 0x1Cu), frame.at(0u));
    return self;
}

// Sets the vtable at +0 to 0x08D77498 + 0xC; returns a0.
GT_FUNCTION(0x08C614CCu, func_08C614CC, Word, (Game &game, u32 self)) {
    put(game, self + 0x0u, 0x08D774A4u);
    return self;
}

} // namespace gt::game
