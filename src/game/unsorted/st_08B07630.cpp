// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B07630 {

using namespace gt::game::structured;

// Calls 0x08B31AB4 with 0x08D69170 and stores whether it answered non-zero as the byte at self (a0)+0x11D; v0 is 0 or 1.
void func_08B09360(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B31AB4u, {0x08D69170u});
    const u32 found = result != 0u ? 1u : 0u;
    put8(rt, self + 0x11Du, found);
    give(ctx, found);
}

} // namespace st_08B07630
} // namespace gt::game

GT_DECOMP(0x08B09360u, gt::game::st_08B07630::func_08B09360, gt::ReturnKind::Word);
