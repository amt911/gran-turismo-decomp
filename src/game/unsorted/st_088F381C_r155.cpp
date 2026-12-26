// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088F381C_r155
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F381C_r155;

// Finds the wall segment of object a0 that the move from point a2 to point a3 crosses (x/z plane). For a hit, block a1
// gets the segment's unit normal, -(normal . start) at +0xC, 0.5, 0.5, 0 and t0 is returned; otherwise -1.
GT_FUNCTION(0x088FA60Cu, func_088FA60C, Word, (Game &game, u32 self, u32 out, u32 origin, u32 target, u32 answer)) {
    Frame frame(game, 0xD0u);

    const u64 motion = func_08BAC270(game, target, origin);
    const u32 motion_low = static_cast<u32>(motion), motion_high = static_cast<u32>(motion >> 32);
    put(game, frame.at(0x70u), motion_low);
    put(game, frame.at(0x18u), motion_low);
    put(game, frame.at(0x4u), frame.at(0x18u));
    put(game, frame.at(0x74u), motion_high);
    put(game, frame.at(0x1Cu), motion_high);
    func_08BAC428(game, frame.at(0x2Cu), motion_low, motion_high);

    const float minus_x = -float_at(game, frame.at(0x2Cu));
    const u32 segments = word(game, self + 4u);
    const float motion_z = float_at(game, frame.at(0x34u));
    put_float(game, frame.at(0x40u), motion_z);
    put_float(game, frame.at(0x44u), minus_x);
    put_float(game, frame.at(0x38u), motion_z);
    put_float(game, frame.at(0x3Cu), minus_x);
    put(game, frame.at(0x10u), answer);
    put(game, frame.at(0x14u), answer);
    func_088FAD1C(game, frame.at(0x80u), segments, frame.at(0x10u));

    const u32 points = word(game, frame.at(0x80u));
    u32 cursor = word(game, frame.at(0x84u));
    const u32 end = word(game, frame.at(0x88u));
    put(game, frame.at(0x20u), points);
    put(game, frame.at(0x24u), cursor);
    put(game, frame.at(0x28u), end);

    u32 result = 0xFFFFFFFFu;
    while (cursor < end && points != 0u) {
        const s32 index = s16_at(game, cursor);
        cursor += 2u;
        const u32 first = points + static_cast<u32>(index) * 16u;
        const s32 wrap = s16_at(game, first + 0xCu);
        u32 second = first + 0x10u;
        if (wrap < 0) second += static_cast<u32>(wrap) * 16u;  // a negative link leads back to the start of the loop

        const float origin_z = float_at(game, origin + 8u);
        const float origin_x = float_at(game, origin);
        const float first_z = float_at(game, first + 8u);
        const float second_x = float_at(game, second);
        const float second_z = float_at(game, second + 8u);
        const float first_x = float_at(game, first);
        put_float(game, frame.at(0x4Cu), first_z - origin_z);
        put_float(game, frame.at(0x48u), first_x - origin_x);
        put_float(game, frame.at(0x50u), second_x - origin_x);
        put_float(game, frame.at(0x54u), second_z - origin_z);

        const u64 pair = func_08BBBE54(game, frame.at(0x48u), frame.at(0x38u));
        const u32 pair_low = static_cast<u32>(pair), pair_high = static_cast<u32>(pair >> 32);
        put(game, frame.at(0x70u), pair_low);
        put(game, frame.at(0x74u), pair_high);
        put(game, frame.at(0x8u), pair_low);
        put(game, frame.at(0xCu), pair_high);
        func_08BBBF50(game, frame.at(0x58u), pair_low, pair_high);

        const float side_first = float_at(game, frame.at(0x58u)) + float_at(game, frame.at(0x5Cu));
        const float side_second = float_at(game, frame.at(0x60u)) + float_at(game, frame.at(0x64u));
        if (0.0f < side_first) continue;
        if (side_second < 0.0f) continue;
        const float difference = side_second - side_first;
        const float cross = psp_mul(float_at(game, frame.at(0x48u)), float_at(game, frame.at(0x54u))) -
                            psp_mul(float_at(game, frame.at(0x4Cu)), float_at(game, frame.at(0x50u)));
        if (0.0f < cross) continue;
        if (cross + difference < 0.0f) continue;

        const float end_x = float_at(game, second);
        const float start_z = float_at(game, first + 8u);
        const float end_z = float_at(game, second + 8u);
        const float start_x = float_at(game, first);
        put_float(game, frame.at(0x30u), 0.0f);
        put_float(game, frame.at(0x2Cu), end_z - start_z);
        put_float(game, frame.at(0x34u), start_x - end_x);
        const u32 length = func_08BBBE8C(game, frame.at(0x2Cu));
        put(game, frame.at(0x0u), length);
        func_08BBBEF8(game, frame.at(0x2Cu), length);

        const float normal_z = float_at(game, frame.at(0x34u));
        const float normal_x = float_at(game, frame.at(0x2Cu));
        const float normal_y = float_at(game, frame.at(0x30u));
        put_float(game, out + 8u, normal_z);
        put_float(game, out, normal_x);
        put_float(game, out + 4u, normal_y);
        const float point_z = float_at(game, first + 8u);
        const float point_x = float_at(game, first);
        put_float(game, out + 0x18u, 0.0f);
        const float along_z = psp_mul(normal_z, point_z);
        const float along_x = psp_mul(normal_x, point_x);
        put_float(game, out + 0x14u, 0.5f);
        const float distance = along_x + along_z;
        put_float(game, out + 0x10u, 0.5f);
        put_float(game, out + 0xCu, -distance);
        result = answer;
        break;
    }
    return result;
}

} // namespace gt::game
