// Structured rewrites of functions from 08ADCF48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Maps the 64-bit value (a2:a3) into the range of the record (a0) built from its words +0x20/+0x24/+0x28 (flags t0: 0x10 is
// 0..ceiling, 0x20 the full range): clamps to the ceiling, or wraps by the signed byte at +0xA via 0x08B6FBA4 or by steps.
GT_FUNCTION(0x08ADCF48u, func_08ADCF48, Word, (Game &game, u32 record, u32, u32 value_lo, u32 value_hi, u32 flags)) {
    Frame frame(game, 0x10u);
    const u32 ceiling = word(game, record + 0x20u);
    u32 base = word(game, record + 0x24u);
    u32 limit = word(game, record + 0x28u);
    if ((flags & 0x10u) != 0u) {
        base = 0u;
        limit = ceiling;
    }
    if ((flags & 0x20u) != 0u) {
        base = 0xFFFFFFFFu;
        limit = 0xFFFFFFFFu;
    }
    const s32 ceiling_high = signed_of(ceiling) >> 31;
    const s32 value_high = signed_of(value_hi);
    const auto capped = [&]() -> u32 {
        if (value_high > ceiling_high) return ceiling;
        if (value_high < ceiling_high) return value_lo;
        return ceiling < value_lo ? ceiling : value_lo;
    };
    if (signed_of(~(limit | base)) >= 0 || !(signed_of(base) < signed_of(limit))) {
        return capped();
    }
    const s32 limit_high = signed_of(limit) >> 31;
    const u32 length = limit - base;
    if (value_high < limit_high || (value_high == limit_high && value_lo < limit)) {
        return value_lo;
    }
    const s32 steps = s8_at(game, record + 0xAu);
    const auto rebased = [&]() -> u32 {
        const u32 difference_lo = value_lo - base;
        const u32 borrow = value_lo < base ? 1u : 0u;
        const u32 difference_hi = value_hi - static_cast<u32>(signed_of(base) >> 31) - borrow;
        // t0-t3 still hold the step count, the limit and the value here.
        const u32 rem = static_cast<u32>(func_08B6FBA4(game, difference_lo, difference_hi, length, static_cast<u32>(signed_of(length) >> 31)));
        return base + rem;
    };
    const auto unrolled = [&](s32 count) -> u32 {
        const s64 product = static_cast<s64>(signed_of(length)) * count;
        return limit + (value_lo - static_cast<u32>(product));
    };
    if (steps == 0) {
        return rebased();
    }
    if (steps < 0) {
        return unrolled(steps + 1);
    }
    const s64 product = static_cast<s64>(signed_of(length)) * steps;
    const u32 sum_lo = limit + static_cast<u32>(product);
    const u32 carry = sum_lo < static_cast<u32>(product) ? 1u : 0u;
    const u32 sum_hi = static_cast<u32>(limit_high) + static_cast<u32>(static_cast<u64>(product) >> 32u) + carry;
    if (value_high < signed_of(sum_hi) || (value_high == signed_of(sum_hi) && value_lo < sum_lo)) {
        return rebased();
    }
    return unrolled(steps + 1);
}

// Handles input action a1 on the object a0: queries the object's +0x34 handler twice and dispatches the first answer,
// writing one of the object's bit fields or calling 0x08AE85E8 / 0x08AE3678 / 0x08AE3708.
// Returns 1, or 0 when 0x08AE3708 reports no change.
GT_FUNCTION(0x08AE5878u, func_08AE5878, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x60u);
    const u32 handler = word(game, object + 0x34u);
    const u32 first = call_pointer(game, handler, {object}).v0;
    const u32 second = call_pointer(game, word(game, object + 0x34u), {object}).v0;
    if (signed_of(first) >= s8_at(game, object + 0x88u) && !(s8_at(game, object + 0x89u) < signed_of(first))) {
        const u32 holder = word(game, object + 0x10u);
        const u32 node = word(game, holder + 0x10u);
        const u32 packed = ((index | 0xB0u) << 16) | (first << 8) | second;
        func_08AE0CD8(game, word(game, node + 0x8u), packed);
    }
    if (!(first < 0x80u)) {
        return 1u;
    }
    const u32 id = static_cast<u32>(s16_at(game, object + 0x1Au));
    const u32 input = object + index + 0x5Cu;
    const u32 bit = 1u << (index & 31u);
    bool changed = true;
    switch (first) {
    case 0:
    case 7:
    case 10:
    case 11: {
        const u32 extra = first == 0 ? 0u : first == 7 ? 2u : first == 10 ? 4u : 3u;
        put(game, frame.at(0u), 0xDu);
        put(game, frame.at(0x4u), index);
        put(game, frame.at(0x8u), extra);
        put(game, frame.at(0xCu), second);
        func_08AE85E8(game, id, frame.at(0u));
        break;
    }
    case 6:
        put8(game, input, second);
        break;
    case 64: {
        const u32 flags = u16_at(game, object + 0x58u);
        if (signed_of(second) < 0x40) {
            if (bit_field(flags, index & 31u, 1u) != 0u) {
                put(game, frame.at(0u), 7u);
                put(game, frame.at(0x4u), index);
                put(game, frame.at(0x8u), 0u);
                func_08AE85E8(game, id, frame.at(0u));
            }
            put16(game, object + 0x58u, u16_at(game, object + 0x58u) & ~bit);
        } else {
            put16(game, object + 0x58u, flags | bit);
        }
        break;
    }
    case 96:
        put8(game, input, u8_at(game, input) + 1u);
        break;
    case 97:
        put8(game, input, u8_at(game, input) - 1u);
        break;
    case 99:
        if (second == 0x16u) {
            const u32 holder = word(game, object + 0x10u);
            const u32 node = word(game, holder + 0x10u);
            func_08AE0CD8(game, word(game, node + 0x8u), u8_at(game, input));
        } else if (signed_of(second) < 0x17) {
            if (second == 0x14u) func_08AE3678(game, object, u8_at(game, input));
        } else if (second == 0x1Eu) {
            changed = func_08AE3708(game, object) != 0u;
        }
        break;
    case 120:
    case 121:
    case 123: {
        const u32 code = first == 120 ? 0xAu : first == 121 ? 0xEu : 7u;
        put(game, frame.at(0u), code);
        put(game, frame.at(0x4u), index);
        if (first == 123) put(game, frame.at(0x8u), 0u);  // the other two leave the word as it is
        func_08AE85E8(game, id, frame.at(0u));
        break;
    }
    case 126:
        put16(game, object + 0x56u, u16_at(game, object + 0x56u) | bit);
        break;
    case 127:
        put16(game, object + 0x56u, u16_at(game, object + 0x56u) & ~bit);
        break;
    default:
        break;
    }
    return changed ? 1u : 0u;
}

} // namespace gt::game
