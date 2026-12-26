// Functions from 08B70000 on, in address order.
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08B702B4(a0:a1 = n, a2:a3 = d) -> v0:v1: unsigned 64-bit division, libgcc's udivmoddi4 shape (normalising
// through the leading-zero table at 0x08C966C8, two 16-bit quotient digits per word). A zero divisor takes its
// `d0 = 1 / d0` step, which the Allegrex divu answers with 0xFFFFFFFF, so n is then divided by 0xFFFFFFFF.
GT_FUNCTION(0x08B702B4u, func_08B702B4, DoubleWord, (Game &, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u64 n = (u64{a1} << 32) | a0;
    const u64 d = (u64{a3} << 32) | a2;
    const u64 q = n / (d != 0u ? d : 0xFFFFFFFFu);
    return pair(static_cast<u32>(q), static_cast<u32>(q >> 32));
}

// func_08B708C4: u64 remainder, dividend = a1:a0, divisor = a3:a2; v0 = low word, v1 = high word.
GT_FUNCTION(0x08B708C4u, func_08B708C4, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const u64 dividend = (static_cast<u64>(a1) << 32) | a0;
    const u64 divisor = (static_cast<u64>(a3) << 32) | a2;
    const u64 remainder = dividend % divisor;
    return pair(static_cast<u32>(remainder), static_cast<u32>(remainder >> 32));
}

// func_08B70F28(f12): func_08B71F2C(&x, &out) fills out[0..4] from the float x (kept on the stack); func_08B71E98(out[0], out[1], out[2], a3,
// out[3] << 30, out[3] >> 2) follows. v0 / v1 = its 64-bit result (callers read v1).
GT_FUNCTION(0x08B70F28u, func_08B70F28, DoubleWord, (Game &game, float f0)) {
    Frame frame(game, 0x30u);
    put(game, frame.at(0u), std::bit_cast<u32>(f0));
    (void)func_08B71F2C(game, frame.at(0u), frame.at(4u));
    const u32 t0 = word(game, frame.at(0x10u));
    const u32 a0 = word(game, frame.at(4u));
    const u32 a1 = word(game, frame.at(8u));
    const u32 a2 = word(game, frame.at(0xCu));
    const u64 packed = func_08B71E98(game, a0, a1, a2, 0u, t0 << 30, t0 >> 2);
    return pair(static_cast<u32>(packed), static_cast<u32>(packed >> 32));
}

// func_08B71720(a, b, c, d): the soft-float divide on two unpacked values: the four argument words go to frame +0..+0xC,
// func_08B72314(frame, x) and func_08B72314(frame + 8, y) unpack them into 0x18-byte records at +0x10 (x) / +0x28 (y)
// {class, sign, exponent, -, low, high}; the packed result is made by func_08B72030(record). Class below 2 returns that
// operand; class 4 / 2 of x gives x (or the constant at 0x08C966B0 when y has the same class); y of class 4 gives a zero
// record; y of class 2 turns x into class 4. Otherwise the signs are xored, the exponents subtracted and the 64-bit
// mantissas divided by 0x3C shift-and-subtract steps, with the round-to-even fix on the low byte (0x80) at the end.
GT_FUNCTION(0x08B71720u, func_08B71720, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x50u);
    const u32 x = frame.at(0x10u);
    const u32 y = frame.at(0x28u);
    put(game, frame.at(0u), a0);
    put(game, frame.at(4u), a1);
    put(game, frame.at(8u), a2);
    put(game, frame.at(0xCu), a3);
    func_08B72314(game, frame.at(0u), x);
    func_08B72314(game, frame.at(8u), y);
    const u32 x_class = word(game, x);
    if (x_class < 2u) {
        return func_08B72030(game, x);
    }
    const u32 y_class = word(game, y);
    if (y_class < 2u) {
        return func_08B72030(game, y);
    }
    put(game, x + 4u, word(game, x + 4u) ^ word(game, y + 4u));
    if (x_class == 4u || x_class == 2u) {
        if (y_class != x_class) return func_08B72030(game, x);
        else return func_08B72030(game, 0x08C966B0u);
    }
    if (y_class == 4u) {
        put(game, x + 0x10u, 0u);
        put(game, x + 0x14u, 0u);
        put(game, x + 8u, 0u);
        return func_08B72030(game, x);
    }
    if (y_class == 2u) {
        put(game, x, 4u);
        return func_08B72030(game, x);
    }
    u32 exponent = word(game, x + 8u) - word(game, y + 8u);
    u32 high = word(game, x + 0x14u);
    u32 low = word(game, x + 0x10u);
    const u32 divisor_high = word(game, y + 0x14u);
    const u32 divisor_low = word(game, y + 0x10u);
    put(game, x + 8u, exponent);
    bool below = high < divisor_high;
    bool shift_first = below;
    if (!below && high == divisor_high) shift_first = low < divisor_low;
    if (shift_first) {
        high = (low >> 31) | (high << 1);
        low <<= 1;
        put(game, x + 8u, exponent - 1u);
        below = high < divisor_high;
    }
    u32 bit_low = 0u;
    u32 bit_high = 0x10000000u;
    u32 quotient_low = 0u;
    u32 quotient_high = 0u;
    for (u32 steps = 0x3Du - 1u;; --steps) {
        if (!below) {
            const u32 next_low = low - divisor_low;
            const u32 borrow = low < next_low ? 1u : 0u;
            const u32 next_high = high - divisor_high - borrow;
            if (!(high == divisor_high && low < divisor_low)) {
                quotient_low |= bit_low;
                quotient_high |= bit_high;
                low = next_low;
                high = next_high;
            }
        }
        const u32 new_bit_low = (bit_low >> 1) | (bit_high << 31);
        const u32 new_bit_high = bit_high >> 1;
        high = (high << 1) | (low >> 31);
        low <<= 1;
        bit_low = new_bit_low;
        bit_high = new_bit_high;
        if (steps == 0u) break;
        below = high < divisor_high;
    }
    if ((quotient_low & 0xFFu) == 0x80u && (quotient_low & 0x100u) == 0u && (low | high) != 0u) {
        const u32 sum = quotient_low + 0x80u;
        quotient_high += sum < quotient_low ? 1u : 0u;
        quotient_low = sum & ~0xFFu;
    }
    put(game, x + 0x10u, quotient_low);
    put(game, x + 0x14u, quotient_high);
    return func_08B72030(game, x);
}

GT_FUNCTION(0x08B71980u, func_08B71980, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x50u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(game, frame.at(0u), a0);
    put(game, frame.at(4u), a1);
    put(game, frame.at(8u), a2);
    put(game, frame.at(0xCu), a3);
    func_08B72314(game, frame.at(0u), first);
    func_08B72314(game, frame.at(8u), second);
    u32 answer = 1u;
    if (word(game, first) >= 2u && word(game, second) >= 2u) answer = func_08B72440(game, first, second);
    return answer;
}

GT_FUNCTION(0x08B71A08u, func_08B71A08, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x50u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(game, frame.at(0u), a0);
    put(game, frame.at(4u), a1);
    put(game, frame.at(8u), a2);
    put(game, frame.at(0xCu), a3);
    func_08B72314(game, frame.at(0u), first);
    func_08B72314(game, frame.at(8u), second);
    u32 answer = 1u;
    if (word(game, first) >= 2u && word(game, second) >= 2u) answer = func_08B72440(game, first, second);
    return answer;
}

GT_FUNCTION(0x08B71BD0u, func_08B71BD0, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x50u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(game, frame.at(0u), a0);
    put(game, frame.at(4u), a1);
    put(game, frame.at(8u), a2);
    put(game, frame.at(0xCu), a3);
    func_08B72314(game, frame.at(0u), first);
    func_08B72314(game, frame.at(8u), second);
    u32 answer = 1u;
    if (word(game, first) >= 2u && word(game, second) >= 2u) answer = func_08B72440(game, first, second);
    return answer;
}

GT_FUNCTION(0x08B71C58u, func_08B71C58, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x50u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(game, frame.at(0u), a0);
    put(game, frame.at(4u), a1);
    put(game, frame.at(8u), a2);
    put(game, frame.at(0xCu), a3);
    func_08B72314(game, frame.at(0u), first);
    func_08B72314(game, frame.at(8u), second);
    u32 answer = 1u;
    if (word(game, first) >= 2u && word(game, second) >= 2u) answer = func_08B72440(game, first, second);
    return answer;
}

// func_08B71EC8(a0, a1): func_08B72314(&{a0, a1}, &out) fills out[0..7]; func_08B72004(out[0], out[1], out[2], a3, t0, 0) is called with
// a3 = out[7] << 2 | out[6] >> 30 | t0 and t0 = whether the low 30 bits of out[6] are non-zero. v0 / v1 / f0 = its own: the float comes
// back in $f0 (func_08B72564 ends every path with `mtc1 $a2, $f0`), so callers (func_08B71EC8(func_08B77BF4(text)) in hot_batch_94) read f0, not v0.
GT_FUNCTION(0x08B71EC8u, func_08B71EC8, Float, (Game &game, u32 a0_given, u32 a1_given)) {
    Frame frame(game, 0x30u);
    put(game, frame.at(0u), a0_given);
    put(game, frame.at(4u), a1_given);
    (void)func_08B72314(game, frame.at(0u), frame.at(8u));
    const u32 low = word(game, frame.at(0x18u));
    const u32 high = word(game, frame.at(0x1Cu));
    const u32 a0 = word(game, frame.at(8u));
    const u32 a1 = word(game, frame.at(0xCu));
    const u32 a2 = word(game, frame.at(0x10u));
    const u32 sticky = (low & 0x3FFFFFFFu) != 0u ? 1u : 0u;
    const u32 a3 = sticky | ((high << 2) | (low >> 30));
    const float packed = func_08B72004(game, a0, a1, a2, a3);
    return packed;
}

// 0x08B72314 (a0 = a double split into two little-endian words, a1 = the 0x18-byte unpacking): the sign goes to +0x4, a
// kind code to +0x0 (2 zero, 3 normal, 4 infinity, 1 a signalling NaN, 0 a quiet NaN), the exponent to +0x8 and the 53-bit
// mantissa to +0x10/+0x14; a denormal is shifted left until its top bit is set, one exponent step per shift.
GT_FUNCTION(0x08B72314u, func_08B72314, Void, (Game &game, u32 source, u32 destination)) {
    const u32 low = word(game, source);
    const u32 high = word(game, source + 4u);
    const u32 exponent = (high >> 20) & 0x7FFu;
    const u32 high_mantissa = high & 0xFFFFFu;
    put(game, destination + 4u, high >> 31);
    if (exponent == 0x7FFu) {
        if ((low | high_mantissa) == 0u) {
            put(game, destination, 4u);
            return;
        }
        const u32 quiet = high_mantissa & 0x80000u;
        put(game, destination, quiet == 0u ? 1u : 0u);
        put(game, destination + 0x10u, low);
        put(game, destination + 0x14u, high_mantissa);
        return;
    }
    if (exponent == 0u) {
        if ((low | high_mantissa) == 0u) {
            put(game, destination, 2u);
            return;
        }
        u32 mantissa_high = (high_mantissa << 8) | (low >> 24);
        u32 mantissa_low = low << 8;
        u32 exponent_out = 0xFFFFFC02u;
        if (mantissa_high <= 0x0FFFFFFFu) {
            do {
                const u32 carry = mantissa_low >> 31;
                const u32 shifted = (mantissa_high << 1) | carry;
                mantissa_low <<= 1;
                mantissa_high = shifted;
                --exponent_out;
            } while (0x0FFFFFFFu >= mantissa_high);
        }
        put(game, destination, 3u);
        put(game, destination + 8u, exponent_out);
        put(game, destination + 0x10u, mantissa_low);
        put(game, destination + 0x14u, mantissa_high);
        return;
    }
    put(game, destination, 3u);
    put(game, destination + 8u, exponent - 0x3FFu);
    put(game, destination + 0x10u, low << 8);
    put(game, destination + 0x14u, ((high_mantissa << 8) | (low >> 24)) | 0x10000000u);
}

GT_FUNCTION(0x08B726ECu, func_08B726EC, Word, (Game &game, u32 self)) {
    return word(game, self + 1240u);
}

GT_FUNCTION(0x08B726F4u, func_08B726F4, Word, (Game &game, u32 self)) {
    return word(game, self + 1244u);
}

GT_FUNCTION(0x08B726FCu, func_08B726FC, Word, (Game &game, u32 self)) {
    return word(game, self + 1248u);
}

// 0x08B72704 (a0 = code, a1 = argument): dispatch on the low byte / 0x70 group; 0 for 0xFF, 0x50 and
// the 0 / 0x10 groups, a tail call for 0x20 / 0x40 / 0x30, and a 0x08B77B04 tick before the 0x60 /
// 0x70 default (which tail-calls 0x08B726FC).
GT_FUNCTION(0x08B72704u, func_08B72704, Word, (Game &game, u32 a0, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 code = a0 & 0xFFu;
    if (code == 0xFFu) { return 0u;  }
    const u32 group = code & 0x70u;
    if (group == 0x20u) { frame.close();
                          return func_08B726EC(game, argument_value);  }
    if (group < 0x21u) { return 0u;  }
    if (group == 0x40u) { frame.close();
                          return func_08B726FC(game, argument_value);  }
    if (group == 0x50u) { return 0u;  }
    if (group == 0x30u) { frame.close();
                          return func_08B726F4(game, argument_value);  }
    func_08B77B04(game);
    if (group == 0x10u) { return 0u;  }
    func_08B77B04(game);
    frame.close();
    return func_08B726FC(game, argument_value);
}

GT_FUNCTION(0x08B727D8u, func_08B727D8, Word, (Game &game, u32 source, u32 a1)) {
    u32 result = 0u;
    u32 value = 0u;
    u32 shift = 0u;
    u32 byte;
    do {
        byte = u8_at(game, source);
        ++source;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
    } while (static_cast<s32>(static_cast<s8>(byte)) < 0);
    if (shift < 0x20u && (byte & 0x40u) != 0u) value |= 0xFFFFFFFFu << (shift & 31u);
    result = source;
    put(game, a1, value);
    return result;
}

// Getter: returns the word at +0x4CC of a0.
GT_FUNCTION(0x08B729BCu, func_08B729BC, Word, (Game &game, u32 self)) {
    return word(game, self + 0x4CCu);
}

GT_FUNCTION(0x08B72A14u, func_08B72A14, Word, (Game &game, u32 self)) {
    return word(game, self + 1232u);
}

GT_FUNCTION(0x08B72A1Cu, func_08B72A1C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 1232u, value);
}

GT_FUNCTION(0x08B72A24u, func_08B72A24, Word, (Game &game, u32 self)) {
    return word(game, self + 1236u);
}

// 0x08B72A2C: 0x08B7721C(a0 - 1, &out) fills the word at sp + 8; the function returns 0 when that call returned 0
// and the filled word otherwise (the asm's `movz v1, zero, v0`).
GT_FUNCTION(0x08B72A2Cu, func_08B72A2C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    const u32 found = func_08B7721C(game, a0 - 1u, frame.at(0x0u));
    const u32 out = word(game, frame.at(0x8u));
    return found == 0u ? 0u : out;
}

// 0x08B72A58: no arguments. The 306 byte stores (one `sb` per byte, the value 4 loaded once into v0) fill the global block
// 0x08D72BB4 .. 0x08D72CE5 with 4; the last delay slot store is the final instruction, so v0 = 4 on the only exit.
GT_FUNCTION(0x08B72A58u, func_08B72A58, Void, (Game &game)) {
    const u32 value = 4u;
    for (u32 i = 0; i < 306u; ++i) {
        put8(game, 0x08D72BB4u + i, static_cast<u8>(value));
    }
}

} // namespace gt::game
