// Structured rewrites of functions from 088C41AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088C41AC {

using namespace gt::game::structured;

// Stores value (a1) at self + 0x18 (or clears it when zero) and, when set, looks up the three names 0x08CA0A7C,
// 0x08CA0A8C and 0x08CA0AA0 with 0x08AF6EA8(value, name), storing the results at +0x1C, +0x20 and +0x24.
// v0 = value on entry and on exit.
void func_088C9630(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    give(ctx, value);
    put(rt, self + 0x18u, 0u);
    if (value == 0u) return;
    put(rt, self + 0x18u, value);
    put(rt, self + 0x1Cu, call(rt, ctx, 0x08AF6EA8u, {value, 0x08CA0A7Cu}));
    put(rt, self + 0x20u, call(rt, ctx, 0x08AF6EA8u, {word(rt, self + 0x18u), 0x08CA0A8Cu}));
    put(rt, self + 0x24u, call(rt, ctx, 0x08AF6EA8u, {word(rt, self + 0x18u), 0x08CA0AA0u}));
}

} // namespace st_088C41AC
} // namespace gt::game

GT_DECOMP(0x088C9630u, gt::game::st_088C41AC::func_088C9630, gt::ReturnKind::Word);
