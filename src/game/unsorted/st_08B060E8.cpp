// Structured rewrites of functions from 08B060E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B060E8 {

using namespace gt::game::structured;

// As 0x08B0603C with four products: vectors a0 +0 / +0xC against block a2 and +0x18 / +0x24 against block a3.
// a1 is the record with the factors; f12 scales the floor, f13 caps the record's limit.
void func_08B060E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vectors = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 first_block = argument(ctx, 2);
    const u32 second_block = argument(ctx, 3);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const float product0 = call_float(rt, ctx, 0x08BBBEC4u, {vectors, first_block + 0x38u});
    const float product1 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0xCu, first_block + 0x50u});
    const float product2 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0x18u, second_block + 0x38u});
    const float product3 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0x24u, second_block + 0x50u});
    const float total = (product0 + product1) + (product2 + product3);
    float limit = float_at(rt, record + 0x30u);
    if (!(limit < cap)) limit = cap;
    const float floor_value = psp_mul(-limit, scale);
    const float scaled = psp_mul(total, float_at(rt, record + 0x2Cu));
    const float clamped = scaled < floor_value ? scaled : floor_value;
    give_float(ctx, clamped + total);
}

} // namespace st_08B060E8
} // namespace gt::game

GT_DECOMP(0x08B060E8u, gt::game::st_08B060E8::func_08B060E8, gt::ReturnKind::Float);
