// Structured rewrites of functions from 08C684A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CE0.hpp"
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
namespace st_08C684A4 {

using namespace gt::game::structured;

namespace {

// The current character of a stream buffer: the byte at its cursor, or the virtual at +0x24 when the buffer is used up.
static u32 stream_peek_zr922(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 cursor = word(rt, buffer + 8u);
    if (cursor < word(rt, buffer + 0xCu)) return u8_at(rt, cursor);
    return call_virtual(rt, ctx, buffer, 0x24u, {buffer});
}
// Steps a stream buffer (virtual +0x28 when used up) and returns the new current character.
static u32 stream_next_zr922(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 cursor = word(rt, buffer + 8u);
    if (cursor < word(rt, buffer + 0xCu)) {
        put(rt, buffer + 8u, cursor + 1u);
    } else {
        call_virtual(rt, ctx, buffer, 0x28u, {buffer});
    }
    return stream_peek_zr922(rt, ctx, buffer);
}
// push_back on a string. `string_of` gives the address of its data pointer and is asked again after every change, as that
// address may itself be held in memory; the terminating byte is read from `terminator`.
template <typename StringOf>
static void append_zr922(Runtime &rt, AllegrexContext &ctx, StringOf string_of, u32 value, u32 terminator) {
    u32 data = word(rt, string_of());
    u32 length = word(rt, data - 0xCu);
    const u32 grown = length + 1u;
    if (word(rt, data - 8u) < grown || s32_at(rt, data - 4u) > 0) {
        call(rt, ctx, 0x08C75840u, {string_of(), grown});
        data = word(rt, string_of());
        length = word(rt, data - 0xCu);
    }
    put8(rt, data + length, value);
    data = word(rt, string_of());
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, grown);
    put8(rt, data + grown, u8_at(rt, terminator));
}

} // namespace

} // namespace st_08C684A4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C684A4;

// num_get float extraction: reads sign, digits, grouping, point and exponent from [*a1, *a2) with the locale of stream a3,
// appends the plain text to the string at t1, sets fail / eof bits in *t0 and returns the advanced begin iterator.
GT_FUNCTION(0x08C684A4u, extract_float, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, Ptr<Object_08C684A4_1> begin, Ptr<Object_08C684A4_2> end, Ptr<Object_08C684A4_3> stream, u32 state, u32 extracted)) {
    GT_FRAME(0x70u);
    const u32 found = frame.at(4u);  // string of digit group sizes
    const Ptr<u8> global_terminator = &g_text_terminator;
    const u32 kept_terminator = frame.at(0x30u);
    const Ptr<Object_08C684A4_locale> locale = address_of(stream->locale);

    u32 end_buffer = end->end_buffer;
    u32 end_char = end->end_char;
    put(game, frame.at(0x28u), state);
    put(game, frame.at(0x2Cu), extracted);
    const u32 begin_buffer = begin->begin_buffer;
    u32 begin_char = begin->begin_char;

    // The numpunct cache of the locale, created when its slot is empty.
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const Ptr<Object_08C684A4_slot> slot = locale->slot_table->fC + index * 4u;
    Ptr<Object_08C684A4_cache> cache = slot->cache;
    put(game, frame.at(0x38u), 0u);
    put(game, frame.at(0x3Cu), 0u);
    if (cache == 0u) {
        const Ptr<Object_08C595BC> object = operator_new(game, 0x68u);
        object->method_table = methods_08CDBAD8;
        object->f4 = 0u;
        object->f8 = 0u;
        object->fC = 0u;
        object->f10 = 0u;
        object->f14 = 0u;
        object->f18 = 0u;
        object->f1C = 0u;
        object->f20 = 0u;
        object->f24 = 0u;
        object->f25 = 0u;
        object->owns_buffers = 0u;
        {
            const OnException unfinished([&] { delete_unfinished(game, object); });
            func_08C661C4(game, object, locale);
        }
        install_slot_entry(game, pointer_cast<Object_08B5C2F8>(locale->slot_table), pointer_cast<Object_08B5C2F8_1>(object), index);
        cache = slot->cache;
    }
    const Ptr<Object_08C684A4_literals> literals = address_of(cache->f4A);

    u32 buffer = 0u;
    u32 begin_value = 0xFFFFFFFFu;
    if (begin_buffer != 0u) {
        buffer = begin_buffer;
        if (begin_char == 0xFFFFFFFFu) {
            begin_char = stream_peek_zr922(game.rt, game.ctx, begin_buffer);
            if (begin_char == 0xFFFFFFFFu) buffer = 0u;
        }
        begin_value = begin_char;
    }

    const u32 end_slot = frame.at(0x10u);
    put(game, end_slot, 0u);
    if (end_buffer != 0u) put(game, end_slot, end_buffer);
    auto end_at_end = [&]() -> bool {
        const u32 source = word(game, end_slot);
        if (source == 0u) return true;
        if (end_char == 0xFFFFFFFFu) {
            end_char = stream_peek_zr922(game.rt, game.ctx, source);
            if (end_char == 0xFFFFFFFFu) put(game, end_slot, 0u);
        }
        return end_char == 0xFFFFFFFFu;
    };
    auto extracted_string = [&]() -> u32 { return word(game, frame.at(0x2Cu)); };
    auto group_string = [&]() -> u32 { return found; };
    auto add_state = [&](u32 bits) {
        const Ptr<u32> flags = word(game, frame.at(0x28u));
        *flags |= bits;
    };

    s32 current = -1;
    // ++begin; true when the input is over, otherwise `current` is the new character.
    auto advance = [&]() -> bool {
        bool begin_at_end = true;
        if (buffer != 0u) {
            begin_char = stream_next_zr922(game.rt, game.ctx, buffer);
            if (begin_char == 0xFFFFFFFFu) {
                buffer = 0u;
            } else {
                begin_at_end = false;
            }
        }
        if (begin_at_end == end_at_end()) return true;
        current = buffer != 0u ? static_cast<s8>(begin_char) : -1;
        return false;
    };
    auto is_thousands = [&]() -> bool { return cache->use_grouping != 0u && current == cache->thousands_separator; };
    auto is_decimal = [&]() -> bool { return current == cache->f24; };

    bool end_over = true;
    if (end_buffer != 0u) {
        if (end_char == 0xFFFFFFFFu) {
            end_char = stream_peek_zr922(game.rt, game.ctx, end_buffer);
            put(game, end_slot, end_char == 0xFFFFFFFFu ? 0u : end_buffer);
        }
        end_over = end_char == 0xFFFFFFFFu;
    }
    bool at_end = (begin_value == 0xFFFFFFFFu) == end_over;
    if (!at_end) {
        current = buffer != 0u ? static_cast<s8>(begin_char) : -1;
        const bool plus = current == literals->f1;
        if ((plus || current == literals->minus_sign) && !is_thousands() && !is_decimal()) {
            append_zr922(game.rt, game.ctx, extracted_string, plus ? 0x2Bu : 0x2Du, global_terminator);
            at_end = advance();
        }
    }
    put(game, frame.at(0x24u), 0u);
    // Leading zeros: one '0' is kept.
    while (!at_end) {
        if (is_thousands() || is_decimal() || current != literals->f4) break;
        if (word(game, frame.at(0x24u)) == 0u) {
            append_zr922(game.rt, game.ctx, extracted_string, 0x30u, global_terminator);
            put(game, frame.at(0x24u), 1u);
        }
        at_end = advance();
    }

    put(game, found, table_shared_empty_string);
    const OnException leave([&] { leave_characters(game, found); });
    if (cache->use_grouping != 0u) reserve_string_capacity_2(game, found, 0x20u);
    put(game, frame.at(0x14u), literals + 4u);

    auto set_decimal = [&](bool value) { put(game, frame.at(0x20u), value ? 1u : 0u); };
    auto set_exponent = [&](bool value) { put(game, frame.at(0x1Cu), value ? 1u : 0u); };
    auto set_group_size = [&](u32 value) { put(game, frame.at(0x18u), value); };
    auto found_decimal = [&]() -> bool { return word(game, frame.at(0x20u)) != 0u; };
    auto found_exponent = [&]() -> bool { return word(game, frame.at(0x1Cu)) != 0u; };
    auto group_size = [&]() -> u32 { return word(game, frame.at(0x18u)); };
    auto group_byte = [&]() -> u32 { return static_cast<u32>(static_cast<s8>(group_size())); };
    if (at_end) {
        set_exponent(false);
        set_decimal(false);
        set_group_size(0u);
    } else {
        put8(game, kept_terminator, *global_terminator);
        set_decimal(false);
        set_exponent(false);
        set_group_size(0u);
        while (!at_end) {
            if (is_thousands()) {
                if (found_decimal()) {
                    set_decimal(true);
                    break;
                }
                if (found_exponent()) {
                    set_exponent(true);
                    set_decimal(false);
                    break;
                }
                if (group_size() == 0u) {
                    set_exponent(false);
                    set_decimal(false);
                    add_state(4u);
                    break;
                }
                append_zr922(game.rt, game.ctx, group_string, group_byte(), kept_terminator);
                set_decimal(false);
                set_exponent(false);
                set_group_size(0u);
                at_end = advance();
            } else if (is_decimal()) {
                if (found_decimal()) {
                    set_decimal(true);
                    break;
                }
                if (found_exponent()) {
                    set_exponent(true);
                    set_decimal(false);
                    break;
                }
                if (word(game, word(game, found) - 0xCu) != 0u) {
                    append_zr922(game.rt, game.ctx, group_string, group_byte(), kept_terminator);
                }
                append_zr922(game.rt, game.ctx, extracted_string, 0x2Eu, kept_terminator);
                set_decimal(true);
                set_exponent(false);
                at_end = advance();
            } else {
                const u32 hit =
                    find_byte_in_memory(game, word(game, frame.at(0x14u)), static_cast<u32>(current), 10u);
                if (hit != 0u) {
                    const u32 digits = g_number_punctuation;
                    const u32 digit = u8_at(game, hit - literals + digits);
                    append_zr922(game.rt, game.ctx, extracted_string, digit, kept_terminator);
                    set_group_size(group_size() + 1u);
                    put(game, frame.at(0x24u), 1u);
                    at_end = advance();
                    continue;
                }
                if (current != literals->f12 && current != literals->f18) break;
                if (word(game, frame.at(0x24u)) == 0u) break;
                if (found_exponent()) {
                    set_exponent(true);
                    break;
                }
                if (word(game, word(game, found) - 0xCu) != 0u && !found_decimal()) {
                    append_zr922(game.rt, game.ctx, group_string, group_byte(), kept_terminator);
                }
                append_zr922(game.rt, game.ctx, extracted_string, 0x65u, global_terminator);
                at_end = advance();
                if (at_end) {
                    set_exponent(true);
                    break;
                }
                // An optional sign of the exponent.
                const bool plus = current == literals->f1;
                if ((plus || current == literals->minus_sign) && !is_thousands() && !is_decimal()) {
                    append_zr922(game.rt, game.ctx, extracted_string, plus ? 0x2Bu : 0x2Du, global_terminator);
                    put(game, frame.at(0x24u), 1u);
                    set_exponent(true);
                    at_end = advance();
                } else {
                    put(game, frame.at(0x24u), 1u);
                    set_exponent(true);
                }
            }
        }
    }

    // The group sizes are checked against the locale's grouping.
    u32 data = word(game, found);
    if (word(game, data - 0xCu) != 0u) {
        const bool decimal = found_decimal(), exponent = found_exponent();
        if (!decimal && !exponent) {
            append_zr922(game.rt, game.ctx, group_string, group_byte(), global_terminator);
        }
        const u32 verified = verify_digit_grouping(game, cache->groups, cache->fC, found);
        data = word(game, found);
        if (verified == 0u) add_state(4u);
    }
    if (at_end) add_state(2u);

    // The group string is released.
    const u32 representation = data - 0xCu;
    put(game, frame.at(0xCu), begin_char);
    put(game, frame.at(8u), buffer);
    if (representation != &g_empty_string_rep) {
        const u32 before = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(before) <= 0) func_08C74884(game, representation);
    }
    return pair(word(game, frame.at(8u)), word(game, frame.at(0xCu)));
}

} // namespace gt::game
