// Structured rewrites of functions from 088A1940 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x0894DAD0 with the object stored at this+0x54 and the second argument (a2) as the new a1.
GT_FUNCTION(0x088A1940u, func_088A1940, Word, (Game &game, u32 a0, u32, u32 a2)) {
    const u32 object = word(game, a0 + 0x54u);
    return func_0894DAD0(game, object, a2);
}

// Tail call to 0x088A258C with the object stored at this+0x3C and a2 cleared to 0.
GT_FUNCTION(0x088A26D4u, func_088A26D4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x3Cu);
    return func_088A258C(game, object, a1, 0u);
}

// Calls 0x088A26E0 with this, a1 and a pointer to a small struct on the stack: a2 (count?) at +4, zero bytes at +8/+9 and 0 at +0.
GT_FUNCTION(0x088A2898u, func_088A2898, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(4u), a2);
    put8(game, frame.at(8u), 0u);
    put8(game, frame.at(9u), 0u);
    const u32 record = frame.at(0u);
    put(game, record, 0u);
    return func_088A26E0(game, a0, a1, record);
}

// Returns 0x088AB5B4(this+0x1E4, other+0x1E4) when this+0x1E4 is set (the other value is 0 if a1 is null), otherwise 0.
GT_FUNCTION(0x088A36C0u, func_088A36C0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 mine = word(game, a0 + 0x1E4u);
    u32 result = 0u;
    if (mine != 0u) {
        const u32 other = a1 != 0u ? word(game, a1 + 0x1E4u) : 0u;
        result = func_088AB5B4(game, mine, other);
    }
    return result;
}

// Resets the part at this+0x270 (0x088AB024, 0x088AA698), clears this+0x18 and returns 1.
GT_FUNCTION(0x088A3750u, func_088A3750, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
    const u32 part = self + 0x270u;
    func_088AB024(game, part);
    func_088AA698(game, part);
    put(game, self + 0x18u, 0u);
    return 1u;
}

// Returns the float from the object at this+0x18 via 0x08945F2C, or -1.0f when there is none.
GT_FUNCTION(0x088A3B60u, func_088A3B60, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x18u);
    if (object != 0u) return func_08945F2C(game, object, a1);
    return -1.0f;
}

// Forwards to 0x089444F8(object at this+0x18, a1, a2, a3) when it exists; otherwise stores 0 at *a2 and *a3 and returns 0.
GT_FUNCTION(0x088A3BACu, func_088A3BAC, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 object = word(game, a0 + 0x18u);
    if (object != 0u) {
        return func_089444F8(game, object, a1, a2, a3);
    }
    put(game, a3, 0u);
    put(game, a2, 0u);
    return 0u;
}

// Returns the sign bit of the signed byte at +0x2F of 0x0893C780(object at this+0x18), or 0 when there is no object.
GT_FUNCTION(0x088A3E80u, func_088A3E80, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 member = word(game, a0 + 0x18u);
    u32 result = 0u;
    if (member != 0u) {
        const u32 object = func_0893C780(game, member, a1);
        result = static_cast<u32>(s8_at(game, object + 0x2Fu)) >> 31;
    }
    return result;
}

} // namespace gt::game
