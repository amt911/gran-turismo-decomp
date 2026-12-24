// Structured rewrites of functions from 088F6AE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F6AE4 {

using namespace gt::game::structured;

namespace {

// Bit `bit` of the first word of the mask at `mask` (bit 0 is the least significant bit of word 0).
static bool mask_bit_r384(Runtime &rt, u32 mask, s32 bit) {
    return (word(rt, mask + static_cast<u32>(bit >> 5) * 4u) >> static_cast<u32>(bit & 31)) & 1u;
}

} // namespace

// Writes the normalised direction of (x, y, z) at +0..+8 into +0x10..+0x18 (1, 0, 0 when the horizontal length is zero)
// and returns f0 = x*x + z*z + y*y.
void func_088F6AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vec = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u},
                                        {23u, 0x1Cu}, {24u, 0x20u}, {25u, 0x24u}});
    const float x = float_at(rt, vec);
    const float y = float_at(rt, vec + 4u);
    const float z = float_at(rt, vec + 8u);
    const float planar = std::sqrt(x * x + z * z);
    const float sum = planar * planar + y * y;
    const float length = std::sqrt(sum);

    float out_10 = 1.0f;
    float out_14 = 0.0f;
    float out_18 = 0.0f;
    if (planar != 0.0f) {
        const float angle = call_float(rt, ctx, 0x088F7A88u, {}, {x, z});
        const float first_part = call_float(rt, ctx, 0x08B662C4u, {}, {angle});
        const float second_part = call_float(rt, ctx, 0x08B66524u, {}, {angle});
        if (planar < y) {
            const float d = y / length;
            const float s = std::sqrt(1.0f - d * d);
            out_10 = d;
            out_14 = first_part * s;
            out_18 = second_part * s;
        } else {
            const float e = planar / length;
            const float s = std::sqrt(1.0f - e * e);
            out_10 = y < 0.0f ? -s : s;
            out_14 = first_part * e;
            out_18 = second_part * e;
        }
    }
    give_float(ctx, sum);
    put_float(rt, vec + 0x18u, out_18);
    put_float(rt, vec + 0x10u, out_10);
    put_float(rt, vec + 0x14u, out_14);
}

// Copies the 16 bytes src -> dst, writes dst+0x10..+0x18 from pair and dst+0x1C..+0x2C from ext, clears word dst+0x30
// and bytes dst+0xFC/+0xFD, sets bit 8 / clears bit 9 of word dst+0x100, and returns that word.
void func_088F7364(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 ext = argument(ctx, 3);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put_float(rt, dst + offset, float_at(rt, src + offset));
    put_float(rt, dst + 0x1Cu, float_at(rt, ext));
    put_float(rt, dst + 0x20u, float_at(rt, ext + 4u));
    put_float(rt, dst + 0x24u, float_at(rt, ext + 8u));
    put_float(rt, dst + 0x28u, float_at(rt, ext + 0xCu));
    put_float(rt, dst + 0x2Cu, float_at(rt, ext + 0x10u));
    put_float(rt, dst + 0x10u, float_at(rt, pair));
    put_float(rt, dst + 0x14u, float_at(rt, pair + 4u));
    put_float(rt, dst + 0x18u, float_at(rt, pair + 8u));
    put(rt, dst + 0x30u, 0u);
    const u32 flags = (word(rt, dst + 0x100u) | 0x100u) & ~(1u << 9);
    put(rt, dst + 0x100u, flags);
    put8(rt, dst + 0xFCu, 0u);
    put8(rt, dst + 0xFDu, 0u);
    give(ctx, flags);
}

// Asks the two objects of each of the four slots of a0 (virtual +0x24) and returns how many answered yes; the first a2
// of them are stored in the array a1, when there is one.
void func_088F8BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const s32 limit = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                        {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const u32 mask = self + 0x2Cu;
    put(rt, frame.at(0x0u), argument(ctx, 2));
    put(rt, frame.at(0x4u), mask);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        if (mask_bit_r384(rt, mask, static_cast<s32>(index))) continue;
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(rt, self + index * 8u + 4u + side * 4u);
            if (object == 0u || call_virtual(rt, ctx, object, 0x24u, {object}) == 0u) continue;
            if (out != 0u && signed_of(count) < limit) put(rt, out + count * 4u, object);
            ++count;
        }
    }
    give(ctx, count);
}

// Collects into the array a2 (at most a3) the objects of the four slots of a0 that accept a1 (virtual +0x28); returns
// how many.
void func_088F8EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 subject = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    const s32 limit = signed_of(argument(ctx, 3));
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                        {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const u32 mask = self + 0x2Cu;
    put(rt, frame.at(0x0u), out);
    put(rt, frame.at(0x4u), argument(ctx, 3));
    put(rt, frame.at(0x8u), mask);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        if (mask_bit_r384(rt, mask, static_cast<s32>(index))) continue;
        for (u32 side = 0u; side != 2u; ++side) {
            const u32 object = word(rt, self + index * 8u + 4u + side * 4u);
            if (object == 0u) continue;
            if (call_virtual(rt, ctx, object, 0x28u, {object, subject}) != 0u && signed_of(count) < limit) {
                put(rt, out + count * 4u, object);
                ++count;
            }
        }
    }
    give(ctx, count);
}

// Copies the two words at `from` (any alignment) to self + 0x24 and self + 0x28; v0 = from + 8.
void func_088F9420(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 from = argument(ctx, 1);
    const u32 low = unaligned_word(rt, from);
    const u32 high = unaligned_word(rt, from + 4u);
    put_unaligned(rt, self + 0x24u, low);
    put_unaligned(rt, self + 0x28u, high);
    give(ctx, from + 8u);
}

// Builds three components in a0 from the pair at a1 / a2 and the parameter f12: the component at index a3 is the
// parameter itself, the others are the linear combination of the two arrays. v0 ends as 2 (the last index compared).
void func_088FB338(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const float parameter = float_argument(ctx, 0);
    const u32 offset = index << 2;
    const float a = float_at(rt, offset + first);
    const float b = float_at(rt, offset + second);
    const float inverse = 1.0f / (b - a);
    const float weight_first = inverse * (b - parameter);
    const float weight_second = inverse * (parameter - a);
    for (u32 k = 0u; k < 3u; ++k) {
        float component = parameter;
        if (index != k) {
            component = psp_mul(weight_first, float_at(rt, first + k * 4u)) + psp_mul(weight_second, float_at(rt, second + k * 4u));
        }
        put_float(rt, out + k * 4u, component);
    }
    give(ctx, 2u);
}

} // namespace st_088F6AE4
} // namespace gt::game

GT_DECOMP(0x088F6AE4u, gt::game::st_088F6AE4::func_088F6AE4, gt::ReturnKind::Word);
GT_DECOMP(0x088F7364u, gt::game::st_088F6AE4::func_088F7364, gt::ReturnKind::Word);
GT_DECOMP(0x088F8BACu, gt::game::st_088F6AE4::func_088F8BAC, gt::ReturnKind::Word);
GT_DECOMP(0x088F8EE8u, gt::game::st_088F6AE4::func_088F8EE8, gt::ReturnKind::Word);
GT_DECOMP(0x088F9420u, gt::game::st_088F6AE4::func_088F9420, gt::ReturnKind::Word);
GT_DECOMP(0x088FB338u, gt::game::st_088F6AE4::func_088FB338, gt::ReturnKind::Word);
