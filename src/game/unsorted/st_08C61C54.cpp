// Structured rewrites of functions from 08C61C54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C61C54 {

using namespace gt::game::structured;

namespace {

// The words behind a pointer handed to the function: read bytewise, so a caller may pass an unaligned pair of iterators.
struct PointerWords_r2255 {
    u32 address;
};

static u32 pointer_word_r2255(Runtime &rt, PointerWords_r2255 at, u32 offset) { return unaligned_word(rt, at.address + offset); }

struct StreamIterator_r2255 {
    u32 buffer;
    u32 cached;
};

// `*at`: the character under the iterator, or -1 at the end of the stream.
static u32 peek_r2255(Runtime &rt, AllegrexContext &ctx, StreamIterator_r2255 &at) {
    if (at.buffer == 0u) return 0xFFFFFFFFu;
    if (at.cached == 0xFFFFFFFFu) {
        const u32 get = word(rt, at.buffer + 8u);
        if (get < word(rt, at.buffer + 0xCu)) {
            at.cached = u8_at(rt, get);
        } else {
            at.cached = call_virtual(rt, ctx, at.buffer, 0x24u, {at.buffer});  // underflow
        }
        if (at.cached == 0xFFFFFFFFu) at.buffer = 0u;
    }
    return at.cached;
}

// `++at`
static void advance_r2255(Runtime &rt, AllegrexContext &ctx, StreamIterator_r2255 &at) {
    if (at.buffer == 0u) return;
    const u32 get = word(rt, at.buffer + 8u);
    if (get < word(rt, at.buffer + 0xCu)) {
        put(rt, at.buffer + 8u, get + 1u);
    } else {
        call_virtual(rt, ctx, at.buffer, 0x28u, {at.buffer});  // uflow
    }
    at.cached = 0xFFFFFFFFu;
}

// `first != last`: exactly one of them is at the end of its stream.
static bool differ_r2255(Runtime &rt, AllegrexContext &ctx, StreamIterator_r2255 &first, StreamIterator_r2255 &last) {
    const bool first_ended = peek_r2255(rt, ctx, first) == 0xFFFFFFFFu;
    const bool last_ended = peek_r2255(rt, ctx, last) == 0xFFFFFFFFu;
    return first_ended != last_ended;
}

// The space bit of the ctype table.
static bool is_space_r2255(Runtime &rt, u32 ctype, u32 character) {
    return (u8_at(rt, word(rt, ctype + 0x18u) + (character & 0xFFu)) & 0x08u) != 0u;
}

// `string.push_back(byte)` on a reference-counted string (length at data-0xC, capacity at -8, references at -4).
static void push_back_r2255(Runtime &rt, AllegrexContext &ctx, u32 string, u32 byte) {
    u32 data = word(rt, string);
    const u32 grown = word(rt, data - 0xCu) + 1u;
    if (word(rt, data - 8u) < grown || s32_at(rt, data - 4u) > 0) {
        call(rt, ctx, 0x08C75840u, {string, grown});
        data = word(rt, string);
    }
    put8(rt, data + word(rt, data - 0xCu), byte);
    data = word(rt, string);
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, grown);
    put8(rt, data + grown, u8_at(rt, 0x08CDBE28u));
}

} // namespace

// money_get's extraction: parses an amount from [*a1, *a2) with the locale of the stream a3, sets the error bits at t0 and
// swaps the digits into the string at t1. Returns the iterator where it stopped (buffer, cached character).
void func_08C61C54(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_address = argument(ctx, 1);
    const u32 last_address = argument(ctx, 2);
    const u32 stream = argument(ctx, 3);
    const u32 error_state = argument(ctx, 4);
    const u32 units = argument(ctx, 5);
    GuestFrame frame(ctx, 0xA0u);
    put(rt, frame.at(0x58u), stream);
    put(rt, frame.at(0x5Cu), error_state);
    put(rt, frame.at(0x60u), units);
    const u32 groups = frame.at(0x00u);  // std::string of the digit counts between separators
    const u32 digits = frame.at(0x04u);  // std::string of the amount

    const PointerWords_r2255 last_words{last_address};
    const PointerWords_r2255 first_words{first_address};
    StreamIterator_r2255 last{pointer_word_r2255(rt, last_words, 0u), pointer_word_r2255(rt, last_words, 4u)};
    StreamIterator_r2255 first{pointer_word_r2255(rt, first_words, 0u), pointer_word_r2255(rt, first_words, 4u)};

    // The cached money punctuation of the locale, built on first use.
    const u32 locale = stream + 0x6Cu;
    const u32 ctype = call(rt, ctx, 0x08B64C80u, {locale});
    put(rt, frame.at(0x48u), ctype);
    const u32 facet_id = call(rt, ctx, 0x08B5C2B0u, {0x08D77494u});
    put(rt, frame.at(0x68u), 0u);
    put(rt, frame.at(0x6Cu), 0u);
    const u32 cache_slot = word(rt, word(rt, locale) + 0xCu) + facet_id * 4u;
    u32 facet = word(rt, cache_slot);
    if (facet == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {0x44u});
        put(rt, created, 0x08CDBAB8u);
        put(rt, created + 0x04u, 0u);
        put(rt, created + 0x08u, 0u);
        put(rt, created + 0x0Cu, 0u);
        put8(rt, created + 0x10u, 0u);
        put8(rt, created + 0x11u, 0u);
        put8(rt, created + 0x12u, 0u);
        for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(rt, created + offset, 0u);
        put8(rt, created + 0x43u, 0u);
        call(rt, ctx, 0x08C614E4u, {created, locale});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, locale), created, facet_id});
        facet = word(rt, cache_slot);
    }

    const bool mandatory_sign = word(rt, facet + 0x20u) != 0u && word(rt, facet + 0x28u) != 0u;
    put(rt, frame.at(0x38u), mandatory_sign ? 1u : 0u);
    put(rt, frame.at(0x44u), facet + 0x38u);
    put(rt, frame.at(0x00u), 0x08D774A4u);  // the empty string
    if (u8_at(rt, facet + 0x10u) != 0u) call(rt, ctx, 0x08C75840u, {groups, 0x20u});
    put(rt, frame.at(0x04u), 0x08D774A4u);
    call(rt, ctx, 0x08C75840u, {digits, 0x20u});

    const u32 pattern = word(rt, facet + 0x34u);  // four parts: 0 none, 1 space, 2 symbol, 3 sign, 4 value
    const u32 atoms = facet + 0x38u;              // "-0123456789" as the locale writes it
    put(rt, frame.at(0x08u), pattern);
    put(rt, frame.at(0x24u), atoms + 1u);
    put(rt, frame.at(0x4Cu), static_cast<u32>(static_cast<s8>(pattern >> 24)));  // part3
    put(rt, frame.at(0x54u), static_cast<u32>(static_cast<s8>(pattern)));        // part0
    put(rt, frame.at(0x50u), static_cast<u32>(static_cast<s8>(pattern >> 16)));  // part2
    put(rt, frame.at(0x3Cu), 0u);
    put(rt, frame.at(0x34u), 0u);
    put(rt, frame.at(0x30u), 0u);
    put(rt, frame.at(0x28u), 0u);
    put(rt, frame.at(0x40u), 0u);
    const s32 part0 = static_cast<s8>(pattern);
    const s32 part2 = static_cast<s8>(pattern >> 16);
    const s32 part3 = static_cast<s8>(pattern >> 24);

    u32 sign_size = 0u;
    bool negative = false;
    bool point_found = false;
    u32 digits_before_point = 0u;
    u32 count = 0u;  // digits since the last separator or the decimal point
    bool valid = true;

    for (u32 position = 0u; position < 4u && valid; ++position) {
        const s32 part = static_cast<s8>(pattern >> (8u * position));
        switch (part) {
        case 0:
        case 1:
            if (part == 1) {
                // At least one space is required here.
                if (differ_r2255(rt, ctx, first, last) && is_space_r2255(rt, ctype, peek_r2255(rt, ctx, first))) {
                    put(rt, frame.at(0x2Cu), 1u);
                    advance_r2255(rt, ctx, first);
                } else {
                    valid = false;
                }
            }
            put(rt, frame.at(0x2Cu), valid ? 1u : 0u);
            if (position != 3u) {
                while (differ_r2255(rt, ctx, first, last) && is_space_r2255(rt, ctype, peek_r2255(rt, ctx, first))) {
                    advance_r2255(rt, ctx, first);
                }
            }
            break;

        case 2: {  // the currency symbol
            const bool wanted = (word(rt, stream + 0xCu) & 0x200u) != 0u  // showbase
                                || sign_size >= 2u || position == 0u
                                || (position == 1u && (mandatory_sign || part0 == 3 || part2 == 1))
                                || (position == 2u && (part3 == 4 || (mandatory_sign && part3 == 3)));
            if (!wanted) break;
            put(rt, frame.at(0x20u), word(rt, facet + 0x18u));
            const u32 length = word(rt, facet + 0x18u);
            u32 matched = 0u;
            while (differ_r2255(rt, ctx, first, last) && matched < length) {
                const s32 character = static_cast<s8>(peek_r2255(rt, ctx, first));
                if (character != s8_at(rt, word(rt, facet + 0x14u) + matched)) break;
                advance_r2255(rt, ctx, first);
                ++matched;
            }
            if (matched != length && (matched != 0u || (word(rt, stream + 0xCu) & 0x200u) != 0u)) valid = false;
            break;
        }

        case 3:  // the first character of the sign
            if (word(rt, facet + 0x20u) != 0u && differ_r2255(rt, ctx, first, last) &&
                static_cast<s8>(peek_r2255(rt, ctx, first)) == s8_at(rt, word(rt, facet + 0x1Cu))) {
                sign_size = word(rt, facet + 0x20u);
                put(rt, frame.at(0x3Cu), sign_size);
                advance_r2255(rt, ctx, first);
            } else if (word(rt, facet + 0x28u) != 0u && differ_r2255(rt, ctx, first, last) &&
                       static_cast<s8>(peek_r2255(rt, ctx, first)) == s8_at(rt, word(rt, facet + 0x24u))) {
                sign_size = word(rt, facet + 0x28u);
                put(rt, frame.at(0x3Cu), sign_size);
                advance_r2255(rt, ctx, first);
                negative = true;
                put(rt, frame.at(0x40u), 1u);
            } else if (word(rt, facet + 0x20u) != 0u && word(rt, facet + 0x28u) == 0u) {
                negative = true;
                put(rt, frame.at(0x40u), 1u);
            } else if (mandatory_sign) {
                valid = false;
            }
            break;

        case 4:  // the amount
            while (differ_r2255(rt, ctx, first, last)) {
                const s32 character = static_cast<s8>(peek_r2255(rt, ctx, first));
                const u32 found = call(rt, ctx, 0x08B79998u, {atoms + 1u, static_cast<u32>(character), 10u});  // memchr
                if (found != 0u) {
                    const u32 digit = u8_at(rt, word(rt, 0x08CE0E18u) + (found - atoms));
                    push_back_r2255(rt, ctx, digits, digit);
                    put(rt, frame.at(0x30u), count + 1u);
                    ++count;
                } else if (s8_at(rt, facet + 0x11u) == character && !point_found) {
                    digits_before_point = count;
                    point_found = true;
                    put(rt, frame.at(0x28u), 1u);
                    put(rt, frame.at(0x34u), count);
                    put(rt, frame.at(0x30u), 0u);
                    count = 0u;
                } else if (u8_at(rt, facet + 0x10u) != 0u && s8_at(rt, facet + 0x12u) == character && !point_found) {
                    // A thousands separator, which needs digits before it.
                    if (count == 0u) {
                        valid = false;
                        break;
                    }
                    push_back_r2255(rt, ctx, groups, count);
                    put(rt, frame.at(0x30u), 0u);
                    count = 0u;
                } else {
                    break;
                }
                advance_r2255(rt, ctx, first);
            }
            if (word(rt, word(rt, digits) - 0xCu) == 0u) valid = false;
            break;

        default:
            break;
        }
        put(rt, frame.at(0x2Cu), valid ? 1u : 0u);
    }

    // The rest of a sign of more than one character comes after everything else.
    if (valid && sign_size >= 2u) {
        const u32 sign = word(rt, facet + (negative ? 0x24u : 0x1Cu));
        u32 matched = 1u;
        while (differ_r2255(rt, ctx, first, last) && matched != sign_size) {
            const s32 character = static_cast<s8>(peek_r2255(rt, ctx, first));
            if (character != s8_at(rt, sign + matched)) break;
            advance_r2255(rt, ctx, first);
            ++matched;
        }
        if (matched != sign_size) {
            valid = false;
            put(rt, frame.at(0x2Cu), 0u);
        }
    }

    if (valid) {
        // Drop the leading zeros, keeping one digit.
        if (word(rt, word(rt, digits) - 0xCu) >= 2u) {
            const u32 nonzero = call(rt, ctx, 0x08C73830u, {digits, 0x30u, 0u});  // find_first_not_of('0')
            if (nonzero != 0u) {
                const u32 length = word(rt, word(rt, digits) - 0xCu);
                u32 erased = nonzero == 0xFFFFFFFFu ? length - 1u : nonzero;
                if (erased >= length) erased = length;
                call(rt, ctx, 0x08C74B68u, {digits, 0u, erased, 0u});
            }
        }
        if (negative) {
            u32 data = word(rt, digits);
            if (s32_at(rt, data - 4u) >= 0) {
                call(rt, ctx, 0x08C75524u, {digits, 0u, data});  // unshare the string
                data = word(rt, digits);
            }
            if (s8_at(rt, data) != '0') {
                if (s32_at(rt, data - 4u) >= 0) call(rt, ctx, 0x08C75524u, {digits, 0u, data});
                call(rt, ctx, 0x08C74FACu, {digits, 0u, 0u, 1u, 0x2Du});  // insert '-' in front
                put(rt, word(rt, digits) - 4u, 0xFFFFFFFFu);
            }
        }
        bool grouping_matches = true;
        if (word(rt, word(rt, groups) - 0xCu) != 0u) {
            push_back_r2255(rt, ctx, groups, point_found ? digits_before_point : count);
            grouping_matches = call(rt, ctx, 0x08B60568u, {word(rt, facet + 0x08u), word(rt, facet + 0x0Cu), groups}) != 0u;
        }
        // After a decimal point there must be exactly the locale's number of fraction digits.
        if (point_found && s32_at(rt, facet + 0x2Cu) > 0 && word(rt, facet + 0x2Cu) != count) valid = false;
        if (!grouping_matches) valid = false;
        if (!valid) put(rt, frame.at(0x2Cu), 0u);
    }

    if (valid) {
        call(rt, ctx, 0x08C766E8u, {units, digits});  // swap
    } else {
        const u32 state = word(rt, error_state) | 4u;
        put(rt, error_state, state);
        give(ctx, state);  // the asm leaves the new word in v0
    }
    if (!differ_r2255(rt, ctx, first, last)) put(rt, error_state, word(rt, error_state) | 2u);  // eofbit

    put(rt, frame.at(0x0Cu), first.buffer);
    put(rt, frame.at(0x10u), first.cached);
    put(rt, frame.at(0x0Cu), first.buffer);
    put(rt, frame.at(0x10u), first.cached);
    call(rt, ctx, 0x08C757D8u, {digits});
    put(rt, frame.at(0x10u), first.cached);
    call(rt, ctx, 0x08C757D8u, {groups});
    give_pair(ctx, word(rt, frame.at(0x0Cu)), word(rt, frame.at(0x10u)));
}

} // namespace st_08C61C54
} // namespace gt::game

GT_DECOMP(0x08C61C54u, gt::game::st_08C61C54::func_08C61C54, gt::ReturnKind::DoubleWord);
