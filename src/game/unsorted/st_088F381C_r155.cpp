// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/types/088F.hpp"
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
GT_FUNCTION(0x088FA60Cu, Class_08CC4160_find_crossed_wall_segment, Word, (Game &game, Ptr<Object_088FA60C> self, Ptr<Object_088FA60C_1> out, Ptr<Object_088FA60C_2> origin, u32 target, u32 answer)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32[5], local_18, 0x18u);
    GT_LOCAL(Vector3, local_2C, 0x2Cu);
    GT_LOCAL(Object_088FAD1C, local_80, 0x80u);

    const u64 motion = func_08BAC270(game, target, origin);
    const Ptr<float> motion_low = static_cast<u32>(motion);
    const Ptr<float> motion_high = static_cast<u32>(motion >> 32);
    put(game, frame.at(0x70u), motion_low);
    local_18[0] = motion_low;
    local_4 = address_of(local_18[0]);
    put(game, frame.at(0x74u), motion_high);
    local_18[1] = motion_high;
    subtract_vectors(game, &local_2C.x, motion_low, motion_high);

    const float minus_x = -local_2C.x;
    const Ptr<Object_088FAD1C_1> segments = self->segments;
    const float motion_z = local_2C.z;
    put_float(game, frame.at(0x40u), motion_z);
    put_float(game, frame.at(0x44u), minus_x);
    put_float(game, frame.at(0x38u), motion_z);
    put_float(game, frame.at(0x3Cu), minus_x);
    put(game, frame.at(0x10u), answer);
    put(game, frame.at(0x14u), answer);
    get_entry_index_range_2(game, &local_80, segments, frame.at(0x10u));

    const Ptr<Object_088FA60C_points> points = local_80.begin;
    Ptr<s16> cursor = local_80.cursor;
    const u32 end = local_80.end;
    local_18[2] = points;
    local_18[3] = cursor;
    local_18[4] = end;

    u32 result = 0xFFFFFFFFu;
    while (cursor < end && points != 0u) {
        const s32 index = *cursor;
        ++cursor;
        const u32 first = points + static_cast<u32>(index) * 16u;
        const s32 wrap = points->points[index].fC;
        u32 second = first + 0x10u;
        if (wrap < 0) second += static_cast<u32>(wrap) * 16u;  // a negative link leads back to the start of the loop

        const float origin_z = origin->f8;
        const float origin_x = origin->origin_x;
        const float first_z = points->points[index].f8;
        const float second_x = float_at(game, second);
        const float second_z = float_at(game, second + 8u);
        const float first_x = points->points[index].f0;
        put_float(game, frame.at(0x4Cu), first_z - origin_z);
        put_float(game, frame.at(0x48u), first_x - origin_x);
        put_float(game, frame.at(0x50u), second_x - origin_x);
        put_float(game, frame.at(0x54u), second_z - origin_z);

        const u64 pair = func_08BBBE54(game, frame.at(0x48u), frame.at(0x38u));
        const u32 pair_low = static_cast<u32>(pair);
        const u32 pair_high = static_cast<u32>(pair >> 32);
        put(game, frame.at(0x70u), pair_low);
        put(game, frame.at(0x74u), pair_high);
        local_8 = pair_low;
        local_C = pair_high;
        multiply_components(game, frame.at(0x58u), pair_low, pair_high);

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
        const float start_z = points->points[index].f8;
        const float end_z = float_at(game, second + 8u);
        const float start_x = points->points[index].f0;
        local_2C.y = 0.0f;
        local_2C.x = end_z - start_z;
        local_2C.z = start_x - end_x;
        const Ptr<Vector3> length = func_08BBBE8C(game, address_of(local_2C));
        local_0 = length;
        normalize_vector(game, &local_2C, length);

        const float normal_z = local_2C.z;
        const float normal_x = local_2C.x;
        const float normal_y = local_2C.y;
        out->normal_z = normal_z;
        out->normal_x = normal_x;
        out->normal_y = normal_y;
        const float point_z = points->points[index].f8;
        const float point_x = points->points[index].f0;
        out->f18 = 0.0f;
        const float along_z = psp_mul(normal_z, point_z);
        const float along_x = psp_mul(normal_x, point_x);
        out->f14 = 0.5f;
        const float distance = along_x + along_z;
        out->f10 = 0.5f;
        out->negative_distance = -distance;
        result = answer;
        break;
    }
    return result;
}

} // namespace gt::game
