// Structured rewrites of functions from 089DA838 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DA838 {

using namespace gt::game::structured;

// Sum of the three floats at +0xC, +0x10 and +0x14 of the item vtable[0x1D0](self, index); with the byte at self+0x8C
// set the index counts from the end (count is vtable[0x1C8](self)). Returns the sum in f0.
void func_089DA838(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 item_at = word(rt, table + 0x1D0u);
    if (reversed != 0u) {
        const u32 count = call_pointer(rt, ctx, word(rt, table + 0x1C8u), {self});
        index = count - index - 1u;
    }
    const u32 item = call_pointer(rt, ctx, item_at, {self, index});
    const float x = float_at(rt, item + 0xCu);
    const float y = float_at(rt, item + 0x10u);
    const float z = float_at(rt, item + 0x14u);
    give_float(ctx, (x + y) + z);
}

} // namespace st_089DA838
} // namespace gt::game

GT_DECOMP(0x089DA838u, gt::game::st_089DA838::func_089DA838, gt::ReturnKind::Float);
