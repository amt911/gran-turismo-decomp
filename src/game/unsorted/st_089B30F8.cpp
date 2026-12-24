// Structured rewrites of functions from 089B30F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B30F8 {

using namespace gt::game::structured;

// Transforms the box at `box` (x, y, width, height) by `transform`: both corners go through 0x08B4AD64 and `result` gets the
// new origin and extent.
void func_089B30F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 transform = argument(ctx, 1);
    const u32 box = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 near_corner = frame.at(0u);
    const u32 far_corner = frame.at(8u);
    const float top = float_at(rt, box + 4u);
    const float left = float_at(rt, box);
    const float width = float_at(rt, box + 8u);
    const float height = float_at(rt, box + 0xCu);
    put_float(rt, near_corner, left);
    put_float(rt, far_corner, left + width);
    put_float(rt, far_corner + 4u, top + height);
    put_float(rt, near_corner + 4u, top);
    call(rt, ctx, 0x08B4AD64u, {near_corner, transform, near_corner});
    call(rt, ctx, 0x08B4AD64u, {far_corner, transform, far_corner});
    const float x = float_at(rt, near_corner);
    const float y = float_at(rt, near_corner + 4u);
    const float right = float_at(rt, far_corner);
    const float bottom = float_at(rt, far_corner + 4u);
    put_float(rt, result, x);
    put_float(rt, result + 4u, y);
    put_float(rt, result + 0xCu, bottom - y);
    put_float(rt, result + 8u, right - x);
}

} // namespace st_089B30F8
} // namespace gt::game

GT_DECOMP(0x089B30F8u, gt::game::st_089B30F8::func_089B30F8, gt::ReturnKind::Word);
