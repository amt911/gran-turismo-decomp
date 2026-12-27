// Functions from 08B28000 on, in address order.
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08B28030(this): frees +0xA4 (func_08B35254) when set and clears it.
GT_FUNCTION(0x08B28030u, func_08B28030, Void, (Game &game, u32 self)) {
    const u32 block = word(game, self + 164u);
    if (block == 0u) return;
    Frame frame(game, 0x10u);
    (void)gt_libc_free(game, block);
    put(game, self + 164u, 0u);
}

// 0x08B28470 (a0 = object with a buffer at +0x5C and a length at +0x64, a1 = a value): func_08B273CC(a0, a1),
// func_08B27384(a0) and func_08B27460(a0) start it; while bytes remain, func_08B2811C(a0, cursor, remaining)
// consumes them (a negative answer answers 0); then func_08B273A0(a0, 0x100) gates func_08B2740C / func_08B27780 /
// func_08B27C28, whose non-zero answer is 1. v0 = 0 or 1.
GT_FUNCTION(0x08B28470u, func_08B28470, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B273CC(game, self);
    func_08B27384(game, self);
    func_08B27460(game, self);
    u32 remaining = word(game, self + 0x64u);
    u32 cursor = word(game, self + 0x5Cu);
    while (remaining != 0u) {
        const s32 got = static_cast<s32>(func_08B2811C(game, self, cursor, remaining));
        remaining -= static_cast<u32>(got);
        if (got < 0) {
            return 0u;
        }
        cursor += static_cast<u32>(got);
    }
    u32 result = 0u;
    if (func_08B273A0(game, self, 0x100u) != 0u) {
        func_08B2740C(game, self, 0x100u);
        func_08B27780(game, self);
        result = func_08B27C28(game, self) != 0u ? 1u : 0u;
    }
    return result;
}

// 0x08B28524 (a0 = object): the +4 count must be positive; 0x08B28470 answering non-zero gives 1. Otherwise, when +0x64 is
// above 0xFFFF it is clamped and 0x8000 bytes from the buffer at +0x5C (starting 0x7FFF in) are pushed through
// 0x08B272D4 one at a time. v0 = 0x08B279BC's answer, or 1 on the early exit.
GT_FUNCTION(0x08B28524u, func_08B28524, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result;
    if (static_cast<s32>(word(game, self + 4u)) > 0 && func_08B28470(game, self) != 0u) {
        result = 1u;
    } else {
        if (static_cast<s32>(word(game, self + 4u)) > 0 && 0xFFFFu < word(game, self + 0x64u)) {
            put(game, self + 0x64u, 0xFFFFu);
            put8(game, self + 0x58u, 0u);
            func_08B272A0(game, self);
            u32 cursor = word(game, self + 0x5Cu) + 0x7FFFu;
            for (u32 remaining = 0x8000u; remaining != 0u; --remaining) {
                func_08B272D4(game, self, u8_at(game, cursor));
                ++cursor;
            }
        }
        result = func_08B279BC(game, self);
    }
    return result;
}

// func_08B28628(this) -> 1 when func_08B35DA0(func_08B285C8(this, n) + 0x2D1C) gives a block (stored at +0xA4; then func_08B27F4C(this, block) and
// func_08B28090(this, block + 0x2D1C, n)), else 0; n = the word +0x6C, or (byte +0x57 clear) +0x60 clamped to 65535.
GT_FUNCTION(0x08B28628u, func_08B28628, Word, (Game &game, u32 self)) {
    u32 n = word(game, self + 108u);
    if (u8_at(game, self + 87u) == 0u) {
        n = word(game, self + 96u);
        if (65533u < n - 1u) n = 65535u;
    }
    Frame frame(game, 0x10u);
    const u32 size = func_08B285C8(game, self, n);
    const u32 block = static_cast<u32>(gt_libc_malloc(game, size + 11548u));
    put(game, self + 164u, block);
    if (block == 0u) return 0u;
    (void)func_08B27F4C(game, self, block);
    (void)func_08B28090(game, self, word(game, self + 164u) + 11548u, n);
    return 1u;
}

// Writes a four-byte tag (0xC5, 0xEE, 0xF7, 0xFF) at a1, then the negated flags word at self + 0x6C big-endian at
// a1 + 4; v0 is that negated value.
GT_FUNCTION(0x08B286BCu, func_08B286BC, Void, (Game &game, u32 a0, u32 out)) {
    put8(game, out, 0xFFFFFFC5u);
    put8(game, out + 1u, 0xFFFFFFEEu);
    put8(game, out + 2u, 0xFFFFFFF7u);
    put8(game, out + 3u, 0xFFFFFFFFu);
    const u32 value = 0u - word(game, a0 + 0x6Cu);
    put8(game, out + 4u, value);
    put8(game, out + 5u, value >> 8);
    put8(game, out + 6u, value >> 16);
    put8(game, out + 7u, value >> 24);
}

// Writes the 25-byte record at a1 from the value word a2: bytes 4..7 hold a2's bytes, byte 8 is the kind of the tag word
// at a0+4 (0 -> 4, 9 -> 2, anything else -> 3), and bytes 0..3 and 9 are fixed. Leaves v0 = 0xFFFFFF8B and v1 = 8.
GT_FUNCTION(0x08B28704u, func_08B28704, Void, (Game &game, u32 a0, u32 record, u32 value)) {
    const u32 tag = word(game, a0 + 4u);
    u32 kind = 4u;
    if (tag != 0u) kind = (tag == 9u) ? 2u : 3u;
    put8(game, record + 9u, 0xFFu);
    put8(game, record, 0x1Fu);
    put8(game, record + 1u, 0x8Bu);
    put8(game, record + 2u, 8u);
    put8(game, record + 3u, 0u);
    put8(game, record + 4u, value);
    put8(game, record + 5u, (value >> 8) & 0xFFu);
    put8(game, record + 6u, (value >> 16) & 0xFFu);
    put8(game, record + 7u, value >> 24);
    put8(game, record + 8u, kind);
}

// One read step of the platform's binary stream reader: consumes buffered bytes into records, updates checksums and
// returns 1 when progress was made, 0 when a virtual check or the buffer space fails. Argument: self (the reader).
GT_FUNCTION(0x08B28768u, func_08B28768, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put8(game, self + 0x98u, 0u);
    u32 pending = u8_at(game, self + 0x56u);
    if (pending != 0u) {
        if (call_virtual(game, self, 8u, {self}).v0 == 0u) return 0u;
        func_08B272A0(game, self);
        pending = u8_at(game, self + 0x56u);
    }
    const u32 mode_entry = word(game, 0x08C93798u + word(game, self + 4u) * 4u);
    const u32 buffer = word(game, self + 0x88u);
    const u32 end = buffer + word(game, self + 0x8Cu);
    put(game, self + 0x30u, mode_entry);
    u32 consumed = word(game, self + 0x68u);
    u32 left = word(game, self + 0x6Cu);
    u32 at = buffer;
    if ((pending & 0xFFu) != 0u) {
        const u32 state = word(game, self + 8u);
        put8(game, self + 0x56u, 0u);
        if (state == 2u) {
            if (signed_of(end - at) < 2) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            func_08B27E00(game, self, at);
            at += 2u;
        } else if (state == 3u) {
            if (signed_of(end - at) < 8) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            func_08B286BC(game, self, at);
            at += 8u;
        } else if (state == 1u) {
            if (signed_of(end - at) < 0xA) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            func_08B28704(game, self, at, word(game, self + 0xCu));
            at += 0xAu;
        }
    }
    for (;;) {
        u32 credit = word(game, self + 0x60u);
        if (0xFFFDu < credit - 1u) credit = 0xFFFFu;  // 0 or above 0xFFFE
        const bool fits = !(credit < left);
        const u32 remaining = end - at;
        put(game, self + 0x5Cu, consumed);
        put8(game, self + 0x58u, 0u);
        if (u8_at(game, self + 0x57u) != 0u) {
            if (fits) {
                put8(game, self + 0x58u, 1u);
                credit = left;
            }
        } else {
            credit = left;
        }
        put(game, self + 0x64u, credit);
        put(game, self + 0x7Cu, remaining);
        put(game, self + 0x74u, at);
        if (func_08B28524(game, self) == 0u) {
            call_virtual(game, self, 0xCu, {self});
            return 0u;
        }
        const u32 taken = word(game, self + 0x64u);
        put8(game, self + 0x90u, u8_at(game, self + 0x84u));
        at = word(game, self + 0x80u);
        left -= taken;
        consumed += taken;  // the delay slot of the loop test
        if (left != 0u) continue;
        break;
    }
    put(game, self + 0x70u, word(game, self + 0x70u) + word(game, self + 0x6Cu));
    put(game, self + 0x7Cu, end - at);
    put(game, self + 0x74u, at);
    left = at;
    if (u8_at(game, self + 0x58u) != 0u) {
        func_08B27874(game, self, 0u);
        if (func_08B2797C(game, self) == 0u) {
            call_virtual(game, self, 0xCu, {self});
            return 0u;
        }
        at = word(game, self + 0x80u);
        left = at;
    }
    const u32 state = word(game, self + 8u);
    if (state == 1u) {
        const u32 answer = gt_game_crc32(game, word(game, self + 0xA0u), word(game, self + 0x68u), word(game, self + 0x6Cu));
        put(game, self + 0xA0u, answer);
        if (u8_at(game, self + 0x58u) != 0u) {
            if (signed_of(end - left) < 8) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            put8(game, at + 0u, answer & 0xFFu);
            put8(game, at + 1u, (answer >> 8u) & 0xFFu);
            put8(game, at + 2u, (answer >> 16u) & 0xFFu);
            put8(game, at + 3u, answer >> 24u);
            const u32 total = word(game, self + 0x70u);
            put8(game, at + 4u, total & 0xFFu);
            put8(game, at + 5u, (total >> 8u) & 0xFFu);
            put8(game, at + 6u, (total >> 16u) & 0xFFu);
            put8(game, at + 7u, total >> 24u);
            at += 8u;
        }
    } else if (state == 2u) {
        const u32 answer = func_08B27E80(game, word(game, self + 0x9Cu), word(game, self + 0x68u), word(game, self + 0x6Cu));
        put(game, self + 0x9Cu, answer);
        if (u8_at(game, self + 0x58u) != 0u) {
            if (signed_of(end - left) < 4) {
                call_virtual(game, self, 0xCu, {self});
                return 0u;
            }
            put8(game, at + 0u, answer >> 24u);
            put8(game, at + 1u, (answer >> 16u) & 0xFFu);
            put8(game, at + 2u, (answer >> 8u) & 0xFFu);
            put8(game, at + 3u, answer & 0xFFu);
            at += 4u;
        }
    }
    if (u8_at(game, self + 0x58u) != 0u) call_virtual(game, self, 0xCu, {self});
    const u32 written = at - word(game, self + 0x88u);
    put8(game, self + 0x98u, 1u);
    put(game, self + 0x94u, written);
    return 1u;
}

GT_FUNCTION(0x08B28ACCu, func_08B28ACC, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 t0)) {
    {
        Frame frame(game, 0x20u);
        func_08B27250(game, self);
        put(game, self, 0x08CD9678u);
        put(game, self + 0xA4u, 0u);
    }
    return func_08B28AA4(game, self, a1, a2, a3, t0);
}

GT_FUNCTION(0x08B28B44u, func_08B28B44, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 t0)) {
    {
        Frame frame(game, 0x20u);
        func_08B27250(game, self);
        put(game, self, 0x08CD9678u);
        put(game, self + 0xA4u, 0u);
    }
    return func_08B28AA4(game, self, a1, a2, a3, t0);
}

// 0x08B28BBC (a0 = this, a1 / a2 = two words of it, a3 = a byte): stores a3 at +0x57, a1 at +0x68 and a2 at +0x6C (the
// last one in the `jal` delay slot, so before the call) and 0x08B28768(this) finishes with the caller's a0-a3.
GT_FUNCTION(0x08B28BBCu, func_08B28BBC, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    put8(game, self + 0x57u, a3);
    put(game, self + 0x68u, a1);
    put(game, self + 0x6Cu, a2);
    return func_08B28768(game, self);
}

GT_FUNCTION(0x08B28BE0u, func_08B28BE0, Void, (Game &game)) {
    func_08B346B4(game);
}

// func_08B28BE8(this): func_08B34C1C(this) when the byte at +0x28 is set, else sets the byte at +0x29.
GT_FUNCTION(0x08B28BE8u, func_08B28BE8, Void, (Game &game, u32 a0)) {
    if (u8_at(game, a0 + 0x28u) != 0u) {
        func_08B34C1C(game, a0);
        return;
    }
    put8(game, a0 + 0x29u, 1u);
}

// func_08B28C04(this): clears the pending byte at +0x29 if set; otherwise func_08B34B2C(this) with the
// busy byte at +0x28 held.
GT_FUNCTION(0x08B28C04u, func_08B28C04, Void, (Game &game, u32 self)) {
    const u32 pending = u8_at(game, self + 0x29u);
    if (pending != 0u) {
        put8(game, self + 0x29u, 0u);
        return;
    }
    put8(game, self + 0x28u, 1u);
    {
        Frame frame(game, 0x10u);
        func_08B34B2C(game, self);
    }
    put8(game, self + 0x28u, 0u);
}

GT_FUNCTION(0x08B28C44u, func_08B28C44, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B34888(game, self);
        (void)func_08B28C04(game, self);
    }
    return static_cast<u32>(func_08B34B24(game, self));
}

GT_FUNCTION(0x08B28C74u, func_08B28C74, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B34888(game, self);
        (void)func_08B28BE8(game, self);
    }
    return static_cast<u32>(func_08B34B24(game, self));
}

// 0x08B28CA4: base constructor, clears +0x28/+0x29, tail func_08B34B1C(this); v0 = the constructor's.
GT_FUNCTION(0x08B28CA4u, func_08B28CA4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B34880(game, self);
    put8(game, self + 0x28u, 0u);
    put8(game, self + 0x29u, 0u);
    frame.close();
    return func_08B34B1C(game, self);
}

GT_FUNCTION(0x08B28D04u, func_08B28D04, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B34880(game, self);
        (void)func_08B28BE8(game, self);
    }
    func_08B34B1C(game, self);
}

// func_08B28D34(this) -> func_08B3467C(this), after which the bytes at +0x29 and +0x28 are cleared.
GT_FUNCTION(0x08B28D34u, func_08B28D34, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08B3467C(game, self);
    }
    put8(game, self + 0x29u, 0u);
    put8(game, self + 0x28u, 0u);
    return result;
}

GT_FUNCTION(0x08B28D60u, func_08B28D60, Void, (Game &game)) {
    func_08B346B4(game);
}

// func_08B28D34 with other constants:
GT_FUNCTION(0x08B28D68u, func_08B28D68, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08B3467C(game, self);
    }
    put8(game, self + 0x29u, 0u);
    put8(game, self + 0x28u, 0u);
    return result;
}

GT_FUNCTION(0x08B28DC4u, func_08B28DC4, Word, (Game &game, u32 a0)) {
    return func_08B344D8(game, a0);
}

GT_FUNCTION(0x08B28DCCu, func_08B28DCC, Word, (Game &game, u32 a0)) {
    return func_08B344B0(game, a0);
}

GT_FUNCTION(0x08B28DD4u, func_08B28DD4, Word, (Game &game, u32 a0)) {
    return func_08B344D8(game, a0);
}

GT_FUNCTION(0x08B28DDCu, func_08B28DDC, Word, (Game &game, u32 a0)) {
    return func_08B344B0(game, a0);
}

GT_FUNCTION(0x08B28DE4u, func_08B28DE4, Void, (Game &game, u32 a0, float f0, float f1)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 8u);
    kept_f0 = float_at(game, a0);
    const float next_f0 = f0 - kept_f1;
    const float next_f0_2 = hot::psp_mul(next_f0, f1);
    kept_f0 = kept_f0 + next_f0_2;
    put(game, a0, bits_of(kept_f0));
}

// 0x08B28E38 (a0 = this, f12..f15): f13 = f15 - f14, f20 = f14, and 0x08B28E04(1) is asked with f12 = f12 - *(this + 8) - f14
// and that f13; f20 = (f14 + its f0) * f13 is added to the float at this. v0 = this.
GT_FUNCTION(0x08B28E38u, func_08B28E38, Word, (Game &game, u32 self, float f12, float factor, float low, float high)) {
    float kept_f0 = 0.0f;
    Frame frame(game, 0x20u);
    const float next_f1 = high - low;
    const float base = float_at(game, self + 8u);
    const float next_f0 = f12 - base - low;
    const float result = func_08B28E04(game, 1u, next_f0, next_f1);
    const float grown = low + result;
    const float value = float_at(game, self);
    kept_f0 = value + hot::psp_mul(grown, factor);
    put_float(game, self, kept_f0);
    return self;
}

// Clamps the float at +8 to [f12, f13].
GT_FUNCTION(0x08B28EA0u, func_08B28EA0, Word, (Game &game, u32 self, float f0, float f1)) {
    float value = float_at(game, self + 0x8u);
    if (value < f0) {
        value = f0;
        put_float(game, self + 0x8u, f0);
    }
    if (f1 < value) put_float(game, self + 0x8u, f1);
    return self;
}

// Float 8 of this is moved by the callee's float result (f0), with the argument vector (f12 - f20, f13 - f20); v0 = this.
GT_FUNCTION(0x08B28ED4u, func_08B28ED4, Word, (Game &game, u32 self, float f20, float f1)) {
    const float x = float_at(game, self + 8u) - f20;
    const float y = f1 - f20;
    Frame frame(game, 0x20u);
    const float r = call_pointer(game, 0x08B28E04u, {1u}, {x, y}).f0;
    const float updated = f20 + r;
    put_float(game, self + 8u, updated);
    return self;
}

// Adds a float to the value at a0; returns a0.
GT_FUNCTION(0x08B28F20u, func_08B28F20, Word, (Game &game, u32 self, float f0)) {
    float kept_f0 = 0.0f;
    kept_f0 = float_at(game, self) + f0;
    put_float(game, self, kept_f0);
    return self;
}

// value -= rate * step; returns the object.
GT_FUNCTION(0x08B28F34u, func_08B28F34, Word, (Game &game, u32 self, float f0)) {
    const float rate = float_at(game, self + 4u);
    const float value = float_at(game, self);
    const float change = hot::psp_mul(rate, f0);
    put_float(game, self, value - change);
    return self;
}

// Damped step on the three floats at a0 (x, y, z), k = f12, damping = f13: x is cleared, s = y + x*k,
// y' = s - s*(k*f13) is stored at +4, z' = z + k*y' at +8. v0 = a0.
GT_FUNCTION(0x08B28F50u, func_08B28F50, Void, (Game &game, u32 record, float k, float f1)) {
    const float x = float_at(game, record);
    float y = float_at(game, record + 4u);
    float z = float_at(game, record + 8u);
    put(game, record, 0u);
    const float xk = hot::psp_mul(x, k);
    const float sum = y + xk;
    const float scale = hot::psp_mul(k, f1);
    const float product = hot::psp_mul(sum, scale);
    y = sum - product;
    const float next_f0 = hot::psp_mul(k, y);
    z = z + next_f0;
    put(game, record + 4u, bits_of(y));
    put(game, record + 8u, bits_of(z));
}

// One damped integration step of a three-float state.
GT_FUNCTION(0x08B28F8Cu, func_08B28F8C, Word, (Game &game, u32 self, float step, float f1, float f2)) {
    const float gain = hot::psp_mul(step, f2);
    const float input = float_at(game, self);
    const float velocity = float_at(game, self + 0x4u);
    const float damping = hot::psp_mul(step, f1);
    const float push = hot::psp_mul(input, gain);
    const float position = float_at(game, self + 0x8u);
    put(game, self, 0u);
    float next = velocity + push;
    next = next - hot::psp_mul(next, damping);
    const float travel = hot::psp_mul(step, next);
    put_float(game, self + 0x4u, next);
    put_float(game, self + 0x8u, position + travel);
    return self;
}

GT_FUNCTION(0x08B28FCCu, func_08B28FCC, Float, (Game &, float f0, float f1, float f2)) {
    const float next_f1 = f1 - f0;
    const float next_f2 = hot::psp_mul(f2, next_f1);
    return f0 + next_f2;
}

// 0x08B28FDC (f12..f16 arguments, one float answer): x = (f13 - f12) - f15; e = f16 - f15;
// r = 0x08B28E04(1; x, e, f14, f15, f16); result = f12 + f14 * (f15 + r), with the entry values of f12 / f14 / f15.
GT_FUNCTION(0x08B28FDCu, func_08B28FDC, Float, (Game &game, float saved22, float f1, float saved21, float saved20, float f4)) {
    float kept_f20 = 0.0f;
    float kept_f21 = 0.0f;
    float kept_f22 = 0.0f;
    const float x = (f1 - saved22) - saved20;
    const float e = f4 - saved20;
    Frame frame(game, 0x20u);
    // The prologue spills ra, f20, f21 and f22 (the caller's values, before any move) to the frame before the call.
    put_float(game, frame.at(0x10u), kept_f20);
    put_float(game, frame.at(0x14u), kept_f21);
    put_float(game, frame.at(0x18u), kept_f22);
    // The asm moves f22 = f12, f21 = f14, f20 = f15 before the call: the callee sees those.
    kept_f22 = saved22;
    kept_f21 = saved21;
    kept_f20 = saved20;
    const float r = func_08B28E04(game, 1u, x, e);
    const float total = saved20 + r;
    return saved22 + hot::psp_mul(saved21, total);
}

// func_08B29034(a in $f12, b in $f13, this) -> this, after this->float8 = func_08B28FCC(this->float8, a, b).
GT_FUNCTION(0x08B29034u, func_08B29034, Word, (Game &game, u32 self, float a, float b)) {
    Frame frame(game, 0x10u);
    const float blended = func_08B28FCC(game, float_at(game, self + 0x8u), a, b);
    put(game, self + 0x8u, std::bit_cast<u32>(blended));
    return self;
}

// Sets two values and clears the two after them.
GT_FUNCTION(0x08B292B0u, func_08B292B0, Void, (Game &game, u32 self, u32, u32 a2, u32 a3)) {
    put(game, self + 0x1Cu, a3);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x18u, a2);
    put(game, self + 0x20u, 0u);
}

GT_FUNCTION(0x08B292C4u, func_08B292C4, Word, (Game &game, u32 a0)) {
    return gt_libc_memset(game, a0, 0u, 64u);
}

GT_FUNCTION(0x08B292D0u, func_08B292D0, Word, (Game &game, u32 a0)) {
    return gt_libc_memset(game, a0, 0u, 64u);
}

// func_08932450 with other constants:
GT_FUNCTION(0x08B292DCu, func_08B292DC, Word, (Game &game, u32 dst, u32 src)) {
    for (u32 offset = 0u; offset < 64u; offset += 4u) put(game, dst + offset, word(game, src + offset));
    return dst;
}

// The 64-bit value kept at +0x20.
GT_FUNCTION(0x08B29320u, func_08B29320, DoubleWord, (Game &game, u32 a0)) {
    const u32 high = word(game, a0 + 0x24u);
    const u32 low = word(game, a0 + 0x20u);
    return pair(low, high);
}

GT_FUNCTION(0x08B2933Cu, func_08B2933C, Void, (Game &game, u32 a0, u32, u32 a2, u32 a3)) {
    put(game, a0 + 0x24u, a3);
    put(game, a0 + 0x20u, a2);
}

GT_FUNCTION(0x08B29348u, func_08B29348, Void, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0x20u) + 1u;
    put(game, a0 + 0x20u, answer);
    if (answer != 0u) return;
    answer_2 = word(game, a0 + 0x24u) + 1u;
    put(game, a0 + 0x24u, answer_2);
}

GT_FUNCTION(0x08B29798u, func_08B29798, Void, (Game &game, u32 self, u32 data, u32 length)) {
    u32 answer = 0u;
    Frame frame(game, 0x50u);
    const u32 stream = frame.at(0u);
    // XORs `data` with the key stream the callee leaves at frame + 0 (0x40 bytes per block); the last block may be shorter.
    for (;;) {
        func_08B2936C(game, self, stream);
        func_08B29348(game, self);
        if (length < 0x41u) {
            for (u32 index = 0u; index < length; ++index) {
                put8(game, data + index, u8_at(game, data + index) ^ u8_at(game, stream + index));
            }
            return;
        }
        for (u32 index = 0u; index < 0x40u; ++index) {
            answer = u8_at(game, data + index) ^ u8_at(game, stream + index);
            put8(game, data + index, answer);
        }
        data += 0x40u;
        length -= 0x40u;
    }
}

// 0x08B29858 (a0 = self, a1 = out, a2 = in, a3 = count): xors the input with the frame's key in 64-byte blocks, each block
// after the two calls on self; the tail (under 0x41 bytes) is done the same way. v0 is 1 for an empty tail, else the last byte.
GT_FUNCTION(0x08B29858u, func_08B29858, Word, (Game &game, u32 self, u32 s0, u32 s1, u32 s2)) {
    Frame frame(game, 0x60u);
    const u32 sp = frame.at(0u);
    for (;;) {
        func_08B2936C(game, self, sp);
        func_08B29348(game, self);
        if (s2 < 0x41u) break;
        for (u32 i = 0u; i < 0x40u; ++i) put8(game, s0 + i, u8_at(game, s1 + i) ^ u8_at(game, sp + i));
        s1 += 0x40u;
        s0 += 0x40u;
        s2 -= 0x40u;
    }
    u32 last = 1u;
    for (u32 i = 0u; i < s2; ++i) {
        last = u8_at(game, s1 + i) ^ u8_at(game, sp + i);
        put8(game, s0 + i, last);
    }
    return last;
}

// 0x08B29930 (a0 = a 16-word output block, a1 = a name, a2 = its length): memsets a 0x20-byte scratch area, copies at most 32
// bytes of the name there and lays the digest out in the 16 words: the words of the name (little-endian, 4 bytes each) go twice
// (a short name fills 4 words at +4..+0x10 and +0x2C..+0x38, 17 bytes or more fills 5 at +4..+0x14 and +0x2C..+0x30 plus
// +0x34/+0x38), and the global words at 0x08C95408 / +0x0C / +0x10 / +0x14 (short) or +0x18 / +0x1C / +0x20 / +0x24 (long) are
// XORed with the global salt at 0x08C95428 into +0, +0x14, +0x28, +0x3C. Whatever the path leaves uncovered at +0x18..+0x24 is
// zeroed. v0 = the salt (short name) or the last packed word (long name).
GT_FUNCTION(0x08B29930u, func_08B29930, Void, (Game &game, u32 output, u32 name, u32 a2)) {
    const u32 length = a2 < 0x21u ? a2 : 0x20u;
    Frame frame(game, 0x70u);
    const u32 scratch = frame.at(0u);
    gt_libc_memset(game, scratch, 0u, 0x20u);
    gt_libc_memcpy(game, scratch, name, length);
    const u32 salt = word(game, 0x08C95428u);
    const u32 finger = 0x08C95418u;

    if (length < 0x11u) {
        const u32 packed0 = ((u8_at(game, scratch) & 0xFFu) | ((u8_at(game, scratch + 1u) & 0xFFu) << 8) | ((u8_at(game, scratch + 2u) & 0xFFu) << 16) | ((u8_at(game, scratch + 3u) & 0xFFu) << 24));
        const u32 packed1 = ((u8_at(game, scratch + 4u) & 0xFFu) | ((u8_at(game, scratch + 5u) & 0xFFu) << 8) | ((u8_at(game, scratch + 6u) & 0xFFu) << 16) | ((u8_at(game, scratch + 7u) & 0xFFu) << 24));
        const u32 packed2 = ((u8_at(game, scratch + 8u) & 0xFFu) | ((u8_at(game, scratch + 9u) & 0xFFu) << 8) | ((u8_at(game, scratch + 0xAu) & 0xFFu) << 16) | ((u8_at(game, scratch + 0xBu) & 0xFFu) << 24));
        const u32 packed3 = ((u8_at(game, scratch + 0xCu) & 0xFFu) | ((u8_at(game, scratch + 0xDu) & 0xFFu) << 8) | ((u8_at(game, scratch + 0xEu) & 0xFFu) << 16) | ((u8_at(game, scratch + 0xFu) & 0xFFu) << 24));
        const u32 constants = 0x08C95408u;
        put(game, output, salt ^ word(game, constants));
        put(game, output + 0x14u, salt ^ word(game, constants + 4u));
        put(game, output + 0x28u, salt ^ word(game, constants + 8u));
        put(game, output + 0x2Cu, packed0);
        put(game, output + 0x30u, packed1);
        put(game, output + 0x34u, packed2);
        put(game, output + 0x38u, packed3);
        put(game, output + 0x3Cu, salt ^ word(game, constants + 0xCu));
        put(game, output + 4u, packed0);
        put(game, output + 8u, packed1);
        put(game, output + 0xCu, packed2);
        put(game, output + 0x10u, packed3);
    } else {
        const u32 packed0 = ((u8_at(game, scratch) & 0xFFu) | ((u8_at(game, scratch + 1u) & 0xFFu) << 8) | ((u8_at(game, scratch + 2u) & 0xFFu) << 16) | ((u8_at(game, scratch + 3u) & 0xFFu) << 24));
        const u32 packed1 = ((u8_at(game, scratch + 4u) & 0xFFu) | ((u8_at(game, scratch + 5u) & 0xFFu) << 8) | ((u8_at(game, scratch + 6u) & 0xFFu) << 16) | ((u8_at(game, scratch + 7u) & 0xFFu) << 24));
        const u32 packed2 = ((u8_at(game, scratch + 8u) & 0xFFu) | ((u8_at(game, scratch + 9u) & 0xFFu) << 8) | ((u8_at(game, scratch + 0xAu) & 0xFFu) << 16) | ((u8_at(game, scratch + 0xBu) & 0xFFu) << 24));
        const u32 packed3 = ((u8_at(game, scratch + 0xCu) & 0xFFu) | ((u8_at(game, scratch + 0xDu) & 0xFFu) << 8) | ((u8_at(game, scratch + 0xEu) & 0xFFu) << 16) | ((u8_at(game, scratch + 0xFu) & 0xFFu) << 24));
        const u32 packed4 = ((u8_at(game, scratch + 0x10u) & 0xFFu) | ((u8_at(game, scratch + 0x11u) & 0xFFu) << 8) | ((u8_at(game, scratch + 0x12u) & 0xFFu) << 16) | ((u8_at(game, scratch + 0x13u) & 0xFFu) << 24));
        const u32 packed5 = ((u8_at(game, scratch + 0x14u) & 0xFFu) | ((u8_at(game, scratch + 0x15u) & 0xFFu) << 8) | ((u8_at(game, scratch + 0x16u) & 0xFFu) << 16) | ((u8_at(game, scratch + 0x17u) & 0xFFu) << 24));
        const u32 packed6 = ((u8_at(game, scratch + 0x18u) & 0xFFu) | ((u8_at(game, scratch + 0x19u) & 0xFFu) << 8) | ((u8_at(game, scratch + 0x1Au) & 0xFFu) << 16) | ((u8_at(game, scratch + 0x1Bu) & 0xFFu) << 24));
        const u32 packed7 = ((u8_at(game, scratch + 0x1Cu) & 0xFFu) | ((u8_at(game, scratch + 0x1Du) & 0xFFu) << 8) | ((u8_at(game, scratch + 0x1Eu) & 0xFFu) << 16) | ((u8_at(game, scratch + 0x1Fu) & 0xFFu) << 24));
        put(game, output, salt ^ word(game, finger));
        put(game, output + 4u, packed0);
        put(game, output + 8u, packed1);
        put(game, output + 0xCu, packed2);
        put(game, output + 0x10u, packed3);
        put(game, output + 0x14u, salt ^ word(game, finger + 4u));
        put(game, output + 0x28u, salt ^ word(game, finger + 8u));
        put(game, output + 0x2Cu, packed4);
        put(game, output + 0x30u, packed5);
        put(game, output + 0x34u, packed6);
        put(game, output + 0x38u, packed7);
        put(game, output + 0x3Cu, salt ^ word(game, finger + 0xCu));
    }
    put(game, output + 0x24u, 0u);
    put(game, output + 0x18u, 0u);
    put(game, output + 0x1Cu, 0u);
    put(game, output + 0x20u, 0u);
}

// Table-driven 64-bit checksum of the `a1` bytes at a0: the state (lo, hi) starts at 0, and each byte xors in the 8-byte
// entry of the table at 0x08CD9688 indexed by (byte ^ lo) & 0xFF, after shifting the state right by 8 bits.
// Returns v0 = lo and v1 = hi.
GT_FUNCTION(0x08B29D9Cu, func_08B29D9C, DoubleWord, (Game &game, u32 begin, u32 a1)) {
    constexpr u32 kTable = 0x08CD9688u;
    const u32 end = begin + a1;
    u32 lo = 0u;
    u32 hi = 0u;
    if (a1 != 0u) {
        u32 p = begin;
        do {
            const u32 index = ((u8_at(game, p) ^ lo) % 0x100u) << 3;
            const u32 entry = kTable + index;
            const u32 next_lo = word(game, entry) ^ ((lo >> 8) | (hi << 24));
            const u32 next_hi = word(game, entry + 4u) ^ (hi >> 8);
            lo = next_lo;
            hi = next_hi;
            p += 1u;
        } while (p != end);
    }
    return pair(lo, hi);
}

// func_08B29E40(value) -> the table-driven hash of its four bytes (low first), starting from 0:
// h = table[(h ^ byte) & 0xFF] ^ (h >> 8), the CRC-32 update step without the initial inversion.
GT_FUNCTION(0x08B29E40u, func_08B29E40, Word, (Game &game, u32 value)) {
    constexpr u32 kByteTable = 0x08CDA288u;
    u32 hash = 0u;
    for (int i = 0; i < 4; ++i, value >>= 8)
        hash = word(game, kByteTable + (((hash ^ value) & 0xFFu) << 2)) ^ (hash >> 8);
    return hash;
}

// 0x08B29ECC (f12 = r, f13 = g, f14 = b, a0 = hue out, a1 = saturation out, a2 = value out; no result): RGB to HSV. The value v is the largest of r, g, b (written to a2; with a tie the later one decides, as the compares go),
// the smallest m comes from the other two, the saturation is (v - m) / v (0 when v is 0, written to a1). A zero saturation gives hue 0. Otherwise the hue in sixths: (g - b) / (v - m) when v is r, 2 + (b - r) / (v - m)
// when v is g, 4 + (r - g) / (v - m) when v is b (else the 0 already stored), times 60, plus 360 when negative, divided by 360 (written to a0).
GT_FUNCTION(0x08B29ECCu, func_08B29ECC, Void, (Game &game, u32 hue_out, u32 saturation_out, u32 value_out, float r, float g, float b)) {
    float f2 = r;
    float f1;
    if (g < r) f1 = b < r ? r : b;
    else f1 = b < g ? g : b;
    float f0;
    if (f2 < g) f0 = r < b ? r : b;
    else f0 = g < b ? g : b;
    const float f3 = f1 - f0;
    f0 = 0.0f;
    put_float(game, value_out, f1);
    if (!(f1 == f0)) f0 = f3 / f1;
    put_float(game, saturation_out, f0);
    put_float(game, hue_out, 0.0f);
    float f12 = 0.0f;
    if (!(float_at(game, saturation_out) == f12)) {
        if (f1 == f2) {
            f12 = (g - b) / f3;
            put_float(game, hue_out, f12);
        } else if (f1 == g) {
            f12 = (b - f2) / f3 + 2.0f;
            put_float(game, hue_out, f12);
        } else if (f1 == b) {
            f12 = (f2 - g) / f3 + 4.0f;
            put_float(game, hue_out, f12);
        }
        f12 = float_at(game, hue_out);
        f12 = hot::psp_mul(f12, 60.0f);
        put_float(game, hue_out, f12);
        if (f12 < 0.0f) {
            f12 = f12 + 360.0f;
            put_float(game, hue_out, f12);
        }
    }
    put_float(game, hue_out, f12 / 360.0f);
}

GT_FUNCTION(0x08B2A0ECu, func_08B2A0EC, Void, (Game &game, u32 first, u32 second, u32 third, float hue, float saturation, float value)) {
    if (saturation == 0.0f) {  // c.eq.s f13, 0 (false for NaN, like the FPU compare)
        put_float(game, third, value);
        put_float(game, second, value);
        put_float(game, first, value);
        return;
    }
    if (1.0f < hue) hue = hue - 1.0f;
    if (hue < 0.0f) hue = hue + 1.0f;
    const float low = hot::psp_mul(1.0f - saturation, value);
    const float scaled = hot::psp_mul(hue, 6.0f);
    // trunc.w.s then the compiler's divide by 6 (magic 0x2AAAAAAB): the quotient, then the remainder as the sector.
    const s32 whole = std::bit_cast<s32>(truncated_word(scaled));
    const s32 quotient = whole / 6;
    const u32 sector = static_cast<u32>(whole - quotient * 6);
    const float fraction = scaled - static_cast<float>(static_cast<s32>(sector));
    const float complement = 1.0f - fraction;
    const float at_fraction = hot::psp_mul(value, 1.0f - hot::psp_mul(saturation, fraction));
    const float at_complement = hot::psp_mul(value, 1.0f - hot::psp_mul(saturation, complement));
    if (sector >= 6u) {
          // sltiu v0, sector, 6: the sector's entry was never reached
        return;
    }
    switch (sector) {
    case 0u:
        put_float(game, first, value);
        put_float(game, second, at_complement);
        put_float(game, third, low);
        break;
    case 1u:
        put_float(game, first, at_fraction);
        put_float(game, second, value);
        put_float(game, third, low);
        break;
    case 2u:
        put_float(game, first, low);
        put_float(game, second, value);
        put_float(game, third, at_complement);
        break;
    case 3u:
        put_float(game, first, low);
        put_float(game, second, at_fraction);
        put_float(game, third, value);
        break;
    case 4u:
        put_float(game, first, at_complement);
        put_float(game, second, low);
        put_float(game, third, value);
        break;
    default:
        put_float(game, first, value);
        put_float(game, second, low);
        put_float(game, third, at_fraction);
        break;
    }
}

GT_FUNCTION(0x08B2A2B0u, func_08B2A2B0, Void, (Game &game, u32 base, s32 first, s32 second)) {
    // Swaps two bits of a bit array.
    const u32 first_mask = 1u << (first & 7);
    const u32 second_mask = 1u << (second & 7);
    const u32 first_byte = base + static_cast<u32>(first >> 3);
    const u32 second_byte = base + static_cast<u32>(second >> 3);
    if (first == second) return;
    const u32 a = static_cast<u32>(s8_at(game, first_byte));
    const u32 b = static_cast<u32>(s8_at(game, second_byte));
    if ((first_mask & a) != 0) {
        put8(game, second_byte, (b | second_mask) & 0xFFu);
    } else {
        put8(game, second_byte, (b & ~second_mask) & 0xFFu);
    }
    u32 result;
    if ((second_mask & b) != 0) {
        result = first_mask | u8_at(game, first_byte);
    } else {
        result = ~first_mask & u8_at(game, first_byte);
    }
    put8(game, first_byte, result & 0xFFu);
}

// The object 8 bytes before the pointer.
GT_FUNCTION(0x08B2A3B0u, func_08B2A3B0, Word, (Game &, u32 a0)) {
    return a0 - 8u;
}

GT_FUNCTION(0x08B2A3B8u, func_08B2A3B8, Word, (Game &, u32 self)) {
    return self + 8u;
}

// Forwards to 08C4FD3C with an 8-byte element size and a callback.
GT_FUNCTION(0x08B2A3C0u, func_08B2A3C0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08C4FD3C(game, a0, a1 << 3, a2, 0x08B2A2B0u);
}

// Swaps the bytes at base+a1 and base+a2.
GT_FUNCTION(0x08B2A3D0u, func_08B2A3D0, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0 + a1;
    const u32 second = a0 + a2;
    const u32 first_value = static_cast<u32>(s8_at(game, first));
    const u32 second_value = u8_at(game, second);
    put8(game, first, static_cast<u8>(second_value));
    put8(game, second, static_cast<u8>(first_value));
    return second_value;
}

// Tail-calls 0x08C501D8 with a1 = a1 * 8 and a3 = 0x08B2A2B0.
GT_FUNCTION(0x08B2A624u, func_08B2A624, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08C501D8(game, a0, a1 << 3, a2, 0x08B2A2B0u);
}

// func_08B2A868(bits, start) -> the first set bit at or after start (bits are MSB-first in each word;
// count at +0x0, words at +0x4), or -1.
GT_FUNCTION(0x08B2A868u, func_08B2A868, Word, (Game &game, u32 a0, u32 start)) {
    const auto count = static_cast<s32>(word(game, a0));
    u32 at = word(game, a0 + 0x4u) + static_cast<u32>((static_cast<s32>(start) >> 5) << 2);
    u32 mask = (0xFFFFFFFFu << (start & 31u)) >> (start & 31u);
    auto base = static_cast<s32>(start & ~31u);
    while (base < count) {
        const auto zeros = static_cast<u32>(std::countl_zero(word(game, at) & mask));
        at += 4u;
        if (zeros < 32u) {
            const auto index = base + static_cast<s32>(zeros);
            return index < count ? static_cast<u32>(index) : 0xFFFFFFFFu;
        }
        base += 32;
        mask = 0xFFFFFFFFu;
    }
    return 0xFFFFFFFFu;
}

// func_08B2A8E0(set) -> set, with every word of its vector (+4..+8) cleared.
GT_FUNCTION(0x08B2A8E0u, func_08B2A8E0, Word, (Game &game, u32 a0)) {
    const u32 last = word(game, a0 + 0x8u) - 4u;
    for (u32 p = word(game, a0 + 0x4u); !(last < p); p += 4u) put(game, p, 0u);
    return a0;
}

// func_08B2A908(bitset, i) -> bit i of the word array at +0x4, most significant bit first.
GT_FUNCTION(0x08B2A908u, func_08B2A908, Word, (Game &game, u32 a0, u32 i)) {
    const u32 bits = word(game, word(game, a0 + 0x4u) + ((i >> 5) << 2));
    return (bits & (1u << (~i & 31u))) != 0u ? 1u : 0u;
}

// func_08B2A934(bitset, i, bool on) -> bitset, setting or clearing bit i (most significant first) of the
// word array at +0x4.
GT_FUNCTION(0x08B2A934u, func_08B2A934, Void, (Game &game, u32 a0, u32 i, u32 a2)) {
    const u32 address = word(game, a0 + 0x4u) + ((i >> 5) << 2);
    const u32 bits = word(game, address);
    const u32 bit = 1u << (~i & 31u);
    put(game, address, (a2 & 0xFFu) != 0u ? (bits | bit) : (bits & ~bit));
}

// Inverts every word of the vector's storage.
GT_FUNCTION(0x08B2A974u, func_08B2A974, Word, (Game &game, u32 self)) {
    const u32 end = word(game, self + 0x8u);
    u32 cursor = word(game, self + 0x4u);
    const u32 last = end - 0x4u;
    while (!(last < cursor)) {
        put(game, cursor, ~word(game, cursor));
        cursor += 0x4u;
    }
    return self;
}

// Fills the words between the two pointers with -1.
GT_FUNCTION(0x08B2A9A4u, func_08B2A9A4, Word, (Game &game, u32 self)) {
    const u32 end = word(game, self + 0x8u);
    u32 cursor = word(game, self + 0x4u);
    const u32 last = end - 0x4u;
    while (!(last < cursor)) {
        put(game, cursor, 0xFFFFFFFFu);
        cursor += 0x4u;
    }
    return self;
}

// func_08B2AABC(a, b) -> a, after copying b's words into a over their common length and clearing
// the rest of a (bit sets as word vectors at +4..+8).
GT_FUNCTION(0x08B2AABCu, func_08B2AABC, Void, (Game &game, u32 a, u32 b)) {
    u32 p = word(game, a + 0x4u);
    u32 q = word(game, b + 0x4u);
    const u32 last = word(game, a + 0x8u) - 4u;
    const auto length_a = static_cast<u32>(static_cast<s32>(word(game, a + 0x8u) - p) >> 2);
    const auto length_b = static_cast<u32>(static_cast<s32>(word(game, b + 0x8u) - q) >> 2);
    u32 copy_end = p + (length_b < length_a ? length_b : length_a) * 4u;
    for (; p < copy_end; p += 4u, q += 4u) put(game, p, word(game, q));
    for (; !(last < copy_end); copy_end += 4u) put(game, copy_end, 0u);
}

// func_08B2AB4C(this, other) -> this: the bit vector ANDed with other's, its tail beyond other cleared.
GT_FUNCTION(0x08B2AB4Cu, func_08B2AB4C, Void, (Game &game, u32 self, u32 other)) {
    const u32 begin = word(game, self + 0x4u), end = word(game, self + 0x8u);
    u32 source = word(game, other + 0x4u);
    const auto mine = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    const auto theirs = static_cast<u32>(static_cast<s32>(word(game, other + 0x8u) - source) >> 2);
    const u32 shared = begin + ((theirs < mine ? theirs : mine) << 2);
    Frame frame(game, 0x10u);
    put(game, frame.at(4u), mine);
    put(game, frame.at(0u), theirs);
    for (u32 at = begin; at < shared; at += 4u, source += 4u) put(game, at, word(game, at) & word(game, source));
    for (u32 at = shared; !(end - 4u < at); at += 4u) put(game, at, 0u);
}

// func_08B2ABE4(a, b) -> a, after a |= b over their common length (bit sets as word vectors at +4..+8).
GT_FUNCTION(0x08B2ABE4u, func_08B2ABE4, Void, (Game &game, u32 a, u32 b)) {
    u32 p = word(game, a + 0x4u);
    u32 q = word(game, b + 0x4u);
    const auto length_a = static_cast<u32>(static_cast<s32>(word(game, a + 0x8u) - p) >> 2);
    const auto length_b = static_cast<u32>(static_cast<s32>(word(game, b + 0x8u) - q) >> 2);
    const u32 end = p + (length_b < length_a ? length_b : length_a) * 4u;
    for (; p < end; p += 4u, q += 4u) put(game, p, word(game, p) | word(game, q));
}

// XORs another bit set into this one.
GT_FUNCTION(0x08B2AC60u, func_08B2AC60, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    const u32 begin = word(game, self + 0x4u);
    const u32 other_end = word(game, other + 0x8u);
    u32 from = word(game, other + 0x4u);
    const u32 end = word(game, self + 0x8u);
    const u32 other_count = static_cast<u32>(static_cast<s32>(other_end - from) >> 2);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    const u32 shorter = other_count < count ? frame.at(0x0u) : frame.at(0x4u);
    put(game, frame.at(0x4u), count);
    put(game, frame.at(0x0u), other_count);
    const u32 stop = begin + (word(game, shorter) << 2);
    for (u32 at = begin; at < stop; at += 0x4u) {
        const u32 value = word(game, at);
        const u32 mask = word(game, from);
        from += 0x4u;
        put(game, at, value ^ mask);
    }
    return self;
}

// func_08B2ACDC(a, b) -> a, after a &= ~b over their common length (bit sets as word vectors at +4..+8).
GT_FUNCTION(0x08B2ACDCu, func_08B2ACDC, Void, (Game &game, u32 a, u32 b)) {
    u32 p = word(game, a + 0x4u);
    u32 q = word(game, b + 0x4u);
    const auto length_a = static_cast<u32>(static_cast<s32>(word(game, a + 0x8u) - p) >> 2);
    const auto length_b = static_cast<u32>(static_cast<s32>(word(game, b + 0x8u) - q) >> 2);
    const u32 end = p + (length_b < length_a ? length_b : length_a) * 4u;
    for (; p < end; p += 4u, q += 4u) put(game, p, word(game, p) & ~word(game, q));
}

// 0x08B2AD5C (a0 = a counted table, a1 = the count): 0x3FFFFFFF < ((a1 + 0x1F) >> 5) reports through 0x08B5A9C8; else the
// count and three zeroed words go in, 0x08B62344 allocates (count + 0x1F) >> 5 words, the end goes at +0xC and the base at
// +4 / +8, 0x08C503D4 fills the range with the frame words at sp + 4 / sp, the end (bytes +
// the base read again from +4) moves to +8 and 0x08B2A8E0(a0) runs.
GT_FUNCTION(0x08B2AD5Cu, func_08B2AD5C, Word, (Game &game, u32 self, u32 count)) {
    Frame frame(game, 0x30u);
    const u32 groups = (count + 0x1Fu) >> 5;
    const bool too_big = 0x3FFFFFFFu < groups;
    put(game, self, count);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 4u + 8u, 0u);
    if (too_big) func_08B5A9C8(game);
    const u32 bytes = groups << 2;
    const u32 base = static_cast<u32>(func_08B62344(game, bytes));
    put(game, self + 4u + 8u, base + bytes);
    put(game, self + 4u, base);
    put(game, self + 8u, base);
    put(game, frame.at(4u), 0u);
    func_08C503D4(game, base, groups, frame.at(4u));
    put(game, self + 8u, bytes + word(game, self + 4u));
    return func_08B2A8E0(game, self);
}

// func_08B2AE10(bitset *this, n): constructor — n bits in words (func_08B62344, cleared by func_08C503D4),
// func_08B2A8E0 to finish; too many raises func_08B5A9C8.
GT_FUNCTION(0x08B2AE10u, func_08B2AE10, Word, (Game &game, u32 self, u32 n)) {
    const u32 words = (n + 31u) >> 5;
    const u32 storage_end = self + 4u;
    put(game, self, n);
    put(game, self + 4u, 0u);
    put(game, storage_end + 4u, 0u);
    put(game, storage_end + 8u, 0u);
    Frame frame(game, 0x30u);
    if (0x3FFFFFFFu < words) (void)func_08B5A9C8(game);
    const u32 bytes = words << 2;
    const u32 storage = static_cast<u32>(func_08B62344(game, bytes));
    put(game, storage_end + 8u, storage + bytes);
    put(game, self + 4u, storage);
    put(game, storage_end + 4u, storage);
    put(game, frame.at(4u), 0u);
    (void)func_08C503D4(game, storage, words, frame.at(4u));
    put(game, storage_end + 4u, bytes + word(game, self + 4u));
    return func_08B2A8E0(game, self);
}

// 0x08B2AFB0: base constructor, then vtable 0x08CDA690 at +0; v0 = the vtable.
GT_FUNCTION(0x08B2AFB0u, func_08B2AFB0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B2B3F8(game, self);
    put(game, self, 0x08CDA690u);
    return 0x08CDA690u;
}

GT_FUNCTION(0x08B2AFE0u, func_08B2AFE0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B2B3F8(game, self);
    put(game, self, 0x08CDA690u);
    return 0x08CDA690u;
}

GT_FUNCTION(0x08B2B010u, func_08B2B010, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA690u);
    return func_08B2B0A8(game, self);
}

GT_FUNCTION(0x08B2B020u, func_08B2B020, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA690u);
    return func_08B2B0A8(game, self);
}

GT_FUNCTION(0x08B2B030u, func_08B2B030, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA690u);
    {
        Frame frame(game, 0x10u);
        func_08B2B0A8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B2B064u, func_08B2B064, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B2B078u, func_08B2B078, Void, (Game &game, u32, u32 a1)) {
    gt_libc_free(game, a1);
}

// 0x08B2B0A8: stores the vtable 0x08CDA6C0 at *this; v0 = it (a base constructor).
GT_FUNCTION(0x08B2B0A8u, func_08B2B0A8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDA6C0u);
    return 0x08CDA6C0u;
}

GT_FUNCTION(0x08B2B0B8u, func_08B2B0B8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDA6C0u);
    return 0x08CDA6C0u;
}

GT_FUNCTION(0x08B2B0C8u, func_08B2B0C8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA6C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B2B0D8u, func_08B2B0D8, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B0E0u, func_08B2B0E0, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B0E8u, func_08B2B0E8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B2B0F0u, func_08B2B0F0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B2B0F8u, func_08B2B0F8, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B100u, func_08B2B100, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B108u, func_08B2B108, Void, (Game &)) {
}

GT_FUNCTION(0x08B2B110u, func_08B2B110, Void, (Game &)) {
}

// Own body (not forward_to_object): the asm's `jr $t9` sits in the delay slot of `addiu $sp, $sp, 0x10`, so the
// tail call runs with the caller's sp. The frame covers only the jal to func_08B2B118.
GT_FUNCTION(0x08B2B1D0u, func_08B2B1D0, Word, (Game &game, u32 self, u32 arg1)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = func_08B2B118(game, self);
    }
    if (object == 0u) {
        return 0u;
    }
    const u32 vtable = word(game, object);
    low_word_before(game, vtable);
    const u32 result = call_address(game, word(game, vtable + 0x1Cu), {object, self, arg1}).v0;
    return result;
}

// Same as forward_to_object with slot 0x24, but the asm pops its 0x10 frame before the tail jump (the jr's delay slot is
// the addiu $sp), so the vtable callee runs at the caller's sp. The frame only covers the func_08B2B118 call here.
GT_FUNCTION(0x08B2B288u, func_08B2B288, Word, (Game &game, u32 self, u32 arg1)) {
    u32 returned = 0u;
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = (returned = func_08B2B118(game, self));
    }
    if (object == 0u) {
        return returned;
    }
    const u32 vtable = word(game, object);
    low_word_before(game, vtable);
    const u32 result = call_address(game, word(game, vtable + 0x24u), {object, self, arg1}).v0;
    return result;
}

// func_08B2B2E4() / func_08B1F178(): the virtual +0x8 of each object of the chains at 0x08D773F4 / 0x08D773EC.
GT_FUNCTION(0x08B2B2E4u, func_08B2B2E4, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D773F4u); node != 0u; node = word(game, node)) {
        const u32 object = word(game, node + 4u);
        (void)call_pointer(game, word(game, word(game, object) + 8u), {object});
    }
}

GT_FUNCTION(0x08B2B330u, func_08B2B330, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    {
        for (u32 node = word(game, 0x08D773F4u); node != 0u; node = word(game, node)) {
            const u32 object = word(game, node + 4u);
            call_pointer(game, word(game, word(game, object) + 0xCu), {object});
        }
    }
}

GT_FUNCTION(0x08B2B3ECu, func_08B2B3EC, Word, (Game &game, u32 first)) {
    (void)first;
    return func_08B2B37C(game, 1u, first);
}

// -1 when the global is set, else 0.
GT_FUNCTION(0x08B2B420u, func_08B2B420, Word, (Game &game)) {
    const u32 flag = word(game, 0x08D68CF4u);
    return flag != 0u ? 0xFFFFFFFFu : 0u;
}

// 0x08B34888(0x08D68CC8), then the counter at 0x08D68CF4 grows by a0 and 0x08D68CC8 is tail-called through 0x08B34B24.
GT_FUNCTION(0x08B2B490u, func_08B2B490, Void, (Game &game, u32 amount)) {
    constexpr u32 kCounter = 0x08D68CF4u;
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, 0x08D68CC8u);
    }
    put(game, kCounter, word(game, kCounter) + amount);
    func_08B34B24(game, 0x08D68CC8u);
}

// func_08B2B4D8(alignment, size) -> the block func_08B35840(alignment, size) gives; while it gives none: func_08B2E064() and, the first time, the
// retry mode func_08B2B490(1) (and func_08B2B490(-1) at the end).
GT_FUNCTION(0x08B2B4D8u, func_08B2B4D8, Word, (Game &game, u32 alignment, u32 size)) {
    Frame frame(game, 0x20u);
    bool retrying = false;
    u32 block;
    while ((block = static_cast<u32>(gt_libc_memalign(game, alignment, size))) == 0u) {
        (void)func_08B2E064(game);
        if (!retrying) {
            retrying = true;
            (void)func_08B2B490(game, 1u);
        }
    }
    if (retrying) (void)func_08B2B490(game, 0xFFFFFFFFu);
    return block;
}

// func_08B2B5E0(size): the same with func_08B35DA0(size).
GT_FUNCTION(0x08B2B5E0u, func_08B2B5E0, Word, (Game &game, u32 size)) {
    Frame frame(game, 0x10u);
    bool retrying = false;
    u32 block;
    while ((block = static_cast<u32>(gt_libc_malloc(game, size))) == 0u) {
        (void)func_08B2E064(game);
        if (!retrying) {
            retrying = true;
            (void)func_08B2B490(game, 1u);
        }
    }
    if (retrying) (void)func_08B2B490(game, 0xFFFFFFFFu);
    return block;
}

GT_FUNCTION(0x08B2B654u, func_08B2B654, Void, (Game &game, u32 self)) {
    constexpr u32 kVtableA6F0 = 0x08CDA6F0u;
    put(game, self, kVtableA6F0);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 0x4u) put(game, self + offset, 0u);
}

// func_08B2B654 with other constants:
GT_FUNCTION(0x08B2B67Cu, func_08B2B67C, Word, (Game &game, u32 self)) {
    constexpr u32 kVtableA6F0 = 0x08CDA6F0u;
    put(game, self, kVtableA6F0);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 0x4u) put(game, self + offset, 0u);
    return kVtableA6F0;
}

// func_08B2B6A4(this, a, b, c): vtable 0x08CDA6F0, +0x4 = a, +0x8 = b, +0xC = c, +0x18 = +0x10 = +0x14 = 0.
GT_FUNCTION(0x08B2B6A4u, func_08B2B6A4, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    put(game, self, 0x08CDA6F0u);
    put(game, self + 4u, a1);
    put(game, self + 8u, a2);
    put(game, self + 12u, a3);
    put(game, self + 24u, 0u);
    put(game, self + 16u, 0u);
    put(game, self + 20u, 0u);
}

// func_08B2B6A4 with other constants:
GT_FUNCTION(0x08B2B6CCu, func_08B2B6CC, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    put(game, self, 0x08CDA6F0u);
    put(game, self + 4u, a1);
    put(game, self + 8u, a2);
    put(game, self + 12u, a3);
    put(game, self + 24u, 0u);
    put(game, self + 16u, 0u);
    put(game, self + 20u, 0u);
}

GT_FUNCTION(0x08B2B6F4u, func_08B2B6F4, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    result = word(game, a0 + 4u);
    put(game, a0 + 0x10u, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0xCu, 0u);
    return result;
}

GT_FUNCTION(0x08B2B70Cu, func_08B2B70C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA6F0u);
    return func_08B2B6F4(game, self);
}

GT_FUNCTION(0x08B2B71Cu, func_08B2B71C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDA6F0u);
    return func_08B2B6F4(game, self);
}

GT_FUNCTION(0x08B2B72Cu, func_08B2B72C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDA6F0u);
    {
        Frame frame(game, 0x10u);
        func_08B2B6F4(game, self);
    }
    func_08B64654(game, self);
}

// func_08B2B760(this, a, b, c) -> func_08B2B6F4(this, a, b, c); the three kept (+0x4..+0xC), +0x10 cleared,
// then this's virtual +0x8.
GT_FUNCTION(0x08B2B760u, func_08B2B760, Word, (Game &game, u32 self, u32 a, u32 b, u32 c)) {
    Frame frame(game, 0x20u);
    const u32 result = func_08B2B6F4(game, self);
    put(game, self + 4u, a);
    put(game, self + 8u, b);
    put(game, self + 12u, c);
    put(game, self + 16u, 0u);
    call_pointer(game, word(game, word(game, self) + 8u), {self});
    return result;
}

GT_FUNCTION(0x08B2B800u, func_08B2B800, Void, (Game &game, u32 list, u32 node)) {
    put(game, node, word(game, list + 0x10u));
    const u32 free_count = word(game, list + 0x18u) + 1u;
    const u32 used = word(game, list + 0x14u) - 1u;
    put(game, list + 0x10u, node);
    put(game, list + 0x18u, free_count);
    put(game, list + 0x14u, used);
}

// Three-way unsigned compare of the words at a1 and a0: -1, 0 or 1.
GT_FUNCTION(0x08B2B8D0u, func_08B2B8D0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 left = word(game, a0);
    const u32 right = word(game, a1);
    const bool less = left < right;
    return less ? 0xFFFFFFFFu : (right < left ? 1u : 0u);
}

// func_08B2B8D0 with other constants:
GT_FUNCTION(0x08B2B8ECu, func_08B2B8EC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 left = word(game, a0 + 4u);
    const u32 right = word(game, a1 + 4u);
    const bool less = left < right;
    return less ? 0xFFFFFFFFu : (right < left ? 1u : 0u);
}

GT_FUNCTION(0x08B2B908u, func_08B2B908, Word, (Game &game, u32 a0)) {
    return func_08B28DC4(game, a0);
}

GT_FUNCTION(0x08B2B910u, func_08B2B910, Void, (Game &game, u32 a0)) {
    func_08B28DC4(game, a0);
}

// func_08B2B97C(this, x): func_08B28DCC(this), +0x2C = +0x30 = 0, then func_08B2B918(this, x) (tail call).
GT_FUNCTION(0x08B2B97Cu, func_08B2B97C, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B28DCC(game, self);
    }
    put(game, self + 44u, 0u);
    put(game, self + 48u, 0u);
    func_08B2B918(game, self, x);
}

// func_08B2B9BC(this, key) -> the index of key in the sorted 8-byte entries (+0x44, count +0x48), or
// ~(insertion point).
GT_FUNCTION(0x08B2B9BCu, func_08B2B9BC, Word, (Game &game, u32 a0, u32 key)) {
    u32 high = word(game, a0 + 0x48u);
    u32 v0 = 0u;
    u32 mid = 0u;
    if (high != 0u) {
        const u32 entries = word(game, a0 + 0x44u);
        u32 low = 0u;
        for (;;) {
            mid = static_cast<u32>(static_cast<s32>(high + low) >> 1);
            const u32 at = word(game, entries + (mid << 3));
            if (at == key) {
                return mid;
            }
            v0 = at < key ? 1u : 0u;
            if (mid == low) break;
            if (v0 != 0u) {
                low = mid;
                if (mid == high) break;
            } else {
                high = mid;
            }
        }
        v0 += mid;
    }
    return ~v0;
}

GT_FUNCTION(0x08B2BA1Cu, func_08B2BA1C, Void, (Game &)) {
}

// func_08B2BA24(this) -> the word at +0x44 minus the word at +0x3C.
GT_FUNCTION(0x08B2BA24u, func_08B2BA24, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x3Cu);
    return word(game, a0 + 0x44u) - kept_v1;
}

// func_08B2BA34(this, at): removes the 8-byte entry `at` from the array whose start is at +0x44
// (func_08B79BAC moves the earlier entries up), one less at +0x48.
GT_FUNCTION(0x08B2BA34u, func_08B2BA34, Void, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    const u32 start = word(game, self + 0x44u);
    put(game, self + 0x44u, start + 8u);
    {
        Frame frame(game, 0x10u);
        gt_libc_memmove(game, start + 8u, start, (a1 - start) & ~7u);
    }
    kept_v1 = word(game, self + 0x48u) - 1u;
    put(game, self + 0x48u, kept_v1);
}

// func_08B2BA7C(this) -> a new 8-byte entry {id, 0} inserted in order for the next free id (+0x28, skipping
// 0 and ids already present), the array start (+0x44) moving down by one entry.
GT_FUNCTION(0x08B2BA7Cu, func_08B2BA7C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 id = word(game, self + 0x28u);
    u32 index;
    for (;;) {
        if (id == 0u) id = 1u;
        put(game, self + 0x28u, id + 1u);
        index = func_08B2B9BC(game, self, id);
        if (static_cast<s32>(index) < 0) break;
        id = word(game, self + 0x28u);
    }
    const u32 offset = (~index) << 3;
    const u32 start = word(game, self + 0x44u);
    put(game, self + 0x44u, start - 8u);
    (void)gt_libc_memmove(game, start - 8u, start, offset);
    put(game, self + 0x48u, word(game, self + 0x48u) + 1u);
    const u32 entry = word(game, self + 0x44u) + offset;
    put(game, entry, id);
    put(game, entry + 0x4u, 0u);
    return entry;
}

// When the flag at a0+0x40 is already 1, returns 1; otherwise sets it and tail-calls 0x08B7A3BC with
// a0 = word(a0+0x44), a1 = word(a0+0x48), a2 = 8 and a3 = 0x08B2B8EC.
GT_FUNCTION(0x08B2BB10u, func_08B2BB10, Void, (Game &game, u32 self)) {
    const u32 flag = word(game, self + 0x40u);
    if (flag == 1u) {
        return;
    }
    const u32 arg0 = word(game, self + 0x44u);
    const u32 arg1 = word(game, self + 0x48u);
    put(game, self + 0x40u, 1u);
    func_08B7A3BC(game, arg0, arg1, 8u, 0x08B2B8ECu);
}

// When the word +0x48 is set: func_08B2BB74(self), then a tail jump to func_08B2BB44(self).
GT_FUNCTION(0x08B2BC5Cu, func_08B2BC5C, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    const Frame original_frame(game, 0x10u);
    answer = word(game, self + 0x48u);
    if (answer == 0u) return;
    func_08B2BB74(game, self);
    func_08B2BB44(game, self);
}

// 0x08B2BCA0 (a0 = object, a1): 0x08B344E0(a0, a1); 0x08B2BC5C(a0, a1); tail 0x08B3457C(a0, a1).
GT_FUNCTION(0x08B2BCA0u, func_08B2BCA0, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, object);
        func_08B2BC5C(game, object);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

// 0x08B2BCD0 (a0 = object): 0x08B28DCC, then the field block reset (+0x28 = -1, +0x40 = 2, the rest zero).
// v0 = -1, v1 = 2.
GT_FUNCTION(0x08B2BCD0u, func_08B2BCD0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B28DCC(game, self);
    put(game, self + 0x28u, 0xFFFFFFFFu);
    put(game, self + 0x40u, 2u);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    return 0xFFFFFFFFu;
}

// func_08B2BD24(this): func_08B28DCC(this), then +0x28 = -1, +0x40 = 2 and the other members cleared.
GT_FUNCTION(0x08B2BD24u, func_08B2BD24, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B28DCC(game, self);
    }
    put(game, self + 40u, 0xFFFFFFFFu);
    put(game, self + 64u, 2u);
    for (const u32 offset : {76u, 44u, 48u, 52u, 56u, 60u, 68u, 72u}) put(game, self + offset, 0u);
}

// Zeroes +0x2C and +0x30 after the call, then tail-calls with this and a1.
GT_FUNCTION(0x08B2BD78u, func_08B2BD78, Word, (Game &game, u32 self, u32 arg)) {
    {
        Frame frame(game, 0x10u);
        func_08B28DCC(game, self);
        put(game, self + 0x2Cu, 0u);
        put(game, self + 0x30u, 0u);
    }
    return func_08B2B918(game, self, arg);
}

// 0x08B2BDB8 (a0 = an owner, a1 = a size): first-fit allocation from the free list at owner + 0x38 (nodes: size at +0, next at +4, in
// address order). A node at least a1 + 8 bytes big is split: the block is taken from its front and the rest stays listed after it. Otherwise
// the whole node is unlinked. v0 is the node, or 0 when no node is big enough.
GT_FUNCTION(0x08B2BDB8u, func_08B2BDB8, Word, (Game &game, u32 owner, u32 size)) {
    u32 result = 0u;
    u32 node = word(game, owner + 0x38u);
    if (node == 0u) {
        return 0u;
    }
    u32 node_size = word(game, node);
    u32 next = word(game, node + 4u);
    u32 prev = 0u;
    if (node_size < size) {
        // skip the nodes too small for the block; `prev` is the last one passed
        u32 cursor = next;
        for (;;) {
            if (next == 0u) {
                return 0u;
            }
            node_size = word(game, cursor);
            const bool too_small = node_size < size;
            next = word(game, next + 4u);
            if (!too_small) {
                prev = node;
                node = cursor;
                break;
            }
            node = cursor;
            cursor = next;
        }
    }
    if (node_size >= size + 8u) {
        const u32 remainder_size = node_size - size - 4u;
        const u32 rest = node + 4u + (size & ~3u);
        put(game, rest + 4u, next);
        next = rest;
        put(game, node, size);
        put(game, rest, remainder_size);
    }
    result = node;
    if (prev == 0u) put(game, owner + 0x38u, next);
    else put(game, prev + 4u, next);
    return result;
}

// func_08B2BE68(this, size) -> a block from func_08B2BDB8, else carved from the arena (+0x3C: a size word,
// then the size rounded down to 4) when func_08B2BA24 leaves room; 0 otherwise.
GT_FUNCTION(0x08B2BE68u, func_08B2BE68, Word, (Game &game, u32 self, u32 size)) {
    Frame frame(game, 0x10u);
    u32 block = func_08B2BDB8(game, self, size);
    if (block == 0u && func_08B2BA24(game, self) >= size + 4u) {
        block = word(game, self + 0x3Cu);
        put(game, block, size);
        put(game, self + 0x3Cu, block + 0x4u + (size & ~3u));
    }
    return block;
}

} // namespace gt::game
