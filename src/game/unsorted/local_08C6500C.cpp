// Functions that share the helpers of this file.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static u32 make_room_675(Game &game, u32 slot) {
    const u32 text = word(game, slot);
    const u32 grown = word(game, text - 0xCu) + 1u;
    if (word(game, text - 8u) < grown || s32_at(game, text - 4u) > 0) func_08C75840(game, slot, grown);
    return grown;
}
static void store_last_675(Game &game, u32 slot, u32 character, u32 grown) {
    const u32 old_text = word(game, slot);
    put8(game, old_text + word(game, old_text - 0xCu), character);
    const u32 text = word(game, slot);
    put(game, text - 4u, 0u);
    put(game, text - 0xCu, grown);
    put8(game, text + grown, u8_at(game, 0x08CDBE28u));
}
static void release_string_675(Game &game, u32 text) {
    const u32 header = text - 0xCu;
    if (header == 0x08D77498u) return;
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08C74884(game, header);
}

} // namespace

// money_put of a digit string: writes the amount at t0 to the stream buffer iterator a1 using the locale of the ios a2 (fill
// character a3): grouping, decimal point, symbol, sign and padding. Returns the updated iterator (buffer, failed byte).
GT_FUNCTION(0x08C6500Cu, func_08C6500C, DoubleWord, (Game &game, u32, u32 iterator, u32 ios, u32 fill, u32 digits_string)) {
    const u32 fill_character = static_cast<u32>(static_cast<s8>(fill));
    VariableFrame frame(game, 0xA0u);
    const Frame slots(game, 0u);
    const SavedAndReloaded saved(game, slots, {{31u, 0x94u}, {30u, 0x90u}, {21u, 0x84u}, {20u, 0x80u}, {19u, 0x7Cu},
                                                {18u, 0x78u}, {17u, 0x74u}, {23u, 0x8Cu}, {22u, 0x88u}, {16u, 0x70u}});
    const u32 number = frame.at(8u);   // string: the grouped amount with its decimal point
    const u32 output = frame.at(0xCu);  // string: the whole formatted field
    const u32 result_failed = frame.at(0x14u);
    const u32 locale = ios + 0x6Cu;

    const u32 buffer = word(game, iterator);
    u32 failed = u8_at(game, iterator + 4u);
    put(game, frame.at(0x4Cu), ios);
    put(game, frame.at(0x50u), fill_character);
    put(game, frame.at(0x20u), buffer);
    put8(game, frame.at(0x24u), failed);
    const u32 ctype_value = func_08B64C80(game, locale);
    put(game, frame.at(0x48u), ctype_value);
    const u32 index = func_08B5C2B0(game, 0x08D77490u);
    const u32 ios_loaded = word(game, frame.at(0x4Cu));
    const u32 cache_slot = word(game, word(game, ios_loaded + 0x6Cu) + 0xCu) + index * 4u;
    u32 punct = word(game, cache_slot);
    if (punct == 0u) {  // build the money punctuation cache and install it
        const u32 made = func_08B62344(game, 0x44u);
        put(game, made, 0x08CDBAC8u);
        put(game, made + 4u, 0u);
        put(game, made + 8u, 0u);
        put(game, made + 0xCu, 0u);
        put8(game, made + 0x10u, 0u);
        put8(game, made + 0x11u, 0u);
        put8(game, made + 0x12u, 0u);
        for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, made + offset, 0u);
        put8(game, made + 0x43u, 0u);
        func_08C6304C(game, made, locale);
        func_08B5C2F8(game, word(game, locale), made, index);
        punct = word(game, cache_slot);
    }

    u32 digits = word(game, digits_string);
    const u32 atoms = punct + 0x38u;  // '-' and '0'
    put(game, frame.at(0x44u), atoms);
    const bool negative = s8_at(game, digits) == s8_at(game, atoms);
    const u32 length_field = digits - 0xCu;
    u32 sign;
    u32 sign_length;
    if (negative) {
        const u32 pattern = word(game, punct + 0x34u);
        put_unaligned(game, frame.at(2u), pattern);
        sign = word(game, punct + 0x24u);
        put(game, frame.at(0x40u), sign);
        if (word(game, length_field) != 0u) ++digits;
        sign_length = word(game, punct + 0x28u);
        put(game, frame.at(0x3Cu), sign_length);
    } else {
        const u32 pattern = word(game, punct + 0x30u);
        put_unaligned(game, frame.at(2u), pattern);
        sign = word(game, punct + 0x1Cu);
        put(game, frame.at(0x40u), sign);
        sign_length = word(game, punct + 0x20u);
        put(game, frame.at(0x3Cu), sign_length);
    }

    const u32 end = digits + word(game, length_field);
    const u32 ctype = word(game, frame.at(0x48u));
    u32 count = 0u;
    if (digits < end) {
        const u32 table = word(game, ctype + 0x18u);
        if ((s8_at(game, table + u8_at(game, digits)) & 4) != 0) {
            u32 cursor = digits + 1u;
            while (cursor != end && (s8_at(game, table + u8_at(game, cursor)) & 4) != 0) ++cursor;
            count = cursor - digits;
        }
    }

    if (count != 0u) {
        put(game, number, 0x08D774A4u);
        func_08C75840(game, number, count * 2u);
        const s32 fraction = s32_at(game, punct + 0x2Cu);
        s32 whole = signed_of(count - static_cast<u32>(fraction));
        if (whole > 0) {
            const u32 grouping_length = word(game, punct + 0xCu);
            if (fraction < 0) whole = signed_of(count);
            if (grouping_length != 0u) {
                const u32 grouped = frame.alloca_bytes(count * 2u, 0x1Eu, 4u);
                const u32 separator = static_cast<u32>(s8_at(game, punct + 0x12u));
                const u32 grouped_end = func_08C5942C(game, grouped, separator, word(game, punct + 8u), grouping_length,
                                                      digits, digits + static_cast<u32>(whole));
                func_08C74DD8(game, number, grouped, grouped_end - grouped);
            } else {
                func_08C74DD8(game, number, digits, static_cast<u32>(whole));
            }
        }
        if (s32_at(game, punct + 0x2Cu) > 0) {
            const u32 point = static_cast<u32>(s8_at(game, punct + 0x11u));
            put(game, frame.at(0x34u), point);
            const u32 grown = make_room_675(game, number);
            store_last_675(game, number, word(game, frame.at(0x34u)), grown);
            if (whole < 0) {  // fewer digits than decimals: pad with zeros
                const u32 zero = static_cast<u32>(s8_at(game, word(game, frame.at(0x44u)) + 1u));
                func_08C7598C(game, number, 0u - static_cast<u32>(whole), zero);
                func_08C75AF8(game, number, digits, count);
            } else {
                func_08C75AF8(game, number, digits + static_cast<u32>(whole), word(game, punct + 0x2Cu));
            }
        }

        const u32 ios_flags = word(game, frame.at(0x4Cu));
        const u32 flags = word(game, ios_flags + 0xCu);
        const u32 adjust = flags & 0xB0u;
        u32 total = word(game, frame.at(0x3Cu)) + word(game, word(game, number) - 0xCu);
        if ((flags & 0x200u) != 0u) total += word(game, punct + 0x18u);
        put(game, frame.at(0x30u), adjust);
        put(game, output, 0x08D774A4u);
        func_08C75840(game, output, total * 2u);

        const u32 width = word(game, word(game, frame.at(0x4Cu)) + 8u);
        const bool internal = word(game, frame.at(0x30u)) == 0x10u && total < width;
        put(game, frame.at(0x38u), internal ? 1u : 0u);
        for (u32 i = 0u; i < 4u; ++i) {
            switch (s8_at(game, frame.at(2u + i))) {
            case 0:  // none
                if (word(game, frame.at(0x38u)) != 0u) {
                    func_08C7598C(game, output, width - total, word(game, frame.at(0x50u)));
                }
                break;
            case 1:  // space
                if (word(game, frame.at(0x38u)) != 0u) {
                    func_08C7598C(game, output, width - total, word(game, frame.at(0x50u)));
                } else {
                    const u32 character = word(game, frame.at(0x50u));
                    const u32 grown = make_room_675(game, output);
                    store_last_675(game, output, character, grown);
                }
                break;
            case 2:  // currency symbol
                if ((word(game, word(game, frame.at(0x4Cu)) + 0xCu) & 0x200u) != 0u) {
                    func_08C75AF8(game, output, word(game, punct + 0x14u), word(game, punct + 0x18u));
                }
                break;
            case 3:  // first character of the sign
                if (word(game, frame.at(0x3Cu)) != 0u) {
                    const u32 character = static_cast<u32>(s8_at(game, word(game, frame.at(0x40u))));
                    const u32 grown = make_room_675(game, output);
                    store_last_675(game, output, character, grown);
                }
                break;
            case 4:  // value
                func_08C75D90(game, output, number);
                break;
            default:
                break;
            }
        }
        const u32 final_sign_length = word(game, frame.at(0x3Cu));
        if (final_sign_length >= 2u) {
            func_08C75AF8(game, output, word(game, frame.at(0x40u)) + 1u, final_sign_length - 1u);
        }

        u32 text = word(game, output);
        u32 length = word(game, text - 0xCu);
        if (length < width) {
            const u32 adjust_now = word(game, frame.at(0x30u));
            if (adjust_now == 0x20u) {
                func_08C7598C(game, output, width - length, word(game, frame.at(0x50u)));
            } else {
                func_08C74FAC(game, output, 0u, 0u, width - length, word(game, frame.at(0x50u)));
            }
            text = word(game, output);
            length = width;
        }

        failed = u8_at(game, frame.at(0x24u));
        const u32 buffer_now = word(game, frame.at(0x20u));
        if (failed == 0u) {
            const u32 written = call_virtual(game, buffer_now, 0x30u, {buffer_now, text, length}).v0;
            text = word(game, output);
            if (written != length) failed = 1u;
        }
        put(game, frame.at(0x20u), buffer_now);
        put8(game, frame.at(0x24u), failed);
        put8(game, frame.at(0x1Cu), failed);
        put(game, frame.at(0x18u), buffer_now);
        release_string_675(game, text);
        release_string_675(game, word(game, number));
    }

    const u32 final_failed = u8_at(game, frame.at(0x24u));
    const u32 final_ios = word(game, frame.at(0x4Cu));
    const u32 final_buffer = word(game, frame.at(0x20u));
    put8(game, result_failed, final_failed);
    put(game, final_ios + 8u, 0u);  // width(0)
    return pair(final_buffer, word(game, result_failed));
}

} // namespace gt::game
