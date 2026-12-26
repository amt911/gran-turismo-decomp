// Structured rewrites of functions from 08B2068C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2068C {

using namespace gt::game::structured;

// Builds a packet in `packet`: header (total size, id) then three length-prefixed fields from a (u16 count of halves),
// b (bit count at +4, padded even) and c (u16 byte count, padded even); missing fields get their empty forms.
void func_08B215B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 packet = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    const u32 a = argument(ctx, 2), b = argument(ctx, 3), c = argument(ctx, 4);
    const u32 body = packet + 4u;
    GuestFrame frame(ctx, 0x30u);
    u32 at;
    if (a == 0u) {
        put16(rt, packet + 4u, 4u);
        put16(rt, body + 2u, 0u);
        at = packet + 8u;
    } else {
        const u32 length = (u16_at(rt, a + 2u) * 2u) + 4u;
        call(rt, ctx, guest::memcpy, {body, a, length});
        at = body + length;
        put16(rt, packet + 4u, length);
    }
    u32 next;
    if (b == 0u) {
        put16(rt, at, 6u);
        put16(rt, at + 2u, 0u);
        put8(rt, at + 4u, 0u);
        next = at + 6u;
    } else {
        const u32 bytes = static_cast<u32>(static_cast<s32>(u8_at(rt, b + 4u) + 7u) >> 3);
        const u32 size = (bytes + 6u) & ~1u;
        call(rt, ctx, guest::memset, {at, 0u, size});
        call(rt, ctx, guest::memcpy, {at, b, bytes + 5u});
        next = at + size;
        put16(rt, at, size);
    }
    u32 end;
    if (c == 0u || u16_at(rt, c) == 0u) {
        put16(rt, next, 2u);
        end = next + 2u;
    } else {
        const u32 size = (u16_at(rt, c) + 1u) & ~1u;
        call(rt, ctx, guest::memset, {next, 0u, size});
        call(rt, ctx, guest::memcpy, {next, c, u16_at(rt, c)});
        end = next + size;
        put16(rt, next, size);
    }
    put16(rt, packet + 2u, id);
    put16(rt, packet, end - body + 4u);
}

} // namespace st_08B2068C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2068C;

// Moves the position at this[0] by delta inside [this[4], this[8]); with this[0xC] set it wraps around (this[0xD] flags
// outside), otherwise it clamps. Returns 1 when the position changed, 0 when the range is empty or the position stayed.
GT_FUNCTION(0x08B2068Cu, func_08B2068C, Word, (Game &game, u32 self, u32 a1)) {
    const s32 low = s32_at(game, self + 4u);
    const s32 high = s32_at(game, self + 8u);
    if (low == high) {
        return 0u;
    }
    const s32 old = s32_at(game, self);
    s32 position = static_cast<s32>(static_cast<u32>(old) + a1);
    put(game, self, static_cast<u32>(position));
    if (u8_at(game, self + 0xCu) != 0u) {
        put8(game, self + 0xDu, (position < low || position >= high) ? 1u : 0u);
        const u32 length = static_cast<u32>(high) - static_cast<u32>(low);
        while (position < low) {
            position = static_cast<s32>(static_cast<u32>(position) + length);
            put(game, self, static_cast<u32>(position));
        }
        if (position >= high) {
            do {
                position = static_cast<s32>(static_cast<u32>(position) - length);
            } while (position >= high);
            put(game, self, static_cast<u32>(position));
        }
    } else {
        if (position < low) {
            position = low;
            put(game, self, static_cast<u32>(position));
        }
        if (position >= high) {
            position = high - 1;
            put(game, self, static_cast<u32>(position));
        }
    }
    return old != position ? 1u : 0u;
}

// Reads two consecutive values of the table at a0: returns v0 = 0x08B214D8(a0, 2*a1), v1 = 0x08B214D8(a0, 2*a1 + 1).
GT_FUNCTION(0x08B2152Cu, func_08B2152C, DoubleWord, (Game &game, u32 self, u32 a1)) {
    const u32 index2 = a1 * 2u;
    Frame frame(game, 0x10u);
    const u32 low = func_08B214D8(game, self, index2);
    const u32 high = func_08B214D8(game, self, index2 + 1u);
    return pair(low, high);
}

// Raises the byte at object+4 to offset + count (signed) when lower, then for i in [0, count) calls 0x08B21410(source, base+i)
// and 0x08B21758(object, offset+i, result). v1 = offset + count, v0 = the comparison when count <= 0.
GT_FUNCTION(0x08B217ACu, func_08B217AC, Void, (Game &game, u32 object, u32 source, s32 count, u32 base, u32 offset)) {
    Frame frame(game, 0x20u);
    const u32 end = static_cast<u32>(count) + offset;
    const u32 lower = static_cast<s32>(u8_at(game, object + 4u)) < static_cast<s32>(end) ? 1u : 0u;
    if (lower != 0u) put8(game, object + 4u, end);
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            const u32 value = func_08B21410(game, source, base + i);
            func_08B21758(game, object, offset + i, value);
        }
    }
}

// Initializes the object at a0: vtable 0x08CD9538, member +4, +0x2C/+0x30 cleared, 0x08C4FB18(this+0x34, this) and
// 0x08C4FB30(this+0x40), the shared block 0x08D68B7C at +0x5C/+0x60 and zeros at +0x64..+0x6C; v0 = 0x08D68B7C.
GT_FUNCTION(0x08B21BF8u, func_08B21BF8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD9538u);
    func_08B28DCC(game, self + 0x4u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x30u, 0u);
    func_08C4FB18(game, self + 0x34u, self);
    func_08C4FB30(game, self + 0x40u);
    put(game, self + 0x60u, 0x08D68B7Cu);
    put(game, self + 0x6Cu, 0u);
    put(game, self + 0x5Cu, 0x08D68B7Cu);
    put(game, self + 0x64u, 0u);
    put(game, self + 0x68u, 0u);
    return 0x08D68B7Cu;
}

// Installs both vtables, releases the part at +0x2C, then tail-calls 0x08B28DC4 on +0x4.
GT_FUNCTION(0x08B22AF0u, func_08B22AF0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD9588u);
        put(game, self + 0x2Cu, 0x08CD95A0u);
        func_08B1FD74(game, self + 0x2Cu);
    }
    return func_08B28DC4(game, self + 4u);
}

// Sets the vtables 0x08CD9588 at +0 and 0x08CD95A0 at +0x2C, calls 0x08B1FD74 on +0x2C and 0x08B28DC4 on +4, then
// tail-jumps to 0x08B64654 with this as a0.
GT_FUNCTION(0x08B22B34u, func_08B22B34, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD9588u);
        put(game, self + 0x2Cu, 0x08CD95A0u);
        func_08B1FD74(game, self + 0x2Cu);
        func_08B28DC4(game, self + 4u);
    }
    func_08B64654(game, self);
}

// Stores the five arguments into the object at self, then records at out+2 the start index of each non-single group of
// 8-byte records in `records` (a record is in use while any of its four halfwords is nonzero); each entry is 4 bytes.
GT_FUNCTION(0x08B22B80u, func_08B22B80, Void, (Game &game, u32 self, u32 first, u32 second, u32 out, u32 records, u32 a5)) {
    put(game, self + 0x10u, a5);
    put(game, self, first);
    put(game, self + 0x4u, second);
    put(game, self + 0x8u, out);
    put(game, self + 0xCu, records);
    u32 start = 0u;
    for (;;) {
        u32 record = records + start * 8u;
        u32 next = start;
        u32 used;
        do {
            used = u16_at(game, record) | u16_at(game, record + 0x2u) | u16_at(game, record + 0x4u) | u16_at(game, record + 0x6u);
            ++next;
            record += 0x8u;
        } while (used != 0u);
        if (start + 1u == next) break;
        put16(game, out + 0x2u, start);
        out += 0x4u;
        start = next;
    }
}

// Virtual call on the member object at a0+4 (slot 0xC) if it is not null; v0 = the object, else v0 = 0.
GT_FUNCTION(0x08B22D68u, func_08B22D68, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    if (object == 0u) return object;
    const u32 vtable = word(game, object);
    const u32 method = word(game, vtable + 0xCu);
    low_word_before(game, vtable);
    return call_address(game, method, {object}).v0;
}

// Same as 0x08B22B80: stores the five arguments, then records at out+2 the start of each non-single group of 8-byte records.
GT_FUNCTION(0x08B22E20u, func_08B22E20, Void, (Game &game, u32 self, u32 first, u32 second, u32 out, u32 records, u32 a5)) {
    put(game, self + 0x10u, a5);
    put(game, self, first);
    put(game, self + 0x4u, second);
    put(game, self + 0x8u, out);
    put(game, self + 0xCu, records);
    u32 start = 0u;
    for (;;) {
        u32 record = records + start * 8u;
        u32 next = start;
        u32 used;
        do {
            used = u16_at(game, record) | u16_at(game, record + 0x2u) | u16_at(game, record + 0x4u) | u16_at(game, record + 0x6u);
            ++next;
            record += 0x8u;
        } while (used != 0u);
        if (start + 1u == next) break;
        put16(game, out + 0x2u, start);
        out += 0x4u;
        start = next;
    }
}

// Stores vtable 0x08CD95E0, calls 0x08B1FA64(0x08D68C8C, this+0x2C) and tail-calls 0x08B28DC4 on this+4.
GT_FUNCTION(0x08B23D28u, func_08B23D28, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD95E0u);
        func_08B1FA64(game, 0x08D68C8Cu, self + 0x2Cu);
    }
    return func_08B28DC4(game, self + 4u);
}

// Reads the halfword at a1 rounded down to even, shifted right arithmetically by 8 when a1 is odd; stores it at +4,
// the negated shift at +0x20, the next halfword address at +8 and a1 + a2 at +0xC (rounded up to even when a2 >= 0 and odd).
GT_FUNCTION(0x08B26B28u, func_08B26B28, Void, (Game &game, u32 self, u32 start, u32 a2)) {
    const u32 odd = start & 1u;
    const u32 base = start - odd;
    const u32 shift = odd * 8u;
    const u32 end = start + a2;
    const u32 next = (end + 1u) & ~1u;
    const s32 value = static_cast<s32>(u16_at(game, base)) >> shift;
    put(game, self + 4u, static_cast<u32>(value));
    put16(game, self + 0x20u, 0u - shift);
    put(game, self + 8u, base + 2u);
    put(game, self + 0xCu, end);
    if (static_cast<s32>(a2) >= 0 && end != next) put(game, self + 0xCu, next);
}

} // namespace gt::game

GT_DECOMP(0x08B215B8u, gt::game::st_08B2068C::func_08B215B8, gt::ReturnKind::Void);
