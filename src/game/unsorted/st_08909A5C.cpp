// Structured rewrites of functions from 08909A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08909A5C {

using namespace gt::game::structured;

// Grid lookup (a0 = grid, f12/f13/f14 = point): row and column from (x - grid+0x18) * rows * grid+0x28 and
// (z - grid+0x1C) * columns * grid+0x2C truncated, row clamped to the halfword count at +0x10 and column clamped to
// the halfword count at +0x12; the list at word(grid+0x14)[row + rows * column] is walked and the node (+4/+8/+0xC =
// position) nearest the point wins. v0 = v1 = that node, 0 when there is none.
void func_08909B60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    const u32 rows = u16_at(rt, self + 0x10u);
    const u32 columns = u16_at(rt, self + 0x12u);
    const s32 row_limit = static_cast<s32>(rows) - 1;
    s32 row = gt::trunc_word((x - float_at(rt, self + 0x18u)) * static_cast<float>(rows) * float_at(rt, self + 0x28u));
    if (row < 0) {
        row = 0;
    } else if (row > row_limit) {
        row = row_limit;
    }
    const s32 column_limit = static_cast<s32>(columns) - 1;
    const s32 column = gt::trunc_word((z - float_at(rt, self + 0x1Cu)) * static_cast<float>(columns) * float_at(rt, self + 0x2Cu));
    u32 cell = 0u;
    if (column >= 0) cell = rows * static_cast<u32>(column > column_limit ? column_limit : column);
    u32 slot = word(rt, word(rt, self + 0x14u) + (static_cast<u32>(row) + cell) * 4u);
    u32 chosen = 0u;
    u32 cursor = word(rt, slot);
    if (cursor != 0u) {
        chosen = cursor;
        float nearest = float_of(0x7F7FFFFFu);
        do {
            const float dx = float_at(rt, cursor + 4u) - x;
            const float dy = float_at(rt, cursor + 8u) - y;
            const float dz = float_at(rt, cursor + 0xCu) - z;
            const float distance = dx * dx + dy * dy + dz * dz;
            slot += 4u;
            if (distance < nearest) {
                nearest = distance;
                chosen = cursor;
            }
            cursor = word(rt, slot);
        } while (cursor != 0u);
    }
    give_pair(ctx, chosen, chosen);
}

} // namespace st_08909A5C
} // namespace gt::game

GT_DECOMP(0x08909B60u, gt::game::st_08909A5C::func_08909B60, gt::ReturnKind::Word);
