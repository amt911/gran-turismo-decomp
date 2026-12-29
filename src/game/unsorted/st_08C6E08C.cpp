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

// num_get reader of an unsigned 64-bit integer: a1 and a2 are the {reader, character} cursors (begin, end), a3 the ios_base,
// t0 the iostate word, t1 the parsed value. Returns the first cursor where it stopped (v0 reader, v1 character).
GT_FUNCTION(0x08C6E08Cu, func_08C6E08C, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, Ptr<Object_08C6E08C_1> a1, Ptr<Object_08C6E08C_2> a2, Ptr<Object_08C6E08C_3> host, u32 a4, u32 a5)) {
    GT_FRAME(0x90u);
    const Saved callers(game.rt, game.ctx, frame,
                        {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {19u, 0x6Cu}, {20u, 0x70u}, {21u, 0x74u}, {22u, 0x78u},
                         {23u, 0x7Cu}, {30u, 0x80u}, {31u, 0x84u}});
    u32 end_character = a2->f4;
    const u32 end_reader = a2->f0;
    const u32 begin_reader = a1->f0;
    u32 character = a1->f4;

    // The locals the original keeps in its frame.
    const u32 text = frame.at(4u);  // a std::string: the digit group lengths
    const u32 reader_slot = frame.at(0x14u);
    GT_LOCAL(u32, end_slot, 0x10u);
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
    put(game, flags_slot, a4);
    put(game, value_slot, a5);

    // The numpunct cache of the stream's locale, built on first use.
    const u32 index = func_08B5C2B0(game, &g_08D77484);
    const Ptr<Object_08C6E08C_cache_entry> cache_entry = host->f6C->fC + index * 4u;
    Ptr<Object_08C6E08C_cache> cache = cache_entry->f0;
    put(game, frame.at(0x54u), 0u);
    put(game, frame.at(0x50u), 0u);
    const u32 locale = host + 0x6Cu;
    put(game, frame.at(0x3Cu), locale);
    if (cache == 0u) {
        const Ptr<Object_08C595BC> created = func_08B62344(game, 0x68u);
        created->f0 = methods_08CDBAD8;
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
        created->f64 = 0u;
        func_08C661C4(game, created, word(game, frame.at(0x3Cu)));
        func_08B5C2F8(game, word(game, word(game, frame.at(0x3Cu))), pointer_cast<Object_08B5C2F8_1>(created), index);
        cache = cache_entry->f0;
    }
    const u32 flags_field = host->fC;
    put(game, atoms_slot, cache + 0x4Au);
    const u32 basefield = flags_field & 0x4Au;
    u32 base = basefield == 0x40u ? 8u : basefield == 8u ? 16u : 10u;

    put(game, reader_slot, begin_reader);
    const u32 first = peek_zr917(game.rt, game.ctx, reader_slot, character);
    end_slot = end_reader;
    const u32 last = peek_zr917(game.rt, game.ctx, address_of(end_slot), end_character);

    bool finished = true;
    s32 current = 0;
    if ((first == 0xFFFFFFFFu) == (last == 0xFFFFFFFFu)) {
        put(game, leading_zero, 0u);
    } else {
        current = static_cast<s8>(peek_zr917(game.rt, game.ctx, reader_slot, character));
        bool parse_prefix = true;
        // A '+' is skipped unless it doubles as the separator or the decimal point.
        if (current == s8_at(game, word(game, atoms_slot) + 1u) &&
            !(cache->f10 != 0u && cache->f25 == current) && cache->f24 != current) {
            const u32 staged = advance_zr917(game.rt, game.ctx, reader_slot, character);
            const u32 other = peek_zr917(game.rt, game.ctx, address_of(end_slot), end_character);
            if ((staged == 0xFFFFFFFFu) == (other == 0xFFFFFFFFu)) {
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
                if ((cache->f10 != 0u && current == cache->f25) ||
                    current == cache->f24) {
                    finished = false;
                    break;
                }
                const bool zero = current == s8_at(game, word(game, atoms_slot) + 4u);
                if (zero && (word(game, leading_zero) == 0u || base == 10u)) {
                    put(game, leading_zero, 1u);
                } else if (word(game, leading_zero) == 0u) {
                    finished = false;
                    break;
                } else if (current == s8_at(game, word(game, atoms_slot) + 2u) || current == s8_at(game, word(game, atoms_slot) + 3u)) {
                    if (basefield != 0u && base != 16u) {
                        put(game, leading_zero, 1u);
                        finished = false;
                        break;
                    }
                    base = 16u;
                    put(game, leading_zero, 0u);
                } else {
                    put(game, leading_zero, 1u);
                    finished = false;
                    if (basefield == 0u) base = 8u;
                    break;
                }
                const u32 staged = advance_zr917(game.rt, game.ctx, reader_slot, character);
                const u32 other = peek_zr917(game.rt, game.ctx, address_of(end_slot), end_character);
                if ((staged == 0xFFFFFFFFu) == (other == 0xFFFFFFFFu)) break;
                current = static_cast<s8>(peek_zr917(game.rt, game.ctx, reader_slot, character));
                if (word(game, leading_zero) == 0u) {
                    finished = false;
                    break;
                }
                put(game, leading_zero, 1u);
            }
        }
    }

    put(game, count_slot, base == 16u ? 0x16u : base);
    const bool reserve = cache->f10 != 0u;
    put(game, text, table_08D774A4);  // the shared empty string
    if (reserve) func_08C75840(game, text, 0x20u);
    const u64 budget = func_08B702B4(game, 0xFFFFFFFFu, 0xFFFFFFFFu, base, 0u);
    put(game, digits_slot, word(game, atoms_slot) + 4u);

    if (finished) {
        put(game, length, 0u);
        put(game, overflow, 0u);
        put(game, measure_low, 0u);
        put(game, measure_high, 0u);
    } else {
        put8(game, frame.at(0x48u), g_08CDBE28);
        put(game, overflow, 0u);
        put(game, measure_low, 0u);
        put(game, measure_high, 0u);
        put(game, length, 0u);
        while (true) {
            if (cache->f10 != 0u && current == cache->f25) {
                // A thousands separator records how long the group before it was.
                const u32 group = word(game, length);
                if (group == 0u) {
                    put(game, word(game, flags_slot), word(game, word(game, flags_slot)) | 4u);
                    finished = false;
                    break;
                }
                const u32 size = word(game, word(game, text) - 0xCu) + 1u;
                make_room_zr917(game.rt, game.ctx, text, size);
                put(game, length, 0u);
                append_zr917(game, text, group, size, frame.at(0x48u));
            } else {
                if (current == cache->f24) {
                    finished = false;
                    break;
                }
                const u32 found =
                    func_08B79998(game, word(game, digits_slot), static_cast<u32>(current), word(game, count_slot));
                if (found == 0u) {
                    finished = false;
                    break;
                }
                s32 digit = signed_of(found - word(game, digits_slot));
                if (digit >= 16) digit -= 6;  // the capital hex digits
                const u64 measure = static_cast<u64>(word(game, measure_high)) << 32 | word(game, measure_low);
                if (budget < measure) {
                    put(game, overflow, 1u);
                } else {
                    const u64 product = measure * base;
                    const u64 wide_digit = static_cast<u64>(static_cast<s64>(digit));
                    const u32 too_big = product > ~wide_digit ? 1u : 0u;
                    const u64 sum = product + wide_digit;
                    put(game, measure_low, static_cast<u32>(sum));
                    put(game, overflow, word(game, overflow) | too_big);
                    put(game, measure_high, static_cast<u32>(sum >> 32));
                    put(game, length, word(game, length) + 1u);
                }
            }
            const u32 staged = advance_zr917(game.rt, game.ctx, reader_slot, character);
            const u32 other = peek_zr917(game.rt, game.ctx, address_of(end_slot), end_character);
            if ((staged == 0xFFFFFFFFu) == (other == 0xFFFFFFFFu)) {
                finished = true;
                break;
            }
            current = static_cast<s8>(peek_zr917(game.rt, game.ctx, reader_slot, character));
        }
    }

    // With separators seen, close the last group and check the grouping against the locale's.
    u32 data = word(game, text);
    if (word(game, data - 0xCu) != 0u) {
        const u32 size = word(game, data - 0xCu) + 1u;
        const u32 group = word(game, length);
        make_room_zr917(game.rt, game.ctx, text, size);
        append_zr917(game, text, group, size, &g_08CDBE28);
        if (func_08B60568(game, cache->f8, cache->fC, text) == 0u) {
            const Ptr<u32> out_flags = word(game, flags_slot);
            *out_flags |= 4u;
        }
        data = word(game, text);
    }

    const Ptr<Object_08C6E08C_out_flags_v2> out_flags = word(game, flags_slot);
    const u32 state = out_flags->f0;
    if ((state & 4u) == 0u && word(game, overflow) == 0u &&
        (word(game, length) != 0u || word(game, leading_zero) != 0u || word(game, data - 0xCu) != 0u)) {
        const u32 low = word(game, measure_low);
        const u32 high = word(game, measure_high);
        const Ptr<Object_08C6E08C_out_value> out_value = word(game, value_slot);
        out_value->f0 = low;
        out_value->f4 = high;
    } else {
        out_flags->f0 = state | 4u;
    }
    if (finished) {
        const Ptr<u32> target = word(game, flags_slot);
        *target |= 2u;
    }

    const u32 stopped_reader = word(game, reader_slot);
    put(game, frame.at(0xCu), character);
    put(game, frame.at(8u), stopped_reader);
    if (data - 0xCu != &g_08D77498) {
        if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0)
            func_08C74884(game, data - 0xCu);
    }
    return pair(word(game, frame.at(8u)), word(game, frame.at(0xCu)));
}

} // namespace gt::game
