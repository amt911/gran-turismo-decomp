// Functions that share the helpers of this file.
#include "gt/functions/089F.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Sends `value` to the callback (+0x20) of the 64-byte record `index` of the table at self+0xA8, also to the previous record (state 1)
// when this one is in state 0, and to the next one (state 0) when this one is in state 1.
GT_FUNCTION(0x089F8D94u, func_089F8D94, Word, (Game &game, u32 self, u32 index, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 offset = index * 64u;
    func_089FB570(game, word(game, self + 0xA8u) + offset + 0x20u, value);
    const u32 table = word(game, self + 0xA8u);
    if (word(game, table + offset + 8u) == 0u) {
        const s32 previous = signed_of(index - 1u);
        if (previous >= 0) {
            const u32 record = table + static_cast<u32>(previous) * 64u;
            if (word(game, record + 8u) == 1u) func_089FB570(game, record + 0x20u, value);
        }
    }
    const u32 base = word(game, self + 0xA8u);
    if (word(game, base + offset + 8u) != 1u) return base + offset;
    const s32 next = signed_of(index + 1u);
    const s32 count = signed_of(word(game, self + 0xACu) - base) >> 6;
    if (next >= count) return 0u;
    const u32 next_record = base + static_cast<u32>(next) * 64u;
    const u32 state = word(game, next_record + 8u);
    if (state != 0u) return state;
    frame.close();
    return func_089FB570(game, next_record + 0x20u, value);
}

// Takes the four elements of a 3x3 float matrix that remain without `row` and `column` (its cofactor) and returns their determinant.
GT_FUNCTION(0x08B507FCu, func_08B507FC, Float, (Game &game, u32 matrix, u32 row, u32 column)) {
    const s32 next_column = static_cast<s32>(column + 1u) % 3;
    const s32 last_column = static_cast<s32>(column + 2u) % 3;
    const s32 next_row = static_cast<s32>(row + 1u) % 3;
    const s32 last_row = static_cast<s32>(row + 2u) % 3;
    const auto element = [matrix](s32 line, s32 place) { return matrix + static_cast<u32>(line * 3 + place) * 4u; };
    Frame frame(game, 0x20u);
    const u32 top_left = word(game, element(next_column, next_row));
    const u32 top_right = word(game, element(last_column, next_row));
    const u32 bottom_left = word(game, element(next_column, last_row));
    const u32 bottom_right = word(game, element(last_column, last_row));
    put(game, frame.at(8u), top_right);
    put(game, frame.at(0u), top_left);
    put(game, frame.at(4u), bottom_left);
    put(game, frame.at(0xCu), bottom_right);
    return func_08B507E8(game, frame.at(0u));
}

} // namespace gt::game
