// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The guest's istreambuf_iterator<char>: the streambuf and the cached character (0xFFFFFFFF: none read yet, or end of stream).
struct StreamIterator {
    u32 stream;
    u32 character;
};

// The cached character, else the next byte of the buffer or what sgetc (slot 0x24) answers; end of stream drops the streambuf.
u32 iterator_get(Game &game, StreamIterator &iterator) {
    if (iterator.stream == 0u) return 0xFFFFFFFFu;
    if (iterator.character != 0xFFFFFFFFu) return iterator.character;
    const u32 current = word(game, iterator.stream + 0x08u);
    const u32 stop = word(game, iterator.stream + 0x0Cu);
    u32 read;
    if (current < stop) {
        read = u8_at(game, current);
    } else {
        read = call_virtual(game, iterator.stream, 0x24u, {iterator.stream}).v0;
    }
    if (read == 0xFFFFFFFFu) {
        iterator.stream = 0u;
        return read;
    }
    iterator.character = read;
    return read;
}

// sbumpc: moves in the buffer, or asks slot 0x28; the cached character is forgotten.
void iterator_advance(Game &game, StreamIterator &iterator) {
    if (iterator.stream == 0u) return;
    const u32 current = word(game, iterator.stream + 0x08u);
    const u32 stop = word(game, iterator.stream + 0x0Cu);
    if (current < stop) {
        put(game, iterator.stream + 0x08u, current + 1u);
    } else {
        call_virtual(game, iterator.stream, 0x28u, {iterator.stream});
    }
    iterator.character = 0xFFFFFFFFu;
}

// Both sides are asked whether they are at the end, the left one first.
bool iterator_equal(Game &game, StreamIterator &left, StreamIterator &right) {
    const bool left_at_end = iterator_get(game, left) == 0xFFFFFFFFu;
    const bool right_at_end = iterator_get(game, right) == 0xFFFFFFFFu;
    return left_at_end == right_at_end;
}

// push_back on the string (length at -0xC, capacity at -8, references at -4), regrown when too small or shared.
void string_append(Game &game, u32 string, u32 character) {
    u32 data = word(game, string);
    const u32 size = word(game, data - 0x0Cu);
    const u32 capacity = word(game, data - 0x08u);
    const bool shared = s32_at(game, data - 0x04u) > 0;
    if (capacity < size + 1u || shared) {
        reserve_string_capacity_2(game, string, size + 1u);
        data = word(game, string);
    }
    const u32 length = word(game, data - 0x0Cu);
    put8(game, data + length, character);
    put(game, data - 0x04u, 0u);
    put(game, data - 0x0Cu, size + 1u);
    put8(game, data + size + 1u, g_text_terminator);
}

// The locale's numpunct cache for this stream, built and installed on first use.
u32 numpunct_cache(Game &game, u32 io) {
    const u32 locale = io + 0x6Cu;
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const u32 slot = word(game, word(game, locale) + 0x0Cu) + 4u * index;
    if (word(game, slot) != 0u) return word(game, slot);
    const u32 cache = static_cast<u32>(operator_new(game, 0x68u));
    put(game, cache, methods_08CDBAD8);
    put(game, cache + 4u, 0u);
    put(game, cache + 0x08u, 0u);
    put(game, cache + 0x0Cu, 0u);
    put8(game, cache + 0x10u, 0u);
    put(game, cache + 0x14u, 0u);
    put(game, cache + 0x18u, 0u);
    put(game, cache + 0x1Cu, 0u);
    put(game, cache + 0x20u, 0u);
    put8(game, cache + 0x24u, 0u);
    put8(game, cache + 0x25u, 0u);
    put8(game, cache + 0x64u, 0u);
    {
        const OnException unfinished([&] { delete_unfinished(game, cache); });
        func_08C661C4(game, cache, locale);
    }
    install_slot_entry(game, word(game, locale), cache, index);
    return word(game, slot);
}

// Parses an unsigned number from [first, last) by the stream's base and locale; sets fail / eof bits in *error.
u64 extract_unsigned_number(Game &game, u32 first, u32 last, u32 io, u32 error, u32 value) {
    StreamIterator begin{word(game, first), word(game, first + 4u)};
    StreamIterator end{word(game, last), word(game, last + 4u)};

    GT_FRAME(0x80u);
    const u32 grouping = frame.at(4u);
    const u32 base_slot = frame.at(0x2Cu);

    const u32 cache = numpunct_cache(game, io);
    const u32 atoms = cache + 0x4Au;
    const u32 numbers = atoms + 4u;
    const u32 basefield = word(game, io + 0x0Cu) & 0x4Au;
    s32 base = basefield == 0x40u ? 8 : (basefield == 0x08u ? 16 : 10);
    put(game, base_slot, static_cast<u32>(base));
    const bool use_grouping = u8_at(game, cache + 0x10u) != 0u;
    const s32 decimal_point = s8_at(game, cache + 0x24u);
    const s32 thousands_sep = s8_at(game, cache + 0x25u);

    bool at_end = iterator_equal(game, begin, end);
    s32 character = 0;
    if (!at_end) {
        character = static_cast<s8>(iterator_get(game, begin));
        const bool plus = character == s8_at(game, atoms + 1u);
        if (plus && !(use_grouping && character == thousands_sep) && !(character == decimal_point)) {
            iterator_advance(game, begin);
            if (!iterator_equal(game, begin, end)) character = static_cast<s8>(iterator_get(game, begin));
            else at_end = true;
        }
    }

    // Leading zeros and the base prefix.
    bool found_zero = false;
    while (!at_end) {
        if ((use_grouping && character == thousands_sep) || character == decimal_point) break;
        if (character == s8_at(game, atoms + 4u) && (!found_zero || base == 10)) {
            found_zero = true;
        } else if (found_zero) {
            if (character == s8_at(game, atoms + 2u) || character == s8_at(game, atoms + 3u)) {
                if (basefield == 0u) {
                    base = 16;
                    put(game, base_slot, static_cast<u32>(base));
                }
                if (base == 16) found_zero = false;
                else break;
            } else {
                if (basefield == 0u) {
                    base = 8;
                    put(game, base_slot, static_cast<u32>(base));
                }
                break;
            }
        } else {
            break;
        }
        iterator_advance(game, begin);
        if (!iterator_equal(game, begin, end)) {
            character = static_cast<s8>(iterator_get(game, begin));
            if (!found_zero) break;
        } else {
            at_end = true;
        }
    }

    const u32 loaded_base = word(game, base_slot);
    const u32 digit_count = loaded_base == 16u ? 22u : loaded_base;
    put(game, grouping, table_shared_empty_string);
    if (use_grouping) reserve_string_capacity_2(game, grouping, 32u);
    s32 separator_count = 0;
    bool overflow = false;
    const u32 scaled_max = 0xFFFFFFFFu / word(game, base_slot);
    u32 result = 0u;

    while (!at_end) {
        if (use_grouping && character == thousands_sep) {
            if (separator_count != 0) {
                string_append(game, grouping, static_cast<u32>(separator_count));
                separator_count = 0;
            } else {
                put(game, error, word(game, error) | 0x04u);
                break;
            }
        } else if (character == decimal_point) {
            break;
        } else {
            const u32 found = find_byte_in_memory(game, numbers, static_cast<u32>(character), digit_count);
            if (found == 0u) break;
            s32 digit = static_cast<s32>(found - numbers);
            if (digit > 15) digit -= 6;
            if (result > scaled_max) {
                overflow = true;
            } else {
                result *= word(game, base_slot);
                overflow = overflow || result > 0xFFFFFFFFu - static_cast<u32>(digit);
                result += static_cast<u32>(digit);
                ++separator_count;
            }
        }
        iterator_advance(game, begin);
        if (!iterator_equal(game, begin, end)) character = static_cast<s8>(iterator_get(game, begin));
        else at_end = true;
    }

    if (word(game, word(game, grouping) - 0x0Cu) != 0u) {
        string_append(game, grouping, static_cast<u32>(separator_count));
        const u32 verified = verify_digit_grouping(game, word(game, cache + 0x08u), word(game, cache + 0x0Cu), grouping);
        if (verified == 0u) put(game, error, word(game, error) | 0x04u);
    }

    const u32 state = word(game, error);
    if ((state & 0x04u) != 0u || overflow ||
        !(separator_count != 0 || found_zero || word(game, word(game, grouping) - 0x0Cu) != 0u)) {
        put(game, error, word(game, error) | 0x04u);
    } else {
        put(game, value, result);
    }
    if (at_end) put(game, error, word(game, error) | 0x02u);

    // The grouping string is released; the shared empty one is left alone.
    const u32 data = word(game, grouping);
    if (data - 0x0Cu != &g_empty_string_rep) {
        const s32 left = static_cast<s32>(exchange_and_add(game, data - 0x04u, 0xFFFFFFFFu));
        if (left <= 0) func_08C74884(game, data - 0x0Cu);
    }

    return pair(begin.stream, begin.character);
}

} // namespace

// Parses an unsigned number from the iterator range [first, last) into *value; returns the iterator where it stopped.
GT_FUNCTION(0x08C6B8FCu, parse_unsigned_number, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, u32 first, u32 last, Ptr<Object_08C6B8FC_3> io, u32 error, u32 value)) {
    return extract_unsigned_number(game, first, last, io, error, value);
}

// The same as 08C6B8FC: a second instance of the number extraction.
GT_FUNCTION(0x08C6C56Cu, parse_unsigned_number_2, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, u32 first, u32 last, Ptr<Object_08C6B8FC_3> io, u32 error, u32 value)) {
    return extract_unsigned_number(game, first, last, io, error, value);
}

} // namespace gt::game
