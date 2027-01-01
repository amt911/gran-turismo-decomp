// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A9.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyText = &g_empty_string_table;
constexpr u32 kEmptyString = &g_empty_string_sentinel;
constexpr u32 kTypeLetters = text_08CB2FFC;
constexpr s32 kStar = 0x2A;

bool is_space(s32 c) { return c == 0x0C || c == 0x20 || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B; }
bool is_digit(s32 c) { return static_cast<u32>(c - 0x30) < 0x0Au; }

// Returns the character c (already read at cursor), or the first one after the spaces it starts, and steps past it.
s32 next_token(Game &game, u32 &cursor, s32 c) {
    if (is_space(c)) {
        do {
            ++cursor;
            c = s8_at(game, cursor);
        } while (is_space(c));
    }
    ++cursor;
    return c;
}

// Appends the character to the string held at `slot`, growing or unsharing it first.
void push_char(Game &game, u32 slot, s32 c) {
    const u32 text = word(game, slot);
    const u32 length = word(game, text - 0xCu);
    const u32 wanted = length + 1u;
    u32 position;
    if (word(game, text - 8u) < wanted || static_cast<s32>(word(game, text - 4u)) > 0) {
        reserve_byte_string_capacity(game, slot, wanted);
        const u32 moved = word(game, slot);
        position = moved + word(game, moved - 0xCu);
    } else {
        position = text + length;
    }
    put8(game, position, static_cast<u32>(c));
    const u32 current = word(game, slot);
    put(game, current - 4u, 0u);
    put(game, current - 0xCu, wanted);
    put8(game, current + wanted, 0u);
}

// Drops the reference of the string at `text`, unless it is the shared empty one.
void release_text(Game &game, u32 text) {
    if (text - 0xCu == kEmptyString) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, text - 0xCu);
}

// Reads the digits starting with `digit` into a temporary string, converts it into the word at `store` and returns that word.
// `end` receives the character that follows the number.
u32 read_number(Game &game, u32 &cursor, s32 digit, u32 scratch, s32 &end, u32 store) {
    put(game, scratch, kEmptyText);
    s32 c = digit;
    for (;;) {
        push_char(game, scratch, c);
        const s32 next = s8_at(game, cursor);
        if (next == 0) {
            c = 0;
            break;
        }
        c = next_token(game, cursor, next);
        if (c == 0 || !is_digit(c)) break;
    }
    end = c;
    const u32 number = func_08B77BFC(game, word(game, scratch));
    put(game, store, number);
    release_text(game, word(game, scratch));
    return word(game, store);
}

// The object of the holder, reported when there is none.
u32 held_object(Game &game, u32 holder) {
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

// Fetches element `index` of the held container into `slot`.
void element_at(Game &game, u32 holder, u32 slot, u32 index) {
    const u32 object = held_object(game, holder);
    call_virtual(game, object, 0x84u, {slot, object, index});
}

void pack_typed(Game &game, s32 type_char, u32 slot, u32 out_string) {
    append_packed_value(game, static_cast<u32>(type_char), slot, out_string);
    gt_core_holder_destroy(game, slot);
}

void pack_bytes(Game &game, u32 reversed, u32 slot, u32 width, u32 out_string) {
    append_object_bytes(game, reversed, slot, width, out_string);
    gt_core_holder_destroy(game, slot);
}

} // namespace

// Packs the elements of the container held at `holder` into a string as the format text at *format says, and stores it in `out`
// as a value of type 0x10. A format token is [u|U] letter [* [count]].
GT_FUNCTION(0x08AA7464u, pack_values_by_format, Void, (Game &game, u32 out, Ptr<Object_08A984F8_2> format, Ptr<Object_08AA7464_2> holder)) {
    u32 cursor = format->cursor;
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, out_string, 0x1Cu);  // the packed text
    const u32 scratch = frame.at(0x20u);     // the number being read
    put(game, frame.at(0x3Cu), out);
    out_string = kEmptyText;

    const u32 object = held_object(game, holder);
    const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
    u32 index = 0u;
    s32 pending = 0;  // a token character an earlier path already read (0: read the next one from the text)

    // Every remaining element as its type letter says.
    const auto pack_rest_typed = [&](s32 type_char, s32 end) -> s32 {
        for (;;) {
            const u32 at = index;
            ++index;
            element_at(game, holder, address_of(local_14), at);
            pack_typed(game, type_char, address_of(local_14), address_of(out_string));
            if (!(index < count)) return end;
        }
    };
    // Up to the count at 0x38 of them.
    const auto pack_typed_run = [&](s32 type_char, s32 end) -> s32 {
        u32 done = 0u;
        for (;;) {
            const u32 at = index;
            ++index;
            ++done;
            element_at(game, holder, address_of(local_18), at);
            pack_typed(game, type_char, address_of(local_18), address_of(out_string));
            if (!(index < count) || !(done < word(game, frame.at(0x38u)))) return end;
        }
    };
    // Every remaining element as raw bytes.
    const auto pack_rest_bytes = [&](u32 reversed, s32 end) -> s32 {
        for (;;) {
            const u32 at = index;
            ++index;
            element_at(game, holder, address_of(local_8), at);
            pack_bytes(game, reversed, address_of(local_8), local_34, address_of(out_string));
            if (!(index < count)) return end;
        }
    };
    // Up to the count at 0x30 of them.
    const auto pack_bytes_run = [&](u32 reversed, s32 end) -> s32 {
        u32 done = 0u;
        for (;;) {
            const u32 at = index;
            ++index;
            ++done;
            element_at(game, holder, address_of(local_C), at);
            pack_bytes(game, reversed, address_of(local_C), local_34, address_of(out_string));
            if (!(index < count) || !(done < local_30)) return end;
        }
    };
    // One element at the current index, packed as its type letter says.
    const auto pack_one_typed = [&](s32 type_char) {
        const u32 at = index;
        ++index;
        element_at(game, holder, address_of(local_10), at);
        pack_typed(game, type_char, address_of(local_10), address_of(out_string));
    };
    // One element at the current index, packed as raw bytes.
    const auto pack_one_bytes = [&](u32 reversed) {
        const u32 at = index;
        ++index;
        element_at(game, holder, address_of(local_4), at);
        pack_bytes(game, reversed, address_of(local_4), local_34, address_of(out_string));
    };

    // The original enters the token loop directly and checks the element count only at its tail, so an empty container still
    // parses one token - and packs its element 0.
    for (bool after_a_token = false;; after_a_token = true) {
        if (after_a_token && !(index < count)) break;
        s32 type_char;
        if (pending != 0) {
            type_char = pending;
        } else {
            s32 c = *Ptr<s8>{cursor};
            if (c == 0) break;
            c = next_token(game, cursor, c);
            if (c == 0) break;
            type_char = c;
        }

        // `u`/`U`: the raw form's byte order, before a type letter.
        s32 u_flag = 0;
        if (type_char == 0x75 || type_char == 0x55) {
            u_flag = type_char;
            const s32 after = *Ptr<s8>{cursor};
            type_char = after == 0 ? 0 : next_token(game, cursor, after);
        }
        const u32 reversed = u_flag == 0x75 ? 1u : 0u;

        if (find_char_in_string(game, kTypeLetters, static_cast<u32>(type_char)) == 0u) {
            // No type letter: a token without a `u` packs nothing.
            if (u_flag == 0) {
                pending = 0;
                continue;
            }
            local_34 = 0xFFFFFFFFu;  // -1: the value's own size
            s32 end = type_char;
            if (is_digit(type_char)) read_number(game, cursor, type_char, scratch, end, address_of(local_34));
            if (end != kStar) {
                pack_one_bytes(reversed);
                pending = end;
                continue;
            }
            // `<u-form>*`: every remaining element when no number follows, else that many of them.
            s32 next = *Ptr<s8>{cursor};
            if (next == 0) {
                pending = pack_rest_bytes(reversed, 0);
                continue;
            }
            next = next_token(game, cursor, next);
            if (!is_digit(next)) {
                pending = pack_rest_bytes(reversed, next);
                continue;
            }
            s32 end_of_count = next;
            const u32 elements = read_number(game, cursor, next, scratch, end_of_count, address_of(local_30));
            pending = elements == 0u ? end_of_count : pack_bytes_run(reversed, end_of_count);
            continue;
        }

        // A type letter: the character behind it picks the form.
        s32 next = *Ptr<s8>{cursor};
        if (next == 0) {
            pack_one_typed(type_char);
            pending = 0;
            continue;
        }
        next = next_token(game, cursor, next);
        if (next != kStar) {
            pack_one_typed(type_char);
            pending = next;
            continue;
        }
        // `<type>*`: every remaining element, or the number of them read behind the `*`.
        s32 count_char = *Ptr<s8>{cursor};
        if (count_char == 0) {
            pending = pack_rest_typed(type_char, 0);
            continue;
        }
        count_char = next_token(game, cursor, count_char);
        if (!is_digit(count_char)) {
            pending = pack_rest_typed(type_char, count_char);
            continue;
        }
        s32 end_of_count = count_char;
        const u32 elements = read_number(game, cursor, count_char, scratch, end_of_count, frame.at(0x38u));
        pending = elements == 0u ? end_of_count : pack_typed_run(type_char, end_of_count);
    }

    // The packed text becomes a value of type 0x10, then its reference is dropped.
    const Ptr<u8> text = out_string;
    make_holder_from_source(game, word(game, frame.at(0x3Cu)), text, word(game, text - 0xCu), 0x10u);
    release_text(game, out_string);
}

} // namespace gt::game
