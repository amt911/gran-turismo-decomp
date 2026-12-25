// Structured rewrites of functions from 089868A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089868A8 {

using namespace gt::game::structured;

namespace {

// Appends one character to the string at `text` (the data pointer; size, capacity and reference count sit before the data).
static void append_zr925(Runtime &rt, AllegrexContext &ctx, u32 text, u32 character) {
    u32 data = word(rt, text);
    u32 size = word(rt, data - 12u);
    const u32 new_size = size + 1u;
    if (word(rt, data - 8u) < new_size || s32_at(rt, data - 4u) > 0) {
        call(rt, ctx, 0x08B864ECu, {text, new_size, data});
        data = word(rt, text);
        size = word(rt, data - 12u);
    }
    put8(rt, data + size, character);
    data = word(rt, text);
    put(rt, data - 12u, new_size);
    put(rt, data - 4u, 0u);
    put8(rt, data + new_size, u8_at(rt, 0x08CB7430u));
}

static bool is_digit_zr925(u32 character) { return character - '0' < 10u; }

static bool is_letter_zr925(u32 character) { return character - 'A' < 26u || character - 'a' < 26u; }

static bool is_hex_digit_zr925(u32 character) {
    return character - 'A' < 6u || is_digit_zr925(character) || character - 'a' < 6u;
}

} // namespace

// Reads the next token of `stream` into the string `text` and returns its kind: -1 end of input, 0x100 name (or '...'),
// 0x101 number, 0x102 "..." string, otherwise the single character read.
void func_089868A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    constexpr u32 end_of_input = 0xFFFFFFFFu;
    GuestFrame frame(ctx, 0x30u);
    const auto read = [&] { return call(rt, ctx, 0x089865DCu, {stream}); };
    const auto read_raw = [&] { return call(rt, ctx, 0x089EC9C8u, {stream}); };
    const auto unread = [&](u32 character) { call(rt, ctx, 0x089EC958u, {stream, character}); };
    const auto append = [&](u32 character) { append_zr925(rt, ctx, text, character); };
    const auto assign_single = [&](u32 character) {
        const u32 length = word(rt, word(rt, text) - 12u);
        call(rt, ctx, 0x08BEFC38u, {text, 0u, length, 1u, character});
    };

    u32 current;
    do {
        current = read();
    } while (current == ' ' || current == '\f' || current == '\n' || current == '\r' || current == '\t' || current == '\v');
    if (current == end_of_input) {
        give(ctx, end_of_input);
        return;
    }
    call(rt, ctx, 0x08B8634Cu, {text, 0u, word(rt, word(rt, text) - 12u), 0u});

    // A name.
    if (is_letter_zr925(current) || current == '_') {
        do {
            append(current);
            current = read();
        } while (current != end_of_input && (is_digit_zr925(current) || is_letter_zr925(current) || current == '_'));
        unread(current);
        give(ctx, 0x100u);
        return;
    }
    // A single-quoted name.
    if (current == '\'') {
        for (;;) {
            const u32 next = read_raw();
            if (next == end_of_input) {
                give(ctx, end_of_input);
                return;
            }
            if (next == '\'') break;
            append(next);
        }
        give(ctx, 0x100u);
        return;
    }

    // A sign belongs to a number only when a digit or a point follows it.
    if (current == '-' || current == '+') {
        append(current);
        current = read();
        if (!is_digit_zr925(current) && current != '.') {
            unread(current);
            if (s32_at(rt, word(rt, text) - 4u) >= 0) call(rt, ctx, 0x08B88FF8u, {text});
            current = static_cast<u32>(s8_at(rt, word(rt, text)));
        }
    }

    // Prefixed integers: 0x.., 0b.. and octal. Only the digits are kept.
    if (current == '0') {
        const u32 prefix = read();
        if (prefix == 'x' || prefix == 'X') {
            u32 digit = read();
            if (is_hex_digit_zr925(digit)) {
                do {
                    append(digit);
                    digit = read();
                } while (digit != end_of_input && is_hex_digit_zr925(digit));
                unread(digit);
                give(ctx, 0x101u);
                return;
            }
            unread(digit);
            unread(prefix);
        } else if (prefix == 'b' || prefix == 'B') {
            u32 digit = read();
            if (digit - '0' < 2u) {
                do {
                    append(digit);
                    digit = read();
                } while (digit != end_of_input && digit - '0' < 2u);
                unread(digit);
                give(ctx, 0x101u);
                return;
            }
            unread(digit);
            unread(prefix);
        } else if (prefix - '0' < 8u) {
            u32 digit = prefix;
            do {
                append(digit);
                digit = read();
            } while (digit != end_of_input && digit - '0' < 8u);
            unread(digit);
            give(ctx, 0x101u);
            return;
        } else {
            unread(prefix);
        }
    }

    // A decimal number: integer part and fraction, or a fraction that starts with the point.
    if (is_digit_zr925(current)) {
        do {
            append(current);
            current = read();
        } while (current != end_of_input && is_digit_zr925(current));
        if (current == '.') {
            current = read();
            if (is_digit_zr925(current)) {
                append('.');
                do {
                    append(current);
                    current = read();
                } while (current != end_of_input && is_digit_zr925(current));
            }
        }
    } else if (current == '.') {
        u32 digit = read();
        if (!is_digit_zr925(digit)) {
            unread(digit);
            assign_single('.');
            give(ctx, current);
            return;
        }
        append('.');
        do {
            append(digit);
            digit = read();
        } while (digit != end_of_input && is_digit_zr925(digit));
        current = digit;
    } else if (current == '"') {
        // A double-quoted string with C escapes.
        for (;;) {
            u32 next = read_raw();
            if (next == end_of_input) {
                give(ctx, end_of_input);
                return;
            }
            if (next == '"') break;
            if (next == '\\') {
                next = read_raw();
                switch (next) {
                case 'a': next = 7u; break;
                case 'b': next = 8u; break;
                case 'f': next = 12u; break;
                case 'n': next = 10u; break;
                case 'r': next = 13u; break;
                case 't': next = 9u; break;
                case 'v': next = 11u; break;
                default:
                    if (next == end_of_input) {
                        give(ctx, end_of_input);
                        return;
                    }
                    break;
                }
            }
            if (next != 0u) append(next);
        }
        give(ctx, 0x102u);
        return;
    } else {
        assign_single(static_cast<u32>(static_cast<s32>(static_cast<s8>(current))));
        give(ctx, current);
        return;
    }

    // The exponent, kept only when digits follow; otherwise everything read for it goes back to the stream.
    if (current != 'e' && current != 'E') {
        unread(current);
        give(ctx, 0x101u);
        return;
    }
    const u32 marker = current;
    u32 digit = read();
    if (digit == '+' || digit == '-') {
        const u32 sign = digit;
        digit = read();
        if (!is_digit_zr925(digit)) {
            unread(digit);
            unread(sign);
            unread(marker);
            give(ctx, 0x101u);
            return;
        }
        append(marker);
        append(sign);
    } else if (!is_digit_zr925(digit)) {
        unread(digit);
        unread(marker);
        give(ctx, 0x101u);
        return;
    } else {
        append(marker);
    }
    do {
        append(digit);
        digit = read();
    } while (digit != end_of_input && is_digit_zr925(digit));
    unread(digit);
    give(ctx, 0x101u);
}

} // namespace st_089868A8
} // namespace gt::game

GT_DECOMP(0x089868A8u, gt::game::st_089868A8::func_089868A8, gt::ReturnKind::Word);
