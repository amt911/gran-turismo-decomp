// Structured rewrites of functions from 08C637BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C637BC {

using namespace gt::game::structured;

namespace {

// The money reader below walks two stream iterators, each a stream buffer (0 once it has run out) and a cached
// character. A buffer has its vtable at +0, its read cursor at +8 and the end of what is buffered at +0xC.
static constexpr u32 kNoCharacter_r2152 = 0xFFFFFFFFu;  // nothing cached

// True when the input iterator (no buffer left reads as no character) and the end iterator are both out of characters, or neither is.
static bool at_end_r2152(u32 cached, u32 end_buffer, u32 end_cached) {
    return (cached == kNoCharacter_r2152) == (end_buffer == 0u || end_cached == kNoCharacter_r2152);
}

struct MoneyRead_r2152 {
    u32 slots;   // the frame: the parser's running state is mirrored there
    u32 stream;  // the parse context: format flags at +0xC, locale at +0x6C
    u32 facet;   // the punctuation data of the locale
    u32 ctype;   // the character class table is at +0x18
    u32 groups;  // string: how many digits each thousands group had
    u32 groups_copy;  // a copy of the groups string kept by the caller's cleanup
    u32 digits;  // string: the number read
    u32 buffer, next;          // the input iterator
    u32 end_buffer, end_next;  // the end iterator
    u32 sign_length;           // length of the sign whose first character matched
    u32 run;                   // digits since the last separator
    u32 integer_run;           // `run` as it was at the decimal point
    bool negative, seen_point, both_signs, matched;
};

// Caches the buffer's current character; a buffer with none left is dropped.
static void fill_r2152(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &cached) {
    if (buffer == 0u || cached != kNoCharacter_r2152) return;
    const u32 cursor = word(rt, buffer + 8u);
    cached = cursor < word(rt, buffer + 0xCu) ? u8_at(rt, cursor) : call_virtual(rt, ctx, buffer, 0x24u, {buffer});
    if (cached == kNoCharacter_r2152) buffer = 0u;
}

// The current character as a signed char, -1 without a buffer.
static s32 current_r2152(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &cached) {
    if (buffer == 0u) return -1;
    fill_r2152(rt, ctx, buffer, cached);
    return static_cast<s8>(cached);
}

// Looks at the input: returns the character seen, and leaves `ahead` empty when there is no buffer.
static u32 look_r2152(Runtime &rt, AllegrexContext &ctx, u32 &buffer, u32 &ahead) {
    if (buffer != 0u) {
        fill_r2152(rt, ctx, buffer, ahead);
        return ahead;
    }
    const u32 seen = ahead;
    ahead = kNoCharacter_r2152;
    return seen;
}

static void advance_r2152(Runtime &rt, AllegrexContext &ctx, u32 buffer) {
    const u32 cursor = word(rt, buffer + 8u);
    if (cursor < word(rt, buffer + 0xCu)) put(rt, buffer + 8u, cursor + 1u);
    else call_virtual(rt, ctx, buffer, 0x28u, {buffer});
}

static bool is_space_r2152(Runtime &rt, u32 ctype, s32 character) {
    return (u8_at(rt, word(rt, ctype + 0x18u) + (static_cast<u32>(character) & 0xFFu)) & 8u) != 0u;
}

// push_back on a copy-on-write string (length at data-0xC, capacity at data-8, reference count at data-4).
// `when_full` is what v0 holds when the string has to grow for lack of room; v0 ends as the terminator.
static void append_r2152(Runtime &rt, AllegrexContext &ctx, u32 string, u32 character, u32 when_full) {
    u32 data = word(rt, string);
    const u32 grown = word(rt, data - 0xCu) + 1u;
    const bool full = word(rt, data - 8u) < grown;
    if (full || s32_at(rt, data - 4u) > 0) {
        give(ctx, full ? when_full : word(rt, data - 4u));
        call(rt, ctx, 0x08C75840u, {string, grown});
    }
    data = word(rt, string);
    put8(rt, data + word(rt, data - 0xCu), character);
    data = word(rt, string);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, grown);
    const u32 terminator = u8_at(rt, 0x08CDBE28u);
    put8(rt, data + grown, terminator);
    give(ctx, terminator);
}

// Pattern field "space": at least the whitespace character in front, if there is one.
static void need_space_r2152(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2152 &read) {
    u32 ahead = read.next;
    u32 seen = kNoCharacter_r2152;
    if (read.buffer != 0u) {
        fill_r2152(rt, ctx, read.buffer, ahead);
        seen = ahead;
    }
    fill_r2152(rt, ctx, read.end_buffer, read.end_next);
    read.next = ahead;
    read.matched = false;
    if (at_end_r2152(seen, read.end_buffer, read.end_next)) return;
    const s32 character = current_r2152(rt, ctx, read.buffer, ahead);
    read.next = ahead;
    if (!is_space_r2152(rt, read.ctype, character)) return;
    read.matched = true;
    put(rt, read.slots + 0x2Cu, 1u);
    if (read.buffer != 0u) {
        advance_r2152(rt, ctx, read.buffer);
        read.next = kNoCharacter_r2152;
    }
}

static void skip_spaces_r2152(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2152 &read) {
    u32 ahead = read.next;
    for (;;) {
        const u32 seen = look_r2152(rt, ctx, read.buffer, ahead);
        fill_r2152(rt, ctx, read.end_buffer, read.end_next);
        if (at_end_r2152(ahead, read.end_buffer, read.end_next)) {
            read.next = seen;
            return;
        }
        ahead = seen;
        const s32 character = current_r2152(rt, ctx, read.buffer, ahead);
        if (!is_space_r2152(rt, read.ctype, character)) {
            read.next = ahead;
            return;
        }
        if (read.buffer != 0u) {
            advance_r2152(rt, ctx, read.buffer);
            ahead = kNoCharacter_r2152;
        }
    }
}

// Pattern field "symbol": the currency symbol (+0x14, length +0x18), required only with showbase.
static void read_symbol_r2152(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2152 &read) {
    const u32 length = word(rt, read.facet + 0x18u);
    u32 ahead = read.next;
    u32 index = 0u;
    put(rt, read.slots + 0x20u, length);
    for (;;) {
        const u32 seen = look_r2152(rt, ctx, read.buffer, ahead);
        fill_r2152(rt, ctx, read.end_buffer, read.end_next);
        if (at_end_r2152(ahead, read.end_buffer, read.end_next)) {
            read.next = seen;
            break;
        }
        ahead = seen;
        if (index >= length) {
            read.next = ahead;
            break;
        }
        const s32 character = current_r2152(rt, ctx, read.buffer, ahead);
        if (s8_at(rt, word(rt, read.facet + 0x14u) + index) != character) {
            read.next = ahead;
            break;
        }
        if (read.buffer != 0u) {
            advance_r2152(rt, ctx, read.buffer);
            ahead = kNoCharacter_r2152;
        }
        ++index;
    }
    if (index == length) read.matched = true;
    else if (index != 0u) read.matched = false;
    else read.matched = (word(rt, read.stream + 0xCu) & 0x200u) == 0u;
}

// Pattern field "sign": only the first character of the positive (+0x1C, length +0x20) or the negative sign
// (+0x24, length +0x28) is read here.
static void read_sign_r2152(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2152 &read) {
    u32 ahead = read.next;
    u32 end_next = read.end_next;
    if (word(rt, read.facet + 0x20u) != 0u) {
        if (read.buffer != 0u) {
            fill_r2152(rt, ctx, read.buffer, read.next);
            ahead = read.next;
        } else {
            read.next = kNoCharacter_r2152;
        }
        fill_r2152(rt, ctx, read.end_buffer, read.end_next);
        end_next = read.end_next;
        if (!at_end_r2152(read.next, read.end_buffer, read.end_next)) {
            const s32 character = current_r2152(rt, ctx, read.buffer, ahead);
            if (s8_at(rt, word(rt, read.facet + 0x1Cu)) == character) {
                read.sign_length = word(rt, read.facet + 0x20u);
                read.next = ahead;
                read.matched = true;
                put(rt, read.slots + 0x3Cu, read.sign_length);
                put(rt, read.slots + 0x2Cu, 1u);
                if (read.buffer != 0u) {
                    advance_r2152(rt, ctx, read.buffer);
                    read.next = kNoCharacter_r2152;
                }
                return;
            }
        }
    }
    if (word(rt, read.facet + 0x28u) != 0u) {
        const u32 seen = look_r2152(rt, ctx, read.buffer, ahead);
        fill_r2152(rt, ctx, read.end_buffer, end_next);
        const bool more = !at_end_r2152(ahead, read.end_buffer, end_next);
        ahead = seen;
        if (more) {
            const s32 character = current_r2152(rt, ctx, read.buffer, ahead);
            if (s8_at(rt, word(rt, read.facet + 0x24u)) == character) {
                read.sign_length = word(rt, read.facet + 0x28u);
                put(rt, read.slots + 0x3Cu, read.sign_length);
                read.next = ahead;
                if (read.buffer != 0u) {
                    advance_r2152(rt, ctx, read.buffer);
                    read.next = kNoCharacter_r2152;
                }
                read.end_next = end_next;
                read.negative = true;
                read.matched = true;
                return;
            }
        }
    }
    read.next = ahead;
    read.end_next = end_next;
    // No sign character: an empty negative sign next to a non-empty positive one makes the value negative.
    if (word(rt, read.facet + 0x20u) != 0u && word(rt, read.facet + 0x28u) == 0u) {
        read.negative = true;
        read.matched = true;
    } else {
        read.matched = !read.both_signs;
    }
}

// Pattern field "value": digits, the decimal point (+0x11) and, with grouping (+0x10), thousands separators
// (+0x12). Each digit is translated from the facet's "-0123456789" (+0x38) to the plain one.
static void read_value_r2152(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2152 &read) {
    const u32 atoms = read.facet + 0x38u;
    u32 ahead = read.next;
    u32 end_next = read.end_next;
    u32 seen;
    for (;;) {
        seen = look_r2152(rt, ctx, read.buffer, ahead);
        fill_r2152(rt, ctx, read.end_buffer, end_next);
        if (at_end_r2152(ahead, read.end_buffer, end_next)) {
            read.matched = word(rt, word(rt, read.digits) - 0xCu) != 0u;
            break;
        }
        const s32 character = current_r2152(rt, ctx, read.buffer, seen);
        const u32 found = call(rt, ctx, 0x08B79998u, {atoms + 1u, static_cast<u32>(character), 10u});  // memchr
        if (found != 0u) {
            const u32 plain = word(rt, 0x08CE0E18u) + (found - atoms);
            append_r2152(rt, ctx, read.digits, u8_at(rt, plain), plain);
            put(rt, read.slots + 0x30u, ++read.run);
        } else if (s8_at(rt, read.facet + 0x11u) == character && !read.seen_point) {
            read.integer_run = read.run;
            read.seen_point = true;
            read.run = 0u;
            put(rt, read.slots + 0x28u, 1u);
            put(rt, read.slots + 0x34u, read.integer_run);
            put(rt, read.slots + 0x30u, 0u);
        } else if (u8_at(rt, read.facet + 0x10u) == 0u || s8_at(rt, read.facet + 0x12u) != character || read.seen_point) {
            read.matched = word(rt, word(rt, read.digits) - 0xCu) != 0u;
            break;
        } else if (read.run == 0u) {
            read.matched = false;
            break;
        } else {
            append_r2152(rt, ctx, read.groups, read.run, 1u);
            read.run = 0u;
            put(rt, read.slots + 0x30u, 0u);
        }
        if (read.buffer != 0u) {
            advance_r2152(rt, ctx, read.buffer);
            seen = kNoCharacter_r2152;
        }
        ahead = seen;
    }
    read.next = seen;
    read.end_next = end_next;
}

// The characters of the sign after its first one, which follow the whole pattern. On a mismatch `read.next` is the
// input character reached.
static bool read_sign_rest_r2152(Runtime &rt, AllegrexContext &ctx, MoneyRead_r2152 &read) {
    const u32 sign = word(rt, read.facet + (read.negative ? 0x24u : 0x1Cu));
    u32 ahead = read.next;
    for (u32 index = 1u;; ++index) {
        const u32 seen = look_r2152(rt, ctx, read.buffer, ahead);
        fill_r2152(rt, ctx, read.end_buffer, read.end_next);
        read.next = seen;
        if (index == read.sign_length) return true;
        if (at_end_r2152(ahead, read.end_buffer, read.end_next)) return false;
        ahead = seen;
        const s32 character = current_r2152(rt, ctx, read.buffer, ahead);
        read.next = ahead;
        if (s8_at(rt, sign + index) != character) return false;
        if (read.buffer != 0u) {
            advance_r2152(rt, ctx, read.buffer);
            ahead = kNoCharacter_r2152;
        }
    }
}

// Strips leading zeros, puts the '-' in front of a negative value and checks the grouping and the fraction length.
static bool finish_value_r2152(Runtime &rt, AllegrexContext &ctx, const MoneyRead_r2152 &read) {
    const u32 digits = read.digits;
    if (word(rt, word(rt, digits) - 0xCu) >= 2u) {
        give(ctx, 0u);
        u32 zeros = call(rt, ctx, 0x08C73830u, {digits, '0', 0u});  // find_first_not_of('0')
        if (zeros != 0u) {
            if (zeros == kNoCharacter_r2152) zeros = word(rt, word(rt, digits) - 0xCu) - 1u;
            const u32 length = word(rt, word(rt, digits) - 0xCu);
            give(ctx, zeros < length ? 1u : 0u);
            call(rt, ctx, 0x08C74B68u, {digits, 0u, zeros < length ? zeros : length, 0u});  // erase
        }
    }
    if (read.negative) {
        u32 data = word(rt, digits);
        if (s32_at(rt, data - 4u) >= 0) {
            give(ctx, word(rt, data - 4u));
            call(rt, ctx, 0x08C75524u, {digits});  // unshare
            data = word(rt, digits);
        }
        if (s8_at(rt, data) != '0') {
            give(ctx, word(rt, data - 4u));
            if (s32_at(rt, data - 4u) >= 0) call(rt, ctx, 0x08C75524u, {digits});
            call(rt, ctx, 0x08C74FACu, {digits, 0u, 0u, 1u, '-'});  // insert
            put(rt, word(rt, digits) - 4u, kNoCharacter_r2152);
        }
    }
    bool grouped_well = true;
    if (word(rt, word(rt, read.groups) - 0xCu) != 0u) {
        append_r2152(rt, ctx, read.groups, read.seen_point ? read.integer_run : read.run, 1u);
        grouped_well = call(rt, ctx, 0x08B60568u,
                            {word(rt, read.facet + 8u), word(rt, read.facet + 0xCu), read.groups,
                             read.seen_point ? 1u : 0u}) != 0u;
    }
    if (read.seen_point) {
        const s32 fraction = s32_at(rt, read.facet + 0x2Cu);
        if (fraction > 0 && static_cast<u32>(fraction) != read.run) return false;
    }
    return grouped_well;
}

} // namespace

// money_get's extraction: a1 = &{input buffer, char}, a2 = &{end buffer, char}, a3 = the stream, t0 = &iostate,
// t1 = the output string. Reads a monetary amount by the locale's pattern; returns the input iterator {buffer, char}.
void func_08C637BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 input = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 stream = argument(ctx, 3);
    const u32 state = argument(ctx, 4);
    const u32 output = argument(ctx, 5);
    GuestFrame frame(ctx, 0xA0u);
    MoneyRead_r2152 read{};
    read.slots = frame.at(0u);
    read.stream = stream;
    read.groups = frame.at(0x00u);
    read.groups_copy = frame.at(0x00u);
    read.digits = frame.at(0x04u);
    read.end_buffer = word(rt, end);
    read.end_next = word(rt, end + 4u);
    read.buffer = word(rt, input);
    read.next = word(rt, input + 4u);

    put(rt, frame.at(0x58u), stream);
    put(rt, frame.at(0x5Cu), state);
    put(rt, frame.at(0x60u), output);

    const u32 locale = stream + 0x6Cu;
    read.ctype = call(rt, ctx, 0x08B64C80u, {locale});
    put(rt, frame.at(0x48u), read.ctype);
    const u32 id = call(rt, ctx, 0x08B5C2B0u, {0x08D77490u});
    put(rt, frame.at(0x68u), 0u);
    put(rt, frame.at(0x6Cu), 0u);
    const u32 slot = word(rt, word(rt, locale) + 0xCu) + id * 4u;
    read.facet = word(rt, slot);
    if (read.facet == 0u) {  // first use: build the cache and install it in the locale
        give(ctx, word(rt, word(rt, locale) + 0xCu));
        const u32 cache = call(rt, ctx, 0x08B62344u, {0x44u});
        put(rt, cache, 0x08CDBAC8u);
        put(rt, cache + 4u, 0u);
        put(rt, cache + 8u, 0u);
        put(rt, cache + 0xCu, 0u);
        put8(rt, cache + 0x10u, 0u);
        put8(rt, cache + 0x11u, 0u);
        put8(rt, cache + 0x12u, 0u);
        for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(rt, cache + offset, 0u);
        put8(rt, cache + 0x43u, 0u);
        give(ctx, 0x08CDBAC8u);
        call(rt, ctx, 0x08C6304Cu, {cache, locale});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, locale), cache, id});
        read.facet = word(rt, slot);
    }
    const u32 facet = read.facet;
    put(rt, frame.at(0x44u), facet + 0x38u);

    read.both_signs = word(rt, facet + 0x20u) != 0u && word(rt, facet + 0x28u) != 0u;
    put(rt, frame.at(0x38u), read.both_signs ? 1u : 0u);
    const bool grouping = u8_at(rt, facet + 0x10u) != 0u;
    put(rt, read.groups, 0x08D774A4u);  // the empty string
    give(ctx, 0x08D77498u);
    if (grouping) call(rt, ctx, 0x08C75840u, {read.groups, 0x20u});  // reserve
    put(rt, read.digits, 0x08D774A4u);
    call(rt, ctx, 0x08C75840u, {read.digits, 0x20u});

    const u32 pattern = word(rt, facet + 0x34u);
    const auto field = [pattern](u32 position) { return static_cast<s32>(static_cast<s8>(pattern >> (8u * position))); };
    put(rt, frame.at(0x3Cu), 0u);
    put(rt, frame.at(0x08u), pattern);
    put(rt, frame.at(0x24u), facet + 0x39u);
    put(rt, frame.at(0x4Cu), static_cast<u32>(field(3u)));
    put(rt, frame.at(0x54u), static_cast<u32>(field(0u)));
    put(rt, frame.at(0x50u), static_cast<u32>(field(2u)));
    for (const u32 offset : {0x34u, 0x30u, 0x28u, 0x40u}) put(rt, frame.at(offset), 0u);
    u32 position = 0u;
    do {
        switch (field(position)) {
        case 0:  // none
        case 1:  // space
            if (field(position) == 1) need_space_r2152(rt, ctx, read);
            else read.matched = true;
            put(rt, frame.at(0x2Cu), read.matched ? 1u : 0u);
            if (position != 3u) skip_spaces_r2152(rt, ctx, read);
            break;
        case 2: {  // symbol
            const bool wanted =
                (word(rt, stream + 0xCu) & 0x200u) != 0u || read.sign_length >= 2u || position == 0u ||
                (position == 1u && (read.both_signs || field(0u) == 3 || field(2u) == 1)) ||
                (position == 2u && (field(3u) == 4 || (read.both_signs && field(3u) == 3)));
            if (wanted) read_symbol_r2152(rt, ctx, read);
            else read.matched = true;
            break;
        }
        case 3:  // sign
            read_sign_r2152(rt, ctx, read);
            break;
        case 4:  // value
            read_value_r2152(rt, ctx, read);
            break;
        default:
            read.matched = true;
            break;
        }
        put(rt, frame.at(0x2Cu), read.matched ? 1u : 0u);
        put(rt, frame.at(0x3Cu), read.sign_length);
        put(rt, frame.at(0x40u), read.negative ? 1u : 0u);
        ++position;
    } while (position != 4u && read.matched);

    bool good = read.matched;
    if (good && read.sign_length >= 2u) good = read_sign_rest_r2152(rt, ctx, read);
    if (good) {
        good = finish_value_r2152(rt, ctx, read);
        if (good) {
            give(ctx, read.seen_point ? word(rt, read.facet + 0x2Cu) : 0u);
            call(rt, ctx, 0x08C766E8u, {output, read.digits});  // assign
        }
    }
    if (!good) put(rt, state, word(rt, state) | 4u);  // failbit

    u32 next = read.next;
    u32 seen = kNoCharacter_r2152;
    if (read.buffer != 0u) {
        fill_r2152(rt, ctx, read.buffer, next);
        seen = next;
    }
    u32 end_next = read.end_next;
    fill_r2152(rt, ctx, read.end_buffer, end_next);
    if (at_end_r2152(seen, read.end_buffer, end_next)) {
        const u32 flags = word(rt, state) | 2u;  // eofbit
        put(rt, state, flags);
        give(ctx, flags);
    } else {
        give(ctx, read.end_buffer == 0u || end_next == kNoCharacter_r2152 ? 1u : 0u);
    }

    put(rt, frame.at(0x0Cu), read.buffer);
    put(rt, frame.at(0x10u), next);
    call(rt, ctx, 0x08C757D8u, {read.digits});
    call(rt, ctx, 0x08C757D8u, {read.groups_copy});
    give_pair(ctx, word(rt, frame.at(0x0Cu)), word(rt, frame.at(0x10u)));
}

} // namespace st_08C637BC
} // namespace gt::game

GT_DECOMP(0x08C637BCu, gt::game::st_08C637BC::func_08C637BC, gt::ReturnKind::DoubleWord);
