// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyStringData = &g_empty_string_table;
constexpr u32 kStringObject = &g_empty_string_sentinel;
constexpr u32 kTypeCharacters = text_08CB2FFC;

s32 signed_byte(Game &game, u32 address) { return s8_at(game, address); }

bool is_digit(s32 c) { return static_cast<u32>(c - 0x30) < 10u; }

bool is_blank(s32 c) {
    return c == 0xC || c == 0x20 || c == 0xA || c == 0xD || c == 0x9 || c == 0xB;
}

s32 read_after_blanks(Game &game, u32 &cursor) {
    s32 c = signed_byte(game, cursor);
    if (c == 0) return 0;
    cursor += 1u;
    while (is_blank(c)) {
        c = signed_byte(game, cursor);
        cursor += 1u;
    }
    return c;
}

void push_character(Game &game, u32 text_slot, s32 c) {
    u32 pointer = word(game, text_slot);
    const u32 base = pointer - 0xCu;
    const u32 length = word(game, base);
    const u32 capacity = word(game, base + 4u);
    const u32 new_length = length + 1u;
    if (capacity < new_length || signed_of(word(game, base + 8u)) > 0) {
        reserve_byte_string_capacity(game, text_slot, new_length);
        pointer = word(game, text_slot);
    }
    const u32 length_now = word(game, pointer - 0xCu);
    put8(game, pointer + length_now, static_cast<u32>(c));
    pointer = word(game, text_slot);
    put(game, pointer - 4u, 0u);
    put(game, pointer - 0xCu, new_length);
    put8(game, pointer + new_length, 0u);
}

s32 read_digits(Game &game, u32 &cursor, u32 text_slot, s32 first) {
    put(game, text_slot, kEmptyStringData);
    s32 c = first;
    for (;;) {
        push_character(game, text_slot, c);
        c = signed_byte(game, cursor);
        if (c == 0) return 0;
        cursor += 1u;
        while (is_blank(c)) {
            c = signed_byte(game, cursor);
            cursor += 1u;
        }
        if (c == 0 || !is_digit(c)) return c;
    }
}

u32 take_number(Game &game, u32 text_slot, u32 store_slot = 0u) {
    const u32 value = func_08B77BFC(game, word(game, text_slot));
    if (store_slot != 0u) put(game, store_slot, value);
    const u32 pointer = word(game, text_slot);
    const u32 base = pointer - 0xCu;
    if (base != kStringObject) {
        if (signed_of(exchange_and_add(game, pointer - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, base);
        }
    }
    return value;
}

void parse_one(Game &game, u32 flag, s32 type, u32 counter_address, u32 out) {
    append_value_by_format(game, flag != 0u ? 1u : 0u, static_cast<u32>(type), counter_address, out);
}

void parse_until_limit(Game &game, u32 flag, s32 type, u32 counter_address, u32 limit, u32 out) {
    do {
        parse_one(game, flag, type, counter_address, out);
    } while (word(game, counter_address) < limit);
}

void append_value(Game &game, u32 out, u32 counter_address, u32 limit, u32 element, u32 flag, u32 width,
                  u32 done_slot = 0u, u32 done_value = 0u) {
    const u32 holder = word(game, out);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 vector = holder + 0x14u;
    copy_bytes_to_new_buffer(game, element, flag, counter_address, limit, width);
    u32 slot = word(game, vector + 4u);
    if (slot == word(game, vector + 8u)) {
        insert_into_holder_vector(game, vector, word(game, holder + 0x18u), element);
    } else {
        if (slot != 0u) Holder_copy_3(game, slot, element);
        slot = word(game, vector + 4u);
        put(game, vector + 4u, slot + 4u);
    }
    if (done_slot != 0u) put(game, done_slot, done_value);
    gt_core_holder_destroy(game, element);
}

void parse_text(Game &game, Frame &frame, u32 out, u32 cursor_slot, u32 counts_slot) {
    const u32 counter_address = frame.at(0x10u);
    const u32 text_slot = frame.at(0x14u);

    hArray_new_object(game, out);

    u32 cursor = word(game, cursor_slot);

    u32 counts = word(game, counts_slot);
    if (counts == 0u) gt_core_null_object_check(game);
    const u32 head = call_virtual(game, counts, 0xDCu, {counts, 0u}).v0;
    put(game, counter_address, head);
    counts = word(game, counts_slot);
    if (counts == 0u) gt_core_null_object_check(game);
    const u32 tail = call_virtual(game, counts, 0xD8u, {counts}).v0;
    u32 current_count = word(game, counter_address);
    const u32 limit = tail + current_count;

    for (;;) {
        s32 c = read_after_blanks(game, cursor);
        if (c == 0) return;
        for (;;) {
            u32 flag = 0u;
            s32 letter = c;
            if (c == 0x75 || c == 0x55) {
                flag = static_cast<u32>(c);
                letter = read_after_blanks(game, cursor);
            }

            if (find_char_in_string(game, kTypeCharacters, static_cast<u32>(letter)) != 0u) {
                s32 following = read_after_blanks(game, cursor);
                u32 next = static_cast<u32>(following);
                if (following != 0x2A) {
                    parse_one(game, flag, letter, counter_address, out);
                } else {
                    const s32 first = read_after_blanks(game, cursor);
                    if (!is_digit(first)) {
                        parse_until_limit(game, flag, letter, counter_address, limit, out);
                        return;
                    }
                    next = static_cast<u32>(read_digits(game, cursor, text_slot, first));
                    const u32 count = take_number(game, text_slot);
                    if (count != 0u) {
                        u32 done = 0u;
                        do {
                            parse_one(game, flag, letter, counter_address, out);
                            done += 1u;
                            current_count = word(game, counter_address);
                            if (current_count >= limit) return;
                        } while (done < count);
                    }
                }
                current_count = word(game, counter_address);
                if (current_count >= limit) return;
                if (next == 0u) break;
                c = static_cast<s32>(next);
                continue;
            }

            if (flag == 0u || !is_digit(letter)) {
                if (current_count >= limit) return;
                break;
            }

            const s32 first = read_digits(game, cursor, text_slot, letter);
            u32 next = static_cast<u32>(first);
            const u32 width = take_number(game, text_slot);
            if (width == 0xFFFFFFFFu) {
                current_count = word(game, counter_address);
                if (current_count >= limit) return;
                break;
            }
            const u32 element = frame.at(0x04u);
            if (next != 0x2Au) {
                append_value(game, out, counter_address, limit, element, flag == 0x75u ? 1u : 0u, width);
            } else {
                s32 repeat = signed_byte(game, cursor);
                if (repeat == 0) {
                    do {
                        append_value(game, out, counter_address, limit, frame.at(0x08u),
                                     flag == 0x75u ? 1u : 0u, width);
                    } while (word(game, counter_address) < limit);
                    return;
                }
                cursor += 1u;
                while (is_blank(repeat)) repeat = signed_byte(game, cursor), cursor += 1u;
                if (!is_digit(repeat)) {
                    do {
                        append_value(game, out, counter_address, limit, frame.at(0x08u),
                                     flag == 0x75u ? 1u : 0u, width);
                    } while (word(game, counter_address) < limit);
                    return;
                }
                next = static_cast<u32>(read_digits(game, cursor, text_slot, repeat));
                const u32 count = take_number(game, text_slot, frame.at(0x24u));
                put(game, frame.at(0x20u), 0u);
                if (count != 0u) {
                    u32 done = 0u;
                    do {
                        append_value(game, out, counter_address, limit, frame.at(0x0Cu),
                                     flag == 0x75u ? 1u : 0u, width, frame.at(0x20u), done + 1u);
                        done += 1u;
                        current_count = word(game, counter_address);
                        if (current_count >= limit) return;
                    } while (done < count);
                }
            }
            current_count = word(game, counter_address);
            if (current_count >= limit) return;
            if (next == 0u) break;
            c = static_cast<s32>(next);
        }
    }
}

} // namespace

// Parses the text at the slots through a holder, filling the object's list up to its limit.
GT_FUNCTION(0x08AA8168u, parse_text_into_list, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A94FEC_2> cursor_slot, Ptr<Object_08AA8168_2> counts_slot)) {
    Frame frame(game, 0x60u);
    parse_text(game, frame, out, cursor_slot, counts_slot);
}

} // namespace gt::game
