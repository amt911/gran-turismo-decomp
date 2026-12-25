// Structured rewrites of functions from 08BA5470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA5470 {

using namespace gt::game::structured;

namespace {

// The value the original's callee leaves in argument register n (0-7 = a0-a3, t0-t3) after the first call. Only the
// equivalence harness exposes it: the callee is a throw in the game, so the code that reads it is never reached there.
#ifdef EQUIV_MAX_CALLS
static u32 left_argument_r3094(const AllegrexContext &, unsigned n) {
    extern u32 o_fresh[64][8] asm("_ZN12_GLOBAL__N_17o_freshE");
    return o_fresh[0][n];
}
#else
static u32 left_argument_r3094(const AllegrexContext &ctx, unsigned n) { return argument(ctx, n); }
#endif

} // namespace

// vector<4-byte item>::insert(position, count, *value); the vector is {begin, end, capacity end}. With room the tail moves up
// and the gap is filled; otherwise max(size, count) more items are allocated and the parts are copied around the gap.
void func_08BA5470(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const Saved callers(rt, ctx, frame,
                        {{20u, 0x30u}, {19u, 0x2Cu}, {17u, 0x24u}, {31u, 0x38u}, {21u, 0x34u}, {18u, 0x28u}, {16u, 0x20u}});
    put(rt, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 end = word(rt, vector + 4u);
    if (static_cast<u32>(signed_of(capacity_end - end) >> 2) >= count) {
        const u32 item = word(rt, value);
        const u32 after = end - position;
        const u32 tail = static_cast<u32>(signed_of(after) >> 2);
        put(rt, frame.at(8u), item);
        give(ctx, after);
        if (count < tail) {
            call(rt, ctx, 0x08BA5264u, {end - count * 4u, end, end, frame.at(6u)});
            const u32 bytes = word(rt, frame.at(0x10u)) * 4u;
            const u32 old_end = word(rt, vector + 4u);
            const u32 moved = (end - bytes - position) & ~3u;
            put(rt, vector + 4u, old_end + bytes);
            give(ctx, bytes);
            call(rt, ctx, guest::memmove, {end - moved, position, moved});
            call(rt, ctx, 0x08BA5240u, {position, position + word(rt, frame.at(0x10u)) * 4u, frame.at(8u)});
        } else {
            call(rt, ctx, 0x08BA52E8u, {end, count - tail, frame.at(8u), frame.at(5u)});
            const u32 extra = (word(rt, frame.at(0x10u)) - tail) * 4u;
            const u32 gap_end = word(rt, vector + 4u) + extra;
            put(rt, vector + 4u, gap_end);
            give(ctx, extra);
            call(rt, ctx, 0x08BA52B8u, {position, end, gap_end, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + tail * 4u);
            give(ctx, tail * 4u);
            call(rt, ctx, 0x08BA5240u, {position, end, frame.at(8u)});
        }
        return;
    }
    u32 begin = word(rt, vector);
    u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    put(rt, frame.at(8u), size);
    if (0x3FFFFFFFu - size < count) {
        // A length error: the callee throws. Should it return, the size, begin and count are what it leaves in a2, a3
        // and t0 (the values the call was given).
        give(ctx, 1u);
        call(rt, ctx, 0x08B5ADDCu, {0x08CA0570u, position, size, begin, count});
        size = left_argument_r3094(ctx, 2u);
        begin = left_argument_r3094(ctx, 3u);
        count = left_argument_r3094(ctx, 4u);
    }
    const u32 grow = word(rt, size < count ? frame.at(0x10u) : frame.at(8u));
    const u32 capacity = size + grow;
    const bool overflow = capacity < size;
    const u32 new_bytes = overflow ? 0xFFFFFFFCu : capacity * 4u;
    u32 buffer = 0u;
    give(ctx, overflow ? 1u : 0u);
    if (overflow || capacity != 0u) {
        buffer = call(rt, ctx, guest::malloc, {new_bytes});
        begin = word(rt, vector);
    }
    give(ctx, buffer);
    const u32 gap = call(rt, ctx, 0x08B9A594u, {begin, position, buffer, frame.at(3u)});
    call(rt, ctx, 0x08BA5290u, {gap, word(rt, frame.at(0x10u)), value, frame.at(2u)});
    const u32 new_end = call(rt, ctx, 0x08B9A594u,
                             {position, word(rt, vector + 4u), word(rt, frame.at(0x10u)) * 4u + gap, frame.at(1u)});
    call(rt, ctx, 0x08B9A574u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 new_capacity_end = buffer + new_bytes;
    give(ctx, new_capacity_end);
    if (old_buffer != 0u) {
        call(rt, ctx, guest::free, {old_buffer});
        give(ctx, new_capacity_end);
    }
    put(rt, vector + 8u, new_capacity_end);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
}

// vector<char>::insert of one byte: vector {begin, end, capacity end}, position, pointer to the byte. With spare room the
// tail moves up in place; otherwise the size is doubled into a new buffer and the old one is freed.
void func_08C24AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}});
    const u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        u32 old_end = end;
        if (old_end != 0u) {
            put8(rt, old_end, u8_at(rt, old_end - 1u));
            old_end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, old_end + 1u);
        const u32 count = old_end - 1u - position;
        const u32 byte = u8_at(rt, source);
        call(rt, ctx, guest::memmove, {old_end - count, position, count});
        put8(rt, position, byte);
        return;
    }
    const u32 size = end - word(rt, vector);
    u32 bytes = 1u;
    if (size == 0xFFFFFFFFu) {
        // A length error: the callee throws. Should it return, the new size comes from the a0 it leaves.
        call(rt, ctx, 0x08B5ADDCu, {0x08CB09FCu});
        const u32 left = left_argument_r3094(ctx, 0u);
        if (left == 0u) {
            bytes = 1u;
        } else {
            const u32 doubled = left * 2u;
            bytes = doubled < left ? 0xFFFFFFFFu : doubled;
        }
    } else if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFFu : doubled;
    }
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08C24A38u, {word(rt, vector), position, buffer, frame.at(2u)});
    if (gap != 0u) put8(rt, gap, u8_at(rt, source));
    const u32 new_end = call(rt, ctx, 0x08C24A38u, {position, word(rt, vector + 4u), gap + 1u, frame.at(1u)});
    call(rt, ctx, 0x08C24A18u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 old_capacity_end = word(rt, vector + 8u);
    if (old_buffer != 0u) call(rt, ctx, 0x08A5BC54u, {old_buffer, old_capacity_end - old_buffer, 4u});
    const u32 capacity_end = buffer + bytes;
    give(ctx, capacity_end);
    put(rt, vector + 8u, capacity_end);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
}

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end} a0: moves them to a new block
// and frees the old one. A negative count raises the length error 0x08B5ADDC and the code goes on with the arguments
// that callee left.
void func_08C4A4AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 source = vector;  // where the capacity and the elements are read from
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame,
                        {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    if (signed_of(count) < 0) {
        // The length error throws. Should it return, the checks go on with the a0 and a1 it leaves.
        const GuestResult result = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu});
        source = left_argument_r3094(ctx, 0u);
        count = result.a1;
    }
    const u32 capacity_end = word(rt, source + 8u);
    const u32 begin = word(rt, source);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 1);
    if (!(capacity < count)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, source + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 1);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, vector);
    if (old_block != 0u) {
        give(ctx, size * 2u);
        call(rt, ctx, guest::free, {old_block});
    }
    const u32 new_end = block + size * 2u;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, new_end);
}

} // namespace st_08BA5470
} // namespace gt::game

GT_DECOMP(0x08BA5470u, gt::game::st_08BA5470::func_08BA5470, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08BA5470::func_08C24AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4A4ACu, gt::game::st_08BA5470::func_08C4A4AC, gt::ReturnKind::Word);
