// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

static u32 make_room_675(Game &game, u32 slot) {
    const u32 text = word(game, slot);
    const u32 grown = word(game, text - 0xCu) + 1u;
    if (word(game, text - 8u) < grown || s32_at(game, text - 4u) > 0) reserve_string_capacity_2(game, slot, grown);
    return grown;
}
static void store_last_675(Game &game, u32 slot, u32 character, u32 grown) {
    const u32 old_text = word(game, slot);
    put8(game, old_text + word(game, old_text - 0xCu), character);
    const u32 text = word(game, slot);
    put(game, text - 4u, 0u);
    put(game, text - 0xCu, grown);
    put8(game, text + grown, g_text_terminator);
}
static void release_string_675(Game &game, u32 text) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_rep) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08C74884(game, header);
}

} // namespace

// money_put of a digit string: writes the amount at t0 to the stream buffer iterator a1 using the locale of the ios a2 (fill
// character a3): grouping, decimal point, symbol, sign and padding. Returns the updated iterator (buffer, failed byte).
GT_FUNCTION(0x08C6500Cu, put_money_digits, DoubleWord, (Game &game, Ptr<Object_08C593D8>, Ptr<Object_08C6500C_1> iterator, Ptr<Object_08C6500C_2> ios, u32 fill, Ptr<Object_08C6500C_4> digits_string)) {
    const u32 fill_character = static_cast<u32>(static_cast<s8>(fill));
    VariableFrame frame(game, 0xA0u);
    const Frame slots(game, 0u);
    const SavedAndReloaded saved(game, slots, {{31u, 0x94u}, {30u, 0x90u}, {21u, 0x84u}, {20u, 0x80u}, {19u, 0x7Cu},
                                                {18u, 0x78u}, {17u, 0x74u}, {23u, 0x8Cu}, {22u, 0x88u}, {16u, 0x70u}});
    const u32 number = frame.at(8u);   // string: the grouped amount with its decimal point
    const u32 output = frame.at(0xCu);  // string: the whole formatted field
    const u32 result_failed = frame.at(0x14u);
    const Ptr<Object_08B64C80> locale = address_of(ios->locale);

    const u32 buffer = iterator->buffer;
    u32 failed = iterator->failed;
    put(game, frame.at(0x4Cu), ios);
    put(game, frame.at(0x50u), fill_character);
    put(game, frame.at(0x20u), buffer);
    put8(game, frame.at(0x24u), failed);
    const u32 ctype_value = get_entry_for_locale_id(game, locale);
    put(game, frame.at(0x48u), ctype_value);
    const u32 index = LocaleId_index_of(game, &g_money_format_facet);
    const Ptr<Object_08C6500C_ios_loaded> ios_loaded = word(game, frame.at(0x4Cu));
    const Ptr<Object_08C6500C_cache_slot> cache_slot = ios_loaded->cache_slot_table->fC + index * 4u;
    Ptr<Object_08C6500C_punct> punct = cache_slot->punct;
    if (punct == 0u) {  // build the money punctuation cache and install it
        const Ptr<Object_08C5905C> made = operator_new(game, 0x44u);
        made->method_table = methods_08CDBAC8;
        made->f4 = 0u;
        made->f8 = 0u;
        made->fC = 0u;
        made->f10 = 0u;
        made->f11 = 0u;
        made->f12 = 0u;
        for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, made + offset, 0u);
        made->f43 = 0u;
        {
            const OnException unfinished([&] { delete_unfinished(game, made); });
            func_08C6304C(game, made, locale);
        }
        install_slot_entry(game, pointer_cast<Object_08B5C2F8>(locale->descriptor), pointer_cast<Object_08B5C2F8_1>(made), index);
        punct = cache_slot->punct;
    }

    u32 digits = digits_string->digits;
    const Ptr<s8> atoms = address_of(punct->atoms);  // '-' and '0'
    put(game, frame.at(0x44u), atoms);
    const bool negative = s8(*Ptr<u8>{digits}) == *atoms;
    const Ptr<u32> length_field = digits - 0xCu;
    u32 sign;
    u32 sign_length;
    if (negative) {
        const u32 pattern = punct->second_pattern;
        put_unaligned(game, frame.at(2u), pattern);
        sign = punct->f24;
        put(game, frame.at(0x40u), sign);
        if (*length_field != 0u) ++digits;
        sign_length = punct->second_sign_length;
        put(game, frame.at(0x3Cu), sign_length);
    } else {
        const u32 pattern = punct->first_pattern;
        put_unaligned(game, frame.at(2u), pattern);
        sign = punct->first_sign;
        put(game, frame.at(0x40u), sign);
        sign_length = punct->f20;
        put(game, frame.at(0x3Cu), sign_length);
    }

    const u32 end = digits + *length_field;
    const Ptr<Object_08C6500C_ctype> ctype = word(game, frame.at(0x48u));
    u32 count = 0u;
    if (digits < end) {
        const u32 table = ctype->f18;
        if ((s8_at(game, table + *Ptr<u8>{digits}) & 4) != 0) {
            u32 cursor = digits + 1u;
            while (cursor != end && (s8_at(game, table + *Ptr<u8>{cursor}) & 4) != 0) ++cursor;
            count = cursor - digits;
        }
    }

    if (count != 0u) {
        put(game, number, table_shared_empty_string);
        const OnException release_number([&] { release_string_675(game, word(game, number)); });
        reserve_string_capacity_2(game, number, count * 2u);
        const s32 fraction = signed_of(punct->fraction);
        s32 whole = signed_of(count - static_cast<u32>(fraction));
        if (whole > 0) {
            const u32 grouping_length = punct->grouping_length;
            if (fraction < 0) whole = signed_of(count);
            if (grouping_length != 0u) {
                const Ptr<u8> grouped = frame.alloca_bytes(count * 2u, 0x1Eu, 4u);
                const u32 separator = static_cast<u32>(punct->separator);
                const u32 grouped_end = insert_digit_separators(game, grouped, separator, punct->f8, grouping_length, digits, digits + static_cast<u32>(whole));
                assign_characters(game, number, grouped, grouped_end - grouped);
            } else {
                assign_characters(game, number, digits, static_cast<u32>(whole));
            }
        }
        if (signed_of(punct->fraction) > 0) {
            const u32 point = static_cast<u32>(punct->f11);
            put(game, frame.at(0x34u), point);
            const u32 grown = make_room_675(game, number);
            store_last_675(game, number, word(game, frame.at(0x34u)), grown);
            if (whole < 0) {  // fewer digits than decimals: pad with zeros
                const u32 zero = static_cast<u32>(s8_at(game, word(game, frame.at(0x44u)) + 1u));
                func_08C7598C(game, number, 0u - static_cast<u32>(whole), zero);
                func_08C75AF8(game, number, digits, count);
            } else {
                func_08C75AF8(game, number, digits + static_cast<u32>(whole), punct->fraction);
            }
        }

        const Ptr<Object_08C6500C_ios_flags> ios_flags = word(game, frame.at(0x4Cu));
        const u32 flags = ios_flags->flags;
        const u32 adjust = flags & 0xB0u;
        u32 total = word(game, frame.at(0x3Cu)) + word(game, word(game, number) - 0xCu);
        if ((flags & 0x200u) != 0u) total += punct->f18;
        put(game, frame.at(0x30u), adjust);
        put(game, output, table_shared_empty_string);
        const OnException release_output([&] { release_string_675(game, word(game, output)); });
        reserve_string_capacity_2(game, output, total * 2u);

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
                    func_08C75AF8(game, output, punct->f14, punct->f18);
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
                append_string_object(game, output, number);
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
    const Ptr<Object_08C6500C_final_ios> final_ios = word(game, frame.at(0x4Cu));
    const u32 final_buffer = word(game, frame.at(0x20u));
    put8(game, result_failed, final_failed);
    final_ios->f8 = 0u;  // width(0)
    return pair(final_buffer, word(game, result_failed));
}

} // namespace gt::game
