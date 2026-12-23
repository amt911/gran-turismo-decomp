// Structured rewrites of functions from 08C64D48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C64D48 {

using namespace gt::game::structured;

namespace {

// The header of the shared empty string; its characters start 0xC further on.
static constexpr u32 empty_header_675 = 0x08D77498u;

// Drops one reference of the counted string with characters at `text`; `scratch` is the stack byte handed to the deallocator.
static void release_string_675(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == empty_header_675) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08C74884u, {header, scratch});
}

// First half of a push_back on the string at `slot`: unshares or grows it when needed and returns the new length.
static u32 make_room_675(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 text = word(rt, slot);
    const u32 grown = word(rt, text - 0xCu) + 1u;
    if (word(rt, text - 8u) < grown || s32_at(rt, text - 4u) > 0) call(rt, ctx, 0x08C75840u, {slot, grown});
    return grown;
}

// Second half: stores the character, marks the string unshared, sets its length and writes the terminator.
static void store_last_675(Runtime &rt, u32 slot, u32 character, u32 grown) {
    const u32 old_text = word(rt, slot);
    put8(rt, old_text + word(rt, old_text - 0xCu), character);
    const u32 text = word(rt, slot);
    put(rt, text - 4u, 0u);
    put(rt, text - 0xCu, grown);
    put8(rt, text + grown, u8_at(rt, 0x08CDBE28u));
}

} // namespace

// Has 0x08C637BC (flag a3 set) or 0x08C61C54 (clear) build a text from the word pairs at a1 and a2 (context t0, scratch t1), converts it
// through the character cache of t0's locale into a stack block, appends that to the string t2 and releases the text. Returns the helper's pair.
void func_08C64D48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_pair = argument(ctx, 1);
    const u32 second_pair = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 context = argument(ctx, 4);
    const u32 scratch = argument(ctx, 5);
    const u32 destination = argument(ctx, 6);
    GuestVarFrame frame(ctx, 0x190u);
    const u32 text_slot = frame.at(4u);
    const u32 first_copy = frame.at(0x18u);
    const u32 second_copy = frame.at(0x10u);

    const u32 first_high = word(rt, first_pair + 4u);
    const u32 first_low = word(rt, first_pair);
    const u32 second_low = word(rt, second_pair);
    const u32 second_high = word(rt, second_pair + 4u);
    put(rt, first_copy + 4u, first_high);
    put(rt, first_copy, first_low);
    put(rt, second_copy + 4u, second_high);
    put(rt, second_copy, second_low);

    const u32 cache = call(rt, ctx, 0x08B64C80u, {context + 0x6Cu});
    put(rt, text_slot, empty_header_675 + 0xCu);
    const u32 builder = flag != 0u ? 0x08C637BCu : 0x08C61C54u;
    const u64 answer = call_wide(rt, ctx, builder, {self, first_copy, second_copy, context, scratch, text_slot});
    u32 text = word(rt, text_slot);
    u32 answer_low = static_cast<u32>(answer);
    const u32 answer_high = static_cast<u32>(answer >> 32);

    const u32 length = word(rt, text - 0xCu);
    if (length != 0u) {
        const s32 state = s8_at(rt, cache + 0x1Cu);
        const u32 block = frame.alloca_bytes(length, 0x1Eu, 4u);
        const u32 text_end = text + length;
        if (state == 1) {
            call(rt, ctx, guest::memcpy, {block, text, text_end - text});
        } else {
            if (state == 0) {
                const u32 identity = frame.at(0x28u);
                const u32 table = cache + 0x1Du;
                for (u32 i = 0u; i < 0x100u; ++i) put8(rt, identity + i, i);
                call_virtual(rt, ctx, cache, 0x1Cu, {cache, identity, identity + 0x100u, table});
                put8(rt, cache + 0x1Cu, 1u);
                if (call(rt, ctx, guest::memcmp, {identity, table, 0x100u}) != 0u) put8(rt, cache + 0x1Cu, 2u);
            }
            call_virtual(rt, ctx, cache, 0x1Cu, {cache, text, text_end, block});
        }
        call(rt, ctx, 0x08C74DD8u, {destination, block, length});
        text = word(rt, text_slot);
    }

    release_string_675(rt, ctx, text, frame.base());
    give_pair(ctx, answer_low, answer_high);
}

// money_put of a digit string: writes the amount at t0 to the stream buffer iterator a1 using the locale of the ios a2 (fill
// character a3): grouping, decimal point, symbol, sign and padding. Returns the updated iterator (buffer, failed byte).
void func_08C6500C(Runtime &rt, AllegrexContext &ctx) {
    const u32 iterator = argument(ctx, 1);
    const u32 ios = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    const u32 digits_string = argument(ctx, 4);
    GuestVarFrame frame(ctx, 0xA0u);
    const u32 number = frame.at(8u);   // string: the grouped amount with its decimal point
    const u32 output = frame.at(0xCu);  // string: the whole formatted field
    const u32 result_failed = frame.at(0x14u);
    const u32 locale = ios + 0x6Cu;

    u32 buffer = word(rt, iterator);
    u32 failed = u8_at(rt, iterator + 4u);
    const u32 ctype = call(rt, ctx, 0x08B64C80u, {locale});
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77490u});
    const u32 cache_slot = word(rt, word(rt, ios + 0x6Cu) + 0xCu) + index * 4u;
    u32 punct = word(rt, cache_slot);
    if (punct == 0u) {  // build the money punctuation cache and install it
        const u32 made = call(rt, ctx, 0x08B62344u, {0x44u});
        put(rt, made, 0x08CDBAC8u);
        put(rt, made + 4u, 0u);
        put(rt, made + 8u, 0u);
        put(rt, made + 0xCu, 0u);
        put8(rt, made + 0x10u, 0u);
        put8(rt, made + 0x11u, 0u);
        put8(rt, made + 0x12u, 0u);
        for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(rt, made + offset, 0u);
        put8(rt, made + 0x43u, 0u);
        call(rt, ctx, 0x08C6304Cu, {made, locale});
        call(rt, ctx, 0x08B5C2F8u, {word(rt, locale), made, index});
        punct = word(rt, cache_slot);
    }

    u32 digits = word(rt, digits_string);
    const u32 atoms = punct + 0x38u;  // '-' and '0'
    const bool negative = s8_at(rt, digits) == s8_at(rt, atoms);
    const u32 pattern = word(rt, punct + (negative ? 0x34u : 0x30u));
    const u32 length_field = digits - 0xCu;
    u32 sign;
    u32 sign_length;
    if (negative) {
        sign = word(rt, punct + 0x24u);
        if (word(rt, length_field) != 0u) ++digits;
        sign_length = word(rt, punct + 0x28u);
    } else {
        sign = word(rt, punct + 0x1Cu);
        sign_length = word(rt, punct + 0x20u);
    }

    const u32 end = digits + word(rt, length_field);
    u32 count = 0u;
    if (digits < end) {
        const u32 table = word(rt, ctype + 0x18u);
        if ((s8_at(rt, table + u8_at(rt, digits)) & 4) != 0) {
            u32 cursor = digits + 1u;
            while (cursor != end && (s8_at(rt, table + u8_at(rt, cursor)) & 4) != 0) ++cursor;
            count = cursor - digits;
        }
    }

    if (count != 0u) {
        put(rt, number, empty_header_675 + 0xCu);
        call(rt, ctx, 0x08C75840u, {number, count * 2u});
        const s32 fraction = s32_at(rt, punct + 0x2Cu);
        s32 whole = signed_of(count - static_cast<u32>(fraction));
        if (whole > 0) {
            const u32 grouping_length = word(rt, punct + 0xCu);
            if (fraction < 0) whole = signed_of(count);
            if (grouping_length != 0u) {
                const u32 grouped = frame.alloca_bytes(count * 2u, 0x1Eu, 4u);
                const u32 separator = static_cast<u32>(s8_at(rt, punct + 0x12u));
                const u32 grouped_end = call(rt, ctx, 0x08C5942Cu,
                                             {grouped, separator, word(rt, punct + 8u), grouping_length, digits,
                                              digits + static_cast<u32>(whole)});
                call(rt, ctx, 0x08C74DD8u, {number, grouped, grouped_end - grouped});
            } else {
                call(rt, ctx, 0x08C74DD8u, {number, digits, static_cast<u32>(whole)});
            }
        }
        if (s32_at(rt, punct + 0x2Cu) > 0) {
            const u32 point = static_cast<u32>(s8_at(rt, punct + 0x11u));
            const u32 grown = make_room_675(rt, ctx, number);
            store_last_675(rt, number, point, grown);
            if (whole < 0) {  // fewer digits than decimals: pad with zeros
                const u32 zero = static_cast<u32>(s8_at(rt, atoms + 1u));
                call(rt, ctx, 0x08C7598Cu, {number, 0u - static_cast<u32>(whole), zero});
                call(rt, ctx, 0x08C75AF8u, {number, digits, count});
            } else {
                call(rt, ctx, 0x08C75AF8u, {number, digits + static_cast<u32>(whole), word(rt, punct + 0x2Cu)});
            }
        }

        const u32 flags = word(rt, ios + 0xCu);
        const u32 adjust = flags & 0xB0u;
        u32 total = sign_length + word(rt, word(rt, number) - 0xCu);
        if ((flags & 0x200u) != 0u) total += word(rt, punct + 0x18u);
        put(rt, output, empty_header_675 + 0xCu);
        call(rt, ctx, 0x08C75840u, {output, total * 2u});

        const u32 width = word(rt, ios + 8u);
        const bool internal = adjust == 0x10u && total < width;
        for (u32 i = 0u; i < 4u; ++i) {
            switch (bit_field(pattern, i * 8u, 8u)) {
            case 0u:  // none
                if (internal) call(rt, ctx, 0x08C7598Cu, {output, width - total, fill});
                break;
            case 1u:  // space
                if (internal) {
                    call(rt, ctx, 0x08C7598Cu, {output, width - total, fill});
                } else {
                    const u32 grown = make_room_675(rt, ctx, output);
                    store_last_675(rt, output, fill, grown);
                }
                break;
            case 2u:  // currency symbol
                if ((word(rt, ios + 0xCu) & 0x200u) != 0u) {
                    call(rt, ctx, 0x08C75AF8u, {output, word(rt, punct + 0x14u), word(rt, punct + 0x18u)});
                }
                break;
            case 3u:  // first character of the sign
                if (sign_length != 0u) {
                    const u32 character = static_cast<u32>(s8_at(rt, sign));
                    const u32 grown = make_room_675(rt, ctx, output);
                    store_last_675(rt, output, character, grown);
                }
                break;
            case 4u:  // value
                call(rt, ctx, 0x08C75D90u, {output, number});
                break;
            default:
                break;
            }
        }
        if (sign_length >= 2u) call(rt, ctx, 0x08C75AF8u, {output, sign + 1u, sign_length - 1u});

        u32 text = word(rt, output);
        u32 length = word(rt, text - 0xCu);
        if (length < width) {
            if (adjust == 0x20u) {
                call(rt, ctx, 0x08C7598Cu, {output, width - length, fill});
            } else {
                call(rt, ctx, 0x08C74FACu, {output, 0u, 0u, width - length, fill});
            }
            text = word(rt, output);
            length = width;
        }

        if (failed == 0u) {
            const u32 written = call_virtual(rt, ctx, buffer, 0x30u, {buffer, text, length});
            text = word(rt, output);
            if (written != length) failed = 1u;
        }
        release_string_675(rt, ctx, text, frame.at(1u));
        release_string_675(rt, ctx, word(rt, number), frame.at(0u));
    }

    put8(rt, result_failed, failed);
    put(rt, ios + 8u, 0u);  // width(0)
    give_pair(ctx, buffer, word(rt, result_failed));
}

// money_put::put for a digit string: copies the iterator at a1 and calls the international (flag byte a2 set, 0x08C6500C) or
// local (0x08C65724) formatter with ios a3, fill character t0 and digits t1. Returns the iterator it gives back.
void func_08C65E3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 ios = argument(ctx, 3);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 4)));
    const u32 digits = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const u32 result = frame.at(0u);
    const u32 iterator = frame.at(8u);

    const u32 failed = u8_at(rt, source + 4u);
    const u32 buffer = word(rt, source);
    put8(rt, iterator + 4u, failed);
    put(rt, iterator, buffer);
    const u32 formatter = flag != 0u ? 0x08C6500Cu : 0x08C65724u;
    const u64 written = call_wide(rt, ctx, formatter, {self, iterator, ios, fill, digits, digits, buffer, flag});

    put(rt, result, static_cast<u32>(written));
    put8(rt, result + 4u, static_cast<u32>(written >> 32));
    give_pair(ctx, word(rt, result), word(rt, result + 4u));
}

} // namespace st_08C64D48
} // namespace gt::game

GT_DECOMP(0x08C64D48u, gt::game::st_08C64D48::func_08C64D48, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C6500Cu, gt::game::st_08C64D48::func_08C6500C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C65E3Cu, gt::game::st_08C64D48::func_08C65E3C, gt::ReturnKind::DoubleWord);
