// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Formats a value from the source cursor into the formatter's output object and returns the source word and flag.
u64 format_value(Game &game, u32 source, u32 out, u32 separator_arg, u32 cursor_source) {
    const u32 separator = static_cast<u32>(static_cast<s32>(static_cast<s8>(separator_arg)));
    Frame frame(game, 0xA0u);
    Game &entry_game = game;
    SavedAndReloaded saved(entry_game.rt, entry_game.ctx, frame,
                           {{31, 0x94u}, {30, 0x90u}, {23, 0x8Cu}, {22, 0x88u}, {21, 0x84u},
                            {20, 0x80u}, {19, 0x7Cu}, {18, 0x78u}, {17, 0x74u}, {16, 0x70u}});
    const u32 fp = frame.at(0u);
    const auto at = [&](u32 offset) { return fp + offset; };
    put(game, at(0x4Cu), out);
    put(game, at(0x20u), word(game, source));
    const u32 source_flag = u8_at(game, source + 4u);
    put(game, at(0x50u), separator);
    put8(game, at(0x24u), source_flag);

    const u32 sentry = get_entry_for_locale_id(game, out + 0x6Cu);
    put(game, at(0x48u), sentry);
    const u32 index = LocaleId_index_of(game, &g_money_parse_facet);
    const u32 out_for_slots = word(game, at(0x4Cu));
    const u32 slots = word(game, word(game, out_for_slots + 0x6Cu) + 0xCu) + (index << 2u);
    u32 entry = word(game, slots);
    if (entry == 0u) {
        const u32 created = static_cast<u32>(operator_new(game, 0x44u));
        put(game, created + 0x00u, methods_08CDBAB8);
        put(game, created + 0x04u, 0u);
        put(game, created + 0x08u, 0u);
        put(game, created + 0x0Cu, 0u);
        put8(game, created + 0x10u, 0u);
        put8(game, created + 0x11u, 0u);
        put8(game, created + 0x12u, 0u);
        put(game, created + 0x14u, 0u);
        put(game, created + 0x18u, 0u);
        put(game, created + 0x1Cu, 0u);
        put(game, created + 0x20u, 0u);
        put(game, created + 0x24u, 0u);
        put(game, created + 0x28u, 0u);
        put(game, created + 0x2Cu, 0u);
        put(game, created + 0x30u, 0u);
        put(game, created + 0x34u, 0u);
        put8(game, created + 0x43u, 0u);
        (void)fill_from_locale(game, created, out + 0x6Cu);
        install_slot_entry(game, word(game, out + 0x6Cu), created, index);
        entry = word(game, slots);
    }
    put(game, at(0x44u), entry + 0x38u);
    u32 cursor = word(game, cursor_source);
    const u32 length_at = cursor - 0xCu;
    u32 code_word;
    if (s8_at(game, cursor) == s8_at(game, entry + 0x38u)) {
        code_word = word(game, entry + 0x34u);
        put_unaligned(game, at(2u), code_word);
        put(game, at(0x40u), word(game, entry + 0x24u));
        if (word(game, length_at) != 0u) ++cursor;
        put(game, at(0x3Cu), word(game, entry + 0x28u));
    } else {
        code_word = word(game, entry + 0x30u);
        put_unaligned(game, at(2u), code_word);
        put(game, at(0x40u), word(game, entry + 0x1Cu));
        put(game, at(0x3Cu), word(game, entry + 0x20u));
    }
    const u32 end = cursor + word(game, length_at);
    const auto finish = [&]() -> u64 {
        const u32 flag_byte = u8_at(game, at(0x24u));
        const u32 out_ptr = word(game, at(0x4Cu));
        const u32 source_now = word(game, at(0x20u));
        put8(game, at(0x14u), flag_byte);
        put(game, out_ptr + 8u, 0u);
        return pair(source_now, word(game, at(0x14u)));
    };
    const u32 sentry_now = word(game, at(0x48u));
    if (cursor >= end) return finish();

    const u32 classes = word(game, sentry_now + 0x18u);
    if ((u8_at(game, classes + u8_at(game, cursor)) & 4u) == 0u) return finish();
    u32 scan = cursor + 1u;
    u32 count = scan - cursor;
    if (end != scan) {
        for (;;) {
            if (end == scan) {
                count = scan - cursor;
                break;
            }
            if ((u8_at(game, classes + u8_at(game, scan)) & 4u) == 0u) {
                count = scan - cursor;
                break;
            }
            ++scan;
        }
    }
    put(game, at(8u), table_shared_empty_string);
    const u32 twice = count << 1u;
    (void)reserve_string_capacity_2(game, at(8u), twice);
    u32 limit = word(game, entry + 0x2Cu);
    s32 remaining = static_cast<s32>(count) - static_cast<s32>(limit);
    const u32 filter = remaining > 0 ? word(game, entry + 0xCu) : 0u;
    Frame temporary_frame(game, remaining > 0 && filter != 0u ? (twice + 0x1Eu) & 0xFFFFFFF0u : 0u);
    {
        if (remaining > 0) {
            if (static_cast<s32>(limit) < 0) remaining = static_cast<s32>(count);
            if (filter == 0u) {
                (void)assign_characters(game, at(8u), cursor, static_cast<u32>(remaining));
            } else {
                const u32 temporary = temporary_frame.at(0u);
                const u32 written = insert_digit_separators(game, temporary, static_cast<u32>(s8_at(game, entry + 0x12u)),
                                                  word(game, entry + 8u), filter, cursor,
                                                  cursor + static_cast<u32>(remaining));
                (void)assign_characters(game, at(8u), temporary, written - temporary);
            }
            limit = word(game, entry + 0x2Cu);
        }
        if (static_cast<s32>(limit) > 0) {
            const u32 padding = static_cast<u32>(s8_at(game, entry + 0x11u));
            put(game, at(0x34u), padding);
            u32 buffer = word(game, at(8u));
            const u32 needed = word(game, buffer - 0xCu) + 1u;
            if (word(game, buffer - 8u) < needed || static_cast<s32>(word(game, buffer - 4u)) > 0)
                (void)reserve_string_capacity_2(game, at(8u), needed);
            buffer = word(game, at(8u));
            put8(game, buffer + word(game, buffer - 0xCu), word(game, at(0x34u)));
            put(game, buffer - 4u, 0u);
            put(game, buffer - 0xCu, needed);
            put8(game, buffer + needed, g_text_terminator);
            if (remaining < 0) {
                const u32 tail = word(game, at(0x44u));
                (void)func_08C7598C(game, at(8u), 0u - static_cast<u32>(remaining),
                                    static_cast<u32>(s8_at(game, tail + 1u)));
                (void)func_08C75AF8(game, at(8u), cursor, count);
            } else {
                (void)func_08C75AF8(game, at(8u), cursor + static_cast<u32>(remaining),
                                    word(game, entry + 0x2Cu));
            }
        }
    }

    const u32 out_now = word(game, at(0x4Cu));
    const u32 out_flags = word(game, out_now + 0xCu);
    const u32 buffer1_length = word(game, word(game, at(8u)) - 0xCu);
    const u32 width_now = word(game, at(0x3Cu));
    const u32 low_flags = out_flags & 0xB0u;
    put(game, at(0x30u), low_flags);
    u32 total = width_now + buffer1_length;
    if ((out_flags & 0x200u) != 0u) total += word(game, entry + 0x18u);
    put(game, at(0xCu), table_shared_empty_string);
    (void)reserve_string_capacity_2(game, at(0xCu), total << 1u);
    const u32 out_after = word(game, at(0x4Cu));
    const u32 flags_after = word(game, at(0x30u));
    const u32 target = word(game, out_after + 8u);
    const bool fill = flags_after == 0x10u && total < target;
    put(game, at(0x38u), fill ? 1u : 0u);
    const auto pad_first = [&]() {
        (void)func_08C7598C(game, at(0xCu), target - total, word(game, at(0x50u)));
    };
    const auto append_to_second = [&](u32 byte) {
        u32 buffer = word(game, at(0xCu));
        const u32 needed = word(game, buffer - 0xCu) + 1u;
        if (word(game, buffer - 8u) < needed || static_cast<s32>(word(game, buffer - 4u)) > 0)
            (void)reserve_string_capacity_2(game, at(0xCu), needed);
        buffer = word(game, at(0xCu));
        put8(game, buffer + word(game, buffer - 0xCu), byte);
        put(game, buffer - 4u, 0u);
        put(game, buffer - 0xCu, needed);
        put8(game, buffer + needed, g_text_terminator);
    };
    for (u32 position = 0u; position != 4u; ++position) {
        const s32 code = s8_at(game, at(2u + position));
        if (static_cast<u32>(code) >= 5u) continue;
        switch (code) {
        case 0:
            if (word(game, at(0x38u)) != 0u) pad_first();
            break;
        case 1:
            if (word(game, at(0x38u)) != 0u) pad_first();
            else append_to_second(word(game, at(0x50u)));
            break;
        case 2:
            if ((word(game, word(game, at(0x4Cu)) + 0xCu) & 0x200u) != 0u)
                (void)func_08C75AF8(game, at(0xCu), word(game, entry + 0x14u), word(game, entry + 0x18u));
            break;
        case 3:
            if (word(game, at(0x3Cu)) != 0u) {
                const u32 pointer = word(game, at(0x40u));
                append_to_second(static_cast<u32>(s8_at(game, pointer)));
            }
            break;
        default:
            (void)append_string_object(game, at(0xCu), at(8u));
            break;
        }
    }
    const u32 width = word(game, at(0x3Cu));
    if (width >= 2u)
        (void)func_08C75AF8(game, at(0xCu), word(game, at(0x40u)) + 1u, width - 1u);
    u32 length_c = word(game, word(game, at(0xCu)) - 0xCu);
    if (length_c < target) {
        const u32 low_now = word(game, at(0x30u));
        if (low_now == 0x20u)
            (void)func_08C7598C(game, at(0xCu), target - length_c, word(game, at(0x50u)));
        else
            (void)func_08C74FAC(game, at(0xCu), 0u, 0u, target - length_c, word(game, at(0x50u)));
        length_c = target;
    }
    const u32 second_for_call = word(game, at(0xCu));
    const u32 flag_now = u8_at(game, at(0x24u));
    const u32 source_value = word(game, at(0x20u));
    u32 mismatch = flag_now;
    u32 second_buffer = second_for_call;
    if (flag_now == 0u) {
        const u32 compared =
            call_virtual(game, source_value, 0x30u, {source_value, second_for_call, length_c}).v0;
        second_buffer = word(game, at(0xCu));
        mismatch = compared != length_c ? 1u : 0u;
    }
    put(game, at(0x20u), source_value);
    put8(game, at(0x24u), mismatch);
    put8(game, at(0x1Cu), mismatch);
    put(game, at(0x18u), source_value);
    if (second_buffer - 0xCu != &g_empty_string_rep) {
        if (static_cast<s32>(exchange_and_add(game, second_buffer - 4u, 0xFFFFFFFFu)) <= 0)
            func_08C74884(game, second_buffer - 0xCu);
    }
    const u32 first_buffer = word(game, at(8u));
    if (first_buffer - 0xCu != &g_empty_string_rep) {
        if (static_cast<s32>(exchange_and_add(game, first_buffer - 4u, 0xFFFFFFFFu)) <= 0)
            func_08C74884(game, first_buffer - 0xCu);
    }
    return finish();
}

} // namespace

// Formats the source value into the output object with the fixed formatter and returns the source word and flag.
GT_FUNCTION(0x08C65724u, format_money_value, DoubleWord, (Game &game, Ptr<Object_08C593D8>, Ptr<Object_08C65724_1> source, Ptr<Object_08C6500C_2> out, u32 separator,
                                                      Ptr<Object_08C6500C_4> cursor_source)) {
    return format_value(game, source, out, separator, cursor_source);
}

} // namespace gt::game
