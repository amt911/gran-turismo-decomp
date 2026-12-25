// Structured rewrites of functions from 08B046C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B046C0 {

using namespace gt::game::structured;

namespace {

// Makes the first three floats of `block` the unit vector along `axis`.
static void put_unit_axis_117(Runtime &rt, u32 block, u32 axis) {
    for (u32 i = 0u; i < 3u; ++i) put_float(rt, block + i * 4u, i == axis ? 1.0f : 0.0f);
}

// The packed word at block +0x6C: bits 0-11 all set, `middle` in bits 12-21, `top` in bits 22-31.
static void put_block_word_117(Runtime &rt, u32 block, u32 middle, u32 top) {
    u32 packed = word(rt, block + 0x6Cu);
    packed = with_bit_field(packed, 0xFFFu, 0u, 12u);
    packed = with_bit_field(packed, middle, 12u, 10u);
    packed = with_bit_field(packed, top, 22u, 10u);
    put(rt, block + 0x6Cu, packed);
}

// total + max-floored (total * record[+0x2C]), the floor being -min(record[+0x30], cap) * scale.
static float floored_total_117(Runtime &rt, u32 record, float total, float scale, float cap) {
    float limit = float_at(rt, record + 0x30u);
    if (!(limit < cap)) limit = cap;
    const float floor_value = psp_mul(-limit, scale);
    float scaled = psp_mul(total, float_at(rt, record + 0x2Cu));
    if (!(scaled < floor_value)) scaled = floor_value;
    return scaled + total;
}

} // namespace

// Walks a chain of 84-byte elements in the table at owner +0x60, from the index in record +4 until a negative link (+0x52).
// Each element whose kind (+0x50) is below 3 is given to the visitor object (a3, virtual +0xC) with a1 and three of its floats.
void func_08B046C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 passed = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    const u32 visitor = argument(ctx, 3);
    const s32 first = s16_at(rt, record + 4u);
    if (first < 0) {
        give(ctx, static_cast<u32>(first));
        return;
    }
    GuestFrame frame(ctx, 0x60u);
    u32 result = static_cast<u32>(first) * 84u;
    u32 element = word(rt, owner + 0x60u) + result;
    while (element != 0u) {
        if (u8_at(rt, element + 0x50u) < 3u) {
            call_virtual(rt, ctx, visitor, 0xCu, {visitor, passed, element + 0xCu, element},
                         {float_at(rt, element + 0x34u), float_at(rt, element + 0x24u), float_at(rt, element + 0x2Cu)});
        }
        const s32 next = s16_at(rt, element + 0x52u);
        result = static_cast<u32>(next) * 12u;
        if (next < 0) break;
        result = word(rt, owner + 0x60u);
        element = result + static_cast<u32>(next) * 84u;
    }
    give(ctx, result);
}

// Sums two 0x08BBBEC4 products (vectors a0 +0 / +0xC against a2 +0x38 / +0x50) and adds the floored, record-scaled total.
// a1 is the record with the factors; f12 scales the floor, f13 caps the record's limit.
void func_08B0603C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vectors = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const float along_first = call_float(rt, ctx, 0x08BBBEC4u, {vectors, block + 0x38u});
    const float along_second = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0xCu, block + 0x50u});
    give_float(ctx, floored_total_117(rt, record, along_first + along_second, scale, cap));
}

} // namespace st_08B046C0
} // namespace gt::game

GT_DECOMP(0x08B046C0u, gt::game::st_08B046C0::func_08B046C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0603Cu, gt::game::st_08B046C0::func_08B0603C, gt::ReturnKind::Float);
