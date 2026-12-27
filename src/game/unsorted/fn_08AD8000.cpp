// Functions from 08AD8000 on, in address order.
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Whether the second and third arguments are equal.
GT_FUNCTION(0x08AD8068u, func_08AD8068, Word, (Game &, u32, u32 a1, u32 a2)) {
    return a1 == a2 ? 1u : 0u;
}

GT_FUNCTION(0x08AD8074u, func_08AD8074, Void, (Game &)) {
}

GT_FUNCTION(0x08AD807Cu, func_08AD807C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD8084u, func_08AD8084, Void, (Game &)) {
}

GT_FUNCTION(0x08AD808Cu, func_08AD808C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD828Cu, func_08AD828C, Void, (Game &)) {
}

// 0x08AD8308: initialise the fields at +0x2C (0xC8), +0x34/+0x38 (1.0f), +0x40 (a1), +0x44 (byte 0) and
// +0x30/+0x3C (0).
GT_FUNCTION(0x08AD8308u, func_08AD8308, Word, (Game &game, u32 self, u32 a1)) {
    const u32 one = bits_of(1.0f);
    put(game, self + 0x2Cu, 0xC8u);
    put(game, self + 0x38u, one);
    put(game, self + 0x40u, a1);
    put8(game, self + 0x44u, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, one);
    put(game, self + 0x3Cu, 0u);
    return 0xC8u;
}

// func_08AD84B4(size, clear) -> a 16-byte-aligned block from the allocator hook at 0x08CDFB34 (cleared when
// asked), counted in 0x08D405E0; 0 — with a diagnostic — when it fails or comes back misaligned (freed by
// func_08AD85C8).
GT_FUNCTION(0x08AD84B4u, func_08AD84B4, Word, (Game &game, u32 size, u32 clear)) {
    Frame frame(game, 0x10u);
    const u32 block = call_pointer(game, word(game, 0x08CDFB34u), {size, clear}).v0;
    if (block == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
        (void)func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9085Cu, 168u, 0x08C90880u, size);
        return 0u;
    }
    if ((block & 15u) != 0u) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
        (void)func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9085Cu, 174u, 0x08C90868u, block);
        (void)func_08AD85C8(game, block);
        return 0u;
    }
    if (clear != 0u) (void)gt_libc_memset(game, block, 0u, size);
    put(game, 0x08D405E0u, word(game, 0x08D405E0u) + size);
    return block;
}

// func_08AD85C8(p, ...) -> the hook at 0x08CDFB38 (p, ...) for a non-null p.
GT_FUNCTION(0x08AD85C8u, func_08AD85C8, Void, (Game &game, u32 a0)) {
    constexpr u32 kHookFB38 = 0x08CDFB38u;
    if (a0 == 0u) return;
    Frame frame(game, 0x10u);
    call_address(game, word(game, kHookFB38), {a0});
}

// 0x08AD85F0 (a0 = source, a1 = destination or 0 for a count only, a2 = stop set, a3 = skip set): skips the a3 characters at the start of the
// source, then copies up to the first a2 character or NUL (a negative lead byte copies its trail byte too). The trailing a3 characters are cut off
// the destination (never before a1), and v0 = the source moved past the run of a3 characters that follows the copy.
GT_FUNCTION(0x08AD85F0u, func_08AD85F0, Word, (Game &game, u32 source, u32 begin, u32 stop_set, u32 skip_set)) {
    Frame frame(game, 0x20u);
    u32 src = source;
    u32 dst = begin;
    s32 c = static_cast<s32>(static_cast<u32>(s8_at(game, src)));
    while (c != 0 && func_08B7BA50(game, skip_set, static_cast<u32>(c)) != 0u) {
        ++src;
        c = static_cast<s32>(static_cast<u32>(s8_at(game, src)));
    }
    while (c != 0 && func_08B7BA50(game, stop_set, static_cast<u32>(c)) == 0u) {
        if (c < 0) {
            if (dst != 0u) {
                put8(game, dst, u8_at(game, src));
                put8(game, dst + 1u, u8_at(game, src + 1u));
                dst += 2u;
            }
            src += 2u;
        } else {
            if (dst != 0u) {
                put8(game, dst, u8_at(game, src));
                ++dst;
            }
            ++src;
        }
        c = static_cast<s32>(static_cast<u32>(s8_at(game, src)));
    }
    if (dst != 0u) {
        for (;;) {
            if (dst == begin) {
                put8(game, dst, 0u);
                break;
            }
            if (func_08B7BA50(game, skip_set, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (dst - 1u)))))) == 0u) {
                put8(game, dst, 0u);
                break;
            }
            --dst;
        }
    }
    c = static_cast<s32>(static_cast<u32>(s8_at(game, src)));
    if (c != 0 && func_08B7BA50(game, stop_set, static_cast<u32>(c)) != 0u) ++src;
    for (;;) {
        c = static_cast<s32>(static_cast<u32>(s8_at(game, src)));
        if (c == 0 || func_08B7BA50(game, skip_set, static_cast<u32>(c)) == 0u) break;
        ++src;
    }
    return src;
}

// A 0x410-byte buffer on the frame: call 0x08AD8754 (argument, buffer) repeatedly; count the answers while their first byte
// is nonzero, and stop when both the answer's byte and the buffer's first byte are zero. v0 = count.
GT_FUNCTION(0x08AD87B4u, func_08AD87B4, Word, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x410u);
    const u32 buffer = frame.at(0u);
    u32 count = 0u;
    for (;;) {
        const u32 answer = func_08AD8754(game, argument_value, buffer);
        argument_value = answer;
        if (u8_at(game, answer) != 0u) {
            ++count;
            continue;
        }
        if (u8_at(game, buffer) == 0u) {
            return count;
        }
        ++count;
    }
}

// Runs one of two copy routines on the destination and returns it.
GT_FUNCTION(0x08AD88D4u, func_08AD88D4, Word, (Game &game, u32 a0, u32 name, u32 destination, u32 source)) {
    const Frame frame(game, 0x10u);
    if (func_08AD8800(game, a0, name, destination) == 0u) {
        func_08B7BB6C(game, destination, source);
    } else if ((word(game, 0x08CDFB3Cu) & 4u) != 0u) {
        func_08AD8464(game, 0x08C908ACu, name, destination);
    }
    return destination;
}

// func_08AD8960(a, name, char **out, fallback) -> *out: the copy (func_08B77BFC) of what func_08AD8800 finds,
// logged (func_08AD8464 with 0x08C908B4) when bit 2 of 0x08CDFB3C is set; fallback when nothing is found.
GT_FUNCTION(0x08AD8960u, func_08AD8960, Void, (Game &game, u32 a0, u32 name, u32 out, u32 fallback)) {
    Frame frame(game, 0x20u);
    if (func_08AD8800(game, a0, name, frame.at(0u)) == 0u) {
        put(game, out, fallback);
    } else {
        const u32 copy = func_08B77BFC(game, frame.at(0u));
        put(game, out, copy);
        if (const u32 verbose = word(game, 0x08CDFB3Cu) & 4u; verbose != 0u)
            (void)func_08AD8464(game, 0x08C908B4u, name, copy, verbose);
    }
}

// Bounded string copy: at most count-1 characters of src into dst, stopping at the first zero byte, then a terminator.
GT_FUNCTION(0x08AD89ECu, func_08AD89EC, Word, (Game &game, u32 dst, u32 src, u32 a2)) {
    u32 result = 0u;
    const s32 limit = static_cast<s32>(a2) - 1;
    u32 copied = 0u;
    u32 character = u8_at(game, src);
    result = character;
    if (character != 0u && limit > 0) {
        for (;;) {
            put8(game, dst + copied, character);
            ++copied;
            character = u8_at(game, src + copied);
            result = character;
            if (character == 0u || static_cast<s32>(copied) >= limit) break;
        }
    }
    put8(game, dst + copied, 0u);
    return result;
}

// 0x08AD8A30 (a0 = destination buffer, a1 = source string, a2 = buffer size): appends the source after the
// destination's current end, bounded by the size. v0 = the copy call's answer.
GT_FUNCTION(0x08AD8A30u, func_08AD8A30, Word, (Game &game, u32 destination, u32 source, u32 size)) {
    Frame frame(game, 0x10u);
    const u32 used = gt_libc_strlen(game, destination);
    return func_08AD89EC(game, destination + used, source, size - used);
}

// Wildcard match of a string against a pattern with '*' and '?'; recursive.
GT_FUNCTION(0x08AD8AF0u, func_08AD8AF0, Word, (Game &game, u32 pattern, u32 text)) {
    Frame frame(game, 0x10u);
    const s32 symbol = s8_at(game, pattern);
    u32 matched = 0u;
    if (symbol == 0x2A) {
        if (func_08AD8AF0(game, pattern + 1u, text) != 0u) {
            matched = 1u;
        } else if (s8_at(game, text) != 0) {
            if (func_08AD8AF0(game, pattern, text + 1u) != 0u) matched = 1u;
        }
    } else if (symbol == 0) {
        matched = static_cast<u32>(s8_at(game, text)) < 1u ? 1u : 0u;
    } else if (symbol == 0x3F) {
        if (s8_at(game, text) != 0)
            matched = func_08AD8AF0(game, pattern + 1u, text + 1u) != 0u ? 1u : 0u;
    } else if (symbol == s8_at(game, text)) {
        matched = func_08AD8AF0(game, pattern + 1u, text + 1u) != 0u ? 1u : 0u;
    }
    return matched;
}

// func_08AD8C18(list, nodes, n, stride): appends n nodes (stride bytes apart) to the circular list, each
// numbered (+0x8) with +0xC cleared.
GT_FUNCTION(0x08AD8C18u, func_08AD8C18, Void, (Game &game, u32 list, u32 node, u32 a2, u32 stride)) {
    const auto n = static_cast<s32>(a2);
    for (s32 i = 0; i < n; ++i, node += stride) {
        put(game, node + 4u, node);
        const u32 tail = word(game, list + 4u);
        put(game, node + 8u, static_cast<u32>(i));
        put(game, node + 4u, tail);
        put(game, list + 4u, node);
        const u32 previous = word(game, node + 4u);
        put(game, node, list);
        put(game, node + 12u, 0u);
        put(game, previous, node);
    }
}

// func_08AD8CB0(block, index, value): a sound parameter block — signed 16-bit values from +4 by
// index (2..12), +0 and +2 bit masks of changed / set values. Stores `value` and marks it in both
// masks (between enter and leave) unless it is already set to that value.
GT_FUNCTION(0x08AD8CB0u, func_08AD8CB0, Word, (Game &game, u32 block, u32 index, u32 value)) {
      // v0: 0 out of range and when the value isn't set yet, the value's address when it is unchanged,
                      // else the leave call's result
    if (index - 2u >= 11u) return 0u;
    const auto set_mask = s16_at(game, block + 0x2u);
    if (((set_mask >> (index & 31)) & 1) != 0) {
        const auto current = s16_at(game, block + index * 2u);
        if (static_cast<u32>(current) == value) return block + index * 2u;
    }
    Frame frame(game, 0x20u);
    (void)func_08AEB808(game);
    put16(game, block + index * 2u, static_cast<u16>(value));
    const u32 bit = 1u << (index & 31);
    const u32 set = u16_at(game, block + 0x2u) | bit;
    const u32 changed = u16_at(game, block) | bit;
    put16(game, block, static_cast<u16>(changed));
    put16(game, block + 0x2u, static_cast<u16>(set));
    return func_08AEB82C(game);
}

// 0x08AD8D54: for a1 in 2..12 calls 0x08AEB808(a0, a1), sets bit (a1 & 31) in the signed half at a0, stores it back and calls
// 0x08AEB82C(a0, a1); v0 is that call's result. Out of range: returns with v0 = 0 and no call.
GT_FUNCTION(0x08AD8D54u, func_08AD8D54, Word, (Game &game, u32 target, u32 bit)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const bool in_range = (bit - 2u) < 0xBu;
    result = in_range ? 1u : 0u;
    if (!in_range) return result;
    func_08AEB808(game);
    put16(game, target, static_cast<u32>(s16_at(game, target)) | (1u << (bit & 31u)));
    // a0 and a1 are not reloaded for the second call: it gets what the first one left
    return func_08AEB82C(game);
}

// func_08AD8DB4(dst, src): the halfword fields both of src's masks select (bit i of src[0] and src[1],
// 2..12) are copied, then the masks are ORed into dst's; nothing without src[0].
GT_FUNCTION(0x08AD8DB4u, func_08AD8DB4, Void, (Game &game, u32 dst, u32 src)) {
    const auto first = s16_at(game, src);
    if (first == 0) return;
    const auto second = s16_at(game, src + 2u);
    for (u32 i = 2u; i < 13u; ++i)
        if (((first >> i) & 1) != 0 && ((second >> i) & 1) != 0) put16(game, dst + 2u * i, u16_at(game, src + 2u * i));
    const auto low = s16_at(game, dst) | first;
    const auto high = s16_at(game, dst + 2u) | second;
    put16(game, dst + 2u, static_cast<u16>(high));
    put16(game, dst, static_cast<u16>(low));
}

// func_08AD8E24(dst, src): merges the halfword fields src marks (bit i of src[1] for field i, 2..12),
// then ORs the masks src[1] and src[0] into dst's.
GT_FUNCTION(0x08AD8E24u, func_08AD8E24, Void, (Game &game, u32 dst, u32 src)) {
    const auto mask = static_cast<u32>(s16_at(game, src + 2u));
    if (mask != 0u) {
        for (u32 i = 2u; i < 13u; ++i)
            if (((static_cast<s32>(mask) >> i) & 1) != 0)
                put16(game, dst + 2u * i, u16_at(game, src + 2u * i));
        put16(game, dst + 2u, static_cast<u16>(u16_at(game, dst + 2u) | mask));
    }
    const auto low = static_cast<u32>(s16_at(game, src));
    put16(game, dst, static_cast<u16>(u16_at(game, dst) | low));
}

// func_08AD8E84(dest, source): merges sound parameters — for each field (bits 2..12 of source's mask +0x2)
// a copy, or when dest has it too the product (4.12 fixed point), the wrapped pitch sum (bit 5) or the plain
// sum (bit 11); the masks +0x2 and flags +0x0 are or-ed in.
GT_FUNCTION(0x08AD8E84u, func_08AD8E84, Void, (Game &game, u32 dest, u32 source)) {
    u32 answer = 0u;
    auto half_at = [&](u32 at) { return s16_at(game, at); };
    const s32 mask = half_at(source + 2u);
    if (mask != 0) {
        const s32 have = half_at(dest + 2u);
        for (u32 bit = 2u; bit < 13u; ++bit) {
            if (((mask >> bit) & 1) == 0) continue;
            const u32 to = dest + 4u + (bit - 2u) * 2u, from = source + 4u + (bit - 2u) * 2u;
            if (((have >> bit) & 1) == 0) {
                put16(game, to, static_cast<u16>(u16_at(game, from)));
            } else if (bit == 5u) {
                const u32 sum = u16_at(game, dest + 10u) + u16_at(game, source + 10u) - 4096u;
                put16(game, dest + 10u, static_cast<u16>((sum & 8191u) + 4096u));
            } else if (bit == 11u) {
                put16(game, dest + 22u, static_cast<u16>(u16_at(game, dest + 22u) + u16_at(game, source + 22u)));
            } else {
                const auto product = static_cast<u32>(half_at(to) * half_at(from));
                put16(game, to, static_cast<u16>(static_cast<u32>(static_cast<s32>(product) >> 12)));
            }
        }
        put16(game, dest + 2u, static_cast<u16>(half_at(dest + 2u) | mask));
    }
    answer = static_cast<u32>(half_at(dest) | half_at(source));
    put16(game, dest, static_cast<u16>(answer));
}

// Aligns the start a1 up to a2 and resets the used size.
GT_FUNCTION(0x08AD8F54u, func_08AD8F54, DoubleWord, (Game &game, u32 self, u32 start, u32 alignment)) {
    u64 result = 0u;
    const u32 rounded = start + alignment - 1u;
    const u32 mask = 0u - alignment;
    result = pair(rounded, mask);
    if (static_cast<s32>(alignment) > 0) start = rounded & mask;
    put(game, self + 8u, alignment);
    put(game, self, start);
    put(game, self + 4u, 0u);
    return result;
}

// Sum of the words at +4 and +8.
GT_FUNCTION(0x08AD8F78u, func_08AD8F78, Word, (Game &game, u32 a0)) {
    const u32 second = word(game, a0 + 0x8u);
    return word(game, a0 + 0x4u) + second;
}

// Allocates room for a string and copies it.
GT_FUNCTION(0x08AD8FF8u, func_08AD8FF8, Word, (Game &game, u32 self, u32 owner, u32 text)) {
    Frame frame(game, 0x10u);
    const u32 length = gt_libc_strlen(game, text);
    func_08AD8F88(game, self, owner, length + 1u);
    if (word(game, self) != 0u && owner != 0u) {
        return func_08B7BB6C(game, word(game, owner), text);
    } else {
        return 0u;
    }
}

// Pads the arena at a0 up to the requested alignment.
GT_FUNCTION(0x08AD9074u, func_08AD9074, Word, (Game &game, u32 a0, u32 alignment)) {
    const Frame frame(game, 0x10u);
    const u32 position = word(game, a0 + 0x4u);
    const u32 padding = ((position + alignment - 1u) & (0u - alignment)) - position;
    return func_08AD8F88(game, a0, 0u, padding);
}

// func_08AD95A0(): func_08AD9958(0), func_08AEB908 / func_08ADE1C8 / func_08AEB930 around the state's word +0x24, func_08AD9958(1).
GT_FUNCTION(0x08AD95A0u, func_08AD95A0, Word, (Game &game)) {
    constexpr u32 kState = 0x08D405D0u;
    Frame frame(game, 0x10u);
    (void)func_08AD9958(game, 0u);
    (void)func_08AEB908(game, word(game, kState + 36u));
    (void)func_08ADE1C8(game);
    (void)func_08AEB930(game, word(game, kState + 36u));
    return func_08AD9958(game, 1u);
}

// func_08AD96A0(): func_08AD95EC(0). v0 = its v0.
GT_FUNCTION(0x08AD96A0u, func_08AD96A0, Void, (Game &game, float f0)) {
    const Frame original_frame(game, 0x10u);
    func_08AD95EC(game, f0);
}

// 0x08AD96BC: 0x08AD95EC(1) — the delay slot sets a0; the other argument registers are the caller's.
GT_FUNCTION(0x08AD96BCu, func_08AD96BC, Void, (Game &game, float f0)) {
    Frame frame(game, 0x10u);
    func_08AD95EC(game, f0);
}

// 0x08AD96D8 (f12 = a value): func_08AD95A0(f12) runs, then func_08AD95EC(0, f12) with the same value (kept in f20, which
// comes back); v0 = the second call's result.
GT_FUNCTION(0x08AD96D8u, func_08AD96D8, Void, (Game &game, float value)) {
    float kept_f20 = 0.0f;
    Frame frame(game, 0x20u);
    kept_f20 = value;
    func_08AD95A0(game);
    func_08AD95EC(game, kept_f20);
}

// 0x08AD9708 (f12 = value): func_2D55A0(value) runs, then func_2D55EC(1, value) answers in f0.
GT_FUNCTION(0x08AD9708u, func_08AD9708, Void, (Game &game, u32, u32, u32, u32, u32, u32, u32, u32, float f0)) {
    float kept_f20 = 0.0f;
    Frame frame(game, 0x20u);
    kept_f20 = f0;
    func_08AD95A0(game);
    func_08AD95EC(game, kept_f20);
}

GT_FUNCTION(0x08AD9738u, func_08AD9738, Void, (Game &game, u32 a0)) {
    put(game, 0x08CDFB34u, a0);
}

GT_FUNCTION(0x08AD9748u, func_08AD9748, Void, (Game &game, u32 a0)) {
    put(game, 0x08CDFB38u, a0);
}

// func_08AD9738 with other constants:
GT_FUNCTION(0x08AD9758u, func_08AD9758, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    result = word(game, 0x08CDFB30u);
    put(game, 0x08CDFB30u, a0);
    return result;
}

GT_FUNCTION(0x08AD9768u, func_08AD9768, Void, (Game &game, u32 a0)) {
    put(game, 0x08CDFB3Cu, a0);
}

GT_FUNCTION(0x08AD9778u, func_08AD9778, Word, (Game &game)) {
    return word(game, 0x08CDFB3Cu);
}

// func_08AD9784(value) -> the previous value of the global at 0x08D405D8, which becomes `value`.
GT_FUNCTION(0x08AD9784u, func_08AD9784, Void, (Game &game, u32 a0)) {
    constexpr u32 kSwapGlobal = 0x08D405D8u;
    put(game, kSwapGlobal, a0);
}

GT_FUNCTION(0x08AD9798u, func_08AD9798, Word, (Game &game)) {
    return word(game, 0x08D405D8u);
}

// Sets a two-valued setting and returns the old one, or -1 when out of range.
GT_FUNCTION(0x08AD97A4u, func_08AD97A4, Word, (Game &game, u32 value)) {
    const u32 old = word(game, 0x08D405DCu);
    u32 result = 0xFFFFFFFFu;
    if (value < 2u) {
        put(game, 0x08D405DCu, value);
        result = old;
    }
    return result;
}

GT_FUNCTION(0x08AD97CCu, func_08AD97CC, Word, (Game &game)) {
    return word(game, 0x08D405DCu);
}

GT_FUNCTION(0x08AD9860u, func_08AD9860, Word, (Game &game)) {
    return word(game, 0x08D405E4u);
}

// func_08AD986C(angle) -> a fixed-point sine-like value: the angle clamped to +-6144 split into a fine
// (128 steps, table 0x08CDFF9C) and a coarse part (table 0x08CDFE18), multiplied and scaled by 1/4096.
GT_FUNCTION(0x08AD986Cu, func_08AD986C, Word, (Game &game, u32 a0)) {
    auto angle = static_cast<s32>(a0);
    angle = angle < -6144 ? -6144 : (angle < 6144 ? angle : 6144);
    const s32 magnitude = angle > -angle ? angle : -angle;
    const s32 sign = angle < 0 ? -1 : 1;
    const s32 fine = (magnitude & 127) * sign;
    const s32 coarse = (magnitude >> 7) * sign;
    const auto f = static_cast<s32>(static_cast<s16>(u16_at(game, 0x08CDFF9Cu + static_cast<u32>(fine << 1) + 256u)));
    const auto c = static_cast<s32>(word(game, 0x08CDFE18u + static_cast<u32>(coarse << 2) + 192u));
    return static_cast<u32>(static_cast<s32>(static_cast<u32>(f * c)) >> 12);
}

// 08AD9D5C: a byte-6 object with a non-negative a1 goes to 08AD9C18; the result is clamped against a cap chosen by the sub-kind.
GT_FUNCTION(0x08AD9D5Cu, func_08AD9D5C, Word, (Game &game, u32 self, u32 mode)) {
    s32 result = -1;
    {
        Frame frame(game, 0x10u);
        const s32 kind = s8_at(game, self + 8u);
        const bool negative = (mode & 0x80000000u) != 0u;
        if (kind == 6 && !negative) {
            const s32 sub = s8_at(game, self + 9u);
            const u32 r = func_08AD9C18(game, static_cast<u32>(kind), static_cast<u32>(sub), word(game, self + 0x10u), word(game, self + 0x14u), 0u, word(game, self + 0x2Cu));
            const s32 cap = sub < 3 ? 0x100 : 0x27D;
            const s32 limit = cap + static_cast<s32>(mode);
            result = static_cast<s32>(r) < limit ? static_cast<s32>(r) - cap : static_cast<s32>(mode);
        }
    }
    return static_cast<u32>(result);
}

// func_08AEC01C with other constants:
GT_FUNCTION(0x08AD9DE8u, func_08AD9DE8, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 slot = 0x08D405D0u + 32u;
    result = word(game, slot);
    put(game, slot, a0);
    return result;
}

GT_FUNCTION(0x08AD9DFCu, func_08AD9DFC, Word, (Game &game)) {
    return word(game, 0x08D405F0u);
}

GT_FUNCTION(0x08AD9E4Cu, func_08AD9E4C, Void, (Game &game, u32 a0)) {
    put(game, 0x08CDFB48u, a0);
}

GT_FUNCTION(0x08AD9E58u, func_08AD9E58, Word, (Game &game)) {
    return word(game, 0x08CDFB48u);
}

GT_FUNCTION(0x08AD9E64u, func_08AD9E64, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    kept_v1 = 0x08D405D0u;
    return word(game, kept_v1 + 4u);
}

// 0x08ADA4B4: 0x08ADA094(caller's a0, 0, caller's a1, 0) — a2 receives a1 first, then a1 is cleared in the delay slot.
GT_FUNCTION(0x08ADA4B4u, func_08ADA4B4, Word, (Game &game, u32 self, u32 second, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    return func_08ADA094(game, self, 0u, second, 0u);
}

// 0x08ADA4D8: looks a0 up as 0x08AD9E74(a0, 0x08C90C3C); when it answers, 0x08AEB808 and 0x08AEB82C bracket an increment of
// the half at +0x10 and v0 is 1; otherwise v0 is 0.
GT_FUNCTION(0x08ADA4D8u, func_08ADA4D8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08AD9E74(game, a0, 0x08C90C3Cu);
    if (object != 0u) {
        func_08AEB808(game);
        put16(game, object + 0x10u, u16_at(game, object + 0x10u) + 1u);
        func_08AEB82C(game);
        return 1u;
    }
    return 0u;
}

GT_FUNCTION(0x08ADA6E8u, func_08ADA6E8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 found = func_08AD9E74(game, a0, 0x08C90C58u);
        u32 value = 0u;
        if (found != 0u) value = word(game, found + 0x28u);
        return value;
    }
}

GT_FUNCTION(0x08ADA718u, func_08ADA718, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 found = func_08AD9E74(game, a0, 0x08C90C60u);
        u32 value = 0u;
        if (found != 0u) value = word(game, found + 0x2Cu);
        return value;
    }
}

// Clamps the count in a1 against the object in a0: 08AD9E74 yields the object (0 returns 0). The count is compared with answers of
// 08ADAB0C; a positive count updates the object's +0x3C / +0x40 pair through 08AEB808 and 08AEB82C. 08ADB03C closes it.
// Returns the clamped count.
GT_FUNCTION(0x08ADA86Cu, func_08ADA86C, Void, (Game &game, u32 self, s32 count)) {
    Frame frame(game, 0x10u);
    const u32 target = func_08AD9E74(game, self, 0x08C90C7Cu);
    if (target == 0u) {
        return;
    }
    auto limit = [&]() { return static_cast<s32>(func_08ADAB0C(game, self)); };
    bool clampToLimit;
    if (count < limit()) {
        clampToLimit = count >= 0;
    } else {
        clampToLimit = limit() >= 0;
    }
    if (!clampToLimit) {
        count = 0;
    } else if (!(count < limit())) {
        count = limit();
    }
    if (count > 0) {
        func_08AEB808(game);
        u32 position = word(game, target + 0x3Cu);
        const u32 size = word(game, target + 0x2Cu);
        position += static_cast<u32>(count);
        while (static_cast<s32>(position) >= static_cast<s32>(size)) position -= size;
        const u32 remaining = word(game, target + 0x40u) - static_cast<u32>(count);
        put(game, target + 0x3Cu, position);
        put(game, target + 0x40u, remaining);
        func_08AEB82C(game);
    }
    func_08ADB03C(game, target);
}

// 0x08ADA9D8: p = 0x08AD9E74(a0, 0x08C90C94). p == 0 gives 0. Else p[+0x28] + ((p[+0x38] + a1) % p[+0x2C]), signed.
// The asm traps (break 0,7) on a zero divisor; a draft cannot trap, so the remainder is taken as 0 there (and for -1).
GT_FUNCTION(0x08ADA9D8u, func_08ADA9D8, Word, (Game &game, u32 self, u32 offset, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 p = func_08AD9E74(game, self, 0x08C90C94u);
    if (p == 0u) {
        return 0u;
    }
    const s32 numerator = static_cast<s32>(word(game, p + 0x38u) + offset);
    const s32 divisor = static_cast<s32>(word(game, p + 0x2Cu));
    const s32 remainder = (divisor == 0 || divisor == -1) ? 0 : numerator % divisor;
    return word(game, p + 0x28u) + static_cast<u32>(remainder);
}

// Looks a record up through a call and returns the smaller of its two gaps (+0x2C minus +0x38, +0x2C minus +0x40),
// compared signed; 0 when the lookup finds nothing.
GT_FUNCTION(0x08ADAAC8u, func_08ADAAC8, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_08AD9E74(game, a0, 0x08C90CB4u);
    }
    result = record;
    if (record == 0u) return result;
    const u32 base = word(game, record + 0x2Cu);
    const u32 first = base - word(game, record + 0x38u);
    const u32 second = base - word(game, record + 0x40u);
    return static_cast<s32>(second) < static_cast<s32>(first) ? second : first;
}

GT_FUNCTION(0x08ADAB0Cu, func_08ADAB0C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 found = func_08AD9E74(game, a0, 0x08C90CC4u);
        u32 value = 0u;
        if (found != 0u) value = word(game, found + 0x40u);
        return value;
    }
}

// Walks `count` (a2) entries in steps: 0x08AD9E74 on the object and 0x08C90CE4 first (a zero result returns 0). Each step takes
// a length from 0x08ADAB3C (the rest of the count when that is shorter), calls 0x08ADA9A0 and 0x08B79A88 on the slice at
// a1 + done with the step, then 0x08ADA86C. Returns the number of entries done.
GT_FUNCTION(0x08ADACC8u, func_08ADACC8, Void, (Game &game, u32 object, u32 base, s32 total, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    u32 done = 0u;
    if (func_08AD9E74(game, object, 0x08C90CE4u) != 0u && total > 0) {
        do {
            const u32 count = func_08ADAB3C(game, object);
            const u32 left = static_cast<u32>(total) - done;
            u32 step = left;
            if (static_cast<s32>(left) >= static_cast<s32>(count)) step = func_08ADAB3C(game, object);
            if (static_cast<s32>(step) <= 0) break;
            const u32 slice = base + done;
            done += step;
            const u32 extra = func_08ADA9A0(game, object);
            gt_libc_memcpy(game, slice, extra, step);
            func_08ADA86C(game, object, step);
        } while (static_cast<s32>(done) < total);
    }
}

// Calls on with a zero inserted as the second argument.
GT_FUNCTION(0x08ADADA4u, func_08ADADA4, Word, (Game &game, u32 self, u32 second, u32 third, u32, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x10u);
    return func_08ADADC8(game, self, 0u, second, third, a4, a5, a6, a7);
}

GT_FUNCTION(0x08ADAEBCu, func_08ADAEBC, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 found = func_08AD9E74(game, a0, 0x08C90CECu); result = found;
        if (found != 0u) {
            result = 1u;
            put8(game, found + 0x14u, 1u);
        }
    }
    return result;
}

GT_FUNCTION(0x08ADB0CCu, func_08ADB0CC, Word, (Game &game)) {
    return word(game, 0x08D40624u);
}

// func_08A69530 with other constants:
GT_FUNCTION(0x08ADB114u, func_08ADB114, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08AD8C5C(game, 0x08D40600u, a0);
}

// func_08ADB278(i, complain) -> record i (424 bytes) of the table at 0x08D40628 when it is live (bit 0 of
// +0xC); otherwise 0, logging through func_08AD83B8 when asked and enabled (bit 1 of 0x08CDFB3C).
GT_FUNCTION(0x08ADB278u, func_08ADB278, Word, (Game &game, u32 a0, u32 complain)) {
    const auto i = static_cast<s32>(a0);
    if (i >= 0 && i <= static_cast<s32>(word(game, 0x08D40628u + 0x8u)) - 1) {
        const u32 record = word(game, 0x08D40628u + 0x4u) + static_cast<u32>(i) * 424u;
        if ((word(game, record + 0xCu) & 1u) != 0u) {
            return record;
        }
    }
    if (complain != 0u && (word(game, 0x08CDFB3Cu) & 2u) != 0u) {
        Frame frame(game, 0x10u);
        (void)func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C90D44u, 166u, 0x08C90D50u);
    }
    return 0u;
}

// 0x08ADB33C: searches the table at a0 for key a1: entries start at +0x10, each an 8-byte header (word 0 = key, word 4 = size) followed by
// its data, and the walk ends at word(a0 + 8). A match stores the size word at *a2 (when a2 is set) and returns the address after the header;
// no match stores 0 at *a2 and returns 0.
GT_FUNCTION(0x08ADB33Cu, func_08ADB33C, Word, (Game &game, u32 table, u32 key, u32 out)) {
    const u32 end = word(game, table + 8u);
    u32 offset = 0x10u;
    u32 entry = table + offset;
    while (static_cast<s32>(offset) < static_cast<s32>(end)) {
        const u32 entry_key = word(game, entry);
        offset += 8u;
        if (entry_key == key) {
            if (out != 0u) put(game, out, word(game, entry + 4u));
            return table + offset;
        }
        offset += word(game, entry + 4u);
        entry = table + offset;
    }
    if (out != 0u) put(game, out, 0u);
    return 0u;
}

// 0x08ADB938: 0x08ADB278(a0, 0x08C90DD0) answers an object: +0x8C becomes 1, +0x94 a1 and +0x90 0, then 0x08C7AAE0 runs;
// v0 is 1 (0 when nothing was found).
GT_FUNCTION(0x08ADB938u, func_08ADB938, Void, (Game &game, u32 a0, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08ADB278(game, a0, 0x08C90DD0u);
    if (object != 0u) {
        put(game, object + 0x8Cu, 1u);
        put(game, object + 0x94u, argument_value);
        put(game, object + 0x90u, 0u);
        call_address(game, 0x08C7AAE0u, {});
    }
}

GT_FUNCTION(0x08ADB988u, func_08ADB988, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    const u32 rec = func_08ADB278(game, a0, 0x08C90DDCu);
    if (rec == 0u) {
        return 0u;
    }
    const u32 s2 = rec + 0x98u;
    put(game, rec + 0x8Cu, 2u);
    put(game, rec + 0x90u, a2);
    func_08AD89EC(game, s2, a1, 0x100u);
    put(game, rec + 0x94u, s2);
    return 1u;
}

// Looks the name up through func_08ADB278; the answer's word at +0x94 is the result. When the out pointer is set, it
// gets 1 if the object's word at +0x8C is 2, else 0.
GT_FUNCTION(0x08ADBB4Cu, func_08ADBB4C, Word, (Game &game, u32 self, u32 out, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADB278(game, self, 0x08C90E00u);
    u32 result = 0u;
    if (found != 0u) {
        if (out != 0u) put(game, out, word(game, found + 0x8Cu) == 2u ? 1u : 0u);
        result = word(game, found + 0x94u);
    }
    return result;
}

// 0x08ADBBA0: v1 = 0x08ADB278(a0, 0x08C90E08); v0 = the word at +0x18 of it, or the table 0x08C90E14 when null.
GT_FUNCTION(0x08ADBBA0u, func_08ADBBA0, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08ADB278(game, a0, 0x08C90E08u);
    return found != 0u ? word(game, found + 0x18u) : 0x08C90E14u;
}

// The signed halfword at +0x19C + 2 * index, for an index below 4; else -1.
GT_FUNCTION(0x08ADBC64u, func_08ADBC64, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const u32 object = func_08ADB278(game, self, 0x08C90E38u);
    u32 result = 0xFFFFFFFFu;
    if (object != 0u) {
        if (index < 0x4u) {
            result = static_cast<u32>(static_cast<s16>(u16_at(game, (index << 1) + object + 0x19Cu)));
        } else if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90D44u, 0x264u, 0x08C90E20u, index);
        }
    }
    return result;
}

// Stores a1 at +0x1A4 of the object found by name.
GT_FUNCTION(0x08ADBCF4u, func_08ADBCF4, Word, (Game &game, u32 a0, u32 value, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const u32 found = func_08ADB278(game, a0, 0x08C90E40u);
    if (found != 0u) put(game, found + 0x1A4u, value);
    return found;
}

// func_08ADBD58(key) -> the entry func_08ADB278(key, the table at 0x08C90E58) finds, plus 0x19C; 0 when
// not found.
GT_FUNCTION(0x08ADBD58u, func_08ADBD58, Word, (Game &game, u32 a0)) {
    constexpr u32 kTable0E58 = 0x08C90E58u;
    Frame frame(game, 0x10u);
    const u32 found = func_08ADB278(game, a0, kTable0E58);
    return found != 0u ? found + 0x19Cu : 0u;
}

// func_08ADBE98(i, slot, int *base) -> slot `slot` of record i (func_08ADB278): the 56-byte entries at +0x24
// (count +0x30, plus 8), or for slots -1000..-936 the shared descriptor at 0x08CDFB4C (its +0x10 = slot +
// 1000); 0 when absent. *base = the record + 0x8C.
GT_FUNCTION(0x08ADBE98u, func_08ADBE98, Word, (Game &game, u32 i, u32 slot, u32 base)) {
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_08ADB278(game, i, 0x08C90E64u);
    }
    u32 result = 0u;
    if (record != 0u) {
        if (base != 0u) put(game, base, record + 140u);
        if (slot + 1000u < 65u) {
            put(game, 0x08CDFB4Cu + 16u, slot + 1000u);
            result = 0x08CDFB4Cu;
        } else if (const u32 table = word(game, record + 0x24u);
                   table != 0u && static_cast<s32>(slot) >= 0 &&
                   !(static_cast<s32>(word(game, record + 0x30u) - 1u) < static_cast<s32>(slot))) {
            result = table + slot * 56u + 8u;
        }
    }
    return result;
}

// func_08ADBF4C(i, slot, int *size) -> the data pointer of slot `slot` (8-byte entries at +0x1C, count +0x20)
// of record func_08ADB278(i, ...), with its size; 0 when absent or empty.
GT_FUNCTION(0x08ADBF4Cu, func_08ADBF4C, Word, (Game &game, u32 a0, u32 a1, u32 size)) {
    const auto slot = static_cast<s32>(a1);
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_08ADB278(game, a0, 0x08C90E70u);
    }
    if (record == 0u) return 0u;
    const u32 table = word(game, record + 0x1Cu);
    if (table == 0u || slot < 0 || static_cast<s32>(word(game, record + 0x20u)) - 1 < slot) return 0u;
    const u32 entry = table + (static_cast<u32>(slot) << 3);
    const u32 bytes = word(game, entry + 0x8u);
    put(game, size, bytes);
    if (static_cast<s32>(bytes) <= 0) return 0u;
    const u32 offset = word(game, entry + 0xCu);
    if (static_cast<s32>(offset) <= 0) return 0u;
    return word(game, record + 0x14u) + offset;
}

} // namespace gt::game
