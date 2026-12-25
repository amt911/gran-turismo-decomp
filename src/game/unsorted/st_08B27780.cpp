// Structured rewrites of functions from 08B27780 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B27780 {

using namespace gt::game::structured;

// Clamps the three settings of the objects at self+0x40, +0x48 and +0x50 and stores them at +0x44 (at least 0x101), +0x4C (at least 1)
// and +0x54 (highest used entry of the byte table + 1, at least 4). Returns 1 when that last value had to be raised to 4.
void func_08B27780(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);

    s32 first = signed_of(call(rt, ctx, 0x08B26EB8u, {word(rt, self + 0x40u), 0x11Eu, 0xFu}) + 1u);
    if (first < 0x101) first = 0x101;
    const u32 first_object = word(rt, self + 0x40u);
    put16(rt, self + 0x44u, static_cast<u32>(first));
    call(rt, ctx, 0x08B276BCu, {self, first_object, static_cast<u32>(first)});

    s32 second = signed_of(call(rt, ctx, 0x08B26EB8u, {word(rt, self + 0x48u), 0x1Eu, 0xFu}) + 1u);
    if (second <= 0) second = 1;
    const u32 second_object = word(rt, self + 0x48u);
    put16(rt, self + 0x4Cu, static_cast<u32>(second));
    call(rt, ctx, 0x08B276BCu, {self, second_object, static_cast<u32>(second)});

    call(rt, ctx, 0x08B276B4u, {self});
    call(rt, ctx, 0x08B26EB8u, {word(rt, self + 0x50u), 0x13u, 7u});

    const u32 records = word(rt, self + 0x50u);
    s32 index = 0x12;
    while (index >= 0 && word(rt, (u8_at(rt, 0x08CE0C64u + static_cast<u32>(index)) * 16u) + records) == 0u) --index;
    const s32 count = index + 1;
    const bool raised = count < 4;
    put16(rt, self + 0x54u, raised ? 4u : static_cast<u32>(count));
    give(ctx, raised ? 1u : 0u);
}

// Validates the settings, the table entries and the byte stream [self+0x34, self+0x38) of self with 0x08B278A0(self, value, limit).
// Returns 0 at the first failed check, else what 0x08B27AE8(self) returns.
void func_08B27C28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B27874u, {self, word(rt, self + 0x64u) + 6u});

    if (call(rt, ctx, 0x08B278A0u, {self, u8_at(rt, self + 0x58u), 1u}) == 0u) return;
    if (call(rt, ctx, 0x08B278A0u, {self, 2u, 2u}) == 0u) return;
    if (call(rt, ctx, 0x08B278A0u, {self, u16_at(rt, self + 0x44u) - 0x101u, 5u}) == 0u) return;
    if (call(rt, ctx, 0x08B278A0u, {self, u16_at(rt, self + 0x4Cu) - 1u, 5u}) == 0u) return;
    if (call(rt, ctx, 0x08B278A0u, {self, u16_at(rt, self + 0x54u) - 4u, 4u}) == 0u) return;

    if (u16_at(rt, self + 0x54u) != 0u) {
        s32 index = 0;
        do {
            const u32 record = u8_at(rt, 0x08CE0C64u + static_cast<u32>(index)) * 16u + word(rt, self + 0x50u);
            const u32 value = u16_at(rt, record + 0xEu);
            const u32 passed = call(rt, ctx, 0x08B278A0u, {self, value, 3u});
            ++index;
            if (passed == 0u) return;
        } while (index < signed_of(u16_at(rt, self + 0x54u)));
    }
    give(ctx, 0u);  // the failed loop test

    u32 cursor = word(rt, self + 0x34u);
    const u32 end = word(rt, self + 0x38u);
    if (cursor != end) {
        do {
            const u32 opcode = u8_at(rt, cursor);
            const u32 record = word(rt, self + 0x50u) + opcode * 16u;
            const u32 limit = static_cast<u32>(s8_at(rt, record + 0xEu));
            u32 next = cursor + 1u;
            if (call(rt, ctx, 0x08B278A0u, {self, u16_at(rt, record + 0xCu), limit}) == 0u) return;

            u32 operand_limit = 0u;
            if (opcode == 0x11u) operand_limit = 3u;
            else if (opcode == 0x12u) operand_limit = 7u;
            else if (opcode == 0x10u) operand_limit = 2u;
            if (operand_limit != 0u) {
                next = cursor + 2u;
                if (call(rt, ctx, 0x08B278A0u, {self, u8_at(rt, cursor + 1u), operand_limit}) == 0u) return;
            }
            cursor = next;
        } while (end != cursor);
    }
    call(rt, ctx, 0x08B27AE8u, {self});
}

// Constructor: runs the base constructor 0x08B27250, sets the vtable 0x08CD9678 and clears the word at +0xA4.
void func_08B27F74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B27250u, {self});
    put(rt, self, 0x08CD9678u);
    put(rt, self + 0xA4u, 0u);
    give(ctx, 0x08CD9678u);
}

// Size bound for a block of at most 0x8000 bytes (second argument): built from that length and what 0x08B28068(a0, a1) returns.
void func_08B285C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 length = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 limited = length > 0x8000u ? 0x8000u : length;
    const u32 value = call(rt, ctx, 0x08B28068u, {object, length});
    give(ctx, (((value * 4u + 2u) / 3u + 1u + limited * 2u) * 2u) + limited);
}

// Keeps the four arguments after self (+0x68, +0x6C, +0x88, +0x8C) and passes them all on to 0x08B28768.
void func_08B28AA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 0x8Cu, fourth);
    put(rt, self + 0x68u, first);
    put(rt, self + 0x6Cu, second);
    put(rt, self + 0x88u, third);
    call(rt, ctx, 0x08B28768u, {self, first, second, third, fourth});
}

// Runs 0x08B34880 and 0x08B28C04 on the object, then tail-calls 0x08B34B1C on it.
void func_08B28CD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34880u, {object});
        call(rt, ctx, 0x08B28C04u, {object});
    }
    tail_call(ctx, 0x08B34B1Cu, {object});
}

// XORs the `length` bytes at `start` (a1, a2) in place with the 0x40-byte keystream of the cipher, from position key_offset (t0),
// key half t1. Returns the stack address of the next keystream byte, or 0 for an empty range.
void func_08B296C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 length = argument(ctx, 2);
    const u32 key_offset = argument(ctx, 4);
    const u32 key_high = argument(ctx, 5);
    GuestFrame frame(ctx, 0x60u);
    const u32 end = start + length;
    call(rt, ctx, 0x08B2933Cu, {self, key_high << 26, (key_high << 26) | (key_offset >> 6), key_high >> 6});
    call(rt, ctx, 0x08B2936Cu, {self, frame.at(0u)});
    u32 index = key_offset & 0x3Fu;
    if (!(start < end)) {
        give(ctx, 0u);
        return;
    }
    u32 cursor = start;
    do {
        const u32 key = u8_at(rt, frame.at(0u) + index);
        const u32 data = u8_at(rt, cursor);
        ++index;
        put8(rt, cursor, data ^ key);
        ++cursor;
        if (index >= 0x40u) {
            call(rt, ctx, 0x08B29348u, {self, key, index});
            call(rt, ctx, 0x08B2936Cu, {self, frame.at(0u)});
            index = 0u;
        }
    } while (end != cursor);
    give(ctx, frame.at(0u) + index);
}

// XORs `length` bytes of `in` into `out` with the cipher keystream, from position t0, key half t1. Returns the stack address of the
// next keystream byte, or 0 with no bytes.
void func_08B29CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 in = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    const u32 key_offset = argument(ctx, 4);
    const u32 key_high = argument(ctx, 5);
    GuestFrame frame(ctx, 0x60u);
    const u32 end = in + length;
    u32 index = key_offset & 0x3Fu;
    call(rt, ctx, 0x08B2933Cu, {state, out, (key_high << 26) | (key_offset >> 6), key_high >> 6});
    call(rt, ctx, 0x08B2936Cu, {state, frame.at(0u)});
    if (!(in < end)) {
        give(ctx, 0u);
        return;
    }
    u32 source = in;
    u32 destination = out;
    do {
        const u32 key = u8_at(rt, frame.at(0u) + index);
        const u32 data = u8_at(rt, source);
        ++index;
        put8(rt, destination, data ^ key);
        ++source;
        ++destination;
        if (index >= 0x40u) {
            index = 0u;
            call(rt, ctx, 0x08B29348u, {state, key});
            call(rt, ctx, 0x08B2936Cu, {state, frame.at(0u)});
        }
    } while (source != end);
    give(ctx, frame.at(0u) + index);
}

// Swaps `count` (a3) bytes between the buffer at a2 and the one at a0 + t0. Returns the last byte taken from the second one.
void func_08B2A330(Runtime &rt, AllegrexContext &ctx) {
    u32 other = argument(ctx, 0) + argument(ctx, 4);
    u32 buffer = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    if (count == 0u) return;
    const u32 end = buffer + count;
    u32 taken = 0u;
    do {
        const u32 kept = u8_at(rt, buffer);
        taken = u8_at(rt, other);
        put8(rt, buffer, taken);
        put8(rt, other, kept);
        ++buffer;
        ++other;
    } while (buffer != end);
    give(ctx, taken);
}

// Scales the unsigned difference a1 - a3 by f12, truncates it, and runs the byte swap 0x08B2A330 with that offset in t0.
void func_08B2A370(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    const u32 buffer = argument(ctx, 2);
    const u32 low = argument(ctx, 3);
    const u32 difference = high - low;
    const float scaled = psp_mul(static_cast<float>(difference), float_argument(ctx, 0));
    give(ctx, difference);  // what an empty swap returns
    tail_call(ctx, 0x08B2A330u, {base, high, buffer, low, static_cast<u32>(gt::trunc_word(scaled))});
}

// With t0 = 0 tail-jumps to 0x08C4FD3C with the callback 0x08B2A3D0; otherwise keeps (a3, t0) on the stack and gives their address to
// 0x08C4FD6C with the same callback.
void func_08B2A3EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 context = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    u32 pair = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        pair = frame.at(0u);
        give(ctx, extra);
        if (extra != 0u) {
            put(rt, frame.at(0u), context);
            put(rt, frame.at(4u), extra);
            call(rt, ctx, 0x08C4FD6Cu, {first, second, third, 0x08B2A3D0u, pair});
            return;
        }
    }
    tail_call(ctx, 0x08C4FD3Cu, {first, second, third, 0x08B2A3D0u, pair});
}

// Appends: when limit (a1) has room for length (a3) + 8, copies `source` (a2) to self+8 and runs 0x08B2A438(self, length, extra, 0)
// with two constants. Returns 1, or 0 when there is no room.
void func_08B2A594(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    if (limit < length + 8u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::memcpy, {self + 8u, source, length});
    call(rt, ctx, 0x08B2A438u, {self, length, extra, 0u}, {float_of(0x3EA770CAu), float_of(0x3F5BC524u)});
    give(ctx, 1u);
}

} // namespace st_08B27780
} // namespace gt::game

GT_DECOMP(0x08B27780u, gt::game::st_08B27780::func_08B27780, gt::ReturnKind::Word);
GT_DECOMP(0x08B27C28u, gt::game::st_08B27780::func_08B27C28, gt::ReturnKind::Word);
GT_DECOMP(0x08B27F74u, gt::game::st_08B27780::func_08B27F74, gt::ReturnKind::Word);
GT_DECOMP(0x08B285C8u, gt::game::st_08B27780::func_08B285C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B28AA4u, gt::game::st_08B27780::func_08B28AA4, gt::ReturnKind::Word);
GT_DECOMP(0x08B28CD4u, gt::game::st_08B27780::func_08B28CD4, gt::ReturnKind::Word);
GT_DECOMP(0x08B296C8u, gt::game::st_08B27780::func_08B296C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B29CBCu, gt::game::st_08B27780::func_08B29CBC, gt::ReturnKind::Word);
GT_DECOMP(0x08B2A330u, gt::game::st_08B27780::func_08B2A330, gt::ReturnKind::Word);
GT_DECOMP(0x08B2A370u, gt::game::st_08B27780::func_08B2A370, gt::ReturnKind::Word);
GT_DECOMP(0x08B2A3ECu, gt::game::st_08B27780::func_08B2A3EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B2A594u, gt::game::st_08B27780::func_08B2A594, gt::ReturnKind::Word);
