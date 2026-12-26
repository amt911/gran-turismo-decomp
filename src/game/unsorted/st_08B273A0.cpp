// Structured rewrites of functions from 08B273A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Appends a halfword to the growable array at self: if the write cursor (+0x2C) is below the end
// (+0x24), stores value at it, advances the cursor by 2 and returns 1; otherwise returns 0.
GT_FUNCTION(0x08B273A0u, func_08B273A0, Word, (Game &game, u32 self, u32 value)) {
    const u32 cursor = word(game, self + 0x2Cu);
    if (cursor < word(game, self + 0x24u)) {
        put16(game, cursor, value);
        put(game, self + 0x2Cu, cursor + 2u);
        return 1u;
    } else {
        return 0u;
    }
}

// For each of count 16-byte records at records (key halfword at +0xE), compares the key with the
// halfword at self+0x3C: a match increments the halfword at self+0x3E; otherwise 0x08B27684 runs,
// the key is stored at self+0x3C and, if zero, self+0x3E becomes 1; a non-zero key runs
// 0x08B27474 and 0x08B27444 with (self, key).
GT_FUNCTION(0x08B276BCu, func_08B276BC, Void, (Game &game, u32 self, u32 record, s32 count)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    for (s32 index = 0; index != count; ++index) {
        const u32 key = u16_at(game, record + 0xEu);
        if (u16_at(game, self + 0x3Cu) == key) {
            const u32 bumped = u16_at(game, self + 0x3Eu) + 1u;
            put16(game, self + 0x3Eu, bumped);
        } else {
            func_08B27684(game, self);
            put16(game, self + 0x3Cu, key);
            if (key == 0u) {
                put16(game, self + 0x3Eu, 1u);
            } else {
                func_08B27474(game, self, key);
                func_08B27444(game, self, key);
            }
        }
        record += 0x10u;
    }
}

// Adler-32 update: seed packs A in the low half and B in the high half; adds each of count bytes at
// bytes to A then A to B, reducing each sum above 0xFFF0 by 65521. Returns (B << 16) | A.
GT_FUNCTION(0x08B27E80u, func_08B27E80, Word, (Game &game, u32 seed, u32 pointer, u32 count)) {
    u32 a = seed & 0xFFFFu;
    u32 b = seed >> 16;
    u32 index = 0u;
    while (index != count) {
        const u32 byte = u8_at(game, pointer);
        ++index;
        ++pointer;
        a += byte;
        if (0xFFF0u < a) a += 0xFFFF000Fu;
        b += a;
        if (0xFFF0u < b) b += 0xFFFF000Fu;
    }
    return (b << 16) | a;
}

// Calls 0x08B34888(self), clears the bytes at self+0x28 and self+0x29, then tail-calls
// 0x08B34B24(self).
GT_FUNCTION(0x08B28D94u, func_08B28D94, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, self);
        put8(game, self + 0x28u, 0u);
        put8(game, self + 0x29u, 0u);
    }
    func_08B34B24(game, self);
}

// Walks the list at 0x08D773F4 (next at +0, item at +4) and calls each item's vtable slot 0x10
// with (item, self); returns the first item whose call is non-zero, or 0.
GT_FUNCTION(0x08B2B118u, func_08B2B118, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, 0x08D773F4u);
    if (node != 0u) {
        for (;;) {
            const u32 item = word(game, node + 4u);
            if (call_virtual(game, item, 0x10u, {item, self}).v0 != 0u) {
                return item;
            }
            node = word(game, node);
            if (node == 0u) break;
        }
    }
    return 0u;
}

// Walks the list at 0x08D773F4 (next at +0, item at +4) and calls each item's vtable slot 0x14
// with (item, self, argument); returns the first non-zero result, or 0.
GT_FUNCTION(0x08B2B37Cu, func_08B2B37C, Word, (Game &game, u32 self, u32 extra)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    u32 node = word(game, 0x08D773F4u);
    if (node != 0u) {
        for (;;) {
            const u32 item = word(game, node + 4u);
            if ((result = call_virtual(game, item, 0x14u, {item, self, extra}).v0) != 0u) return result;
            node = word(game, node);
            if (node == 0u) break;
        }
    }
    return 0u;
}

// Dispatches on phase: phase 1 with priority 0xFFFF tail-calls 0x08B28D34, phase 0 with priority
// 0xFFFF tail-calls 0x08B28BE0, both with 0x08D68CC8; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B2B434u, func_08B2B434, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B28D34(game, 0x08D68CC8u);
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) func_08B28BE0(game);
}

// Binary search over 12-byte entries at 0x08D68DC0 (count word at 0x08D68D88) for key: returns
// mid when key >= entry[+4] and key < entry[+8], otherwise ~lo (-1 when empty).
GT_FUNCTION(0x08B2E13Cu, func_08B2E13C, Word, (Game &game, u32 key)) {
    const u32 table = 0x08D68DC0u;
    u32 hi = word(game, 0x08D68D88u);
    u32 lo = 0u;
    if (static_cast<s32>(hi) <= 0) {
        return 0xFFFFFFFFu;
    }
    for (;;) {
        const u32 mid = static_cast<u32>(static_cast<s32>(hi + lo) >> 1);
        const u32 entry = table + mid * 12u;
        if (key < word(game, entry + 4u)) {
            hi = mid;
        } else {
            if (key < word(game, entry + 8u)) {
                return mid;
            }
            lo = mid + 1u;
        }
        if (!(static_cast<s32>(lo) < static_cast<s32>(hi))) break;
    }
    return ~lo;
}

} // namespace gt::game
