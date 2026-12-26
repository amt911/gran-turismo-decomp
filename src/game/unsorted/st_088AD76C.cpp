// Structured rewrites of functions from 088AD76C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Rebuilds the object's eight box corners (0x44-byte elements at +0x60) and edge records (0x28 bytes at +0x280) from the
// values at +0x41C..+0x428, stores the largest corner distance at +0x3C4, then continues in 0x088AB45C. Argument: the object.
GT_FUNCTION(0x088AD76Cu, func_088AD76C, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x40u);
        const float a = float_at(game, object + 0x41Cu);
        const float b = float_at(game, object + 0x428u);
        const float c = float_at(game, object + 0x420u);
        const float half_d = float_at(game, object + 0x424u) * 0.5f;
        const float cb = b * c;
        const float ab = a * b;
        put_float(game, object + 0x68u, a - ab);
        put_float(game, object + 0xA8u, half_d - ab);
        put_float(game, object + 0xACu, a);
        put_float(game, object + 0xECu, ab - half_d);
        put_float(game, object + 0xF0u, a);
        put_float(game, object + 0x134u, a - ab);
        put_float(game, object + 0x174u, -half_d);
        put_float(game, object + 0x178u, cb - c);
        put_float(game, object + 0x1B8u, cb - half_d);
        put_float(game, object + 0x1BCu, -c);
        put_float(game, object + 0x1FCu, half_d - cb);
        put_float(game, object + 0x200u, -c);
        put_float(game, object + 0x240u, half_d);
        put_float(game, object + 0x244u, cb - c);
        put_float(game, object + 0x64u, half_d);
        put_float(game, object + 0x130u, -half_d);
        float largest = 0.0f;
        for (u32 index = 0u; index < 8u; ++index) {
            const u32 element = object + 0x60u + index * 0x44u;
            const u32 record = object + 0x280u + index * 0x28u;
            const u32 next = object + 0x60u + ((index + 1u) & 7u) * 0x44u;
            const float y = float_at(game, element + 8u);
            const float x = float_at(game, element + 4u);
            put_float(game, element + 0x10u, y);
            put_float(game, element + 0x0Cu, x);
            const float length_squared = func_08B4A708(game, element + 0x0Cu);
            func_08B4A560(game, element + 0x0Cu, 1.0f / std::sqrt(length_squared));
            put(game, element + 0x44u, 0xFFFFFFFFu);
            put(game, element + 0x24u, 0u);
            put(game, element + 0x38u, 0u);
            put(game, element + 0x40u, 0u);
            put8(game, element + 0x3Cu, 0u);
            put8(game, record + 0x20u, 0u);
            put(game, record + 4u, word(game, element + 4u));
            put(game, record + 8u, word(game, element + 8u));
            put(game, record + 0x0Cu, word(game, next + 4u));
            put(game, record + 0x10u, word(game, next + 8u));
            const float dx = float_at(game, next + 4u) - float_at(game, element + 4u);
            const float dy = float_at(game, next + 8u) - float_at(game, element + 8u);
            put_float(game, record + 0x14u, dy);
            put_float(game, record + 0x18u, -dx);
            const float edge_squared = func_08B4A708(game, record + 0x14u);
            func_08B4A560(game, record + 0x14u, 1.0f / std::sqrt(edge_squared));
            const float cross = psp_mul(-float_at(game, record + 0x14u), float_at(game, element + 4u)) -
                                psp_mul(float_at(game, record + 0x18u), float_at(game, element + 8u));
            put_float(game, record + 0x1Cu, cross);
            const float side = func_08B4A708(game, element + 4u);
            if (largest < side) largest = side;
        }
        put8(game, object + 0x43Eu, 1u);
        put8(game, object + 0x438u, 0u);
        put_float(game, object + 0x3C4u, std::sqrt(largest));
    }
    func_088AB45C(game, object);
}

// Scales the source vector at word(a1) into self: +0x4C = 0.5 * (+8), +0x50 = 0.9 * (+0xC), +0x54 = (+0),
// +0x58 = 0.5 * (+8), +0x5C = 0.1 * (+0xC), +0x60 = (+4). Then tail-calls 0x088B5534(self, a1).
GT_FUNCTION(0x088B55ECu, func_088B55EC, Void, (Game &game, u32 self, u32 source_slot)) {
    const u32 source = word(game, source_slot);
    put_float(game, self + 0x4Cu, float_at(game, source + 0x8u) * 0.5f);
    put_float(game, self + 0x50u, float_at(game, source + 0xCu) * 0.9f);
    put_float(game, self + 0x54u, float_at(game, source + 0x0u));
    put_float(game, self + 0x58u, float_at(game, source + 0x8u) * 0.5f);
    put_float(game, self + 0x5Cu, float_at(game, source + 0xCu) * 0.1f);
    put_float(game, self + 0x60u, float_at(game, source + 0x4u));
    func_088B5534(game, self, source_slot);
}

} // namespace gt::game
