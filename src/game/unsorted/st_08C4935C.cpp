// Structured rewrites of functions from 08C4935C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4935C {

using namespace gt::game::structured;

namespace {

static void put_wide_207(Runtime &rt, u32 address, u64 value) {
    put(rt, address, static_cast<u32>(value));
    put(rt, address + 4u, static_cast<u32>(value >> 32));
}

// The signed conversion 0x08B71CE0, with `bias` (the high word of a power of two, as a double) added through 0x08B71328 when the source is negative.
static u64 biased_double_207(Runtime &rt, AllegrexContext &ctx, s32 source, u32 bias) {
    u64 value = call_wide(rt, ctx, 0x08B71CE0u, {static_cast<u32>(source)});
    if (source < 0)
        value = call_wide(rt, ctx, 0x08B71328u, {static_cast<u32>(value), static_cast<u32>(value >> 32), 0u, bias});
    return value;
}

} // namespace

} // namespace st_08C4935C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C4935C;

// Sifts `value` down from `hole` in the heap of `count` halfword indices at `first`, keyed by a float of each index's row.
// `comparer` is {column, table}. The hole goes to the bottom, then 0x08C4929C places the value going back up towards the start.
GT_FUNCTION(0x08C4935Cu, adjust_index_heap, Void, (Game &game, Ptr<u16> first, u32 top, s32 count, u32 sifted_index, Ptr<Object_08C4935C_4> comparer)) {
    const u32 value = static_cast<u32>(static_cast<s16>(sifted_index));
    GT_FRAME(0x20u);
    const u32 column = comparer->column;
    const Ptr<Object_08C4935C_table> table = comparer->f4;
    u32 hole = top;
    u32 child = top * 2u + 2u;
    while (signed_of(child) < count) {
        u32 pick = child;
        const u32 right = first[child];
        const u32 left = first[child - 1u];
        u32 picked = right;
        const u32 rows = table->rows;
        const float right_key = float_at(game, rows + static_cast<u32>(static_cast<s16>(right)) * 240u + column * 4u + 0x98u);
        const float left_key = float_at(game, rows + static_cast<u32>(static_cast<s16>(left)) * 240u + column * 4u + 0x98u);
        if (right_key < left_key) {
            pick = child - 1u;
            picked = left;
        }
        first[hole] = picked;
        hole = pick;
        child = pick * 2u + 2u;
    }
    if (static_cast<u32>(count) == child) {
        child -= 1u;
        const Ptr<u16> last_address = address_of(first[child]);
        first[hole] = *last_address;
        hole = child;
    }
    put(game, frame.at(0u), column);
    put(game, frame.at(4u), table);
    push_heap_index(game, pointer_cast<s16>(first), hole, top, value, frame.at(0u));
}

// Heap sort of the halfword indices in [begin, end): the top goes to the end and 0x08C4935C sifts the displaced one into the smaller heap.
// The third argument points to the comparer {column, table}.
GT_FUNCTION(0x08C49480u, sort_index_heap, Void, (Game &game, Ptr<u16> begin, u32 end, Ptr<Object_08C49480_2> comparer)) {
    GT_FRAME(0x30u);
    const s32 span = signed_of(end - begin);
    const u32 column = comparer->column;
    const u32 table = comparer->table;
    if ((span >> 1) < 2) {
        return;
    }
    s32 bytes = span - 2;
    s32 count;
    do {
        const u32 top = *begin;
        end -= 2u;
        const u32 value = static_cast<u32>(*Ptr<s16>{end});
        count = bytes >> 1;
        put(game, frame.at(4u), table);
        put(game, frame.at(0u), column);
        *Ptr<s16>{end} = top;
        adjust_index_heap(game, begin, 0u, static_cast<u32>(count), value, frame.at(0u));
        bytes -= 2;
    } while (count >= 2);
}

// Copies the 0x54-byte records of [first, last) to the destination (a null destination is skipped) and returns the destination's end.
GT_FUNCTION(0x08C49E50u, uninitialized_copy_large_records, Void, (Game &game, Ptr<Object_08C49E50> source, u32 last, Ptr<Object_08C49E50_2> destination)) {
    for (; source != last; ++source, ++destination) {
        if (destination == 0u) continue;
        for (u32 offset = 0u; offset < 0x50u; offset += 0x10u) {
            const u32 word0 = word(game, source + offset);
            const u32 word1 = word(game, source + offset + 4u);
            const u32 word2 = word(game, source + offset + 8u);
            const u32 word3 = word(game, source + offset + 0xCu);
            put(game, destination + offset, word0);
            put(game, destination + offset + 4u, word1);
            put(game, destination + offset + 8u, word2);
            put(game, destination + offset + 0xCu, word3);
        }
        destination->f50 = source->f50;
    }
}

// Copies the 6-byte records (three halfwords) of [first, last) to the destination (a null destination is skipped) and returns its end.
GT_FUNCTION(0x08C49F24u, uninitialized_copy_six_byte_records, Void, (Game &game, Ptr<Object_08C49F24> source, u32 last, Ptr<Object_08C49F24_2> destination)) {
    for (; source != last; ++source, ++destination) {
        if (destination == 0u) continue;
        const u32 x = source->f0;
        const u32 y = source->f2;
        const u32 z = source->f4;
        destination->f0 = x;
        destination->f2 = y;
        destination->f4 = z;
    }
}

// Copies the 0x18-byte records of [first, last) to the destination (a null destination is skipped) and returns its end.
GT_FUNCTION(0x08C4AD94u, copy_24_byte_records, Void, (Game &game, Ptr<Object_08C4AD94> source, Ptr<Object_08C498C4_1> last, Ptr<Object_08C4AD94_2> destination)) {
    for (; source != last; ++source, ++destination) {
        if (destination == 0u) continue;
        const u32 word0 = source->f0;
        const u32 word1 = source->f4;
        const u32 word2 = source->f8;
        const u32 word3 = source->fC;
        const u32 word4 = source->f10;
        const u32 word5 = source->f14;
        destination->f0 = word0;
        destination->f4 = word1;
        destination->f8 = word2;
        destination->fC = word3;
        destination->f10 = word4;
        destination->f14 = word5;
    }
}

// Converts a typed value {type token, payload pointer} to the 64-bit number stored at `out`, matching the token against each type.
// Returns 1 when converted, 0 for an unknown type (or an empty payload that no later type takes).
GT_FUNCTION(0x08C4DF20u, convert_value_to_double, Word, (Game &game, Ptr<Object_08B19EBC> descriptor, Ptr<Object_08B19EBC_1> out)) {
    GT_FRAME(0x10u);
    u32 token = descriptor->token;
    if (token == static_cast<u32>(get_holding_thread_record(game))) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            const u64 converted = float_to_double(game, payload->low_word);
            out->f0 = static_cast<u32>(converted);
            out->high_word = static_cast<u32>(converted >> 32);
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_64_bit_value_type_tag(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            const u32 high = payload->high_word;
            const u32 low = bits(payload->low_word);
            out->high_word = high;
            out->f0 = low;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_signed_char_type(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            put_wide_207(game, out, convert_int_to_double(game, static_cast<u32>(s8_at(game, payload))));
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_unsigned_char_type(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            put_wide_207(game, out, biased_double_207(game.rt, game.ctx, s8_at(game, payload), 0x40700000u));
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_signed_short_type(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            put_wide_207(game, out, convert_int_to_double(game, static_cast<u32>(s16_at(game, payload))));
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == func_08BC444C(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            put_wide_207(game, out, biased_double_207(game.rt, game.ctx, s16_at(game, payload), 0x40F00000u));
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_signed_int_type(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            put_wide_207(game, out, convert_int_to_double(game, bits(payload->low_word)));
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == static_cast<u32>(func_08B9E8D4(game))) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            put_wide_207(game, out, biased_double_207(game.rt, game.ctx, signed_of(bits(payload->low_word)), 0x41F00000u));
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == func_08BC415C(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            const u32 high = payload->high_word;
            const u32 low = bits(payload->low_word);
            put_wide_207(game, out, convert_int64_to_double(game, low, high));
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == func_08BC3FE4(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            const u32 low = bits(payload->low_word);
            const u32 high = payload->high_word;
            // 0x08B6EE4C orders the 64-bit value against zero: a positive answer means it converts directly.
            if (signed_of(compare_signed_int64(game, low, high, 0u, 0u)) > 0) {
                put_wide_207(game, out, convert_int64_to_double(game, low, high));
            } else {
                // Otherwise half of it (the lost bit kept) is converted and doubled.
                const u32 half_low = (low & 1u) | (high << 31) | (low >> 1);
                const u64 half = convert_int64_to_double(game, half_low, high >> 1);
                const u32 half_first = static_cast<u32>(half);
                const u32 half_second = static_cast<u32>(half >> 32);
                put_wide_207(game, out, double_add(game, half_first, half_second, half_first, half_second));
            }
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == static_cast<u32>(get_current_thread_record(game))) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            put_wide_207(game, out, biased_double_207(game.rt, game.ctx, s8_at(game, payload), 0x40700000u));
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == func_08BC4A2C(game)) {
        const Ptr<Object_08C4DF20_payload> payload = descriptor->f4;
        if (payload != 0u) {
            put_wide_207(game, out, convert_int_to_double(game, static_cast<u32>(s8_at(game, payload))));
            return 1u;
        }
    }
    return 0u;
}

// Converts a typed value {type token, payload pointer} to the boolean byte stored at `out` (one type stores its raw byte).
// Returns 1 when a type matched, 0 otherwise.
GT_FUNCTION(0x08C4E448u, get_value_as_bool, Word, (Game &game, Ptr<Object_08B19EF4> descriptor, Ptr<u8> out)) {
    GT_FRAME(0x10u);
    u32 token = descriptor->token;
    if (token == static_cast<u32>(get_holding_thread_record(game))) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = payload->low_word == 0.0f ? 0u : 1u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_64_bit_value_type_tag(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            const u32 high = payload->high_word;
            const u32 low = bits(payload->low_word);
            const u32 differs = compare_double_zero_for_bool(game, low, high, 0u, 0u);
            *out = differs != 0u ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_signed_char_type(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = s8_at(game, payload) != 0 ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_unsigned_char_type(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = u8_at(game, payload) != 0u ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_signed_short_type(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = s16_at(game, payload) != 0 ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == func_08BC444C(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = u16_at(game, payload) != 0u ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == get_signed_int_type(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = bits(payload->low_word) != 0u ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == static_cast<u32>(func_08B9E8D4(game))) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = bits(payload->low_word) != 0u ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == func_08BC415C(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            const u32 high = payload->high_word;
            const u32 low = bits(payload->low_word);
            *out = (low | high) != 0u ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == func_08BC3FE4(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            const u32 high = payload->high_word;
            const u32 low = bits(payload->low_word);
            *out = (low | high) != 0u ? 1u : 0u;
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == static_cast<u32>(get_current_thread_record(game))) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = u8_at(game, payload);
            return 1u;
        }
    }
    token = descriptor->token;
    if (token == func_08BC4A2C(game)) {
        const Ptr<Object_08C4E448_payload> payload = descriptor->f4;
        if (payload != 0u) {
            *out = s8_at(game, payload) != 0 ? 1u : 0u;
            return 1u;
        }
    }
    return 0u;
}

// Checked cast of a handle: returns the held object's address + 8 when its type (virtual +8, or a default when empty) is the static at 0x08D77380,
// else 0. Both statics are built on first use under their guards.
GT_FUNCTION(0x08C4E6B0u, get_payload_if_type_matches, Word, (Game &game, Ptr<Object_08C4E6B0> handle)) {
    GT_FRAME(0x20u);
    if (handle == 0u) {
        return 0u;
    }
    const u32 held = handle->held_object;
    u32 type;
    if (held != 0u) {
        type = call_virtual(game, held, 8u, {held}).v0;
    } else {
        type = &g_08D75878;
        if (g_08D75290 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75290)) != 0u) {
            g_08D7587C = 0u;
            g_08D75880 = 0u;
            g_08D75878 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75290));
        }
    }
    if (g_08D77378 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D77378)) != 0u) {
        g_08D77388 = 0u;
        g_08D77384 = 0u;
        g_08D77380 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D77378));
    }
    if (type != &g_08D77380) {
        return 0u;
    }
    return handle->held_object + 8u;
}

} // namespace gt::game
