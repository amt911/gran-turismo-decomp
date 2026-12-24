// Structured rewrites of functions from 08C219C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C219C4_r2281 {

using namespace gt::game::structured;

// Reserves room for a1 4-byte elements in the vector a0 {begin, end, capacity end}; more than 0x3FFFFFFF raises the
// length error 0x08B5ADDC. When the capacity is too small it moves the elements to a fresh block, frees the old one
// and stores the new pointers. Returns 1 if it had to grow, else 0; when it grew, v0 is the new end pointer.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x3FFFFFFFu < count) {
        // The callee is expected to return; it leaves the count in a1.
        count = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u}).a1;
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

// Reserves room for a1 16-byte elements in the vector a0 {begin, end, capacity end}; more than 0x0FFFFFFF raises the
// length error 0x08B5ADDC. Returns 1 if it had to grow, else 0; when it grew, v0 is the new end pointer.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        wanted = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu}).a1;
    }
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
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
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
// the virtual at +0x18 is called with the byte. A built one reads the table entry. Without an object it calls 0x08B5A9FC.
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
        give(ctx, static_cast<u32>(static_cast<s32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu)))));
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

// Reads up to `digits` (t2) decimal characters between the stream iterators at a1 (begin) and a2 (end) into *a3, keeping
// the value within [t0 + 1, t1]; t3 is the stream whose locale facet at +0x6C maps characters, the caller's stack word
// holds the error flags. Returns the begin iterator {buffer, cached character} in v0 / v1; sets bit 4 of the flags on a
// short field.
void func_08C5C160(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEnd = 0xFFFFFFFFu;
    const u32 begin = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 result = argument(ctx, 3);
    const u32 minimum = argument(ctx, 4);
    const s32 maximum = signed_of(argument(ctx, 5));
    const u32 digits = argument(ctx, 6);
    const u32 stream = argument(ctx, 7);
    GuestFrame frame(ctx, 0x60u);
    Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {21u, 0x44u},
                                 {22u, 0x48u}, {23u, 0x4Cu}, {30u, 0x50u}, {31u, 0x54u}});
    put(rt, frame.at(0x24u), result);
    put(rt, frame.at(0x28u), static_cast<u32>(maximum));
    u32 buffer = word(rt, begin);
    u32 end_buffer = word(rt, end);
    u32 cached = word(rt, begin + 4u);
    u32 end_cached = word(rt, end + 4u);
    put(rt, frame.at(0x20u), call(rt, ctx, 0x08B64C80u, {stream + 0x6Cu}));
    s32 scale = 10;
    if (digits != 2u) scale = digits != 4u ? 1 : 1000;
    const u32 lowest = minimum + 1u;
    put(rt, frame.at(0x10u), lowest);
    put(rt, frame.at(0x14u), end_buffer);
    put(rt, frame.at(0x1Cu), 0u);  // characters read
    put(rt, frame.at(0x18u), 0u);  // value
    u32 current = end_buffer;  // the character to consume
    for (;;) {
        // Read the next character of the begin iterator (the buffer's get area, else its virtual underflow).
        if (buffer == 0u) {
            current = cached;
            cached = kEnd;
        } else {
            if (cached == kEnd) {
                const u32 next = word(rt, buffer + 8u);
                if (next < word(rt, buffer + 0xCu)) {
                    cached = u8_at(rt, next);
                } else {
                    cached = call_virtual(rt, ctx, buffer, 0x24u, {buffer});
                    if (cached == kEnd) buffer = 0u;
                }
            }
            current = cached;
        }
        // Peek at the end iterator's next character.
        end_buffer = word(rt, frame.at(0x14u));
        u32 tail = kEnd;
        if (end_buffer != 0u) {
            if (end_cached == kEnd) {
                const u32 next = word(rt, end_buffer + 8u);
                if (next < word(rt, end_buffer + 0xCu)) {
                    end_cached = u8_at(rt, next);
                } else {
                    end_cached = call_virtual(rt, ctx, end_buffer, 0x24u, {end_buffer});
                    if (end_cached == kEnd) {
                        put(rt, frame.at(0x14u), 0u);
                    }
                }
            }
            tail = end_cached;
        }
        if ((cached == kEnd) == (tail == kEnd)) break;
        if (word(rt, frame.at(0x1Cu)) >= digits) break;
        // Consume it.
        u32 character = kEnd;
        if (buffer != 0u) {
            if (current == kEnd) {
                const u32 next = word(rt, buffer + 8u);
                if (next < word(rt, buffer + 0xCu)) {
                    current = u8_at(rt, next);
                } else {
                    current = call_virtual(rt, ctx, buffer, 0x24u, {buffer});
                    if (current == kEnd) buffer = 0u;
                }
            }
            if (buffer != 0u) character = static_cast<u32>(static_cast<s8>(current));
        }
        const u32 entry = word(rt, frame.at(0x20u)) + (character & 0xFFu);
        u32 wide = static_cast<u32>(s8_at(rt, entry + 0x11Du));
        if (wide == 0u) {
            const u32 facet = word(rt, frame.at(0x20u));
            wide = call_virtual(rt, ctx, facet, 0x20u, {facet, character, 0x2Au});
            if (wide != 0x2Au) put8(rt, entry + 0x11Du, wide);
        }
        const u32 digit = static_cast<u32>(static_cast<s8>(wide));
        if (((digit - 0x30u) & 0xFFu) >= 10u) break;
        const u32 value = word(rt, frame.at(0x18u)) * 10u + digit - 0x30u;
        const s32 weighted = signed_of(static_cast<u32>(scale) * value);
        put(rt, frame.at(0x18u), value);
        if (s32_at(rt, frame.at(0x28u)) < weighted) break;
        if (signed_of(static_cast<u32>(scale) + static_cast<u32>(weighted)) < s32_at(rt, frame.at(0x10u))) break;
        scale /= 10;
        if (buffer != 0u) {
            const u32 next = word(rt, buffer + 8u);
            if (next < word(rt, buffer + 0xCu)) {
                put(rt, buffer + 8u, next + 1u);
            } else {
                call_virtual(rt, ctx, buffer, 0x28u, {buffer});
            }
            current = kEnd;
        }
        cached = current;
        put(rt, frame.at(0x1Cu), word(rt, frame.at(0x1Cu)) + 1u);
    }
    if (digits == word(rt, frame.at(0x1Cu))) {
        const u32 value = word(rt, frame.at(0x18u));
        put(rt, word(rt, frame.at(0x24u)), value);
    } else {
        const u32 errors = word(rt, frame.at(0x60u));
        put(rt, errors, word(rt, errors) | 4u);
    }
    give_pair(ctx, buffer, current);
}

} // namespace st_08C219C4_r2281
} // namespace gt::game

GT_DECOMP(0x08C219C4u, gt::game::st_08C219C4_r2281::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08C219C4_r2281::func_08C24AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08C219C4_r2281::func_08C4F32C, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08C219C4_r2281::func_08C5477C, gt::ReturnKind::Word);
GT_DECOMP(0x08C5C160u, gt::game::st_08C219C4_r2281::func_08C5C160, gt::ReturnKind::Word);
