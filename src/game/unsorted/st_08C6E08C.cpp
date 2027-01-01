// Structured rewrites of functions from 08C6E08C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C6E08C {

using namespace gt::game::structured;

namespace {

// The character under a stream buffer: the one in its get area, or what its virtual +0x24 answers.
static u32 current_character_zr917(Runtime &rt, AllegrexContext &ctx, u32 reader) {
    const u32 next = word(rt, reader + 8u);
    if (next < word(rt, reader + 0xCu)) return u8_at(rt, next);
    return call_virtual(rt, ctx, reader, 0x24u, {reader});
}

// The character of a cursor, read if it has none yet; -1 without a reader. The reader slot is cleared at the end of input.
static u32 peek_zr917(Runtime &rt, AllegrexContext &ctx, u32 reader_slot, u32 &character) {
    const u32 reader = word(rt, reader_slot);
    if (reader == 0u) return 0xFFFFFFFFu;
    if (character == 0xFFFFFFFFu) {
        character = current_character_zr917(rt, ctx, reader);
        if (character == 0xFFFFFFFFu) put(rt, reader_slot, 0u);
    }
    return character;
}

// Steps a cursor to its next character and returns it; -1 without a reader.
static u32 advance_zr917(Runtime &rt, AllegrexContext &ctx, u32 reader_slot, u32 &character) {
    u32 reader = word(rt, reader_slot);
    if (reader == 0u) return 0xFFFFFFFFu;
    const u32 next = word(rt, reader + 8u);
    if (next < word(rt, reader + 0xCu))
        put(rt, reader + 8u, next + 1u);
    else
        call_virtual(rt, ctx, reader, 0x28u, {reader});
    reader = word(rt, reader_slot);
    character = current_character_zr917(rt, ctx, reader);
    if (character == 0xFFFFFFFFu) put(rt, reader_slot, 0u);
    return character;
}

// Makes the copy-on-write string at `text` writable with room for `size` characters.
static void make_room_zr917(Runtime &rt, AllegrexContext &ctx, u32 text, u32 size) {
    const u32 data = word(rt, text);
    if (word(rt, data - 8u) < size || s32_at(rt, data - 4u) > 0) call(rt, ctx, 0x08C75840u, {text, size});
}

// Writes one character at the end of that string, then its new length and terminator.
static void append_zr917(Runtime &rt, u32 text, u32 character, u32 size, u32 terminator) {
    u32 data = word(rt, text);
    put8(rt, data + word(rt, data - 0xCu), character);
    data = word(rt, text);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, size);
    put8(rt, data + size, u8_at(rt, terminator));
}

} // namespace

} // namespace st_08C6E08C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C6E08C;

// num_get reader of an unsigned 64-bit integer: `begin` and `end` are {reader, character} cursors, `host` the ios_base,
// `state_out` the iostate word, `value_out` the parsed value. Returns the cursor {reader, character} where it stopped.
GT_FUNCTION(0x08C6E08Cu, extract_unsigned_long_long, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, Ptr<Object_08C6E08C_1> begin, Ptr<Object_08C6E08C_2> end, Ptr<Object_08C6E08C_3> host, u32 state_out, u32 value_out)) {
    GT_FRAME(0x90u);
    const Saved callers(game.rt, game.ctx, frame,
                        {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {19u, 0x6Cu}, {20u, 0x70u}, {21u, 0x74u}, {22u, 0x78u},
                         {23u, 0x7Cu}, {30u, 0x80u}, {31u, 0x84u}});
    u32 end_character = end->second_high;
    const u32 end_reader = end->second_low;
    const u32 begin_reader = begin->first_low;
    u32 character = begin->first_high;

    // The locals the original keeps in its frame.
    const u32 text = frame.at(4u);  // a std::string: the digit group lengths
    const u32 reader_slot = frame.at(0x14u);
    GT_LOCAL(u32, end_slot, 0x10u);
    const u32 digits_slot = frame.at(0x18u);
    const u32 total_low = frame.at(0x20u);
    const u32 total_high = frame.at(0x24u);
    const u32 overflow = frame.at(0x28u);
    const u32 group_length = frame.at(0x2Cu);
    const u32 search_count_slot = frame.at(0x30u);
    const u32 leading_zero = frame.at(0x34u);
    // Kept in the frame and read back after the calls, like the other locals.
    const u32 flags_slot = frame.at(0x40u);
    const u32 value_slot = frame.at(0x44u);
    const u32 atoms_slot = frame.at(0x38u);  // "-+xX0123456789abcdefABCDEF"
    put(game, flags_slot, state_out);
    put(game, value_slot, value_out);

    // The numpunct cache of the stream's locale, built on first use.
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const Ptr<Object_08C6E08C_cache_entry> cache_entry = host->f6C->fC + index * 4u;
    Ptr<Object_08C6E08C_cache> cache = cache_entry->cache;
    put(game, frame.at(0x54u), 0u);
    put(game, frame.at(0x50u), 0u);
    const u32 locale = host + 0x6Cu;
    put(game, frame.at(0x3Cu), locale);
    if (cache == 0u) {
        const Ptr<Object_08C595BC> created = operator_new(game, 0x68u);
        created->method_table = methods_08CDBAD8;
        created->f4 = 0u;
        created->f8 = 0u;
        created->fC = 0u;
        created->f10 = 0u;
        created->f14 = 0u;
        created->f18 = 0u;
        created->f1C = 0u;
        created->f20 = 0u;
        created->f24 = 0u;
        created->f25 = 0u;
        created->owns_buffers = 0u;
        {
            const OnException unfinished([&] { delete_unfinished(game, created); });
            func_08C661C4(game, created, word(game, frame.at(0x3Cu)));
        }
        install_slot_entry(game, word(game, word(game, frame.at(0x3Cu))), pointer_cast<Object_08B5C2F8_1>(created), index);
        cache = cache_entry->cache;
    }
    const u32 flags_field = host->fC;
    put(game, atoms_slot, cache + 0x4Au);
    const u32 basefield = flags_field & 0x4Au;
    u32 base = basefield == 0x40u ? 8u : basefield == 8u ? 16u : 10u;

    put(game, reader_slot, begin_reader);
    const u32 begin_peek = peek_zr917(game.rt, game.ctx, reader_slot, character);
    end_slot = end_reader;
    const u32 end_peek = peek_zr917(game.rt, game.ctx, address_of(end_slot), end_character);

    bool at_end = true;
    s32 current = 0;
    if ((begin_peek == 0xFFFFFFFFu) == (end_peek == 0xFFFFFFFFu)) {
        put(game, leading_zero, 0u);
    } else {
        current = static_cast<s8>(peek_zr917(game.rt, game.ctx, reader_slot, character));
        bool parse_prefix = true;
        // A '+' is skipped unless it doubles as the separator or the decimal point.
        if (current == s8_at(game, word(game, atoms_slot) + 1u) &&
            !(cache->has_separator != 0u && cache->f25 == current) && cache->f24 != current) {
            const u32 next_character = advance_zr917(game.rt, game.ctx, reader_slot, character);
            const u32 bound_character = peek_zr917(game.rt, game.ctx, address_of(end_slot), end_character);
            if ((next_character == 0xFFFFFFFFu) == (bound_character == 0xFFFFFFFFu)) {
                put(game, leading_zero, 0u);
                parse_prefix = false;
            } else {
                current = static_cast<s8>(peek_zr917(game.rt, game.ctx, reader_slot, character));
            }
        }
        if (parse_prefix) {
            // Leading zeros and the "0x" prefix, which may also settle the base.
            put(game, leading_zero, 0u);
            while (true) {
                if ((cache->has_separator != 0u && current == cache->f25) ||
                    current == cache->f24) {
                    at_end = false;
                    break;
                }
                const bool zero = current == s8_at(game, word(game, atoms_slot) + 4u);
                if (zero && (word(game, leading_zero) == 0u || base == 10u)) {
                    put(game, leading_zero, 1u);
                } else if (word(game, leading_zero) == 0u) {
                    at_end = false;
                    break;
                } else if (current == s8_at(game, word(game, atoms_slot) + 2u) || current == s8_at(game, word(game, atoms_slot) + 3u)) {
                    if (basefield != 0u && base != 16u) {
                        put(game, leading_zero, 1u);
                        at_end = false;
                        break;
                    }
                    base = 16u;
                    put(game, leading_zero, 0u);
                } else {
                    put(game, leading_zero, 1u);
                    at_end = false;
                    if (basefield == 0u) base = 8u;
                    break;
                }
                const u32 next_character = advance_zr917(game.rt, game.ctx, reader_slot, character);
                const u32 bound_character = peek_zr917(game.rt, game.ctx, address_of(end_slot), end_character);
                if ((next_character == 0xFFFFFFFFu) == (bound_character == 0xFFFFFFFFu)) break;
                current = static_cast<s8>(peek_zr917(game.rt, game.ctx, reader_slot, character));
                if (word(game, leading_zero) == 0u) {
                    at_end = false;
                    break;
                }
                put(game, leading_zero, 1u);
            }
        }
    }

    put(game, search_count_slot, base == 16u ? 0x16u : base);
    const bool reserve = cache->has_separator != 0u;
    put(game, text, table_shared_empty_string);  // the shared empty string
    const OnException leave([&] { leave_characters(game, text); });
    if (reserve) reserve_string_capacity_2(game, text, 0x20u);
    const u64 limit = divide_unsigned_int64(game, 0xFFFFFFFFu, 0xFFFFFFFFu, base, 0u);
    put(game, digits_slot, word(game, atoms_slot) + 4u);

    if (at_end) {
        put(game, group_length, 0u);
        put(game, overflow, 0u);
        put(game, total_low, 0u);
        put(game, total_high, 0u);
    } else {
        put8(game, frame.at(0x48u), g_text_terminator);
        put(game, overflow, 0u);
        put(game, total_low, 0u);
        put(game, total_high, 0u);
        put(game, group_length, 0u);
        while (true) {
            if (cache->has_separator != 0u && current == cache->f25) {
                // A thousands separator records how long the group before it was.
                const u32 group = word(game, group_length);
                if (group == 0u) {
                    put(game, word(game, flags_slot), word(game, word(game, flags_slot)) | 4u);
                    at_end = false;
                    break;
                }
                const u32 size = word(game, word(game, text) - 0xCu) + 1u;
                make_room_zr917(game.rt, game.ctx, text, size);
                put(game, group_length, 0u);
                append_zr917(game, text, group, size, frame.at(0x48u));
            } else {
                if (current == cache->f24) {
                    at_end = false;
                    break;
                }
                const u32 atom =
                    find_byte_in_memory(game, word(game, digits_slot), static_cast<u32>(current), word(game, search_count_slot));
                if (atom == 0u) {
                    at_end = false;
                    break;
                }
                s32 digit = signed_of(atom - word(game, digits_slot));
                if (digit >= 16) digit -= 6;  // the capital hex digits
                const u64 total = static_cast<u64>(word(game, total_high)) << 32 | word(game, total_low);
                if (limit < total) {
                    put(game, overflow, 1u);
                } else {
                    const u64 product = total * base;
                    const u64 wide_digit = static_cast<u64>(static_cast<s64>(digit));
                    const u32 too_big = product > ~wide_digit ? 1u : 0u;
                    const u64 sum = product + wide_digit;
                    put(game, total_low, static_cast<u32>(sum));
                    put(game, overflow, word(game, overflow) | too_big);
                    put(game, total_high, static_cast<u32>(sum >> 32));
                    put(game, group_length, word(game, group_length) + 1u);
                }
            }
            const u32 next_character = advance_zr917(game.rt, game.ctx, reader_slot, character);
            const u32 bound_character = peek_zr917(game.rt, game.ctx, address_of(end_slot), end_character);
            if ((next_character == 0xFFFFFFFFu) == (bound_character == 0xFFFFFFFFu)) {
                at_end = true;
                break;
            }
            current = static_cast<s8>(peek_zr917(game.rt, game.ctx, reader_slot, character));
        }
    }

    // With separators seen, close the last group and check the grouping against the locale's.
    u32 data = word(game, text);
    if (word(game, data - 0xCu) != 0u) {
        const u32 size = word(game, data - 0xCu) + 1u;
        const u32 group = word(game, group_length);
        make_room_zr917(game.rt, game.ctx, text, size);
        append_zr917(game, text, group, size, &g_text_terminator);
        if (verify_digit_grouping(game, cache->f8, cache->fC, text) == 0u) {
            const Ptr<u32> failed_state = word(game, flags_slot);
            *failed_state |= 4u;
        }
        data = word(game, text);
    }

    const Ptr<Object_08C6E08C_out_flags_v2> out_flags = word(game, flags_slot);
    const u32 state = out_flags->f0;
    if ((state & 4u) == 0u && word(game, overflow) == 0u &&
        (word(game, group_length) != 0u || word(game, leading_zero) != 0u || word(game, data - 0xCu) != 0u)) {
        const u32 low = word(game, total_low);
        const u32 high = word(game, total_high);
        const Ptr<Object_08C6E08C_out_value> out_value = word(game, value_slot);
        out_value->low_word = low;
        out_value->high_word = high;
    } else {
        out_flags->f0 = state | 4u;
    }
    if (at_end) {
        const Ptr<u32> eof_state = word(game, flags_slot);
        *eof_state |= 2u;
    }

    const u32 stopped_reader = word(game, reader_slot);
    put(game, frame.at(0xCu), character);
    put(game, frame.at(8u), stopped_reader);
    if (data - 0xCu != &g_empty_string_rep) {
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
            func_08C74884(game, data - 0xCu);
    }
    return pair(word(game, frame.at(8u)), word(game, frame.at(0xCu)));
}

} // namespace gt::game
