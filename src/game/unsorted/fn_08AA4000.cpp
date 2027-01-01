// Functions from 08AA4000 on, in address order.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// is_absolute_path(const char **path) -> whether the path is absolute: it starts with '/' or with a scheme
// (a letter, then letters and digits) followed by ":/".
GT_FUNCTION(0x08AA43CCu, is_absolute_path, Word, (Game &game, Ptr<u32> path)) {
    u32 at = *path;
    auto c = [&](Ptr<s8> p) { return static_cast<u32>(*p); };
    auto alpha = [](u32 ch) { return ch - 'A' < 26u || ch - 'a' < 26u; };
    u32 ch = c(at);
    if (ch == '/') {
        return 1u;
    }
    if (alpha(ch)) {
        do {
            ++at;
            ch = c(at);
        } while (alpha(ch) || ch - '0' < 10u);
    }
    return ch == ':' && c(at + 1u) == '/' ? 1u : 0u;
}

GT_FUNCTION(0x08AA45F8u, construct_fixed_string, Void, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = value;
        String_from_text(game, self, table_path_separator, slot);
    }
}

// 0x08AA462C: looks a string up through the vtable of the object at a1 (the word at -0xC); returns destination (= the first argument).
GT_FUNCTION(0x08AA462Cu, get_file_extension, Word, (Game &game, u32 result, Ptr<u32> text)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08838DA8_1> vt = *text;
    const u32 offset = word(game, vt - 0xCu);
    if (offset == 0u) {
        String_copy(game, result, text);
    } else {
        const u32 r = find_last_char_2(game, text, 0x2Eu, 0xFFFFFFFFu);
        if (r == 0xFFFFFFFFu) {
            String_copy(game, result, text);
        } else {
            const Ptr<Object_08838DA8_1> vt2 = *text;
            const u32 offset2 = word(game, vt2 - 0xCu);
            u32 destination = result;
            if (offset2 < r) {
                destination = pointer_cast<u32>(text_08CB2D84);
                func_08B5AEDC(game, text_08CB2D84);
            }
            construct_substring(game, destination, pointer_cast<Object_08B8D8B4_1>(text), r, 0xFFFFFFFFu);
        }
    }
    return result;
}

// remove_file_extension(string *out, const string *name) -> out: name without its extension (up to the last '.',
// find_last_char_2 / construct_substring), or name itself.
GT_FUNCTION(0x08AA46C4u, remove_file_extension, Void, (Game &game, u32 out, Ptr<u32> name)) {
    GT_FRAME(0x10u);
    if (word(game, *name - 12u) != 0u) {
        if (const u32 dot = find_last_char_2(game, name, '.', 0xFFFFFFFFu); dot != 0xFFFFFFFFu) {
            (void)construct_substring(game, out, pointer_cast<Object_08B8D8B4_1>(name), 0u, dot);
            return;
        }
    }
    (void)String_copy(game, out, name);
}

// get_directory_part(string *out, const string *path) -> out: the directory part of path — up to its last '/',
// trailing slashes dropped, after any drive prefix ("C:"); the default 0x08CB2D9C ("." and its end) when
// there is no slash; an empty path is copied as is.
GT_FUNCTION(0x08AA4748u, get_directory_part, Void, (Game &game, u32 out, Ptr<u32> path)) {
    const Ptr<Object_08838DA8_1> text = *path;
    GT_FRAME(0x420u);
    if (word(game, text - 12u) == 0u) {
        (void)String_copy(game, out, path);
        return;
    }
    const u32 buffer = frame.at(1u);
    (void)libc_strcpy(game, buffer, text);
    const auto c = static_cast<u32>(s8_at(game, buffer));
    Ptr<Object_08AA4748_start> start = buffer;
    if ((c - 65u < 26u || c - 97u < 26u) && s8_at(game, buffer + 1u) == ':') start = frame.at(3u);
    if (u32 at = find_last_char_3(game, address_of(start->f0), '/'); at == 0u) {
        start->f1 = g_08CB2D9D;
        start->f0 = g_dot_string;
    } else if (*Ptr<s8>{at} != '/') {
        Ptr<s8>{at}[1u] = 0u;
    } else {
        do --at;
        while (*Ptr<s8>{at} == '/');
        Ptr<s8>{at}[1u] = 0u;
    }
    (void)String_from_text(game, out, buffer, frame.at(0u));
}

// source points at a pointer to an object: when its word at -0xC is 0 the call 0x08B88F44 is made and a0 is returned; otherwise a
// 0x2F-keyed length from 0x08B7C9E4 fills a scratch buffer through 0x08B7BB6C and 0x08B85EB8(a0, buffer, scratch). Returns a0.
GT_FUNCTION(0x08AA4850u, get_file_name, Void, (Game &game, u32 self, Ptr<u32> source)) {
    const Ptr<Object_08838DA8_1> owner = *source;
    GT_FRAME(0x420u);
    if (word(game, owner - 0xCu) == 0u) {
        {
            String_copy(game, self, source);
        }
        return;
    }
    const u32 length = find_last_char_3(game, pointer_cast<u8>(owner), 0x2Fu);
    GT_LOCAL(u8, buffer, 1u);
    libc_strcpy(game, address_of(buffer), length != 0u ? length + 1u : owner.address);
    String_from_text(game, self, &buffer, frame.at(0u));
}

// 0x08AA4C64 (a0 = output buffer, a1 = the path): copies an upper-cased "X:" drive prefix to the output, splits the rest on '/' into
// a vector of COW strings (0x08C00AD4 builds one from a range, 0x08B88F44 copy-constructs into the vector's end, 0x08C30AD0 grows it),
// then walks the pieces into a second vector: ".." (0x08CB2DFC) removes the last piece unless that is ".." or there is none (then it is
// kept), "." (0x08CB2D9C) is dropped unless the result is still empty, anything else is appended. The result string is "/" (when the
// path was absolute) + the pieces joined with "/" (0x08BEED1C appends a C string, 0x08B89054 a string) and 0x08B7BB6C copies it to the
// output. The temporaries are released (0x08B60804 decrements a COW reference, 0x08B8542C frees; the empty representation is
// 0x08D74FD0) and both vectors destroyed (0x08C2FBF8) and freed (0x08A5BC54). v0 = the last call's result, or the capacity in words.
GT_FUNCTION(0x08AA4C64u, normalize_path, Void, (Game &game, Ptr<Object_08AA4C64> out, Ptr<Object_08AA4C64_1> path)) {
    GT_FRAME(0x80u);
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    constexpr u32 kDotDot = text_08CB2DFC;
    constexpr u32 kDot = &g_dot_string;
    constexpr u32 kSlash = table_path_separator;
    const u32 vec_a = frame.at(0x28u);  // pieces: begin, end, capacity
    const u32 vec_b = frame.at(0x34u);  // the normalised pieces
    GT_LOCAL(u32, piece, 0x18u);  // a temporary string
    const u32 result = frame.at(0x1Cu);
    // the COW string release: a reference count in the representation that sits 0xC bytes before the data
    auto release_text = [&](Ptr<Object_08838DA8_1> data, u32 tag) {
        const u32 rep = data - 0xCu;
        if (rep == kEmptyRep) return;
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
        String_free_block(game, rep);
    };
    // vector<string>::push_back of the string object at `source`
    auto push_back = [&](Ptr<Object_08C30AD0> vector, Ptr<u32> source) {
        const u32 end = vector->end;
        if (end == vector->capacity) {
            insert_string(game, vector, end, source);
            return;
        }
        if (end != 0u) {
            String_copy(game, end, source);
            vector->end += 4u;
        } else {
            vector->end = 4u;
        }
    };
    put(game, frame.at(0x44u), out);
    put(game, frame.at(0x40u), path);
    {
        const u32 first = static_cast<u32>(path->first_character);
        const bool upper = (first - 0x41u) < 0x1Au;
        const bool lower = (first - 0x61u) < 0x1Au;
        if ((upper || lower) && static_cast<u32>(static_cast<s32>(static_cast<s8>(path->f1))) == 0x3Au) {
            out->first_character = static_cast<u8>(first - (lower ? 0x20u : 0u));
            put(game, frame.at(0x44u), out + 2u);
            put(game, frame.at(0x40u), path + 2u);
            out->f1 = path->f1;
        }
    }
    Ptr<Object_08AA4C64_cursor> cursor = word(game, frame.at(0x40u));
    for (u32 offset = 0x28u; offset <= 0x3Cu; offset += 4u) put(game, frame.at(offset), 0u);
    // split on '/'
    while (static_cast<u32>(cursor->f0[0u]) != 0u) {
        if (static_cast<u32>(cursor->f0[0u]) == 0x2Fu) {
            // a run of slashes: step past all of them
            for (;;) {
                const Ptr<Object_08AA4C64_cursor> next = cursor + 1u;
                const bool another = static_cast<u32>(static_cast<s32>(static_cast<s8>(cursor->next_char))) == 0x2Fu;
                cursor = next;
                if (!another) break;
            }
            continue;
        }
        // the scan starts one past the first character and stops at '/' or NUL
        u32 end = cursor + 1u;
        while (static_cast<u32>(s8_at(game, end)) != 0x2Fu && static_cast<u32>(s8_at(game, end)) != 0u) ++end;
        create_chars_from_bytes(game, pointer_cast<mBlob>(&piece), pointer_cast<u8>(cursor), end - cursor, frame.at(0xBu));
        push_back(vec_a, &piece);
        release_text(piece, frame.at(0xAu));
        cursor = end;
    }
    u32 index = 0;
    while (index < static_cast<u32>(static_cast<s32>(word(game, vec_a + 4u) - word(game, vec_a)) >> 2)) {
        const Ptr<Object_08AA4C64_element> element = word(game, vec_a) + (index << 2);
        GT_LOCAL(u32, length_slot, 0x20u);
        GT_LOCAL(u32, other_slot, 0x24u);
        // element == ".."?
        String_from_text(game, frame.at(0x14u), kDotDot, frame.at(9u));
        Ptr<Object_08838DA8_1> literal = word(game, frame.at(0x14u));
        u32 text_length = word(game, element->f0 - 0xCu);
        length_slot = text_length;
        u32 literal_length = word(game, literal - 0xCu);
        other_slot = literal_length;
        u32 difference = text_length - literal_length;
        u32 order = gt_libc_memcmp(game, element->f0, literal, literal_length < text_length ? literal_length : text_length);
        if (order != 0u) difference = order;
        release_text(literal, frame.at(8u));
        bool pop_done = false;
        if (difference == 0u) {
            const u32 kept_begin = word(game, vec_b);
            const u32 kept_end = word(game, vec_b + 4u);
            if (static_cast<u32>(static_cast<s32>(kept_end - kept_begin) >> 2) != 0u) {
                // the last kept piece == ".."?
                String_from_text(game, frame.at(0x10u), kDotDot, frame.at(7u));
                literal = word(game, frame.at(0x10u));
                literal_length = word(game, literal - 0xCu);
                other_slot = literal_length;
                const u32 last = word(game, kept_end - 4u);
                const u32 last_length = word(game, last - 0xCu);
                length_slot = last_length;
                difference = literal_length - last_length;
                order = gt_libc_memcmp(game, literal, word(game, kept_end - 4u), last_length < literal_length ? last_length : literal_length);
                if (order != 0u) difference = order;
                release_text(literal, frame.at(6u));
                if (difference != 0u) {
                    // pop the last kept piece; the end is read again after the calls
                    const u32 pop_end = word(game, vec_b + 4u);
                    put(game, vec_b + 4u, pop_end - 4u);
                    release_text(word(game, pop_end - 4u), frame.at(5u));
                    pop_done = true;
                }
            }
        }
        if (pop_done) {
            ++index;
            continue;
        }
        // element == "."? (the vector's begin is read again, before the call)
        const Ptr<Object_08AA4C64_current> current = word(game, vec_a) + (index << 2);
        String_from_text(game, frame.at(0xCu), kDot, frame.at(4u));
        literal = word(game, frame.at(0xCu));
        text_length = word(game, current->f0 - 0xCu);
        length_slot = text_length;
        literal_length = word(game, literal - 0xCu);
        other_slot = literal_length;
        difference = text_length - literal_length;
        order = gt_libc_memcmp(game, current->f0, literal, literal_length < text_length ? literal_length : text_length);
        if (order != 0u) difference = order;
        release_text(literal, frame.at(3u));
        if (difference == 0u && static_cast<u32>(static_cast<s32>(word(game, vec_b + 4u) - word(game, vec_b)) >> 2) != 0u) {
            ++index;
            continue;
        }
        push_back(vec_b, word(game, vec_a) + (index << 2));
        ++index;
    }
    put(game, result, kEmptyRep + 0xCu);
    const Ptr<s8> prefix = word(game, frame.at(0x40u));
    if (prefix != 0u && static_cast<u32>(*prefix) == 0x2Fu) String_append_text(game, result, kSlash, 1u);
    const u32 kept = static_cast<u32>(static_cast<s32>(word(game, vec_b + 4u) - word(game, vec_b)) >> 2);
    for (u32 i = 0; i < kept; ++i) {
        append_byte_string_in_place(game, result, word(game, vec_b) + (i << 2));
        if (i < kept - 1u) String_append_text(game, result, kSlash, 1u);
    }
    libc_strcpy(game, word(game, frame.at(0x44u)), word(game, result));
    release_text(word(game, result), frame.at(2u));
    release_string_range_2(game, word(game, vec_b), word(game, vec_b + 4u));
    {
        const u32 begin = word(game, vec_b);
        const u32 words = static_cast<u32>(static_cast<s32>(word(game, vec_b + 8u) - begin) >> 2);
        if (begin != 0u) free_memory(game, begin);
    }
    release_string_range_2(game, word(game, vec_a), word(game, vec_a + 4u));
    {
        const u32 begin = word(game, vec_a);
        const u32 words = static_cast<u32>(static_cast<s32>(word(game, vec_a + 8u) - begin) >> 2);
        if (begin != 0u) free_memory(game, begin);
    }
}

// Writes into the string `result` the path of `path_string` relative to the directory `base_string`: "../" for every component of the base
// below the common directory, then the rest of the path. An empty or non-absolute path is copied as it is.
GT_FUNCTION(0x08AA553Cu, make_relative_path, Void, (Game &game, u32 result, Ptr<Object_08AA553C_1> base_string, Ptr<u32> path_string)) {
    GT_FRAME(0xC20u);
    const u32 base = frame.at(1u);      // the canonical base
    const u32 path = frame.at(0x401u);  // the canonical path
    const u32 out = frame.at(0x801u);   // the answer under construction

    if (word(game, *path_string - 0xCu) == 0u || is_absolute_path(game, path_string) == 0u) {
        String_copy(game, result, path_string);
        return;
    }
    normalize_path(game, base, base_string->string);
    normalize_path(game, path, *path_string);

    // The answer is written at `write`; the string goes out through `finish` (a trailing '/' is dropped).
    Ptr<u8> write = out;
    const auto finish = [&]() {
        if (out < write && s8_at(game, write - 1u) == '/') --write;
        *write = 0u;
        String_from_text(game, result, out, frame.at(0u));
    };
    // The characters from `from` up to the end, appended to the answer.
    const auto append = [&](u32 from) {
        while (*Ptr<s8>{from} != 0) put8(game, write++, static_cast<u32>(s8_at(game, from++)));
    };

    if (s8_at(game, path) == 0) {
        put8(game, out, 0u);
        String_from_text(game, result, out, frame.at(0u));
        return;
    }
    if (s8_at(game, base) != s8_at(game, path) && s8_at(game, base) != 0) {
        append(path);
        finish();
        return;
    }

    u32 common = 0u;     // the index of the last '/' inside the common prefix
    Ptr<s8> base_at = base;  // where the scan of the base stopped
    Ptr<s8> path_at = path;  // where the scan of the path stopped
    bool base_ended = false;
    if (s8_at(game, base) == 0) {
        base_ended = true;  // an empty base: nothing in common
    } else {
        for (u32 index = 0u;; ++index) {
            if (s8_at(game, base + index) == '/') common = index;
            base_at = base + index + 1u;
            path_at = path + index + 1u;
            if (*base_at == 0) {
                base_ended = true;
                break;
            }
            if (*path_at == 0 || *path_at != *base_at) break;
        }
    }

    if (base_ended) {
        // The base is used up: what is left of the path, from its next '/'.
        const s32 next = *path_at;
        if (next == 0) {
            put8(game, write++, '.');
            append(path_at);
            finish();
            return;
        }
        u32 from = path_at;
        if (next != '/') from = path + common;
        if (base < base_at) ++from;
        append(from);
        finish();
        return;
    }

    if (static_cast<s32>(common) <= 0) {
        // No directory in common: the rest of the path from the first difference.
        append(path_at);
        finish();
        return;
    }

    // One "../" for every component of the base below the common directory.
    u32 scan = base_at;
    for (s32 character = *Ptr<s8>{scan}; character != 0; character = *Ptr<s8>{scan}) {
        ++scan;
        if (character == '/') continue;
        while (*Ptr<s8>{scan} != '/' && *Ptr<s8>{scan} != 0) ++scan;
        write[1u] = '.';
        write[2u] = '/';
        *write = '.';
        write += 3u;
    }
    if (out < write && s8_at(game, write - 1u) == '/') --write;
    if (*path_at != 0) append(path + common);
    finish();
}

// normalize_path_string(string *out, const string *path) -> out: path normalised by normalize_path through a local
// buffer; an empty path copied as is.
GT_FUNCTION(0x08AA58D4u, normalize_path_string, Void, (Game &game, u32 out, Ptr<u32> path)) {
    const Ptr<Object_08838DA8_1> text = *path;
    GT_FRAME(0x420u);
    GT_LOCAL(u8, local_1, 1u);
    if (word(game, text - 12u) == 0u) {
        (void)String_copy(game, out, path);
    } else {
        (void)normalize_path(game, pointer_cast<Object_08AA4C64>(&local_1), pointer_cast<Object_08AA4C64_1>(text));
        (void)String_from_text(game, out, &local_1, frame.at(0u));
    }
}

GT_FUNCTION(0x08AA593Cu, func_08AA593C, Void, (Game &)) {
}

// 0x08AA5DB4 (holder = object, value_word = value): the 16-bit value goes big-endian into a two-byte stack buffer (v1 = the value, v0 = its
// high byte before the call), and write_bytes_via_held_object(object, buffer, 2) runs.
GT_FUNCTION(0x08AA5DB4u, write_uint16, Void, (Game &game, Ptr<Object_08AA5D2C> holder, u32 value_word)) {
    GT_FRAME(0x20u);
    const u32 value = value_word & 0xFFFFu;
    put8(game, frame.at(0x1u), value >> 8);
    put8(game, frame.at(0x0u), value);
    write_bytes_via_held_object(game, holder, frame.at(0u), 0x2u);
}

// 0x08AA5E24 (a0 = an object, a1 unused, a2 = a low word, a3 = a high word): eight bytes are built on the stack — byte i is
// ((a3 << 1) << ((~8i) & 31)) | (a2 >> 8i), or a3 >> 8i when bit 0x20 of 8i is set (never for i < 8) — and handed to
// 0x08AA5D2C(object, bytes, 8). v0 = that call's result.
GT_FUNCTION(0x08AA5E24u, func_08AA5E24, Void, (Game &game, Ptr<Object_08AA5D2C> object, u32, u32 low, u32 high)) {
    GT_FRAME(0x20u);
    const u32 doubled = high << 1;
    for (u32 index = 0u; index < 8u; ++index) {
        const u32 shift = index * 8u;
        const u32 left = doubled << ((~shift) & 31u);
        u32 value = left | (low >> (shift & 31u));
        if ((shift & 0x20u) != 0u) value = high >> (shift & 31u);
        put8(game, frame.at(0u) + index, value);
    }
    write_bytes_via_held_object(game, object, frame.at(0u), 8u);
}

GT_FUNCTION(0x08AA5E90u, write_variable_length_integer_2, Word, (Game &game, Ptr<Object_08AA5D2C> writer, u32 value)) {
    GT_FRAME(0x20u);
    // `ext game.rt, rs, position, size`: the `size` bits of rs from `position`
    const auto extract = [](u32 source, unsigned position, unsigned size) {
        return (source >> position) & ((1u << size) - 1u);
    };
    if (value < 0x80u) {
        put8(game, frame.at(0u), value & 0x7Fu);
        return write_bytes_via_held_object(game, writer, frame.at(0u), 1u);
    } else if (value < 0x4000u) {
        put8(game, frame.at(0u), extract(value, 8u, 6u) | 0xFFFFFF80u);
        put8(game, frame.at(1u), value);
        return write_bytes_via_held_object(game, writer, frame.at(0u), 2u);
    } else if (value <= 0x1FFFFFu) {
        put8(game, frame.at(0u), extract(value, 16u, 5u) | 0xFFFFFFC0u);
        put8(game, frame.at(1u), value >> 8);
        put8(game, frame.at(2u), value);
        return write_bytes_via_held_object(game, writer, frame.at(0u), 3u);
    } else if (value <= 0x0FFFFFFFu) {
        put8(game, frame.at(0u), extract(value, 24u, 4u) | 0xFFFFFFE0u);
        put8(game, frame.at(1u), value >> 16);
        put8(game, frame.at(2u), value >> 8);
        put8(game, frame.at(3u), value);
        return write_bytes_via_held_object(game, writer, frame.at(0u), 4u);
    } else {
        return value >> 8;
    }
}

// Byte / half-word stores: argument1_word is masked before the call, v0 = the object.
GT_FUNCTION(0x08AA5F7Cu, func_08AA5F7C, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 argument1_word)) {
    u32 argument1 = argument1_word & 0xFFu;
    GT_FRAME(0x10u);
    func_08AA5D90(game, self, argument1);
    return self;
}

// 0x08AA5FA8 (a0 = object, byte_word = byte): 0x08AA5D90(a0, byte_word & 0xFF); v0 = object.
GT_FUNCTION(0x08AA5FA8u, func_08AA5FA8, Word, (Game &game, Ptr<Object_08AA5D2C> object, u32 byte_word)) {
    GT_FRAME(0x10u);
    const u32 byte = byte_word & 0xFFu;
    func_08AA5D90(game, object, byte);
    return object;
}

GT_FUNCTION(0x08AA5FD4u, func_08AA5FD4, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 argument1_word)) {
    u32 argument1 = argument1_word & 0xFFu;
    GT_FRAME(0x10u);
    func_08AA5D90(game, self, argument1);
    return self;
}

GT_FUNCTION(0x08AA6000u, func_08AA6000, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 argument1_word)) {
    u32 argument1 = argument1_word & 0xFFu;
    GT_FRAME(0x10u);
    func_08AA5D90(game, self, argument1);
    return self;
}

GT_FUNCTION(0x08AA6058u, write_uint16_3, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 argument1_word)) {
    u32 argument1 = argument1_word & 0xFFFFu;
    GT_FRAME(0x10u);
    write_uint16(game, self, argument1);
    return self;
}

// write_uint32(a0, a1) / func_08AA5E24(a0, a1, a2, a3): the bytes go into the object through its vtable; v0 = the object.
GT_FUNCTION(0x08AA6084u, write_uint32_2, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 argument1)) {
    GT_FRAME(0x10u);
    write_uint32(game, self, argument1);
    return self;
}

// 0x08AA60AC: 0x08AA5DE4(a0); v0 = a0.
GT_FUNCTION(0x08AA60ACu, write_uint32_3, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 value)) {
    GT_FRAME(0x10u);
    write_uint32(game, self, value);
    return self;
}

// Calls 0x08AA5E24 on the object; returns the object.
GT_FUNCTION(0x08AA60D4u, func_08AA60D4, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 argument, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    func_08AA5E24(game, self, argument, low, high);
    return self;
}

// Calls 0x08AA5E24 on the object; returns the object.
GT_FUNCTION(0x08AA60FCu, func_08AA60FC, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 argument, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    func_08AA5E24(game, self, argument, low, high);
    return self;
}

// Passes the float argument as bits to the setter and returns the object.
GT_FUNCTION(0x08AA6124u, write_float, Word, (Game &game, Ptr<Object_08AA5D2C> self, float value)) {
    const u32 bits = std::bit_cast<u32>(value);
    GT_FRAME(0x10u);
    write_uint32(game, self, bits);
    return self;
}

// Calls 0x08AA5E24 on the object; returns the object.
GT_FUNCTION(0x08AA6150u, func_08AA6150, Word, (Game &game, Ptr<Object_08AA5D2C> self, u32 argument, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    func_08AA5E24(game, self, argument, low, high);
    return self;
}

// Smart-pointer forwarders: read_bytes_from_held_object(p, a, b) -> the virtual +0x110 of *p; func_08AA9240(this, x)
// -> func_08C312E4(the object at +0x4, x); write_key_stamp(this) -> write_variable_length_integer(the object at +0x4,
// get_or_assign_key_stamp(this)). Null objects go through gt_core_null_object_check(message) first.
GT_FUNCTION(0x08AA61D8u, read_bytes_from_held_object, Void, (Game &game, Ptr<Object_08AA61D8> self, u32 a, u32 b)) {
    const Ptr<Object_08AA61D8_object> object = self->held_object;
    if (object == 0u) {
        GT_FRAME(0x10u);
        gt_core_null_object_check(game);
    }
    const u32 value = object->f0;
    const u32 answer = word(game, value + 0x110u);
    call_address(game, answer, {object, a, b});
}

// 0x08AA623C: fills 8 bytes at sp (0x08AA61D8(a0, sp, 8)) and folds them, last byte first, into the 64-bit pair
// (v1 = the high word, v0 = the low one).
GT_FUNCTION(0x08AA623Cu, read_uint64, DoubleWord, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    read_bytes_from_held_object(game, self, frame.at(0u), 8u);
    u32 low = 0u;
    u32 high = 0u;
    for (u32 index = 0u; index < 8u; ++index) {
        high = (high << 8) | (low >> 24u);
        low = (low << 8) | u8_at(game, frame.at(7u - index));
    }
    return pair(low, high);
}

// read_doubleword_into(this, out) -> this, after storing the 64-bit read_uint64(this, out) into out.
GT_FUNCTION(0x08AA62D4u, read_doubleword_into, Word, (Game &game, u32 self, Ptr<Object_08AA62D4_1> out)) {
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08AA623Cu, {self});
    }
    out->f0 = result.v0;
    out->f4 = result.v1;
    high_word_before(game, result.v1);
    return self;
}

// read_uint64_3(this, out) -> this: *out (64 bits) = read_uint64(this, out).
GT_FUNCTION(0x08AA6310u, read_uint64_3, Word, (Game &game, u32 self, Ptr<Object_08AA6310_1> out)) {
    GT_FRAME(0x10u);
    const u64 result = read_uint64(game, self);
    out->low_word = static_cast<u32>(result);
    out->f4 = static_cast<u32>(result >> 32);
    return self;
}

// ---- 0x08AA634C: 0x08AA61D8(self, &local, 4); v0 = the 4 bytes big-endian. ----
GT_FUNCTION(0x08AA634Cu, func_08AA634C, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    read_bytes_from_held_object(game, self, frame.at(0u), 4u);
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

GT_FUNCTION(0x08AA6394u, func_08AA6394, Word, (Game &game, u32 self, Ptr<Object_08AA6394_1> out)) {
    GT_FRAME(0x10u);
    out->f0 = func_08AA634C(game, self);
    return self;
}

// func_08AA63CC / func_08AA6394(this, out) -> this, with *out = func_08AA634C(this, out).
GT_FUNCTION(0x08AA63CCu, func_08AA63CC, Word, (Game &game, u32 self, Ptr<Object_08AA63CC_1> out)) {
    GT_FRAME(0x10u);
    out->f0 = func_08AA634C(game, self);
    return self;
}

// func_08AA6404(this, out) -> this, after *out = func_08AA634C(this, out).
GT_FUNCTION(0x08AA6404u, func_08AA6404, Word, (Game &game, u32 self, Ptr<Object_08AA6404_1> out)) {
    GT_FRAME(0x10u);
    out->count = func_08AA634C(game, self);
    return self;
}

// 0x08909B30 (self = object, a1 = pointer): get_active_object_vector(a1[0], a1) answers a value (self is a1's first word, in
// the call's delay slot); func_08909AF0(object, value) is a tail call.
// 0x0891A660 (self = object): slot 0x44 of the vtable (the object's first word, left in v0) is called with the
// object, then the word at +0x1F8 is tail-called in call_method_along_chain; v0 is the virtual call's result.
// 0x08AA643C (self = object): read_bytes_from_held_object(self, &two_bytes, 2) fills a two-byte frame buffer; v0 = the 16-bit value
// read back big-endian.
GT_FUNCTION(0x08AA643Cu, func_08AA643C, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    read_bytes_from_held_object(game, self, frame.at(0u), 0x2u);
    return (u8_at(game, frame.at(0x1u)) << 8) | u8_at(game, frame.at(0x0u));
}

// 0x08AA646C (a0 = object, a1 = out): 0x08AA643C(a0, a1); the halfword result goes to *a1; v0 = a0.
GT_FUNCTION(0x08AA646Cu, read_uint16, Word, (Game &game, u32 object, Ptr<u16> out)) {
    GT_FRAME(0x10u);
    const u32 value = func_08AA643C(game, object);
    *out = static_cast<u16>(value);
    return object;
}

GT_FUNCTION(0x08AA64A4u, read_uint16_2, Word, (Game &game, u32 self, Ptr<u16> out)) {
    GT_FRAME(0x10u);
    const u32 result = func_08AA643C(game, self);
    *out = static_cast<u16>(result);
    return self;
}

// func_08AA64DC(this) -> the byte read_bytes_from_held_object(this, &byte, 1) reads.
GT_FUNCTION(0x08AA64DCu, func_08AA64DC, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    (void)read_bytes_from_held_object(game, self, frame.at(0u), 1u);
    return u8_at(game, frame.at(0u));
}

GT_FUNCTION(0x08AA6500u, func_08AA6500, Word, (Game &game, u32 self, Ptr<u8> out)) {
    GT_FRAME(0x10u);
    const u32 result = func_08AA64DC(game, self);
    *out = static_cast<u8>(result);
    return self;
}

// 0x08AA6538 (a0 = object, a1 = out): 0x08AA64DC(a0, a1); the byte result goes to *a1; v0 = a0.
GT_FUNCTION(0x08AA6538u, func_08AA6538, Word, (Game &game, u32 object, Ptr<u8> out)) {
    GT_FRAME(0x10u);
    const u32 value = func_08AA64DC(game, object);
    *out = static_cast<u8>(value);
    return object;
}

GT_FUNCTION(0x08AA6570u, func_08AA6570, Word, (Game &game, u32 self, Ptr<u8> out)) {
    GT_FRAME(0x10u);
    const u32 result = func_08AA64DC(game, self);
    *out = static_cast<u8>(result);
    return self;
}

// read_bool_3(this, bool *out) -> this, with *out = (func_08AA64DC(this) != 0).
GT_FUNCTION(0x08AA65A8u, read_bool_3, Word, (Game &game, u32 self, Ptr<u8> out)) {
    GT_FRAME(0x10u);
    *out = func_08AA64DC(game, self) != 0u ? 1u : 0u;
    return self;
}

// 0x08AA65E4 (a0 = source): a variable-length code — 0x08AA64DC(a0) answers the first seven bits (bit 0x80 set: more
// follow). Each further byte is 0x08AA64DC(a0) again, shifted into s1 while the mask s2 (0x7F first, then ((s2 >> 1) << 8) |
// 0xFF) keeps its 0x80 bit; v0 = s2 & s1.
GT_FUNCTION(0x08AA65E4u, read_variable_length_integer, Word, (Game &game, u32 source)) {
    GT_FRAME(0x20u);
    u32 mask = 0x7Fu;
    u32 value = func_08AA64DC(game, source);
    if ((value & 0x80u) != 0u) {
        u32 shifted = value;
        for (;;) {
            const u32 next = func_08AA64DC(game, source);
            shifted = shifted << 1;
            const u32 mask_shifted = (mask >> 1) << 8;
            value = (value << 8) | next;
            const u32 more = shifted & 0x80u;
            mask = mask_shifted | 0xFFu;
            if (more == 0u) break;
        }
    }
    return mask & value;
}

// 0x08AA6824 (a0 = self): base 0x08A71E28; +0x14 / +0x10 point at self+8; +8 / +0xC / +0x18 zero; +0x1C / +0x20 /
// +0x24 zero; a 4-word block from 0x08A5BC20(0, 4) stored at all three; 0x08C30E0C(block, 0, &0x08D74FDC, &byte) then
// updates the slot at sp+4 (that word, not the call's v0, names the block freed unless it is 0x08D74FDC). +0x28 = 0xC,
// v0 = word(+0x1C), also stored at +0x20.
GT_FUNCTION(0x08AA6824u, construct_tree_string_vector_returning_head, Word, (Game &game, Ptr<Object_08AA6824> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    func_08A71E28(game, pointer_cast<u32>(self), source);
    self->f14 = self + 8u;
    self->f10 = self + 8u;
    self->f18 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    const u32 block = allocate_memory(game, 0u, 4u);
    self->f1C = block;
    self->f20 = block;
    self->f24 = block;
    local_4 = &g_empty_string_table;
    fill_construct_strings(game, block, 0u, &local_4);
    const u32 tail = local_4;
     // the query gets the slot word as v0
    if (tail - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, tail - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, tail - 0xCu);
        }
    }
    const u32 head = self->f1C;
    self->f20 = head;
    self->f28 = 0xCu;
    return head;
}

// 0x08AA6908(target, source): read_variable_length_integer(source, source) gives a string word; the target becomes the shared empty
// rep + 0xC (0x08D74FDC) and, when that word is not null, resize_byte_string_fill(target, word, 0) installs it, a negative count
// at word(target) - 4 first runs String_leak_hard(target), and read_bytes_from_held_object(source, word(target), word) finishes. v0 = target.
GT_FUNCTION(0x08AA6908u, func_08AA6908, Void, (Game &game, Ptr<Object_08AA6908> target, Ptr<Object_08AA6908_1> source)) {
    GT_FRAME(0x10u);
    const u32 built = read_variable_length_integer(game, source);
    target->string = &g_empty_string_table;
    if (built != 0u) {
        resize_byte_string_fill(game, address_of(target->string), built, 0u);
        if (signed_of(word(game, target->string - 4u)) >= 0) String_leak_hard(game, pointer_cast<u32>(target));
        read_bytes_from_held_object(game, pointer_cast<Object_08AA61D8>(source), target->string, built);
    }
}

// read_versioned_string(stream, string *out) -> stream: from version 9 (+0x28) on an index into the string
// table +0x1C (read_variable_length_integer), before that a length (func_08AA643C) and the characters read in place
// (resize_byte_string_fill sizes the string, String_leak_hard unshares it, read_bytes_from_held_object reads).
GT_FUNCTION(0x08AA69A0u, read_versioned_string, Word, (Game &game, Ptr<Object_08A616DC_1> self, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    if (!(static_cast<s32>(self->version) < 9)) {
        const u32 i = read_variable_length_integer(game, self);
        (void)String_assign(game, out, self->string_table + (i << 2));
    } else {
        const u32 length = func_08AA643C(game, self);
        (void)resize_byte_string_fill(game, address_of(*out), length, 0u);
        Ptr<Object_08A8220C> data = *out;
        if (static_cast<s32>(word(game, data - 4u)) >= 0) {
            (void)String_leak_hard(game, out);
            data = *out;
        }
        (void)read_bytes_from_held_object(game, pointer_cast<Object_08AA61D8>(self), data, length);
    }
    return self;
}

GT_FUNCTION(0x08AA6A4Cu, write_string_table, Word, (Game &game, Ptr<Object_08AA5D2C> writer)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    const u32 header = writer + 8u;
    const u32 count = writer->string_table.string_tree.entry.f0;
    Ptr<Object_08AA6A4C_node> node = pointer_cast<Object_08AA6A4C_node>(writer->string_table.string_tree.leftmost.leftmost);
    const Ptr<Object_08C30F28> vector = writer + 0x1Cu;

    u32 result = write_variable_length_integer_2(game, writer, count);
    if (count == 0u) return result;

    GT_LOCAL(u32, empty_slot, 4u);
    const Ptr<Object_08AA6178_1> first = vector->begin;
    const u32 size = static_cast<u32>(static_cast<s32>(vector->end - first) >> 2);
    empty_slot = kEmptyStringRep + 0xCu;
    if (count < size) {
        erase_string_range(game, vector, first + (count << 2), vector->end);
    } else {
        fill_insert_strings(game, vector, vector->end, count - size, &empty_slot);
    }

    const u32 characters = empty_slot;
    const u32 rep = characters - 0xCu;
    if (rep != kEmptyStringRep) {
        if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, rep);
        }
    }

    while (node != header) {
        const Ptr<Object_08AA6178_1> destination = vector->begin + (node->string_index << 2);
        String_assign(game, pointer_cast<u32>(destination), address_of(node->string_value));
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    }

    u32 index = 0u;
    do {
        result = write_length_prefixed_string(game, writer, (index << 2) + vector->begin);
        ++index;
    } while (index != count);
    return result;
}

// Reads the value the format character asks for (B/b one byte, S/s two, I/i F/f four, L/l D/d eight; lower case little-endian, upper
// case big-endian) from the stream at the cursor, formats it into a temporary string (unsigned_form: unsigned variant) and appends
// that to the vector at +0x14 of the object held at destination_holder.
GT_FUNCTION(0x08AA6E38u, append_value_by_format, Void, (Game &game, u32 unsigned_form, u32 format, Ptr<Object_08AA6E38_2> cursor_holder, Ptr<u32> destination_holder)) {
    const bool is_unsigned = (unsigned_form & 0xFFu) != 0u;
    GT_FRAME(0x50u);
    const bool in_table = format - 0x42u < 0x32u;
    // Both cases of a letter share a handler.
    const u32 letter = format | 0x20u;
    u32 low = 0u;
    u32 high = 0u;
    u32 second = format;  // what a1 holds at the constructor: the format, or the high word once bytes were read
    if (in_table) {
        u32 width = 0u;
        if (letter == 'b') width = 1u;
        else if (letter == 's') width = 2u;
        else if (letter == 'i' || letter == 'f') width = 4u;
        else if (letter == 'l' || letter == 'd') width = 8u;
        if (width != 0u) {
            const Ptr<u8> cursor = cursor_holder->cursor;
            for (u32 index = 0u; index < width; ++index) {
                const u32 value = cursor[index];
                const u32 position = 8u * (format == letter ? index : width - 1u - index);
                if (position >= 32u) high |= value << (position - 32u);
                else low |= value << position;
                cursor_holder->cursor = address_of(cursor[index + 1u]);
            }
            second = high;
        }
    }
    GT_LOCAL(Object_08A5BAD8, accumulator, 0x28u);
    // The 64-bit formatters receive whatever the constructor leaves in a1.
    const u32 leftover = call_address(game, 0x08A76AA0u, {address_of(accumulator), second}).a1;
    bool have_temporary = false;
    Ptr<u32> temporary = 0u;
    if (in_table) {
        switch (letter) {
        case 'b':
            temporary = frame.at(is_unsigned ? 0x24u : 0x20u);
            if (is_unsigned) construct_byte_value_holder(game, temporary, low & 0xFFu);
            else store_new_byte_holder(game, temporary, static_cast<u32>(static_cast<s32>(static_cast<s8>(low))));
            have_temporary = true;
            break;
        case 's':
            temporary = frame.at(is_unsigned ? 0x1Cu : 0x18u);
            if (is_unsigned) assign_ushort_from_low_halfword(game, temporary, low & 0xFFFFu);
            else make_short_object_2(game, temporary, static_cast<u32>(static_cast<s32>(static_cast<s16>(low))));
            have_temporary = true;
            break;
        case 'i':
            temporary = frame.at(is_unsigned ? 0x14u : 0x10u);
            if (is_unsigned) hUInt_new_object_for_2(game, temporary, low);
            else adhoc_new_integer_object(game, temporary, low);
            have_temporary = true;
            break;
        case 'l':
            temporary = frame.at(is_unsigned ? 0xCu : 0x8u);
            if (is_unsigned) adhoc_new_long_object(game, temporary, leftover, low, high);
            else new_long_holder_from_words(game, temporary, leftover, low, high);
            have_temporary = true;
            break;
        case 'f':
            temporary = frame.at(0x4u);
            adhoc_new_float_object(game, temporary, float_of(low));
            have_temporary = true;
            break;
        case 'd':
            temporary = frame.at(0x0u);
            construct_double_holder_in_place(game, temporary, leftover, low, high);
            have_temporary = true;
            break;
        default:
            break;
        }
    }
    if (have_temporary) {
        gt_core_holder_reset(game, &accumulator, *temporary);
        gt_core_holder_destroy(game, temporary);
    }
    const Ptr<Object_08A8220C> container = *destination_holder;
    // A null container runs the null check and is then written through, as in the original.
    if (container == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B8A03C> vector = address_of(container->container);
    const Ptr<Object_08B859C4_1> write = vector->end;
    const u32 limit = vector->capacity;
    if (write == limit) {
        insert_into_holder_vector(game, vector, write, &accumulator.core);
    } else {
        if (write != 0u) Holder_copy_3(game, write, &accumulator.core);
        vector->end = vector->end + 4u;
    }
    gt_core_holder_destroy(game, &accumulator.core);
}

} // namespace gt::game
