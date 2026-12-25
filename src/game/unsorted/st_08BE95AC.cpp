// Structured rewrites of functions from 08BE95AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE95AC {

using namespace gt::game::structured;

// Takes the float argument (f12) and the value 0x0896A35C writes to the frame, as value = out * -0.5 + f12, then calls
// 0x0896A9C4 on self (a0) with the frame slot holding value. Arguments: self in a0, a float in f12.
void func_08BE95AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float input = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = frame.at(0u);
    const u32 value = frame.at(0x10u);
    put_float(rt, value, input);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, 0u, out});
    const float scaled = float_at(rt, out) * -0.5f;
    const float result = scaled + float_at(rt, value);
    put_float(rt, value, result);
    call(rt, ctx, 0x0896A9C4u, {self, 0u, value, 0u, 0u});
}

} // namespace st_08BE95AC
} // namespace gt::game

GT_DECOMP(0x08BE95ACu, gt::game::st_08BE95AC::func_08BE95AC, gt::ReturnKind::Word);
