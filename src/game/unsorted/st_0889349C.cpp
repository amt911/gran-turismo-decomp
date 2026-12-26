// Structured rewrites of functions from 0889349C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls the function pointer stored at self + 0x30 with the word at self + 0x34 as its only argument; v0 is 0 when there is none.
GT_FUNCTION(0x0889349Cu, func_0889349C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 method = word(game, self + 0x30u);
    if (method == 0u) {
        return 0u;
    }
    low_word_before(game, 0u);
    return call_address(game, method, {word(game, self + 0x34u), a1}).v0;
}

// Returns word(rt, self) + (signed byte at word(rt, self)) * 0x26D0 + 0xFD8.
GT_FUNCTION(0x08893768u, func_08893768, Word, (Game &game, u32 a0)) {
    const u32 base = word(game, a0);
    const s32 index = s8_at(game, base);
    return static_cast<u32>(static_cast<s32>(base) + index * 0x26D0 + 0xFD8);
}

// Copies the 64-bit value at self + 0x54 into a stack temporary and calls 0x088B160C with its address.
GT_FUNCTION(0x0889496Cu, func_0889496C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 low = word(game, self + 0x54u);
    const u32 high = word(game, self + 0x58u);
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    return func_088B160C(game, frame.at(0u), a1);
}

// Byte-swaps the word value and stores it at +0x18 of the object at *holder after 0x08894B60 ran on it; nothing when *holder is null.
GT_FUNCTION(0x08894E8Cu, func_08894E8C, Word, (Game &game, u32 holder, u32 value)) {
    u32 returned = 0u;
    Frame frame(game, 0x10u);
    const u32 swapped = __builtin_bswap32(value);
    const u32 object = word(game, holder);
    returned = object;
    if (object != 0u) {
        const u32 result = func_08894B60(game, object); returned = result;
        put(game, result + 0x18u, swapped);
    }
    return returned;
}

// Checks the byte-swapped magic 0x4D4E504C and the word 0x64 after it at the pointer from 0x08894B68; returns 1 when both match.
GT_FUNCTION(0x08895580u, func_08895580, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 p = func_08894B68(game, a0);
    u32 result = 0u;
    if (__builtin_bswap32(word(game, p)) == 0x4D4E504Cu) {
        if (__builtin_bswap32(word(game, p + 4u)) == 0x64u) result = 1u;
    }
    return result;
}

// Sets byte +0xF0 to 1 and clears word +0xF4, then tail-calls 0x08895BFC (state +0xEC is zero) or 0x08894E24 (nonzero) with self + 0xB4.
GT_FUNCTION(0x088963C4u, func_088963C4, Void, (Game &game, u32 self)) {
    const u32 state = word(game, self + 0xECu);
    put8(game, self + 0xF0u, 1u);
    put(game, self + 0xF4u, 0u);
    call_address(game, state != 0u ? 0x08894E24u : 0x08895BFCu, {self + 0xB4u});
}

// Copies the 64-bit value at self + 0x58 into a stack temporary and calls 0x088B160C with its address.
GT_FUNCTION(0x0889658Cu, func_0889658C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 low = word(game, self + 0x58u);
    const u32 high = word(game, self + 0x5Cu);
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    return func_088B160C(game, frame.at(0u), a1);
}

// Clamps value to 0..0x64 (negative values become 0, values >= 0x65 become 0x64) and stores clamped + 1 as a byte at word(self) + 0xAD.
GT_FUNCTION(0x088970ECu, func_088970EC, Void, (Game &game, u32 a0, s32 value)) {
    u32 clamped = 0x64u;
    if (value < 0x65) {
        clamped = value < 0 ? 0u : static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
    }
    const u32 target = word(game, a0);
    put8(game, target + 0xADu, clamped + 1u);
}

// Sets this->vtable = 0x08CC20A8, calls virtual +4 on the objects at +0x38 and +0x30 and clears both fields, then tail-calls 0x088F897C(this).
GT_FUNCTION(0x0889836Cu, func_0889836C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0x38u);
        put(game, self, 0x08CC20A8u);
        if (first != 0u) call_virtual(game, first, 4u, {first});
        const u32 second = word(game, self + 0x30u);
        put(game, self + 0x38u, 0u);
        if (second != 0u) call_virtual(game, second, 4u, {second});
        put(game, self + 0x30u, 0u);
    }
    return func_088F897C(game, self);
}

// Calls 0x088F9190(this, _, x), then tail-calls virtual +0x24 of the object at this + 0x40 with (object, x); returns nothing when that is null.
GT_FUNCTION(0x08898804u, func_08898804, Void, (Game &game, u32 self, u32 a1, u32 x, u32 a3, u32 a4, u32 a5)) {
    {
        Frame frame(game, 0x10u);
        func_088F9190(game, self, a1, x, a3, a4, a5);
    }
    const u32 object = word(game, self + 0x40u);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 0x24u), {object, x});
}

} // namespace gt::game
