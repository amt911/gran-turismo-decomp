// Structured rewrites of functions from 08B7564C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/globals/08C96.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/functions/08B5.hpp"
#include "game_exception.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Advances the 64-bit LCG state at +0xA8 (multiplier 0x5851F42D4C957F2D, +1) and returns the new high word with bit 31
// cleared. 0x08B796C4 gives the object: the state is read from the second answer, stored in the first and read back
// from a third.
GT_FUNCTION(0x08B7AD4Cu, get_random_number_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B7AD4C_destination> destination = libc_reent(game);
    const Ptr<Object_08B7AD4C_source> source = libc_reent(game);
    const u32 low = source->random_low;
    const u32 high = source->fAC;
    const u64 product = static_cast<u64>(low) * 0x4C957F2Du;
    const u32 product_low = static_cast<u32>(product);
    const u32 product_high = static_cast<u32>(product >> 32);
    const u32 next_low = product_low + 1u;
    const u32 carry = next_low < product_low ? 1u : 0u;
    const u32 accumulated = product_high + low * 0x5851F42Du + high * 0x4C957F2Du;
    const u32 next_high = carry + accumulated;
    destination->random_low = next_low;
    destination->fAC = next_high;
    const Ptr<Object_08B7AD4C_again> again = libc_reent(game);
    return again->fAC & 0x7FFFFFFFu;
}

// strtoll with reentrancy block `a0`: text `a1`, optional end pointer `a2`, base `a3` (0 = from the prefix). On overflow
// returns the 64-bit limit and sets errno to ERANGE.
GT_FUNCTION(0x08B7E014u, parse_signed_int64, DoubleWord, (Game &game, u32 errno_out, Ptr<s8> text, u32 end_out, u32 base)) {
    GT_FRAME(0x40u);
    put(game, frame.at(4u), errno_out);
    put(game, frame.at(8u), end_out);
    const Saved saved(game, frame, {{23u, 0x2Cu}, {22u, 0x28u}, {31u, 0x34u}, {30u, 0x30u}, {21u, 0x24u}, {20u, 0x20u},
                                       {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    constexpr Ptr<u8> character_classes = table_character_classes;  // 1 upper, 2 lower, 4 digit, 8 space

    Ptr<s8> next = text;  // the position after `letter`
    u32 letter = 0u;
    do {
        letter = static_cast<u32>(*next);
        ++next;
    } while ((character_classes[letter] & 8u) != 0u);
    const bool negative = letter == '-';
    if (letter == '-' || letter == '+') {
        letter = static_cast<u32>(*next);
        ++next;
    }

    bool hex_prefix = false;
    if ((base == 0u || base == 16u) && letter == '0') {
        const u32 mark = static_cast<u32>(*next);
        hex_prefix = mark == 'x' || mark == 'X';
    }
    if (hex_prefix) {
        letter = static_cast<u32>(next[1u]);
        next += 2u;
        base = 16u;
    } else if (base == 0u) {
        base = letter == '0' ? 8u : 10u;
    }

    const u32 base_high = static_cast<u32>(signed_of(base) >> 31);
    const u32 limit_low = negative ? 0u : 0xFFFFFFFFu;
    const u32 limit_high = negative ? 0x80000000u : 0x7FFFFFFFu;
    const u32 remainder_digit = modulo_unsigned_int64(game, limit_low, limit_high, base, base_high);
    put(game, frame.at(0u), remainder_digit);
    const u64 cutoff = divide_unsigned_int64(game, limit_low, limit_high, base, base_high);
    const u64 wide_base = static_cast<u64>(base_high) << 32 | base;

    u64 total = 0u;
    s32 status = 0;  // 0 no digit yet, 1 digits, -1 overflow
    for (;;) {
        const u32 kind = character_classes[letter];
        u32 digit = letter - '0';
        if ((kind & 4u) == 0u) {
            if ((kind & 3u) == 0u) break;
            digit = letter - ((kind & 1u) != 0u ? 0x37u : 0x57u);
        }
        if (signed_of(digit) >= signed_of(base)) break;
        const bool overflow = status < 0 || cutoff < total ||
                              (total == cutoff && s32_at(game, frame.at(0u)) < signed_of(digit));
        letter = static_cast<u32>(*next);
        ++next;
        if (overflow) {
            status = -1;
        } else {
            status = 1;
            total = total * wide_base + static_cast<u64>(static_cast<s64>(signed_of(digit)));
        }
    }

    u64 result = total;
    if (status < 0) {
        result = static_cast<u64>(limit_high) << 32 | limit_low;
        put(game, word(game, frame.at(4u)), 0x22u);
    } else if (negative) {
        result = 0u - total;
    }
    const Ptr<u32> end_slot = word(game, frame.at(8u));
    if (end_slot != 0u) *end_slot = status != 0 ? next - 1u : text.address;
    return pair(static_cast<u32>(result), static_cast<u32>(result >> 32));
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Looks up a word of `object` (a1) by the high bits of a selector byte (a0): 0x20 gives +4, 0x30 gives +8, 0x00/0x10/0x50
// and 0xFF give 0; the other kinds (0x40, 0x60, 0x70) are reported to 0x08B77B04, the fatal path, which does not return.
GT_FUNCTION(0x08B75EDCu, func_08B75EDC, Word, (Game &game, u32 a0, u32 object)) {
    const u32 selector = a0 & 0xFFu;
    Frame frame(game, 0x10u);
    const Saved saved(game, frame, {{31u, 0u}});
    if (selector == 0xFFu) {
        return 0u;
    }
    const u32 kind = selector & 0x70u;
    if (kind == 0x20u) {
        return word(game, object + 4u);
    }
    if (kind == 0x30u) {
        return word(game, object + 8u);
    }
    if (kind < 0x21u || kind == 0x50u) {
        return 0u;
    }
    leave_through(game, frame, 0x08B77B04u, 0x08B75F20u, {kind, object});
    return 0x50u;
}

// reserve(vector, count) for 16-byte elements (begin, end, capacity end): moves the elements to a new block of `count` if the
// capacity is smaller. More than 0x0FFFFFFF elements raises the length error (0x08B5ADDC does not return).
GT_FUNCTION(0x08B904D8u, func_08B904D8, Void, (Game &game, u32 vector, u32 count)) {
    Frame frame(game, 0x30u);
    const Saved saved(game, frame,
                      {{16u, 0x10u}, {31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}});
    if (0x0FFFFFFFu < count) {
        leave_through(game, frame, throw_length_error_address, 0x08B90518u, {text_08C9F59C});
        return;
    }
    const u32 capacity_end = word(game, vector + 8u);
    const u32 begin = word(game, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < count)) {
          // the failed `capacity < count` test
        return;
    }
    const u32 end = word(game, vector + 4u);
    const u32 used = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 16u;
        block = gt_libc_malloc(game, bytes);
    }
    uninitialized_copy_shared_entries_3(game, begin, end, block);
    const u32 old_begin = word(game, vector);
    const u32 old_end = word(game, vector + 4u);
    destroy_shared_entry_range_2(game, old_begin, old_end, frame.at(1u));
    const u32 old_block = word(game, vector);
    if (old_block != 0u) {
        gt_libc_free(game, old_block);
    }
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, block + used * 16u);
    put(game, vector, block);
}

} // namespace gt::game
