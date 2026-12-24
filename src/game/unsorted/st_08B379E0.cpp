// Structured rewrites of functions from 08B379E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B379E0 {

using namespace gt::game::structured;

// Appends one float command to the display list at state + 0x5C: top byte (a + b) << 24 with bits 8..31 of f12;
// v0 is the command with its top byte cleared (the shifted float bits before `ins`).
void func_08B577F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    const u32 float_bits = bits_of(float_argument(ctx, 0));
    const u32 shifted = float_bits >> 8;
    const u32 command = with_bit_field((a + b) << 24, shifted, 0u, 24u);
    const u32 cursor = word(rt, state + 0x5Cu);
    put(rt, cursor, command);
    put(rt, state + 0x5Cu, cursor + 4u);
    give(ctx, shifted);
}

} // namespace st_08B379E0
} // namespace gt::game

GT_DECOMP(0x08B577F8u, gt::game::st_08B379E0::func_08B577F8, gt::ReturnKind::Word);
