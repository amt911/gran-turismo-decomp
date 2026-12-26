// Structured rewrites of functions from 08C61C54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08C61C54
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C61C54;

// money_get's extraction: parses an amount from [*a1, *a2) with the locale of the stream a3, sets the error bits at t0 and
// swaps the digits into the string at t1. Returns the iterator where it stopped (buffer, cached character).
GT_FUNCTION(0x08C61C54u, func_08C61C54, DoubleWord,
            (Game &game, u32, u32 first_address, u32 last_address, u32 stream, u32 error_state, u32 units)) {
    Frame frame(game, 0xA0u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{16u, 0x70u}, {17u, 0x74u}, {18u, 0x78u}, {19u, 0x7Cu}, {20u, 0x80u}, {21u, 0x84u}, {22u, 0x88u},
                       {23u, 0x8Cu}, {30u, 0x90u}, {31u, 0x94u}});
    put(game, frame.at(0x58u), stream);
    put(game, frame.at(0x5Cu), error_state);
    put(game, frame.at(0x60u), units);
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

    StreamIterator_r2282 last{word(game, last_address), word(game, last_address + 4u)};
    StreamIterator_r2282 first{word(game, first_address), word(game, first_address + 4u)};

    // The cached money punctuation of the locale, built on first use.
    const u32 locale = stream + 0x6Cu;
    put(game, ctype, func_08B64C80(game, locale));
    const u32 facet_id = func_08B5C2B0(game, 0x08D77494u);
    const u32 locale_body = word(game, word(game, frame.at(0x58u)) + 0x6Cu);
    put(game, frame.at(0x68u), 0u);
    put(game, frame.at(0x6Cu), 0u);
    const u32 cache_slot = word(game, locale_body + 0xCu) + facet_id * 4u;
    u32 facet = word(game, cache_slot);
    if (facet == 0u) {
        const u32 created = func_08B62344(game, 0x44u);
        put(game, created, 0x08CDBAB8u);
        put(game, created + 0x04u, 0u);
        put(game, created + 0x08u, 0u);
        put(game, created + 0x0Cu, 0u);
        put8(game, created + 0x10u, 0u);
        put8(game, created + 0x11u, 0u);
        put8(game, created + 0x12u, 0u);
        for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, created + offset, 0u);
        put8(game, created + 0x43u, 0u);
        func_08C614E4(game, created, locale);
        func_08B5C2F8(game, word(game, locale), created, facet_id);
        facet = word(game, cache_slot);
    }

    // The grouping flag is read before the empty string (and, without a mandatory sign, before the flag) goes to the frame.
    const u32 positive_size = word(game, facet + 0x20u);
    put(game, atoms, facet + 0x38u);
    const bool has_mandatory_sign = positive_size != 0u && word(game, facet + 0x28u) != 0u;
    if (has_mandatory_sign) put(game, mandatory_sign, 1u);
    const u32 grouped = u8_at(game, facet + 0x10u);
    if (!has_mandatory_sign) put(game, mandatory_sign, 0u);
    put(game, groups, 0x08D774A4u);  // the empty string
    if (grouped != 0u) func_08C75840(game, groups, 0x20u);
    put(game, digits, 0x08D774A4u);
    func_08C75840(game, digits, 0x20u);

    const u32 format = word(game, facet + 0x34u);
    put(game, sign_size, 0u);
    put(game, pattern, format);
    put(game, digit_atoms, word(game, atoms) + 1u);
    put(game, part3, static_cast<u32>(s8_at(game, pattern + 3u)));
    put(game, part0, static_cast<u32>(s8_at(game, pattern)));
    put(game, part2, static_cast<u32>(s8_at(game, pattern + 2u)));
    put(game, digits_before_point, 0u);
    put(game, count, 0u);
    put(game, point_found, 0u);
    put(game, negative, 0u);

    // Skips the white space in front of the iterator.
    const auto skip_spaces = [&] {
        while (differ_r2282(game.rt, game.ctx, first, last)) {
            const u32 character = peek_r2282(game.rt, game.ctx, first);
            if (!is_space_r2282(game, word(game, ctype), character)) break;
            advance_r2282(game.rt, game.ctx, first);
        }
    };

    for (u32 position = 0u; position < 4u; ++position) {
        switch (s8_at(game, pattern + position)) {
        case 0:
            put(game, valid_flag, 1u);
            if (position != 3u) skip_spaces();
            break;

        case 1: {  // at least one space is required here
            bool space = false;
            if (differ_r2282(game.rt, game.ctx, first, last)) {
                const u32 character = peek_r2282(game.rt, game.ctx, first);
                space = is_space_r2282(game, word(game, ctype), character);
            }
            put(game, valid_flag, space ? 1u : 0u);
            if (space) advance_r2282(game.rt, game.ctx, first);
            // The white space after it is skipped even when the required one was missing.
            if (position != 3u) skip_spaces();
            break;
        }

        case 2: {  // the currency symbol
            const bool wanted =
                (word(game, word(game, frame.at(0x58u)) + 0xCu) & 0x200u) != 0u  // showbase
                || word(game, sign_size) >= 2u || position == 0u ||
                (position == 1u && (word(game, mandatory_sign) != 0u || word(game, part0) == 3u || word(game, part2) == 1u)) ||
                (position == 2u && (word(game, part3) == 4u || (word(game, mandatory_sign) != 0u && word(game, part3) == 3u)));
            if (!wanted) {
                put(game, valid_flag, 1u);
                break;
            }
            put(game, symbol_size, word(game, facet + 0x18u));
            u32 matched = 0u;
            while (differ_r2282(game.rt, game.ctx, first, last) && matched < word(game, symbol_size)) {
                const s32 character = static_cast<s8>(peek_r2282(game.rt, game.ctx, first));
                if (character != s8_at(game, word(game, facet + 0x14u) + matched)) break;
                advance_r2282(game.rt, game.ctx, first);
                ++matched;
            }
            const bool complete = matched == word(game, symbol_size) ||
                                  (matched == 0u && (word(game, word(game, frame.at(0x58u)) + 0xCu) & 0x200u) == 0u);
            put(game, valid_flag, complete ? 1u : 0u);
            break;
        }

        case 3:  // the first character of the sign
            if (word(game, facet + 0x20u) != 0u && differ_r2282(game.rt, game.ctx, first, last) &&
                static_cast<s8>(peek_r2282(game.rt, game.ctx, first)) == s8_at(game, word(game, facet + 0x1Cu))) {
                put(game, sign_size, word(game, facet + 0x20u));
                put(game, valid_flag, 1u);
                advance_r2282(game.rt, game.ctx, first);
            } else if (word(game, facet + 0x28u) != 0u && differ_r2282(game.rt, game.ctx, first, last) &&
                       static_cast<s8>(peek_r2282(game.rt, game.ctx, first)) == s8_at(game, word(game, facet + 0x24u))) {
                put(game, sign_size, word(game, facet + 0x28u));
                advance_r2282(game.rt, game.ctx, first);
                put(game, negative, 1u);
                put(game, valid_flag, 1u);
            } else if (word(game, facet + 0x20u) != 0u && word(game, facet + 0x28u) == 0u) {
                put(game, negative, 1u);
                put(game, valid_flag, 1u);
            } else {
                put(game, valid_flag, word(game, mandatory_sign) != 0u ? 0u : 1u);
            }
            break;

        case 4: {  // the amount
            bool missing_digits = false;  // a separator with no digits before it
            while (differ_r2282(game.rt, game.ctx, first, last)) {
                const s32 character = static_cast<s8>(peek_r2282(game.rt, game.ctx, first));
                const u32 found = func_08B79998(game, word(game, digit_atoms), static_cast<u32>(character), 10u);  // memchr
                if (found != 0u) {
                    const u32 digit = u8_at(game, word(game, 0x08CE0E18u) + (found - word(game, atoms)));
                    push_back_r2282(game.rt, game.ctx, digits, digit);
                    put(game, count, word(game, count) + 1u);
                } else if (s8_at(game, facet + 0x11u) == character && word(game, point_found) == 0u) {
                    const u32 before = word(game, count);
                    put(game, point_found, 1u);
                    put(game, digits_before_point, before);
                    put(game, count, 0u);
                } else if (u8_at(game, facet + 0x10u) != 0u && s8_at(game, facet + 0x12u) == character && word(game, point_found) == 0u) {
                    const u32 group = word(game, count);
                    if (group == 0u) {
                        missing_digits = true;
                        put(game, point_found, 0u);
                        break;
                    }
                    push_back_r2282(game.rt, game.ctx, groups, group);
                    put(game, count, 0u);
                    put(game, point_found, 0u);
                } else {
                    break;
                }
                advance_r2282(game.rt, game.ctx, first);
            }
            put(game, valid_flag, missing_digits ? 0u : 1u);
            if (word(game, word(game, digits) - 0xCu) == 0u) put(game, valid_flag, 0u);
            break;
        }

        default:
            put(game, valid_flag, 1u);
            break;
        }
        if (position != 3u && word(game, valid_flag) == 0u) break;
    }

    // The rest of a sign of more than one character comes after everything else.
    const bool long_sign = word(game, sign_size) >= 2u;
    bool valid = word(game, valid_flag) != 0u;
    if (valid && long_sign) {
        const u32 sign = word(game, facet + (word(game, negative) != 0u ? 0x24u : 0x1Cu));
        u32 matched = 1u;
        while (differ_r2282(game.rt, game.ctx, first, last) && matched != word(game, sign_size)) {
            const s32 character = static_cast<s8>(peek_r2282(game.rt, game.ctx, first));
            if (character != s8_at(game, sign + matched)) break;
            advance_r2282(game.rt, game.ctx, first);
            ++matched;
        }
        if (matched != word(game, sign_size)) valid = false;
    }

    if (valid) {
        // Drop the leading zeros, keeping one digit.
        if (word(game, word(game, digits) - 0xCu) >= 2u) {
            const u32 nonzero = func_08C73830(game, digits, 0x30u, 0u);  // find_first_not_of('0')
            if (nonzero != 0u) {
                const u32 length = word(game, word(game, digits) - 0xCu);
                u32 erased = nonzero == 0xFFFFFFFFu ? length - 1u : nonzero;
                if (erased >= length) erased = length;
                func_08C74B68(game, digits, 0u, erased, 0u);
            }
        }
        if (word(game, negative) != 0u) {
            u32 data = word(game, digits);
            if (s32_at(game, data - 4u) >= 0) {
                func_08C75524(game, digits);  // unshare the string
                data = word(game, digits);
            }
            if (s8_at(game, data) != '0') {
                if (s32_at(game, data - 4u) >= 0) func_08C75524(game, digits);
                func_08C74FAC(game, digits, 0u, 0u, 1u, 0x2Du);  // insert '-' in front
                put(game, word(game, digits) - 4u, 0xFFFFFFFFu);
            }
        }
        bool grouping_matches = true;
        if (word(game, word(game, groups) - 0xCu) != 0u) {
            push_back_r2282(game.rt, game.ctx, groups, word(game, word(game, point_found) != 0u ? digits_before_point : count));
            grouping_matches = func_08B60568(game, word(game, facet + 0x08u), word(game, facet + 0x0Cu), groups) != 0u;
        }
        // After a decimal point there must be exactly the locale's number of fraction digits.
        if (word(game, point_found) != 0u && s32_at(game, facet + 0x2Cu) > 0 && word(game, facet + 0x2Cu) != word(game, count)) valid = false;
        if (!grouping_matches) valid = false;
    }

    if (valid) {
        func_08C766E8(game, word(game, frame.at(0x60u)), digits);  // swap
    } else {
        const u32 state = word(game, frame.at(0x5Cu));
        put(game, state, word(game, state) | 4u);
    }
    if (!differ_r2282(game.rt, game.ctx, first, last)) {
        const u32 state = word(game, frame.at(0x5Cu));
        put(game, state, word(game, state) | 2u);  // eofbit
    }

    put(game, frame.at(0x0Cu), first.buffer);
    put(game, frame.at(0x10u), first.cached);
    func_08C757D8(game, digits);
    func_08C757D8(game, groups);
    put(game, frame.at(0x6Cu), word(game, frame.at(0x10u)));
    put(game, frame.at(0x68u), word(game, frame.at(0x0Cu)));
    return pair(word(game, frame.at(0x68u)), word(game, frame.at(0x6Cu)));
}

} // namespace gt::game
