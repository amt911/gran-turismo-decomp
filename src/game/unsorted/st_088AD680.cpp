// Structured rewrites of functions from 088AD680 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AD680 {

using namespace gt::game::structured;

// Scales the 2D vector `pair` into `out` by a collision-like impulse factor: -(1 + k) * along / (1/m + p*p/i), where m and i
// are the object's +0x42C / +0x430. Arguments: object, out, vector, pair, other.
void func_088AD680(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 other = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const float restitution = float_at(rt, 0x08CDD108u);
    give(ctx, 0x08CE0000u);  // the upper half of that constant's address
    const float lever = call_float(rt, ctx, 0x08B4ABECu, {other, pair});
    const float lever_squared = psp_mul(lever, lever);
    const float inverse_inertia = 1.0f / float_at(rt, object + 0x430u);
    const float inverse_mass = 1.0f / float_at(rt, object + 0x42Cu);
    const float angular = psp_mul(lever_squared, inverse_inertia);
    const float denominator = inverse_mass + angular;
    float factor = 0.0f;
    if (denominator != 0.0f) {
        const float along = call_float(rt, ctx, 0x08B4ABCCu, {vector, pair}, {0.0f});
        const float bounce = -(restitution + 1.0f);
        factor = psp_mul(bounce, along) / denominator;
    }
    const float y = float_at(rt, pair + 4u);
    const float x = float_at(rt, pair);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(0u), x);
    call(rt, ctx, 0x08B4A560u, {frame.at(0u)}, {factor});
    const float result_y = float_at(rt, frame.at(4u));
    const float result_x = float_at(rt, frame.at(0u));
    put_float(rt, out + 4u, result_y);
    put_float(rt, out, result_x);
}

} // namespace st_088AD680
} // namespace gt::game

GT_DECOMP(0x088AD680u, gt::game::st_088AD680::func_088AD680, gt::ReturnKind::Word);
