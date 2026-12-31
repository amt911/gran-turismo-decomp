// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

// Table of 8-byte entries: inline storage at self+0x24, capacity at self+0x64, pointer at self+0x68.
// Returns the address of entry `index`; 0x7FFFFFFF picks the spare entry at self+0x1C or +0x20 by the low byte of flag.
GT_FUNCTION(0x08B65728u, get_or_grow_word_slot, Word, (Game &game, Ptr<Object_08B65728> self, u32 index, u32 flag)) {
    const u32 flag_byte = flag & 0xFFu;
    const Ptr<Object_08B65728_inline_table> inline_table = address_of(self->f24);
    Frame frame(game, 0x20u);
    u32 capacity = 8u;
    Ptr<Object_08B65728_inline_table> table = inline_table;
    return catching(game, [&]() -> u32 {
        if (signed_of(index) >= 8) {
            if (index == 0x7FFFFFFFu) {
                const u32 state = self->f14 | 1u;
                const u32 thrown = state & self->f10;
                self->f14 = state;
                if (thrown != 0u) {
                    func_08B5AA30(game, text_08CB5BA8);
                    begin_catch(game, text_08CB5BA8);
                    const u32 state2 = self->f14 | 1u;
                    const u32 thrown2 = state2 & self->f10;
                    self->f14 = state2;
                    if (thrown2 != 0u) {
                        func_08B5AA30(game, text_08CB5B7C);
                        end_catch(game);
                        const u64 result = func_08B75710(game, text_08CB5B7C);
                        initialize_format_state(game, pointer_cast<Object_08B658FC>(text_08CB5B7C));
                        return static_cast<u32>(result);
                    }
                    if (flag_byte != 0u) self->f20 = 0u;
                    else self->f1C = 0u;
                    end_catch(game);
                    return self + 0x1Cu;
                }
                if (flag_byte != 0u) self->f20 = 0u;
                else self->f1C = 0u;
                return self + 0x1Cu;
            }
            capacity = index + 1u;
            table = static_cast<u32>(operator_new_array(game, capacity << 3u));
            if (index != 0xFFFFFFFFu) {
                for (u32 i = 0u; i != capacity; ++i) {
                    table[i].f0 = 0u;
                    table[i].f4 = 0u;
                }
            }
            const s32 previous_capacity = signed_of(self->f64);
            const Ptr<Object_08B65728_inline_table> previous = self->f68;
            if (previous_capacity > 0) {
                for (s32 i = 0; i < previous_capacity; ++i) {
                    const u32 offset = 8u * static_cast<u32>(i);
                    put(game, table + offset, word(game, previous + offset));
                    put(game, table + offset + 4u, word(game, previous + offset + 4u));
                }
            }
            if (previous != 0u && previous != inline_table) {
                operator_delete_array(game, previous);
                self->f68 = 0u;
            }
        }
        self->f64 = capacity;
        self->f68 = table;
        return table + (index << 3);
    }, [&](u32 exception) -> u32 {
        begin_catch(game, exception);
        const OnException end([&] { end_catch(game); });
        const u32 state2 = self->f14 | 1u;
        const u32 thrown2 = state2 & self->f10;
        self->f14 = state2;
        if (thrown2 != 0u) func_08B5AA30(game, text_08CB5B7C);  // throws
        if (flag_byte != 0u) self->f20 = 0u;
        else self->f1C = 0u;
        end_catch(game);
        return self + 0x1Cu;
    });
}

// ldexp / scalbn on the soft-float library: (low:high = a double x, n = exponent). Returns the 64-bit result in v0:v1.
GT_FUNCTION(0x08B6E74Cu, scale_double_by_exponent, DoubleWord, (Game &game, u32 low, u32 high, u32 n)) {
    GT_FRAME(0x10u);
    const auto multiply = [&](u32 a_low, u32 a_high, u32 b_low, u32 b_high) {
        const u64 product = multiply_doubles(game, a_low, a_high, b_low, b_high);
        low = static_cast<u32>(product);
        high = static_cast<u32>(product >> 32);
    };
    const auto scaled = [&](u32 c_low, u32 c_high) -> u64 {
        const u64 signed_c = copy_sign_double(game, c_low, c_high, low, high);
        multiply(static_cast<u32>(signed_c), static_cast<u32>(signed_c >> 32), c_low, c_high);
        return pair(low, high);
    };
    s32 exponent = static_cast<s32>((high >> 20) & 0x7FFu);
    if (exponent == 0) {
        if (((high & 0x7FFFFFFFu) | low) == 0u) return pair(low, high);
        multiply(low, high, g_08CB68E0, g_08CB68E4);
        exponent = static_cast<s32>((high >> 20) & 0x7FFu) - 54;
        if (signed_of(n) < static_cast<s32>(0xFFFF3CB0u)) {
            multiply(low, high, g_08CB68E8, g_08CB68EC);
            return pair(low, high);
        }
    }
    if (exponent == 0x7FF) {
        return double_add(game, low, high, low, high);
    }
    exponent += signed_of(n);
    if (!(exponent < 2047)) {
        return scaled(g_08CB68F0, g_08CB68F4);
    }
    if (exponent > 0) {
        return pair(low, (high & ~0x7FF00000u) | (static_cast<u32>(exponent) << 20));
    }
    if (exponent < -53) {
        if (static_cast<s32>(0xC350u) < signed_of(n)) {
            return scaled(g_08CB68F0, g_08CB68F4);
        }
        return scaled(g_08CB68E8, g_08CB68EC);
    }
    multiply(low, (high & ~0x7FF00000u) | (static_cast<u32>(exponent + 54) << 20), g_08CB68F8, g_08CB68FC);
    return pair(low, high);
}

} // namespace gt::game
