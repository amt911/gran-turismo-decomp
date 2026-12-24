// Structured rewrites of functions from 08BA5470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA5470 {

using namespace gt::game::structured;

// vector<4-byte item>::insert(position, count, *value); the vector is {begin, end, capacity end}. With room the tail moves up
// and the gap is filled; otherwise max(size, count) more items are allocated and the parts are copied around the gap.
void func_08BA5470(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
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
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    const bool too_long = 0x3FFFFFFFu - size < count;
    put(rt, frame.at(8u), size);
    give(ctx, too_long ? 1u : 0u);
    // A length error: the callee throws. Should it return, the insert goes on with the same size and count.
    if (too_long) call(rt, ctx, 0x08B5ADDCu, {0x08CA0570u, position, size, begin, count});
    const u32 grow = word(rt, size < count ? frame.at(0x10u) : frame.at(8u));
    const u32 capacity = size + grow;
    u32 new_bytes = 0xFFFFFFFCu;
    u32 buffer = 0u;
    bool allocate = true;
    if (capacity >= size) {
        new_bytes = capacity * 4u;
        allocate = capacity != 0u;
    }
    give(ctx, capacity < size ? 1u : 0u);
    if (allocate) {
        buffer = call(rt, ctx, guest::malloc, {new_bytes});
        begin = word(rt, vector);
    }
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

} // namespace st_08BA5470
} // namespace gt::game

GT_DECOMP(0x08BA5470u, gt::game::st_08BA5470::func_08BA5470, gt::ReturnKind::Word);
