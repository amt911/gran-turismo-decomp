// Functions that share the helpers of this file.
#include "gt/types/08BF.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies `count` float pairs from `source` into one of the two vectors at self + base (12 bytes apart, chosen by
// bit `bit` of self+0x140), after shrinking (08BF1080) or growing (08BF1768) it. The vector's begin is re-read per pair.
void assign_points(Game &game, u32 self, u32 source, u32 count, u32 base, u32 bit) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08BF1768_3, local_0, 0u);
    const u32 field = self + base + bit_field(word(game, self + 0x140u), bit, 1u) * 12u;
    const u32 begin = word(game, field);
    const u32 end = word(game, field + 4u);
    const u32 room = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (count < room) {
        erase_float_pairs(game, field, begin + count * 8u, end);
    } else {
        fill_insert_float_pairs(game, field, end, count - room, &local_0);
    }
    for (u32 index = 0u; index < count; ++index) {
        const u32 flag = bit_field(word(game, self + 0x140u), bit, 1u);
        const float x = float_at(game, source + index * 8u);
        const u32 target = word(game, self + base + flag * 12u) + index * 8u;
        put_float(game, target, x);
        put_float(game, target + 4u, float_at(game, source + index * 8u + 4u));
    }
}

} // namespace

// Sets the points of the vector at self + 0xEC + 12 * bit7(self+0x140) to `count` float pairs from `source`.
GT_FUNCTION(0x089DE0D8u, set_vertices_2, Void, (Game &game, Ptr<Object_089DE0D8> self, u32 source, u32 count)) {
    assign_points(game, self, source, count, 0xECu, 7u);
}

// Sets the points of the vector at self + 0x104 + 12 * bit8(self+0x140) to `count` float pairs from `source`.
GT_FUNCTION(0x089DE240u, set_texcoords, Void, (Game &game, Ptr<Object_089DE0D8> self, u32 source, u32 count)) {
    assign_points(game, self, source, count, 0x104u, 8u);
}

// Writes to the time held by `out` (a holder) the 64-bit difference between the time of `source` and the value of 08B2DFB4.
GT_FUNCTION(0x08A33AA8u, MTime_toGMT, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[5], local_4, 4u);
    const u64 offset = get_local_time_offset(game);
    mTime_holder_from(game, &local_0, source);
    const Ptr<Object_08A33AA8_holder> holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    const u64 local = get_total_seconds(game, address_of(holder->f14));
    gt_core_holder_destroy(game, &local_0);
    mTime_new_object_2(game, &local_4[0]);
    const Ptr<Object_08A33AA8_target> target = local_4[0];
    if (target == 0u) gt_core_null_object_check(game);
    const u64 difference = local - offset;
    const u64 answer = convert_seconds_to_date_time(game, static_cast<u32>(difference), static_cast<u32>(difference >> 32));
    const u32 low = static_cast<u32>(answer);
    const u32 high = static_cast<u32>(answer >> 32);
    local_4[3] = low;
    local_4[4] = high;
    local_4[1] = low;
    local_4[2] = high;
    target->seconds_high = high;
    target->f14 = low;
    if (out != address_of(local_4[0])) gt_core_holder_reset(game, out, local_4[0]);
    return gt_core_holder_destroy(game, &local_4[0]);
}

} // namespace gt::game
