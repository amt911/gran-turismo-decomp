// Structured rewrites of functions from 08909A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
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
GT_FUNCTION(0x08909B60u, find_nearest_grid_node, Word, (Game &game, Ptr<Object_08909B60> self, float x, float y, float z)) {
    const u32 rows = self->rows;
    const u32 columns = self->columns;
    const s32 row_limit = static_cast<s32>(rows) - 1;
    s32 row = gt::trunc_word((x - self->origin_x) * static_cast<float>(rows) * self->row_scale);
    if (row < 0) {
        row = 0;
    } else if (row > row_limit) {
        row = row_limit;
    }
    const s32 column_limit = static_cast<s32>(columns) - 1;
    const s32 column = gt::trunc_word((z - self->origin_z) * static_cast<float>(columns) * self->column_scale);
    u32 cell = 0u;
    if (column >= 0) cell = rows * static_cast<u32>(column > column_limit ? column_limit : column);
    Ptr<u32> slot = self->slots[static_cast<u32>(row) + cell];
    Ptr<Object_08909B60_result> chosen = 0u;
    Ptr<Object_08909B60_result> cursor = *slot;
    if (cursor != 0u) {
        chosen = cursor;
        float nearest = float_of(0x7F7FFFFFu);
        do {
            const float dx = cursor->x_coord - x;
            const float dy = cursor->y_coord - y;
            const float dz = cursor->z_coord - z;
            const float distance = dx * dx + dy * dy + dz * dz;
            ++slot;
            if (distance < nearest) {
                nearest = distance;
                chosen = cursor;
            }
            cursor = *slot;
        } while (cursor != 0u);
    }
    return chosen;
}

} // namespace gt::game
