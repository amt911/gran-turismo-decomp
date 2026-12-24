// Structured rewrites of functions from 08C2A304 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C2A304_r257 {

using namespace gt::game::structured;

// Calls a pointer-to-member function (odd word = vtable slot) on a0->+0x14 receiver through the scratch block 0x08A87380
// fills at sp+4, then a second pointer-to-member on its result, stores the result through 0x08B8C564 and resets out.
// Arguments: a0 = object, a1 = output shared pointer, a2 = pointer to the receiver, t0 = argument for 0x08A87380.
void func_08C2A304(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 receiver_ptr = argument(ctx, 2);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(4u);
    call(rt, ctx, 0x08A87380u, {scratch, extra});
    const u32 member1 = word(rt, self + 0x18u);
    const u32 receiver = word(rt, receiver_ptr);
    const u32 offset1 = word(rt, self + 0x14u);
    const u32 this1 = receiver + static_cast<u32>(signed_of(member1) >> 1);
    u32 target1 = offset1;
    if ((member1 & 1u) != 0u) {
        const u32 entry = word(rt, this1) + offset1;
        target1 = word(rt, entry);
        give(ctx, entry);
    }
    const u32 result1 = call(rt, ctx, target1, {this1, member1, offset1, target1});
    const u32 member2 = word(rt, self + 0x20u);
    const u32 this2 = result1 + static_cast<u32>(signed_of(member2) >> 1);
    u32 target2;
    if ((member2 & 1u) != 0u) {
        const u32 offset2 = word(rt, self + 0x1Cu);
        target2 = word(rt, word(rt, this2) + offset2);
    } else {
        target2 = word(rt, self + 0x1Cu);
    }
    const u32 result2 = call_pointer(rt, ctx, target2, {this2, scratch});
    call(rt, ctx, 0x08B8C564u, {frame.at(0u), result2});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {scratch});
}

// Searches the tree at root+4 (nodes at +8 / +0xC, key word at +0x10) for the key held by the holder at a1: walks left
// while key < node key, right otherwise, and returns the node (or the slot where it would go).
void func_08C2B09C(Runtime &rt, AllegrexContext &ctx) {
    const u32 root = argument(ctx, 0);
    u32 node = word(rt, root + 8u);
    u32 slot = root + 4u;
    if (node != 0u) {
        const u32 key = word(rt, argument(ctx, 1));
        while (node != 0u) {
            if (key < word(rt, node + 0x10u)) {
                slot = node;
                node = word(rt, node + 8u);
            } else {
                node = word(rt, node + 0xCu);
            }
        }
    }
    give(ctx, slot);
}

// Vector insert: puts a copy of the 0xC-byte element at `value` {word, holder at +4, byte at +8} before `position` in the
// vector {begin, end, capacity end}, growing the buffer when it is full.
void func_08C356C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        // Exact division by 12: a quarter of the bytes times the inverse of 3.
        u32 length = static_cast<u32>(signed_of(end - word(rt, vector)) >> 2) * 0xAAAAAAABu;
        if (length == 0x15555555u) length = call(rt, ctx, 0x08B5ADDCu, {0x08CB398Cu});
        const u32 capacity = length == 0u ? 1u : length * 2u;
        const u32 bytes = length != 0u && capacity < length ? 0xFFFFFFFCu : capacity * 12u;
        const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 placed = call(rt, ctx, 0x08C3564Cu, {word(rt, vector), position, buffer, frame.at(2u)});
        if (placed != 0u) {
            put(rt, placed, word(rt, value));
            call(rt, ctx, 0x08AAE214u, {placed + 4u, value + 4u});
            put8(rt, placed + 8u, u8_at(rt, value + 8u));
        }
        const u32 new_end =
            call(rt, ctx, 0x08C3564Cu, {position, word(rt, vector + 4u), placed + 0xCu, frame.at(1u)});
        call(rt, ctx, 0x08C35198u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
        const u32 old_begin = word(rt, vector);
        const s32 old_words = signed_of(word(rt, vector + 8u) - old_begin) >> 2;
        if (old_begin != 0u) call(rt, ctx, 0x08A5BC54u, {old_begin, static_cast<u32>(old_words) * 4u, 4u});
        put(rt, vector + 8u, buffer + bytes);
        put(rt, vector + 4u, new_end);
        put(rt, vector, buffer);
        give(ctx, buffer + bytes);
        return;
    }
    if (end != 0u) {
        const u32 last = end - 0xCu;
        put(rt, end, word(rt, last));
        call(rt, ctx, 0x08AAE214u, {end + 4u, last + 4u});
        put8(rt, end + 8u, u8_at(rt, last + 8u));
        end = word(rt, vector + 4u);
    }
    put(rt, vector + 4u, end + 0xCu);
    const u32 copy = frame.at(4u);
    const u32 copy_holder = frame.at(8u);
    put(rt, copy, word(rt, value));
    call(rt, ctx, 0x08AAE214u, {copy_holder, value + 4u});
    const u32 new_end = word(rt, vector + 4u);
    const u32 flag = u8_at(rt, value + 8u);
    u32 destination = new_end - 0x18u;
    const s32 count = signed_of(static_cast<u32>(signed_of(destination - position) >> 2) * 0xAAAAAAABu);
    put8(rt, copy + 8u, flag);
    for (s32 i = 0; i < count; ++i) {
        const u32 source = destination - 0xCu;
        put(rt, destination, word(rt, source));
        if (destination + 4u != source + 4u)
            call(rt, ctx, 0x08A5BAD8u, {destination + 4u, word(rt, source + 4u)});
        put8(rt, destination + 8u, u8_at(rt, source + 8u));
        destination = source;
    }
    put(rt, position, word(rt, copy));
    if (position + 4u != copy_holder) call(rt, ctx, 0x08A5BAD8u, {position + 4u, word(rt, copy_holder)});
    const u32 copy_flag = u8_at(rt, copy + 8u);
    put8(rt, position + 8u, copy_flag);
    give(ctx, copy_flag);
    call(rt, ctx, 0x08A5B9ECu, {copy_holder});
}

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end}: moves them to a new block and frees the old one.
// A negative count goes to the length error 0x08B5ADDC.
void func_08C4A4AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 source = vector;
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) < 0) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu});
        source = argument(ctx, 0);
        count = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, source + 8u);
    const u32 begin = word(rt, source);
    if (!(static_cast<u32>(signed_of(capacity_end - begin) >> 1) < count)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, source + 4u);
    const s32 size = signed_of(end - begin) >> 1;
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = call(rt, ctx, guest::malloc, {bytes});
    } else {
        give(ctx, end - begin);
    }
    call(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, vector);
    if (old_block != 0u) {
        give(ctx, static_cast<u32>(size) * 2u);
        call(rt, ctx, guest::free, {old_block});
    }
    const u32 new_end = block + static_cast<u32>(size) * 2u;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, new_end);
}

// Copies count 4-byte elements (two halfwords each) from source to destination; skips stores when destination is null.
// v0 is the first halfword of the last element copied (untouched when nothing is copied).
void func_08C4ADF0(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    for (u32 index = 0u; index != count; ++index) {
        if (destination != 0u) {
            const u32 low = u16_at(rt, source);
            const u32 high = u16_at(rt, source + 2u);
            put16(rt, destination, low);
            put16(rt, destination + 2u, high);
            give(ctx, low);
        }
        destination += 4u;
    }
}

// reserve(vector {begin, end, capacity end}, wanted) for 16-byte elements: moves them to new storage when the capacity is
// below `wanted`; more than 0x0FFFFFFF elements raises the length error.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 source = vector;
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});
        source = argument(ctx, 0);
        wanted = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, source + 8u);
    const u32 begin = word(rt, source);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < wanted)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, source + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, guest::malloc, {bytes});
    } else {
        give(ctx, end - begin);
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    if (old_storage != 0u) {
        give(ctx, size * 16u);
        call(rt, ctx, guest::free, {old_storage});
    }
    const u32 new_end = storage + size * 16u;
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, new_end);
}

} // namespace st_08C2A304_r257
} // namespace gt::game

GT_DECOMP(0x08C2A304u, gt::game::st_08C2A304_r257::func_08C2A304, gt::ReturnKind::Word);
GT_DECOMP(0x08C2B09Cu, gt::game::st_08C2A304_r257::func_08C2B09C, gt::ReturnKind::Word);
GT_DECOMP(0x08C356C8u, gt::game::st_08C2A304_r257::func_08C356C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C4A4ACu, gt::game::st_08C2A304_r257::func_08C4A4AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4ADF0u, gt::game::st_08C2A304_r257::func_08C4ADF0, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08C2A304_r257::func_08C4F32C, gt::ReturnKind::Word);
