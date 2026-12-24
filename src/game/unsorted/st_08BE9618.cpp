// Structured rewrites of functions from 08BE9618 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE9618 {

using namespace gt::game::structured;

// Scales the float the first callee (0x0896A35C) writes at the scratch slot: f12 is kept at frame+0x10 and the callee gets
// (self, 0, 0, scratch, 0); then frame+0x10 = scratch * -0.5 + f12 goes to 0x0896A9C4 as (self, &frame+0x10, 0, 0, 0).
void func_08BE9618(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float input = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(0u);
    const u32 value = frame.at(0x10u);
    put_float(rt, value, input);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, scratch, 0u});
    const float scaled = float_at(rt, scratch) * -0.5f + float_at(rt, value);
    put_float(rt, value, scaled);
    call(rt, ctx, 0x0896A9C4u, {self, value, 0u, 0u, 0u});
}

} // namespace st_08BE9618
} // namespace gt::game

GT_DECOMP(0x08BE9618u, gt::game::st_08BE9618::func_08BE9618, gt::ReturnKind::Word);
