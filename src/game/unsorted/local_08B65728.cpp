// Functions that share the helpers of this file.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Table of 8-byte entries: inline storage at self+0x24, capacity at self+0x64, pointer at self+0x68.
// Returns the address of entry `index`; 0x7FFFFFFF picks the spare entry at self+0x1C or +0x20 by the low byte of flag.
GT_FUNCTION(0x08B65728u, func_08B65728, Word, (Game &game, u32 self, u32 index, u32 flag)) {
    const u32 flag_byte = flag & 0xFFu;
    const u32 inline_table = self + 0x24u;
    Frame frame(game, 0x20u);
    u32 capacity = 8u;
    u32 table = inline_table;
    if (signed_of(index) >= 8) {
        if (index == 0x7FFFFFFFu) {
            const u32 state = word(game, self + 0x14u) | 1u;
            const u32 thrown = state & word(game, self + 0x10u);
            put(game, self + 0x14u, state);
            if (thrown != 0u) {
                func_08B5AA30(game, 0x08CB5BA8u);
                func_08B62198(game, 0x08CB5BA8u);
                const u32 state2 = word(game, self + 0x14u) | 1u;
                const u32 thrown2 = state2 & word(game, self + 0x10u);
                put(game, self + 0x14u, state2);
                if (thrown2 != 0u) {
                    func_08B5AA30(game, 0x08CB5B7Cu);
                    func_08B62260(game);
                    const u64 result = func_08B75710(game, 0x08CB5B7Cu);
                    func_08B658FC(game, 0x08CB5B7Cu);
                    return static_cast<u32>(result);
                }
                if (flag_byte != 0u) put(game, self + 0x20u, 0u);
                else put(game, self + 0x1Cu, 0u);
                func_08B62260(game);
                return self + 0x1Cu;
            }
            if (flag_byte != 0u) put(game, self + 0x20u, 0u);
            else put(game, self + 0x1Cu, 0u);
            return self + 0x1Cu;
        }
        capacity = index + 1u;
        table = static_cast<u32>(func_08B6461C(game, capacity << 3u));
        if (index != 0xFFFFFFFFu) {
            for (u32 i = 0u; i != capacity; ++i) {
                put(game, table + 8u * i, 0u);
                put(game, table + 8u * i + 4u, 0u);
            }
        }
        const s32 previous_capacity = s32_at(game, self + 0x64u);
        const u32 previous = word(game, self + 0x68u);
        if (previous_capacity > 0) {
            for (s32 i = 0; i < previous_capacity; ++i) {
                const u32 offset = 8u * static_cast<u32>(i);
                put(game, table + offset, word(game, previous + offset));
                put(game, table + offset + 4u, word(game, previous + offset + 4u));
            }
        }
        if (previous != 0u && previous != inline_table) {
            func_08B61FC0(game, previous);
            put(game, self + 0x68u, 0u);
        }
    }
    put(game, self + 0x64u, capacity);
    put(game, self + 0x68u, table);
    return table + (index << 3);
}

// ldexp / scalbn on the soft-float library: (low:high = a double x, n = exponent). Returns the 64-bit result in v0:v1.
GT_FUNCTION(0x08B6E74Cu, func_08B6E74C, DoubleWord, (Game &game, u32 low, u32 high, u32 n)) {
    Frame frame(game, 0x10u);
    const auto multiply = [&](u32 a_low, u32 a_high, u32 b_low, u32 b_high) {
        const u64 product = func_08B71394(game, a_low, a_high, b_low, b_high);
        low = static_cast<u32>(product);
        high = static_cast<u32>(product >> 32);
    };
    const auto scaled = [&](u32 c_low, u32 c_high) -> u64 {
        const u64 signed_c = func_08B6EE10(game, c_low, c_high, low, high);
        multiply(static_cast<u32>(signed_c), static_cast<u32>(signed_c >> 32), c_low, c_high);
        return pair(low, high);
    };
    s32 exponent = static_cast<s32>((high >> 20) & 0x7FFu);
    if (exponent == 0) {
        if (((high & 0x7FFFFFFFu) | low) == 0u) return pair(low, high);
        multiply(low, high, word(game, 0x08CB68E0u), word(game, 0x08CB68E4u));
        exponent = static_cast<s32>((high >> 20) & 0x7FFu) - 54;
        if (signed_of(n) < static_cast<s32>(0xFFFF3CB0u)) {
            multiply(low, high, word(game, 0x08CB68E8u), word(game, 0x08CB68ECu));
            return pair(low, high);
        }
    }
    if (exponent == 0x7FF) {
        return func_08B71328(game, low, high, low, high);
    }
    exponent += signed_of(n);
    if (!(exponent < 2047)) {
        return scaled(word(game, 0x08CB68F0u), word(game, 0x08CB68F4u));
    }
    if (exponent > 0) {
        return pair(low, (high & ~0x7FF00000u) | (static_cast<u32>(exponent) << 20));
    }
    if (exponent < -53) {
        if (static_cast<s32>(0xC350u) < signed_of(n)) {
            return scaled(word(game, 0x08CB68F0u), word(game, 0x08CB68F4u));
        }
        return scaled(word(game, 0x08CB68E8u), word(game, 0x08CB68ECu));
    }
    multiply(low, (high & ~0x7FF00000u) | (static_cast<u32>(exponent + 54) << 20),
             word(game, 0x08CB68F8u), word(game, 0x08CB68FCu));
    return pair(low, high);
}

} // namespace gt::game
