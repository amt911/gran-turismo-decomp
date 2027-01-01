// Structured rewrites of functions from 08C6D2A8 on, in address order (each was a register-style body before; same address, same behaviour).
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
namespace st_08C6D2A8 {

using namespace gt::game::structured;

namespace {

// The streambuf's current byte: read in place, or asked of its virtual +0x24 once the get pointer is at the end (-1 = no more input).
static u32 read_byte_r316(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 position = word(rt, buffer + 8u);
    if (position < word(rt, buffer + 0xCu)) return u8_at(rt, position);
    return call_virtual(rt, ctx, buffer, 0x24u, {buffer});
}

// The character of an iterator {buffer, character}, fetched when not cached yet; an exhausted iterator drops its buffer.
static u32 peek_r316(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &character) {
    if (buffer == 0u) return 0xFFFFFFFFu;
    if (character == 0xFFFFFFFFu) {
        character = read_byte_r316(rt, ctx, buffer);
        if (character == 0xFFFFFFFFu) buffer = 0u;
    }
    return character;
}

// ++ on that iterator (virtual +0x28 once the get pointer is at the end), then fetch the new character.
static void advance_r316(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &character) {
    if (buffer == 0u) return;
    const u32 position = word(rt, buffer + 8u);
    if (position < word(rt, buffer + 0xCu))
        put(rt, buffer + 8u, position + 1u);
    else
        call_virtual(rt, ctx, buffer, 0x28u, {buffer});
    character = read_byte_r316(rt, ctx, buffer);
    if (character == 0xFFFFFFFFu) buffer = 0u;
}

// push_back on the std::string whose data pointer is at `text`; returns where the caller stores the terminator.
static u32 append_byte_r316(Runtime &rt, AllegrexContext &ctx, u32 text, u32 byte) {
    u32 data = word(rt, text);
    const u32 needed = word(rt, data - 0xCu) + 1u;
    if (word(rt, data - 8u) < needed || s32_at(rt, data - 4u) > 0) call(rt, ctx, 0x08C75840u, {text, needed, data});
    data = word(rt, text);
    put8(rt, data + word(rt, data - 0xCu), byte);
    data = word(rt, text);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, needed);
    return data + needed;
}

} // namespace

} // namespace st_08C6D2A8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C6D2A8;

// libstdc++ num_get extraction of a 64-bit signed integer. Arguments: a1/a2 = begin/end stream iterators {buffer, character},
// a3 = ios_base, t0 = iostate word, t1 = destination. Returns the advanced begin iterator in v0/v1.
GT_FUNCTION(0x08C6D2A8u, extract_long_long, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, Ptr<Object_08C6D2A8_1> a1, Ptr<Object_08C6D2A8_2> a2, Ptr<Object_08C6D2A8_3> a3, Ptr<u32> a4, Ptr<Object_08C6D2A8_5> a5)) {
    const Ptr<Object_08C6D2A8_1> begin = a1;
    const Ptr<Object_08C6D2A8_2> end = a2;
    const Ptr<Object_08C6D2A8_3> stream = a3;
    const Ptr<u32> state = a4;
    const Ptr<Object_08C6D2A8_5> destination = a5;
    GT_FRAME(0xA0u);
    // The original keeps its locals in the frame; they are mirrored there at the moment it stores them.
    const auto spill = [&](u32 offset, u32 value) { put(game, frame.at(offset), value); };
    const u32 text = frame.at(4u);  // a local std::string holding the sizes of the digit groups
    u32 last_buffer = end->f0;
    u32 last_character = end->f4;
    spill(0x58u, state);
    spill(0x5Cu, destination);
    u32 buffer = begin->buffer;
    u32 character = begin->character;

    // The punctuation cache of this stream's locale, built on first use.
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const Ptr<Object_08C6D2A8_locale> locale = address_of(stream->f6C);
    const Ptr<Object_08C6D2A8_cell> cell = locale->cell_table->fC + index * 4u;
    Ptr<Object_08C6D2A8_punctuation> punctuation = cell->punctuation;
    spill(0x6Cu, 0u);
    spill(0x68u, 0u);
    spill(0x54u, locale);
    if (punctuation == 0u) {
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
            func_08C661C4(game, created, locale);
        }
        install_slot_entry(game, pointer_cast<Object_08B5C2F8>(locale->cell_table), pointer_cast<Object_08B5C2F8_1>(created), index);
        punctuation = cell->punctuation;
    }
    const Ptr<Object_08C6D2A8_atoms> atoms = address_of(punctuation->atoms);  // '-', '+', 'x', 'X', then the digits from '0' on

    spill(0x50u, atoms);
    const u32 basefield = stream->basefield & 0x4Au;
    spill(0x24u, basefield);
    u32 base = basefield == 0x40u ? 8u : basefield == 8u ? 16u : 10u;

    // A buffer that has no character left counts as the end iterator.
    if (buffer != 0u) peek_r316(game.rt, game.ctx, buffer, character);
    const auto peek_last = [&] {
        peek_r316(game.rt, game.ctx, last_buffer, last_character);
        spill(0x20u, last_buffer);
    };
    spill(0x20u, 0u);
    if (last_buffer != 0u) {
        spill(0x20u, last_buffer);
        peek_last();
    }

    // Sign, leading zeros and the 0x prefix.
    bool at_end = true;
    bool found_zero = false;
    bool negative = false;
    s32 current = 0;
    if ((buffer != 0u) != (last_buffer != 0u)) {
        current = static_cast<s8>(peek_r316(game.rt, game.ctx, buffer, character));
        negative = atoms->negative_sign == current;
        spill(0x48u, negative ? 1u : 0u);
        bool scan = true;
        if (negative || current == atoms->f1) {
            const bool separator = punctuation->has_separator != 0u && current == punctuation->separator_char;
            if (!separator && current != punctuation->f24) {
                advance_r316(game.rt, game.ctx, buffer, character);
                peek_last();
                if ((buffer != 0u) == (last_buffer != 0u))
                    scan = false;
                else
                    current = static_cast<s8>(peek_r316(game.rt, game.ctx, buffer, character));
            }
        }
        spill(0x44u, 0u);
        if (scan) {
            at_end = false;
            for (;;) {
                if (punctuation->has_separator != 0u && current == punctuation->separator_char) break;
                if (current == punctuation->f24) break;
                if (current == s8(atoms->zero_digit) && (!found_zero || base == 10u)) {
                    found_zero = true;
                    spill(0x44u, 1u);
                } else if (!found_zero) {
                    break;
                } else if (current == atoms->f2 || current == atoms->f3) {
                    if (basefield != 0u && base != 16u) break;
                    base = 16u;
                    found_zero = false;
                    spill(0x44u, 0u);
                } else {
                    if (basefield == 0u) base = 8u;
                    break;
                }
                advance_r316(game.rt, game.ctx, buffer, character);
                peek_last();
                if ((buffer != 0u) == (last_buffer != 0u)) {
                    at_end = true;
                    break;
                }
                current = static_cast<s8>(peek_r316(game.rt, game.ctx, buffer, character));
                if (!found_zero) break;
            }
        }
    } else {
        spill(0x44u, 0u);
        spill(0x48u, 0u);
    }
    spill(0x4Cu, at_end ? 1u : 0u);

    const u32 digit_count = base == 16u ? 22u : base;
    spill(0x40u, digit_count);
    put(game, text, table_shared_empty_string);  // the shared empty string
    const OnException leave([&] { leave_characters(game, text); });
    if (punctuation->has_separator != 0u) reserve_string_capacity_2(game, text, 0x20u);

    // The largest magnitude that fits, and the largest value that can still be multiplied by the base.
    const u64 limit = negative ? 0x8000000000000000ull : 0x7FFFFFFFFFFFFFFFull;
    spill(0x18u, static_cast<u32>(limit));
    spill(0x1Cu, static_cast<u32>(limit >> 32));
    const u64 max_before_digit = divide_unsigned_int64(game, static_cast<u32>(limit), static_cast<u32>(limit >> 32), base, 0u);
    const Ptr<u8> digits = address_of(atoms->zero_digit);
    spill(0x28u, digits);

    u32 group_length = 0u;
    bool overflow = false;
    u64 value = 0u;
    if (at_end) {
        spill(0x3Cu, 0u);
        spill(0x38u, 0u);
        spill(0x30u, 0u);
        spill(0x34u, 0u);
    } else {
        const u32 terminator = g_text_terminator;
        put8(game, frame.at(0x60u), terminator);
        spill(0x10u, last_character);
        spill(0x38u, 0u);
        spill(0x30u, 0u);
        spill(0x34u, 0u);
        spill(0x3Cu, 0u);
        for (;;) {
            if (punctuation->has_separator != 0u && current == punctuation->separator_char) {
                if (group_length == 0u) {
                    *state |= 4u;
                    break;
                }
                const Ptr<u8> tail = append_byte_r316(game.rt, game.ctx, text, group_length);
                group_length = 0u;
                spill(0x3Cu, 0u);
                *tail = terminator;
            } else {
                if (current == punctuation->f24) break;
                const u32 found = find_byte_in_memory(game, digits, static_cast<u32>(current), digit_count);
                if (found == 0u) break;
                s32 digit = signed_of(found - digits);
                if (digit >= 16) digit -= 6;  // upper-case hexadecimal
                if (value > max_before_digit) {
                    overflow = true;
                    spill(0x38u, 1u);
                } else {
                    const u64 addend = static_cast<u64>(static_cast<s64>(digit));
                    const u64 product = value * base;
                    if (limit - addend < product) overflow = true;
                    value = product + addend;
                    ++group_length;
                    spill(0x30u, static_cast<u32>(value));
                    spill(0x38u, overflow ? 1u : 0u);
                    spill(0x34u, static_cast<u32>(value >> 32));
                    spill(0x3Cu, group_length);
                }
            }
            advance_r316(game.rt, game.ctx, buffer, character);
            peek_last();
            spill(0x10u, last_character);
            if ((buffer != 0u) == (last_buffer != 0u)) {
                at_end = true;
                break;
            }
            current = static_cast<s8>(peek_r316(game.rt, game.ctx, buffer, character));
        }
    }

    spill(0x4Cu, at_end ? 1u : 0u);

    // Close the last group and check the grouping against the locale's.
    bool bad_grouping = false;
    if (word(game, word(game, text) - 0xCu) != 0u) {
        const Ptr<u8> tail = append_byte_r316(game.rt, game.ctx, text, group_length);
        *tail = g_text_terminator;
        bad_grouping = verify_digit_grouping(game, punctuation->f8, punctuation->fC, text) == 0u;
    }
    if (bad_grouping || (*state & 4u) != 0u || overflow ||
        (group_length == 0u && !found_zero && word(game, word(game, text) - 0xCu) == 0u)) {
        *state |= 4u;  // failbit
    } else {
        const u64 result = negative ? 0u - value : value;
        if (negative) {
            spill(0x30u, static_cast<u32>(result));
            spill(0x34u, static_cast<u32>(result >> 32));
        }
        destination->low_word = static_cast<u32>(result);
        destination->high_word = static_cast<u32>(result >> 32);
    }
    if (at_end) *state |= 2u;  // eofbit

    const u32 data = word(game, text);
    spill(0xCu, character);
    spill(8u, buffer);
    if (data - 0xCu != &g_empty_string_rep) {
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08C74884(game, data - 0xCu);
        }
    }
    return pair(buffer, character);
}

} // namespace gt::game
