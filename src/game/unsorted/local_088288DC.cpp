// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies at most `count` bytes from `source` to `dst` up to and including the first zero byte, then zeroes the rest.
// The zero fill may leave v1 one byte short of the end on its aligned fast path, so the high word of the result is end or end - 1.
u32 guarded_value(Game &game, u32 target, u32 source, u32 guard, u32 getter) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mRaceOperator_holder_from(game, &local_4, source);
    const u32 value = local_4;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 handle = word(game, value + 0x14u);
    const u32 destroyed = gt_core_holder_destroy(game, &local_4);
    if (signed_of(guard) > 0) return destroyed;
    const u32 made = call_address(game, getter, {handle}).v0;
    adhoc_new_integer_object(game, address_of(local_0), made);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// MRaceOperator_checked_in_car_num(target, source, guard): wraps a checked-in car number in a holder via guarded_value.
GT_FUNCTION(0x088288DCu, MRaceOperator_checked_in_car_num, Word, (Game &game, u32 target, u32 source, u32 guard)) {
    return guarded_value(game, target, source, guard, 0x0885D210u);
}

// MRaceOperator_representative_slot_id(target, source, guard): wraps the representative slot id in a holder via guarded_value.
GT_FUNCTION(0x0882897Cu, MRaceOperator_representative_slot_id, Word, (Game &game, u32 target, u32 source, u32 guard)) {
    return guarded_value(game, target, source, guard, 0x0885C0DCu);
}

// libc_strncpy(dst, src, count): strncpy-like copy; writes `count` bytes and returns dst in v0.
// The high word v1 is dst + count except when the aligned zero fill ends on a single byte, where it is dst + count - 1.
GT_FUNCTION(0x08B7C830u, libc_strncpy, DoubleWord, (Game &game, Ptr<u8> dst, Ptr<u8> src, u32 count)) {
    const u32 full = count - (count & 3u);
    bool ended = false;
    u32 zero_at = count;
    for (u32 i = 0u; i != count; ++i) {
        u32 c = 0u;
        if (!ended) {
            c = src[i];
            if (c == 0u) {
                ended = true;
                zero_at = i;
            }
        }
        dst[i] = c;
    }
    u32 high = dst + count;
    if (ended && zero_at < full) {
        const u32 after = zero_at + 1u;
        const u32 remaining = count - after;
        const u32 align = (4u - ((dst + after) & 3u)) & 3u;
        const u32 done = remaining < align ? remaining : align;
        if (((remaining - done) & 1u) != 0u) high -= 1u;
    }
    return pair(dst, high);
}

} // namespace gt::game
