// Functions that share the helpers of this file.
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

u32 checked(Game &game, u32 object, u32 message) {
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

u32 call_virtual_v1(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    u32 answer = 0u;
    u32 method_address = 0u;
    low_word_before(game, word(game, object)); answer = word(game, object);
    method_address = word(game, answer + slot);
    return call_address(game, method_address, arguments).v0;
}

} // namespace

//REG HOT116(0x08A4AFB4u, pdistd_ReadFile, Word);
// set_normalized_directory_path(target, source): a path normaliser over the libstdc++ strings: `source` (a holder of a string pointer) is trimmed
// of leading and trailing white space (form feed, space, line feed, carriage return, tab, vertical tab), copied
// (construct_string_from_begin_end range constructor into frame +4) with every '\' replaced by '/' (replace_chars_in_range with the two characters
// in frame +3 / +2), given a trailing '/' when it is longer than one character and lacks it (reserve_byte_string_capacity reserves; the
// representation's count and length words are written by hand), then assigned to the string at target + 4 (resize_byte_string_fill(string,
// length, 0), gt_libc_memmove copies the characters). The copy-on-write strings are made unique with String_leak_hard where
// their count word is not negative; the temporary is released (exchange_and_add / String_free_block unless the empty rep 0x08D74FD0).
GT_FUNCTION(0x08AA3F44u, set_normalized_directory_path, Void, (Game &game, Ptr<Object_08AA3F44> target, Ptr<Object_08A5CC14> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_2, 2u);
    const auto is_space = [](u32 c) { return c == 0xCu || c == 0x20u || c == 0xAu || c == 0xDu || c == 9u || c == 0xBu; };
    GT_LOCAL(u32, temp, 4u);
    const Ptr<Object_08AA3F44_begin> begin = holder->begin;
    const u32 length = word(game, begin - 0xCu);
    const u32 end = begin + length;
    Ptr<Object_08AA3F44_begin> start = begin;
    if (is_space(static_cast<u32>(static_cast<s32>(static_cast<s8>(begin->character))))) {
        if (begin != end) {
            u32 scan = begin + 1u;
            for (;;) {
                start = pointer_cast<Object_08AA3F44_begin>(Ptr<u8>(scan));
                if (!is_space(static_cast<u32>(static_cast<s32>(static_cast<s8>(*Ptr<u8>{scan}))))) break;
                if (scan == end) break;
                ++scan;
            }
        }
    }
    u32 stop = end;
    if (end != start) {
        const u32 total = end - start;
        u32 seen = 0u;
        for (;;) {
            const u32 last = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, stop - 1u))));
            ++seen;
            const u32 before = stop - 1u;
            if (!is_space(last)) break;
            if (total == seen) break;
            stop = before;
        }
    }
    construct_string_from_begin_end(game, pointer_cast<Object_08C309B4>(&temp), address_of(start->character), stop, frame.at(1u));
    u32 text = temp;
    Ptr<s8> kept = text;
    if (signed_of(word(game, text - 4u)) >= 0) {
        String_leak_hard(game, &temp);
        text = temp;
        kept = text;
        if (signed_of(word(game, text - 4u)) >= 0) {
            String_leak_hard(game, &temp);
            text = temp;
        }
    }
    put8(game, frame.at(3u), 0x5Cu);
    local_2 = 0x2Fu;
    replace_chars_in_range(game, kept, text + word(game, text - 0xCu), frame.at(3u), &local_2);
    text = temp;
    u32 size = word(game, text - 0xCu);
    if (!(signed_of(size) < 2)) {
        u32 last = size - 1u;
        if (signed_of(word(game, text - 0xCu + 8u)) >= 0) {
            String_leak_hard(game, &temp);
            text = temp;
        }
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, text + last)))) != 0x2Fu) {
            size = word(game, text - 0xCu);
            const u32 grown = size + 1u;
            bool reserve = word(game, text - 0xCu + 4u) < grown;
            if (!reserve && signed_of(word(game, text - 0xCu + 8u)) > 0) reserve = true;
            if (reserve) {
                reserve_byte_string_capacity(game, &temp, grown);
                text = temp;
            }
            put8(game, text + word(game, text - 0xCu), 0x2Fu);
            const Ptr<u8> current = temp;
            put(game, current - 4u, 0u);
            put(game, current - 0xCu, grown);
            current[grown] = 0u;
            text = temp;
        }
    }
    const Ptr<Object_08AA3F44_destination> destination = address_of(target->f4);
    resize_byte_string_fill(game, pointer_cast<u32>(destination), word(game, text - 0xCu), 0u);
    text = temp;
    Ptr<u8> source_begin = text;
    if (signed_of(word(game, text - 4u)) >= 0) {
        String_leak_hard(game, &temp);
        text = temp;
        source_begin = text;
        if (signed_of(word(game, text - 4u)) >= 0) {
            String_leak_hard(game, &temp);
            text = temp;
        }
    }
    Ptr<u8> destination_text = destination->text;
    const u32 source_end = text + word(game, text - 0xCu);
    if (signed_of(word(game, destination_text - 4u)) >= 0) {
        String_leak_hard(game, pointer_cast<u32>(destination));
        destination_text = destination->text;
    }
    gt_libc_memmove(game, destination_text, source_begin, source_end - source_begin);
    release_string(game, address_of(temp), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
}

//REG HOT116(0x08AAADC8u, serialize_to_stream, Word);
// build_keyed_string_from_holder(target, key, holder): builds a string in frame +0x1C and assigns it to `target` (StringObject_make(target, string)). A
// frame string from the literal 0x08CB3CF4 (String_from_text) and split_string(frame +0x18, key, string) give an object whose
// table (+0x14, begin +0x14, end +0x18, 4-byte entries; each use checked against 0x08CB3C64 / 0x08CB3CF8 / 0x08CB3D04)
// supplies the first entry's virtual slot 0xC(string, entry) fill of the result string. For index i = 1 .. count - 1: entry
// i is copied (convert_to_string, frame +0x20); a second frame string from the literal 0x08CB3D00 with
// split_string(frame +0x24, entry, string) gives another table; the first entry's virtual slot 0x3C picks a position j in the
// holder's own table, whose entry's slot 0xC fills a frame string that append_byte_string_in_place appends to the result; and when that second
// table has at least 2 entries its second entry's slot 0xC fills one more string that is appended. Every string is
// released (exchange_and_add / String_free_block unless the empty rep 0x08D74FD0), the value objects destroyed. Returns `target`.
GT_FUNCTION(0x08AB398Cu, build_keyed_string_from_holder, Void, (Game &game, u32 target, Ptr<Object_08A6BFFC> key, Ptr<Object_08AB398C_2> holder)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_18, 0x18u);
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    constexpr u32 kRelease = 0x08B8542Cu;
    constexpr u32 kNullFirst = text_08CB3C64;
    constexpr u32 kNullHolder = text_08CB3D04;
    put(game, frame.at(0x30u), target);
    GT_LOCAL(Object_08A6F4D8_2, first_string, 0x14u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&first_string), table_keyed_string_text, frame.at(6u));
    split_string(game, &local_18, key, &first_string);
    release_string(game, address_of(first_string), kEmptyRep, kRelease, frame.at(4u));
    GT_LOCAL(Object_08B89054, result, 0x1Cu);
    GT_LOCAL(u32, entry_copy, 0x20u);
    const u32 second_object = frame.at(0x24u);
    Ptr<Object_08AB398C_object> object = local_18;
    Ptr<Object_08AB398C_first> first = checked(game, word(game, object->first_entry), kNullFirst);
    call_virtual_v1(game, first, 0xCu, {address_of(result), first});
    for (s32 index = 1;; ++index) {
        Ptr<Object_08AB398C_table> table = checked(game, local_18, kNullHolder);
        const s32 count = signed_of(table->f18 - table->begin) >> 2;
        if (!(index < count)) break;
        object = local_18;
        convert_to_string(game, &entry_copy, object->first_entry + static_cast<u32>(index) * 4u);
        Ptr<Object_08A6BFFC> entry = checked(game, entry_copy, text_08CB3CF8);
        GT_LOCAL(Object_08A6F4D8_2, literal, 0x10u);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&literal), table_keyed_string_literal, frame.at(5u));
        split_string(game, second_object, entry, &literal);
        release_string(game, address_of(literal), kEmptyRep, kRelease, frame.at(3u));
        object = word(game, second_object);
        entry = checked(game, word(game, object->first_entry), kNullFirst);
        const s32 position = signed_of(call_virtual(game, entry, 0x3Cu, {entry}).v0);
        table = checked(game, holder->table, kNullHolder);
        const s32 holder_count = signed_of(table->f18 - table->begin) >> 2;
        if (position < holder_count) {
            const Ptr<Object_08AB398C_other> other = holder->table;
            entry = checked(game, other->entries[position], kNullFirst);
            GT_LOCAL(Object_08B89054_1, piece, 0xCu);
            call_virtual(game, entry, 0xCu, {address_of(piece), entry});
            append_byte_string_in_place(game, &result, &piece);
            release_string(game, address_of(piece), kEmptyRep, kRelease, frame.at(2u));
        }
        table = checked(game, word(game, second_object), kNullHolder);
        const u32 second_count = (table->f18 - table->begin) >> 2;
        if (!(second_count < 2u)) {
            object = word(game, second_object);
            entry = checked(game, object->first_entry->f4, kNullFirst);
            GT_LOCAL(Object_08B89054_1, piece, 8u);
            call_virtual(game, entry, 0xCu, {address_of(piece), entry});
            append_byte_string_in_place(game, &result, &piece);
            release_string(game, address_of(piece), kEmptyRep, kRelease, frame.at(1u));
        }
        gt_core_holder_destroy(game, second_object);
        gt_core_holder_destroy(game, &entry_copy);
    }
    StringObject_make(game, word(game, frame.at(0x30u)), pointer_cast<u32>(&result));
    release_string(game, address_of(result), kEmptyRep, kRelease, frame.at(0u));
    gt_core_holder_destroy(game, &local_18);
}

} // namespace gt::game
