// Structured rewrites of functions from 08C4F32C on, in address order (each was a register-style body before; same address, same behaviour).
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

// filter.accepts(subject): looks up a value for the subject (0x08B1AC1C) and returns the flag at +0x14 when it lies in one of
// the [low, high] ranges of the vector at +8, the flag inverted when in none; 0 when there is no value.
void func_08C4F70C(Runtime &rt, AllegrexContext &ctx) {
    const u32 filter = argument(ctx, 0);
    const u32 subject = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, subject + 0x14u) == word(rt, subject + 4u)) {
        give(ctx, 0u);
        return;
    }
    const s32 value = signed_of(call(rt, ctx, 0x08B1AC1Cu, {subject + 0x14u}));
    if (value == 0) {
        give(ctx, 0u);
        return;
    }
    u32 range = word(rt, filter + 8u);
    const s32 count = signed_of(word(rt, filter + 0xCu) - range) >> 3;
    if (count > 0) {
        for (s32 index = 0; index != count; ++index, range += 8u) {
            if (!(value < s32_at(rt, range)) && !(s32_at(rt, range + 4u) < value)) {
                give(ctx, u8_at(rt, filter + 0x14u));
                return;
            }
        }
    }
    give(ctx, u8_at(rt, filter + 0x14u) ^ 1u);
}

// visit(object, count, source, visitor): for index = count - 1 down to 1 calls visitor(object, index, n), n being
// 0x08B1EF70(source) scaled by index + 1 as an unsigned integer.
void func_08C4FC50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 visitor = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = count - 1u; index != 0u; --index) {
        const float scale = call_float(rt, ctx, 0x08B1EF70u, {source});
        const u32 factor = index + 1u;
        const u32 chosen = scaled_to_unsigned_208(scale, factor);
        give(ctx, factor);
        call(rt, ctx, visitor, {object, index, chosen});
    }
}

// decrypt(data, length, stream_a, stream_b): in place, whole big-endian words first and then single bytes, each one
// (value ^ 0x08B1EEF0(stream_a)) - 0x08B3A37C(stream_b).
void func_08C4FF60(Runtime &rt, AllegrexContext &ctx) {
    u32 cursor = argument(ctx, 0);
    u32 length = argument(ctx, 1);
    const u32 stream_a = argument(ctx, 2);
    const u32 stream_b = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    while (length >= 4u) {
        const u32 mask = call(rt, ctx, 0x08B1EEF0u, {stream_a});
        const u32 value = __builtin_bswap32(word(rt, cursor));
        const u32 step = call(rt, ctx, 0x08B3A37Cu, {stream_b});
        length -= 4u;
        put(rt, cursor, __builtin_bswap32((mask ^ value) - step));
        cursor += 4u;
    }
    give(ctx, 1u);  // the `length < 4` test
    if (length == 0u) return;
    const u32 end = cursor + length;
    do {
        const u32 value = u8_at(rt, cursor);
        const u32 mask = call(rt, ctx, 0x08B1EEF0u, {stream_a});
        const u32 step = call(rt, ctx, 0x08B3A37Cu, {stream_b});
        put8(rt, cursor, (value ^ mask) - step);
        ++cursor;
    } while (end != cursor);
}

// uninitialized_copy(first, last, destination) of 16-byte records {string data, length, two bytes, word}; returns the end of
// the copies.
void func_08C50794(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 record = first; record != last; record += 0x10u, destination += 0x10u) {
        if (destination == 0u) continue;
        put(rt, destination + 4u, 0u);
        const u32 length = word(rt, record + 4u);
        put(rt, destination, 0u);
        put(rt, destination + 4u, length);
        copy_string_data_208(rt, ctx, destination, record, length);
        const u32 field_c = word(rt, record + 0xCu);
        const u32 field_8 = u8_at(rt, record + 8u);
        const u32 field_9 = u8_at(rt, record + 9u);
        put(rt, destination + 0xCu, field_c);
        put8(rt, destination + 8u, field_8);
        put8(rt, destination + 9u, field_9);
    }
    give(ctx, destination);
}

// Constructor of a shared-pointer-like object: allocates 0x24 bytes, builds the payload from the three arguments
// (0x08B38C78), stores it at +4 and adds a use to it.
void func_08C50DA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x24u});
    call(rt, ctx, 0x08B38C78u, {block, first, second, third});
    put(rt, object, 0x08CDA8F8u);
    put(rt, object + 4u, block);
    if (block != 0u) put(rt, block + 4u, word(rt, block + 4u) + 1u);
    put(rt, object, 0x08CDA908u);
    give(ctx, 0x08CDA908u);
}

// tree.insert_at(tree, force_left, position, value {flag byte, string data, length, word}): builds a node holding a copy of
// the value, links it before or after `position` (ordered by flag, then string length, then bytes) and counts it.
void func_08C51360(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 force_left = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = tree + 4u;
    u32 before = 0u;
    if (force_left != 0u || position == header) {
        before = 1u;
    } else {
        const bool value_flag = u8_at(rt, value) != 0u;
        const bool position_flag = u8_at(rt, position + 0x10u) != 0u;
        if (value_flag != position_flag) {
            before = position_flag ? 1u : 0u;
        } else {
            const s32 length = s32_at(rt, value + 8u);
            const s32 other_length = s32_at(rt, position + 0x18u);
            if (length < other_length) {
                before = 1u;
            } else if (!(other_length < length) && length > 0) {
                const u32 data = word(rt, value + 4u);
                const u32 other_data = word(rt, position + 0x14u);
                for (s32 index = 0; index != length; ++index) {
                    const u32 byte = u8_at(rt, data + index);
                    const u32 other_byte = u8_at(rt, other_data + index);
                    if (byte < other_byte) before = 1u;
                    if (byte != other_byte) break;
                }
            }
        }
    }
    const u32 node = call(rt, ctx, guest::malloc, {0x20u});
    const u32 payload = node + 0x10u;
    if (payload != 0u) {
        const u32 flag = u8_at(rt, value);
        const u32 length = word(rt, value + 8u);
        put8(rt, node + 0x10u, flag);
        put(rt, node + 0x14u, 0u);
        put(rt, node + 0x18u, length);
        copy_string_data_208(rt, ctx, node + 0x14u, value + 4u, length);
        put(rt, payload + 0xCu, word(rt, value + 0xCu));
    }
    call(rt, ctx, 0x08B5F2B8u, {before, node, position, header});
    put(rt, tree + 0x14u, word(rt, tree + 0x14u) + 1u);
    give(ctx, node);
}

} // namespace st_08C4F32C
} // namespace gt::game

GT_DECOMP(0x08C4F70Cu, gt::game::st_08C4F32C::func_08C4F70C, gt::ReturnKind::Word);
GT_DECOMP(0x08C4FC50u, gt::game::st_08C4F32C::func_08C4FC50, gt::ReturnKind::Word);
GT_DECOMP(0x08C4FF60u, gt::game::st_08C4F32C::func_08C4FF60, gt::ReturnKind::Word);
GT_DECOMP(0x08C50794u, gt::game::st_08C4F32C::func_08C50794, gt::ReturnKind::Word);
GT_DECOMP(0x08C50DA8u, gt::game::st_08C4F32C::func_08C50DA8, gt::ReturnKind::Word);
GT_DECOMP(0x08C51360u, gt::game::st_08C4F32C::func_08C51360, gt::ReturnKind::Word);
