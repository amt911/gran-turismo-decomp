// Functions that share the helpers of this file.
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
    {0x08CF5724u, 0x08CA78ECu, 0x08C8D680u, 0x68u},
    {0x08CF5714u, 0x08CA78F8u, 0x08C8D678u, 0x60u},
    {0x08CF5704u, 0x08CA7904u, 0x08C8D670u, 0x58u},
    {0x08CF56F4u, 0x08CA7918u, 0x08C8D668u, 0x50u},
    {0x08CF56E4u, 0x08CA7924u, 0x08C8D660u, 0x48u},
    {0x08CF56D4u, 0x08CA7930u, 0x08C8D658u, 0x40u},
    {0x08CF56C4u, 0x08CA7940u, 0x08C8D650u, 0x38u},
    {0x08CF56B4u, 0x08CA7950u, 0x08C8D648u, 0x30u},
    {0x08CF56A4u, 0x08CA795Cu, 0x08C8D640u, 0x28u},
    {0x08CF5694u, 0x08CA7968u, 0x08C8D638u, 0x20u},
    {0x08CF5684u, 0x08CA7978u, 0x08C8D630u, 0x18u},
    {0x08CF5674u, 0x08CA7980u, 0x08C8D628u, 0x10u},
    {0x08CF5664u, 0x08CA7994u, 0x08C8D620u, 0x08u},
    {0x08CF5654u, 0x08CA79A4u, 0x08C8D618u, 0x00u},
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
    Frame frame(game, 0x80u);
    if (mode == 1u) {
        if (argument_value != 0xFFFFu) return 0xFFFFu;
        func_08B28DCC(game, 0x08CF575Cu);
        func_08B28DCC(game, 0x08CF5734u);
        func_08A92114(game, 0x08CF5638u, 0x08CA78E0u, 0x1F0u, 0x089E4D24u, 0x089E94F8u, 0x089E4D48u);
        result = func_0897D534(game, 0x08CF5628u, 0x08CA78E0u, 0x089E67DCu, 0x089E6798u);
        for (const Registration &registration : kRegistrations) {
            put(game, frame.at(registration.offset), word(game, registration.source));
            put(game, frame.at(registration.offset + 4u), word(game, registration.source + 4u));
            result = func_08C09694(game, registration.name, registration.label, frame.at(registration.offset));
        }
        return result;
    }
    if (mode != 0u) return 0xFFFFu;
    if (argument_value != 0xFFFFu) return 0xFFFFu;
    func_08B28DC4(game, 0x08CF5734u);
    frame.close();
    return func_08B28DC4(game, 0x08CF575Cu);
}

// 0x08B6C158 (a0/a1 = the 64-bit value, a2/a3 = a second one): the three-range polynomial described at the top.
GT_FUNCTION(0x08B6C158u, func_08B6C158, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const DoubleWord value{a0, a1};   // s4, s5
    const DoubleWord other{a2, a3};   // sp+0x10, sp+0x14
    Frame frame(game, 0x50u);
    const u32 magnitude = insert_bits(value.high, 0u, 31u, 1u);   // s2: `ins s2, zero, 31, 1`
    const bool small_constant_maybe = !(0x3E3FFFFFu < magnitude);
    // 0x08B71DC8: the odd/even classification; a zero answer returns the constant pair at 0x08CB6818 unchanged.
    if (small_constant_maybe && func_08B71DC8(game, value.low, value.high) == 0u) {
        const DoubleWord answer = (DoubleWord{word(game, 0x08CB6818u), word(game, 0x08CB6818u + 4u)});
        return pair(answer.low, answer.high);
    }
    // The eleven-step polynomial in value*value (0x08B6C1D4-0x08B6C2D4).
    const DoubleWord square = double_operation(game, 0x08B71394u, value, value);  // s0, s1
    DoubleWord series = double_operation(game, 0x08B71394u, square, (DoubleWord{word(game, 0x08CB6820u), word(game, 0x08CB6820u + 4u)}));
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{word(game, 0x08CB6828u), word(game, 0x08CB6828u + 4u)}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B712B0u, series, (DoubleWord{word(game, 0x08CB6830u), word(game, 0x08CB6830u + 4u)}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{word(game, 0x08CB6838u), word(game, 0x08CB6838u + 4u)}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B712B0u, series, (DoubleWord{word(game, 0x08CB6840u), word(game, 0x08CB6840u + 4u)}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{word(game, 0x08CB6848u), word(game, 0x08CB6848u + 4u)}));
    series = double_operation(game, 0x08B71394u, square, series);  // s6, s7
    DoubleWord result;
    if (magnitude <= 0x3FD33332u) {
        // 0x08B6C3EC: the small-magnitude branch.
        const DoubleWord first = double_operation(game, 0x08B71394u, square, (DoubleWord{word(game, 0x08CB6850u), word(game, 0x08CB6850u + 4u)}));
        const DoubleWord scaled = double_operation(game, 0x08B71394u, square, series);
        const DoubleWord product = double_operation(game, 0x08B71394u, value, other);
        const DoubleWord moved = double_operation(game, 0x08B712B0u, scaled, product);
        const DoubleWord shifted = double_operation(game, 0x08B712B0u, first, moved);
        result = double_operation(game, 0x08B712B0u, (DoubleWord{word(game, 0x08CB6818u), word(game, 0x08CB6818u + 4u)}), shifted);
    } else {
        // 0x08B6C2F0: the other two share their tail; only the saved constant pair and the subtracted pair differ.
        DoubleWord saved_pair;   // sp+0x0 / sp+0x4
        DoubleWord stored_pair;  // s2 / s3
        if (magnitude <= 0x3FE90000u) {
            // 0x08B6C4A8: the constant's exponent drops by 0x200000 and 0x08CB6818 moves into the saved slot.
            // The pair goes through the frame: 0x08B6C4AC/(0x08B6C4B0) store it, 0x08B6C4BC/(0x08B6C4C0) load it back.
            put(game, frame.at(0x8u), 0u);
            put(game, frame.at(0xCu), magnitude + 0xFFE00000u);
            stored_pair = DoubleWord{word(game, frame.at(0x8u)), word(game, frame.at(0xCu))};
            saved_pair = double_operation(game, 0x08B712B0u, (DoubleWord{word(game, 0x08CB6818u), word(game, 0x08CB6818u + 4u)}), stored_pair);
        } else {
            stored_pair = (DoubleWord{word(game, 0x08CB6858u), word(game, 0x08CB6858u + 4u)});
            saved_pair = (DoubleWord{word(game, 0x08CB6860u), word(game, 0x08CB6860u + 4u)});
        }
        const DoubleWord first = double_operation(game, 0x08B71394u, square, (DoubleWord{word(game, 0x08CB6850u), word(game, 0x08CB6850u + 4u)}));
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
