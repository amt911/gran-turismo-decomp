// Structured rewrites of functions from 08AA0CAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0CAC_r2288 {

using namespace gt::game::structured;

// a1 = mode, a2 = pointer to an object pointer. Mode 0 calls 0x08B77D5C(0); mode 1 takes *a2 (0x08A5BB7C(0x08CB28D0) when
// null), calls its virtual +0x3C on it and passes the answer to 0x08B77D5C. v0 is 1 for other modes, else the last call's.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    u32 mode = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (mode == 0u) {
        call(rt, ctx, 0x08B77D5Cu, {0u});
        mode = argument(ctx, 1);
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB28D0u});
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {result});
}

// Allocates a string block for `requested` characters over an `old` capacity: doubles old when the request exceeds it,
// rounds page-size blocks to a page, calls 0x08A5BC20(size + 0xD, 4) and stores the capacity at +4; answers the block.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    u32 wanted = requested;
    u32 old = argument(ctx, 1);
    u32 limit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (requested > limit) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, old, limit});
        old = argument(ctx, 1);
        wanted = argument(ctx, 0);
        limit = argument(ctx, 2);
    }
    u32 capacity = wanted;
    if (old < wanted) {
        const u32 doubled = old * 2u;
        if (wanted < doubled) capacity = doubled;
    }
    const u32 padded = capacity + 0x1Du;
    u32 size = capacity + 0xDu;
    if (padded >= 0x1001u && old < capacity) {
        capacity += 0x1000u - (padded & 0xFFFu);
        size = capacity + 0xDu;
        if (limit < capacity) {
            capacity = limit;
            size = 0x40000009u;
        }
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    put(rt, block + 4u, capacity);
}

// Allocates a block for `length` characters (argument 0) over an old capacity (argument 1): grows to at least double,
// rounds large blocks up to whole pages, and stores the length at block+4. Calls 0x08B5ADDC when length exceeds the maximum.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    u32 wanted = requested;
    u32 capacity = argument(ctx, 1);
    u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (max_length < requested) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, capacity, max_length});
        capacity = argument(ctx, 1);
        wanted = argument(ctx, 0);
        max_length = argument(ctx, 2);
    }
    u32 length = wanted;
    if (capacity < wanted) {
        const u32 doubled = capacity * 2u;
        if (wanted < doubled) length = doubled;
    }
    const u32 padded = length + 0x1Du;
    u32 size = length + 0xDu;
    if (padded >= 0x1001u && capacity < length) {
        length += 0x1000u - (padded & 0xFFFu);
        size = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            size = 0x40000009u;
        }
    }
    u32 block;
    if (size == 0u) {
        give(ctx, 0u);
        block = 0u;
    } else {
        block = call(rt, ctx, 0x08B35DA0u, {size});
    }
    put(rt, block + 4u, length);
}

// Reserves room for a1 4-byte elements in the vector a0 {begin, end, capacity end}; more than 0x3FFFFFFF raises the
// length error 0x08B5ADDC. When the capacity is too small it moves the elements to a fresh block, frees the old one
// and stores the new pointers. Returns 1 if it had to grow, else 0; when it grew, v0 is the new end pointer.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {31u, 0x28u}});
    if (0x3FFFFFFFu < count) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u});
        count = argument(ctx, 1);
    }
    const u32 limit = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(limit - begin) >> 2);
    if (capacity >= count) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 bytes = count * 4u;
    const u32 size_words = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    const u32 old_words = static_cast<u32>(signed_of(word(rt, vector + 8u) - old) >> 2);
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, old_words * 4u, 4u});
    const u32 new_end = fresh + size_words * 4u;
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
}

// vector<char>::insert(vector a0 {begin, end, capacity end}, position a1, byte pointer a2). With spare room the tail
// moves up by one byte in place; otherwise the buffer is doubled, both halves copied around the byte and the old one freed.
void func_08C24AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {31u, 0x24u}});
    const u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        u32 old_end = end;
        if (end != 0u) {
            put8(rt, end, u8_at(rt, end - 1u));
            old_end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, old_end + 1u);
        const u32 count = old_end - 1u - position;
        const u32 byte = u8_at(rt, source);
        call(rt, ctx, 0x08B79BACu, {old_end - count, position, count});
        put8(rt, position, byte);
        return;
    }
    u32 size = end - word(rt, vector);
    if (size == 0xFFFFFFFFu) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB09FCu});
        size = argument(ctx, 0);  // the original goes on with whatever the callee left in a0
    }
    u32 bytes = 1u;
    if (size != 0u) {
        bytes = size << 1;
        if (bytes < size) bytes = 0xFFFFFFFFu;
    }
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08C24A38u, {word(rt, vector), position, buffer, frame.at(2u)});
    if (gap != 0u) put8(rt, gap, u8_at(rt, source));
    const u32 new_end = call(rt, ctx, 0x08C24A38u, {position, word(rt, vector + 4u), gap + 1u, frame.at(1u)});
    call(rt, ctx, 0x08C24A18u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 old_capacity_end = word(rt, vector + 8u);
    if (old_buffer != 0u) call(rt, ctx, 0x08A5BC54u, {old_buffer, old_capacity_end - old_buffer, 4u});
    give(ctx, buffer + bytes);
    put(rt, vector + 8u, buffer + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
}

} // namespace st_08AA0CAC_r2288
} // namespace gt::game

GT_DECOMP(0x08AA0CACu, gt::game::st_08AA0CAC_r2288::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B8543Cu, gt::game::st_08AA0CAC_r2288::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08AA0CAC_r2288::func_08B93B20, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08AA0CAC_r2288::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08AA0CAC_r2288::func_08C24AEC, gt::ReturnKind::Word);
