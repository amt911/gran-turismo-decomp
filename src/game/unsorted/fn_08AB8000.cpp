// Functions from 08AB8000 on, in address order.
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08AB836C: skips the blanks (space, tab, LF, CR) of the string whose pointer is at word(a0 + 4) and stores the advanced pointer
// back there. v1 is the character it stopped on (v0 is 0x20 or 0x0D then). A null pointer returns at once.
GT_FUNCTION(0x08AB836Cu, func_08AB836C, Void, (Game &game, u32 self)) {
    u32 cursor = word(game, self + 4u);
    if (cursor == 0u) return;
    u32 character = static_cast<u32>(s8_at(game, cursor));
    while (character != 0u) {
        cursor += 1u;
        if (character != 0x20u && character != 9u && character != 0xAu && character != 0xDu) {
            return;
        }
        put(game, self + 4u, cursor);
        character = static_cast<u32>(s8_at(game, cursor));
    }
}

// func_08AB8430(tokenizer, keep_quotes) -> the next token of the tokenizer {+4: cursor, +8: token count, +0xC: the byte
// that ended the token}, or 0 at the end: blanks are skipped (func_08AB836C). A token opening with " or ' runs to the
// matching quote (func_08B7BA50 = strchr from just after the opening quote); without keep_quotes the quotes are cut off
// and the closing one becomes the terminator; with keep_quotes the quotes stay and a quote right after the closing one
// searches again from the token start. Any other token is scanned by func_08AB83CC and its end byte is saved and replaced
// by a terminator. The token count goes up.
GT_FUNCTION(0x08AB8430u, func_08AB8430, Word, (Game &game, u32 tokenizer, u32 a1)) {
    const u32 keep = a1 & 0xFFu;
    Frame frame(game, 0x10u);
    put8(game, tokenizer + 0xCu, 0u);
    func_08AB836C(game, tokenizer);
    const u32 cursor = word(game, tokenizer + 4u);
    if (cursor == 0u) return 0u;
    u32 quote = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, cursor))));
    if (quote == 0u) return 0u;
    u32 start = cursor;
    bool scan_word = true;
    if (quote == 0x22u || quote == 0x27u) {
        scan_word = false;
        if (keep == 0u) start = cursor + 1u;
        u32 from = cursor + 1u;
        for (;;) {
            const u32 close = func_08B7BA50(game, from, quote);
            put(game, tokenizer + 4u, close);
            if (keep == 0u) {
                if (close != 0u) {
                    put8(game, close, 0u);
                    put(game, tokenizer + 4u, close + 1u);
                }
                break;
            }
            if (close == 0u || static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, close)))) == 0u) break;
            put(game, tokenizer + 4u, close + 1u);
            const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, close + 1u))));
            if (next == 0u) break;
            if (next == 0x27u || next == 0x22u) {
                quote = next;
                from = start + 1u;
                continue;
            }
            scan_word = true;
            break;
        }
    }
    if (scan_word) {
        func_08AB83CC(game, tokenizer);
        const u32 end = word(game, tokenizer + 4u);
        put8(game, tokenizer + 0xCu, u8_at(game, end));
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, end)))) != 0u) {
            put8(game, end, 0u);
            put(game, tokenizer + 4u, end + 1u);
        }
    }
    put(game, tokenizer + 8u, word(game, tokenizer + 8u) + 1u);
    return start;
}

// func_08AB856C(this) -> func_08AB8430(this, 0), or the constant 0x08C90518 when that answers 0.
GT_FUNCTION(0x08AB856Cu, func_08AB856C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08AB8430(game, a0, 0u);
    return result != 0u ? result : 0x08C90518u;
}

GT_FUNCTION(0x08AB8594u, func_08AB8594, Word, (Game &game, u32 self)) {
    return word(game, self + 4u);
}

// func_08AB8644(out): *out = the global object 0x08CFF980 (a new 16608-byte object, func_08B62344, constructed with
// func_08AD31E0, the first time).
GT_FUNCTION(0x08AB8644u, func_08AB8644, Void, (Game &game, u32 out)) {
    u32 object = word(game, 0x08CFF980u);
    if (object == 0u) {
        Frame frame(game, 0x10u);
        object = static_cast<u32>(func_08B62344(game, 16608u));
        (void)func_08AD31E0(game, object);
        put(game, 0x08CFF980u, object);
    }
    put(game, out, object);
}

GT_FUNCTION(0x08AB86A0u, func_08AB86A0, Void, (Game &)) {
}

GT_FUNCTION(0x08AB86A8u, func_08AB86A8, Void, (Game &)) {
}

// func_08AB86B0(this): func_08AD1BCC(the word +0x0) (tail call).
GT_FUNCTION(0x08AB86B0u, func_08AB86B0, Void, (Game &game, u32)) {
    func_08AD1BCC(game);
}

GT_FUNCTION(0x08AB86B8u, func_08AB86B8, Void, (Game &game, u32 self, float f0)) {
    func_08AD2B50(game, word(game, self), f0);
}

// func_08AB86C0(this, const word *p) -> this, after func_08AD2D48(this, *p).
GT_FUNCTION(0x08AB86C0u, func_08AB86C0, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08AD2D48(game, self, word(game, a1));
    }
}

GT_FUNCTION(0x08AB86ECu, func_08AB86EC, Word, (Game &)) {
    return 128u;
}

// func_08AC26BC with other constants:
GT_FUNCTION(0x08AB86F4u, func_08AB86F4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return u16_at(game, kept_v1 + 624u);
}

GT_FUNCTION(0x08AB8700u, func_08AB8700, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return u16_at(game, kept_v1 + 626u);
}

GT_FUNCTION(0x08AB870Cu, func_08AB870C, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return u16_at(game, kept_v1 + 628u);
}

GT_FUNCTION(0x08AB8718u, func_08AB8718, Word, (Game &)) {
    return 1u;
}

// Byte setters of *this: func_08AB8720 (sets +0x249), func_08AB8858(this, value) (+0x278).
GT_FUNCTION(0x08AB8720u, func_08AB8720, Void, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    put8(game, kept_v1 + 0x249u, 1u);
}

GT_FUNCTION(0x08AB8730u, func_08AB8730, Void, (Game &game, u32 self, u32 a1)) {
    func_08AD17C4(game, word(game, self + 0x00000000u), a1);
}

GT_FUNCTION(0x08AB8738u, func_08AB8738, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 600u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB8744u, func_08AB8744, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(600));
}

GT_FUNCTION(0x08AB8750u, func_08AB8750, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 604u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB875Cu, func_08AB875C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(604));
}

GT_FUNCTION(0x08AB8768u, func_08AB8768, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 608u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB8774u, func_08AB8774, Void, (Game &)) {
}

GT_FUNCTION(0x08AB877Cu, func_08AB877C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB8784u, func_08AB8784, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 592u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB8790u, func_08AB8790, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(592));
}

GT_FUNCTION(0x08AB879Cu, func_08AB879C, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 596u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB87A8u, func_08AB87A8, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(596));
}

GT_FUNCTION(0x08AB87B4u, func_08AB87B4, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 612u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB87C0u, func_08AB87C0, Word, (Game &game, u32 a0, u32 a1, float f0)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0); result = answer;
    put8(game, answer + 0x27Au, a1);
    put(game, answer + 0x268u, bits_of(f0));
    return result;
}

GT_FUNCTION(0x08AB87D0u, func_08AB87D0, Word, (Game &game, u32 self, float f0)) {
    return func_08AD1D20(game, word(game, self), f0);
}

GT_FUNCTION(0x08AB87D8u, func_08AB87D8, Float, (Game &game, u32 self)) {
    return func_08AD1D2C(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08AB87ECu, func_08AB87EC, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(648));
}

GT_FUNCTION(0x08AB8804u, func_08AB8804, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(644));
}

GT_FUNCTION(0x08AB8810u, func_08AB8810, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 652u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB881Cu, func_08AB881C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(652));
}

GT_FUNCTION(0x08AB8828u, func_08AB8828, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 656u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB8834u, func_08AB8834, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(656));
}

GT_FUNCTION(0x08AB8840u, func_08AB8840, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 664u, value);
    return word(game, self);
}

GT_FUNCTION(0x08AB884Cu, func_08AB884C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self) + static_cast<std::uint32_t>(664));
}

GT_FUNCTION(0x08AB8858u, func_08AB8858, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    put8(game, object + 0x278u, static_cast<u8>(a1));
}

GT_FUNCTION(0x08AB8864u, func_08AB8864, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return u8_at(game, kept_v1 + 0x278u);
}

// func_08AB8870(this): the byte +0x279 of the object +0x0 = 1.
GT_FUNCTION(0x08AB8870u, func_08AB8870, Void, (Game &game, u32 a0)) {
    put8(game, word(game, a0) + 633u, 1u);
}

GT_FUNCTION(0x08AB8880u, func_08AB8880, Void, (Game &game, u32 self)) {
    func_08AD1BDC(game);
}

GT_FUNCTION(0x08AB8888u, func_08AB8888, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5EC0u);
    return 0x08CD5EC0u;
}

GT_FUNCTION(0x08AB8898u, func_08AB8898, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5EC0u);
    return 0x08CD5EC0u;
}

GT_FUNCTION(0x08AB88A8u, func_08AB88A8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5EC0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AB88B8u, func_08AB88B8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5EA8u);
    put(game, a0 + 4u, 0u);
    return 0x08CD5EA8u;
}

GT_FUNCTION(0x08AB88CCu, func_08AB88CC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD5EA8u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08AB88DCu, func_08AB88DC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD5EA8u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08AB88ECu, func_08AB88EC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5EA8u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AB8920u, func_08AB8920, Void, (Game &)) {
}

GT_FUNCTION(0x08AB8928u, func_08AB8928, Word, (Game &)) {
    return 0u;
}

// func_08AB8930(holder, -, value): func_08AD10F4(&object->block1D0, value).
GT_FUNCTION(0x08AB8930u, func_08AB8930, Void, (Game &game, u32 a0, u32, u32 a2)) {
    func_08AD10F4(game, word(game, a0) + 0x1D0u, a2);
}

// Readers: func_08AB8940 (*this + 0x210), func_0889410C (*this + 0x4), func_08AB8718 (1),
// func_08917898 (the byte at +0x19), func_088D4FC0 / func_08AB8864 (the byte at +0x75 / +0x278 of
// *this), race_parameter::lucky_slot_id (the signed byte at +0x25 of *this), race_parameter::with_ghost (whether the byte at
// +0x4F of *this is set).
GT_FUNCTION(0x08AB8940u, func_08AB8940, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 0x210u;
}

GT_FUNCTION(0x08AB894Cu, func_08AB894C, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(540);
}

GT_FUNCTION(0x08AB8958u, func_08AB8958, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(552);
}

GT_FUNCTION(0x08AB8964u, func_08AB8964, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(564);
}

GT_FUNCTION(0x08AB8970u, func_08AB8970, Void, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self);
    put_float(game, inner + 580u, value);
}

// func_08AB897C(holder, -, flag, value in $f12): the object's block at +0x1D0: byte +0x78 = flag, float +0x70 = value.
GT_FUNCTION(0x08AB897Cu, func_08AB897C, Word, (Game &game, u32 a0, u32, u32 a2, float f0)) {
    const u32 block = word(game, a0) + 0x1D0u;
    put8(game, block + 0x78u, static_cast<u8>(a2));
    put(game, block + 0x70u, std::bit_cast<u32>(f0));
    return block;
}

// func_08AB8990(holder, -, int *flag) -> the float at +0x70 of the object's block at +0x1D0, and
// *flag = the block's byte at +0x78 when flag isn't null (func_08AB897C's getter).
GT_FUNCTION(0x08AB8990u, func_08AB8990, Float, (Game &game, u32 a0, u32, u32 a2)) {
    u32 answer = 0u;
    const u32 object = word(game, a0);
    const u32 block = object + 0x1D0u;
    if (a2 != 0u) {
        answer = u8_at(game, block + 0x78u);
        put(game, a2, answer);
    }
    return float_at(game, block + 0x70u);
}

GT_FUNCTION(0x08AB89ACu, func_08AB89AC, Word, (Game &game, u32 self)) {
    return func_08AD156C(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08AB89B4u, func_08AB89B4, Void, (Game &game, u32 self)) {
    func_08AD1960(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08AB89BCu, func_08AB89BC, Void, (Game &game, u32 self)) {
    func_08AD1660(game, word(game, self));
}

GT_FUNCTION(0x08AB89C4u, func_08AB89C4, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    func_08AD1990(game, word(game, self), f0, f1, f2);
}

GT_FUNCTION(0x08AB89CCu, func_08AB89CC, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    func_08AD1740(game, word(game, self), f0, f1, f2);
}

GT_FUNCTION(0x08AB89D4u, func_08AB89D4, Void, (Game &)) {
}

GT_FUNCTION(0x08AB89DCu, func_08AB89DC, Void, (Game &game, u32 self, float f0)) {
    func_08AD1AB8(game, word(game, self + 0x00000000u), f0);
}

GT_FUNCTION(0x08AB89E4u, func_08AB89E4, Void, (Game &game, u32 self, float f0)) {
    func_08AD1B14(game, word(game, self + 0x00000000u), f0);
}

GT_FUNCTION(0x08AB89ECu, func_08AB89EC, Void, (Game &game, u32 self, float f0)) {
    func_08AD1B70(game, word(game, self + 0x00000000u), f0);
}

GT_FUNCTION(0x08AB89F4u, func_08AB89F4, Void, (Game &game, u32 self, u32 a1)) {
    func_08AD1A3C(game, word(game, self), a1);
}

GT_FUNCTION(0x08AB89FCu, func_08AB89FC, Void, (Game &game, u32 self)) {
    func_08AD1528(game, word(game, self));
}

GT_FUNCTION(0x08AB8A04u, func_08AB8A04, Void, (Game &game, u32 a0, u32, u32 v)) {
    const u32 object = word(game, a0);
    for (u32 k = 0u; k < 3u; ++k) put(game, object + 0x234u + k * 4u, word(game, v + k * 4u));
}

GT_FUNCTION(0x08AB8A28u, func_08AB8A28, Void, (Game &game, u32 a0, u32, u32 v)) {
    const u32 object = word(game, a0);
    for (u32 k = 0u; k < 3u; ++k) put(game, object + 0x210u + k * 4u, word(game, v + k * 4u));
}

// func_08AB8A04 with other constants:
GT_FUNCTION(0x08AB8A4Cu, func_08AB8A4C, Void, (Game &game, u32 a0, u32, u32 v)) {
    const u32 object = word(game, a0);
    for (u32 k = 0u; k < 3u; ++k) put(game, object + 0x21Cu + k * 4u, word(game, v + k * 4u));
}

GT_FUNCTION(0x08AB8A70u, func_08AB8A70, Void, (Game &game, u32 a0, u32, u32 v)) {
    const u32 object = word(game, a0);
    for (u32 k = 0u; k < 3u; ++k) put(game, object + 0x228u + k * 4u, word(game, v + k * 4u));
}

// Field 0x2ACu of the object at +0x0.
GT_FUNCTION(0x08AB8A94u, func_08AB8A94, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x0u);
    return static_cast<u32>(s16_at(game, object + 0x2ACu));
}

GT_FUNCTION(0x08AB8AFCu, func_08AB8AFC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5EA8u);
    put(game, a0 + 4u, 0u);
    return 0x08CD5EA8u;
}

// func_08AB8B80 with other constants:
GT_FUNCTION(0x08AB8B64u, func_08AB8B64, Void, (Game &game, u32 a0)) {
    put(game, a0 + 12u, 0x3F800000u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 8u, 0x3F800000u);
}

// func_08AB8B80(this): +0xC = 1.0, +0x0 = +0x4 = 0, +0x8 = 1.0.
GT_FUNCTION(0x08AB8B80u, func_08AB8B80, Void, (Game &game, u32 a0)) {
    put(game, a0 + 12u, 0x3F800000u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 8u, 0x3F800000u);
}

// Zeroes eight words at a0.
GT_FUNCTION(0x08AB8B9Cu, func_08AB8B9C, DoubleWord, (Game &game, u32 base)) {
    for (u32 index = 0; index < 8u; ++index) put(game, base + index * 4u, 0u);
    return pair(8u, 8u);
}

// Zeroes eight words at a0.
GT_FUNCTION(0x08AB8BBCu, func_08AB8BBC, DoubleWord, (Game &game, u32 base)) {
    for (u32 index = 0; index < 8u; ++index) put(game, base + index * 4u, 0u);
    return pair(8u, 8u);
}

// func_08AB8BDC(this, dt): moves the value at +0x0 towards the target at +0x4 by rate +0x8 (up) or +0xC
// (down) times dt, without overshooting.
GT_FUNCTION(0x08AB8BDCu, func_08AB8BDC, Void, (Game &game, u32 self, float dt)) {
    const float value = float_at(game, self);
    const float target = float_at(game, self + 0x4u);
    float next;
    if (0.0f <= target - value) {
        next = value + hot::psp_mul(dt, float_at(game, self + 0x8u));
        if (!(next < target)) next = target;
    } else {
        next = value - hot::psp_mul(float_at(game, self + 0xCu), dt);
        if (next < target) next = target;
    }
    put(game, self, std::bit_cast<u32>(next));
}

GT_FUNCTION(0x08AB9110u, func_08AB9110, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9118u, func_08AB9118, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9184u, func_08AB9184, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5F28u);
    func_08AB93F4(game, self);
}

GT_FUNCTION(0x08AB9194u, func_08AB9194, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5F28u);
    func_08AB93F4(game, self);
}

GT_FUNCTION(0x08AB91A4u, func_08AB91A4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5F28u);
    {
        Frame frame(game, 0x10u);
        func_08AB93F4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AB925Cu, func_08AB925C, Void, (Game &game, u32 a0)) {
    put(game, a0 + 12u, 0u);
    put(game, a0 + 0x0u, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0x8u, 0u);
}

GT_FUNCTION(0x08AB9270u, func_08AB9270, Void, (Game &game, u32 a0)) {
    put(game, a0 + 12u, 0u);
    put(game, a0 + 0x0u, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0x8u, 0u);
}

// func_08AB9284(this): constructor — base func_08AB94A4, vtable 0x08CD5F28, +0x10..+0x20 cleared.
GT_FUNCTION(0x08AB9284u, func_08AB9284, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08AB94A4(game, self);
    }
    put(game, self, 0x08CD5F28u);
    for (const u32 at : {32u, 16u, 20u, 24u, 28u}) put(game, self + at, 0u);
}

// func_08AB93B4(this): v0 = the byte this[0xC]; when set, kNodeFree(this[4]) and this[8] = this[4] = this[0xC] = 0 (the call's result is v0); this[0xD] = 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the byte set (the routes only see 0: v0 = 0, only this[0xD] cleared). The set side (kNodeFree(this[4]), then
// sw this[8] = 0, sw this[4] = 0, sb this[0xC] = 0) is checked against the asm only.
GT_FUNCTION(0x08AB93B4u, func_08AB93B4, Void, (Game &game, u32 self)) {
    const u32 flag = u8_at(game, self + 0xCu);
    if (flag != 0u) {
        {
            Frame frame(game, 0x10u);
            gt_libc_free(game, word(game, self + 4u));
        }
        put(game, self + 8u, 0u);
        put(game, self + 4u, 0u);
        put8(game, self + 0xCu, 0u);
    }
    put8(game, self + 0xDu, 0u);
}

GT_FUNCTION(0x08AB93F4u, func_08AB93F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5F38u);
    func_08AB93B4(game, self);
}

GT_FUNCTION(0x08AB9404u, func_08AB9404, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5F38u);
    func_08AB93B4(game, self);
}

GT_FUNCTION(0x08AB9414u, func_08AB9414, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5F38u);
    {
        Frame frame(game, 0x10u);
        func_08AB93B4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AB94A4u, func_08AB94A4, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5F38u);
    put8(game, a0 + 0xDu, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 8u, 0u);
    put8(game, a0 + 0xCu, 0u);
}

GT_FUNCTION(0x08AB94C4u, func_08AB94C4, Void, (Game &game, u32 self)) {
    constexpr u32 kVtable5F38 = 0x08CD5F38u;
    {
        put(game, self, kVtable5F38);
    }
    put8(game, self + 0xDu, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put8(game, self + 0xCu, 0u);
}

GT_FUNCTION(0x08AB94E4u, func_08AB94E4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5F48u);
    return 0x08CD5F48u;
}

GT_FUNCTION(0x08AB94F4u, func_08AB94F4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5F48u);
    return 0x08CD5F48u;
}

GT_FUNCTION(0x08AB9504u, func_08AB9504, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5F48u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AB9514u, func_08AB9514, Void, (Game &)) {
}

GT_FUNCTION(0x08AB951Cu, func_08AB951C, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9524u, func_08AB9524, Void, (Game &)) {
}

GT_FUNCTION(0x08AB952Cu, func_08AB952C, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9534u, func_08AB9534, Void, (Game &)) {
}

GT_FUNCTION(0x08AB953Cu, func_08AB953C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9544u, func_08AB9544, Word, (Game &)) {
    return 0x08CB4318u;
}

GT_FUNCTION(0x08AB9550u, func_08AB9550, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9558u, func_08AB9558, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9560u, func_08AB9560, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9568u, func_08AB9568, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9570u, func_08AB9570, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9578u, func_08AB9578, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9580u, func_08AB9580, Word, (Game &)) {
    return 0u;
}

// func_08B1C3E4 with other constants:
GT_FUNCTION(0x08AB95FCu, func_08AB95FC, DoubleWord, (Game &game, u32 a0, u32 a1)) {
    return func_08B1C590(game, 0x08CFF9F0u, a1, a0, a1);
}

// func_08B1C47C with other constants:
GT_FUNCTION(0x08AB9610u, func_08AB9610, Void, (Game &game)) {
    func_08B1C820(game, 0x08CFF9F0u, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// Stores two words and initialises the member at +8 from the object.
GT_FUNCTION(0x08AB9688u, func_08AB9688, Void, (Game &game, u32 self, u32 a1, u32 second)) {
    put(game, self, a1);
    put(game, self + 0x4u, second);
    func_08C3C040(game, self + 0x8u, self);
}

// Copies a pair into a0, then tail calls with the parts 8 bytes further on.
GT_FUNCTION(0x08AB96A0u, func_08AB96A0, Void, (Game &game, u32 out, u32 in)) {
    const u32 second = word(game, in + 4u);
    const u32 first = word(game, in);
    put(game, out + 4u, second);
    put(game, out, first);
    func_08C3C040(game, out + 8u, out);
}

// func_08B0D8C0 with other constants:
GT_FUNCTION(0x08AB96F4u, func_08AB96F4, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = ((0x08D7717Cu + 0x8000u) & 0xFFFF0000u);
    for (u32 node = word(game, 0x08D7717Cu); node != 0u;) {
        const u32 object = word(game, node + 4u);
        const u32 table = word(game, object);
        result = call_pointer(game, word(game, table + 0x18u), {object}).v0;
        const u32 next = word(game, node + 0u);
        node = next;
    }
    return result;
}

// 0x08AB9740: the same list, virtual +0x1C.
GT_FUNCTION(0x08AB9740u, func_08AB9740, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        low_word_before(game, 0x08D70000u); result = 0x08D70000u;
        for (u32 node = word(game, 0x08D7717Cu); node != 0u; node = word(game, node + 0u)) {
            const u32 object = word(game, node + 4u);
            const u32 vtable = word(game, object);
            result = call_pointer(game, word(game, vtable + 0x1Cu), {object}).v0;
        }
    }
    return result;
}

// func_08AB978C(value in $f12): calls the virtual at +0x20 of every object in another global list with
// `value`.
GT_FUNCTION(0x08AB978Cu, func_08AB978C, Void, (Game &game, float value)) {
    constexpr u32 kListHeadE = 0x08D7717Cu;
    Frame frame(game, 0x20u);
    for (u32 node = word(game, kListHeadE); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 0x4u);
        call_pointer(game, word(game, word(game, object) + 0x20u), {object}, {value});
    }
}

// 0x08AB97E0: the list at 0x08D7717C (node: next +0, item +4); the vtable slot 0x24 of each item answering nonzero gives 1; else 0.
GT_FUNCTION(0x08AB97E0u, func_08AB97E0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, 0x08D7717Cu);
    while (node != 0u) {
        const u32 item = word(game, node + 4u);
        const u32 answer = call_pointer(game, word(game, word(game, item) + 0x24u), {item}).v0;
        if (answer != 0u) {
            return 1u;
        }
        node = word(game, node);
    }
    return 0u;
}

// func_08AB983C() -> the first non-zero virtual +0x28 among the listeners at kListeners, else 0.
GT_FUNCTION(0x08AB983Cu, func_08AB983C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    constexpr u32 kListeners = 0x08D7717Cu;
    result = 0u;
    Frame frame(game, 0x10u);
    for (u32 node = word(game, kListeners); node != 0u; node = word(game, node)) {
        const u32 listener = word(game, node + 0x4u);
        answer = call_pointer(game, word(game, word(game, listener) + 0x28u), {listener}).v0; result = answer;
        if (answer != 0u) return result;
    }
    return result;
}

// func_08AB9894(x): the virtual +0x2C of each object of the chain at 0x08D7717C with x.
GT_FUNCTION(0x08AB9894u, func_08AB9894, Void, (Game &game, u32 x)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D7717Cu); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 4u);
        if (true)
            (void)call_pointer(game, word(game, word(game, object) + 44u), {object, x});
        else
            (void)call_pointer(game, word(game, word(game, object) + 44u), {object});
    }
}

// 0x08AB994C: walks the global list at 0x08D7717C (a node: next at +0, object at +4) and calls the virtual at slot
// +0x34 of each object's vtable with the object in a0. v0 is the last call's result; an empty list leaves the `lui`'s
// own value, high_half(0x08D7717C) = 0x08D70000.
GT_FUNCTION(0x08AB994Cu, func_08AB994C, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = ((0x08D7717Cu + 0x8000u) & 0xFFFF0000u);
    for (u32 node = word(game, 0x08D7717Cu); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 4u);
        result = call_pointer(game, word(game, word(game, object) + 0x34u), {object}).v0;
    }
    return result;
}

// 0x08AB9998 (a0 = self, a1 = arg): for each node of the list at 0x08D7717C: obj = word(node+4);
// r = slot 0x38 of obj's vtable(obj, self, arg); a non-zero r is returned. Otherwise v0 = 0.
GT_FUNCTION(0x08AB9998u, func_08AB9998, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, 0x08D7717Cu);
    while (node != 0u) {
        const u32 obj = word(game, node + 4u);
        const u32 target = word(game, word(game, obj) + 0x38u);
        const u32 r = call_pointer(game, target, {obj, self, arg}).v0;
        if (r != 0u) {
            return r;
        }
        node = word(game, node);
    }
    return 0u;
}

// Walks the global list head 0x08D7717C (node +4 = object, +0 = next), calling each object's vtable slot 0x3C with
// (object, low byte of this).
GT_FUNCTION(0x08AB9A08u, func_08AB9A08, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    const u32 flag = a0 & 0xFFu;
    Frame frame(game, 0x10u);
    result = 0x08D70000u;  // v0 left by the lui of the global's address when the list is empty
    u32 node = word(game, 0x08D7717Cu);
    while (node != 0u) {
        const u32 obj = word(game, node + 4u);
        const u32 fn = word(game, word(game, obj) + 0x3Cu);
        result = call_pointer(game, fn, {obj, flag}).v0;
        node = word(game, node);
    }
    return result;
}

// func_08AB9688 with other constants:
GT_FUNCTION(0x08AB9A5Cu, func_08AB9A5C, Void, (Game &game, u32 self, u32 a1, u32 second)) {
    put(game, self, a1);
    put(game, self + 0x4u, second);
    func_08C3C040(game, self + 0x8u, self);
}

// Copies the pair from a1 into a0 and tail-calls func_08C3C040 on the sub-object at +8 with a0.
GT_FUNCTION(0x08AB9A74u, func_08AB9A74, Void, (Game &game, u32 self, u32 a1)) {
    const u32 first = word(game, a1 + 0x4u);
    const u32 second = word(game, a1);
    put(game, self + 0x4u, first);
    put(game, self, second);
    func_08C3C040(game, self + 0x8u, self);
}

GT_FUNCTION(0x08AB9A94u, func_08AB9A94, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9A9Cu, func_08AB9A9C, Void, (Game &game)) {
    constexpr u32 kListHeadB = 0x08CFF98Cu, kListLockB = 0x08CFF994u;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kListLockB);
        for (u32 node = word(game, kListHeadB); node != 0u;) {
            const u32 entry = word(game, node);
            const u32 next = word(game, node + 0x8u);
            const u32 function = word(game, entry);
            if (function != 0u) (void)call_pointer(game, function, {word(game, entry + 0x4u)});
            node = next;
        }
    }
    gt_libc_page_heap_heap_unlock(game, kListLockB);
}

// func_08AB9C48 / func_08AB9A9C(): run the callbacks of two global lists ({function, argument}
// entries, next at +8), each under its lock.
GT_FUNCTION(0x08AB9C48u, func_08AB9C48, Void, (Game &game)) {
    constexpr u32 kListHeadA = 0x08CFF9C0u, kListLockA = 0x08CFF9C8u;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kListLockA);
        for (u32 node = word(game, kListHeadA); node != 0u;) {
            const u32 entry = word(game, node);
            const u32 next = word(game, node + 0x8u);
            const u32 function = word(game, entry);
            if (function != 0u) (void)call_pointer(game, function, {word(game, entry + 0x4u)});
            node = next;
        }
    }
    gt_libc_page_heap_heap_unlock(game, kListLockA);
}

GT_FUNCTION(0x08AB9CB0u, func_08AB9CB0, Void, (Game &game)) {
    constexpr u32 kListeners = 0x08D7717Cu;
    Frame frame(game, 0x10u);
    for (u32 node = word(game, kListeners); node != 0u; node = word(game, node)) {
        const u32 listener = word(game, node + 0x4u);
        call_pointer(game, word(game, word(game, listener) + 0x18u), {listener});
    }
}

// Listener broadcasts: func_08AB9CFC (virtual +0x1C), func_08AB9CB0 (+0x18).
GT_FUNCTION(0x08AB9CFCu, func_08AB9CFC, Word, (Game &game)) {
    u32 result = 0u;
    constexpr u32 kListeners = 0x08D7717Cu;
    result = 0x08D70000u;
    Frame frame(game, 0x10u);
    for (u32 node = word(game, kListeners); node != 0u; node = word(game, node)) {
        const u32 listener = word(game, node + 0x4u);
        result = call_pointer(game, word(game, word(game, listener) + 0x1Cu), {listener}).v0;
    }
    return result;
}

GT_FUNCTION(0x08AB9E30u, func_08AB9E30, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5FB8u);
    return 0x08CD5FB8u;
}

GT_FUNCTION(0x08AB9E40u, func_08AB9E40, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5FB8u);
    return 0x08CD5FB8u;
}

GT_FUNCTION(0x08AB9E50u, func_08AB9E50, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5FB8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AB9E60u, func_08AB9E60, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E68u, func_08AB9E68, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E70u, func_08AB9E70, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E78u, func_08AB9E78, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E80u, func_08AB9E80, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9E88u, func_08AB9E88, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9E90u, func_08AB9E90, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E98u, func_08AB9E98, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9EA0u, func_08AB9EA0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9EA8u, func_08AB9EA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9EB0u, func_08AB9EB0, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9EB8u, func_08AB9EB8, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9EC0u, func_08AB9EC0, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9EC8u, func_08AB9EC8, Void, (Game &)) {
}

// func_08AB9EF0(x) -> the first object (+0x0) of the chain (next at +0x8) at 0x08CFFA24 whose virtual +0x24 (object, x) is non-zero, else 0.
GT_FUNCTION(0x08AB9EF0u, func_08AB9EF0, Word, (Game &game, u32 x)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = 0u;
    for (u32 node = word(game, 0x08CFFA24u); node != 0u; node = word(game, node + 8u)) {
        const u32 object = word(game, node);
        if ((result = call_pointer(game, word(game, word(game, object) + 36u), {object, x}).v0) != 0u) {
            return object;
        }
    }
    return result;
}

GT_FUNCTION(0x08ABA11Cu, func_08ABA11C, Word, (Game &game)) {
    u32 result = 0u;
    constexpr u32 kHi0x08D0 = 0x08D00000u;
    Frame frame(game, 0x10u);
    result = kHi0x08D0;
    {
        u32 head = word(game, 0x08CFFA28u);
        for (u32 node = head; node != 0u; node = word(game, node + 0x4u)) {
            const u32 object = word(game, node + 0x0u);
            result = call_pointer(game, word(game, word(game, object) + 0xCu), {object}).v0;
        }
    }
    return result;
}

GT_FUNCTION(0x08ABA168u, func_08ABA168, Word, (Game &game)) {
    u32 result = 0u;
    constexpr u32 kHi0x08D0 = 0x08D00000u;
    Frame frame(game, 0x10u);
    result = kHi0x08D0;
    {
        u32 head = word(game, 0x08CFFA24u);
        for (u32 node = head; node != 0u; node = word(game, node + 0x8u)) {
            const u32 object = word(game, node + 0x0u);
            result = call_pointer(game, word(game, word(game, object) + 0x8u), {object}).v0;
        }
    }
    return result;
}

// Static constructor/destructor entry of the object at 0x08CFFA20.
GT_FUNCTION(0x08ABA200u, func_08ABA200, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08C3C140(game, 0x08CFFA20u);
        return 0xFFFFu;
    }
    if (phase != 0u || priority != 0xFFFFu) return 0xFFFFu;
    put(game, 0x08CFFA20u, 0x08CD6008u);
    return func_08B1FD74(game, 0x08CFFA20u);
}

GT_FUNCTION(0x08ABA314u, func_08ABA314, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    {
        for (u32 node = word(game, 0x08CFFA28u); node != 0u; node = word(game, node + 4u)) {
            const u32 object = word(game, node);
            call_pointer(game, word(game, word(game, object) + 0xCu), {object});
        }
    }
}

// 0x08ABA360: for every node of the list 0x08CFFA24 (next at +8), the virtual at +0x10 of the vtable of node[0] is called
// with that object in a0. v0 = the last call's.
GT_FUNCTION(0x08ABA360u, func_08ABA360, Void, (Game &game)) {
      // the `lui v0` (HI of 0x08CFFA24, lo = -0x5DC): the empty list answers it
    Frame frame(game, 0x10u);
    u32 node = word(game, 0x08CFFA24u);
    while (node != 0u) {
        const u32 object = word(game, node);
        call_pointer(game, word(game, word(game, object) + 0x10u), {object});
        node = word(game, node + 8u);
    }
}

// 0x08ABA3AC: the same over 0x08CFFA28 (next at +4) with the virtual at +0x14.
GT_FUNCTION(0x08ABA3ACu, func_08ABA3AC, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    // lui $v0 leaves the high half of 0x08CFFA28 in v0 (0x08D00000, as in func_08AD08A4); the loop exits with that
    // value when the list is empty, and with the last callee's v0 otherwise.
    u32 node = word(game, 0x08CFFA28u);
    while (node != 0u) {
        const u32 object = word(game, node);
        call_pointer(game, word(game, word(game, object) + 0x14u), {object});
        node = word(game, node + 4u);
    }
}

GT_FUNCTION(0x08ABA3F8u, func_08ABA3F8, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x08ABA404u, func_08ABA404, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

// 0x08ABA43C (72 B): base init, sub-object at +0x14, byte +0x4C and words +0x40..+0x48 cleared; v0 from the last call.
GT_FUNCTION(0x08ABA43Cu, func_08ABA43C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08ABB250(game, self);
    put(game, self, 0x08CD6018u);
    result = func_08B28D34(game, self + 0x14u);
    put8(game, self + 0x4Cu, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    return result;
}

// func_08ABA484(this): func_08ABB250(this), vtable 0x08CD6018, func_08B28D34(this + 0x14), byte +0x4C = 0, +0x40 = +0x44 =
// +0x48 = 0.
GT_FUNCTION(0x08ABA484u, func_08ABA484, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08ABB250(game, self);
        put(game, self, 0x08CD6018u);
        (void)func_08B28D34(game, self + 20u);
    }
    put8(game, self + 76u, 0u);
    put(game, self + 64u, 0u);
    put(game, self + 68u, 0u);
    put(game, self + 72u, 0u);
}

GT_FUNCTION(0x08ABA4CCu, func_08ABA4CC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD6018u);
        func_08B28BE0(game);
    }
    return func_08ABB100(game, self + 0x0u);
}

GT_FUNCTION(0x08ABA504u, func_08ABA504, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD6018u);
    {
        Frame frame(game, 0x10u);
        func_08B28BE0(game);
    }
    return func_08ABB100(game, self);
}

GT_FUNCTION(0x08ABA53Cu, func_08ABA53C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6018u);
    {
        Frame frame(game, 0x10u);
        func_08B28BE0(game);
        func_08ABB100(game, self);
    }
    func_08B64654(game, self);
}

// 0x08ABA57C: 0x08AD3B00() runs first (result discarded), then 0x08B2B6F4(0x08CFFA54) makes a handle and
// 0x08B35254(handle) runs as a tail call.
GT_FUNCTION(0x08ABA57Cu, func_08ABA57C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AD3B00(game);
    const u32 handle = func_08B2B6F4(game, 0x08CFFA54u);
    frame.close();
    gt_libc_free(game, handle);
}

// func_08ABA5A8(this, name) -> 0x08CFFA8C (and the slot takes this, its +0x4 cleared) when func_08B35FD8(name,
// 0x08CB4328) is 0, else 0.
GT_FUNCTION(0x08ABA5A8u, func_08ABA5A8, Word, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    kept_v1 = 0u;
    if (gt_libc_strcmp(game, a1, 0x08CB4328u) == 0u) {
        put(game, 0x08CFFA8Cu, self);
        kept_v1 = 0x08CFFA8Cu;
        put(game, 0x08CFFA90u, 0u);
    }
    return kept_v1;
}

GT_FUNCTION(0x08ABA5F8u, func_08ABA5F8, Void, (Game &)) {
}

// Virtual call: the float moves to the second float argument, the first is 0, the flag is cut to a byte.
GT_FUNCTION(0x08ABA600u, func_08ABA600, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, float next_f1)) {
    const u32 vtable = word(game, a0);
    low_word_before(game, vtable);
    const float next_f0 = 0.0f;
    const u32 next_a3 = a3 & (0xFFu);
    return call_address(game, word(game, vtable + 0x34u), {a0, a1, a2, next_a3}, {next_f0, next_f1}).v0;
}

// Virtual call through slot +0x38 with a zero float argument.
GT_FUNCTION(0x08ABA630u, func_08ABA630, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x38u);
    low_word_before(game, vtable);
    const float next_f0 = 0.0f;
    return call_address(game, method, {a0}, {next_f0}).v0;
}

GT_FUNCTION(0x08ABA640u, func_08ABA640, Word, (Game &game)) {
    return func_08AD3BF8(game);
}

// Word +0x10 of what 08AD3C5C finds for a2; 0 when nothing.
GT_FUNCTION(0x08ABA648u, func_08ABA648, Word, (Game &game, u32, u32, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08AD3C5C(game, a2);
    u32 value = 0u;
    if (found != 0u) value = word(game, found + 0x10u);
    return value;
}

GT_FUNCTION(0x08ABA674u, func_08ABA674, Word, (Game &game, u32, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08ABA410(game, a2, a3);
    return record != 0u ? word(game, record + 0x14u) : 0u;
}

// The first word of what the lookup of a2 finds, zero when it finds nothing.
GT_FUNCTION(0x08ABA75Cu, func_08ABA75C, Word, (Game &game, u32, u32, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08AD3C14(game, a2);
    u32 value = 0u;
    if (found != 0u) value = word(game, found);
    return value;
}

GT_FUNCTION(0x08ABA788u, func_08ABA788, Word, (Game &game, u32, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08ABA410(game, a2, a3);
    return record != 0u ? word(game, record + 0x18u) : 0u;
}

GT_FUNCTION(0x08ABA7B8u, func_08ABA7B8, Word, (Game &game, u32, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08ABA410(game, a2, a3);
    return record != 0u ? word(game, record + 0x0u) : 0u;
}

GT_FUNCTION(0x08ABA7E8u, func_08ABA7E8, Word, (Game &game, u32, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08ABA410(game, a2, a3);
    return record != 0u ? word(game, record + 0x8u) : 0u;
}

// Record fields: func_08ABA818 / func_08ABA7E8 / func_08ABA7B8 / func_08ABA788 / func_08ABA674(-, -, x, y)
// -> the word at +0x1C / +0x8 / +0x0 / +0x18 / +0x14 of the record func_08ABA410(x, y) finds.
GT_FUNCTION(0x08ABA818u, func_08ABA818, Word, (Game &game, u32, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08ABA410(game, a2, a3);
    return record != 0u ? word(game, record + 0x1Cu) : 0u;
}

GT_FUNCTION(0x08ABA848u, func_08ABA848, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0xCu, 0u);
    put8(game, a0 + 0x10u, 0u);
    put(game, a0 + 0x14u, 0u);
    put(game, a0 + 0x18u, 0u);
    put(game, a0, 0u);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08ABA868 (a0 = the object): allocate one 0x80-byte block per 0x08C1A1B8(0x08CFFA70) entry
// (0x08B2B4D8(0x80, count << 7)), register it with 0x08B2B760(0x08CFFA54, block, size, 0x80) and 0x08AD3E70(),
// set byte +0x4C = 1, then build the two-word record at sp (handler 0x08ABAD68, this) and register it:
// 0x08B2E314(6, -0x40), 0x08B2E134(that) and 0x08B1B96C(sp, that, 0), stored at +0x40. v0 = that last call's.
// No branches.
GT_FUNCTION(0x08ABA868u, func_08ABA868, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 count = func_08C1A1B8(game, 0x08CFFA70u);
    const u32 size = count << 7;
    const u32 block = func_08B2B4D8(game, 0x80u, size);
    func_08B2B760(game, 0x08CFFA54u, block, size, 0x80u);
    func_08AD3E70(game);
    put8(game, self + 0x4Cu, 1u);
    put(game, frame.at(0u), 0x08ABAD68u);
    put(game, frame.at(4u), self);
    const u32 first = func_08B2E314(game, 6u, 0xFFFFFFC0u);
    const u32 second = func_08B2E134(game, first);
    const u32 handler = func_08B1B96C(game, frame.at(0u), second, 0u);
    put(game, self + 0x40u, handler);
    return handler;
}

GT_FUNCTION(0x08ABA90Cu, func_08ABA90C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 4u, value);
}

// 0x08ABA914: runs 0x08ABA404(a0) under the 0x08CFFA2C lock: locked with 0x08B344E0, then 0x08B2B800(0x08CFFA54, a0),
// and the lock released by tail-calling 0x08B3457C(0x08CFFA2C).
GT_FUNCTION(0x08ABA914u, func_08ABA914, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CFFA2Cu);
    func_08ABA404(game, self);
    func_08B2B800(game, 0x08CFFA54u, self);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, 0x08CFFA2Cu);
}

// func_08ABA848 with other constants:
GT_FUNCTION(0x08ABA98Cu, func_08ABA98C, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0xCu, 0u);
    put8(game, a0 + 0x10u, 0u);
    put(game, a0 + 0x14u, 0u);
    put(game, a0 + 0x18u, 0u);
    put(game, a0, 0u);
}

// Virtual +0x30 of the object the holder at a1+8 points to.
GT_FUNCTION(0x08ABA9ACu, func_08ABA9AC, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 holder = word(game, a1 + 0x8u);
    const u32 flag = a2 & 0xFFu;
    if (holder == 0u) {
        return 0u;
    }
    const u32 object = word(game, holder);
    const u32 table = word(game, object);
    low_word_before(game, object);
    return call_address(game, word(game, table + 0x30u), {object, holder, flag}).v0;
}

GT_FUNCTION(0x08ABAA00u, func_08ABAA00, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    constexpr u32 kList = 0x08CFFA54u;
    const u32 lock = self + 0x14u;
    u32 pending = 0u;
    {
        Frame frame(game, 0x20u);
        func_08B34888(game, lock);
        const u32 high = word(game, kList + 0x18u);
        const u32 low = word(game, kList + 0x14u);
        const u32 buffer = static_cast<u32>(func_08B6461C(game, high + low));
        func_08B2B828(game, kList, buffer);
        if (word(game, kList + 0x14u) + word(game, kList + 0x18u) != 0u) {
            u32 index = 0u;
            u32 length = 0u;
            do {
                const u32 flag = u8_at(game, buffer + index);
                const u32 position = index;
                ++index;
                if (flag == 0u) {
                    const u32 method = word(game, word(game, self) + 0x28u);
                    const u32 item = func_08C3C3C8(game, kList, position);
                    call_address(game, method, {self, item});
                }
                length = word(game, kList + 0x14u) + word(game, kList + 0x18u);
            } while (index < length);
        }
        if (buffer != 0u) func_08B61FC0(game, buffer);
        result = static_cast<u32>(func_08B34B24(game, lock));
        pending = word(game, self + 0x40u);
        put(game, self + 0x40u, 0u);
        if (pending == 0u) return result;
        put8(game, self + 0x4Cu, 0u);
        func_08B28C74(game, lock);
    }
    return func_08B1B99C(game, pending);
}

GT_FUNCTION(0x08ABAB44u, func_08ABAB44, Word, (Game &game, u32 self, u32 target, u32 a2, u32 a3)) {
    {
        Frame frame(game, 0x20u);
        func_08B34888(game, self + 0x14u);
        put(game, target + 0x14u, a2);
        put(game, target + 0x18u, a3);
    }
    return static_cast<u32>(func_08B34B24(game, self + 0x14u));
}

// Continues only when the second argument has something at +8.
GT_FUNCTION(0x08ABAC10u, func_08ABAC10, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 pending = word(game, a1 + 0x8u);
    if (pending != 0u) return func_08ABAB9C(game, a0, a1);
    return pending;
}

// func_08ABAC2C(this, x): with x's object (+0x8), its owner's (+0x0) virtual +0x34(object), then
// func_08ABAB9C(this, x).
GT_FUNCTION(0x08ABAC2Cu, func_08ABAC2C, Void, (Game &game, u32 self, u32 x)) {
    const u32 object = word(game, x + 8u);
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        const u32 owner = word(game, object);
        (void)call_address(game, word(game, word(game, owner) + 52u), {owner, object});
    }
    func_08ABAB9C(game, self, x);
}

GT_FUNCTION(0x08ABAD68u, func_08ABAD68, Word, (Game &game, u32 a0)) {
    return func_08ABAC94(game, a0);
}

GT_FUNCTION(0x08ABAD70u, func_08ABAD70, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CFFA2Cu);
    u32 created = 0u;
    if (word(game, 0x08CFFA54u + 0x18u) != 0u) {
        created = func_08B2B7D8(game, 0x08CFFA54u);
        if (created != 0u) func_08ABA848(game, created);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CFFA2Cu);
    return created;
}

// 0x08ABB0B8 (72 B): base init, then pushes the object onto the list head at 0x08D77184; v0 = the old head.
GT_FUNCTION(0x08ABB0B8u, func_08ABB0B8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08ABCD64(game, self);
    put(game, self, 0x08CD60C8u);
    const u32 head_slot = 0x08D77184u;
    const u32 old_head = word(game, head_slot);
    put(game, self + 0x10u, self);
    put(game, self + 0xCu, old_head);
    put(game, head_slot, self + 0xCu);
    return old_head;
}

GT_FUNCTION(0x08ABB100u, func_08ABB100, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD60C8u);
    return func_08ABC75C(game, self);
}

GT_FUNCTION(0x08ABB110u, func_08ABB110, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD60C8u);
    return func_08ABC75C(game, self);
}

GT_FUNCTION(0x08ABB120u, func_08ABB120, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD60C8u);
    {
        Frame frame(game, 0x10u);
        func_08ABC75C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABB154u, func_08ABB154, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB15Cu, func_08ABB15C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB164u, func_08ABB164, Void, (Game &)) {
}

// --- list walks: head global, object at node+obj, next at node+next, slot of the object's vtable ---
GT_FUNCTION(0x08ABB204u, func_08ABB204, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D70000u); result = 0x08D70000u;
    u32 node = word(game, 0x08D77184u);
    while (node != 0u) {
        const u32 obj = word(game, node + 0x4u);
        const u32 vtable = word(game, obj);
        result = call_pointer(game, word(game, vtable + 0x6Cu), {obj}).v0;
        node = word(game, node + 0x0u);
    }
    return result;
}

// Base constructor 0x08ABCD64 plus a vtable, then self is linked at the head of the global list at 0x08D77184; v0 is
// the list's old head.
GT_FUNCTION(0x08ABB250u, func_08ABB250, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    constexpr u32 kListHead = 0x08D77184u;
    func_08ABCD64(game, self);
    put(game, self, 0x08CD60C8u);
    const u32 previous = word(game, kListHead);
    const u32 link = self + 0xCu;
    put(game, link + 4u, self);
    put(game, self + 0xCu, previous);
    put(game, kListHead, link);
}

// 0x08ABB298: the global list at 0x08D77184 (object at +4, next at +0, virtual at +0x64), then the walk of
// 0x08ABA360.
GT_FUNCTION(0x08ABB298u, func_08ABB298, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        for (u32 node = word(game, 0x08D77184u); node != 0u;) {
            const u32 object = word(game, node + 4u);
            const u32 table = word(game, object);
            call_pointer(game, word(game, table + 0x64u), {object});
            const u32 next = word(game, node + 0u);
            node = next;
        }
    }
    func_08ABA360(game);
}

// 0x08ABB2E4: calls vtable slot 0x68 on each word +4 of the list at 0x08D77184, calls 0x08ABA3AC, then calls slot 0x6C
// on the (re-read) list's members.
GT_FUNCTION(0x08ABB2E4u, func_08ABB2E4, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D77184u); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 4u);
        const u32 table = word(game, object);
        call_pointer(game, word(game, table + 0x68u), {object});
    }
    func_08ABA3AC(game);
    for (u32 node = word(game, 0x08D77184u); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 4u);
        const u32 table = word(game, object);
        call_pointer(game, word(game, table + 0x6Cu), {object});
    }
}

GT_FUNCTION(0x08ABB390u, func_08ABB390, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6140u);
    return 0x08CD6140u;
}

GT_FUNCTION(0x08ABB3A0u, func_08ABB3A0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6140u);
    return 0x08CD6140u;
}

GT_FUNCTION(0x08ABB3B0u, func_08ABB3B0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6140u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABB3C0u, func_08ABB3C0, Word, (Game &)) {
    return 0x08CB436Cu;
}

GT_FUNCTION(0x08ABB3CCu, func_08ABB3CC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB3D4u, func_08ABB3D4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB3DCu, func_08ABB3DC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB3E4u, func_08ABB3E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABB3ECu, func_08ABB3EC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABB3F4u, func_08ABB3F4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABB3FCu, func_08ABB3FC, Word, (Game &)) {
    return 0u;
}

// func_08ABB404(this, name) -> 0 when this's name (virtual +0x8) differs from name (func_08B35FD8);
// otherwise virtual +0x28.
GT_FUNCTION(0x08ABB404u, func_08ABB404, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        const u32 mine = call_pointer(game, word(game, word(game, self) + 0x8u), {self}).v0;
        if (gt_libc_strcmp(game, name, mine) != 0u) {
            low_word_before(game, 0u); return 0u;
        }
    }
    return call_address(game, word(game, word(game, self) + 0x28u), {self}).v0;
}

GT_FUNCTION(0x08ABB470u, func_08ABB470, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB478u, func_08ABB478, Word, (Game &)) {
    return 0x08C905F4u;
}

GT_FUNCTION(0x08ABB484u, func_08ABB484, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABB48Cu, func_08ABB48C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB494u, func_08ABB494, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB49Cu, func_08ABB49C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4A4u, func_08ABB4A4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4ACu, func_08ABB4AC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4B4u, func_08ABB4B4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4BCu, func_08ABB4BC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4C4u, func_08ABB4C4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4CCu, func_08ABB4CC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4D4u, func_08ABB4D4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4DCu, func_08ABB4DC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4E4u, func_08ABB4E4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4ECu, func_08ABB4EC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4F4u, func_08ABB4F4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4FCu, func_08ABB4FC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB504u, func_08ABB504, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D70000u); result = 0x08D70000u;
    u32 node = word(game, 0x08D77188u);
    while (node != 0u) {
        const u32 obj = word(game, node + 0x4u);
        const u32 vtable = word(game, obj);
        result = call_pointer(game, word(game, vtable + 0x14u), {obj}).v0;
        node = word(game, node + 0x0u);
    }
    return result;
}

GT_FUNCTION(0x08ABB57Cu, func_08ABB57C, Void, (Game &game, u32 holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x70u), {object, holder, a1});
}

// Static init/fini entry: registers only for (1, 0xFFFF).
GT_FUNCTION(0x08ABB5ACu, func_08ABB5AC, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return;
    if (priority != 0xFFFFu) return;
    func_08AB9688(game, 0x08CFFA94u, 0x08ABBC64u, 0u);
}

GT_FUNCTION(0x08ABB61Cu, func_08ABB61C, Void, (Game &game, u32 holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x3Cu), {object, holder, a1});
}

GT_FUNCTION(0x08ABB64Cu, func_08ABB64C, Void, (Game &game, u32 holder)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x40u), {object, holder});
}

// func_08ABB6A4 / func_08ABB57C(holder, arg): the virtual +0x48 / +0x70 of *holder (object, holder, arg).
GT_FUNCTION(0x08ABB6A4u, func_08ABB6A4, Void, (Game &game, u32 holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x48u), {object, holder, a1});
}

GT_FUNCTION(0x08ABB6D4u, func_08ABB6D4, Void, (Game &game, u32 holder, float f0, float f1)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x4Cu), {object, holder}, {f0, f1});
}

GT_FUNCTION(0x08ABB700u, func_08ABB700, Void, (Game &game, u32 holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x50u), {object, holder}, {f0});
}

GT_FUNCTION(0x08ABB72Cu, func_08ABB72C, Void, (Game &game, u32 holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x54u), {object, holder}, {f0});
}

// func_08ABB57C with other constants:
GT_FUNCTION(0x08ABB758u, func_08ABB758, Void, (Game &game, u32 holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x58u), {object, holder, a1});
}

// func_08ABB57C with other constants:
GT_FUNCTION(0x08ABB788u, func_08ABB788, Void, (Game &game, u32 holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x5Cu), {object, holder, a1});
}

GT_FUNCTION(0x08ABB860u, func_08ABB860, Void, (Game &game, u32 holder)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x6Cu), {object, holder});
}

GT_FUNCTION(0x08ABB88Cu, func_08ABB88C, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D70000u); result = 0x08D70000u;
    u32 node = word(game, 0x08D77188u);
    while (node != 0u) {
        const u32 obj = word(game, node + 0x4u);
        const u32 vtable = word(game, obj);
        result = call_pointer(game, word(game, vtable + 0xCu), {obj}).v0;
        node = word(game, node + 0x0u);
    }
    return result;
}

GT_FUNCTION(0x08ABB8D8u, func_08ABB8D8, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D70000u); result = 0x08D70000u;
    u32 node = word(game, 0x08D77188u);
    while (node != 0u) {
        const u32 obj = word(game, node + 0x4u);
        const u32 vtable = word(game, obj);
        result = call_pointer(game, word(game, vtable + 0x10u), {obj}).v0;
        node = word(game, node + 0x0u);
    }
    return result;
}

// func_08ABB924(x) -> the first non-zero virtual +0x20 (listener, x) on the list at kListeners7188.
GT_FUNCTION(0x08ABB924u, func_08ABB924, Word, (Game &game, u32 x)) {
    u32 result = 0u;
    u32 answer = 0u;
    constexpr u32 kListeners7188 = 0x08D77188u;
    Frame frame(game, 0x10u);
    for (u32 node = word(game, kListeners7188); node != 0u; node = word(game, node)) {
        const u32 listener = word(game, node + 0x4u);
        answer = call_pointer(game, word(game, word(game, listener) + 0x20u), {listener, x}).v0; result = answer;
        if (answer != 0u) return result;
    }
    return 0u;
}

// func_08ABB984(a, b): every registered handler (list at 0x08D77188, object +0x4) gets its virtual
// +0x24(a, b).
GT_FUNCTION(0x08ABB984u, func_08ABB984, Void, (Game &game, u32 a, u32 b)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D77188u); node != 0u; node = word(game, node)) {
        const u32 handler = word(game, node + 4u);
        call_pointer(game, word(game, word(game, handler) + 36u), {handler, a, b});
    }
}

// func_08ABB9E8(const char *name) -> whether a listener (list at kListHeadD, virtual +0x2C(name), name
// defaulting to 0x08CB4374) answers; when exactly one listener did not, its virtual +0x28 instead.
GT_FUNCTION(0x08ABB9E8u, func_08ABB9E8, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    constexpr u32 kListHeadD = 0x08D77188u;
    const u32 name = a0 != 0u ? a0 : 0x08CB4374u;
    u32 answered = 0u, refused = 0u, single = 0u;
    {
        Frame frame(game, 0x20u);
        for (u32 node = word(game, kListHeadD); node != 0u; node = word(game, node)) {
            const u32 listener = word(game, node + 4u);
            answered = call_pointer(game, word(game, word(game, listener) + 0x2Cu), {listener, name}).v0;
            if (answered != 0u) break;
            if (++refused == 1u) single = listener;
        }
    }
    low_word_before(game, answered); result = answered;
    if (refused == 1u && single != 0u && answered == 0u) return call_address(game, word(game, word(game, single) + 0x28u), {single}).v0;
    return result;
}

GT_FUNCTION(0x08ABBBB8u, func_08ABBBB8, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AB9C38(game, 0x08CFFA94u);
      // 0x08ABBBD0, the lui that reaches the list head; an empty list leaves it
    for (u32 node = word(game, 0x08D77188u); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 4u);
        call_pointer(game, word(game, word(game, object) + 0x10u), {object});
    }
}

// func_08ABBC10(): the virtual +0xC of each object of the chain at 0x08D77188, then func_08AB9C28(0x08CFFA94) (tail call).
GT_FUNCTION(0x08ABBC10u, func_08ABBC10, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        for (u32 node = word(game, 0x08D77188u); node != 0u; node = word(game, node)) {
            const u32 object = word(game, node + 4u);
            if (false)
                (void)call_pointer(game, word(game, word(game, object) + 12u), {object});
            else
                (void)call_pointer(game, word(game, word(game, object) + 12u), {object});
        }
    }
    func_08AB9C28(game, 0x08CFFA94u);
}

// func_08ABBC64(): calls the virtual at +0x14 of every object in a global list (next at +0, object
// at +4).
GT_FUNCTION(0x08ABBC64u, func_08ABBC64, Void, (Game &game)) {
    constexpr u32 kListHeadD = 0x08D77188u;
    Frame frame(game, 0x10u);
    for (u32 node = word(game, kListHeadD); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 0x4u);
        call_pointer(game, word(game, word(game, object) + 0x14u), {object});
    }
}

GT_FUNCTION(0x08ABBCD8u, func_08ABBCD8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD61C0u);
    return 0x08CD61C0u;
}

GT_FUNCTION(0x08ABBCE8u, func_08ABBCE8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD61C0u);
    return 0x08CD61C0u;
}

GT_FUNCTION(0x08ABBCF8u, func_08ABBCF8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD61C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABBD08u, func_08ABBD08, Word, (Game &)) {
    return 0x08CB437Cu;
}

GT_FUNCTION(0x08ABBD14u, func_08ABBD14, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD1Cu, func_08ABBD1C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD24u, func_08ABBD24, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD2Cu, func_08ABBD2C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD34u, func_08ABBD34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD3Cu, func_08ABBD3C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD44u, func_08ABBD44, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD4Cu, func_08ABBD4C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD54u, func_08ABBD54, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD5Cu, func_08ABBD5C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Writes 0 and -1 to the two outputs; returns 0.
GT_FUNCTION(0x08ABBD64u, func_08ABBD64, Word, (Game &game, u32, u32, u32 a2, u32 a3)) {
    put(game, a2, 0u);
    put(game, a3, 0xFFFFFFFFu);
    return 0u;
}

GT_FUNCTION(0x08ABBD78u, func_08ABBD78, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD80u, func_08ABBD80, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD88u, func_08ABBD88, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD90u, func_08ABBD90, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD98u, func_08ABBD98, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDA0u, func_08ABBDA0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDA8u, func_08ABBDA8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDB0u, func_08ABBDB0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDB8u, func_08ABBDB8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDC0u, func_08ABBDC0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDC8u, func_08ABBDC8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDD0u, func_08ABBDD0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDD8u, func_08ABBDD8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDE0u, func_08ABBDE0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDE8u, func_08ABBDE8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDF0u, func_08ABBDF0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDF8u, func_08ABBDF8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBE30u, func_08ABBE30, Void, (Game &game, u32 holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x20u), {object, holder, a1});
}

GT_FUNCTION(0x08ABBF28u, func_08ABBF28, Void, (Game &game, u32 holder)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x40u), {object, holder});
}

GT_FUNCTION(0x08ABBF54u, func_08ABBF54, Void, (Game &game, u32 holder, float f0, float f1)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x44u), {object, holder}, {f0, f1});
}

GT_FUNCTION(0x08ABBF80u, func_08ABBF80, Void, (Game &game, u32 holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x48u), {object, holder}, {f0});
}

GT_FUNCTION(0x08ABBFACu, func_08ABBFAC, Void, (Game &game, u32 holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x4Cu), {object, holder}, {f0});
}

// func_08ABBFD8(holder, x): the virtual +0x50 of the object *holder (object, holder, x) (tail call). A null holder, or a null object
// (v0 = 0), only returns: the original branches to its own `jr ra` at 0x08ABC000.
GT_FUNCTION(0x08ABBFD8u, func_08ABBFD8, Void, (Game &game, u32 holder, u32 x)) {
    if (holder == 0u) {
        return;
    }
    const u32 object = word(game, holder);
    if (object == 0u) {
        return;
    }
    call_address(game, word(game, word(game, object) + 80u), {object, holder, x});
}

} // namespace gt::game
