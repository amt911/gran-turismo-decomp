// Structured rewrites of functions from 088B3DE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D75.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B3DE8 {

using namespace gt::game::structured;

namespace {

// Frees the block whose data starts at `pointer` into the pool at 0x08D75F5C, setting the pool up on first use: the free
// list is ordered by address, a header is {next, size in 8-byte units} and neighbours are joined.
static void free_block_r329(Runtime &rt, AllegrexContext &ctx, u32 pointer) {
    constexpr u32 kPool = &g_pool_state;
    constexpr u32 kGuard = &g_pool_state_is_ready;
    constexpr u32 kListHead = &g_pool_list_sentinel;
    give(ctx, 0x08D70000u);
    if (s8_at(rt, kGuard) == 0 && call(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
        put(rt, kPool + 0x18u, 0x1001u);
        put(rt, kPool + 0xCu, kListHead);
        put(rt, kPool + 0x10u, 0u);
        put(rt, kPool + 4u, 0u);
        put(rt, kPool + 8u, 0u);
        put(rt, kPool + 0x14u, kListHead);
        put(rt, kPool + 0x1Cu, 0u);
        put(rt, kPool + 0x20u, 0u);
        put(rt, kPool + 0x24u, 0u);
        put(rt, kPool, 0u);
        call(rt, ctx, 0x08B64494u, {kGuard, kListHead});
        call(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
    }

    const u32 block = pointer - 8u;
    u32 previous = word(rt, kPool + 0x14u);
    u32 next = 0u;
    for (;;) {
        next = word(rt, previous);
        if (previous < block && block < next) break;
        if (!(previous < next) && (previous < block || block < next)) break;
        previous = next;
    }
    put(rt, kPool + 0x20u, word(rt, kPool + 0x20u) - word(rt, block + 4u));
    const u32 size = word(rt, block + 4u);
    next = word(rt, previous);
    if (block + size * 8u == next) {
        put(rt, block + 4u, size + word(rt, next + 4u));
        put(rt, block, word(rt, next));
    } else {
        put(rt, block, next);
    }
    const u32 previous_size = word(rt, previous + 4u);
    if (block == previous + previous_size * 8u) {
        put(rt, previous + 4u, previous_size + word(rt, block + 4u));
        put(rt, previous, word(rt, block));
    } else {
        put(rt, previous, block);
    }
    put(rt, kPool + 0x14u, previous);
    give(ctx, kPool);
}

} // namespace

} // namespace st_088B3DE8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088B3DE8;

// owner->step (+0x12) advances modulo 3 (and +0x13 is set to 1); only when it was 0: rebuild the owner's buffer (+0, size +4)
// through 0x08BB16EC, clear its bitmap at +8, zero +0x10, call sink's virtual +8 with (sink, owner), then scan the bitmap
// bits: mark runs, count set bits, and return 1 (fewer than 2 set) or the array address of the first set bit.
GT_FUNCTION(0x088B3DE8u, refresh_every_third_call, Void, (Game &game, Ptr<Object_088B3D38> owner, Ptr<Object_088B16E0> sink)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08BB16EC_2, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});

    const s32 previous = s8_at(game, owner + 0x12u);
    put8(game, owner + 0x13u, 1u);
    const s32 next = static_cast<s32>(static_cast<s8>(previous + 1));
    put8(game, owner + 0x12u, next == 3 ? 0u : static_cast<u32>(next));
    if (previous != 0) {
        return;
    }

    const u32 size = owner->size;
    local_0.fill_value = 0xFFFFFFFFu;
    fill_bytes_2(game, pointer_cast<u8>(owner->f0), owner->f0 + size, &local_0);
    const u32 bytes = ((owner->bits.f4 + 0x1Fu) >> 5) * 4u;
    gt_libc_memset(game, owner->bits.f0, 0u, bytes);
    owner->length = 0u;

    const Ptr<Object_088B3DE8_table> table = sink->method_table;
    const u32 method = table->method;
    low_word_before(game, table);  // an empty method hands the table back
    call_address(game, method, {sink, owner});

    u32 end = owner->size;
    if (end == 0u) return;

    Ptr<s8> base = owner->f0;
    u32 first_set = 0xFFFFFFFFu;
    u32 first_zero = 0xFFFFFFFFu;
    u32 set_count = 0u;
    u32 zero_runs = 0u;
    for (u32 i = 0u; i < end; ++i) {
        const Ptr<Object_0880D054_2> bitmap = owner->bits.f0;
        u32 word_at;
        u32 bit;
        if (static_cast<s32>(i) >= 0) {
            word_at = bitmap + ((i >> 5) * 4u);
            bit = 1u << (i & 31u);
        } else {
            const u32 q = (0u - (i + 1u)) >> 5;
            word_at = bitmap - q * 4u - 4u;
            bit = 1u;
        }
        if ((word(game, word_at) & bit) != 0u) {
            ++set_count;
            if (set_count < 2u) {
                first_set = i;
            } else {
                base[i] = 1u;
                base = owner->f0;
                end = owner->size;
            }
        } else if (zero_runs < 2u && base[i] == 0) {
            ++zero_runs;
            if (zero_runs == 1u) first_zero = i;
        }
        if (base[i] >= 0) owner->length = i + 1u;
    }

    if (zero_runs == 1u) {
        put8(game, base + first_zero, 0xFFu);
        if (first_zero + 1u == owner->length) owner->length = first_zero;
    }
    if (set_count < 2u) {
        return;
    }
    const Ptr<u8> marked = owner->f0 + first_set;
    *marked = 1u;
}

// Updates the state record at word(object+0x24) from f12: not in state 6 it first runs 0x088BCA5C and 0x088BC000(object, f12)
// and clears +0x28; then 0x088BC9A8(object+4) decides: a hit with +0x6F clear sets bit 3 of +0x2 and clears +0x2C;
// otherwise another state sets +0x2C = 0.5, and state 6 fades +0x28/+0x2C towards 0x088BCB80 with the +0x52 countdown.
GT_FUNCTION(0x088BD0C4u, update_record_fade_levels, Void, (Game &game, Ptr<Object_088BBA00_1> object, float value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088BC9A8> inner = address_of(object->f4);
    const Ptr<Object_088BB57C> state = object->state;
    if (state->fA5 != 6u) {
        reset_record_state(game, object);
        approach_target_value(game, object, value);
        state->level = 0.0f;
    }
    const u32 hit = are_vector_magnitudes_small(game, inner);
    if (hit != 0u && state->f6F == 0u) {
        const u32 bits = state->state_flags | 0x8u;
        state->f2C = 0.0f;
        state->state_flags = bits;
        return;
    }
    if (state->fA5 != 6u) {
        state->f2C = 0.5f;
          // the state test's 6
        return;
    }
    float lower = 0.0f;
    float rise = float_of(0x3F4CCCCDu);
    if (state->countdown == 0u) {
          // the countdown just read
    } else {
        const float fade_source = inner->scale_object->limit - float_of(0x3E8E38E4u);
        lower = compute_distance_fade(game, inner, 0u, fade_source);
        const u32 remaining = state->countdown;
        rise = 0.0f;
        if (remaining < 0x1Eu) {
            const float fade = psp_mul(static_cast<float>(static_cast<s32>(remaining)), float_of(0x3D08AB7Cu));
            rise = psp_mul(1.0f - fade, float_of(0x3F4CCCCDu));
            lower = psp_mul(lower, fade);
        }
        state->countdown = remaining - 1u;
    }
    if (lower < state->level) state->level = lower;
    if (state->f2C < rise) state->f2C = rise;
}

} // namespace gt::game

