// Structured rewrites of functions from 08996CBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08996CBC_r160 {

using namespace gt::game::structured;

// Compares two 4-float vectors (a0, a1); if any component differs, runs 0x089C1EAC (with the float argument) on each
// component pair; the last call is a tail call after the frame is closed.
void func_089C1F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = argument(ctx, 0);
    const u32 right = argument(ctx, 1);
    const float amount = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        if (float_at(rt, left) == float_at(rt, right) &&
            float_at(rt, left + 4u) == float_at(rt, right + 4u) &&
            float_at(rt, left + 8u) == float_at(rt, right + 8u) &&
            float_at(rt, left + 0xCu) == float_at(rt, right + 0xCu)) {
            return;
        }
        call(rt, ctx, 0x089C1EACu, {left, right}, {amount});
        call(rt, ctx, 0x089C1EACu, {left + 4u, right + 4u}, {amount});
        call(rt, ctx, 0x089C1EACu, {left + 8u, right + 8u}, {amount});
    }
    tail_call(ctx, 0x089C1EACu, {left + 0xCu, right + 0xCu});  // f12 still holds `amount`
}

// Stores float f12 into the entry self->vtable[0x1D4](self, index) + 0x1C; with the byte at self+0x8C set the index counts
// from the end: count(self) - index - 1. Leaves the entry in v0.
void func_089D8474(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 vtable = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 entry_at = word(rt, vtable + 0x1D4u);
    if (reversed != 0u) {
        const u32 count = call_pointer(rt, ctx, word(rt, vtable + 0x1C8u), {self, index});
        index = count - index - 1u;
    }
    const u32 entry = call_pointer(rt, ctx, entry_at, {self, index});
    put_float(rt, entry + 0x1Cu, value);
    give(ctx, entry);
}

} // namespace st_08996CBC_r160
} // namespace gt::game

GT_DECOMP(0x089C1F00u, gt::game::st_08996CBC_r160::func_089C1F00, gt::ReturnKind::Word);
GT_DECOMP(0x089D8474u, gt::game::st_08996CBC_r160::func_089D8474, gt::ReturnKind::Word);
