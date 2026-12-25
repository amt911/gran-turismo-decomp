// Structured rewrites of functions from 08C6E08C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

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

// num_get reader of an unsigned 64-bit integer: a1 and a2 are the {reader, character} cursors (begin, end), a3 the ios_base,
// t0 the iostate word, t1 the parsed value. Returns the first cursor where it stopped (v0 reader, v1 character).
void func_08C6E08C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const Saved callers(rt, ctx, frame,
                        {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {19u, 0x6Cu}, {20u, 0x70u}, {21u, 0x74u}, {22u, 0x78u},
                         {23u, 0x7Cu}, {30u, 0x80u}, {31u, 0x84u}});
    const u32 host = argument(ctx, 3);
    u32 end_character = word(rt, argument(ctx, 2) + 4u);
    const u32 end_reader = word(rt, argument(ctx, 2));
    const u32 begin_reader = word(rt, argument(ctx, 1));
    u32 character = word(rt, argument(ctx, 1) + 4u);

    // The locals the original keeps in its frame.
    const u32 text = frame.at(4u);  // a std::string: the digit group lengths
    const u32 reader_slot = frame.at(0x14u);
    const u32 end_slot = frame.at(0x10u);
    const u32 digits_slot = frame.at(0x18u);
    const u32 measure_low = frame.at(0x20u);
    const u32 measure_high = frame.at(0x24u);
    const u32 overflow = frame.at(0x28u);
    const u32 length = frame.at(0x2Cu);
    const u32 count_slot = frame.at(0x30u);
    const u32 leading_zero = frame.at(0x34u);
    // Kept in the frame and read back after the calls, like the other locals.
    const u32 flags_slot = frame.at(0x40u);
    const u32 value_slot = frame.at(0x44u);
    const u32 atoms_slot = frame.at(0x38u);  // "-+xX0123456789abcdefABCDEF"
    put(rt, flags_slot, argument(ctx, 4));
    put(rt, value_slot, argument(ctx, 5));

    // The numpunct cache of the stream's locale, built on first use.
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u, argument(ctx, 1), argument(ctx, 2), host});
    const u32 cache_entry = word(rt, word(rt, host + 0x6Cu) + 0xCu) + index * 4u;
    u32 cache = word(rt, cache_entry);
    put(rt, frame.at(0x54u), 0u);
    put(rt, frame.at(0x50u), 0u);
    const u32 locale = host + 0x6Cu;
    put(rt, frame.at(0x3Cu), locale);
    if (cache == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {0x68u});
        put(rt, created, 0x08CDBAD8u);
        put(rt, created + 4u, 0u);
        put(rt, created + 8u, 0u);
        put(rt, created + 0xCu, 0u);
        put8(rt, created + 0x10u, 0u);
        put(rt, created + 0x14u, 0u);
        put(rt, created + 0x18u, 0u);
        put(rt, created + 0x1Cu, 0u);
        put(rt, created + 0x20u, 0u);
        put8(rt, created + 0x24u, 0u);
        put8(rt, created + 0x25u, 0u);
        put8(rt, created + 0x64u, 0u);
        call(rt, ctx, 0x08C661C4u, {created, word(rt, frame.at(0x3Cu))});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, word(rt, frame.at(0x3Cu))), created, index});
        cache = word(rt, cache_entry);
    }
    const u32 flags_field = word(rt, host + 0xCu);
    put(rt, atoms_slot, cache + 0x4Au);
    const u32 basefield = flags_field & 0x4Au;
    u32 base = basefield == 0x40u ? 8u : basefield == 8u ? 16u : 10u;

    put(rt, reader_slot, begin_reader);
    const u32 first = peek_zr917(rt, ctx, reader_slot, character);
    put(rt, end_slot, end_reader);
    const u32 last = peek_zr917(rt, ctx, end_slot, end_character);

    bool finished = true;
    s32 current = 0;
    if ((first == 0xFFFFFFFFu) == (last == 0xFFFFFFFFu)) {
        put(rt, leading_zero, 0u);
    } else {
        current = static_cast<s8>(peek_zr917(rt, ctx, reader_slot, character));
        bool parse_prefix = true;
        // A '+' is skipped unless it doubles as the separator or the decimal point.
        if (current == s8_at(rt, word(rt, atoms_slot) + 1u) &&
            !(u8_at(rt, cache + 0x10u) != 0u && s8_at(rt, cache + 0x25u) == current) && s8_at(rt, cache + 0x24u) != current) {
            const u32 staged = advance_zr917(rt, ctx, reader_slot, character);
            const u32 other = peek_zr917(rt, ctx, end_slot, end_character);
            if ((staged == 0xFFFFFFFFu) == (other == 0xFFFFFFFFu)) {
                put(rt, leading_zero, 0u);
                parse_prefix = false;
            } else {
                current = static_cast<s8>(peek_zr917(rt, ctx, reader_slot, character));
            }
        }
        if (parse_prefix) {
            // Leading zeros and the "0x" prefix, which may also settle the base.
            put(rt, leading_zero, 0u);
            while (true) {
                if ((u8_at(rt, cache + 0x10u) != 0u && current == s8_at(rt, cache + 0x25u)) ||
                    current == s8_at(rt, cache + 0x24u)) {
                    finished = false;
                    break;
                }
                const bool zero = current == s8_at(rt, word(rt, atoms_slot) + 4u);
                if (zero && (word(rt, leading_zero) == 0u || base == 10u)) {
                    put(rt, leading_zero, 1u);
                } else if (word(rt, leading_zero) == 0u) {
                    finished = false;
                    break;
                } else if (current == s8_at(rt, word(rt, atoms_slot) + 2u) || current == s8_at(rt, word(rt, atoms_slot) + 3u)) {
                    if (basefield != 0u && base != 16u) {
                        put(rt, leading_zero, 1u);
                        finished = false;
                        break;
                    }
                    base = 16u;
                    put(rt, leading_zero, 0u);
                } else {
                    put(rt, leading_zero, 1u);
                    finished = false;
                    if (basefield == 0u) base = 8u;
                    break;
                }
                const u32 staged = advance_zr917(rt, ctx, reader_slot, character);
                const u32 other = peek_zr917(rt, ctx, end_slot, end_character);
                if ((staged == 0xFFFFFFFFu) == (other == 0xFFFFFFFFu)) break;
                current = static_cast<s8>(peek_zr917(rt, ctx, reader_slot, character));
                if (word(rt, leading_zero) == 0u) {
                    finished = false;
                    break;
                }
                put(rt, leading_zero, 1u);
            }
        }
    }

    put(rt, count_slot, base == 16u ? 0x16u : base);
    const bool reserve = u8_at(rt, cache + 0x10u) != 0u;
    put(rt, text, 0x08D774A4u);  // the shared empty string
    if (reserve) call(rt, ctx, 0x08C75840u, {text, 0x20u});
    const u64 budget = call_wide(rt, ctx, 0x08B702B4u, {0xFFFFFFFFu, 0xFFFFFFFFu, base, 0u});
    put(rt, digits_slot, word(rt, atoms_slot) + 4u);

    if (finished) {
        put(rt, length, 0u);
        put(rt, overflow, 0u);
        put(rt, measure_low, 0u);
        put(rt, measure_high, 0u);
    } else {
        put8(rt, frame.at(0x48u), u8_at(rt, 0x08CDBE28u));
        put(rt, overflow, 0u);
        put(rt, measure_low, 0u);
        put(rt, measure_high, 0u);
        put(rt, length, 0u);
        while (true) {
            if (u8_at(rt, cache + 0x10u) != 0u && current == s8_at(rt, cache + 0x25u)) {
                // A thousands separator records how long the group before it was.
                const u32 group = word(rt, length);
                if (group == 0u) {
                    put(rt, word(rt, flags_slot), word(rt, word(rt, flags_slot)) | 4u);
                    finished = false;
                    break;
                }
                const u32 size = word(rt, word(rt, text) - 0xCu) + 1u;
                make_room_zr917(rt, ctx, text, size);
                put(rt, length, 0u);
                append_zr917(rt, text, group, size, frame.at(0x48u));
            } else {
                if (current == s8_at(rt, cache + 0x24u)) {
                    finished = false;
                    break;
                }
                const u32 found =
                    call(rt, ctx, 0x08B79998u, {word(rt, digits_slot), static_cast<u32>(current), word(rt, count_slot)});
                if (found == 0u) {
                    finished = false;
                    break;
                }
                s32 digit = signed_of(found - word(rt, digits_slot));
                if (digit >= 16) digit -= 6;  // the capital hex digits
                const u64 measure = static_cast<u64>(word(rt, measure_high)) << 32 | word(rt, measure_low);
                if (budget < measure) {
                    put(rt, overflow, 1u);
                } else {
                    const u64 product = measure * base;
                    const u64 wide_digit = static_cast<u64>(static_cast<s64>(digit));
                    const u32 too_big = product > ~wide_digit ? 1u : 0u;
                    const u64 sum = product + wide_digit;
                    put(rt, measure_low, static_cast<u32>(sum));
                    put(rt, overflow, word(rt, overflow) | too_big);
                    put(rt, measure_high, static_cast<u32>(sum >> 32));
                    put(rt, length, word(rt, length) + 1u);
                }
            }
            const u32 staged = advance_zr917(rt, ctx, reader_slot, character);
            const u32 other = peek_zr917(rt, ctx, end_slot, end_character);
            if ((staged == 0xFFFFFFFFu) == (other == 0xFFFFFFFFu)) {
                finished = true;
                break;
            }
            current = static_cast<s8>(peek_zr917(rt, ctx, reader_slot, character));
        }
    }

    // With separators seen, close the last group and check the grouping against the locale's.
    u32 data = word(rt, text);
    if (word(rt, data - 0xCu) != 0u) {
        const u32 size = word(rt, data - 0xCu) + 1u;
        const u32 group = word(rt, length);
        make_room_zr917(rt, ctx, text, size);
        append_zr917(rt, text, group, size, 0x08CDBE28u);
        if (call(rt, ctx, 0x08B60568u, {word(rt, cache + 8u), word(rt, cache + 0xCu), text}) == 0u) {
            const u32 out_flags = word(rt, flags_slot);
            put(rt, out_flags, word(rt, out_flags) | 4u);
        }
        data = word(rt, text);
    }

    const u32 out_flags = word(rt, flags_slot);
    const u32 state = word(rt, out_flags);
    if ((state & 4u) == 0u && word(rt, overflow) == 0u &&
        (word(rt, length) != 0u || word(rt, leading_zero) != 0u || word(rt, data - 0xCu) != 0u)) {
        const u32 low = word(rt, measure_low), high = word(rt, measure_high);
        const u32 out_value = word(rt, value_slot);
        put(rt, out_value, low);
        put(rt, out_value + 4u, high);
    } else {
        put(rt, out_flags, state | 4u);
    }
    if (finished) {
        const u32 target = word(rt, flags_slot);
        put(rt, target, word(rt, target) | 2u);
    }

    const u32 stopped_reader = word(rt, reader_slot);
    put(rt, frame.at(0xCu), character);
    put(rt, frame.at(8u), stopped_reader);
    if (data - 0xCu != 0x08D77498u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu, stopped_reader, 0x08D77498u})) <= 0)
            call(rt, ctx, 0x08C74884u, {data - 0xCu, frame.at(0u)});
    }
    give_pair(ctx, word(rt, frame.at(8u)), word(rt, frame.at(0xCu)));
}

} // namespace st_08C6E08C
} // namespace gt::game

GT_DECOMP(0x08C6E08Cu, gt::game::st_08C6E08C::func_08C6E08C, gt::ReturnKind::DoubleWord);
