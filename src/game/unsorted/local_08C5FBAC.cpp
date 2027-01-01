// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// State of one extraction. `begin` / `end` are iterators {stream buffer, cached character} in the frame at `scratch`.
struct TimeExtractor {
    u32 io;       // stream state with the locale at +0x6C
    u32 err;      // error bits (4: fail)
    u32 facet;    // the time facet
    u32 ctype;    // the character classification facet
    u32 begin;
    u32 end;
    u32 scratch;  // the frame; keeps the facet object doing the extraction at +0x1F8 and the time being filled at +0x1FC
};

inline u32 self_of(Game &game, const TimeExtractor &state) { return word(game, state.scratch + 0x1F8u); }
inline u32 time_of(Game &game, const TimeExtractor &state) { return word(game, state.scratch + 0x1FCu); }

constexpr u32 end_of_input = 0xFFFFFFFFu;

inline s32 low_signed_byte(u32 value) { return static_cast<s8>(value & 0xFFu); }

// The character under an iterator: the cached one, else a probe of the stream buffer. End of input clears the buffer pointer.
u32 peek_character(Game &game, u32 iterator) {
    const u32 buffer = word(game, iterator);
    if (buffer == 0u) return end_of_input;
    u32 character = word(game, iterator + 4u);
    if (character != end_of_input) return character;
    const u32 current = word(game, buffer + 8u);
    if (current < word(game, buffer + 0xCu)) {
        character = u8_at(game, current);
    } else {
        character = call_virtual(game, buffer, 0x24u, {buffer}).v0;
    }
    if (character == end_of_input) {
        put(game, iterator, 0u);
    } else {
        put(game, iterator + 4u, character);
    }
    return character;
}

s32 peek_signed(Game &game, const TimeExtractor &state) { return low_signed_byte(peek_character(game, state.begin)); }

void advance_begin(Game &game, const TimeExtractor &state) {
    const u32 buffer = word(game, state.begin);
    if (buffer == 0u) return;
    const u32 current = word(game, buffer + 8u);
    if (current < word(game, buffer + 0xCu)) {
        put(game, buffer + 8u, current + 1u);
    } else {
        call_virtual(game, buffer, 0x28u, {buffer});
    }
    put(game, state.begin + 4u, end_of_input);
}

void set_begin(Game &game, const TimeExtractor &state, u64 iterator) {
    const u32 buffer = static_cast<u32>(iterator);
    const u32 cached = static_cast<u32>(iterator >> 32);
    put(game, state.begin + 4u, cached);
    put(game, state.scratch + 0x1E0u, buffer);
    put(game, state.scratch + 0x1E4u, cached);
    put(game, state.begin, buffer);
}

// ctype::narrow with its 256-entry cache at +0x11D.
s32 narrow_character(Game &game, const TimeExtractor &state, s32 character) {
    const u32 entry = state.ctype + (static_cast<u32>(character) & 0xFFu) + 0x11Du;
    const s32 cached = s8_at(game, entry);
    if (cached != 0) return cached;
    const u32 narrowed = call_virtual(game, state.ctype, 0x20u, {state.ctype, static_cast<u32>(character), 0u}).v0;
    if (narrowed != 0u) put8(game, entry, narrowed);
    return low_signed_byte(narrowed);
}

// First use of the widen cache: the identity table through the facet, then a check whether widening is the identity.
void fill_widen_cache(Game &game, const TimeExtractor &state) {
    const u32 table = state.scratch + 0xD4u;
    for (u32 index = 0u; index < 0x100u; ++index) put8(game, table + index, index);
    call_virtual(game, state.ctype, 0x1Cu, {state.ctype, table, state.scratch + 0x1D4u, state.ctype + 0x1Du});
    put8(game, state.ctype + 0x1Cu, 1u);
    if (gt_libc_memcmp(game, table, state.ctype + 0x1Du, 0x100u) != 0u) put8(game, state.ctype + 0x1Cu, 2u);
}

u32 widen_character(Game &game, const TimeExtractor &state, u32 character) {
    if (s8_at(game, state.ctype + 0x1Cu) != 0) return u8_at(game, state.ctype + 0x1Du + character);
    fill_widen_cache(game, state);
    return call_virtual(game, state.ctype, 0x18u, {state.ctype, character}).v0;
}

// Widens a constant string into the frame buffer at +0x30.
u32 widen_text(Game &game, const TimeExtractor &state, u32 first, u32 count) {
    const u32 to = state.scratch + 0x30u;
    const s32 cache_state = s8_at(game, state.ctype + 0x1Cu);
    if (cache_state == 1) {
        gt_libc_memcpy(game, to, first, count);
    } else {
        if (cache_state == 0) fill_widen_cache(game, state);
        call_virtual(game, state.ctype, 0x1Cu, {state.ctype, first, first + count, to});
    }
    return to;
}

void set_fail(Game &game, const TimeExtractor &state) { put(game, state.err, word(game, state.err) | 4u); }

void read_number(Game &game, const TimeExtractor &state, u32 field, u32 minimum, u32 maximum, u32 digits) {
    put(game, state.scratch, state.err);
    set_begin(game, state, parse_bounded_decimal_field(game, self_of(game, state), state.begin, state.end, field, minimum, static_cast<s32>(maximum), digits, state.io));
}

// Matches one of `count` names, copied from the time facet's cache into the frame.
void read_name(Game &game, const TimeExtractor &state, u32 field, u32 source, u32 offset, u32 count) {
    const u32 cache = word(game, state.facet + 8u);
    for (u32 index = 0u; index < count; ++index) {
        put(game, state.scratch + offset + 4u * index, word(game, cache + source + 4u * index));
    }
    set_begin(game, state,
              match_input_name(game, self_of(game, state), state.begin, state.end, field, state.scratch + offset, count, state.io, state.err));
}

void read_format(Game &game, const TimeExtractor &state, u32 format) {
    set_begin(game, state, parse_time_by_format(game, self_of(game, state), state.begin, state.end, state.io, state.err, time_of(game, state), format));
}

u32 facet_format(Game &game, const TimeExtractor &state, u32 offset) { return word(game, word(game, state.facet + 8u) + offset); }

// The %Z case: skips a zone name, then an optional +hhmm / -hhmm style offset.
void read_zone(Game &game, const TimeExtractor &state) {
    const s32 first = peek_signed(game, state);
    if ((s8_at(game, word(game, state.ctype + 0x18u) + (static_cast<u32>(first) & 0xFFu)) & 1) == 0) {
        set_fail(game, state);
        return;
    }
    const u32 field = state.scratch + 0x14u;
    set_begin(game, state, match_input_name(game, self_of(game, state), state.begin, state.end, field, data_08CE0E1C, 0xEu, state.io, state.err));
    const u32 current = peek_character(game, state.begin);
    const u32 last = peek_character(game, state.end);
    if ((current == end_of_input) == (last == end_of_input)) return;
    if (word(game, state.err) != 0u) return;
    if (word(game, field) != 0u) return;
    const s32 sign = peek_signed(game, state);
    put(game, state.scratch + 0x1F4u, static_cast<u32>(sign));
    if (sign != low_signed_byte(widen_character(game, state, 0x2Du))) {
        const s32 other = peek_signed(game, state);
        put(game, state.scratch + 0x1F0u, static_cast<u32>(other));
        if (other != low_signed_byte(widen_character(game, state, 0x2Bu))) return;
    }
    read_number(game, state, field, 0u, 0x17u, 2u);
    read_number(game, state, field, 0u, 0x3Bu, 2u);
}

void convert_field(Game &game, const TimeExtractor &state, s32 conversion) {
    if (static_cast<u32>(conversion) - 0x41u >= 0x39u) {
        set_fail(game, state);
        return;
    }
    const u32 tm = time_of(game, state);
    const u32 value = state.scratch + 0x10u;
    switch (conversion) {
    case 'A': read_name(game, state, tm + 0x18u, 0x2Cu, 0x58u, 7u); return;
    case 'a': read_name(game, state, tm + 0x18u, 0x48u, 0x3Cu, 7u); return;
    case 'B': read_name(game, state, tm + 0x10u, 0x64u, 0xA4u, 12u); return;
    case 'b':
    case 'h': read_name(game, state, tm + 0x10u, 0x94u, 0x74u, 12u); return;
    case 'C':
    case 'y': read_number(game, state, tm + 0x14u, 0u, 0x63u, 2u); return;
    case 'c': read_format(game, state, facet_format(game, state, 0x18u)); return;
    case 'x': read_format(game, state, facet_format(game, state, 0x08u)); return;
    case 'X': read_format(game, state, facet_format(game, state, 0x10u)); return;
    case 'D': read_format(game, state, widen_text(game, state, text_08CB57F0, 9u)); return;
    case 'R': read_format(game, state, widen_text(game, state, text_08CB57FC, 6u)); return;
    case 'T': read_format(game, state, widen_text(game, state, text_08CB5804, 9u)); return;
    case 'H': read_number(game, state, tm + 8u, 0u, 0x17u, 2u); return;
    case 'I': read_number(game, state, tm + 8u, 1u, 0xCu, 2u); return;
    case 'M': read_number(game, state, tm + 4u, 0u, 0x3Bu, 2u); return;
    case 'S': read_number(game, state, tm, 0u, 0x3Du, 2u); return;
    case 'd': read_number(game, state, tm + 0xCu, 1u, 0x1Fu, 2u); return;
    case 'm':
        read_number(game, state, value, 1u, 0xCu, 2u);
        if (word(game, state.err) == 0u) put(game, tm + 0x10u, word(game, value) - 1u);
        return;
    case 'Y':
        read_number(game, state, value, 0u, 0x270Fu, 4u);
        if (word(game, state.err) == 0u) put(game, tm + 0x14u, word(game, value) - 0x76Cu);
        return;
    case 'e': {
        const s32 next = peek_signed(game, state);
        if ((s8_at(game, word(game, state.ctype + 0x18u) + (static_cast<u32>(next) & 0xFFu)) & 8) != 0) {
            advance_begin(game, state);
            read_number(game, state, tm + 0xCu, 1u, 9u, 1u);
        } else {
            read_number(game, state, tm + 0xCu, 0xAu, 0x1Fu, 2u);
        }
        return;
    }
    case 't':
    case 'n': {
        const s32 next = peek_signed(game, state);
        if (narrow_character(game, state, next) == (conversion == 't' ? 9 : 0xA)) {
            advance_begin(game, state);
        } else {
            set_fail(game, state);
        }
        return;
    }
    case 'Z': read_zone(game, state); return;
    default: set_fail(game, state); return;
    }
}

} // namespace

// Reads a time from the characters between two stream iterators according to a strftime-like format (time_get with a format).
// first / last point at the iterators, io holds the locale, err the error bits, tm the result. Returns the final first iterator.
GT_FUNCTION(0x08C5FBACu, parse_time_by_format, DoubleWord, (Game &game, u32 self, Ptr<Object_08C5FBAC_1> first, Ptr<Object_08C5FBAC_2> last, Ptr<Object_08C5FBAC_3> io, Ptr<u32> err, u32 tm, u32 format)) {
    GT_FRAME(0x240u);
    TimeExtractor state{io, err, 0u, 0u, frame.at(0x28u), frame.at(0x20u), frame.at(0u)};
    const u32 first_buffer = first->buffer;
    const u32 first_cached = first->cached;
    const u32 last_buffer = last->last_buffer;
    const u32 last_cached = last->last_cached;
    put(game, frame.at(0x1F8u), self);
    put(game, state.begin, first_buffer);
    put(game, state.begin + 4u, first_cached);
    put(game, frame.at(0x1FCu), tm);
    put(game, frame.at(0x200u), format);
    put(game, state.end + 4u, last_cached);
    put(game, state.end, last_buffer);
    const u32 id = LocaleId_index_of(game, &g_time_format_facet);
    const Ptr<Object_08C5FBAC_locale> locale = pointer_cast<Object_08C5FBAC_locale>(io->locale.descriptor);
    if (id < locale->count) state.facet = locale->entries[id];
    if (state.facet == 0u) {
        throw_bad_cast(game);  // bad_cast: does not return
        return pair(word(game, state.begin), word(game, state.begin + 4u));
    }
    state.ctype = get_entry_for_locale_id(game, address_of(io->locale));
    const u32 length = gt_libc_strlen(game, word(game, frame.at(0x200u)));
    put(game, frame.at(0x204u), length);
    u32 position = 0u;
    while (true) {
        const u32 current = peek_character(game, state.begin);
        const u32 end_character = peek_character(game, state.end);
        if ((current == end_of_input) == (end_character == end_of_input)) break;
        if (!(position < word(game, frame.at(0x204u)))) break;
        if (*err != 0u) break;
        const s32 literal = s8_at(game, word(game, frame.at(0x200u)) + position);
        if (narrow_character(game, state, literal) != 0x25) {
            if (literal == peek_signed(game, state)) {
                advance_begin(game, state);
            } else {
                set_fail(game, state);
            }
            ++position;
            continue;
        }
        const u32 next = position + 1u;
        s32 conversion = narrow_character(game, state, s8_at(game, word(game, frame.at(0x200u)) + next));
        put(game, frame.at(0x10u), 0u);
        if (conversion == 0x45 || conversion == 0x4F) {
            position += 2u;
            conversion = narrow_character(game, state, s8_at(game, word(game, frame.at(0x200u)) + position));
        } else {
            position = next;
        }
        convert_field(game, state, conversion);
        ++position;
    }
    return pair(word(game, state.begin), word(game, state.begin + 4u));
}

} // namespace gt::game
