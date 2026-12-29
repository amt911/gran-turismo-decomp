// Structured rewrites of functions from 08B5209C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/commands.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;
using render::Command;

// a1 (s8): looks up the record from 0x08B51F38; returns 1 when the record exists, has byte +0xC set and byte +4 equals a1, else 0.
GT_FUNCTION(0x08B520F8u, func_08B520F8, Word, (Game &game, Ptr<Object_08B51EE8> a0, u32 a1)) {
    const s32 wanted = static_cast<s8>(a1);
    GT_FRAME(0x10u);
    const Ptr<Object_08B520F8_record> record = func_08B51F38(game, a0);
    u32 result = 1u;
    if (record == 0u) {
        result = 0u;
    } else {
        const u32 flag = record->fC;
        s32 value = 0;
        if (flag != 0u) value = record->f4;
        if (value != wanted) result = 0u;
    }
    return result;
}

// self (a0), a1, a2: clears *self and tail-calls 0x08B5596C(a1, a2, self + 0x18).
GT_FUNCTION(0x08B52560u, func_08B52560, Void, (Game &game, Ptr<Object_08AF6D2C_1> self, u32 a1, u32 a2)) {
    self->f0 = 0u;
    func_08B5596C(game, a1, a2, address_of(self->f18));
}

// self (a0), a1: runs 0x08C53CC4(a1, self); if the word at self is non-null tail-calls 0x08B5314C with it, else returns 0.
GT_FUNCTION(0x08B531B4u, func_08B531B4, Void, (Game &game, Ptr<Object_08B531B4> self, u32 a1)) {
    Ptr<Object_08B5314C> head = 0u;
    {
        GT_FRAME(0x10u);
        func_08C53CC4(game, a1, self);
        head = self->f0;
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
GT_FUNCTION(0x08B55EC0u, func_08B55EC0, Void, (Game &game, Ptr<Object_08B55EC0> self, float f0, float f1, float f2, float f3, float f4, float f5)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B55E30, local_0, 0u);
    func_08B55E30(game, &local_0, f0, f1, f2, f3, f4, f5);
    func_08B566E0(game, self, address_of(local_0));
}

// self (a0): takes 0x40 off the slot word at self + 0xD00 + 4 * word(self + 0xD10), then ORs the 64-bit mask at
// self + 0xD20 into the 64-bit flags at self + 0xD18 (v0 = low, v1 = high).
GT_FUNCTION(0x08B56900u, func_08B56900, Word, (Game &game, Ptr<Object_08B56900> self)) {
    const Ptr<u32> slot = address_of(self->fD00[self->fD10]);
    *slot -= 0x40u;
    const u32 flags_low = self->fD18 | self->fD20;
    const u32 flags_high = self->fD1C | self->fD24;
    self->fD18 = flags_low;
    self->fD1C = flags_high;
    return flags_low;
}

// mode (a0), f12: unless mode is 2, appends the GE command 0x5B with the float's bits >> 8 to the display list.
GT_FUNCTION(0x08B572C8u, func_08B572C8, Word, (Game &game, u32 mode, float f0)) {
    if (mode == 2u) return 2u;
    const u32 bits = bits_of(f0);
    const Ptr<u32> list = word(game, hot::kGuListPointer);
    *list = render::command(Command::MaterialShine, bits >> 8);
    put(game, hot::kGuListPointer, list + 4u);
    return bits >> 8;
}

// object (a0), tag (a1), src (a2): writes tag << 24 at the display-list pointer (object + 0x5C), then four 16-byte rows
// from src, each word >> 8 with (tag + 1) << 24 in the top byte; stores the advanced pointer back.
GT_FUNCTION(0x08B59194u, func_08B59194, Void, (Game &game, Ptr<Object_08B59194> object, u32 tag, Ptr<Object_08B59194_2> src)) {
    u32 out = object->f5C;
    put(game, out, render::command(Command(tag)));
    out += 4u;
    const u32 top = render::command(Command(tag + 1u));
    for (u32 row = 0u; row < 4u; ++row) {
        const u32 w0 = (src->f0 >> 8) | top;
        const u32 w1 = (src->f4 >> 8) | top;
        const u32 w2 = (src->f8 >> 8) | top;
        const u32 w3 = (src->fC >> 8) | top;
        put(game, out, w0);
        put(game, out + 4u, w1);
        put(game, out + 8u, w2);
        put(game, out + 0xCu, w3);
        ++src;
        out += 0x10u;
    }
    object->f5C = out;
}

// object (a0): clears the 30 16-byte slots from the object (byte +0x13 = 2..0x1F, byte +0x10 = 0), then sets the fixed
// bytes and halfwords from the words at +0x20C and +0x210.
GT_FUNCTION(0x08B59C14u, func_08B59C14, Void, (Game &game, Ptr<Object_08B59C14> object)) {
    for (u32 slot = 0u; slot < 30u; ++slot) {
        object->f10[slot].f3 = 2u + slot;
        object->f10[slot].f0 = 0u;
    }
    const u32 high = object->f210;
    const u32 low = object->f20C;
    object->f204 = 0xFFFFFFFFu;
    object->f8 = low;
    object->f206 = 1u;
    object->f208 = high;
    object->f1F0 = 0u;
    object->f1F3 = 0xFFFFFFFFu;
    object->f0 = 1u;
    object->f2 = 0xFFFFFFFFu;
    object->f3 = 0xFFFFFFFFu;
    object->f4 = 0xFFFFFFFFu;
    object->f5 = 0xFFFFFFFFu;
    object->f6 = high;
    object->f201 = 0u;
    object->f200 = 0u;
    object->f203 = 0xFFFFFFFFu;
    object->f202 = 0xFFFFFFFFu;
    object->f205 = 0xFFFFFFFFu;
}

// object (a0): while the byte at object + 0x204 is not 0xFF, runs 0x08B59BC0(object, &byte, byte) then 0x08B59D6C(object, byte)
// and re-reads the byte. Returns 0xFF when the loop never runs, else the last call's v0.
GT_FUNCTION(0x08B59ED0u, func_08B59ED0, Word, (Game &game, Ptr<Object_08B59B38> object)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const Ptr<Object_08B59B38_1> state_address = object + 0x204u;
    u32 state = state_address->f0;
    result = 0xFFu;
    if (state != 0xFFu) {
        do {
            func_08B59BC0(game, object, state_address, state);
            result = func_08B59D6C(game, object, state);
            state = state_address->f0;
        } while (state != 0xFFu);
    }
    return result;
}

} // namespace gt::game
