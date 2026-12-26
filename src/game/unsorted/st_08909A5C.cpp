// Structured rewrites of functions from 08909A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Grid lookup (a0 = grid, f12/f13/f14 = point): row and column from (x - grid+0x18) * rows * grid+0x28 and
// (z - grid+0x1C) * columns * grid+0x2C truncated, row clamped to the halfword count at +0x10 and column clamped to
// the halfword count at +0x12; the list at word(grid+0x14)[row + rows * column] is walked and the node (+4/+8/+0xC =
// position) nearest the point wins. v0 = v1 = that node, 0 when there is none.
GT_FUNCTION(0x08909B60u, func_08909B60, Word, (Game &game, u32 self, float x, float y, float z)) {
    const u32 rows = u16_at(game, self + 0x10u);
    const u32 columns = u16_at(game, self + 0x12u);
    const s32 row_limit = static_cast<s32>(rows) - 1;
    s32 row = gt::trunc_word((x - float_at(game, self + 0x18u)) * static_cast<float>(rows) * float_at(game, self + 0x28u));
    if (row < 0) {
        row = 0;
    } else if (row > row_limit) {
        row = row_limit;
    }
    const s32 column_limit = static_cast<s32>(columns) - 1;
    const s32 column = gt::trunc_word((z - float_at(game, self + 0x1Cu)) * static_cast<float>(columns) * float_at(game, self + 0x2Cu));
    u32 cell = 0u;
    if (column >= 0) cell = rows * static_cast<u32>(column > column_limit ? column_limit : column);
    u32 slot = word(game, word(game, self + 0x14u) + (static_cast<u32>(row) + cell) * 4u);
    u32 chosen = 0u;
    u32 cursor = word(game, slot);
    if (cursor != 0u) {
        chosen = cursor;
        float nearest = float_of(0x7F7FFFFFu);
        do {
            const float dx = float_at(game, cursor + 4u) - x;
            const float dy = float_at(game, cursor + 8u) - y;
            const float dz = float_at(game, cursor + 0xCu) - z;
            const float distance = dx * dx + dy * dy + dz * dz;
            slot += 4u;
            if (distance < nearest) {
                nearest = distance;
                chosen = cursor;
            }
            cursor = word(game, slot);
        } while (cursor != 0u);
    }
    return chosen;
}

} // namespace gt::game
