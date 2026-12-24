// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F381C_r155 {

using namespace gt::game::structured;

namespace {

// Bit test of the 32-bit mask words at `base`: true when bit `index` is set (an index below 0 is not set).
static bool mask_bit_r155(Runtime &rt, u32 base, s32 index) {
    if (index < 0) return false;
    const u32 mask = word(rt, base + static_cast<u32>(index >> 5) * 4u);
    return ((mask >> (static_cast<u32>(index) & 31u)) & 1u) != 0u;
}

} // namespace

// Asks the two objects of each of the four slots of a0 (virtual +0x24) and returns how many answered yes; the first a2
// of them are stored in the array a1, when there is one.
void func_088F8BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const s32 limit = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x0u), argument(ctx, 2));
    put(rt, frame.at(0x4u), self + 0x2Cu);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        if (mask_bit_r155(rt, word(rt, frame.at(0x4u)), static_cast<s32>(index))) continue;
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
    put(rt, frame.at(0x0u), out);
    put(rt, frame.at(0x4u), argument(ctx, 3));
    put(rt, frame.at(0x8u), self + 0x2Cu);
    u32 count = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        if (mask_bit_r155(rt, word(rt, frame.at(0x8u)), static_cast<s32>(index))) continue;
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

// Finds the wall segment of object a0 that the move from point a2 to point a3 crosses (x/z plane). For a hit, block a1
// gets the segment's unit normal, -(normal . start) at +0xC, 0.5, 0.5, 0 and t0 is returned; otherwise -1.
void func_088FA60C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 origin = argument(ctx, 2);
    const u32 target = argument(ctx, 3);
    const u32 answer = argument(ctx, 4);
    GuestFrame frame(ctx, 0xD0u);

    const u64 motion = call_wide(rt, ctx, 0x08BAC270u, {target, origin});
    const u32 motion_low = static_cast<u32>(motion), motion_high = static_cast<u32>(motion >> 32);
    put(rt, frame.at(0x70u), motion_low);
    put(rt, frame.at(0x18u), motion_low);
    put(rt, frame.at(0x4u), frame.at(0x18u));
    put(rt, frame.at(0x74u), motion_high);
    put(rt, frame.at(0x1Cu), motion_high);
    call(rt, ctx, 0x08BAC428u, {frame.at(0x2Cu), motion_low, motion_high, frame.at(0x18u)});

    const float minus_x = -float_at(rt, frame.at(0x2Cu));
    const u32 segments = word(rt, self + 4u);
    const float motion_z = float_at(rt, frame.at(0x34u));
    put_float(rt, frame.at(0x40u), motion_z);
    put_float(rt, frame.at(0x44u), minus_x);
    put_float(rt, frame.at(0x38u), motion_z);
    put_float(rt, frame.at(0x3Cu), minus_x);
    put(rt, frame.at(0x10u), answer);
    put(rt, frame.at(0x14u), answer);
    call(rt, ctx, 0x088FAD1Cu, {frame.at(0x80u), segments, frame.at(0x10u)});

    const u32 points = word(rt, frame.at(0x80u));
    u32 cursor = word(rt, frame.at(0x84u));
    const u32 end = word(rt, frame.at(0x88u));
    put(rt, frame.at(0x20u), points);
    put(rt, frame.at(0x24u), cursor);
    put(rt, frame.at(0x28u), end);

    u32 result = 0xFFFFFFFFu;
    while (cursor < end && points != 0u) {
        const s32 index = s16_at(rt, cursor);
        cursor += 2u;
        const u32 first = points + static_cast<u32>(index) * 16u;
        const s32 wrap = s16_at(rt, first + 0xCu);
        u32 second = first + 0x10u;
        if (wrap < 0) second += static_cast<u32>(wrap) * 16u;  // a negative link leads back to the start of the loop

        const float origin_z = float_at(rt, origin + 8u);
        const float origin_x = float_at(rt, origin);
        const float first_z = float_at(rt, first + 8u);
        const float second_x = float_at(rt, second);
        const float second_z = float_at(rt, second + 8u);
        const float first_x = float_at(rt, first);
        put_float(rt, frame.at(0x4Cu), first_z - origin_z);
        put_float(rt, frame.at(0x48u), first_x - origin_x);
        put_float(rt, frame.at(0x50u), second_x - origin_x);
        put_float(rt, frame.at(0x54u), second_z - origin_z);

        const u64 pair = call_wide(rt, ctx, 0x08BBBE54u, {frame.at(0x48u), frame.at(0x38u)});
        const u32 pair_low = static_cast<u32>(pair), pair_high = static_cast<u32>(pair >> 32);
        put(rt, frame.at(0x70u), pair_low);
        put(rt, frame.at(0x74u), pair_high);
        put(rt, frame.at(0x8u), pair_low);
        put(rt, frame.at(0xCu), pair_high);
        call(rt, ctx, 0x08BBBF50u, {frame.at(0x58u), pair_low, pair_high});

        const float side_first = float_at(rt, frame.at(0x58u)) + float_at(rt, frame.at(0x5Cu));
        const float side_second = float_at(rt, frame.at(0x60u)) + float_at(rt, frame.at(0x64u));
        if (0.0f < side_first) continue;
        if (side_second < 0.0f) continue;
        const float difference = side_second - side_first;
        const float cross = psp_mul(float_at(rt, frame.at(0x48u)), float_at(rt, frame.at(0x54u))) -
                            psp_mul(float_at(rt, frame.at(0x4Cu)), float_at(rt, frame.at(0x50u)));
        if (0.0f < cross) continue;
        if (cross + difference < 0.0f) continue;

        const float end_x = float_at(rt, second);
        const float start_z = float_at(rt, first + 8u);
        const float end_z = float_at(rt, second + 8u);
        const float start_x = float_at(rt, first);
        put_float(rt, frame.at(0x30u), 0.0f);
        put_float(rt, frame.at(0x2Cu), end_z - start_z);
        put_float(rt, frame.at(0x34u), start_x - end_x);
        const u32 length = call(rt, ctx, 0x08BBBE8Cu, {frame.at(0x2Cu)});
        put(rt, frame.at(0x0u), length);
        call(rt, ctx, 0x08BBBEF8u, {frame.at(0x2Cu), length});

        const float normal_z = float_at(rt, frame.at(0x34u));
        const float normal_x = float_at(rt, frame.at(0x2Cu));
        const float normal_y = float_at(rt, frame.at(0x30u));
        put_float(rt, out + 8u, normal_z);
        put_float(rt, out, normal_x);
        put_float(rt, out + 4u, normal_y);
        const float point_z = float_at(rt, first + 8u);
        const float point_x = float_at(rt, first);
        put_float(rt, out + 0x18u, 0.0f);
        const float along_z = psp_mul(normal_z, point_z);
        const float along_x = psp_mul(normal_x, point_x);
        put_float(rt, out + 0x14u, 0.5f);
        const float distance = along_x + along_z;
        put_float(rt, out + 0x10u, 0.5f);
        put_float(rt, out + 0xCu, -distance);
        result = answer;
        break;
    }
    give(ctx, result);
}

} // namespace st_088F381C_r155
} // namespace gt::game

GT_DECOMP(0x088F8BACu, gt::game::st_088F381C_r155::func_088F8BAC, gt::ReturnKind::Word);
GT_DECOMP(0x088F8EE8u, gt::game::st_088F381C_r155::func_088F8EE8, gt::ReturnKind::Word);
GT_DECOMP(0x088FA60Cu, gt::game::st_088F381C_r155::func_088FA60C, gt::ReturnKind::Word);
