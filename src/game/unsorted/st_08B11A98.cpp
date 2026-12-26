// Structured rewrites of functions from 08B11A98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs the constructor helper 0x08B0CE24 on the object a0 and clears its word at +0x3C; v0 keeps what the helper returned.
GT_FUNCTION(0x08B11A98u, func_08B11A98, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B0CE24(game, self);
    put(game, self + 0x3Cu, 0u);
}

// Calls 0x08B33B30 on the object at self+0x1B4 with (a1, a1, 0, 0), then tail-calls 0x08B33E50 on it with the original a2, a3.
GT_FUNCTION(0x08B11F30u, func_08B11F30, Void, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    {
        Frame frame(game, 0x10u);
        func_08B33B30(game, word(game, self + 0x1B4u), first, first, 0u, 0u);
    }
    func_08B33E50(game, word(game, self + 0x1B4u), second, third);
}

// Reads a varint from the byte stream at the word pointed to by a0, stores the new position back, and returns the number.
// Each byte is mapped through the table at 0x08C92BC0; bit 7 of the mapped byte says another digit follows.
GT_FUNCTION(0x08B12268u, func_08B12268, Word, (Game &game, u32 slot)) {
    constexpr u32 kTable = 0x08C92BC0u;
    u32 cursor = word(game, slot);
    u32 mapped = u8_at(game, kTable + u8_at(game, cursor));
    cursor += 1u;
    u32 number = mapped & 0x7Fu;
    while ((mapped & 0x80u) != 0u) {
        const u32 shifted = (number + 1u) << 7;
        mapped = u8_at(game, kTable + u8_at(game, cursor));
        cursor += 1u;
        number = shifted + (mapped & 0x7Fu);
    }
    put(game, slot, cursor);
    return number;
}

// Builds a 0x40-byte record on the stack from the two tables at 0x08CB4B88 and 0x08CB4BA0, installs it on the object a0
// with 0x08B23928 (0x08CB4BC0) and 0x08B23A70 (the record's first word). Returns a0.
GT_FUNCTION(0x08B1262Cu, func_08B1262C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    put(game, frame.at(4u), 0x40u);
    put(game, frame.at(0u), frame.at(0xCu));
    put(game, frame.at(8u), 0u);
    put8(game, frame.at(0xCu), 0u);
    const u32 answer = func_08B1D7F0(game, 0x08CB4B88u, 0u);
    func_08B1CBFC(game, frame.at(0u), answer);
    const u32 answer_2 = func_08B1D7F0(game, 0x08CB4BA0u, 0u);
    func_08B1CD8C(game, frame.at(0u), answer_2);
    func_08B23928(game, self, 0x08CB4BC0u);
    func_08B23A70(game, self, word(game, frame.at(0u)));
    return self;
}

// Takes the handle at owner+0x10 (a1): with none, stores 0x15 at owner+4 and returns -1; otherwise, under the lock at
// 0x08D477F0, releases it through 0x08B2B800 (table 0x08D477D4), hands the object to 0x08B33A24 and, when that answers a
// value, passes it to 0x08B1830C, stores the answer at owner+4 and returns -1; else returns 0.
GT_FUNCTION(0x08B12CA8u, func_08B12CA8, Word, (Game &game, u32 a0, u32 owner)) {
    Frame frame(game, 0x20u);
    func_08B104F8(game, a0, owner);
    const u32 handle = word(game, owner + 0x10u);
    s32 result = -1;
    if (handle == 0u) {
        put(game, owner + 4u, 0x15u);
    } else {
        const u32 object = word(game, handle);
        gt_libc_page_heap_heap_lock(game, 0x08D477F0u);
        func_08B2B800(game, 0x08D477D4u, handle);
        gt_libc_page_heap_heap_unlock(game, 0x08D477F0u);
        put(game, owner + 0x10u, 0u);
        const u32 answer = func_08B33A24(game, object);
        result = 0;
        if (answer != 0u) {
            const u32 stored = func_08B1830C(game, answer);
            put(game, owner + 4u, stored);
            result = -1;
        }
    }
    return static_cast<u32>(result);
}

// Builds the code for the link at out+8 (a1 is the output record): 0x08B17A98 on the link's owner gives the aux value;
// link+0x7C == 1 builds a mode from link+0x94 and calls 0x08B33C0C(aux, mode, 0x1A4); 0 fills link+0xA8 from the virtual
// +0xAC of self (a0) and gives 0x08B33C0C(aux, 1, 0) or -1. Then 0x08B17AA8 runs, and a non-negative code goes to
// 0x08B1065C(self, out) and out+0x10, else 0x08B1830C(code) lands at out+4. Returns the code.
GT_FUNCTION(0x08B15090u, func_08B15090, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0xA0u);
    const u32 link = word(game, out + 0x8u);
    const u32 link_owner = word(game, link + 0x50u);
    const u32 kind = word(game, link + 0x7Cu);
    const u32 aux = func_08B17A98(game, link_owner);
    s32 code = -1;
    if (kind == 0u) {
        call_virtual(game, self, 0xACu, {frame.at(0x40u), self, link});
        for (u32 i = 0u; i < 15u; ++i) put(game, frame.at(i * 4u), word(game, frame.at(0x40u + i * 4u)));
        for (u32 i = 0u; i < 15u; ++i) put(game, link + 0xA8u + i * 4u, word(game, frame.at(i * 4u)));
        if (word(game, link + 0xA8u) == 0u) code = static_cast<s32>(func_08B33C0C(game, aux, 1u, 0u));
    } else if (kind == 1u) {
        const u32 flags = word(game, link + 0x94u);
        u32 mode = (flags & 0x2u) != 0u ? 3u : 2u;
        if ((flags & 0x1u) != 0u) mode |= 0x200u;
        if ((flags & 0x4u) != 0u) mode |= 0x400u;
        if ((flags & 0x8u) != 0u) mode |= 0x100u;
        if ((flags & 0x10u) != 0u) mode |= 0x800u;
        code = static_cast<s32>(func_08B33C0C(game, aux, mode, 0x1A4u));
    }
    func_08B17AA8(game, link_owner);
    if (code >= 0) {
        func_08B1065C(game, self, out);
        put(game, out + 0x10u, static_cast<u32>(code));
    } else {
        const u32 stored = func_08B1830C(game, static_cast<u32>(code));
        put(game, out + 0x4u, stored);
    }
    return static_cast<u32>(code);
}

// Fills the 0x3C-byte block at sp+0x40 with 0x08B1837C(0x08B17A98(holder->+0x50)), copies it to sp and into the output
// a0, and finishes the handle at holder (a2) with 0x08B17AA8. a1 is passed on to 0x08B0CE58; returns the output.
GT_FUNCTION(0x08B15268u, func_08B15268, Word, (Game &game, u32 out, u32 first, u32 holder)) {
    Frame frame(game, 0x90u);
    const u32 handle = word(game, holder + 0x50u);
    func_08B0CE58(game, out);
    const u32 value = func_08B17A98(game, handle);
    func_08B1837C(game, frame.at(0x40u), value);
    for (u32 offset = 0u; offset != 0x30u; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x40u + offset)));
    for (u32 offset = 0u; offset != 0xCu; offset += 4u) put(game, frame.at(0x30u + offset), word(game, frame.at(0x70u + offset)));
    for (u32 row = 0u; row != 0x30u; row += 0x10u) {
        const u32 word0 = word(game, frame.at(row));
        const u32 word1 = word(game, frame.at(row + 4u));
        const u32 word2 = word(game, frame.at(row + 8u));
        const u32 word3 = word(game, frame.at(row + 0xCu));
        put(game, out + row, word0);
        put(game, out + row + 4u, word1);
        put(game, out + row + 8u, word2);
        put(game, out + row + 0xCu, word3);
    }
    const u32 tail8 = word(game, frame.at(0x38u));
    const u32 tail0 = word(game, frame.at(0x30u));
    const u32 tail4 = word(game, frame.at(0x34u));
    put(game, out + 0x38u, tail8);
    put(game, out + 0x30u, tail0);
    put(game, out + 0x34u, tail4);
    func_08B17AA8(game, handle);
    return out;
}

// Runs the base constructor 0x08B0C304 on self (a0) and sets its +0x18 vtable word to 0x08B15FC0 and +0x1C to 0.
GT_FUNCTION(0x08B15988u, func_08B15988, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B0C304(game, self);
    put(game, self + 0x18u, 0x08B15FC0u);
    put(game, self + 0x1Cu, 0u);
    return 0x08B15FC0u;
}

// Runs 0x08B0DF38 on self (a0), constructs the member at self+0xF8 with 0x08B15988, then tail-calls 0x08B15A6C(self).
GT_FUNCTION(0x08B15A98u, func_08B15A98, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B0DF38(game, self);
        func_08B15988(game, self + 0xF8u);
    }
    return func_08B15A6C(game, self);
}

// Runs 0x08B0E008 on self (a0), writes the vtable 0x08CD9088 at self+0, then tail-calls 0x08B15C30(self+0xF8).
GT_FUNCTION(0x08B15C84u, func_08B15C84, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B0E008(game, self);
        put(game, self, 0x08CD9088u);
    }
    func_08B15C30(game, self + 0xF8u);
}

} // namespace gt::game
