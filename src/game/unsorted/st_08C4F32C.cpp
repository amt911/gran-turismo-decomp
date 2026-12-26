// Structured rewrites of functions from 08C4F32C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4F32C {

using namespace gt::game::structured;

namespace {

// A value below `limit` stays as it is; the others are moved up by `span`.
static u32 wrapped_208(u32 value, u32 limit, u32 span) {
    return value < limit ? value : value + span;
}

// Copies the bytes of the string {data, length} at `from` into new storage for the string at `to`, whose length is already set.
static void copy_string_data_208(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from, u32 length) {
    if (signed_of(length) <= 0) return;
    const u32 buffer = call(rt, ctx, 0x08B6461Cu, {length});
    const s32 stored = s32_at(rt, to + 4u);
    put(rt, to, buffer);
    if (stored <= 0) return;
    u32 index = 0u;
    do {
        const u32 source = word(rt, from) + index;
        const u32 destination = word(rt, to) + index;
        put8(rt, destination, u8_at(rt, source));
        ++index;
    } while (signed_of(index) < s32_at(rt, to + 4u));
}

// Fills the `size` halfwords at `table` from the last one down with trunc(0x08B1EF70(source) * factor), the factor counting
// down from `factor`.
static void fill_table_208(Runtime &rt, AllegrexContext &ctx, u32 table, u32 size, u32 source, u32 factor) {
    for (u32 index = size; index != 0u; --index, --factor) {
        const u32 entry = table + (index - 1u) * 2u;
        const float scale = call_float(rt, ctx, 0x08B1EF70u, {source});
        const float product = psp_mul(scale, static_cast<float>(factor));
        put16(rt, entry, static_cast<u32>(gt::trunc_word(product)));
    }
}

// (u32)(0x08B1EF70's scale times `factor`), by way of the signed truncation as the compiler does it.
static u32 scaled_to_unsigned_208(float scale, u32 factor) {
    const float product = psp_mul(scale, static_cast<float>(factor));
    if (2147483648.0f <= product) return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(product));
}

} // namespace

} // namespace st_08C4F32C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C4F32C;

// filter.accepts(subject): looks up a value for the subject (0x08B1AC1C) and returns the flag at +0x14 when it lies in one of
// the [low, high] ranges of the vector at +8, the flag inverted when in none; 0 when there is no value.
GT_FUNCTION(0x08C4F70Cu, func_08C4F70C, Word, (Game &game, u32 filter, u32 subject)) {
    Frame frame(game, 0x10u);
    if (word(game, subject + 0x14u) == word(game, subject + 4u)) {
        return 0u;
    }
    const s32 value = signed_of(func_08B1AC1C(game, subject + 0x14u));
    if (value == 0) {
        return 0u;
    }
    u32 range = word(game, filter + 8u);
    const s32 count = signed_of(word(game, filter + 0xCu) - range) >> 3;
    if (count > 0) {
        for (s32 index = 0; index != count; ++index, range += 8u) {
            if (!(value < s32_at(game, range)) && !(s32_at(game, range + 4u) < value)) {
                return u8_at(game, filter + 0x14u);
            }
        }
    }
    return u8_at(game, filter + 0x14u) ^ 1u;
}

// visit(object, count, source, visitor): for index = count - 1 down to 1 calls visitor(object, index, n), n being
// 0x08B1EF70(source) scaled by index + 1 as an unsigned integer.
GT_FUNCTION(0x08C4FC50u, func_08C4FC50, Void, (Game &game, u32 object, u32 count, u32 source, u32 visitor)) {
    Frame frame(game, 0x20u);
    for (u32 index = count - 1u; index != 0u; --index) {
        const float scale = func_08B1EF70(game, source);
        const u32 factor = index + 1u;
        const u32 chosen = scaled_to_unsigned_208(scale, factor);
        low_word_before(game, factor);
        call_address(game, visitor, {object, index, chosen});
    }
}

// decrypt(data, length, stream_a, stream_b): in place, whole big-endian words first and then single bytes, each one
// (value ^ 0x08B1EEF0(stream_a)) - 0x08B3A37C(stream_b).
GT_FUNCTION(0x08C4FF60u, func_08C4FF60, Void, (Game &game, u32 cursor, u32 length, u32 stream_a, u32 stream_b)) {
    Frame frame(game, 0x20u);
    while (length >= 4u) {
        const u32 mask = func_08B1EEF0(game, stream_a);
        const u32 value = __builtin_bswap32(word(game, cursor));
        const u32 step = func_08B3A37C(game, stream_b);
        length -= 4u;
        put(game, cursor, __builtin_bswap32((mask ^ value) - step));
        cursor += 4u;
    }
      // the `length < 4` test
    if (length == 0u) return;
    const u32 end = cursor + length;
    do {
        const u32 value = u8_at(game, cursor);
        const u32 mask = func_08B1EEF0(game, stream_a);
        const u32 step = func_08B3A37C(game, stream_b);
        put8(game, cursor, (value ^ mask) - step);
        ++cursor;
    } while (end != cursor);
}

// uninitialized_copy(first, last, destination) of 16-byte records {string data, length, two bytes, word}; returns the end of
// the copies.
GT_FUNCTION(0x08C50794u, func_08C50794, Word, (Game &game, u32 first, u32 last, u32 destination)) {
    Frame frame(game, 0x20u);
    for (u32 record = first; record != last; record += 0x10u, destination += 0x10u) {
        if (destination == 0u) continue;
        put(game, destination + 4u, 0u);
        const u32 length = word(game, record + 4u);
        put(game, destination, 0u);
        put(game, destination + 4u, length);
        copy_string_data_208(game.rt, game.ctx, destination, record, length);
        const u32 field_c = word(game, record + 0xCu);
        const u32 field_8 = u8_at(game, record + 8u);
        const u32 field_9 = u8_at(game, record + 9u);
        put(game, destination + 0xCu, field_c);
        put8(game, destination + 8u, field_8);
        put8(game, destination + 9u, field_9);
    }
    return destination;
}

// Constructor of a shared-pointer-like object: allocates 0x24 bytes, builds the payload from the three arguments
// (0x08B38C78), stores it at +4 and adds a use to it.
GT_FUNCTION(0x08C50DA8u, func_08C50DA8, Void, (Game &game, u32 object, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x20u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x24u));
    func_08B38C78(game, block, first, second, third);
    put(game, object, 0x08CDA8F8u);
    put(game, object + 4u, block);
    if (block != 0u) put(game, block + 4u, word(game, block + 4u) + 1u);
    put(game, object, 0x08CDA908u);
}

// tree.insert_at(tree, force_left, position, value {flag byte, string data, length, word}): builds a node holding a copy of
// the value, links it before or after `position` (ordered by flag, then string length, then bytes) and counts it.
GT_FUNCTION(0x08C51360u, func_08C51360, Word, (Game &game, u32 tree, u32 force_left, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 header = tree + 4u;
    u32 before = 0u;
    if (force_left != 0u || position == header) {
        before = 1u;
    } else {
        const bool value_flag = u8_at(game, value) != 0u;
        const bool position_flag = u8_at(game, position + 0x10u) != 0u;
        if (value_flag != position_flag) {
            before = position_flag ? 1u : 0u;
        } else {
            const s32 length = s32_at(game, value + 8u);
            const s32 other_length = s32_at(game, position + 0x18u);
            if (length < other_length) {
                before = 1u;
            } else if (!(other_length < length) && length > 0) {
                const u32 data = word(game, value + 4u);
                const u32 other_data = word(game, position + 0x14u);
                for (s32 index = 0; index != length; ++index) {
                    const u32 byte = u8_at(game, data + index);
                    const u32 other_byte = u8_at(game, other_data + index);
                    if (byte < other_byte) before = 1u;
                    if (byte != other_byte) break;
                }
            }
        }
    }
    const u32 node = static_cast<u32>(gt_libc_malloc(game, 0x20u));
    const u32 payload = node + 0x10u;
    if (payload != 0u) {
        const u32 flag = u8_at(game, value);
        const u32 length = word(game, value + 8u);
        put8(game, node + 0x10u, flag);
        put(game, node + 0x14u, 0u);
        put(game, node + 0x18u, length);
        copy_string_data_208(game.rt, game.ctx, node + 0x14u, value + 4u, length);
        put(game, payload + 0xCu, word(game, value + 0xCu));
    }
    func_08B5F2B8(game, before, node, position, header);
    put(game, tree + 0x14u, word(game, tree + 0x14u) + 1u);
    return node;
}

} // namespace gt::game
