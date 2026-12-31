// Structured rewrites of functions from 08B71DC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B71DC8 {

using namespace gt::game::structured;

namespace {

// Rounds a significand to nearest-even on its low byte, before the caller drops those 8 bits.
static u64 round_low_byte_427(u64 value) {
    if ((value & 0xFFu) != 0x80u) return value + 0x7Fu;
    return (value & 0x100u) != 0u ? value + 0x80u : value;
}

// Gives the two words of an IEEE double from its sign, biased exponent, high fraction bits and low word.
static void give_double_427(AllegrexContext &ctx, u32 sign, u32 exponent, u32 fraction, u32 low) {
    u32 high = with_bit_field(0u, fraction, 0u, 20u);
    high = with_bit_field(high, exponent, 20u, 11u);
    high = with_bit_field(high, sign, 31u, 1u);
    give_pair(ctx, low, high);
}

// The function that converts a selector code 0, 1 or 2; 0 for any other code, which stays as it is.
static u32 selector_converter_427(u32 code) {
    if (code == 0u) return platform::stub::standard_input;
    if (code == 1u) return platform::stub::standard_output;
    if (code == 2u) return platform::stub::standard_error;
    return 0u;
}

} // namespace

} // namespace st_08B71DC8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B71DC8;

// Converts the double (low, high) to a 32-bit integer, saturating. 0x08B72314 unpacks it into class, sign, exponent and
// a 64-bit mantissa; classes below 3 and negative exponents give 0.
GT_FUNCTION(0x08B71DC8u, convert_double_to_int, Word, (Game &game, u32 low, u32 high)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    local_0.low_word = low;
    local_0.high_word = high;
    unpack_double(game, &local_0, frame.at(8u));
    const u32 kind = word(game, frame.at(8u));
    if (kind == 2u || kind < 2u) {
        return 0u;
    }
    const s32 exponent = s32_at(game, frame.at(0x10u));
    if (kind != 4u) {
        if (exponent < 0) {
            return 0u;
        }
        if (exponent < 31) {
            const u64 mantissa = static_cast<u64>(word(game, frame.at(0x1Cu))) << 32 | word(game, frame.at(0x18u));
            const u32 shift = 60u - static_cast<u32>(exponent);
            const u32 magnitude = static_cast<u32>(mantissa >> (shift & 63u));
            return word(game, frame.at(0xCu)) != 0u ? 0u - magnitude : magnitude;
        }
    }
    return word(game, frame.at(0xCu)) != 0u ? 0x80000000u : 0x7FFFFFFFu;
}

// Unpacks the float at `source` into `out`: +0 class (0 NaN with bit 20 set, 1 NaN without it, 2 zero, 3 finite,
// 4 infinity), +4 sign, +8 unbiased exponent, +0xC mantissa (denormals are normalised).
GT_FUNCTION(0x08B71F2Cu, unpack_float, Void, (Game &game, Ptr<Object_08B71F2C> source, Ptr<Object_08B71F2C_1> out)) {
    const u32 bits = source->bits;
    out->sign = bits >> 31;
    const u32 exponent_field = bit_field(bits, 23u, 8u);
    const u32 fraction = with_bit_field(bits, 0u, 23u, 9u);
    if (exponent_field == 0u) {
        if (fraction == 0u) {
            out->f0 = 2u;
            return;
        }
        u32 mantissa = fraction << 7;
        s32 exponent = -126;
        out->exponent = static_cast<u32>(exponent);
        out->f0 = 3u;
        if (0x3FFFFFFFu < mantissa) {
        } else {
            do {
                mantissa <<= 1;
                --exponent;
            } while (!(0x3FFFFFFFu < mantissa));
            out->exponent = static_cast<u32>(exponent);
        }
        out->mantissa = mantissa;
        return;
    }
    if (exponent_field != 0xFFu) {
        out->mantissa = fraction << 7 | 0x40000000u;
        out->exponent = exponent_field - 127u;
        out->f0 = 3u;
        return;
    }
    if (fraction == 0u) {
        out->f0 = 4u;
        return;
    }
    const u32 quiet = fraction & 0x00100000u;
    if (quiet == 0u) {
        out->f0 = 1u;
    } else {
        out->f0 = 0u;
    }
    out->mantissa = fraction;
}

// Compares the keys that 0x08B75DA0 reads from two entries (`left` + 8, `right` + 8) under the sequence selected by
// bits 3-10 of self+0x10: 1 when the right key is below the left one, -1 when above, 0 when equal.
GT_FUNCTION(0x08B760A8u, compare_entry_keys_2, Word, (Game &game, Ptr<Object_08B760A8> self, Ptr<Object_08B760A8_1> left, Ptr<Object_08B760A8_2> right)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 column = func_08B75EDC(game, bit_field(self->encoding, 3u, 8u), self);
    read_encoded_value_3(game, bit_field(self->encoding, 3u, 8u), column, address_of(left->f8), address_of(local_0));
    read_encoded_value_3(game, bit_field(self->encoding, 3u, 8u), column, address_of(right->f8), address_of(local_4));
    const u32 left_key = local_0;
    const u32 right_key = local_4;
    if (right_key < left_key) {
        return 1u;
    } else if (left_key < right_key) {
        return 0xFFFFFFFFu;
    } else {
        return 0u;
    }
}

// Allocates 0x18 bytes and hands them, with `object`, to 0x08B76904.
GT_FUNCTION(0x08B76910u, allocate_and_register_interrupt_record, Void, (Game &game, u32 object)) {
    u32 block;
    {
        GT_FRAME(0x10u);
        block = static_cast<u32>(gt_libc_malloc(game, 0x18u));
    }
    func_08B76904(game, object, block);
}

// Converts the codes `code` and `mode` through their selectors and passes them with the sign-extended 64-bit `value`
// to platform::lseek; a negative converted code answers -9.
GT_FUNCTION(0x08B77524u, seek_file_translate_codes, Word, (Game &game, u32 code, u32 value, u32 mode)) {
    GT_FRAME(0x10u);
    // What a1 holds during all the calls.
    const u32 second = code == 1u ? value : 2u;
    if (const u32 converter = selector_converter_427(code); converter != 0u) {
        code = call_address(game, converter, {code, second}).v0;
    }
    if (signed_of(code) < 0) {
        return static_cast<u32>(-9);
    }
    if (const u32 converter = selector_converter_427(code); converter != 0u) {
        code = call_address(game, converter, {code, second, 1u}).v0;
    }
    return static_cast<u32>(platform::lseek(game, code, signed_of(value), mode));
}

// Appends `value` to the thread record's block list with interrupts suspended; a full block (0x20 entries) gets a new
// one in front. Returns 0, or -1 when the new block cannot be allocated.
GT_FUNCTION(0x08B77B1Cu, libc_atexit, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    u32 interrupts = platform::cpu_suspend_intr(game);
    const Ptr<Object_08B77B1C_record> record = get_current_thread_data(game);
    Ptr<Object_08B77B1C_block> block = record->block_pointer;
    if (block == 0u) {
        block = address_of(record->inline_block);
        record->block_pointer = block;
    }
    u32 count = block->count;
    if (signed_of(count) >= 0x20) {
        platform::cpu_resume_intr(game, interrupts);
        block = gt_libc_malloc_r(game, record, 0x10Cu);
        if (block == 0u) {
            return 0xFFFFFFFFu;
        }
        interrupts = platform::cpu_suspend_intr(game);
        const Ptr<Object_08B77B1C_block> head = record->block_pointer;
        block->count = 0u;
        block->f0 = head;
        block->f108 = 0u;
        record->block_pointer = block;
        count = 0u;
    }
    block->f8[count] = value;
    block->count = count + 1u;
    platform::cpu_resume_intr(game, interrupts);
    return 0u;
}

// Makes a record for `object`: 0x08B785BC(object, name, &flags) gives its index and 0x08B784B0 the record, which gets
// the index (bit 8 when flag 8 is set), `id` and four method pointers. Returns the record or 0.
GT_FUNCTION(0x08B77F84u, open_stream_on_descriptor, Word, (Game &game, Ptr<u32> object, u32 id, Ptr<Object_08B77F84_2> name)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 index = parse_open_mode(game, object, name, &local_0);
    if (index == 0u) {
        return 0u;
    }
    const Ptr<Object_08B6197C_1> record = allocate_stream_record(game, object);
    if (record == 0u) {
        return 0u;
    }
    const u32 type = static_cast<u32>(static_cast<s32>(static_cast<s16>(index)));
    record->flags = type;
    if ((local_0 & 8u) != 0u) record->flags = type | 0x100u;
    record->hook = 0x08B7B6F0u;
    record->writer = 0x08B7B780u;
    record->descriptor = id;
    record->seek = 0x08B7B804u;
    record->f2C = 0x08B7B898u;
    record->handle = record;
    return record;
}

// Opens an entry of `object`: flags from 0x08B785BC, an entry from 0x08B784B0, a handle from 0x08B7A2C8 (mode 0x1B6);
// flag 0x100 also runs 0x08B789A4. Returns the entry, or 0 when any step fails.
GT_FUNCTION(0x08B7865Cu, open_file_stream, Word, (Game &game, Ptr<Object_08B7865C> object, u32 path, Ptr<Object_08B77F84_2> name)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 flags = parse_open_mode(game, address_of(object->error_number), name, &local_0);
    if (flags == 0u) {
        return 0u;
    }
    const Ptr<Object_08B6197C_1> entry = allocate_stream_record(game, address_of(object->error_number));
    if (entry == 0u) {
        return 0u;
    }
    const u32 handle = open_file_storing_errno(game, object, path, local_0, 0x1B6u);
    if (signed_of(handle) < 0) {
        entry->flags = 0u;
        return 0u;
    }
    entry->descriptor = handle;
    entry->hook = 0x08B7B6F0u;
    entry->writer = 0x08B7B780u;
    entry->seek = 0x08B7B804u;
    entry->f2C = 0x08B7B898u;
    entry->flags = flags;
    entry->handle = entry;
    if ((flags & 0x100u) != 0u) seek_stream_reentrant(game, address_of(object->error_number), entry, 0u, 2u);
    return entry;
}

} // namespace gt::game

