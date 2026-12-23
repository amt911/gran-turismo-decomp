// Structured rewrites of functions from 08B5209C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5209C {

using namespace gt::game::structured;

// a1 (s8): looks up the record from 0x08B51F38; returns 1 when the record exists, has byte +0xC set and byte +4 equals a1, else 0.
void func_08B520F8(Runtime &rt, AllegrexContext &ctx) {
    const s32 wanted = static_cast<s8>(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08B51F38u);
    u32 result = 1u;
    if (record == 0u) {
        result = 0u;
    } else {
        const u32 flag = u8_at(rt, record + 0xCu);
        s32 value = 0;
        if (flag != 0u) value = s8_at(rt, record + 4u);
        if (value != wanted) result = 0u;
    }
    give(ctx, result);
}

// self (a0), a1, a2: clears *self and tail-calls 0x08B5596C(a1, a2, self + 0x18).
void func_08B52560(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, 0u);
    tail_call(ctx, 0x08B5596Cu, {argument(ctx, 1), argument(ctx, 2), self + 0x18u});
}

// self (a0), a1: runs 0x08C53CC4(a1, self); if the word at self is non-null tail-calls 0x08B5314C with it, else returns 0.
void func_08B531B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 head = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C53CC4u, {argument(ctx, 1), self});
        head = word(rt, self);
        give(ctx, head);
    }
    if (head != 0u) tail_call(ctx, 0x08B5314Cu, {head});
}

// Packs a0 (3 bits) and a1-a5 (2 bits each) into a word: a0 << 14 | a1 << 9 | a2 << 7 | a3 << 5 | (a4 | 4) << 2 | a5.
void func_08B55630(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 first = (argument(ctx, 0) & 7u) << 14;
    const u32 second = (argument(ctx, 1) & 3u) << 9;
    const u32 third = (argument(ctx, 2) & 3u) << 7;
    const u32 fourth = (argument(ctx, 3) & 3u) << 5;
    const u32 fifth = ((argument(ctx, 4) & 3u) | 4u) << 2;
    const u32 sixth = argument(ctx, 5) & 3u;
    give(ctx, first | second | third | fourth | fifth | sixth);
}

// self (a0): builds a 0x50-byte frame buffer with 0x08B55E30(sp) and passes it to 0x08B566E0(self, sp).
void func_08B55EC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B55E30u, {frame.at(0u)});
    call(rt, ctx, 0x08B566E0u, {self, frame.at(0u)});
}

// self (a0): takes 0x40 off the slot word at self + 0xD00 + 4 * word(self + 0xD10), then ORs the 64-bit mask at
// self + 0xD20 into the 64-bit flags at self + 0xD18 (v0 = low, v1 = high).
void func_08B56900(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 slot = self + 0xD00u + word(rt, self + 0xD10u) * 4u;
    put(rt, slot, word(rt, slot) - 0x40u);
    const u32 flags_low = word(rt, self + 0xD18u) | word(rt, self + 0xD20u);
    const u32 flags_high = word(rt, self + 0xD1Cu) | word(rt, self + 0xD24u);
    put(rt, self + 0xD18u, flags_low);
    put(rt, self + 0xD1Cu, flags_high);
    give_pair(ctx, flags_low, flags_high);
}

// mode (a0), f12: unless mode is 2, appends the GE command 0x5B with the float's bits >> 8 to the display list.
void func_08B572C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    give(ctx, 2u);
    if (mode == 2u) return;
    const u32 bits = bits_of(float_argument(ctx, 0));
    const u32 list = word(rt, hot::kGuListPointer);
    give(ctx, bits >> 8);
    put(rt, list, 0x5B000000u | ((bits >> 8) & 0x00FFFFFFu));
    put(rt, hot::kGuListPointer, list + 4u);
}

// object (a0), mask (a1): clears the mask's bits in word(object + 0x6C); for each bit that was set, from the highest down,
// calls the handler word at 0x08CE0E50 - 4 * (leading zeros of the rest) with (object, handler). Returns the leading-zero
// count of the last bits (32 after the last bit); nothing to clear leaves v0 untouched.
void func_08B59118(Runtime &rt, AllegrexContext &ctx) {
    auto clz = [](u32 x) { return x == 0u ? 32u : static_cast<u32>(__builtin_clz(x)); };
    const u32 object = argument(ctx, 0);
    const u32 mask = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, object + 0x6Cu);
    u32 bits = flags & mask;
    if (bits == 0u) return;
    put(rt, object + 0x6Cu, ~mask & flags);
    u32 entry = 0x08CE0E54u;
    u32 shift = clz(bits);
    do {
        const u32 handler = word(rt, entry - 4u);
        entry -= 4u;
        bits = (bits << shift) << 1;
        call(rt, ctx, handler, {object, handler});
        shift = clz(bits);
    } while (bits != 0u);
    give(ctx, shift);
}

// object (a0), tag (a1), src (a2): writes tag << 24 at the display-list pointer (object + 0x5C), then four 16-byte rows
// from src, each word >> 8 with (tag + 1) << 24 in the top byte; stores the advanced pointer back.
void func_08B59194(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 tag = argument(ctx, 1);
    u32 out = word(rt, object + 0x5Cu);
    put(rt, out, tag << 24);
    out += 4u;
    const u32 top = (tag + 1u) << 24;
    u32 src = argument(ctx, 2);
    for (u32 row = 0u; row < 4u; ++row) {
        const u32 w0 = (word(rt, src) >> 8) | top;
        const u32 w1 = (word(rt, src + 4u) >> 8) | top;
        const u32 w2 = (word(rt, src + 8u) >> 8) | top;
        const u32 w3 = (word(rt, src + 0xCu) >> 8) | top;
        put(rt, out, w0);
        put(rt, out + 4u, w1);
        put(rt, out + 8u, w2);
        put(rt, out + 0xCu, w3);
        give(ctx, w0);
        give_pair(ctx, w0, w1);
        src += 0x10u;
        out += 0x10u;
    }
    put(rt, object + 0x5Cu, out);
}

// object (a0): clears the 30 16-byte slots from the object (byte +0x13 = 2..0x1F, byte +0x10 = 0), then sets the fixed
// bytes and halfwords from the words at +0x20C and +0x210.
void func_08B59C14(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    for (u32 slot = 0u; slot < 30u; ++slot) {
        put8(rt, object + slot * 0x10u + 0x13u, 2u + slot);
        put8(rt, object + slot * 0x10u + 0x10u, 0u);
    }
    const u32 high = word(rt, object + 0x210u);
    const u32 low = word(rt, object + 0x20Cu);
    put8(rt, object + 0x204u, 0xFFFFFFFFu);
    put(rt, object + 8u, low);
    put8(rt, object + 0x206u, 1u);
    put16(rt, object + 0x208u, high);
    put8(rt, object + 0x1F0u, 0u);
    put8(rt, object + 0x1F3u, 0xFFFFFFFFu);
    put8(rt, object + 0x0u, 1u);
    put8(rt, object + 0x2u, 0xFFFFFFFFu);
    put8(rt, object + 0x3u, 0xFFFFFFFFu);
    put8(rt, object + 0x4u, 0xFFFFFFFFu);
    put8(rt, object + 0x5u, 0xFFFFFFFFu);
    put16(rt, object + 0x6u, high);
    put8(rt, object + 0x201u, 0u);
    put8(rt, object + 0x200u, 0u);
    put8(rt, object + 0x203u, 0xFFFFFFFFu);
    put8(rt, object + 0x202u, 0xFFFFFFFFu);
    put8(rt, object + 0x205u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

// object (a0): while the byte at object + 0x204 is not 0xFF, runs 0x08B59BC0(object, &byte, byte) then 0x08B59D6C(object, byte)
// and re-reads the byte. Returns 0xFF when the loop never runs, else the last call's v0.
void func_08B59ED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 state_address = object + 0x204u;
    u32 state = u8_at(rt, state_address);
    give(ctx, 0xFFu);
    if (state != 0xFFu) {
        do {
            call(rt, ctx, 0x08B59BC0u, {object, state_address, state});
            call(rt, ctx, 0x08B59D6Cu, {object, state});
            state = u8_at(rt, state_address);
        } while (state != 0xFFu);
    }
}

} // namespace st_08B5209C
} // namespace gt::game

GT_DECOMP(0x08B520F8u, gt::game::st_08B5209C::func_08B520F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B52560u, gt::game::st_08B5209C::func_08B52560, gt::ReturnKind::Word);
GT_DECOMP(0x08B531B4u, gt::game::st_08B5209C::func_08B531B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B55630u, gt::game::st_08B5209C::func_08B55630, gt::ReturnKind::Word);
GT_DECOMP(0x08B55EC0u, gt::game::st_08B5209C::func_08B55EC0, gt::ReturnKind::Word);
GT_DECOMP(0x08B56900u, gt::game::st_08B5209C::func_08B56900, gt::ReturnKind::Word);
GT_DECOMP(0x08B572C8u, gt::game::st_08B5209C::func_08B572C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B59118u, gt::game::st_08B5209C::func_08B59118, gt::ReturnKind::Word);
GT_DECOMP(0x08B59194u, gt::game::st_08B5209C::func_08B59194, gt::ReturnKind::Word);
GT_DECOMP(0x08B59C14u, gt::game::st_08B5209C::func_08B59C14, gt::ReturnKind::Word);
GT_DECOMP(0x08B59ED0u, gt::game::st_08B5209C::func_08B59ED0, gt::ReturnKind::Word);
