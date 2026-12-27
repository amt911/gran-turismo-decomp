// Structured rewrites of functions from 08B4BB74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// out (a0, 12 bytes): writes the unit quaternion (0, 0, 0, 1) if the length of the 3-float vector a1 is below 1e-6,
// else 0x08B4A5E8 scales the vector into the frame by 1 / length and 0x08B4BB00 writes out from it.
GT_FUNCTION(0x08B4BB74u, func_08B4BB74, Void, (Game &game, Ptr<Vector4> out, Ptr<Vector3> vector)) {
    Frame frame(game, 0x30u);
    const float length = std::sqrt(func_08B4A720(game, vector));
    if (length < float_of(0x358637BEu)) {
        out->w = 1.0f;
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    } else {
        const float scale = 1.0f / length;
        put_float(game, frame.at(0u), vector->x);
        put_float(game, frame.at(4u), vector->y);
        put_float(game, frame.at(8u), vector->z);
        func_08B4A5E8(game, frame.at(0u), scale);
        func_08B4BB00(game, out, frame.at(0u), length);
    }
}

// self (a0), a1, a2: stores the vtable 0x08CDAC58 at self+0, func_08B51508(self) at self+0x14, allocates a 0x28-byte
// block (0x08B62344) kept at self+0xC20 and filled by 0x08B52238(block, a1, a2, first); zeros self+4/+8/+0xC.
GT_FUNCTION(0x08B515FCu, func_08B515FC, Void, (Game &game, Ptr<Object_08B51508> self, Ptr<u16> second, u32 third)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CDAC58u;
    const u32 first = func_08B51508(game, self, second);
    self->f14 = first;
    const Ptr<Object_08B51EE8> block = static_cast<u32>(func_08B62344(game, 0x28u));
    func_08B52238(game, block, pointer_cast<Object_08B52208_1>(second), third, first);
    self->fC20 = block;
    self->fC = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
}

// phase (a0) and priority (a1): if priority is 0xFFFF, phase 1 tail-calls 0x08B5BB0C and phase 0 tail-calls 0x08B5B714
// with the object 0x08D695A8; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B51898u, func_08B51898, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08B5BB0C(game);
        return 0xFFFFu;
    }
    if (phase != 0u) return 0xFFFFu;
    if (priority == 0xFFFFu) return func_08B5B714(game);
    return 0xFFFFu;
}

// Calls 0x08B51EE8 on a0: a nonzero result returns a0 + 4; a zero one sets byte +0x24 to 1 and returns 0.
GT_FUNCTION(0x08B51F38u, func_08B51F38, Word, (Game &game, Ptr<Object_08B51EE8> object)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08B51EE8(game, object);
    if (result == 0u) {
        object->f24 = 1u;
        return 0u;
    }
    return object + 4u;
}

} // namespace gt::game
