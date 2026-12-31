// Functions that share the helpers of this file.
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Sends `value` to the callback (+0x20) of the 64-byte record `index` of the table at self+0xA8, also to the previous record (state 1)
// when this one is in state 0, and to the next one (state 0) when this one is in state 1.
GT_FUNCTION(0x089F8D94u, mFaceColorInterpolator_setStartValue, Word, (Game &game, Ptr<Object_089F8D94> self, u32 index, Ptr<Object_089F7BD4_1> value)) {
    GT_FRAME(0x20u);
    const u32 offset = index * 64u;
    assign_element_vector_and_word(game, self->fA8 + offset + 0x20u, value);
    const Ptr<Object_089F8D94_base> table = self->fA8;
    if (word(game, table + offset + 8u) == 0u) {
        const s32 previous = signed_of(index - 1u);
        if (previous >= 0) {
            const Ptr<Object_089F8D94_base> record = table + static_cast<u32>(previous) * 64u;
            if (record->is_start == 1u) assign_element_vector_and_word(game, address_of(record->start_value), value);
        }
    }
    const Ptr<Object_089F8D94_base> base = self->fA8;
    if (word(game, base + offset + 8u) != 1u) return base + offset;
    const s32 next = signed_of(index + 1u);
    const s32 count = signed_of(self->end - base) >> 6;
    if (next >= count) return 0u;
    const Ptr<Object_089F8D94_base> next_record = base + static_cast<u32>(next) * 64u;
    const u32 state = next_record->is_start;
    if (state != 0u) return state;
    frame.close();
    return assign_element_vector_and_word(game, address_of(next_record->start_value), value);
}

// Takes the four elements of a 3x3 float matrix that remain without `row` and `column` (its cofactor) and returns their determinant.
GT_FUNCTION(0x08B507FCu, compute_matrix_minor, Float, (Game &game, Ptr<u32> matrix, u32 row, u32 column)) {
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
