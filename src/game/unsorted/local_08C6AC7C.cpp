// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// std::istreambuf_iterator<char>: the streambuf and the cached character, 0xFFFFFFFF while none is cached.
struct StreamIterator {
    u32 stream;
    u32 character;
};

// *iterator: the cached character, else sgetc() (the buffer, or slot 0x24 of the streambuf); end of stream drops the streambuf.
u32 iterator_get(Game &game, StreamIterator &iterator) {
    if (iterator.stream == 0u) return 0xFFFFFFFFu;
    if (iterator.character != 0xFFFFFFFFu) return iterator.character;
    const u32 current = word(game, iterator.stream + 0x08u);
    const u32 stop = word(game, iterator.stream + 0x0Cu);
    u32 read;
    if (current < stop) read = u8_at(game, current);
    else read = call_virtual(game, iterator.stream, 0x24u, {iterator.stream}).v0;
    if (read == 0xFFFFFFFFu) {
        iterator.stream = 0u;
        return read;
    }
    iterator.character = read;
    return read;
}

// ++iterator: sbumpc() (moves the buffer position, or slot 0x28) and forgets the cached character.
void iterator_advance(Game &game, StreamIterator &iterator) {
    if (iterator.stream == 0u) return;
    const u32 current = word(game, iterator.stream + 0x08u);
    const u32 stop = word(game, iterator.stream + 0x0Cu);
    if (current < stop) put(game, iterator.stream + 0x08u, current + 1u);
    else call_virtual(game, iterator.stream, 0x28u, {iterator.stream});
    iterator.character = 0xFFFFFFFFu;
}

// left == right: both at end of stream or neither; asks the left one first.
bool iterator_equal(Game &game, StreamIterator &left, StreamIterator &right) {
    const bool left_at_end = iterator_get(game, left) == 0xFFFFFFFFu;
    const bool right_at_end = iterator_get(game, right) == 0xFFFFFFFFu;
    return left_at_end == right_at_end;
}

// The character as it is compared: the byte sign-extended.
s32 character_of(u32 read) { return static_cast<s8>(static_cast<u8>(read)); }

// The locale's numpunct cache, built and installed on first use.
u32 numpunct_cache(Game &game, u32 io) {
    const u32 locale = io + 0x6Cu;
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const u32 slot = word(game, word(game, locale) + 0x0Cu) + 4u * index;
    if (word(game, slot) != 0u) return word(game, slot);
    const u32 cache = static_cast<u32>(operator_new(game, 0x68u));
    put(game, cache, methods_08CDBAD8);
    put(game, cache + 4u, 0u);
    put(game, cache + 8u, 0u);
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

// push_back on the copy-on-write string (length at -0xC, capacity at -8, references at -4), growing a small or shared buffer.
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

} // namespace

// std::num_get::_M_extract_int<unsigned short>: reads a number from [first, last) with the stream's base and locale grouping,
// stores the halfword at value, ORs failbit/eofbit into *error and returns the advanced first iterator {streambuf, character}.
GT_FUNCTION(0x08C6AC7Cu, extract_unsigned_short, DoubleWord, (Game &game, Ptr<Object_08C59B3C>, Ptr<Object_08C6AC7C_1> first, Ptr<Object_08C6AC7C_2> last, Ptr<Object_08C6AC7C_3> io, Ptr<Object_08C6AC7C_4> error, Ptr<u16> value)) {
    StreamIterator begin{first->begin_buffer, first->f4};
    StreamIterator end{last->end_buffer, last->end_char};

    GT_FRAME(0x80u);
    const u32 grouping = frame.at(4u);  // the string of the group sizes found
    const u32 base_slot = frame.at(0x30u);

    const Ptr<Object_08C6AC7C_cache> cache = numpunct_cache(game, io);
    const Ptr<Object_08C6AC7C_atoms> atoms = address_of(cache->atoms);  // "-+xX0123456789abcdefABCDEF"
    const Ptr<u8> digits = address_of(atoms->digits);
    const u32 basefield = io->base_field & 0x4Au;
    s32 base = basefield == 0x40u ? 8 : (basefield == 0x08u ? 16 : 10);
    put(game, base_slot, static_cast<u32>(base));
    const bool use_grouping = cache->use_grouping != 0u;
    const s32 decimal_point = cache->decimal_point;
    const s32 thousands_sep = cache->thousands_separator;

    bool at_end = iterator_equal(game, begin, end);
    s32 character = 0;
    if (!at_end) {
        // A leading '+' is skipped unless it is also the separator or the point.
        character = character_of(iterator_get(game, begin));
        const bool plus = character == atoms->plus_sign;
        if (plus && !(use_grouping && character == thousands_sep) && !(character == decimal_point)) {
            iterator_advance(game, begin);
            if (!iterator_equal(game, begin, end)) character = character_of(iterator_get(game, begin));
            else at_end = true;
        }
    }

    // Leading zeros and "0x" decide the base of a stream that names none.
    bool found_zero = false;
    while (!at_end) {
        if ((use_grouping && character == thousands_sep) || character == decimal_point) break;
        if (character == s8(atoms->digits) && (!found_zero || base == 10)) {
            found_zero = true;
        } else if (found_zero) {
            if (character == atoms->f2 || character == atoms->f3) {
                if (basefield == 0u) {
                    base = 16;
                    put(game, base_slot, static_cast<u32>(base));
                }
                if (base != 16) break;
                found_zero = false;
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
            character = character_of(iterator_get(game, begin));
            if (!found_zero) break;
        } else {
            at_end = true;
        }
    }

    const u32 loaded_base = word(game, base_slot);
    const u32 digit_count = loaded_base == 16u ? 22u : loaded_base;
    put(game, grouping, table_shared_empty_string);  // the empty string
    const OnException leave([&] { leave_characters(game, grouping); });
    if (use_grouping) reserve_string_capacity_2(game, grouping, 32u);
    s32 separator_count = 0;  // digits since the last separator
    bool overflow = false;
    const s32 base_value = s32_at(game, base_slot);
    const u32 scaled_max = static_cast<u32>(0xFFFF / base_value) & 0xFFFFu;
    u32 result = 0u;

    while (!at_end) {
        if (use_grouping && character == thousands_sep) {
            if (separator_count == 0) {
                error->error_flags |= 0x04u;
                break;
            }
            string_append(game, grouping, static_cast<u32>(separator_count));
            separator_count = 0;
        } else if (character == decimal_point) {
            break;
        } else {
            const u32 found = find_byte_in_memory(game, digits, static_cast<u32>(character), digit_count);
            if (found == 0u) break;
            s32 digit = static_cast<s32>(found - digits);
            if (digit > 15) digit -= 6;  // 'A'-'F' follow 'a'-'f'
            if (result > scaled_max) {
                overflow = true;
            } else {
                const u32 product = (word(game, base_slot) * result) & 0xFFFFu;
                overflow = overflow || (0xFFFFu - static_cast<u32>(digit)) < product;
                result = (static_cast<u32>(digit) + product) & 0xFFFFu;
                ++separator_count;
            }
        }
        iterator_advance(game, begin);
        if (!iterator_equal(game, begin, end)) character = character_of(iterator_get(game, begin));
        else at_end = true;
    }

    // The grouping found has to match the locale's.
    if (word(game, word(game, grouping) - 0x0Cu) != 0u) {
        string_append(game, grouping, static_cast<u32>(separator_count));
        const u32 verified = verify_digit_grouping(game, cache->groups, cache->groups_size, grouping);
        if (verified == 0u) error->error_flags |= 0x04u;
    }

    const u32 state = error->error_flags;
    if ((state & 0x04u) != 0u || overflow || !(separator_count != 0 || found_zero || word(game, word(game, grouping) - 0x0Cu) != 0u)) {
        error->error_flags |= 0x04u;
    } else {
        *value = result;
    }
    if (at_end) error->error_flags |= 0x02u;

    // The string's destructor.
    const u32 data = word(game, grouping);
    if (data - 0x0Cu != &g_empty_string_rep) {
        const s32 left = static_cast<s32>(exchange_and_add(game, data - 0x04u, 0xFFFFFFFFu));
        if (left <= 0) func_08C74884(game, data - 0x0Cu);
    }

    return pair(begin.stream, begin.character);
}

} // namespace gt::game
