// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Appends `count` characters at `chars` to the string (length at text-0xC, capacity -8, shares -4), making room first when it
// is too small or shared. `chars` may point into the string itself.
GT_FUNCTION(0x08B952A8u, func_08B952A8, Void, (Game &game, u32 string, u32 chars, u32 count)) {
    Frame frame(game, 0x20u);
    if (count == 0u) return;
    u32 text = word(game, string);
    u32 length = word(game, text - 0xCu);
    u32 capacity;
    if (0x3FFFFFFCu - length < count) {
        // The call throws. Should it return, the original goes on with what it leaves in the registers.
        const GuestResult report = call_address(game, 0x08B5ADDCu, {0x08C9F710u, length, count});
        length = report.a1;
        capacity = report.v0;
        text = report.v1;
    } else {
        capacity = word(game, text - 8u);
    }
    const u32 total = count + length;
    if (capacity < total || s32_at(game, text - 4u) > 0) {
        if (chars < text || text + length < chars) {
            func_08B951FC(game, string, total);
            text = word(game, string);
        } else {
            const u32 offset = chars - text;
            func_08B951FC(game, string, total);
            text = word(game, string);
            chars = text + offset;
        }
    }
    const u32 end = text + word(game, text - 0xCu);
    if (count == 1u) {
        put8(game, end, u8_at(game, chars));
    } else {
        gt_libc_memcpy(game, end, chars, count);
    }
    text = word(game, string);
    put(game, text - 4u, 0u);
    put(game, text - 0xCu, total);
    put8(game, text + total, u8_at(game, 0x08CBF760u));
}

// Reserves room for `count` 4-byte elements in the vector {begin, end, capacity end}; more than 0x3FFFFFFF raises an error.
// When it has to grow, it moves the elements to a new block and frees the old one.
GT_FUNCTION(0x08C219C4u, func_08C219C4, Void, (Game &game, u32 vector, u32 count)) {
    Frame frame(game, 0x30u);
    u32 pointer = vector;
    if (0x3FFFFFFFu < count) {
        const GuestResult report = call_address(game, 0x08B5ADDCu, {0x08CB02C0u, count});
        count = report.a1;
        pointer = 0x08CB02C0u;
    }
    const u32 begin = word(game, pointer);
    const u32 capacity = static_cast<u32>(signed_of(word(game, pointer + 8u) - begin) >> 2);
    if (capacity >= count) return;
    const u32 end = word(game, pointer + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 bytes = count * 4u;
    const u32 fresh = func_08A5BC20(game, bytes, 4u);
    func_08B856F4(game, begin, end, fresh);
    func_08B856B0(game, word(game, vector), word(game, vector + 4u), frame.at(0x1u));
    const u32 old = word(game, vector);
    if (old != 0u) func_08A5BC54(game, old);
    put(game, vector + 8u, fresh + bytes);
    put(game, vector + 4u, fresh + size * 4u);
    put(game, vector, fresh);
}

// Reserves room for `wanted` 16-byte elements in the vector {begin, end, capacity end}. More than 0x0FFFFFFF raises the
// length error.
GT_FUNCTION(0x08C4F32Cu, func_08C4F32C, Void, (Game &game, u32 vector, u32 wanted)) {
    Frame frame(game, 0x30u);
    u32 pointer = vector;
    if (0x0FFFFFFFu < wanted) {
        const GuestResult report = call_address(game, 0x08B5ADDCu, {0x08CB538Cu, wanted});
        wanted = report.a1;
        pointer = 0x08CB538Cu;
    }
    const u32 capacity_end = word(game, pointer + 8u);
    const u32 begin = word(game, pointer);
    if (static_cast<u32>(signed_of(capacity_end - begin) >> 4) >= wanted) return;
    const u32 end = word(game, pointer + 4u);
    const s32 size = signed_of(end - begin) >> 4;
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    func_08C4F268(game, begin, end, storage);
    func_08C4F218(game, word(game, vector), word(game, vector + 4u));
    const u32 old_storage = word(game, vector);
    const u32 used = static_cast<u32>(size) * 16u;
    if (old_storage != 0u) gt_libc_free(game, old_storage);
    put(game, vector + 8u, storage + bytes);
    put(game, vector + 4u, storage + used);
    put(game, vector, storage);
}

} // namespace gt::game
