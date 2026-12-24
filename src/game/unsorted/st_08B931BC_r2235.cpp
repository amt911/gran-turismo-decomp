// Structured rewrites of functions from 08B931BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B931BC_r2235 {

using namespace gt::game::structured;

namespace {

// Sets $s0 and returns what it held: the unwinder reads it from a callee's frame on a throw, and the vocabulary has no access to it.
static u32 exchange_s0_r2235(AllegrexContext &ctx, u32 value) {
    const u32 before = ctx.gpr[16];
    ctx.gpr[16] = value;
    return before;
}

} // namespace

// Inserts `count` copies of the 8-byte value at `value` before `position` of the vector (begin, end, end of storage at +0, +4, +8).
// The tail moves up in place when there is room; otherwise everything goes to a new block and the old one is freed.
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
        put(rt, value_copy + 4u, value_high);
        give(ctx, finish - position);
        if (count < after) {
            call(rt, ctx, 0x08B8E770u, {finish - count * 8u, finish, finish, frame.at(6u)});
            const u32 inserted = word(rt, count_slot);
            const u32 tail_start = finish - inserted * 8u;
            const u32 new_finish = word(rt, vector + 4u) + inserted * 8u;
            const s32 moved = signed_of(tail_start - position) >> 3;
            put(rt, vector + 4u, new_finish);
            u32 to = finish;
            u32 last_low = new_finish;
            for (s32 i = 0; i < moved; ++i) {
                const u32 from = tail_start - static_cast<u32>(i) * 8u - 8u;
                last_low = word(rt, from);
                const u32 high = word(rt, from + 4u);
                to -= 8u;
                put(rt, to, last_low);
                put(rt, to + 4u, high);
            }
            give(ctx, last_low);
            call(rt, ctx, 0x08B92974u, {position, position + word(rt, count_slot) * 8u, value_copy});
        } else {
            call(rt, ctx, 0x08B92BF8u, {finish, count - after, value_copy, frame.at(5u)});
            const u32 added = (word(rt, count_slot) - after) * 8u;
            const u32 new_finish = word(rt, vector + 4u) + added;
            put(rt, vector + 4u, new_finish);
            give(ctx, added);
            call(rt, ctx, 0x08B92BC0u, {position, finish, new_finish, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + after * 8u);
            give(ctx, after * 8u);
            call(rt, ctx, 0x08B92974u, {position, finish, value_copy});
        }
        return;
    }
    const u32 start = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(finish - start) >> 3);
    const u32 size_slot = frame.at(8u);
    put(rt, size_slot, size);
    if (0x1FFFFFFFu - size < count) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F600u});
    }
    // Grow by the larger of the current size and the count.
    const u32 length = size + (size < count ? count : size);
    u32 bytes = 0u;
    u32 block = 0u;
    u32 old_start = start;
    give(ctx, length < size ? 1u : 0u);
    if (length < size || length != 0u) {
        bytes = length < size ? 0xFFFFFFF8u : length * 8u;
        block = call(rt, ctx, guest::malloc, {bytes});
        old_start = word(rt, vector);
    }
    const u32 copied = call(rt, ctx, 0x08B92B58u, {old_start, position, block, frame.at(3u)});
    call(rt, ctx, 0x08B92B90u, {copied, word(rt, count_slot), value, frame.at(2u)});
    const u32 inserted_end = word(rt, count_slot) * 8u + copied;
    const u32 new_finish = call(rt, ctx, 0x08B92B58u, {position, word(rt, vector + 4u), inserted_end, frame.at(1u)});
    call(rt, ctx, 0x08B8E584u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_block = word(rt, vector);
    const u32 storage_end = block + bytes;
    give(ctx, storage_end);
    if (old_block != 0u) {
        call(rt, ctx, guest::free, {old_block});
        give(ctx, storage_end);
    }
    put(rt, vector + 8u, storage_end);
    put(rt, vector + 4u, new_finish);
    put(rt, vector, block);
}

// Makes a 0x2C-byte bound-call object (vtable 0x08CCE4F8) holding the three pairs of words `first`, `second` and `third`, wraps
// it in a counted pointer and hands that to 0x08A7C5C8 for `out`.
void func_08BF3EA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), out);
    const u32 record = frame.at(8u);
    const u32 first_low = word(rt, first), first_high = word(rt, first + 4u);
    const u32 second_low = word(rt, second);
    const u32 third_low = word(rt, third);
    const u32 second_high = word(rt, second + 4u);
    const u32 third_high = word(rt, third + 4u);
    call(rt, ctx, 0x08A69B3Cu, {record});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, record});
    put(rt, object, 0x08CCE4F8u);
    put(rt, object + 0x18u, first_high);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    put(rt, object + 0x28u, third_high);
    put(rt, object + 0x24u, third_low);
    call(rt, ctx, 0x08A69D68u, {record, first_low});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {word(rt, frame.at(0x10u)), frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Reads up to `digits` (t2) decimal characters between the stream iterators at a1 (begin) and a2 (end) into *a3, keeping the
// value within [t0 + 1, t1]; t3 is the stream whose locale facet at +0x6C maps characters, the caller's stack word holds the
// error flags. Returns the begin iterator {buffer, cached character} in v0 / v1; sets bit 4 of the flags on a short field.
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
    const u32 facet = call(rt, ctx, 0x08B64C80u, {stream + 0x6Cu});
    put(rt, frame.at(0x20u), facet);
    s32 scale = 10;
    if (digits != 2u) scale = digits != 4u ? 1 : 1000;
    const u32 lowest = minimum + 1u;
    put(rt, frame.at(0x10u), lowest);
    put(rt, frame.at(0x14u), end_buffer);
    u32 count = 0u;
    u32 value = 0u;
    put(rt, frame.at(0x1Cu), count);
    put(rt, frame.at(0x18u), value);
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
        u32 tail = kEnd;
        if (end_buffer != 0u) {
            if (end_cached == kEnd) {
                const u32 next = word(rt, end_buffer + 8u);
                if (next < word(rt, end_buffer + 0xCu)) {
                    end_cached = u8_at(rt, next);
                } else {
                    end_cached = call_virtual(rt, ctx, end_buffer, 0x24u, {end_buffer});
                    if (end_cached == kEnd) {
                        end_buffer = 0u;
                        put(rt, frame.at(0x14u), end_buffer);
                    }
                }
            }
            tail = end_cached;
        }
        if ((cached == kEnd) == (tail == kEnd)) break;
        if (count >= digits) break;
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
        const u32 entry = facet + (character & 0xFFu);
        u32 wide = static_cast<u32>(s8_at(rt, entry + 0x11Du));
        if (wide == 0u) {
            wide = call_virtual(rt, ctx, facet, 0x20u, {facet, character, 0x2Au});
            if (wide != 0x2Au) put8(rt, entry + 0x11Du, wide);
        }
        const u32 digit = static_cast<u32>(static_cast<s8>(wide));
        if (((digit - 0x30u) & 0xFFu) >= 10u) break;
        value = value * 10u + digit - 0x30u;
        const s32 weighted = signed_of(static_cast<u32>(scale) * value);
        put(rt, frame.at(0x18u), value);
        if (maximum < weighted) break;
        if (signed_of(static_cast<u32>(scale) + static_cast<u32>(weighted)) < signed_of(lowest)) break;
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
        ++count;
        put(rt, frame.at(0x1Cu), count);
    }
    if (digits == count) {
        put(rt, result, value);
    } else {
        const u32 errors = word(rt, frame.at(0x60u));
        put(rt, errors, word(rt, errors) | 4u);
    }
    give_pair(ctx, buffer, current);
}

// String member (a0 = string, a1 = position, a2 = count): cuts count to what is left past position, calls
// 0x08C74B68(string, position, taken, 0) and returns the string; a position past the length throws
// (0x08B5AEDC with the text at 0x08CB5908).
void func_08C75268(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 length = word(rt, word(rt, string) - 0xCu);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 callers_s0 = exchange_s0_r2235(ctx, string);
    if (length < position) {
        give(ctx, 1u);
        throw_call(frame, ctx, 0x08B5AEDCu, 0x08C752BCu, {0x08CB5908u});  // the out-of-range throw: does not return
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    call(rt, ctx, 0x08C74B68u, {string, position, taken, 0u});
    exchange_s0_r2235(ctx, callers_s0);
    give(ctx, string);
}

} // namespace st_08B931BC_r2235
} // namespace gt::game

GT_DECOMP(0x08B931BCu, gt::game::st_08B931BC_r2235::func_08B931BC, gt::ReturnKind::Word);
GT_DECOMP(0x08BF3EA4u, gt::game::st_08B931BC_r2235::func_08BF3EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C5C160u, gt::game::st_08B931BC_r2235::func_08C5C160, gt::ReturnKind::Word);
GT_DECOMP(0x08C75268u, gt::game::st_08B931BC_r2235::func_08C75268, gt::ReturnKind::Word);
