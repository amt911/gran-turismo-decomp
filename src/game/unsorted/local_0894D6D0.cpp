// Functions that share the helpers of this file.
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
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

} // namespace

// func_0894D6D0(self, key, source): h = func_0894CFB8(self, key), then func_0894CF98(self, key) is overwritten with the
// 0x990 bytes at source (16 bytes at a time, source read at any alignment); h's bytes +0 and +2 are kept; h->+0x690 /
// +0x694 / +0x770 / +0x774 = -1. Four records (stride 0x38 from func_0894CF98(...) + 0x1E70, filled from stride 0x30 at
// +0x7C0 after func_0894CF40(self, key)): the three floats at +0..+8, +0x30 / +0x34 = -1 and the 9 words at +0xC..+0x2C
// copied. Then func_0894CFD8(self, key) = u is reset: words +0, +4, +0x14..+0x1C = 0, floats +8 = 1.0, words +0xC, +0x10 = 0
// and four 0x24-byte entries from +0x20 (zeros, 1.0 at +4 and +0x10, bytes +0x20 / +0x21 = 0).
GT_FUNCTION(0x0894D6D0u, func_0894D6D0, Void, (Game &game, u32 self, u32 key, u32 source)) {
    const Frame original_frame(game, 0x30u);
    const u32 head = func_0894CFB8(game, self, key);
    const u32 target = func_0894CF98(game, self, key);
    const u32 kept_2 = u8_at(game, head + 2u);
    const u32 kept_0 = u8_at(game, head);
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
    put(game, head + 0x770u, 0xFFFFFFFFu);
    put(game, head + 0x774u, 0xFFFFFFFFu);
    put8(game, head + 2u, kept_2);
    put8(game, head, kept_0);
    put(game, head + 0x690u, 0xFFFFFFFFu);
    put(game, head + 0x694u, 0xFFFFFFFFu);
    u32 destination = 0x1E70u;
    u32 from = 0x7C0u;
    for (u32 index = 0u; index != 4u; ++index, destination += 0x38u, from += 0x30u) {
        const u32 first_result = func_0894CF40(game, self, key);
        const u32 base = func_0894CF98(game, self, key);
        const u32 record = first_result + destination;
        const u32 entry = base + from;
        put(game, record, word(game, entry));
        put(game, record + 4u, word(game, entry + 4u));
        const u32 third = word(game, entry + 8u);
        put(game, record + 0x30u, 0xFFFFFFFFu);
        put(game, record + 0x34u, 0xFFFFFFFFu);
        put(game, record + 8u, third);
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
        put(game, record + 0x2Cu, word(game, entry + 0x2Cu));
    }
    const u32 reset = func_0894CFD8(game, self, key);
    for (u32 index = 0u; index != 2u; ++index) put(game, reset + index * 4u, 0u);
    for (u32 index = 0u; index != 3u; ++index) put(game, reset + 0x14u + index * 4u, 0u);
    put_float(game, reset + 8u, 1.0f);
    put(game, reset + 0xCu, 0u);
    put(game, reset + 0x10u, 0u);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 entry = reset + 0x20u + index * 0x24u;
        put(game, entry, 0u);
        put_float(game, entry + 4u, 1.0f);
        put(game, entry + 8u, 0u);
        put(game, entry + 0xCu, 0u);
        put_float(game, entry + 0x10u, 1.0f);
        put(game, entry + 0x14u, 0u);
        put(game, entry + 0x18u, 0u);
        put(game, entry + 0x1Cu, 0u);
        put8(game, entry + 0x20u, 0u);
        put8(game, entry + 0x21u, 0u);
    }
}

// func_089AECEC(a0, a1, mode, pair): mode 1 or 2 only (else v0 = 2 and nothing). A value object `result` in the frame
// (func_089C9C34; func_08A5BB7C(0x08CA518C) when its word is 0). Mode 1: a string from func_08B85EB8 into a frame slot,
// then the virtual slot 0xC of *pair (func_08A5BB7C(0x08CA50BC) for null) fills a second string; func_089C9024(result's
// word, first, second). Mode 2: slot 0xC of *pair and of pair->+4 fill two strings, same func_089C9024. The strings are
// released (empty rep 0x08D74FD0, free func_08B8542C), last the value object is destroyed.
GT_FUNCTION(0x089AECECu, MRenderContext_unloadGpb, Word, (Game &game, u32, u32, u32 mode, u32 pair)) {
    Frame frame(game, 0x40u);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
    };
    if (mode == 1u) {
        const u32 result = frame.at(0x1Cu);
        func_089C9C34(game, result);
        const u32 result_word = word(game, result);
        if (result_word == 0u) gt_core_null_object_check(game);
        const u32 first = frame.at(0x18u);
        func_08B85EB8(game, first, 0x08C8C74Cu, frame.at(4u));
        const u32 object = word(game, pair);
        checked(object);
        const u32 second = frame.at(0x14u);
        call_virtual(game, object, 0xCu, {second, object});
        func_089C9024(game, result_word, first, second);
        release_string(game, second, 0x08D74FD0u, 0x08B8542Cu, frame.at(3u));
        release_string(game, first, 0x08D74FD0u, 0x08B8542Cu, frame.at(2u));
        return gt_core_holder_destroy(game, result);
    }
    if (mode != 2u) {
        return 2u;
    }
    const u32 result = frame.at(0x10u);
    func_089C9C34(game, result);
    const u32 result_word = word(game, result);
    if (result_word == 0u) gt_core_null_object_check(game);
    const u32 left = word(game, pair);
    checked(left);
    const u32 first = frame.at(0xCu);
    call_virtual(game, left, 0xCu, {first, left});
    const u32 right = word(game, pair + 4u);
    checked(right);
    const u32 second = frame.at(8u);
    call_virtual(game, right, 0xCu, {second, right});
    func_089C9024(game, result_word, first, second);
    release_string(game, second, 0x08D74FD0u, 0x08B8542Cu, frame.at(1u));
    release_string(game, first, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    return gt_core_holder_destroy(game, result);
}

// func_08A6A40C(result, source): *result = the C string at source->+4 as an identifier: a working string (frame +4, starts
// as the empty rep 0x08D74FD0) gets every character appended (reserve func_08B864EC(string, length + 1) when the capacity is
// too small or the string shared); letters, digits and '_' as they are, any other character (a backslash first for ') marks
// the name as needing quotes, as does a first character that is neither a letter nor '_'. Without the mark the result is
// func_08B88F44(result, copy) of the working string (assigned with func_08B855E0 to a second one); with it the second
// string is quote (0x08CB04CC) + func_08B89054(working) + quote (func_08BEED1C, 1 character each). Strings released (free
// func_08B8542C); returns result.
GT_FUNCTION(0x08A6A40Cu, func_08A6A40C, Void, (Game &game, u32 result, u32 source)) {
    Frame frame(game, 0x40u);
    constexpr u32 kEmpty = 0x08D74FD0u;
    constexpr u32 kFree = 0x08B8542Cu;
    const u32 working = frame.at(4u);
    const u32 second = frame.at(8u);
    u32 text = word(game, source + 4u);
    put(game, working, kEmpty + 0xCu);
    u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, text))));
    if (character == 0u) {
        func_08B88F44(game, result, working);
        release_string(game, working, kEmpty, kFree, frame.at(0u));
        return;
    }
    const auto is_letter = [](u32 value) { return value - 0x41u < 26u || value - 0x61u < 26u; };
    bool quoted = false;
    if (!is_letter(character)) quoted = character != 0x5Fu;
    const auto append = [&](u32 value) {
        u32 data = word(game, working);
        const u32 length = word(game, data - 0xCu);
        const u32 wanted = length + 1u;
        u32 current = length;
        if (word(game, data - 8u) < wanted || signed_of(word(game, data - 4u)) > 0) {
            func_08B864EC(game, working, wanted);
            data = word(game, working);
            current = word(game, data - 0xCu);
        }
        put8(game, data + current, value);
        data = word(game, working);
        put(game, data - 4u, 0u);
        put(game, data - 0xCu, wanted);
        put8(game, data + wanted, 0u);
    };
    for (;;) {
        if (is_letter(character) || character - 0x30u < 10u || character == 0x5Fu) {
            append(character);
        } else {
            if (character == 0x27u) append(0x5Cu);
            quoted = true;
            append(character);
        }
        ++text;
        character = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, text))));
        if (character == 0u) break;
    }
    put(game, second, kEmpty + 0xCu);
    if (quoted) {
        func_08BEED1C(game, second, 0x08CB04CCu, 1u);
        func_08B89054(game, second, working);
        func_08BEED1C(game, second, 0x08CB04CCu, 1u);
    } else {
        func_08B855E0(game, second, working);
    }
    func_08B88F44(game, result, second);
    release_string(game, second, kEmpty, kFree, frame.at(1u));
    release_string(game, working, kEmpty, kFree, frame.at(0u));
}

// func_08A7F5FC(self, table, key): func_08A6972C(self, key); nothing more when *self is the value in word 0x08CF6FDC.
// Otherwise a value object in the frame (func_08A5D438) is filled by func_08A7D5FC(table, object, self); when its word is
// set the name string made from *self + 4 (func_08B88F44) loses its trailing digits (func_08B8D96C substring, assigned
// with func_08B855E0) and then, for counters 0, 1, 2..: func_08A69654(copy, name), func_08A6A23C(self, copy),
// func_08A69D68(copy), func_08A7D5FC again; while the object's word is set the name is rebuilt as prefix + the counter
// formatted by func_08B3767C (template 0x08CB14A4, 0x20-byte buffer; func_08B35F60 length, func_08BEED1C append) and
// assigned. Strings released (empty rep 0x08D74FD0, free func_08B8542C), the object destroyed; returns self.
GT_FUNCTION(0x08A7F5FCu, func_08A7F5FC, Void, (Game &game, u32 self, u32 table, u32 key)) {
    Frame frame(game, 0x80u);
    constexpr u32 kEmpty = 0x08D74FD0u;
    constexpr u32 kFree = 0x08B8542Cu;
    func_08A6972C(game, self, key);
    if (word(game, self) != word(game, 0x08CF6FDCu)) {
        const u32 object = frame.at(0xCu);
        const u32 name = frame.at(0x10u);
        const u32 prefix = frame.at(0x14u);
        func_08A5D438(game, object);
        func_08A7D5FC(game, table, object, self);
        if (word(game, object) != 0u) {
            func_08B88F44(game, name, word(game, self) + 4u);
            const s32 last = signed_of(word(game, word(game, name) - 0xCu)) - 1;
            s32 cut = last;
            if (last >= 0) {
                s32 scanned = 0;
                for (;;) {
                    const u32 data = word(game, name);
                    ++scanned;
                    if (signed_of(word(game, data - 4u)) >= 0) func_08B88FF8(game, name);
                    const u32 digit = static_cast<u32>(static_cast<s32>(static_cast<s8>((u8_at(game, word(game, name) + static_cast<u32>(cut)))))) - 0x30u;
                    if (!(digit < 10u)) break;
                    --cut;
                    if (last + 1 == scanned) break;
                }
            }
            func_08B8D96C(game, prefix, name, 0u, static_cast<u32>(cut + 1));
            func_08B855E0(game, name, prefix);
            const u32 copy = frame.at(8u);
            const u32 built = frame.at(4u);
            const u32 buffer = frame.at(0x18u);
            for (u32 counter = 0u;; ++counter) {
                func_08A69654(game, copy, name);
                func_08A6A23C(game, self, copy);
                func_08A69D68(game, copy);
                func_08A7D5FC(game, table, object, self);
                if (word(game, object) == 0u) break;
                gt_libc_snprintf(game, buffer, 0x20u, 0x08CB14A4u, counter);
                func_08B88F44(game, built, prefix);
                const u32 length = gt_libc_strlen(game, buffer);
                func_08BEED1C(game, built, buffer, length);
                func_08B855E0(game, name, built);
                release_string(game, built, kEmpty, kFree, frame.at(2u));
            }
            release_string(game, prefix, kEmpty, kFree, frame.at(1u));
            release_string(game, name, kEmpty, kFree, frame.at(0u));
        }
        gt_core_holder_destroy(game, object);
    }
}

// func_08C30F28(vector, position, count, value): the libstdc++ vector<string>::_M_fill_insert (elements are 4-byte string
// pointers; vector = {begin, end, capacity}). Nothing for count 0. With room: a frame copy of *value (func_08B88F44);
// when more elements follow the position than count, the last `count` are copied up (func_08C30DAC), the earlier ones
// moved backward by string assignment (func_08B855E0) and the gap filled with the copy (func_08C30ED8); otherwise the
// surplus copies of the value are made at the end (func_08C30E0C), the tail copied after them (func_08C30E74) and the
// old gap filled; the copy is released last. Full: the length is checked (func_08B5ADDC(0x08CB2F1C) beyond 0x3FFFFFFF
// elements), a block of size + max(size, count) elements allocated (func_08A5BC20), the front copied (func_08C30A6C), count
// copies of the value made (func_08C30D44), the rest copied (func_08C30A6C), the old range destroyed (func_08C2FBF8) and
// freed (func_08A5BC54), the vector updated; v0 = block + bytes.
GT_FUNCTION(0x08C30F28u, func_08C30F28, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x40u);
    if (count == 0u) return;
    if (static_cast<u32>(signed_of(word(game, vector + 8u) - word(game, vector + 4u)) >> 2) >= count) {
        const u32 copy = frame.at(8u);
        func_08B88F44(game, copy, value);
        const u32 end = word(game, vector + 4u);
        u32 after = static_cast<u32>(signed_of(end - position) >> 2);
        if (count < after) {
            func_08C30DAC(game, end - count * 4u, end, end);
            const u32 new_end = word(game, vector + 4u) + count * 4u;
            u32 source = end - count * 4u;
            after = static_cast<u32>(signed_of(source - position) >> 2);
            put(game, vector + 4u, new_end);
            if (signed_of(after) > 0) {
                u32 target = end - 4u;
                for (u32 moved = 1u;; ++moved) {
                    source -= 4u;
                    func_08B855E0(game, target, source);
                    if (moved == after) break;
                    target -= 4u;
                }
            }
            func_08C30ED8(game, position, position + count * 4u, copy);
        } else {
            func_08C30E0C(game, end, count - after, copy);
            const u32 moved_end = word(game, vector + 4u) + (count - after) * 4u;
            put(game, vector + 4u, moved_end);
            func_08C30E74(game, position, end, moved_end);
            put(game, vector + 4u, word(game, vector + 4u) + after * 4u);
            func_08C30ED8(game, position, end, copy);
        }
          // the empty-rep compare
        release_string(game, copy, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
        return;
    }
    const u32 size = static_cast<u32>(signed_of(word(game, vector + 4u) - word(game, vector)) >> 2);
    if (0x3FFFFFFFu - size < count) func_08B5ADDC(game, 0x08CB2F1Cu);
    const u32 bigger = size < count ? count : size;
    const u32 grown = size + bigger;
    const u32 bytes = grown < size ? 0xFFFFFFFCu : grown << 2;
    const u32 block = func_08A5BC20(game, bytes, 4u);
    const u32 middle = func_08C30A6C(game, word(game, vector), position, block);
    func_08C30D44(game, middle, count, value);
    const u32 finish = func_08C30A6C(game, position, word(game, vector + 4u), middle + count * 4u);
    func_08C2FBF8(game, word(game, vector), word(game, vector + 4u));
    const u32 begin = word(game, vector);
    if (begin != 0u) {
        func_08A5BC54(game, begin);
    }
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, finish);
    put(game, vector, block);
}

} // namespace gt::game
