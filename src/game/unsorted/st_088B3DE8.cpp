// Structured rewrites of functions from 088B3DE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B3DE8 {

using namespace gt::game::structured;

namespace {

// Frees the block whose data starts at `pointer` into the pool at 0x08D75F5C, setting the pool up on first use: the free
// list is ordered by address, a header is {next, size in 8-byte units} and neighbours are joined.
static void free_block_r329(Runtime &rt, AllegrexContext &ctx, u32 pointer) {
    constexpr u32 kPool = 0x08D75F5Cu;
    constexpr u32 kGuard = 0x08D75F50u;
    constexpr u32 kListHead = 0x08D75F68u;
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

// owner->step (+0x12) advances modulo 3 (and +0x13 is set to 1); only when it was 0: rebuild the owner's buffer (+0, size +4)
// through 0x08BB16EC, clear its bitmap at +8, zero +0x10, call sink's virtual +8 with (sink, owner), then scan the bitmap
// bits: mark runs, count set bits, and return 1 (fewer than 2 set) or the array address of the first set bit.
void func_088B3DE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 sink = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});

    const s32 previous = s8_at(rt, owner + 0x12u);
    put8(rt, owner + 0x13u, 1u);
    const s32 next = static_cast<s32>(static_cast<s8>(previous + 1));
    put8(rt, owner + 0x12u, next == 3 ? 0u : static_cast<u32>(next));
    if (previous != 0) {
        give(ctx, static_cast<u32>(next));
        return;
    }

    const u32 size = word(rt, owner + 0x4u);
    put(rt, frame.at(0x0u), 0xFFFFFFFFu);
    call(rt, ctx, 0x08BB16ECu, {word(rt, owner + 0x0u), word(rt, owner + 0x0u) + size, frame.at(0x0u)});
    const u32 bytes = ((word(rt, owner + 0xCu) + 0x1Fu) >> 5) * 4u;
    call(rt, ctx, guest::memset, {word(rt, owner + 0x8u), 0u, bytes});
    put16(rt, owner + 0x10u, 0u);

    const u32 table = word(rt, sink);
    const u32 method = word(rt, table + 8u);
    give(ctx, table);  // an empty method hands the table back
    call(rt, ctx, method, {sink, owner});

    u32 end = word(rt, owner + 0x4u);
    if (end == 0u) return;

    u32 base = word(rt, owner + 0x0u);
    u32 first_set = 0xFFFFFFFFu, first_zero = 0xFFFFFFFFu;
    u32 set_count = 0u, zero_runs = 0u;
    for (u32 i = 0u; i < end; ++i) {
        const u32 bitmap = word(rt, owner + 0x8u);
        u32 word_at, bit;
        if (static_cast<s32>(i) >= 0) {
            word_at = bitmap + ((i >> 5) * 4u);
            bit = 1u << (i & 31u);
        } else {
            const u32 q = (0u - (i + 1u)) >> 5;
            word_at = bitmap - q * 4u - 4u;
            bit = 1u;
        }
        if ((word(rt, word_at) & bit) != 0u) {
            ++set_count;
            if (set_count < 2u) {
                first_set = i;
            } else {
                put8(rt, base + i, 1u);
                base = word(rt, owner + 0x0u);
                end = word(rt, owner + 0x4u);
            }
        } else if (zero_runs < 2u && s8_at(rt, base + i) == 0) {
            ++zero_runs;
            if (zero_runs == 1u) first_zero = i;
        }
        if (s8_at(rt, base + i) >= 0) put16(rt, owner + 0x10u, i + 1u);
    }

    if (zero_runs == 1u) {
        put8(rt, base + first_zero, 0xFFu);
        if (first_zero + 1u == u16_at(rt, owner + 0x10u)) put16(rt, owner + 0x10u, first_zero);
    }
    if (set_count < 2u) {
        give(ctx, 1u);
        return;
    }
    const u32 marked = word(rt, owner + 0x0u) + first_set;
    put8(rt, marked, 1u);
    give(ctx, marked);
}

// Per-frame housekeeping of the allocator state (0x08D75F9C): walks the pair at +0x24/+0x28 with 08BB1B20 and frees the
// buffer at +0x24 when set, then walks the pair at +0/+4 with 08BB1B30 (clearing +0x14) and frees the buffer at +0.
void func_088B82DC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D75F9Cu;
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}});
    call(rt, ctx, 0x08BB1B20u, {word(rt, kState + 0x24u), word(rt, kState + 0x28u), frame.at(1u)});
    u32 pointer = word(rt, kState + 0x24u);
    if (pointer != 0u) free_block_r329(rt, ctx, pointer);

    const u32 begin = word(rt, kState), end = word(rt, kState + 4u);
    put(rt, kState + 0x14u, 0u);
    call(rt, ctx, 0x08BB1B30u, {begin, end, frame.at(0u)});
    pointer = word(rt, kState);
    if (pointer != 0u) {
        free_block_r329(rt, ctx, pointer);
    } else {
        give(ctx, 0x08D70000u);
    }
}

// Updates the state record at word(object+0x24) from f12: not in state 6 it first runs 0x088BCA5C and 0x088BC000(object, f12)
// and clears +0x28; then 0x088BC9A8(object+4) decides: a hit with +0x6F clear sets bit 3 of +0x2 and clears +0x2C;
// otherwise another state sets +0x2C = 0.5, and state 6 fades +0x28/+0x2C towards 0x088BCB80 with the +0x52 countdown.
void func_088BD0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 inner = object + 4u;
    const u32 state = word(rt, object + 0x24u);
    const float value = float_argument(ctx, 0);
    if (u8_at(rt, state + 0xA5u) != 6u) {
        call(rt, ctx, 0x088BCA5Cu);
        call_float(rt, ctx, 0x088BC000u, {object}, {value});
        put(rt, state + 0x28u, 0u);
    }
    const u32 hit = call(rt, ctx, 0x088BC9A8u, {inner});
    if (hit != 0u && u8_at(rt, state + 0x6Fu) == 0u) {
        const u32 bits = u16_at(rt, state + 2u) | 0x8u;
        put(rt, state + 0x2Cu, 0u);
        put16(rt, state + 2u, bits);
        give(ctx, bits);
        return;
    }
    if (u8_at(rt, state + 0xA5u) != 6u) {
        put_float(rt, state + 0x2Cu, 0.5f);
        give(ctx, 6u);  // the state test's 6
        return;
    }
    float lower = 0.0f;
    float rise = float_of(0x3F4CCCCDu);
    if (u8_at(rt, state + 0x52u) == 0u) {
        give(ctx, 0u);  // the countdown just read
    } else {
        const float fade_source = float_at(rt, word(rt, inner + 4u) + 0x6C4u) - float_of(0x3E8E38E4u);
        lower = call_float(rt, ctx, 0x088BCB80u, {inner, 0u}, {fade_source});
        const u32 remaining = u8_at(rt, state + 0x52u);
        rise = 0.0f;
        if (remaining < 0x1Eu) {
            const float fade = psp_mul(static_cast<float>(static_cast<s32>(remaining)), float_of(0x3D08AB7Cu));
            rise = psp_mul(1.0f - fade, float_of(0x3F4CCCCDu));
            lower = psp_mul(lower, fade);
        }
        put8(rt, state + 0x52u, remaining - 1u);
        give(ctx, remaining - 1u);
    }
    if (lower < float_at(rt, state + 0x28u)) put_float(rt, state + 0x28u, lower);
    if (float_at(rt, state + 0x2Cu) < rise) put_float(rt, state + 0x2Cu, rise);
}

} // namespace st_088B3DE8
} // namespace gt::game

GT_DECOMP(0x088B3DE8u, gt::game::st_088B3DE8::func_088B3DE8, gt::ReturnKind::Word);
GT_DECOMP(0x088B82DCu, gt::game::st_088B3DE8::func_088B82DC, gt::ReturnKind::Word);
GT_DECOMP(0x088BD0C4u, gt::game::st_088B3DE8::func_088BD0C4, gt::ReturnKind::Word);
