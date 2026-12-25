// Structured rewrites of functions from 08C61C54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C61C54 {

using namespace gt::game::structured;

namespace {

struct StreamIterator_r2282 {
    u32 buffer;
    u32 cached;
};

// `*at`: the character under the iterator, or -1 at the end of the stream.
static u32 peek_r2282(Runtime &rt, AllegrexContext &ctx, StreamIterator_r2282 &at) {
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
static void advance_r2282(Runtime &rt, AllegrexContext &ctx, StreamIterator_r2282 &at) {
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
static bool differ_r2282(Runtime &rt, AllegrexContext &ctx, StreamIterator_r2282 &first, StreamIterator_r2282 &last) {
    const bool first_ended = peek_r2282(rt, ctx, first) == 0xFFFFFFFFu;
    const bool last_ended = peek_r2282(rt, ctx, last) == 0xFFFFFFFFu;
    return first_ended != last_ended;
}

// The space bit of the ctype table.
static bool is_space_r2282(Runtime &rt, u32 ctype, u32 character) {
    return (u8_at(rt, word(rt, ctype + 0x18u) + (character & 0xFFu)) & 0x08u) != 0u;
}

// `string.push_back(byte)` on a reference-counted string (length at data-0xC, capacity at -8, references at -4).
static void push_back_r2282(Runtime &rt, AllegrexContext &ctx, u32 string, u32 byte) {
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
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x70u}, {17u, 0x74u}, {18u, 0x78u}, {19u, 0x7Cu}, {20u, 0x80u}, {21u, 0x84u}, {22u, 0x88u},
                       {23u, 0x8Cu}, {30u, 0x90u}, {31u, 0x94u}});
    put(rt, frame.at(0x58u), stream);
    put(rt, frame.at(0x5Cu), error_state);
    put(rt, frame.at(0x60u), units);
    // The original keeps its state in the frame and reads it back after calls, so these are the variables themselves.
    const u32 groups = frame.at(0x00u);  // std::string of the digit counts between separators
    const u32 digits = frame.at(0x04u);  // std::string of the amount
    const u32 pattern = frame.at(0x08u);  // four parts: 0 none, 1 space, 2 symbol, 3 sign, 4 value
    const u32 symbol_size = frame.at(0x20u);
    const u32 digit_atoms = frame.at(0x24u);
    const u32 point_found = frame.at(0x28u);
    const u32 valid_flag = frame.at(0x2Cu);
    const u32 count = frame.at(0x30u);  // digits since the last separator or the decimal point
    const u32 digits_before_point = frame.at(0x34u);
    const u32 mandatory_sign = frame.at(0x38u);
    const u32 sign_size = frame.at(0x3Cu);
    const u32 negative = frame.at(0x40u);
    const u32 atoms = frame.at(0x44u);  // "-0123456789" as the locale writes it
    const u32 ctype = frame.at(0x48u);
    const u32 part3 = frame.at(0x4Cu);
    const u32 part2 = frame.at(0x50u);
    const u32 part0 = frame.at(0x54u);

    StreamIterator_r2282 last{word(rt, last_address), word(rt, last_address + 4u)};
    StreamIterator_r2282 first{word(rt, first_address), word(rt, first_address + 4u)};

    // The cached money punctuation of the locale, built on first use.
    const u32 locale = stream + 0x6Cu;
    put(rt, ctype, call(rt, ctx, 0x08B64C80u, {locale}));
    const u32 facet_id = call(rt, ctx, 0x08B5C2B0u, {0x08D77494u});
    const u32 locale_body = word(rt, word(rt, frame.at(0x58u)) + 0x6Cu);
    put(rt, frame.at(0x68u), 0u);
    put(rt, frame.at(0x6Cu), 0u);
    const u32 cache_slot = word(rt, locale_body + 0xCu) + facet_id * 4u;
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

    // The grouping flag is read before the empty string (and, without a mandatory sign, before the flag) goes to the frame.
    const u32 positive_size = word(rt, facet + 0x20u);
    put(rt, atoms, facet + 0x38u);
    const bool has_mandatory_sign = positive_size != 0u && word(rt, facet + 0x28u) != 0u;
    if (has_mandatory_sign) put(rt, mandatory_sign, 1u);
    const u32 grouped = u8_at(rt, facet + 0x10u);
    if (!has_mandatory_sign) put(rt, mandatory_sign, 0u);
    put(rt, groups, 0x08D774A4u);  // the empty string
    if (grouped != 0u) call(rt, ctx, 0x08C75840u, {groups, 0x20u});
    put(rt, digits, 0x08D774A4u);
    call(rt, ctx, 0x08C75840u, {digits, 0x20u});

    const u32 format = word(rt, facet + 0x34u);
    put(rt, sign_size, 0u);
    put(rt, pattern, format);
    put(rt, digit_atoms, word(rt, atoms) + 1u);
    put(rt, part3, static_cast<u32>(s8_at(rt, pattern + 3u)));
    put(rt, part0, static_cast<u32>(s8_at(rt, pattern)));
    put(rt, part2, static_cast<u32>(s8_at(rt, pattern + 2u)));
    put(rt, digits_before_point, 0u);
    put(rt, count, 0u);
    put(rt, point_found, 0u);
    put(rt, negative, 0u);

    // Skips the white space in front of the iterator.
    const auto skip_spaces = [&] {
        while (differ_r2282(rt, ctx, first, last)) {
            const u32 character = peek_r2282(rt, ctx, first);
            if (!is_space_r2282(rt, word(rt, ctype), character)) break;
            advance_r2282(rt, ctx, first);
        }
    };

    for (u32 position = 0u; position < 4u; ++position) {
        switch (s8_at(rt, pattern + position)) {
        case 0:
            put(rt, valid_flag, 1u);
            if (position != 3u) skip_spaces();
            break;

        case 1: {  // at least one space is required here
            bool space = false;
            if (differ_r2282(rt, ctx, first, last)) {
                const u32 character = peek_r2282(rt, ctx, first);
                space = is_space_r2282(rt, word(rt, ctype), character);
            }
            put(rt, valid_flag, space ? 1u : 0u);
            if (space) advance_r2282(rt, ctx, first);
            // The white space after it is skipped even when the required one was missing.
            if (position != 3u) skip_spaces();
            break;
        }

        case 2: {  // the currency symbol
            const bool wanted =
                (word(rt, word(rt, frame.at(0x58u)) + 0xCu) & 0x200u) != 0u  // showbase
                || word(rt, sign_size) >= 2u || position == 0u ||
                (position == 1u && (word(rt, mandatory_sign) != 0u || word(rt, part0) == 3u || word(rt, part2) == 1u)) ||
                (position == 2u && (word(rt, part3) == 4u || (word(rt, mandatory_sign) != 0u && word(rt, part3) == 3u)));
            if (!wanted) {
                put(rt, valid_flag, 1u);
                break;
            }
            put(rt, symbol_size, word(rt, facet + 0x18u));
            u32 matched = 0u;
            while (differ_r2282(rt, ctx, first, last) && matched < word(rt, symbol_size)) {
                const s32 character = static_cast<s8>(peek_r2282(rt, ctx, first));
                if (character != s8_at(rt, word(rt, facet + 0x14u) + matched)) break;
                advance_r2282(rt, ctx, first);
                ++matched;
            }
            const bool complete = matched == word(rt, symbol_size) ||
                                  (matched == 0u && (word(rt, word(rt, frame.at(0x58u)) + 0xCu) & 0x200u) == 0u);
            put(rt, valid_flag, complete ? 1u : 0u);
            break;
        }

        case 3:  // the first character of the sign
            if (word(rt, facet + 0x20u) != 0u && differ_r2282(rt, ctx, first, last) &&
                static_cast<s8>(peek_r2282(rt, ctx, first)) == s8_at(rt, word(rt, facet + 0x1Cu))) {
                put(rt, sign_size, word(rt, facet + 0x20u));
                put(rt, valid_flag, 1u);
                advance_r2282(rt, ctx, first);
            } else if (word(rt, facet + 0x28u) != 0u && differ_r2282(rt, ctx, first, last) &&
                       static_cast<s8>(peek_r2282(rt, ctx, first)) == s8_at(rt, word(rt, facet + 0x24u))) {
                put(rt, sign_size, word(rt, facet + 0x28u));
                advance_r2282(rt, ctx, first);
                put(rt, negative, 1u);
                put(rt, valid_flag, 1u);
            } else if (word(rt, facet + 0x20u) != 0u && word(rt, facet + 0x28u) == 0u) {
                put(rt, negative, 1u);
                put(rt, valid_flag, 1u);
            } else {
                put(rt, valid_flag, word(rt, mandatory_sign) != 0u ? 0u : 1u);
            }
            break;

        case 4: {  // the amount
            bool missing_digits = false;  // a separator with no digits before it
            while (differ_r2282(rt, ctx, first, last)) {
                const s32 character = static_cast<s8>(peek_r2282(rt, ctx, first));
                const u32 found = call(rt, ctx, 0x08B79998u, {word(rt, digit_atoms), static_cast<u32>(character), 10u});  // memchr
                if (found != 0u) {
                    const u32 digit = u8_at(rt, word(rt, 0x08CE0E18u) + (found - word(rt, atoms)));
                    push_back_r2282(rt, ctx, digits, digit);
                    put(rt, count, word(rt, count) + 1u);
                } else if (s8_at(rt, facet + 0x11u) == character && word(rt, point_found) == 0u) {
                    const u32 before = word(rt, count);
                    put(rt, point_found, 1u);
                    put(rt, digits_before_point, before);
                    put(rt, count, 0u);
                } else if (u8_at(rt, facet + 0x10u) != 0u && s8_at(rt, facet + 0x12u) == character && word(rt, point_found) == 0u) {
                    const u32 group = word(rt, count);
                    if (group == 0u) {
                        missing_digits = true;
                        put(rt, point_found, 0u);
                        break;
                    }
                    push_back_r2282(rt, ctx, groups, group);
                    put(rt, count, 0u);
                    put(rt, point_found, 0u);
                } else {
                    break;
                }
                advance_r2282(rt, ctx, first);
            }
            put(rt, valid_flag, missing_digits ? 0u : 1u);
            if (word(rt, word(rt, digits) - 0xCu) == 0u) put(rt, valid_flag, 0u);
            break;
        }

        default:
            put(rt, valid_flag, 1u);
            break;
        }
        if (position != 3u && word(rt, valid_flag) == 0u) break;
    }

    // The rest of a sign of more than one character comes after everything else.
    const bool long_sign = word(rt, sign_size) >= 2u;
    bool valid = word(rt, valid_flag) != 0u;
    if (valid && long_sign) {
        const u32 sign = word(rt, facet + (word(rt, negative) != 0u ? 0x24u : 0x1Cu));
        u32 matched = 1u;
        while (differ_r2282(rt, ctx, first, last) && matched != word(rt, sign_size)) {
            const s32 character = static_cast<s8>(peek_r2282(rt, ctx, first));
            if (character != s8_at(rt, sign + matched)) break;
            advance_r2282(rt, ctx, first);
            ++matched;
        }
        if (matched != word(rt, sign_size)) valid = false;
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
        if (word(rt, negative) != 0u) {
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
            push_back_r2282(rt, ctx, groups, word(rt, word(rt, point_found) != 0u ? digits_before_point : count));
            grouping_matches = call(rt, ctx, 0x08B60568u, {word(rt, facet + 0x08u), word(rt, facet + 0x0Cu), groups}) != 0u;
        }
        // After a decimal point there must be exactly the locale's number of fraction digits.
        if (word(rt, point_found) != 0u && s32_at(rt, facet + 0x2Cu) > 0 && word(rt, facet + 0x2Cu) != word(rt, count)) valid = false;
        if (!grouping_matches) valid = false;
    }

    if (valid) {
        call(rt, ctx, 0x08C766E8u, {word(rt, frame.at(0x60u)), digits});  // swap
    } else {
        const u32 state = word(rt, frame.at(0x5Cu));
        put(rt, state, word(rt, state) | 4u);
    }
    if (!differ_r2282(rt, ctx, first, last)) {
        const u32 state = word(rt, frame.at(0x5Cu));
        put(rt, state, word(rt, state) | 2u);  // eofbit
    }

    put(rt, frame.at(0x0Cu), first.buffer);
    put(rt, frame.at(0x10u), first.cached);
    call(rt, ctx, 0x08C757D8u, {digits});
    call(rt, ctx, 0x08C757D8u, {groups});
    put(rt, frame.at(0x6Cu), word(rt, frame.at(0x10u)));
    put(rt, frame.at(0x68u), word(rt, frame.at(0x0Cu)));
    give_pair(ctx, word(rt, frame.at(0x68u)), word(rt, frame.at(0x6Cu)));
}

} // namespace st_08C61C54
} // namespace gt::game

GT_DECOMP(0x08C61C54u, gt::game::st_08C61C54::func_08C61C54, gt::ReturnKind::DoubleWord);
