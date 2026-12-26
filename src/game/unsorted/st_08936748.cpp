// Structured rewrites of functions from 08936748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// owner (a0), entry arguments a1/a2/a3 and an out slot (t0): builds a record from the owner's +0x2D0 sub-object, feeds it
// to a decoder, and on success hands the decoded value to the caller's out slot; returns that value (0 otherwise).
GT_FUNCTION(0x08936748u, func_08936748, Word, (Game &game, u32 owner, u32 entry_a1, u32 entry_a2, u32 entry_a3, u32 out)) {
    Frame frame(game, 0x240u);
    const u32 sub = owner + 0x2D0u;
    const u32 first = func_0893656C(game, owner, entry_a1, entry_a2, entry_a3);
    const u32 second = func_08936578(game, owner, entry_a1, entry_a2, entry_a3);
    u32 result = 0u;
    if (first == 0x23u) {
        const u32 handle = func_08939920(game, sub, second);
        if (handle != 0xFFFFFFFFu) {
            const u32 buffer = frame.at(0x108u);
            const u32 iterator = frame.at(0x8u);
            const u32 entry = func_08938EF0(game, sub, handle);
            func_08B0CC04(game, buffer);
            func_08B7BB6C(game, iterator, owner + 0xCu);
            func_08B7B9AC(game, iterator, 0x08CA21B8u);
            const u32 status = func_08B0C99C(game, buffer, iterator, 0u, 0u);
            if (static_cast<s32>(status) >= 0) {
                func_08B0C5C0(game, buffer, 0u, word(game, entry + 4u), 0u);
                const u32 value = func_08937AF4(game, word(game, entry + 8u));
                result = value;
                put(game, frame.at(4u), word(game, entry + 8u));
                put(game, frame.at(0u), value);
                func_08B0C650(game, buffer, frame.at(0u));
                func_08B0C778(game, buffer);
                put(game, out, word(game, entry + 8u));
            }
            func_08B0C808(game, buffer);
        }
    }
    return result;
}

// Sets the vtable 0x08CC67C8 at self, destroys the object at self+4 when present, then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08937BB8u, func_08937BB8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 4u);
        put(game, self, 0x08CC67C8u);
        if (member != 0u) func_08938E48(game, member);
    }
    func_08B64654(game, self);
}

// Sets the vtable 0x08CC67D8 at self, destroys the object at self+4 when present, then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08937E78u, func_08937E78, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 4u);
        put(game, self, 0x08CC67D8u);
        if (member != 0u) func_08938E48(game, member);
    }
    func_08B64654(game, self);
}

// Sets the vtable 0x08CC67E8 at self, initialises the member at self+0x28, clears the fields at +4 and +0xC..+0x24 and
// sets +8 to -1; returns -1.
GT_FUNCTION(0x08938554u, func_08938554, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC67E8u);
    func_08939FA4(game, self + 0x28u);
    put(game, self + 8u, 0xFFFFFFFFu);
    put(game, self + 0x24u, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
}

// Sets the vtable 0x08CC67E8 at self, destroys the object at self+4 when present, then tail-calls 0x0893A068(self+0x28).
GT_FUNCTION(0x089385F4u, func_089385F4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 4u);
        put(game, self, 0x08CC67E8u);
        if (member != 0u) func_08938E48(game, member);
    }
    return func_0893A068(game, self + 0x28u);
}

// Sets the vtable 0x08CC67F8 at self, initialises the member at self+0xA0, clears +4, +0x1C and the byte at +0x20, then
// tail-calls 0x08938E50(self).
GT_FUNCTION(0x08938E68u, func_08938E68, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC67F8u);
        func_08939FA4(game, self + 0xA0u);
        put(game, self + 4u, 0u);
        put(game, self + 0x1Cu, 0u);
        put8(game, self + 0x20u, 0u);
    }
    func_08938E50(game, self);
}

// Sets the vtable 0x08CC67F8 at self, initialises the member at self+0xA0, clears +4, +0x1C and the byte at +0x20, then
// tail-calls 0x08938E50(self).
GT_FUNCTION(0x08938EACu, func_08938EAC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC67F8u);
        func_08939FA4(game, self + 0xA0u);
        put(game, self + 4u, 0u);
        put(game, self + 0x1Cu, 0u);
        put8(game, self + 0x20u, 0u);
    }
    func_08938E50(game, self);
}

// Sets the vtable 0x08CC67F8 at self, calls 0x08938F18(self), 0x08938F50(self) and 0x0893A068(self+0xA0), then
// tail-calls 0x08B64654(self).
GT_FUNCTION(0x08938F88u, func_08938F88, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC67F8u);
        func_08938F18(game, self);
        func_08938F50(game, self);
        func_0893A068(game, self + 0xA0u);
    }
    func_08B64654(game, self);
}

// self (a0), index (a1): when the info word at self+4 has kind 1 at +8, returns the second word of entry index in the
// table at self+8; otherwise returns the word at +4 of the entry 0x08938EF0(self, index) gives.
GT_FUNCTION(0x08939898u, func_08939898, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 info = word(game, self + 4u);
    const u32 kind = word(game, info + 8u);
    if (kind != 1u) {
        const u32 entry = func_08938EF0(game, self, index);
        return word(game, entry + 4u);
    } else {
        return word(game, word(game, self + 8u) + index * 8u + 4u);
    }
}

// self (a0), index (a1): when the info word at self+4 has kind 1 at +8, returns the first word of entry index in the
// table at self+8; otherwise returns the word at +0 of the entry 0x08938EF0(self, index) gives.
GT_FUNCTION(0x089398DCu, func_089398DC, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 info = word(game, self + 4u);
    const u32 kind = word(game, info + 8u);
    if (kind != 1u) {
        const u32 entry = func_08938EF0(game, self, index);
        return word(game, entry);
    } else {
        return word(game, word(game, self + 8u) + index * 8u);
    }
}

// owner (a0), level (a1), scale (a2), x (a3), y (t0): stores 1.0 into *scale and the owner's +0x748/+0x749 bytes into *x/*y
// when present, scales the +0x740 float by the table 0x08CF2990's +0x78 (resetting it in state 2), writes the level
// 0/1/2 into *level, and returns the scaled float in f0.
GT_FUNCTION(0x0893AE60u, func_0893AE60, Float, (Game &game, u32 a0, u32 level, u32 scale, u32 x, u32 y)) {
    const u32 owner = word(game, a0 + 8u);
    if (scale != 0u) put_float(game, scale, 1.0f);
    if (x != 0u) put(game, x, static_cast<u32>(s8_at(game, owner + 0x748u)));
    if (y != 0u) put(game, y, static_cast<u32>(s8_at(game, owner + 0x749u)));
    constexpr u32 kTable = 0x08CF2990u;
    const float value = psp_mul(float_at(game, owner + 0x740u), float_at(game, kTable + 0x78u));
    if (s8_at(game, owner + 0x748u) == 2) put(game, owner + 0x740u, 0u);
    if (level != 0u) {
        u32 result = 0u;
        if (float_at(game, kTable + 0x80u) < value) result = 2u;
        else if (float_at(game, kTable + 0x7Cu) < value) result = 1u;
        put(game, level, result);
    }
    return value;
}

} // namespace gt::game
