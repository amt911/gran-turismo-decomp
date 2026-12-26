// Structured rewrites of functions from 08B27780 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clamps the three settings of the objects at self+0x40, +0x48 and +0x50 and stores them at +0x44 (at least 0x101), +0x4C (at least 1)
// and +0x54 (highest used entry of the byte table + 1, at least 4). Returns 1 when that last value had to be raised to 4.
GT_FUNCTION(0x08B27780u, func_08B27780, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);

    s32 first = signed_of(func_08B26EB8(game, word(game, self + 0x40u), 0x11Eu, 0xFu) + 1u);
    if (first < 0x101) first = 0x101;
    const u32 first_object = word(game, self + 0x40u);
    put16(game, self + 0x44u, static_cast<u32>(first));
    func_08B276BC(game, self, first_object, static_cast<u32>(first));

    s32 second = signed_of(func_08B26EB8(game, word(game, self + 0x48u), 0x1Eu, 0xFu) + 1u);
    if (second <= 0) second = 1;
    const u32 second_object = word(game, self + 0x48u);
    put16(game, self + 0x4Cu, static_cast<u32>(second));
    func_08B276BC(game, self, second_object, static_cast<u32>(second));

    func_08B276B4(game, self);
    func_08B26EB8(game, word(game, self + 0x50u), 0x13u, 7u);

    const u32 records = word(game, self + 0x50u);
    s32 index = 0x12;
    while (index >= 0 && word(game, (u8_at(game, 0x08CE0C64u + static_cast<u32>(index)) * 16u) + records) == 0u) --index;
    const s32 count = index + 1;
    const bool raised = count < 4;
    put16(game, self + 0x54u, raised ? 4u : static_cast<u32>(count));
}

// Validates the settings, the table entries and the byte stream [self+0x34, self+0x38) of self with 0x08B278A0(self, value, limit).
// Returns 0 at the first failed check, else what 0x08B27AE8(self) returns.
GT_FUNCTION(0x08B27C28u, func_08B27C28, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    func_08B27874(game, self, word(game, self + 0x64u) + 6u);

    if ((result = func_08B278A0(game, self, u8_at(game, self + 0x58u), 1u)) == 0u) return result;
    if ((result = func_08B278A0(game, self, 2u, 2u)) == 0u) return result;
    if ((result = func_08B278A0(game, self, u16_at(game, self + 0x44u) - 0x101u, 5u)) == 0u) return result;
    if ((result = func_08B278A0(game, self, u16_at(game, self + 0x4Cu) - 1u, 5u)) == 0u) return result;
    if ((result = func_08B278A0(game, self, u16_at(game, self + 0x54u) - 4u, 4u)) == 0u) return result;

    if (u16_at(game, self + 0x54u) != 0u) {
        s32 index = 0;
        do {
            const u32 record = u8_at(game, 0x08CE0C64u + static_cast<u32>(index)) * 16u + word(game, self + 0x50u);
            const u32 value = u16_at(game, record + 0xEu);
            const u32 passed = func_08B278A0(game, self, value, 3u);
            ++index;
            if (passed == 0u) return passed;
        } while (index < signed_of(u16_at(game, self + 0x54u)));
    }
      // the failed loop test

    u32 cursor = word(game, self + 0x34u);
    const u32 end = word(game, self + 0x38u);
    if (cursor != end) {
        do {
            const u32 opcode = u8_at(game, cursor);
            const u32 record = word(game, self + 0x50u) + opcode * 16u;
            const u32 limit = static_cast<u32>(s8_at(game, record + 0xEu));
            u32 next = cursor + 1u;
            if ((result = func_08B278A0(game, self, u16_at(game, record + 0xCu), limit)) == 0u) return result;

            u32 operand_limit = 0u;
            if (opcode == 0x11u) operand_limit = 3u;
            else if (opcode == 0x12u) operand_limit = 7u;
            else if (opcode == 0x10u) operand_limit = 2u;
            if (operand_limit != 0u) {
                next = cursor + 2u;
                if ((result = func_08B278A0(game, self, u8_at(game, cursor + 1u), operand_limit)) == 0u) return result;
            }
            cursor = next;
        } while (end != cursor);
    }
    return func_08B27AE8(game, self);
}

// Constructor: runs the base constructor 0x08B27250, sets the vtable 0x08CD9678 and clears the word at +0xA4.
GT_FUNCTION(0x08B27F74u, func_08B27F74, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B27250(game, self);
    put(game, self, 0x08CD9678u);
    put(game, self + 0xA4u, 0u);
    return 0x08CD9678u;
}

// Size bound for a block of at most 0x8000 bytes (second argument): built from that length and what 0x08B28068(a0, a1) returns.
GT_FUNCTION(0x08B285C8u, func_08B285C8, Word, (Game &game, u32 object, u32 length)) {
    Frame frame(game, 0x10u);
    const u32 limited = length > 0x8000u ? 0x8000u : length;
    const u32 value = func_08B28068(game, object, length);
    return (((value * 4u + 2u) / 3u + 1u + limited * 2u) * 2u) + limited;
}

// Keeps the four arguments after self (+0x68, +0x6C, +0x88, +0x8C) and passes them all on to 0x08B28768.
GT_FUNCTION(0x08B28AA4u, func_08B28AA4, Word, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth)) {
    Frame frame(game, 0x10u);
    put(game, self + 0x8Cu, fourth);
    put(game, self + 0x68u, first);
    put(game, self + 0x6Cu, second);
    put(game, self + 0x88u, third);
    return func_08B28768(game, self);
}

// Runs 0x08B34880 and 0x08B28C04 on the object, then tail-calls 0x08B34B1C on it.
GT_FUNCTION(0x08B28CD4u, func_08B28CD4, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08B34880(game, object);
        func_08B28C04(game, object);
    }
    func_08B34B1C(game, object);
}

// XORs the `length` bytes at `start` (a1, a2) in place with the 0x40-byte keystream of the cipher, from position key_offset (t0),
// key half t1. Returns the stack address of the next keystream byte, or 0 for an empty range.
GT_FUNCTION(0x08B296C8u, func_08B296C8, Word, (Game &game, u32 self, u32 start, u32 length, u32, u32 key_offset, u32 key_high)) {
    Frame frame(game, 0x60u);
    const u32 end = start + length;
    func_08B2933C(game, self, key_high << 26, (key_high << 26) | (key_offset >> 6), key_high >> 6);
    func_08B2936C(game, self, frame.at(0u));
    u32 index = key_offset & 0x3Fu;
    if (!(start < end)) {
        return 0u;
    }
    u32 cursor = start;
    do {
        const u32 key = u8_at(game, frame.at(0u) + index);
        const u32 data = u8_at(game, cursor);
        ++index;
        put8(game, cursor, data ^ key);
        ++cursor;
        if (index >= 0x40u) {
            func_08B29348(game, self);
            func_08B2936C(game, self, frame.at(0u));
            index = 0u;
        }
    } while (end != cursor);
    return frame.at(0u) + index;
}

// XORs `length` bytes of `in` into `out` with the cipher keystream, from position t0, key half t1. Returns the stack address of the
// next keystream byte, or 0 with no bytes.
GT_FUNCTION(0x08B29CBCu, func_08B29CBC, Word, (Game &game, u32 state, u32 out, u32 in, u32 length, u32 key_offset, u32 key_high)) {
    Frame frame(game, 0x60u);
    const u32 end = in + length;
    u32 index = key_offset & 0x3Fu;
    func_08B2933C(game, state, out, (key_high << 26) | (key_offset >> 6), key_high >> 6);
    func_08B2936C(game, state, frame.at(0u));
    if (!(in < end)) {
        return 0u;
    }
    u32 source = in;
    u32 destination = out;
    do {
        const u32 key = u8_at(game, frame.at(0u) + index);
        const u32 data = u8_at(game, source);
        ++index;
        put8(game, destination, data ^ key);
        ++source;
        ++destination;
        if (index >= 0x40u) {
            index = 0u;
            func_08B29348(game, state);
            func_08B2936C(game, state, frame.at(0u));
        }
    } while (source != end);
    return frame.at(0u) + index;
}

// Swaps `count` (a3) bytes between the buffer at a2 and the one at a0 + t0. Returns the last byte taken from the second one.
GT_FUNCTION(0x08B2A330u, func_08B2A330, Void, (Game &game, u32 a0, u32, u32 buffer, u32 count, u32 a4)) {
    u32 other = a0 + a4;
    if (count == 0u) return;
    const u32 end = buffer + count;
    u32 taken = 0u;
    do {
        const u32 kept = u8_at(game, buffer);
        taken = u8_at(game, other);
        put8(game, buffer, taken);
        put8(game, other, kept);
        ++buffer;
        ++other;
    } while (buffer != end);
}

// Scales the unsigned difference a1 - a3 by f12, truncates it, and runs the byte swap 0x08B2A330 with that offset in t0.
GT_FUNCTION(0x08B2A370u, func_08B2A370, Void, (Game &game, u32 base, u32 high, u32 buffer, u32 low, float f0)) {
    const u32 difference = high - low;
    const float scaled = psp_mul(static_cast<float>(difference), f0);
      // what an empty swap returns
    func_08B2A330(game, base, high, buffer, low, static_cast<u32>(gt::trunc_word(scaled)));
}

// With t0 = 0 tail-jumps to 0x08C4FD3C with the callback 0x08B2A3D0; otherwise keeps (a3, t0) on the stack and gives their address to
// 0x08C4FD6C with the same callback.
GT_FUNCTION(0x08B2A3ECu, func_08B2A3EC, Void, (Game &game, u32 first, u32 second, u32 third, u32 context, u32 extra)) {
    u32 pair = 0u;
    {
        Frame frame(game, 0x20u);
        pair = frame.at(0u);
        if (extra != 0u) {
            put(game, frame.at(0u), context);
            put(game, frame.at(4u), extra);
            func_08C4FD6C(game, first, second, third, 0x08B2A3D0u, pair);
            return;
        }
    }
    func_08C4FD3C(game, first, second, third, 0x08B2A3D0u);
}

// Appends: when limit (a1) has room for length (a3) + 8, copies `source` (a2) to self+8 and runs 0x08B2A438(self, length, extra, 0)
// with two constants. Returns 1, or 0 when there is no room.
GT_FUNCTION(0x08B2A594u, func_08B2A594, Word, (Game &game, u32 self, u32 limit, u32 source, u32 length, u32 extra)) {
    Frame frame(game, 0x10u);
    if (limit < length + 8u) {
        return 0u;
    }
    gt_libc_memcpy(game, self + 8u, source, length);
    func_08B2A438(game, self, length, extra, 0u, float_of(0x3EA770CAu), float_of(0x3F5BC524u));
    return 1u;
}

} // namespace gt::game
