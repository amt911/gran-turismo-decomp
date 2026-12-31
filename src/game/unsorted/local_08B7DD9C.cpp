// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// strtol / strtoul: skips spaces, reads a sign and a 0 / 0x prefix, then digits in `base` (0: guessed from the prefix).
// An overflow writes 34 to `errno_cell`; `end_cell`, when not null, gets where the number ends (`text` with no digits).
u32 convert_number(Game &game, u32 errno_cell, u32 text, u32 end_cell, u32 base, bool is_signed) {
    constexpr u32 kCharacterTypes = table_character_classes;
    const auto character = [&](u32 address) { return static_cast<u32>(s8_at(game, address)); };
    const auto kind = [&](u32 code) { return u8_at(game, kCharacterTypes + code); };

    u32 at = text;
    u32 current = character(at);
    while ((kind(current) & 8u) != 0u) {
        ++at;
        current = character(at);
    }
    u32 next = at + 1u;
    bool negative = false;
    if (current == 0x2Du) {
        negative = true;
        current = character(next);
        next = at + 2u;
    } else if (current == 0x2Bu) {
        current = character(next);
        next = at + 2u;
    }
    if (base == 0u || base == 16u) {
        bool prefixed = false;
        if (current == 0x30u) {
            const u32 letter = character(next);
            if (letter == 0x78u || letter == 0x58u) {
                current = character(next + 1u);
                base = 16u;
                next += 2u;
                prefixed = true;
            }
        }
        if (!prefixed && base == 0u) base = current == 0x30u ? 8u : 10u;
    }
    const u32 limit = is_signed ? (negative ? 0x80000000u : 0x7FFFFFFFu) : 0xFFFFFFFFu;
    const u32 cutoff = limit / base;
    const u32 last_digit = limit % base;
    u32 accumulator = 0u;
    s32 state = 0;  // 0: no digits yet, 1: some, -1: overflow
    for (;;) {
        const u32 type = kind(current);
        u32 digit;
        if ((type & 4u) != 0u) {
            digit = current - 0x30u;
        } else if ((type & 3u) != 0u) {
            digit = current - ((type & 1u) != 0u ? 0x37u : 0x57u);
        } else {
            break;
        }
        if (!(static_cast<s32>(digit) < static_cast<s32>(base))) break;
        if (state >= 0) {
            if (accumulator > cutoff || (accumulator == cutoff && static_cast<s32>(last_digit) < static_cast<s32>(digit))) {
                state = -1;
            } else {
                accumulator = accumulator * base + digit;
                state = 1;
            }
        }
        current = character(next);
        ++next;
    }
    u32 result;
    if (state < 0) {
        result = limit;
        put(game, errno_cell, 0x22u);
    } else {
        result = negative ? 0u - accumulator : accumulator;
    }
    if (end_cell != 0u) put(game, end_cell, state != 0 ? next - 1u : text);
    return result;
}

} // namespace

// Signed conversion of `text` in `base`; see convert_number.
GT_FUNCTION(0x08B7DD9Cu, parse_signed_integer, Word, (Game &game, Ptr<u32> errno_cell, Ptr<s8> text, Ptr<u32> end_cell, u32 base)) {
    return convert_number(game, errno_cell, text, end_cell, base, true);
}

// Unsigned conversion of `text` in `base`; see convert_number.
GT_FUNCTION(0x08B7E314u, parse_unsigned_integer, Word, (Game &game, Ptr<u32> errno_cell, Ptr<s8> text, Ptr<u32> end_cell, u32 base)) {
    return convert_number(game, errno_cell, text, end_cell, base, false);
}

} // namespace gt::game
