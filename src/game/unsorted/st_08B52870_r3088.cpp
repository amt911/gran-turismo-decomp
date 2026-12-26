// Structured rewrites of functions from 08B52870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B52870_r3088 {

using namespace gt::game::structured;

namespace {

// The fresh value the original's callee leaves in caller-saved argument register n after the first call; only the
// equivalence harness exposes it (the call is a throw in the real game, so the code after it is unreachable there).
#ifdef EQUIV_MAX_CALLS
static u32 fresh_argument_r3088(const AllegrexContext &, unsigned n) {
    extern u32 o_fresh[64][8] asm("_ZN12_GLOBAL__N_17o_freshE");
    return o_fresh[0][n];
}
#else
static u32 fresh_argument_r3088(const AllegrexContext &ctx, unsigned n) {
    return argument(ctx, n);
}
#endif

} // namespace

// Allocates (0x08B59AC8) unit * (width rounded up to 64) * height bytes, unit 4 for kind 3 else 2, and describes it in the
// object (a0 = object, a1 = width, a2 = height, a3 = kind). Returns 1 when the block was allocated, else 0.
void func_08B52870(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 width = argument(ctx, 1);
    const u32 height = argument(ctx, 2);
    const u32 kind = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const SavedAndReloaded callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    VisibleRegisters registers(ctx);
    registers.set(0u, object);
    registers.set(1u, height);
    registers.set(2u, width);
    registers.set(3u, kind);
    const u32 unit = kind == 3u ? 4u : 2u;
    const u32 stride = (width + 0x3Fu) & ~0x3Fu;
    const u32 size = unit * stride * height;
    const u32 block = call(rt, ctx, 0x08B59AC8u, {size, stride, height, kind ^ 3u});
    put(rt, object, block);
    u32 allocated = 0u;
    if (block != 0u) {
        put(rt, object + 0x1Cu, height);
        allocated = 1u;
        put(rt, object + 4u, kind);
        put(rt, object + 0x18u, width);
        put(rt, object + 8u, width);
        put(rt, object + 0xCu, height);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
    }
    give(ctx, allocated);
}

} // namespace st_08B52870_r3088
} // namespace gt::game

GT_DECOMP(0x08B52870u, gt::game::st_08B52870_r3088::func_08B52870, gt::ReturnKind::Word);
