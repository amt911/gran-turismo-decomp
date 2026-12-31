// Structured rewrites of functions from 08C4F32C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08C4F70Cu, is_code_point_accepted, Word, (Game &game, Ptr<Object_08C4F70C> filter, Ptr<Object_08C4F70C_1> subject)) {
    GT_FRAME(0x10u);
    if (subject->f14.cursor == subject->f4) {
        return 0u;
    }
    const s32 value = signed_of(read_utf8_code_point(game, address_of(subject->f14)));
    if (value == 0) {
        return 0u;
    }
    Ptr<Object_08C4F70C_range> range = filter->range_begin;
    const s32 count = signed_of(filter->range_end - range) >> 3;
    if (count > 0) {
        for (s32 index = 0; index != count; ++index, ++range) {
            if (!(value < range->lower_bound) && !(range->upper_bound < value)) {
                return filter->inverted;
            }
        }
    }
    return filter->inverted ^ 1u;
}

// visit(object, count, source, visitor): for index = count - 1 down to 1 calls visitor(object, index, n), n being
// 0x08B1EF70(source) scaled by index + 1 as an unsigned integer.
GT_FUNCTION(0x08C4FC50u, shuffle_elements_2, Void, (Game &game, u32 object, u32 count, Ptr<Object_08B1EDE8> source, u32 visitor)) {
    GT_FRAME(0x20u);
    for (u32 index = count - 1u; index != 0u; --index) {
        const float scale = get_random_unit_float(game, source);
        const u32 factor = index + 1u;
        const u32 chosen = scaled_to_unsigned_208(scale, factor);
        low_word_before(game, factor);
        call_address(game, visitor, {object, index, chosen});
    }
}

// decrypt(data, length, stream_a, stream_b): in place, whole big-endian words first and then single bytes, each one
// (value ^ 0x08B1EEF0(stream_a)) - 0x08B3A37C(stream_b).
GT_FUNCTION(0x08C4FF60u, decrypt_bytes_xor_then_subtract, Void, (Game &game, Ptr<u8> cursor, u32 length, Ptr<Object_08B1EDE8> stream_a, u32 stream_b)) {
    GT_FRAME(0x20u);
    while (length >= 4u) {
        const u32 mask = get_next_twister_value(game, stream_a);
        const u32 value = __builtin_bswap32(word(game, cursor));
        const u32 step = generate_random_word(game, stream_b);
        length -= 4u;
        put(game, cursor, __builtin_bswap32((mask ^ value) - step));
        cursor += 4u;
    }
      // the `length < 4` test
    if (length == 0u) return;
    const u32 end = cursor + length;
    do {
        const u32 value = *cursor;
        const u32 mask = get_next_twister_value(game, stream_a);
        const u32 step = generate_random_word(game, stream_b);
        *cursor = (value ^ mask) - step;
        ++cursor;
    } while (end != cursor);
}

// uninitialized_copy(first, last, destination) of 16-byte records {string data, length, two bytes, word}; returns the end of
// the copies.
GT_FUNCTION(0x08C50794u, uninitialized_copy_records_2, Word, (Game &game, Ptr<Object_08C50744> first, u32 last, Ptr<Object_08C50744> destination)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08C50744> record = first; record != last; ++record, ++destination) {
        if (destination == 0u) continue;
        destination->length = 0u;
        const u32 length = record->length;
        destination->f0 = 0u;
        destination->length = length;
        copy_string_data_208(game.rt, game.ctx, destination, record, length);
        const u32 field_c = record->fC;
        const u32 field_8 = record->f8;
        const u32 field_9 = record->f9;
        destination->fC = field_c;
        destination->f8 = field_8;
        destination->f9 = field_9;
    }
    return destination;
}

// Constructor of a shared-pointer-like object: allocates 0x24 bytes, builds the payload from the three arguments
// (0x08B38C78), stores it at +4 and adds a use to it.
GT_FUNCTION(0x08C50DA8u, construct_repetition_handle_shared_ptr, Void, (Game &game, Ptr<Object_08B39804> object, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B38C00> block = static_cast<u32>(operator_new(game, 0x24u));
    func_08B38C78(game, block, first, second, third);
    object->method_table = methods_08CDA8F8;
    object->owner = block;
    if (block != 0u) block->reference_count += 1u;
    object->method_table = methods_08CDA908;
}

// tree.insert_at(tree, force_left, position, value {flag byte, string data, length, word}): builds a node holding a copy of
// the value, links it before or after `position` (ordered by flag, then string length, then bytes) and counts it.
GT_FUNCTION(0x08C51360u, insert_node_at_2, Word, (Game &game, Ptr<Object_08C51360> tree, Ptr<Object_08B5F174> force_left, Ptr<Object_08B5F174> position, Ptr<Object_08C51360_3> value)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08B5F174> header = address_of(tree->tree_header);
    u32 before = 0u;
    if (force_left != 0u || position == header) {
        before = 1u;
    } else {
        const bool value_flag = value->f0 != 0u;
        const bool position_flag = u8_at(game, position + 0x10u) != 0u;
        if (value_flag != position_flag) {
            before = position_flag ? 1u : 0u;
        } else {
            const s32 length = signed_of(value->string_data.key_length);
            const s32 other_length = signed_of(position->entry.f8);
            if (length < other_length) {
                before = 1u;
            } else if (!(other_length < length) && length > 0) {
                const Ptr<u8> data = value->string_data.key_data;
                const Ptr<Object_08A5D460> other_data = position->entry.key;
                for (s32 index = 0; index != length; ++index) {
                    const u32 byte = data[index];
                    const u32 other_byte = u8_at(game, other_data + index);
                    if (byte < other_byte) before = 1u;
                    if (byte != other_byte) break;
                }
            }
        }
    }
    const Ptr<Object_08B5F174> node = static_cast<u32>(gt_libc_malloc(game, 0x20u));
    const Ptr<Object_08C34990_part> payload = address_of(node->entry);
    if (payload != 0u) {
        const u32 flag = value->f0;
        const u32 length = value->string_data.key_length;
        put8(game, node + 0x10u, flag);
        node->entry.key = 0u;
        node->entry.f8 = length;
        copy_string_data_208(game.rt, game.ctx, node + 0x14u, value + 4u, length);
        payload->fC = value->fC;
    }
    tree_insert_and_rebalance(game, before, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(position), header);
    tree->tree_header.entry.f0 += 1u;
    return node;
}

} // namespace gt::game
