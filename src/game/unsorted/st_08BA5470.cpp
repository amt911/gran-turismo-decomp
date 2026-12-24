// Structured rewrites of functions from 08BA5470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA5470 {

using namespace gt::game::structured;

// vector<4-byte item>::insert(position, count, *value); the vector is {begin, end, capacity end}. With room the tail moves up
// and the gap is filled; otherwise max(size, count) more items are allocated and the parts copied around the gap.
void func_08BA5470(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 end = word(rt, vector + 4u);
    if (static_cast<u32>(signed_of(capacity_end - end) >> 2) >= count) {
        const u32 value_word = word(rt, value);
        const u32 after = end - position;
        const u32 tail = static_cast<u32>(signed_of(after) >> 2);
        put(rt, frame.at(8u), value_word);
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
        // The length error: should it return, the size, begin and count are what it leaves in their registers.
        give(ctx, 1u);
        call(rt, ctx, 0x08B5ADDCu, {0x08CA0570u, position, size, begin, count});
        size = argument(ctx, 2);
        begin = argument(ctx, 3);
        count = argument(ctx, 4);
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
    const u32 inserted = word(rt, frame.at(0x10u));
    const u32 old_end = word(rt, vector + 4u);
    const u32 new_end = call(rt, ctx, 0x08B9A594u, {position, old_end, inserted * 4u + gap, frame.at(1u)});
    const u32 old_begin = word(rt, vector);
    call(rt, ctx, 0x08B9A574u, {old_begin, word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 new_capacity_end = buffer + new_bytes;
    if (old_buffer != 0u) {
        give(ctx, new_capacity_end);
        call(rt, ctx, guest::free, {old_buffer});
    }
    put(rt, vector + 8u, new_capacity_end);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
    give(ctx, new_capacity_end);
}

} // namespace st_08BA5470
} // namespace gt::game

GT_DECOMP(0x08BA5470u, gt::game::st_08BA5470::func_08BA5470, gt::ReturnKind::Word);
