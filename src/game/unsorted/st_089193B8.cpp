// Structured rewrites of functions from 089193B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets the camera object `self` (a0): vtable 0x08CC5AE8, destroys the member at +0x204 (virtual +4) and clears it,
// writes 0x08CC6130 to +0x20C and ten spring slots, then tail-calls 0x08925FF8(self) with 0x08CC6130 in v0.
GT_FUNCTION(0x0891A344u, func_0891A344, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(game, self, 0x08CC5AE8u);
        const u32 member = word(game, self + 0x204u);
        if (member != 0u) {
            call_virtual(game, member, 4u, {member});
            put(game, self + 0x204u, 0u);
        }
        put(game, self + 0x20Cu, 0x08CC6130u);
        for (const u32 offset : {0x3CCu, 0x3A0u, 0x374u, 0x348u, 0x31Cu, 0x2F0u, 0x2C4u, 0x294u, 0x268u, 0x238u}) {
            put(game, self + offset, 0x08CC6130u);
        }
    }
    return func_08925FF8(game, self);
}

// Blends two rows of 7 floats (a2 = a, a3 = b) by `scale` (f12) into `out` (a0): out[i] = a[i] + (b[i] - a[i]) * scale
// for i = 0..6. Returns `out` in v0.
GT_FUNCTION(0x0891C7C4u, func_0891C7C4, Void, (Game &game, u32 out, u32, u32 first, u32 second, float scale)) {
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        const float start_lo = float_at(game, first + offset);
        const float lo = start_lo + scale * (float_at(game, second + offset) - start_lo);
        put_float(game, out + offset, lo);
        const float start_hi = float_at(game, first + offset + 0xCu);
        const float hi = start_hi + scale * (float_at(game, second + offset + 0xCu) - start_hi);
        put_float(game, out + offset + 0xCu, hi);
    }
    const float start6 = float_at(game, first + 0x18u);
    const float out6 = start6 + scale * (float_at(game, second + 0x18u) - start6);
    put_float(game, out + 0x18u, out6);
}

// Calls virtual slot 0x44 of `self` (a0) and resets its three float fields at +0x200 / +0x20C / +0x218 to -90, 360
// and 10 with zero words before each and at +0x1F8 / +0x204 / +0x210 / +0x238 / +0x23C. Leaves self+0x1F8 in v0.
GT_FUNCTION(0x0891C8A4u, func_0891C8A4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call_virtual(game, self, 0x44u, {self});
    put_float(game, self + 0x200u, -90.0f);
    put(game, self + 0x1FCu, 0u);
    put_float(game, self + 0x20Cu, 360.0f);
    put(game, self + 0x208u, 0u);
    put_float(game, self + 0x218u, 10.0f);
    put(game, self + 0x214u, 0u);
    put(game, self + 0x1F8u, 0u);
    put(game, self + 0x204u, 0u);
    put(game, self + 0x23Cu, 0u);
    put(game, self + 0x210u, 0u);
    put(game, self + 0x238u, 0u);
    return self + 0x1F8u;
}

// Tail-calls 0x0891CA34 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x0891E04Cu, func_0891E04C, Word, (Game &game)) {
    return func_0891CA34(game, 1u, 0xFFFFu);
}

// Reads the entry at a0 and returns 1 when its word at +0x1FC is below 0x12 and bit (value & 31) of 0x3C198 is set,
// otherwise 0.
GT_FUNCTION(0x0891FF94u, func_0891FF94, Word, (Game &game, u32 entry)) {
    const u32 value = word(game, entry + 0x1FCu);
    const u32 mask = (1u << (value & 31u)) & 0x3C198u;
    if (value < 0x12u && mask != 0u) {
        return 0u;
    }
    return 1u;
}

} // namespace gt::game
