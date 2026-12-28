// Functions that share the helpers of this file.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct Registration {
    u32 name;
    u32 label;
    u32 source;
    u32 offset;
};

constexpr Registration kRegistrations[] = {
    {data_08CF5724, text_08CA78EC, method_08C8D680, 0x68u},
    {data_08CF5714, text_08CA78F8, method_08C8D678, 0x60u},
    {data_08CF5704, text_08CA7904, method_08C8D670, 0x58u},
    {data_08CF56F4, text_08CA7918, method_08C8D668, 0x50u},
    {data_08CF56E4, text_08CA7924, method_08C8D660, 0x48u},
    {data_08CF56D4, text_08CA7930, method_08C8D658, 0x40u},
    {data_08CF56C4, text_08CA7940, method_08C8D650, 0x38u},
    {data_08CF56B4, text_08CA7950, method_08C8D648, 0x30u},
    {data_08CF56A4, text_08CA795C, method_08C8D640, 0x28u},
    {data_08CF5694, text_08CA7968, method_08C8D638, 0x20u},
    {data_08CF5684, text_08CA7978, method_08C8D630, 0x18u},
    {data_08CF5674, text_08CA7980, method_08C8D628, 0x10u},
    {data_08CF5664, text_08CA7994, method_08C8D620, 0x08u},
    {data_08CF5654, text_08CA79A4, method_08C8D618, 0x00u},
};

u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}

struct DoubleWord {
    u32 low;
    u32 high;
};

DoubleWord double_operation(Game &game, u32 function, DoubleWord left, DoubleWord right) {
    const GuestResult result = call_address(game, function, {left.low, left.high, right.low, right.high});
    return DoubleWord{result.v0, result.v1};
}

} // namespace

// 0x089E519C (a0 = mode, a1 = 0xFFFF for the wildcard): mode 1 with 0xFFFF sets two objects up (0x08B28DCC twice, then
// 0x08A92114 and 0x0897D534 with their tables) and registers the fourteen descriptors; mode 1 with any other a1 returns
// 0xFFFF. Mode 0 with 0xFFFF shuts the two objects down (0x08B28DC4 on the second, then a tail call on the first); any
// other mode returns 0xFFFF (mode out of range: the same, as the branch's delay slot sets v0 either way).
GT_FUNCTION(0x089E519Cu, func_089E519C, Word, (Game &game, u32 mode, u32 argument_value)) {
    u32 result = 0u;
    GT_FRAME(0x80u);
    if (mode == 1u) {
        if (argument_value != 0xFFFFu) return 0xFFFFu;
        func_08B28DCC(game, &g_08CF575C);
        func_08B28DCC(game, &g_08CF5734);
        func_08A92114(game, &g_08CF5638, text_08CA78E0, 0x1F0u, 0x089E4D24u, 0x089E94F8u, 0x089E4D48u);
        result = func_0897D534(game, &g_08CF5628, text_08CA78E0, 0x089E67DCu, 0x089E6798u);
        for (const Registration &registration : kRegistrations) {
            put(game, frame.at(registration.offset), word(game, registration.source));
            put(game, frame.at(registration.offset + 4u), word(game, registration.source + 4u));
            result = func_08C09694(game, registration.name, registration.label, frame.at(registration.offset));
        }
        return result;
    }
    if (mode != 0u) return 0xFFFFu;
    if (argument_value != 0xFFFFu) return 0xFFFFu;
    func_08B28DC4(game, &g_08CF5734);
    frame.close();
    return func_08B28DC4(game, &g_08CF575C);
}

// 0x08B6C158 (a0/a1 = the 64-bit value, a2/a3 = a second one): the three-range polynomial described at the top.
GT_FUNCTION(0x08B6C158u, func_08B6C158, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const DoubleWord value{a0, a1};   // s4, s5
    const DoubleWord other{a2, a3};   // sp+0x10, sp+0x14
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 magnitude = insert_bits(value.high, 0u, 31u, 1u);   // s2: `ins s2, zero, 31, 1`
    const bool small_constant_maybe = !(0x3E3FFFFFu < magnitude);
    // 0x08B71DC8: the odd/even classification; a zero answer returns the constant pair at 0x08CB6818 unchanged.
    if (small_constant_maybe && func_08B71DC8(game, value.low, value.high) == 0u) {
        const DoubleWord answer = (DoubleWord{g_08CB6818, g_08CB681C});
        return pair(answer.low, answer.high);
    }
    // The eleven-step polynomial in value*value (0x08B6C1D4-0x08B6C2D4).
    const DoubleWord square = double_operation(game, 0x08B71394u, value, value);  // s0, s1
    DoubleWord series = double_operation(game, 0x08B71394u, square, (DoubleWord{g_08CB6820, g_08CB6824}));
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{g_08CB6828, g_08CB682C}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B712B0u, series, (DoubleWord{g_08CB6830, g_08CB6834}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{g_08CB6838, g_08CB683C}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B712B0u, series, (DoubleWord{g_08CB6840, g_08CB6844}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{g_08CB6848, g_08CB684C}));
    series = double_operation(game, 0x08B71394u, square, series);  // s6, s7
    DoubleWord result;
    if (magnitude <= 0x3FD33332u) {
        // 0x08B6C3EC: the small-magnitude branch.
        const DoubleWord first = double_operation(game, 0x08B71394u, square, (DoubleWord{g_08CB6850, g_08CB6854}));
        const DoubleWord scaled = double_operation(game, 0x08B71394u, square, series);
        const DoubleWord product = double_operation(game, 0x08B71394u, value, other);
        const DoubleWord moved = double_operation(game, 0x08B712B0u, scaled, product);
        const DoubleWord shifted = double_operation(game, 0x08B712B0u, first, moved);
        result = double_operation(game, 0x08B712B0u, (DoubleWord{g_08CB6818, g_08CB681C}), shifted);
    } else {
        // 0x08B6C2F0: the other two share their tail; only the saved constant pair and the subtracted pair differ.
        DoubleWord saved_pair;   // sp+0x0 / sp+0x4
        DoubleWord stored_pair;  // s2 / s3
        if (magnitude <= 0x3FE90000u) {
            // 0x08B6C4A8: the constant's exponent drops by 0x200000 and 0x08CB6818 moves into the saved slot.
            // The pair goes through the frame: 0x08B6C4AC/(0x08B6C4B0) store it, 0x08B6C4BC/(0x08B6C4C0) load it back.
            local_8 = 0u;
            local_C = magnitude + 0xFFE00000u;
            stored_pair = DoubleWord{local_8, local_C};
            saved_pair = double_operation(game, 0x08B712B0u, (DoubleWord{g_08CB6818, g_08CB681C}), stored_pair);
        } else {
            stored_pair = (DoubleWord{g_08CB6858, g_08CB685C});
            saved_pair = (DoubleWord{g_08CB6860, g_08CB6864});
        }
        const DoubleWord first = double_operation(game, 0x08B71394u, square, (DoubleWord{g_08CB6850, g_08CB6854}));
        const DoubleWord restored = double_operation(game, 0x08B712B0u, first, stored_pair);
        const DoubleWord scaled = double_operation(game, 0x08B71394u, square, series);
        const DoubleWord product = double_operation(game, 0x08B71394u, value, other);
        const DoubleWord moved = double_operation(game, 0x08B712B0u, scaled, product);
        const DoubleWord shifted = double_operation(game, 0x08B712B0u, restored, moved);
        result = double_operation(game, 0x08B712B0u, saved_pair, shifted);
    }
    return pair(result.low, result.high);
}

} // namespace gt::game
