// Structured rewrites of functions from 08AA0CAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0CAC_r2292 {

using namespace gt::game::structured;

// Mode switch on a1: mode 0 calls 0x08B77D5C(0); mode 1 takes the object at *a2 (calling 0x08A5BB7C(0x08CB28D0)
// when null), calls its virtual +0x3C on it and passes the answer to 0x08B77D5C. Other modes return 1 in v0.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (mode == 0u) call(rt, ctx, 0x08B77D5Cu, {0u});
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    u32 object = word(rt, slot);
    if (object == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CB28D0u});
        object = word(rt, slot);
    }
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {answer});
}

// Allocates a block for a0 characters over old capacity a1: grows to at least double, rounds large blocks up to whole
// pages, calls 0x08A5BC20(size, 4) and stores the capacity at +4; answers the block.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    const u32 old = argument(ctx, 1);
    const u32 limit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (requested > limit) call(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, old, limit});
    u32 capacity = requested;
    if (old < requested) {
        const u32 doubled = old * 2u;
        if (requested < doubled) capacity = doubled;
    }
    u32 size = capacity + 0xDu;
    const u32 padded = capacity + 0x1Du;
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

// Allocates a block for a0 characters over old capacity a1: grows to at least double, rounds large blocks up to whole
// pages, calls 0x08B35DA0(size) unless size is zero and stores the length at +4; answers the block.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    const u32 old = argument(ctx, 1);
    const u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (max_length < requested) call(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, old, max_length});
    u32 length = requested;
    if (old < requested) {
        const u32 doubled = old * 2u;
        if (requested < doubled) length = doubled;
    }
    u32 size = length + 0xDu;
    const u32 padded = length + 0x1Du;
    if (padded >= 0x1001u && old < length) {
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

// Reserves room for a1 4-byte elements in vector a0 {begin, end, capacity end}; more than 0x3FFFFFFF raises error
// 0x08B5ADDC. When capacity is too small it moves the elements to a fresh block, frees the old one, stores the new
// pointers and returns the new end; otherwise returns 0 (the failed comparison).
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x3FFFFFFFu < count) call(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u});
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 2);
    if (capacity >= count) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 bytes = count * 4u;
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    if (old != 0u) {
        const u32 old_bytes = static_cast<u32>(signed_of(word(rt, vector + 8u) - old) >> 2) * 4u;
        call(rt, ctx, 0x08A5BC54u, {old, old_bytes, 4u});
    }
    const u32 new_end = fresh + size * 4u;
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
}

// vector<char>::insert(vector a0 {begin, end, capacity end}, position a1, byte pointer a2). With spare room the tail
// moves up by one byte in place; otherwise the buffer is doubled, both halves copied around the byte and the old one
// freed. v0 is the new capacity end after growing, else the result of 0x08B79BAC.
void func_08C24AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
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
        call(rt, ctx, 0x08B79BACu, {old_end - count, position, count});
        put8(rt, position, byte);
        return;
    }
    const u32 size = end - word(rt, vector);
    if (size == 0xFFFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08CB09FCu});
    u32 bytes = 1u;
    if (size != 0u) {
        bytes = size * 2u;
        if (bytes < size) bytes = 0xFFFFFFFFu;
    }
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08C24A38u, {word(rt, vector), position, buffer, frame.at(2u)});
    if (gap != 0u) {
        const u32 byte = u8_at(rt, source);
        put8(rt, gap, byte);
    }
    const u32 new_end = call(rt, ctx, 0x08C24A38u, {position, word(rt, vector + 4u), gap + 1u, frame.at(1u)});
    call(rt, ctx, 0x08C24A18u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 old_capacity_end = word(rt, vector + 8u);
    if (old_buffer != 0u) call(rt, ctx, 0x08A5BC54u, {old_buffer, old_capacity_end - old_buffer, 4u});
    const u32 capacity_end = buffer + bytes;
    put(rt, vector + 8u, capacity_end);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
    give(ctx, capacity_end);
}

// Reserves room for a1 16-byte elements in vector a0 {begin, end, capacity end}; more than 0x0FFFFFFF raises error
// 0x08B5ADDC. When capacity is too small it moves the elements to a fresh block (0x08B35DA0 when wanted != 0), frees
// the old one, stores the new pointers and returns the new end; otherwise returns 0.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) call(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (capacity >= wanted) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    call(rt, ctx, 0x08C4F218u, {word(rt, vector), word(rt, vector + 4u), frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    if (old_storage != 0u) call(rt, ctx, 0x08B35254u, {old_storage});
    const u32 new_end = storage + size * 16u;
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, new_end);
}

} // namespace st_08AA0CAC_r2292
} // namespace gt::game

GT_DECOMP(0x08AA0CACu, gt::game::st_08AA0CAC_r2292::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B8543Cu, gt::game::st_08AA0CAC_r2292::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08AA0CAC_r2292::func_08B93B20, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08AA0CAC_r2292::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08AA0CAC_r2292::func_08C24AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08AA0CAC_r2292::func_08C4F32C, gt::ReturnKind::Word);
