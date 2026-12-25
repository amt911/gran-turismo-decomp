// Structured rewrites of functions from 08B931BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B931BC_r3206 {

using namespace gt::game::structured;

namespace {

#ifdef EQUIV_MAX_CALLS
// Argument register n (0-7 = a0-a3, t0-t3) as the original's callee number `call` leaves it; only the equivalence
// harness exposes it, since in the game the callee (the length-error throw) never returns.
static u32 left_argument_r3206(const AllegrexContext &, unsigned call, unsigned n) {
    extern u32 o_fresh[64][8] asm("_ZN12_GLOBAL__N_17o_freshE");
    return o_fresh[call][n];
}
#else
static u32 left_argument_r3206(const AllegrexContext &ctx, unsigned, unsigned n) { return argument(ctx, n); }
#endif

} // namespace

// Inserts `count` copies of the 8-byte value at `value` before `position` in the vector at `vector`
// (begin, end, end of storage). Shifts the tail in place when there is room; otherwise reallocates,
// copies the parts across, frees the old block and updates the vector. Returns the new storage end.
void func_08B931BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 count_slot = frame.at(0x20u);
    put(rt, count_slot, count);
    if (count == 0u) return;

    const u32 finish = word(rt, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(rt, vector + 8u) - finish) >> 3);
    if (room >= count) {
        const u32 value_copy = frame.at(0xCu);
        const u32 value_low = word(rt, value);
        const u32 value_high = word(rt, value + 4u);
        const u32 after = static_cast<u32>(signed_of(finish - position) >> 3);
        put(rt, value_copy, value_low);
        put(rt, frame.at(0x10u), value_high);
        if (count < after) {
            call(rt, ctx, 0x08B8E770u, {finish - count * 8u, finish, finish, frame.at(6u)});
            const u32 inserted = word(rt, count_slot);
            const u32 tail_start = finish - inserted * 8u;
            const u32 new_finish = word(rt, vector + 4u) + inserted * 8u;
            const s32 moved = signed_of(tail_start - position) >> 3;
            put(rt, vector + 4u, new_finish);
            give(ctx, new_finish);
            u32 from = tail_start;
            u32 to = finish;
            for (s32 copied = 0; copied < moved; ++copied) {
                from -= 8u;
                to -= 8u;
                const u32 low = word(rt, from);
                put(rt, to, low);
                put(rt, to + 4u, word(rt, from + 4u));
                give(ctx, low);
            }
            call(rt, ctx, 0x08B92974u, {position, position + word(rt, count_slot) * 8u, value_copy});
        } else {
            call(rt, ctx, 0x08B92BF8u, {finish, count - after, value_copy, frame.at(5u)});
            const u32 added = (word(rt, count_slot) - after) * 8u;
            const u32 new_finish = word(rt, vector + 4u) + added;
            put(rt, vector + 4u, new_finish);
            call(rt, ctx, 0x08B92BC0u, {position, finish, new_finish, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + after * 8u);
            give(ctx, after * 8u);
            call(rt, ctx, 0x08B92974u, {position, finish, value_copy});
        }
        return;
    }

    u32 start = word(rt, vector);
    u32 size = static_cast<u32>(signed_of(finish - start) >> 3);
    put(rt, frame.at(8u), size);
    u32 requested = count;
    if (0x1FFFFFFFu - size < count) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F600u, position, count, size, start});
        requested = left_argument_r3206(ctx, 0u, 2u);
        size = left_argument_r3206(ctx, 0u, 3u);
        start = left_argument_r3206(ctx, 0u, 4u);
    }
    const u32 grow = word(rt, size < requested ? count_slot : frame.at(8u));
    const u32 length = size + grow;
    u32 bytes = 0u;
    u32 block = 0u;
    u32 old_start = start;
    if (length < size) {
        bytes = 0xFFFFFFF8u;
    } else if (length != 0u) {
        bytes = length * 8u;
    }
    if (length < size || length != 0u) {
        block = call(rt, ctx, guest::malloc, {bytes});
        old_start = word(rt, vector);
    }
    const u32 copied = call(rt, ctx, 0x08B92B58u, {old_start, position, block, frame.at(3u)});
    call(rt, ctx, 0x08B92B90u, {copied, word(rt, count_slot), value, frame.at(2u)});
    const u32 inserted_end = word(rt, count_slot) * 8u + copied;
    const u32 new_finish =
        call(rt, ctx, 0x08B92B58u, {position, word(rt, vector + 4u), inserted_end, frame.at(1u)});
    call(rt, ctx, 0x08B8E584u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 storage_end = block + bytes;
    give(ctx, storage_end);
    if (word(rt, vector) != 0u) {
        call(rt, ctx, guest::free, {word(rt, vector)});
        give(ctx, storage_end);
    }
    put(rt, vector + 8u, storage_end);
    put(rt, vector + 4u, new_finish);
    put(rt, vector, block);
}

} // namespace st_08B931BC_r3206
} // namespace gt::game

GT_DECOMP(0x08B931BCu, gt::game::st_08B931BC_r3206::func_08B931BC, gt::ReturnKind::Word);
