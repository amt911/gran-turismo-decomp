// Structured rewrites of functions from 08B2068C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2068C {

using namespace gt::game::structured;

// Moves the position at this[0] by delta inside [this[4], this[8]); with this[0xC] set it wraps around (this[0xD] flags
// outside), otherwise it clamps. Returns 1 when the position changed, 0 when the range is empty or the position stayed.
void func_08B2068C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 low = s32_at(rt, self + 4u);
    const s32 high = s32_at(rt, self + 8u);
    if (low == high) {
        give(ctx, 0u);
        return;
    }
    const s32 old = s32_at(rt, self);
    s32 position = static_cast<s32>(static_cast<u32>(old) + argument(ctx, 1));
    put(rt, self, static_cast<u32>(position));
    if (u8_at(rt, self + 0xCu) != 0u) {
        put8(rt, self + 0xDu, (position < low || position >= high) ? 1u : 0u);
        const u32 length = static_cast<u32>(high) - static_cast<u32>(low);
        while (position < low) {
            position = static_cast<s32>(static_cast<u32>(position) + length);
            put(rt, self, static_cast<u32>(position));
        }
        if (position >= high) {
            do {
                position = static_cast<s32>(static_cast<u32>(position) - length);
            } while (position >= high);
            put(rt, self, static_cast<u32>(position));
        }
    } else {
        if (position < low) {
            position = low;
            put(rt, self, static_cast<u32>(position));
        }
        if (position >= high) {
            position = high - 1;
            put(rt, self, static_cast<u32>(position));
        }
    }
    give(ctx, old != position ? 1u : 0u);
}

// Reads two consecutive values of the table at a0: returns v0 = 0x08B214D8(a0, 2*a1), v1 = 0x08B214D8(a0, 2*a1 + 1).
void func_08B2152C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index2 = argument(ctx, 1) * 2u;
    GuestFrame frame(ctx, 0x10u);
    const u32 low = call(rt, ctx, 0x08B214D8u, {self, index2});
    const u32 high = call(rt, ctx, 0x08B214D8u, {self, index2 + 1u});
    give_pair(ctx, low, high);
}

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

// Raises the byte at object+4 to offset + count (signed) when lower, then for i in [0, count) calls 0x08B21410(source, base+i)
// and 0x08B21758(object, offset+i, result). v1 = offset + count, v0 = the comparison when count <= 0.
void func_08B217AC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = static_cast<s32>(argument(ctx, 2));
    const u32 base = argument(ctx, 3);
    const u32 offset = argument(ctx, 4);
    const u32 end = argument(ctx, 2) + offset;
    const u32 lower = static_cast<s32>(u8_at(rt, object + 4u)) < static_cast<s32>(end) ? 1u : 0u;
    if (lower != 0u) put8(rt, object + 4u, end);
    give(ctx, lower);
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            const u32 value = call(rt, ctx, 0x08B21410u, {source, base + i});
            call(rt, ctx, 0x08B21758u, {object, offset + i, value});
        }
    }
}

// Initializes the object at a0: vtable 0x08CD9538, member +4, +0x2C/+0x30 cleared, 0x08C4FB18(this+0x34, this) and
// 0x08C4FB30(this+0x40), the shared block 0x08D68B7C at +0x5C/+0x60 and zeros at +0x64..+0x6C; v0 = 0x08D68B7C.
void func_08B21BF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD9538u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x4u});
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x30u, 0u);
    call(rt, ctx, 0x08C4FB18u, {self + 0x34u, self});
    call(rt, ctx, 0x08C4FB30u, {self + 0x40u});
    put(rt, self + 0x60u, 0x08D68B7Cu);
    put(rt, self + 0x6Cu, 0u);
    put(rt, self + 0x5Cu, 0x08D68B7Cu);
    put(rt, self + 0x64u, 0u);
    put(rt, self + 0x68u, 0u);
    give(ctx, 0x08D68B7Cu);
}

// Installs both vtables, releases the part at +0x2C, then tail-calls 0x08B28DC4 on +0x4.
void func_08B22AF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD9588u);
        put(rt, self + 0x2Cu, 0x08CD95A0u);
        call(rt, ctx, 0x08B1FD74u, {self + 0x2Cu});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 4u});
}

// Sets the vtables 0x08CD9588 at +0 and 0x08CD95A0 at +0x2C, calls 0x08B1FD74 on +0x2C and 0x08B28DC4 on +4, then
// tail-jumps to 0x08B64654 with this as a0.
void func_08B22B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD9588u);
        put(rt, self + 0x2Cu, 0x08CD95A0u);
        call(rt, ctx, 0x08B1FD74u, {self + 0x2Cu});
        call(rt, ctx, 0x08B28DC4u, {self + 4u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Stores the five arguments into the object at self, then records at out+2 the start index of each non-single group of
// 8-byte records in `records` (a record is in use while any of its four halfwords is nonzero); each entry is 4 bytes.
void func_08B22B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    u32 out = argument(ctx, 3);
    const u32 records = argument(ctx, 4);
    put(rt, self + 0x10u, argument(ctx, 5));
    put(rt, self, first);
    put(rt, self + 0x4u, second);
    put(rt, self + 0x8u, out);
    put(rt, self + 0xCu, records);
    u32 start = 0u;
    for (;;) {
        u32 record = records + start * 8u;
        u32 next = start;
        u32 used;
        do {
            used = u16_at(rt, record) | u16_at(rt, record + 0x2u) | u16_at(rt, record + 0x4u) | u16_at(rt, record + 0x6u);
            ++next;
            record += 0x8u;
        } while (used != 0u);
        if (start + 1u == next) break;
        put16(rt, out + 0x2u, start);
        out += 0x4u;
        start = next;
    }
}

// Virtual call on the member object at a0+4 (slot 0xC) if it is not null; v0 = the object, else v0 = 0.
void func_08B22D68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x4u);
    give(ctx, object);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    const u32 method = word(rt, vtable + 0xCu);
    tail_call(ctx, method, {object});
}

// Same as 0x08B22B80: stores the five arguments, then records at out+2 the start of each non-single group of 8-byte records.
void func_08B22E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    u32 out = argument(ctx, 3);
    const u32 records = argument(ctx, 4);
    put(rt, self + 0x10u, argument(ctx, 5));
    put(rt, self, first);
    put(rt, self + 0x4u, second);
    put(rt, self + 0x8u, out);
    put(rt, self + 0xCu, records);
    u32 start = 0u;
    for (;;) {
        u32 record = records + start * 8u;
        u32 next = start;
        u32 used;
        do {
            used = u16_at(rt, record) | u16_at(rt, record + 0x2u) | u16_at(rt, record + 0x4u) | u16_at(rt, record + 0x6u);
            ++next;
            record += 0x8u;
        } while (used != 0u);
        if (start + 1u == next) break;
        put16(rt, out + 0x2u, start);
        out += 0x4u;
        start = next;
    }
}

// Stores vtable 0x08CD95E0, calls 0x08B1FA64(0x08D68C8C, this+0x2C) and tail-calls 0x08B28DC4 on this+4.
void func_08B23D28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD95E0u);
        call(rt, ctx, 0x08B1FA64u, {0x08D68C8Cu, self + 0x2Cu});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 4u});
}

// Reads the halfword at a1 rounded down to even, shifted right arithmetically by 8 when a1 is odd; stores it at +4,
// the negated shift at +0x20, the next halfword address at +8 and a1 + a2 at +0xC (rounded up to even when a2 >= 0 and odd).
void func_08B26B28(Runtime &rt, AllegrexContext &ctx) {
    const u32 start = argument(ctx, 1);
    const u32 odd = start & 1u;
    const u32 base = start - odd;
    const u32 shift = odd * 8u;
    const u32 end = start + argument(ctx, 2);
    const u32 next = (end + 1u) & ~1u;
    const s32 value = static_cast<s32>(u16_at(rt, base)) >> shift;
    const u32 self = argument(ctx, 0);
    give_pair(ctx, 0u - shift, static_cast<u32>(value));
    put(rt, self + 4u, static_cast<u32>(value));
    put16(rt, self + 0x20u, 0u - shift);
    put(rt, self + 8u, base + 2u);
    put(rt, self + 0xCu, end);
    if (static_cast<s32>(argument(ctx, 2)) >= 0 && end != next) put(rt, self + 0xCu, next);
}

} // namespace st_08B2068C
} // namespace gt::game

GT_DECOMP(0x08B2068Cu, gt::game::st_08B2068C::func_08B2068C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2152Cu, gt::game::st_08B2068C::func_08B2152C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B215B8u, gt::game::st_08B2068C::func_08B215B8, gt::ReturnKind::Void);
GT_DECOMP(0x08B217ACu, gt::game::st_08B2068C::func_08B217AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B21BF8u, gt::game::st_08B2068C::func_08B21BF8, gt::ReturnKind::Word);
GT_DECOMP(0x08B22AF0u, gt::game::st_08B2068C::func_08B22AF0, gt::ReturnKind::Word);
GT_DECOMP(0x08B22B34u, gt::game::st_08B2068C::func_08B22B34, gt::ReturnKind::Word);
GT_DECOMP(0x08B22B80u, gt::game::st_08B2068C::func_08B22B80, gt::ReturnKind::Void);
GT_DECOMP(0x08B22D68u, gt::game::st_08B2068C::func_08B22D68, gt::ReturnKind::Word);
GT_DECOMP(0x08B22E20u, gt::game::st_08B2068C::func_08B22E20, gt::ReturnKind::Void);
GT_DECOMP(0x08B23D28u, gt::game::st_08B2068C::func_08B23D28, gt::ReturnKind::Word);
GT_DECOMP(0x08B26B28u, gt::game::st_08B2068C::func_08B26B28, gt::ReturnKind::Word);
