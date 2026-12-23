// Structured rewrites of functions from 08B11A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B11A98 {

using namespace gt::game::structured;

// Runs the constructor helper 0x08B0CE24 on the object a0 and clears its word at +0x3C; v0 keeps what the helper returned.
void func_08B11A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B0CE24u, {self});
    put(rt, self + 0x3Cu, 0u);
}

// Calls 0x08B33B30 on the object at self+0x1B4 with (a1, a1, 0, 0), then tail-calls 0x08B33E50 on it with the original a2, a3.
void func_08B11F30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B33B30u, {word(rt, self + 0x1B4u), first, first, 0u, 0u});
    }
    tail_call(ctx, 0x08B33E50u, {word(rt, self + 0x1B4u), second, third});
}

// Reads a varint from the byte stream at the word pointed to by a0, stores the new position back, and returns the number.
// Each byte is mapped through the table at 0x08C92BC0; bit 7 of the mapped byte says another digit follows.
void func_08B12268(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kTable = 0x08C92BC0u;
    const u32 slot = argument(ctx, 0);
    u32 cursor = word(rt, slot);
    u32 mapped = u8_at(rt, kTable + u8_at(rt, cursor));
    cursor += 1u;
    u32 number = mapped & 0x7Fu;
    while ((mapped & 0x80u) != 0u) {
        const u32 shifted = (number + 1u) << 7;
        mapped = u8_at(rt, kTable + u8_at(rt, cursor));
        cursor += 1u;
        number = shifted + (mapped & 0x7Fu);
    }
    put(rt, slot, cursor);
    give(ctx, number);
}

// Builds a 0x40-byte record on the stack from the two tables at 0x08CB4B88 and 0x08CB4BA0, installs it on the object a0
// with 0x08B23928 (0x08CB4BC0) and 0x08B23A70 (the record's first word). Returns a0.
void func_08B1262C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(4u), 0x40u);
    put(rt, frame.at(0u), frame.at(0xCu));
    put(rt, frame.at(8u), 0u);
    put8(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08B1D7F0u, {0x08CB4B88u, 0u});
    call(rt, ctx, 0x08B1CBFCu, {frame.at(0u), given(ctx)});
    call(rt, ctx, 0x08B1D7F0u, {0x08CB4BA0u, 0u});
    call(rt, ctx, 0x08B1CD8Cu, {frame.at(0u), given(ctx)});
    call(rt, ctx, 0x08B23928u, {self, 0x08CB4BC0u});
    call(rt, ctx, 0x08B23A70u, {self, word(rt, frame.at(0u))});
    give(ctx, self);
}

// Takes the handle at owner+0x10 (a1): with none, stores 0x15 at owner+4 and returns -1; otherwise, under the lock at
// 0x08D477F0, releases it through 0x08B2B800 (table 0x08D477D4), hands the object to 0x08B33A24 and, when that answers a
// value, passes it to 0x08B1830C, stores the answer at owner+4 and returns -1; else returns 0.
void func_08B12CA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B104F8u);
    const u32 handle = word(rt, owner + 0x10u);
    s32 result = -1;
    if (handle == 0u) {
        put(rt, owner + 4u, 0x15u);
    } else {
        const u32 object = word(rt, handle);
        call(rt, ctx, 0x08B344E0u, {0x08D477F0u});
        call(rt, ctx, 0x08B2B800u, {0x08D477D4u, handle});
        call(rt, ctx, 0x08B3457Cu, {0x08D477F0u});
        put(rt, owner + 0x10u, 0u);
        const u32 answer = call(rt, ctx, 0x08B33A24u, {object});
        result = 0;
        if (answer != 0u) {
            const u32 stored = call(rt, ctx, 0x08B1830Cu, {answer});
            put(rt, owner + 4u, stored);
            result = -1;
        }
    }
    give(ctx, static_cast<u32>(result));
}

// Looks up the slot of the object at self+0x1E0 under 0x08B344E0 / 0x08B3457C. With 0xB0000 set in 0x08B2DDF4's answer
// the record at self+0x258..0x260 is reset to -1; otherwise 0x08B3412C gives the slot and, when it differs from the stored
// one, the record is rewritten through 0x08B11E3C and (for a positive slot) 0x08B144F0. Returns the slot.
void func_08B14724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = self + 0x1E0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {object});
    const u32 flags = call(rt, ctx, 0x08B2DDF4u, {object});
    u32 slot = 0xFFFFFFFFu;
    if ((flags & 0xB0000u) != 0u) {
        put(rt, self + 0x260u, 0xFFFFFFFFu);
        put8(rt, self + 0x258u, 0u);
        put(rt, self + 0x25Cu, 0xFFFFFFFFu);
    } else {
        slot = call(rt, ctx, 0x08B3412Cu, {object});
        if (slot != word(rt, self + 0x25Cu)) {
            put(rt, self + 0x260u, 0xFFFFFFFFu);
            put(rt, self + 0x25Cu, slot);
            put8(rt, self + 0x258u, 0u);
            call(rt, ctx, 0x08B11E3Cu, {self});
            if (signed_of(slot) > 0) {
                const u32 ok = call(rt, ctx, 0x08B144F0u, {self});
                if (ok != 0u) {
                    put8(rt, self + 0x258u, ok);
                    put(rt, self + 0x260u, slot);
                }
            }
        }
        slot = word(rt, self + 0x260u);
    }
    call(rt, ctx, 0x08B3457Cu, {object});
    give(ctx, slot);
}

// Builds the code for the link at out+8 (a1 is the output record): 0x08B17A98 on the link's owner gives the aux value;
// link+0x7C == 1 builds a mode from link+0x94 and calls 0x08B33C0C(aux, mode, 0x1A4); 0 fills link+0xA8 from the virtual
// +0xAC of self (a0) and gives 0x08B33C0C(aux, 1, 0) or -1. Then 0x08B17AA8 runs, and a non-negative code goes to
// 0x08B1065C(self, out) and out+0x10, else 0x08B1830C(code) lands at out+4. Returns the code.
void func_08B15090(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA0u);
    const u32 link = word(rt, out + 0x8u);
    const u32 link_owner = word(rt, link + 0x50u);
    const u32 kind = word(rt, link + 0x7Cu);
    const u32 aux = call(rt, ctx, 0x08B17A98u, {link_owner});
    s32 code = -1;
    if (kind == 0u) {
        call_virtual(rt, ctx, self, 0xACu, {frame.at(0x40u), self, link});
        for (u32 i = 0u; i < 15u; ++i) put(rt, frame.at(i * 4u), word(rt, frame.at(0x40u + i * 4u)));
        for (u32 i = 0u; i < 15u; ++i) put(rt, link + 0xA8u + i * 4u, word(rt, frame.at(i * 4u)));
        if (word(rt, link + 0xA8u) == 0u) code = static_cast<s32>(call(rt, ctx, 0x08B33C0Cu, {aux, 1u, 0u}));
    } else if (kind == 1u) {
        const u32 flags = word(rt, link + 0x94u);
        u32 mode = (flags & 0x2u) != 0u ? 3u : 2u;
        if ((flags & 0x1u) != 0u) mode |= 0x200u;
        if ((flags & 0x4u) != 0u) mode |= 0x400u;
        if ((flags & 0x8u) != 0u) mode |= 0x100u;
        if ((flags & 0x10u) != 0u) mode |= 0x800u;
        code = static_cast<s32>(call(rt, ctx, 0x08B33C0Cu, {aux, mode, 0x1A4u}));
    }
    call(rt, ctx, 0x08B17AA8u, {link_owner});
    if (code >= 0) {
        call(rt, ctx, 0x08B1065Cu, {self, out});
        put(rt, out + 0x10u, static_cast<u32>(code));
    } else {
        const u32 stored = call(rt, ctx, 0x08B1830Cu, {static_cast<u32>(code)});
        put(rt, out + 0x4u, stored);
    }
    give(ctx, static_cast<u32>(code));
}

// Fills the 0x3C-byte block at sp+0x40 with 0x08B1837C(0x08B17A98(holder->+0x50)), copies it to sp and into the output
// a0, and finishes the handle at holder (a2) with 0x08B17AA8. a1 is passed on to 0x08B0CE58; returns the output.
void func_08B15268(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    const u32 handle = word(rt, holder + 0x50u);
    const u32 passed = call(rt, ctx, 0x08B0CE58u, {out, first, holder});
    const u32 value = call(rt, ctx, 0x08B17A98u, {handle, passed});
    call(rt, ctx, 0x08B1837Cu, {frame.at(0x40u), value});
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(rt, frame.at(offset), word(rt, frame.at(0x40u + offset)));
    for (u32 offset = 0u; offset != 0xCu; offset += 4u) put(rt, frame.at(0x30u + offset), word(rt, frame.at(0x70u + offset)));
    for (u32 row = 0u; row != 0x30u; row += 0x10u) {
        const u32 word0 = word(rt, frame.at(row));
        const u32 word1 = word(rt, frame.at(row + 4u));
        const u32 word2 = word(rt, frame.at(row + 8u));
        const u32 word3 = word(rt, frame.at(row + 0xCu));
        put(rt, out + row, word0);
        put(rt, out + row + 4u, word1);
        put(rt, out + row + 8u, word2);
        put(rt, out + row + 0xCu, word3);
    }
    const u32 tail8 = word(rt, frame.at(0x38u));
    const u32 tail0 = word(rt, frame.at(0x30u));
    const u32 tail4 = word(rt, frame.at(0x34u));
    put(rt, out + 0x38u, tail8);
    put(rt, out + 0x30u, tail0);
    put(rt, out + 0x34u, tail4);
    call(rt, ctx, 0x08B17AA8u, {handle, tail4, out + 0x30u, frame.at(0u) + 0x30u});
    give(ctx, out);
}

// Runs the base constructor 0x08B0C304 on self (a0) and sets its +0x18 vtable word to 0x08B15FC0 and +0x1C to 0.
void func_08B15988(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B0C304u, {self});
    put(rt, self + 0x18u, 0x08B15FC0u);
    put(rt, self + 0x1Cu, 0u);
    give(ctx, 0x08B15FC0u);
}

// Runs 0x08B0DF38 on self (a0), constructs the member at self+0xF8 with 0x08B15988, then tail-calls 0x08B15A6C(self).
void func_08B15A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B0DF38u, {self});
        call(rt, ctx, 0x08B15988u, {self + 0xF8u});
    }
    tail_call(ctx, 0x08B15A6Cu, {self});
}

// Runs 0x08B0E008 on self (a0), writes the vtable 0x08CD9088 at self+0, then tail-calls 0x08B15C30(self+0xF8).
void func_08B15C84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B0E008u, {self});
        put(rt, self, 0x08CD9088u);
    }
    tail_call(ctx, 0x08B15C30u, {self + 0xF8u});
}

} // namespace st_08B11A98
} // namespace gt::game

GT_DECOMP(0x08B11A98u, gt::game::st_08B11A98::func_08B11A98, gt::ReturnKind::Word);
GT_DECOMP(0x08B11F30u, gt::game::st_08B11A98::func_08B11F30, gt::ReturnKind::Word);
GT_DECOMP(0x08B12268u, gt::game::st_08B11A98::func_08B12268, gt::ReturnKind::Word);
GT_DECOMP(0x08B1262Cu, gt::game::st_08B11A98::func_08B1262C, gt::ReturnKind::Word);
GT_DECOMP(0x08B12CA8u, gt::game::st_08B11A98::func_08B12CA8, gt::ReturnKind::Word);
GT_DECOMP(0x08B14724u, gt::game::st_08B11A98::func_08B14724, gt::ReturnKind::Word);
GT_DECOMP(0x08B15090u, gt::game::st_08B11A98::func_08B15090, gt::ReturnKind::Word);
GT_DECOMP(0x08B15268u, gt::game::st_08B11A98::func_08B15268, gt::ReturnKind::Word);
GT_DECOMP(0x08B15988u, gt::game::st_08B11A98::func_08B15988, gt::ReturnKind::Word);
GT_DECOMP(0x08B15A98u, gt::game::st_08B11A98::func_08B15A98, gt::ReturnKind::Word);
GT_DECOMP(0x08B15C84u, gt::game::st_08B11A98::func_08B15C84, gt::ReturnKind::Word);
