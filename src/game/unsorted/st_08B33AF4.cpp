// Structured rewrites of functions from 08B33AF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B33AF4 {

using namespace gt::game::structured;

// Polls 0x08B2DE00 with a0 = 100000 until it returns zero, waiting with 0x08B2E2B8 between polls; returns that zero.
void func_08B33AF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    for (;;) {
        const u32 busy = call(rt, ctx, 0x08B2DE00u, {100000u});
        if (busy == 0u) return;
        call(rt, ctx, 0x08B2E2B8u, {100000u});
    }
}

} // namespace st_08B33AF4
} // namespace gt::game

GT_DECOMP(0x08B33AF4u, gt::game::st_08B33AF4::func_08B33AF4, gt::ReturnKind::Word);
