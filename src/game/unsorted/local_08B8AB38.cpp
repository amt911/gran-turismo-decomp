// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// What one element type of the vector uses. Kind 0: halfword, 1: word, 2: float, 3: byte.
struct FillInsertRow {
    void (*move_tail)(Game &, u32, u32, u32);
    void (*fill)(Game &, u32, u32, u32);
    void (*fill_uninitialized)(Game &, u32, u32, u32);
    void (*copy_uninitialized)(Game &, u32, u32, u32);
    u32 (*copy_block)(Game &, u32, u32, u32);
    void (*fill_block)(Game &, u32, u32, u32);
    void (*destroy_range)(Game &, u32, u32);
    u32 message;
    u32 kind;
    bool plain;  // the block comes from and goes back to the C library
};

// The part of fill_insert that moves the vector to a larger block.
void fill_insert_grow(Game &game, const FillInsertRow &row, u32 shift, Frame &frame, u32 vector, u32 position, u32 count, u32 value) {
    const u32 end = word(game, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> shift);
    put(game, frame.at(8u), size);
    if ((0xFFFFFFFFu >> shift) - size < count) func_08B5ADDC(game, row.message);
    const u32 sum = size + (size < count ? count : size);
    const bool overflow = sum < size;
    u32 bytes = overflow ? 0u - (1u << shift) : sum << shift;
    u32 block = 0u;
    if (!row.plain) {
        block = func_08A5BC20(game, bytes, 4u);
    } else {
        if (!overflow && sum == 0u) bytes = 0u;
        if (overflow || sum != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    const u32 first = row.copy_block(game, word(game, vector), position, block);
    row.fill_block(game, first, word(game, frame.at(0x10u)), value);
    const u32 last = row.copy_block(game, position, word(game, vector + 4u), (word(game, frame.at(0x10u)) << shift) + first);
    row.destroy_range(game, word(game, vector), word(game, vector + 4u));
    const u32 old_begin = word(game, vector);
    word(game, vector + 8u);
    if (old_begin != 0u) {
        if (row.plain) {
            gt_libc_free(game, old_begin);
        } else {
            func_08A5BC54(game, old_begin);
        }
    }
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, last);
    put(game, vector, block);
}

// Inserts `count` copies of the element at `value` before `position` of the vector (begin, end, capacity end).
void fill_insert_scalar(Game &game, const FillInsertRow &row, u32 vector, u32 position, u32 count, u32 value) {
    const u32 shift = row.kind == 0u ? 1u : (row.kind == 3u ? 0u : 2u);
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 end = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> shift);
    if (room < count) {
        fill_insert_grow(game, row, shift, frame, vector, position, count, value);
        return;
    }
    const u32 copy = frame.at(8u);
    const u32 tail = static_cast<u32>(signed_of(end - position) >> shift);
    if (row.kind == 0u) {
        put16(game, copy, u16_at(game, value));
    } else if (row.kind == 3u) {
        put8(game, copy, u8_at(game, value));
    } else {
        put(game, copy, word(game, value));
        if (row.kind == 2u) float_before(game, float_at(game, value));
    }
    if (count < tail) {
        row.move_tail(game, end - (count << shift), end, end);
        const u32 step = word(game, frame.at(0x10u)) << shift;  // the count is read back from the frame after each call
        const u32 bytes = (end - step - position) & ~((1u << shift) - 1u);
        put(game, vector + 4u, word(game, vector + 4u) + step);
        gt_libc_memmove(game, end - bytes, position, bytes);
        row.fill(game, position, position + (word(game, frame.at(0x10u)) << shift), copy);
    } else {
        row.fill_uninitialized(game, end, count - tail, copy);
        const u32 new_end = word(game, vector + 4u) + ((word(game, frame.at(0x10u)) - tail) << shift);
        put(game, vector + 4u, new_end);
        row.copy_uninitialized(game, position, end, new_end);
        put(game, vector + 4u, word(game, vector + 4u) + (tail << shift));
        row.fill(game, position, end, copy);
    }
}

} // namespace

// Vector fill-insert for halfword elements: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08B8AB38u, func_08B8AB38, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    static constexpr FillInsertRow row{func_08B8A6AC, func_08B8A6D8, func_08B8A684, func_08B8A6FC, func_08B8A7F8, func_08B8A7D0, func_08B8A644,
                                       0x08C99680u, 0u, false};
    fill_insert_scalar(game, row, vector, position, count, value);
}

// Vector fill-insert for float elements: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08BEF324u, func_08BEF324, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    static constexpr FillInsertRow row{func_08BEF114, func_08BEF068, func_08BEF0EC, func_08BEF0BC, func_08BEF178, func_08BEF150, func_08BEEA84,
                                       0x08CA3870u, 2u, false};
    fill_insert_scalar(game, row, vector, position, count, value);
}

// Vector fill-insert for word elements: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08BFB68Cu, func_08BFB68C, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    static constexpr FillInsertRow row{func_08BF8DBC, func_08BF8E18, func_08BF8D94, func_08BF8E3C, func_08BF91E8, func_08BF9218, func_08BF8B48,
                                       0x08CA5158u, 1u, false};
    fill_insert_scalar(game, row, vector, position, count, value);
}

// Vector fill-insert for byte elements: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08C01FB8u, func_08C01FB8, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    static constexpr FillInsertRow row{func_08C01F20, func_08C01EDC, func_08C01F54, func_08C01F80, func_08C01EA4, func_08C01E78, func_08C01F00,
                                       0x08CA6734u, 3u, false};
    fill_insert_scalar(game, row, vector, position, count, value);
}

// Vector fill-insert for halfword (C library allocator) elements: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08C4B8C0u, func_08C4B8C0, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    static constexpr FillInsertRow row{func_08C499C0, func_08C4AF08, func_08C4AE20, func_08C4AF2C, func_08C46FA4, func_08C4B13C, func_08C499B0,
                                       0x08CB4AFCu, 0u, true};
    fill_insert_scalar(game, row, vector, position, count, value);
}

} // namespace gt::game
