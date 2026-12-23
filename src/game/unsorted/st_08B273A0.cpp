// Structured rewrites of functions from 08B273A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B273A0 {

using namespace gt::game::structured;

// Appends a halfword to the growable array at self: if the write cursor (+0x2C) is below the end
// (+0x24), stores value at it, advances the cursor by 2 and returns 1; otherwise returns 0.
void func_08B273A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 cursor = word(rt, self + 0x2Cu);
    if (cursor < word(rt, self + 0x24u)) {
        put16(rt, cursor, value);
        put(rt, self + 0x2Cu, cursor + 2u);
        give(ctx, 1u);
    } else {
        give(ctx, 0u);
    }
}

// For each of count 16-byte records at records (key halfword at +0xE), compares the key with the
// halfword at self+0x3C: a match increments the halfword at self+0x3E; otherwise 0x08B27684 runs,
// the key is stored at self+0x3C and, if zero, self+0x3E becomes 1; a non-zero key runs
// 0x08B27474 and 0x08B27444 with (self, key).
void func_08B276BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 record = argument(ctx, 1);
    const s32 count = static_cast<s32>(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    for (s32 index = 0; index != count; ++index) {
        const u32 key = u16_at(rt, record + 0xEu);
        if (u16_at(rt, self + 0x3Cu) == key) {
            const u32 bumped = u16_at(rt, self + 0x3Eu) + 1u;
            put16(rt, self + 0x3Eu, bumped);
            give(ctx, bumped);
        } else {
            call(rt, ctx, 0x08B27684u, {self});
            put16(rt, self + 0x3Cu, key);
            if (key == 0u) {
                put16(rt, self + 0x3Eu, 1u);
            } else {
                call(rt, ctx, 0x08B27474u, {self, key});
                call(rt, ctx, 0x08B27444u, {self, key});
            }
        }
        record += 0x10u;
    }
}

// Adler-32 update: seed packs A in the low half and B in the high half; adds each of count bytes at
// bytes to A then A to B, reducing each sum above 0xFFF0 by 65521. Returns (B << 16) | A.
void func_08B27E80(Runtime &rt, AllegrexContext &ctx) {
    const u32 seed = argument(ctx, 0);
    u32 pointer = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 a = seed & 0xFFFFu;
    u32 b = seed >> 16;
    u32 index = 0u;
    while (index != count) {
        const u32 byte = u8_at(rt, pointer);
        ++index;
        ++pointer;
        a += byte;
        if (0xFFF0u < a) a += 0xFFFF000Fu;
        b += a;
        if (0xFFF0u < b) b += 0xFFFF000Fu;
    }
    give(ctx, (b << 16) | a);
}

// Calls 0x08B34888(self), clears the bytes at self+0x28 and self+0x29, then tail-calls
// 0x08B34B24(self).
void func_08B28D94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {self});
        put8(rt, self + 0x28u, 0u);
        put8(rt, self + 0x29u, 0u);
    }
    tail_call(ctx, 0x08B34B24u, {self});
}

// Walks the list at 0x08D773F4 (next at +0, item at +4) and calls each item's vtable slot 0x10
// with (item, self); returns the first item whose call is non-zero, or 0.
void func_08B2B118(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D773F4u);
    if (node != 0u) {
        for (;;) {
            const u32 item = word(rt, node + 4u);
            if (call_virtual(rt, ctx, item, 0x10u, {item, self}) != 0u) {
                give(ctx, item);
                return;
            }
            node = word(rt, node);
            if (node == 0u) break;
        }
    }
    give(ctx, 0u);
}

// Walks the list at 0x08D773F4 (next at +0, item at +4) and calls each item's vtable slot 0x14
// with (item, self, argument); returns the first non-zero result, or 0.
void func_08B2B37C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D773F4u);
    if (node != 0u) {
        for (;;) {
            const u32 item = word(rt, node + 4u);
            if (call_virtual(rt, ctx, item, 0x14u, {item, self, extra}) != 0u) return;
            node = word(rt, node);
            if (node == 0u) break;
        }
    }
    give(ctx, 0u);
}

// Dispatches on phase: phase 1 with priority 0xFFFF tail-calls 0x08B28D34, phase 0 with priority
// 0xFFFF tail-calls 0x08B28BE0, both with 0x08D68CC8; otherwise returns 0xFFFF.
void func_08B2B434(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B28D34u, {0x08D68CC8u});
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) tail_call(ctx, 0x08B28BE0u, {0x08D68CC8u});
}

// If self+0x40 is non-zero, tail-calls 0x08B7A3BC(word(self+0x44), word(self+0x48), 8, 0x08B2B8D0,
// self) after clearing self+0x40; returns word(self+0x40).
void func_08B2BB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    give(ctx, word(rt, self + 0x40u));
    if (given(ctx) == 0u) return;
    const u32 arg0 = word(rt, self + 0x44u);
    const u32 arg1 = word(rt, self + 0x48u);
    put(rt, self + 0x40u, 0u);
    tail_call(ctx, 0x08B7A3BCu, {arg0, arg1, 8u, 0x08B2B8D0u, self});
}

// Binary search over 12-byte entries at 0x08D68DC0 (count word at 0x08D68D88) for key: returns
// mid when key >= entry[+4] and key < entry[+8], otherwise ~lo (-1 when empty).
void func_08B2E13C(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 table = 0x08D68DC0u;
    u32 hi = word(rt, 0x08D68D88u);
    u32 lo = 0u;
    if (static_cast<s32>(hi) <= 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    for (;;) {
        const u32 mid = static_cast<u32>(static_cast<s32>(hi + lo) >> 1);
        const u32 entry = table + mid * 12u;
        if (key < word(rt, entry + 4u)) {
            hi = mid;
        } else {
            if (key < word(rt, entry + 8u)) {
                give(ctx, mid);
                return;
            }
            lo = mid + 1u;
        }
        if (!(static_cast<s32>(lo) < static_cast<s32>(hi))) break;
    }
    give(ctx, ~lo);
}

} // namespace st_08B273A0
} // namespace gt::game

GT_DECOMP(0x08B273A0u, gt::game::st_08B273A0::func_08B273A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B276BCu, gt::game::st_08B273A0::func_08B276BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B27E80u, gt::game::st_08B273A0::func_08B27E80, gt::ReturnKind::Word);
GT_DECOMP(0x08B28D94u, gt::game::st_08B273A0::func_08B28D94, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B118u, gt::game::st_08B273A0::func_08B2B118, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B37Cu, gt::game::st_08B273A0::func_08B2B37C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B434u, gt::game::st_08B273A0::func_08B2B434, gt::ReturnKind::Word);
GT_DECOMP(0x08B2BB44u, gt::game::st_08B273A0::func_08B2BB44, gt::ReturnKind::Word);
GT_DECOMP(0x08B2E13Cu, gt::game::st_08B273A0::func_08B2E13C, gt::ReturnKind::Word);
