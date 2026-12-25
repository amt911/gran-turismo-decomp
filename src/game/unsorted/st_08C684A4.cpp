// Structured rewrites of functions from 08C684A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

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

// num_get float extraction: reads sign, digits, grouping, point and exponent from [*a1, *a2) with the locale of stream a3,
// appends the plain text to the string at t1, sets fail / eof bits in *t0 and returns the advanced begin iterator.
void func_08C684A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 stream = argument(ctx, 3);
    const u32 state = argument(ctx, 4);
    const u32 extracted = argument(ctx, 5);
    GuestFrame frame(ctx, 0x70u);
    const u32 found = frame.at(4u);  // string of digit group sizes
    const u32 global_terminator = 0x08CDBE28u;
    const u32 kept_terminator = frame.at(0x30u);
    const u32 locale = stream + 0x6Cu;

    u32 end_buffer = word(rt, end);
    u32 end_char = word(rt, end + 4u);
    put(rt, frame.at(0x28u), state);
    put(rt, frame.at(0x2Cu), extracted);
    const u32 begin_buffer = word(rt, begin);
    u32 begin_char = word(rt, begin + 4u);

    // The numpunct cache of the locale, created when its slot is empty.
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u});
    const u32 slot = word(rt, word(rt, locale) + 0xCu) + index * 4u;
    u32 cache = word(rt, slot);
    put(rt, frame.at(0x38u), 0u);
    put(rt, frame.at(0x3Cu), 0u);
    if (cache == 0u) {
        const u32 object = call(rt, ctx, 0x08B62344u, {0x68u});
        put(rt, object, 0x08CDBAD8u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, 0u);
        put8(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put8(rt, object + 0x24u, 0u);
        put8(rt, object + 0x25u, 0u);
        put8(rt, object + 0x64u, 0u);
        call(rt, ctx, 0x08C661C4u, {object, locale});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, locale), object, index});
        cache = word(rt, slot);
    }
    const u32 literals = cache + 0x4Au;

    u32 buffer = 0u;
    u32 begin_value = 0xFFFFFFFFu;
    if (begin_buffer != 0u) {
        buffer = begin_buffer;
        if (begin_char == 0xFFFFFFFFu) {
            begin_char = stream_peek_zr922(rt, ctx, begin_buffer);
            if (begin_char == 0xFFFFFFFFu) buffer = 0u;
        }
        begin_value = begin_char;
    }

    const u32 end_slot = frame.at(0x10u);
    put(rt, end_slot, 0u);
    if (end_buffer != 0u) put(rt, end_slot, end_buffer);
    auto end_at_end = [&]() -> bool {
        const u32 source = word(rt, end_slot);
        if (source == 0u) return true;
        if (end_char == 0xFFFFFFFFu) {
            end_char = stream_peek_zr922(rt, ctx, source);
            if (end_char == 0xFFFFFFFFu) put(rt, end_slot, 0u);
        }
        return end_char == 0xFFFFFFFFu;
    };
    auto extracted_string = [&]() -> u32 { return word(rt, frame.at(0x2Cu)); };
    auto group_string = [&]() -> u32 { return found; };
    auto add_state = [&](u32 bits) {
        const u32 flags = word(rt, frame.at(0x28u));
        put(rt, flags, word(rt, flags) | bits);
    };

    s32 current = -1;
    // ++begin; true when the input is over, otherwise `current` is the new character.
    auto advance = [&]() -> bool {
        bool begin_at_end = true;
        if (buffer != 0u) {
            begin_char = stream_next_zr922(rt, ctx, buffer);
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
    auto is_thousands = [&]() -> bool { return u8_at(rt, cache + 0x10u) != 0u && current == s8_at(rt, cache + 0x25u); };
    auto is_decimal = [&]() -> bool { return current == s8_at(rt, cache + 0x24u); };

    bool end_over = true;
    if (end_buffer != 0u) {
        if (end_char == 0xFFFFFFFFu) {
            end_char = stream_peek_zr922(rt, ctx, end_buffer);
            put(rt, end_slot, end_char == 0xFFFFFFFFu ? 0u : end_buffer);
        }
        end_over = end_char == 0xFFFFFFFFu;
    }
    bool at_end = (begin_value == 0xFFFFFFFFu) == end_over;
    if (!at_end) {
        current = buffer != 0u ? static_cast<s8>(begin_char) : -1;
        const bool plus = current == s8_at(rt, literals + 1u);
        if ((plus || current == s8_at(rt, literals)) && !is_thousands() && !is_decimal()) {
            append_zr922(rt, ctx, extracted_string, plus ? 0x2Bu : 0x2Du, global_terminator);
            at_end = advance();
        }
    }
    put(rt, frame.at(0x24u), 0u);
    // Leading zeros: one '0' is kept.
    while (!at_end) {
        if (is_thousands() || is_decimal() || current != s8_at(rt, literals + 4u)) break;
        if (word(rt, frame.at(0x24u)) == 0u) {
            append_zr922(rt, ctx, extracted_string, 0x30u, global_terminator);
            put(rt, frame.at(0x24u), 1u);
        }
        at_end = advance();
    }

    put(rt, found, 0x08D774A4u);
    if (u8_at(rt, cache + 0x10u) != 0u) call(rt, ctx, 0x08C75840u, {found, 0x20u});
    put(rt, frame.at(0x14u), literals + 4u);

    auto set_decimal = [&](bool value) { put(rt, frame.at(0x20u), value ? 1u : 0u); };
    auto set_exponent = [&](bool value) { put(rt, frame.at(0x1Cu), value ? 1u : 0u); };
    auto set_group_size = [&](u32 value) { put(rt, frame.at(0x18u), value); };
    auto found_decimal = [&]() -> bool { return word(rt, frame.at(0x20u)) != 0u; };
    auto found_exponent = [&]() -> bool { return word(rt, frame.at(0x1Cu)) != 0u; };
    auto group_size = [&]() -> u32 { return word(rt, frame.at(0x18u)); };
    auto group_byte = [&]() -> u32 { return static_cast<u32>(static_cast<s8>(group_size())); };
    if (at_end) {
        set_exponent(false);
        set_decimal(false);
        set_group_size(0u);
    } else {
        put8(rt, kept_terminator, u8_at(rt, global_terminator));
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
                append_zr922(rt, ctx, group_string, group_byte(), kept_terminator);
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
                if (word(rt, word(rt, found) - 0xCu) != 0u) {
                    append_zr922(rt, ctx, group_string, group_byte(), kept_terminator);
                }
                append_zr922(rt, ctx, extracted_string, 0x2Eu, kept_terminator);
                set_decimal(true);
                set_exponent(false);
                at_end = advance();
            } else {
                const u32 hit =
                    call(rt, ctx, 0x08B79998u, {word(rt, frame.at(0x14u)), static_cast<u32>(current), 10u});
                if (hit != 0u) {
                    const u32 digits = word(rt, 0x08CE0E14u);
                    const u32 digit = u8_at(rt, hit - literals + digits);
                    append_zr922(rt, ctx, extracted_string, digit, kept_terminator);
                    set_group_size(group_size() + 1u);
                    put(rt, frame.at(0x24u), 1u);
                    at_end = advance();
                    continue;
                }
                if (current != s8_at(rt, literals + 0x12u) && current != s8_at(rt, literals + 0x18u)) break;
                if (word(rt, frame.at(0x24u)) == 0u) break;
                if (found_exponent()) {
                    set_exponent(true);
                    break;
                }
                if (word(rt, word(rt, found) - 0xCu) != 0u && !found_decimal()) {
                    append_zr922(rt, ctx, group_string, group_byte(), kept_terminator);
                }
                append_zr922(rt, ctx, extracted_string, 0x65u, global_terminator);
                at_end = advance();
                if (at_end) {
                    set_exponent(true);
                    break;
                }
                // An optional sign of the exponent.
                const bool plus = current == s8_at(rt, literals + 1u);
                if ((plus || current == s8_at(rt, literals)) && !is_thousands() && !is_decimal()) {
                    append_zr922(rt, ctx, extracted_string, plus ? 0x2Bu : 0x2Du, global_terminator);
                    put(rt, frame.at(0x24u), 1u);
                    set_exponent(true);
                    at_end = advance();
                } else {
                    put(rt, frame.at(0x24u), 1u);
                    set_exponent(true);
                }
            }
        }
    }

    // The group sizes are checked against the locale's grouping.
    u32 data = word(rt, found);
    if (word(rt, data - 0xCu) != 0u) {
        const bool decimal = found_decimal(), exponent = found_exponent();
        if (!decimal && !exponent) {
            append_zr922(rt, ctx, group_string, group_byte(), global_terminator);
        }
        const u32 verified = call(rt, ctx, 0x08B60568u, {word(rt, cache + 8u), word(rt, cache + 0xCu), found});
        data = word(rt, found);
        if (verified == 0u) add_state(4u);
    }
    if (at_end) add_state(2u);

    // The group string is released.
    const u32 representation = data - 0xCu;
    put(rt, frame.at(0xCu), begin_char);
    put(rt, frame.at(8u), buffer);
    if (representation != 0x08D77498u) {
        const u32 before = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(before) <= 0) call(rt, ctx, 0x08C74884u, {representation, frame.at(0u)});
    }
    give_pair(ctx, word(rt, frame.at(8u)), word(rt, frame.at(0xCu)));
}

} // namespace st_08C684A4
} // namespace gt::game

GT_DECOMP(0x08C684A4u, gt::game::st_08C684A4::func_08C684A4, gt::ReturnKind::DoubleWord);
