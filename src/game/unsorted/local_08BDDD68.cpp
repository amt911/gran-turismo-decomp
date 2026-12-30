// Functions that share the helpers of this file.
#include "gt/globals/08CA1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct InsertBytesCalls {
    void (*move_tail)(Game &, u32, u32, u32);
    void (*fill)(Game &, u32, u32, u32);
    void (*fill_uninit)(Game &, u32, u32, u32);
    void (*copy_uninit)(Game &, u32, u32, u32);
    void (*fill_block)(Game &, u32, u32, u32);
    u32 (*copy_block)(Game &, u32, u32, u32);
    void (*destroy_range)(Game &, u32, u32);
};

// Moves the byte pairs of the vector to a larger block, with `count` copies of the pair at `value` inserted at `position`.
void grow_insert_bytes(Game &game, const Frame &frame, const InsertBytesCalls &calls, u32 vector, u32 position, u32 count, u32 value) {
    const u32 end = word(game, vector + 4u);
    u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 1);
    put(game, frame.at(0xCu), size);
    if (0x7FFFFFFFu - size < count) throw_length_error(game, text_08CA1ABC);
    const u32 larger = word(game, frame.at(size < count ? 0x10u : 0xCu));
    const u32 sum = size + larger;
    const bool overflow = sum < size;
    u32 bytes = 0xFFFFFFFEu;
    u32 block = 0u;
    if (overflow || sum != 0u) {
        if (!overflow) bytes = sum << 1;
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
        begin = word(game, vector);
    } else {
        bytes = 0u;
    }
    const u32 first = calls.copy_block(game, begin, position, block);
    calls.fill_block(game, first, word(game, frame.at(0x10u)), value);
    const u32 last = calls.copy_block(game, position, word(game, vector + 4u), (word(game, frame.at(0x10u)) << 1) + first);
    const u32 old_first = word(game, vector);
    const u32 old_last = word(game, vector + 4u);
    calls.destroy_range(game, old_first, old_last);
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, last);
    put(game, vector, block);
}

// Inserts `count` copies of the two bytes at `value` before `position` in the vector (begin, end, capacity) of byte pairs.
void insert_byte_pairs(Game &game, const InsertBytesCalls &calls, u32 vector, u32 position, u32 count, u32 value) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), count);
    if (count == 0u) return;
    const u32 end = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> 1);
    if (room < count) {
        grow_insert_bytes(game, frame, calls, vector, position, count, value);
        return;
    }
    const u32 low = u8_at(game, value);
    const u32 high = u8_at(game, value + 1u);
    const u32 tail = static_cast<u32>(signed_of(end - position) >> 1);
    put8(game, frame.at(7u), low);
    put8(game, frame.at(8u), high);
    const u32 copy = frame.at(7u);
    if (count < tail) {
        calls.move_tail(game, end - (count << 1), end, end);
        u32 inserted = word(game, frame.at(0x10u));
        u32 from = end - (inserted << 1);
        const u32 moved = static_cast<u32>(signed_of(from - position) >> 1);
        put(game, vector + 4u, word(game, vector + 4u) + (inserted << 1));
        u32 to = end;
        if (signed_of(moved) > 0) {
            for (u32 done = 0u; done != moved; ++done) {
                from -= 2u;
                to -= 2u;
                put8(game, to, u8_at(game, from));
                put8(game, to + 1u, u8_at(game, from + 1u));
            }
            inserted = word(game, frame.at(0x10u));
        }
        calls.fill(game, position, position + (inserted << 1), copy);
    } else {
        calls.fill_uninit(game, end, count - tail, copy);
        const u32 extra = word(game, frame.at(0x10u)) - tail;
        const u32 new_end = word(game, vector + 4u) + (extra << 1);
        put(game, vector + 4u, new_end);
        calls.copy_uninit(game, position, end, new_end);
        put(game, vector + 4u, word(game, vector + 4u) + (tail << 1));
        calls.fill(game, position, end, copy);
    }
}

} // namespace

// Inserts `count` copies of the byte pair at `value` before `position` in the vector of byte pairs.
GT_FUNCTION(0x08BDDD68u, insert_byte_pair_copies, Void, (Game &game, Ptr<Object_0892A2C0> vector, u32 position, u32 count, u32 value)) {
    const InsertBytesCalls calls{with_words<func_08BDD978>, with_words<fill_byte_pair_range>, func_08BDD948, with_words<func_08BDDA3C>, func_08BDDB70, with_words<func_08B8CFA8>, func_08BDD7B8};
    insert_byte_pairs(game, calls, vector, position, count, value);
}

// Inserts `count` copies of the byte pair at `value` before `position` in the vector of byte pairs.
GT_FUNCTION(0x08BDE864u, insert_byte_pair_copies_2, Void, (Game &game, Ptr<Object_0892A2C0> vector, Ptr<Object_08BDDBA0_2> position, u32 count, u32 value)) {
    const InsertBytesCalls calls{with_words<func_08BDD9DC>, with_words<fill_byte_pair_range_2>, func_08BDD9AC, with_words<func_08BDDAA0>, func_08BDDC38, with_words<func_08B8CFF0>, func_08BDD7C8};
    insert_byte_pairs(game, calls, vector, position, count, value);
}

} // namespace gt::game
