// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 word_unaligned(Runtime &rt, u32 address) {
    return u8_at(rt, address) | (u8_at(rt, address + 1u) << 8) | (u8_at(rt, address + 2u) << 16) | (u8_at(rt, address + 3u) << 24);
}

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

} // namespace

// func_0894D6D0(self, key, source): h = func_0894CFB8(self, key), then func_0894CF98(self, key) is overwritten with the
// 0x990 bytes at source (16 bytes at a time, source read at any alignment); h's bytes +0 and +2 are kept; h->+0x690 /
// +0x694 / +0x770 / +0x774 = -1. Four records (stride 0x38 from func_0894CF98(...) + 0x1E70, filled from stride 0x30 at
// +0x7C0 after func_0894CF40(self, key)): the three floats at +0..+8, +0x30 / +0x34 = -1 and the 9 words at +0xC..+0x2C
// copied. Then func_0894CFD8(self, key) = u is reset: words +0, +4, +0x14..+0x1C = 0, floats +8 = 1.0, words +0xC, +0x10 = 0
// and four 0x24-byte entries from +0x20 (zeros, 1.0 at +4 and +0x10, bytes +0x20 / +0x21 = 0).
GT_FUNCTION(0x0894D6D0u, func_0894D6D0, Void, (Game &game, Ptr<World> self, u32 key, u32 source)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0894D6D0_head> head = func_0894CFB8(game, self, key);
    const u32 target = func_0894CF98(game, self, key);
    const u32 kept_2 = head->f2;
    const u32 kept_0 = head->f0;
    for (u32 offset = 0u; offset != 0x990u; offset += 0x10u) {
        const u32 a = word_unaligned(game, source + offset);
        const u32 b = word_unaligned(game, source + offset + 4u);
        const u32 c = word_unaligned(game, source + offset + 8u);
        const u32 d = word_unaligned(game, source + offset + 12u);
        put(game, target + offset, a);
        put(game, target + offset + 4u, b);
        put(game, target + offset + 8u, c);
        put(game, target + offset + 12u, d);
    }
    head->f770 = 0xFFFFFFFFu;
    head->f774 = 0xFFFFFFFFu;
    head->f2 = kept_2;
    head->f0 = kept_0;
    head->f690 = 0xFFFFFFFFu;
    head->f694 = 0xFFFFFFFFu;
    u32 destination = 0x1E70u;
    u32 from = 0x7C0u;
    for (u32 index = 0u; index != 4u; ++index, destination += 0x38u, from += 0x30u) {
        const Ptr<Object_08BDFFB0> first_result = func_0894CF40(game, self, key);
        const u32 base = func_0894CF98(game, self, key);
        const Ptr<Object_0894D6D0_record> record = first_result + destination;
        const Ptr<Object_0894D6D0_entry> entry = base + from;
        record->f0 = entry->f0;
        record->f4 = entry->f4;
        const u32 third = entry->f8;
        record->f30 = 0xFFFFFFFFu;
        record->f34 = 0xFFFFFFFFu;
        record->f8 = third;
        for (u32 offset = 0xCu; offset != 0x2Cu; offset += 0x10u) {
            const u32 a = word(game, entry + offset);
            const u32 b = word(game, entry + offset + 4u);
            const u32 c = word(game, entry + offset + 8u);
            const u32 d = word(game, entry + offset + 12u);
            put(game, record + offset, a);
            put(game, record + offset + 4u, b);
            put(game, record + offset + 8u, c);
            put(game, record + offset + 12u, d);
        }
        record->f2C = entry->f2C;
    }
    const Ptr<Object_0894CFD8_result> reset = func_0894CFD8(game, self, key);
    for (u32 index = 0u; index != 2u; ++index) reset->f0[index] = 0u;
    for (u32 index = 0u; index != 3u; ++index) reset->f14.f0[index] = 0u;
    reset->f8 = 1.0f;
    reset->fC = 0u;
    reset->f10 = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_089554A8_result> entry = reset + 0x20u + index * 0x24u;
        entry->f0 = 0u;
        entry->f4 = 1.0f;
        entry->f8 = 0u;
        entry->fC = 0u;
        entry->f10 = 1.0f;
        entry->f14 = 0u;
        entry->f18 = 0u;
        entry->f1C = 0u;
        entry->f20 = 0u;
        entry->f21 = 0u;
    }
}

// MRenderContext_unloadGpb(a0, a1, mode, pair): mode 1 or 2 only (else v0 = 2 and nothing). A value object `result` in the frame
// (func_089C9C34; gt_core_null_object_check(0x08CA518C) when its word is 0). Mode 1: a string from String_from_text into a frame slot,
// then the virtual slot 0xC of *pair (gt_core_null_object_check(0x08CA50BC) for null) fills a second string; func_089C9024(result's
// word, first, second). Mode 2: slot 0xC of *pair and of pair->+4 fill two strings, same func_089C9024. The strings are
// released (empty rep 0x08D74FD0, free String_free_block), last the value object is destroyed.
GT_FUNCTION(0x089AECECu, MRenderContext_unloadGpb, Word, (Game &game, u32, u32, u32 mode, Ptr<Object_089AECEC_3> pair)) {
    GT_FRAME(0x40u);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
    };
    if (mode == 1u) {
        GT_LOCAL(u32, result, 0x1Cu);
        func_089C9C34(game, address_of(result));
        const Ptr<Object_0881B068> result_word = result;
        if (result_word == 0u) gt_core_null_object_check(game);
        GT_LOCAL(Object_08B85EB8, first, 0x18u);
        String_from_text(game, &first, table_08C8C74C, frame.at(4u));
        const u32 object = pair->f0;
        checked(object);
        GT_LOCAL(u32, second, 0x14u);
        call_virtual(game, object, 0xCu, {address_of(second), object});
        func_089C9024(game, result_word, pointer_cast<u32>(&first), &second);
        release_string(game, address_of(second), &g_08D74FD0, 0x08B8542Cu, frame.at(3u));
        release_string(game, address_of(first), &g_08D74FD0, 0x08B8542Cu, frame.at(2u));
        return gt_core_holder_destroy(game, &result);
    }
    if (mode != 2u) {
        return 2u;
    }
    GT_LOCAL(u32, result, 0x10u);
    func_089C9C34(game, address_of(result));
    const Ptr<Object_0881B068> result_word = result;
    if (result_word == 0u) gt_core_null_object_check(game);
    const u32 left = pair->f0;
    checked(left);
    GT_LOCAL(u32, first, 0xCu);
    call_virtual(game, left, 0xCu, {address_of(first), left});
    const u32 right = pair->f4;
    checked(right);
    GT_LOCAL(u32, second, 8u);
    call_virtual(game, right, 0xCu, {address_of(second), right});
    func_089C9024(game, result_word, &first, &second);
    release_string(game, address_of(second), &g_08D74FD0, 0x08B8542Cu, frame.at(1u));
    release_string(game, address_of(first), &g_08D74FD0, 0x08B8542Cu, frame.at(0u));
    return gt_core_holder_destroy(game, &result);
}

// func_08A6A40C(result, source): *result = the C string at source->+4 as an identifier: a working string (frame +4, starts
// as the empty rep 0x08D74FD0) gets every character appended (reserve func_08B864EC(string, length + 1) when the capacity is
// too small or the string shared); letters, digits and '_' as they are, any other character (a backslash first for ') marks
// the name as needing quotes, as does a first character that is neither a letter nor '_'. Without the mark the result is
// String_copy(result, copy) of the working string (assigned with String_assign to a second one); with it the second
// string is quote (0x08CB04CC) + func_08B89054(working) + quote (String_append_text, 1 character each). Strings released (free
// String_free_block); returns result.
GT_FUNCTION(0x08A6A40Cu, func_08A6A40C, Void, (Game &game, u32 result, Ptr<Object_08A6A40C_1> source)) {
    GT_FRAME(0x40u);
    constexpr u32 kEmpty = &g_08D74FD0;
    constexpr u32 kFree = 0x08B8542Cu;
    GT_LOCAL(u32, working, 4u);
    GT_LOCAL(u32, second, 8u);
    u32 text = source->f4;
    working = kEmpty + 0xCu;
    u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(*Ptr<u8>{text})));
    if (character == 0u) {
        String_copy(game, result, &working);
        release_string(game, address_of(working), kEmpty, kFree, frame.at(0u));
        return;
    }
    const auto is_letter = [](u32 value) { return value - 0x41u < 26u || value - 0x61u < 26u; };
    bool quoted = false;
    if (!is_letter(character)) quoted = character != 0x5Fu;
    const auto append = [&](u32 value) {
        Ptr<u8> data = working;
        const u32 length = word(game, data - 0xCu);
        const u32 wanted = length + 1u;
        u32 current = length;
        if (word(game, data - 8u) < wanted || signed_of(word(game, data - 4u)) > 0) {
            func_08B864EC(game, &working, wanted);
            data = working;
            current = word(game, data - 0xCu);
        }
        data[current] = value;
        data = working;
        put(game, data - 4u, 0u);
        put(game, data - 0xCu, wanted);
        data[wanted] = 0u;
    };
    for (;;) {
        if (is_letter(character) || character - 0x30u < 10u || character == 0x5Fu) {
            append(character);
        } else {
            if (character == 0x27u) {
                append(0x5Cu);
                character = static_cast<u32>(static_cast<s32>(static_cast<s8>(*Ptr<u8>{text})));  // read again, as the original
            }
            quoted = true;
            append(character);
        }
        ++text;
        character = static_cast<u32>(static_cast<s32>(static_cast<s8>(*Ptr<u8>{text})));
        if (character == 0u) break;
    }
    second = kEmpty + 0xCu;
    if (quoted) {
        String_append_text(game, pointer_cast<Object_08BEED1C>(&second), table_08CB04CC, 1u);
        func_08B89054(game, pointer_cast<Object_08B89054>(&second), pointer_cast<Object_08B89054_1>(&working));
        String_append_text(game, pointer_cast<Object_08BEED1C>(&second), table_08CB04CC, 1u);
    } else {
        String_assign(game, &second, &working);
    }
    String_copy(game, result, &second);
    release_string(game, address_of(second), kEmpty, kFree, frame.at(1u));
    release_string(game, address_of(working), kEmpty, kFree, frame.at(0u));
}

// func_08A7F5FC(self, table, key): Symbol_copy(self, key); nothing more when *self is the value in word 0x08CF6FDC.
// Otherwise a value object in the frame (func_08A5D438) is filled by func_08A7D5FC(table, object, self); when its word is
// set the name string made from *self + 4 (String_copy) loses its trailing digits (func_08B8D96C substring, assigned
// with String_assign) and then, for counters 0, 1, 2..: func_08A69654(copy, name), func_08A6A23C(self, copy),
// Symbol_release(copy), func_08A7D5FC again; while the object's word is set the name is rebuilt as prefix + the counter
// formatted by gt_libc_snprintf (template 0x08CB14A4, 0x20-byte buffer; gt_libc_strlen length, String_append_text append) and
// assigned. Strings released (empty rep 0x08D74FD0, free String_free_block), the object destroyed; returns self.
GT_FUNCTION(0x08A7F5FCu, func_08A7F5FC, Void, (Game &game, Ptr<u32> self, Ptr<Object_08808D54> table, Ptr<u32> key)) {
    GT_FRAME(0x80u);
    constexpr u32 kEmpty = &g_08D74FD0;
    constexpr u32 kFree = 0x08B8542Cu;
    Symbol_copy(game, self, key);
    if (*self != g_08CF6FDC) {
        GT_LOCAL(u32, object, 0xCu);
        GT_LOCAL(Object_08B8D8B4_1, name, 0x10u);
        GT_LOCAL(Object_08B8D96C, prefix, 0x14u);
        func_08A5D438(game, &object);
        func_08A7D5FC(game, table, address_of(object), address_of(*self));
        if (object != 0u) {
            String_copy(game, pointer_cast<Object_08B88F44>(&name), *self + 4u);
            const s32 last = signed_of(word(game, name.f0 - 0xCu)) - 1;
            s32 cut = last;
            if (last >= 0) {
                s32 scanned = 0;
                for (;;) {
                    const u32 data = name.f0;
                    ++scanned;
                    if (signed_of(word(game, data - 4u)) >= 0) func_08B88FF8(game, &name.f0);
                    const u32 digit = static_cast<u32>(static_cast<s32>(static_cast<s8>((u8_at(game, name.f0 + static_cast<u32>(cut)))))) - 0x30u;
                    if (!(digit < 10u)) break;
                    --cut;
                    if (last + 1 == scanned) break;
                }
            }
            func_08B8D96C(game, &prefix, &name, 0u, static_cast<u32>(cut + 1));
            String_assign(game, &name.f0, &prefix.f0);
            GT_LOCAL(Object_08A69654, copy, 8u);
            GT_LOCAL(Object_08B88F44, built, 4u);
            GT_LOCAL(u8, buffer, 0x18u);
            for (u32 counter = 0u;; ++counter) {
                func_08A69654(game, &copy, address_of(name));
                func_08A6A23C(game, self, pointer_cast<Object_08A6A23C_1>(&copy));
                Symbol_release(game, &copy.f0);
                func_08A7D5FC(game, table, address_of(object), address_of(*self));
                if (object == 0u) break;
                gt_libc_snprintf(game, address_of(buffer), 0x20u, text_08CB14A4, counter);
                String_copy(game, &built, &prefix.f0);
                const u32 length = gt_libc_strlen(game, address_of(buffer));
                String_append_text(game, pointer_cast<Object_08BEED1C>(&built), &buffer, length);
                String_assign(game, &name.f0, pointer_cast<u32>(&built));
                release_string(game, address_of(built), kEmpty, kFree, frame.at(2u));
            }
            release_string(game, address_of(prefix), kEmpty, kFree, frame.at(1u));
            release_string(game, address_of(name), kEmpty, kFree, frame.at(0u));
        }
        gt_core_holder_destroy(game, &object);
    }
}

// func_08C30F28(vector, position, count, value): the libstdc++ vector<string>::_M_fill_insert (elements are 4-byte string
// pointers; vector = {begin, end, capacity}). Nothing for count 0. With room: a frame copy of *value (String_copy);
// when more elements follow the position than count, the last `count` are copied up (func_08C30DAC), the earlier ones
// moved backward by string assignment (String_assign) and the gap filled with the copy (func_08C30ED8); otherwise the
// surplus copies of the value are made at the end (func_08C30E0C), the tail copied after them (func_08C30E74) and the
// old gap filled; the copy is released last. Full: the length is checked (throw_length_error(0x08CB2F1C) beyond 0x3FFFFFFF
// elements), a block of size + max(size, count) elements allocated (allocate_memory), the front copied (func_08C30A6C), count
// copies of the value made (func_08C30D44), the rest copied (func_08C30A6C), the old range destroyed (func_08C2FBF8) and
// freed (free_memory), the vector updated; v0 = block + bytes.
GT_FUNCTION(0x08C30F28u, func_08C30F28, Void, (Game &game, Ptr<Object_08C30F28> vector, Ptr<u32> position, u32 count, Ptr<u32> value)) {
    GT_FRAME(0x40u);
    if (count == 0u) return;
    if (static_cast<u32>(signed_of(vector->f8 - vector->f4) >> 2) >= count) {
        GT_LOCAL(Object_08B88F44, copy, 8u);
        String_copy(game, &copy, value);
        const Ptr<u32> end = vector->f4;
        u32 after = static_cast<u32>(signed_of(end - position) >> 2);
        if (count < after) {
            func_08C30DAC(game, end - count * 4u, end, end);
            const Ptr<u32> new_end = vector->f4 + count * 4u;
            u32 source = end - count * 4u;
            after = static_cast<u32>(signed_of(source - position) >> 2);
            vector->f4 = new_end;
            if (signed_of(after) > 0) {
                u32 target = end - 4u;
                for (u32 moved = 1u;; ++moved) {
                    source -= 4u;
                    String_assign(game, target, source);
                    if (moved == after) break;
                    target -= 4u;
                }
            }
            func_08C30ED8(game, position, position + count * 4u, pointer_cast<u32>(&copy));
        } else {
            func_08C30E0C(game, end, count - after, pointer_cast<u32>(&copy));
            const Ptr<u32> moved_end = vector->f4 + (count - after) * 4u;
            vector->f4 = moved_end;
            func_08C30E74(game, position, end, moved_end);
            vector->f4 = vector->f4 + after * 4u;
            func_08C30ED8(game, position, end, pointer_cast<u32>(&copy));
        }
          // the empty-rep compare
        release_string(game, address_of(copy), &g_08D74FD0, 0x08B8542Cu, frame.at(0u));
        return;
    }
    const u32 size = static_cast<u32>(signed_of(vector->f4 - vector->f0) >> 2);
    if (0x3FFFFFFFu - size < count) throw_length_error(game, text_08CB2F1C);
    const u32 bigger = size < count ? count : size;
    const u32 grown = size + bigger;
    const u32 bytes = grown < size ? 0xFFFFFFFCu : grown << 2;
    const Ptr<Object_08AA6178_1> block = allocate_memory(game, bytes, 4u);
    const u32 middle = func_08C30A6C(game, vector->f0, position, block);
    func_08C30D44(game, middle, count, value);
    const Ptr<u32> finish = func_08C30A6C(game, position, vector->f4, middle + count * 4u);
    func_08C2FBF8(game, address_of(vector->f0->f0), vector->f4);
    const Ptr<Object_08AA6178_1> begin = vector->f0;
    if (begin != 0u) {
        free_memory(game, begin);
    }
    vector->f8 = block + bytes;
    vector->f4 = finish;
    vector->f0 = block;
}

} // namespace gt::game
