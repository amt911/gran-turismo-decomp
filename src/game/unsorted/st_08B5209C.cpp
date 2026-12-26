// Structured rewrites of functions from 08B5209C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a1 (s8): looks up the record from 0x08B51F38; returns 1 when the record exists, has byte +0xC set and byte +4 equals a1, else 0.
GT_FUNCTION(0x08B520F8u, func_08B520F8, Word, (Game &game, u32 a0, u32 a1)) {
    const s32 wanted = static_cast<s8>(a1);
    Frame frame(game, 0x10u);
    const u32 record = func_08B51F38(game, a0);
    u32 result = 1u;
    if (record == 0u) {
        result = 0u;
    } else {
        const u32 flag = u8_at(game, record + 0xCu);
        s32 value = 0;
        if (flag != 0u) value = s8_at(game, record + 4u);
        if (value != wanted) result = 0u;
    }
    return result;
}

// self (a0), a1, a2: clears *self and tail-calls 0x08B5596C(a1, a2, self + 0x18).
GT_FUNCTION(0x08B52560u, func_08B52560, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    put(game, self, 0u);
    func_08B5596C(game, a1, a2, self + 0x18u);
}

// self (a0), a1: runs 0x08C53CC4(a1, self); if the word at self is non-null tail-calls 0x08B5314C with it, else returns 0.
GT_FUNCTION(0x08B531B4u, func_08B531B4, Void, (Game &game, u32 self, u32 a1)) {
    u32 head = 0u;
    {
        Frame frame(game, 0x10u);
        func_08C53CC4(game, a1, self);
        head = word(game, self);
    }
    if (head != 0u) func_08B5314C(game, head);
}

// Packs a0 (3 bits) and a1-a5 (2 bits each) into a word: a0 << 14 | a1 << 9 | a2 << 7 | a3 << 5 | (a4 | 4) << 2 | a5.
GT_FUNCTION(0x08B55630u, func_08B55630, Word, (Game &, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 first = (a0 & 7u) << 14;
    const u32 second = (a1 & 3u) << 9;
    const u32 third = (a2 & 3u) << 7;
    const u32 fourth = (a3 & 3u) << 5;
    const u32 fifth = ((a4 & 3u) | 4u) << 2;
    const u32 sixth = a5 & 3u;
    return first | second | third | fourth | fifth | sixth;
}

// self (a0): builds a 0x50-byte frame buffer with 0x08B55E30(sp) and passes it to 0x08B566E0(self, sp).
GT_FUNCTION(0x08B55EC0u, func_08B55EC0, Void, (Game &game, u32 self, float f0, float f1, float f2, float f3, float f4, float f5)) {
    Frame frame(game, 0x50u);
    func_08B55E30(game, frame.at(0u), f0, f1, f2, f3, f4, f5);
    func_08B566E0(game, self, frame.at(0u));
}

// self (a0): takes 0x40 off the slot word at self + 0xD00 + 4 * word(self + 0xD10), then ORs the 64-bit mask at
// self + 0xD20 into the 64-bit flags at self + 0xD18 (v0 = low, v1 = high).
GT_FUNCTION(0x08B56900u, func_08B56900, Word, (Game &game, u32 self)) {
    const u32 slot = self + 0xD00u + word(game, self + 0xD10u) * 4u;
    put(game, slot, word(game, slot) - 0x40u);
    const u32 flags_low = word(game, self + 0xD18u) | word(game, self + 0xD20u);
    const u32 flags_high = word(game, self + 0xD1Cu) | word(game, self + 0xD24u);
    put(game, self + 0xD18u, flags_low);
    put(game, self + 0xD1Cu, flags_high);
    return flags_low;
}

// mode (a0), f12: unless mode is 2, appends the GE command 0x5B with the float's bits >> 8 to the display list.
GT_FUNCTION(0x08B572C8u, func_08B572C8, Word, (Game &game, u32 mode, float f0)) {
    if (mode == 2u) return 2u;
    const u32 bits = bits_of(f0);
    const u32 list = word(game, hot::kGuListPointer);
    put(game, list, 0x5B000000u | ((bits >> 8) & 0x00FFFFFFu));
    put(game, hot::kGuListPointer, list + 4u);
    return bits >> 8;
}

// object (a0), tag (a1), src (a2): writes tag << 24 at the display-list pointer (object + 0x5C), then four 16-byte rows
// from src, each word >> 8 with (tag + 1) << 24 in the top byte; stores the advanced pointer back.
GT_FUNCTION(0x08B59194u, func_08B59194, Void, (Game &game, u32 object, u32 tag, u32 src)) {
    u32 out = word(game, object + 0x5Cu);
    put(game, out, tag << 24);
    out += 4u;
    const u32 top = (tag + 1u) << 24;
    for (u32 row = 0u; row < 4u; ++row) {
        const u32 w0 = (word(game, src) >> 8) | top;
        const u32 w1 = (word(game, src + 4u) >> 8) | top;
        const u32 w2 = (word(game, src + 8u) >> 8) | top;
        const u32 w3 = (word(game, src + 0xCu) >> 8) | top;
        put(game, out, w0);
        put(game, out + 4u, w1);
        put(game, out + 8u, w2);
        put(game, out + 0xCu, w3);
        src += 0x10u;
        out += 0x10u;
    }
    put(game, object + 0x5Cu, out);
}

// object (a0): clears the 30 16-byte slots from the object (byte +0x13 = 2..0x1F, byte +0x10 = 0), then sets the fixed
// bytes and halfwords from the words at +0x20C and +0x210.
GT_FUNCTION(0x08B59C14u, func_08B59C14, Void, (Game &game, u32 object)) {
    for (u32 slot = 0u; slot < 30u; ++slot) {
        put8(game, object + slot * 0x10u + 0x13u, 2u + slot);
        put8(game, object + slot * 0x10u + 0x10u, 0u);
    }
    const u32 high = word(game, object + 0x210u);
    const u32 low = word(game, object + 0x20Cu);
    put8(game, object + 0x204u, 0xFFFFFFFFu);
    put(game, object + 8u, low);
    put8(game, object + 0x206u, 1u);
    put16(game, object + 0x208u, high);
    put8(game, object + 0x1F0u, 0u);
    put8(game, object + 0x1F3u, 0xFFFFFFFFu);
    put8(game, object + 0x0u, 1u);
    put8(game, object + 0x2u, 0xFFFFFFFFu);
    put8(game, object + 0x3u, 0xFFFFFFFFu);
    put8(game, object + 0x4u, 0xFFFFFFFFu);
    put8(game, object + 0x5u, 0xFFFFFFFFu);
    put16(game, object + 0x6u, high);
    put8(game, object + 0x201u, 0u);
    put8(game, object + 0x200u, 0u);
    put8(game, object + 0x203u, 0xFFFFFFFFu);
    put8(game, object + 0x202u, 0xFFFFFFFFu);
    put8(game, object + 0x205u, 0xFFFFFFFFu);
}

// object (a0): while the byte at object + 0x204 is not 0xFF, runs 0x08B59BC0(object, &byte, byte) then 0x08B59D6C(object, byte)
// and re-reads the byte. Returns 0xFF when the loop never runs, else the last call's v0.
GT_FUNCTION(0x08B59ED0u, func_08B59ED0, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 state_address = object + 0x204u;
    u32 state = u8_at(game, state_address);
    result = 0xFFu;
    if (state != 0xFFu) {
        do {
            func_08B59BC0(game, object, state_address, state);
            result = func_08B59D6C(game, object, state);
            state = u8_at(game, state_address);
        } while (state != 0xFFu);
    }
    return result;
}

} // namespace gt::game
