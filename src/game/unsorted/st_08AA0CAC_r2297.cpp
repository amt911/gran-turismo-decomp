// Structured rewrites of functions from 08AA0CAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0CAC_r2297 {

using namespace gt::game::structured;

// Mode switch on a1: mode 0 calls 0x08B77D5C(0) and then tests the a1 that call leaves; mode 1 takes the object
// at *a2 (calling 0x08A5BB7C when null), calls its virtual +0x3C and passes the answer to 0x08B77D5C.
// Any other mode returns 1 (give 1 before the return, as the original's addiu sets v0).
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (argument(ctx, 1) == 0u) call(rt, ctx, 0x08B77D5Cu, {0u});
    // Read after the call: the original tests whatever a1 holds by then.
    if (argument(ctx, 1) != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 object = word(rt, argument(ctx, 2));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB28D0u});
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {answer});
}

// Allocates a block for a0 characters over old capacity a1: grows to at least double, rounds large blocks up to whole
// pages, calls 0x08A5BC20(size, 4) and stores the capacity at +4; answers the block. The error call 0x08B5ADDC takes
// (message, limit, a1 = old capacity): its a0 is the message address, not the size; after it the original uses the a0
// and a1 the error call leaves (a1 is the capacity to compare against, a0 the new size).
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    u32 needed = requested;
    u32 old = argument(ctx, 1);
    const u32 limit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (limit < requested) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, limit, old});
        // The original goes on with the a0 and a1 the error call leaves.
        needed = argument(ctx, 0);
        old = argument(ctx, 1);
    }
    u32 capacity = requested;
    if (old < needed) {
        const u32 doubled = old * 2u;
        if (needed < doubled) capacity = doubled;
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
// pages, calls 0x08B35DA0(size) unless size is zero and stores the length at +4; answers the block. The error call
// 0x08B5ADDC takes (message, limit, a1 = old capacity); the original goes on with the a0 and a1 it leaves.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    u32 needed = requested;
    u32 old = argument(ctx, 1);
    const u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (max_length < requested) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, max_length, old});
        // The original goes on with the a0 and a1 the error call leaves.
        needed = argument(ctx, 0);
        old = argument(ctx, 1);
    }
    u32 length = requested;
    if (old < needed) {
        const u32 doubled = old * 2u;
        if (needed < doubled) length = doubled;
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
    u32 block = 0u;
    give(ctx, 0u);
    if (size != 0u) block = call(rt, ctx, 0x08B35DA0u, {size});
    put(rt, block + 4u, length);
}

// Reserves room for a1 4-byte elements in vector a0 {begin, end, capacity end}; more than 0x3FFFFFFF raises error
// 0x08B5ADDC. When capacity is too small it moves the elements to a fresh block, frees the old one, stores the new
// pointers and returns the new end; otherwise returns 0 (the failed comparison).
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    if (0x3FFFFFFFu < argument(ctx, 1)) call(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u});
    // The capacity test uses the a0 and a1 the error call leaves; the stores below use the original vector.
    const u32 source = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 capacity_end = word(rt, source + 8u);
    const u32 begin = word(rt, source);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 2);
    if (capacity >= count) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, source + 4u);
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

// Reserves room for a1 16-byte elements in vector a0 {begin, end, capacity end}; more than 0x0FFFFFFF raises error
// 0x08B5ADDC. When capacity is too small it moves the elements to a fresh block (0x08B35DA0 when wanted != 0), frees
// the old one, stores the new pointers and returns the new end; otherwise returns 0.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < argument(ctx, 1)) call(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});
    // The capacity test uses the a0 and a1 the error call leaves; the stores below use the original vector.
    const u32 source = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    const u32 capacity_end = word(rt, source + 8u);
    const u32 begin = word(rt, source);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (capacity >= wanted) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, source + 4u);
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

// (a0 = this, a1 = a signed byte): the object at +0x7C holds a 256-byte table at +0x1D and a flag at +0x1C (0 empty,
// 1 built, 2 mismatch). An empty table is filled 0..255, built by the virtual at +0x1C and compared with memcmp; then
// the virtual at +0x18 is called with the byte and its answer sign-extended. A built one reads the table entry. Without
// an object it calls 0x08B5A9FC and runs on into 0x08C54880, whose v0 is returned as it is.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {self, byte});
        call(rt, ctx, 0x08C54880u);
        return;
    }
    if (s8_at(rt, object + 0x1Cu) != 0) {
        give(ctx, static_cast<u32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu))));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, frame.at(0u) + i, i);
    const u32 table = object + 0x1Du;
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, frame.at(0u), frame.at(0x100u), table});
    put8(rt, object + 0x1Cu, 1u);
    const u32 mismatch = call(rt, ctx, 0x08B36170u, {frame.at(0u), table, 0x100u});
    if (mismatch != 0u) put8(rt, object + 0x1Cu, 2u);
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, byte});
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s8>(given(ctx)))));
}

} // namespace st_08AA0CAC_r2297
} // namespace gt::game

GT_DECOMP(0x08AA0CACu, gt::game::st_08AA0CAC_r2297::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B8543Cu, gt::game::st_08AA0CAC_r2297::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08AA0CAC_r2297::func_08B93B20, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08AA0CAC_r2297::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08AA0CAC_r2297::func_08C4F32C, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08AA0CAC_r2297::func_08C5477C, gt::ReturnKind::Word);
