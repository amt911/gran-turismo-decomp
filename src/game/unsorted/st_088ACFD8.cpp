// Structured rewrites of functions from 088ACFD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088ACFD8 {

using namespace gt::game::structured;

// Advances the object's (a0) point at +0x3E0 along the direction of the entry at self + 0x70 + word(self + 0x3E8) * 68: builds vectors A
// and B, scales B by the ratio of its lengths against +0x3E0, adds the moved result to self + 8 and calls 0x088AB798(self, self + 4, 1)
// when the direction has positive length.
void func_088AD340(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{31u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}, {22u, 0x58u}, {21u, 0x54u}, {20u, 0x50u}});
    constexpr float kZero = 0.0f;
    const u32 vector_a = frame.at(0x18u);
    const u32 vector_b = frame.at(0x28u);
    const u32 position = self + 0x3E0u;
    const u32 point = word(rt, self + 0x3ECu);
    const u32 index = word(rt, self + 0x3E8u);
    const u32 entry = self + index * 68u + 0x70u;
    put_float(rt, vector_a, float_at(rt, point));
    put_float(rt, vector_a + 0x4u, -float_at(rt, point + 0x8u));
    put_float(rt, vector_a + 0x8u, float_at(rt, entry + 0x4u));
    put_float(rt, vector_b, float_at(rt, entry + 0x4u));
    put_float(rt, vector_b + 0x4u, float_at(rt, entry + 0x8u));
    put_float(rt, frame.at(0x24u), float_at(rt, entry + 0x8u));
    call(rt, ctx, 0x08B4AC30u, {vector_b, vector_b, vector_a});
    const float length = call_float(rt, ctx, 0x08B4ABECu, {vector_b, position});
    if (!(kZero < length)) {
        give(ctx, entry);
        return;
    }
    const float own = call_float(rt, ctx, 0x08B4A708u, {position});
    float scale = 1.0f;
    if (!(own == kZero)) scale = call_float(rt, ctx, 0x08B4ABCCu, {vector_b, position}) / own;
    const u32 copy = frame.at(0x8u), direction = frame.at(0u), moved = frame.at(0x10u), target = frame.at(0x30u);
    put_float(rt, copy, float_at(rt, vector_a));
    put_float(rt, copy + 0x4u, float_at(rt, vector_a + 0x4u));
    call(rt, ctx, 0x08B4AC30u, {copy, copy, frame.at(0x20u)});
    put_float(rt, direction + 0x4u, float_at(rt, position + 0x4u));
    put_float(rt, direction, float_at(rt, position));
    call(rt, ctx, 0x08B4A560u, {direction}, {scale});
    put_float(rt, moved, float_at(rt, copy));
    put_float(rt, moved + 0x4u, float_at(rt, copy + 0x4u));
    call(rt, ctx, 0x08B4AC0Cu, {moved, moved, direction});
    put_float(rt, target, float_at(rt, moved));
    put_float(rt, target + 0x4u, float_at(rt, moved + 0x4u));
    call(rt, ctx, 0x08B4AC0Cu, {self + 0x8u, self + 8u, target});
    call(rt, ctx, 0x088AB798u, {self, self + 4u, 1u});
}

} // namespace st_088ACFD8
} // namespace gt::game

GT_DECOMP(0x088AD340u, gt::game::st_088ACFD8::func_088AD340, gt::ReturnKind::Word);
