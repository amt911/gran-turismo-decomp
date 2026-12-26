// Structured rewrites of functions from 089557FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If 0x089557AC(object) succeeds, returns the signed half at word(object + 8) + 0x74C; 0 otherwise.
GT_FUNCTION(0x089557FCu, func_089557FC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, object + 8u);  // loaded in the call's delay slot, before 0x089557AC
    const u32 found = func_089557AC(game, object);
    u32 value = 0u;
    if (found != 0u) value = static_cast<u32>(s16_at(game, inner + 0x74Cu));
    return value;
}

// For i = 0..3 calls 0x08955300(object, i) and stores the float argument at result + 0x84.
GT_FUNCTION(0x08956758u, func_08956758, Void, (Game &game, u32 object, float value)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 result = func_08955300(game, object, i);
        put_float(game, result + 0x84u, value);
    }
}

// Calls 0x08959180(a0, a1, a2, a3, t0) for a record; when the record's +0xA4 flag is set, stores (record[0x38] - record[0]) / 3
// (signed) at a2, the flag at a3, record[0xA8] at t0 and returns 1; otherwise returns 0.
GT_FUNCTION(0x089592BCu, func_089592BC, Word, (Game &game, u32 a0, u32 a1, u32 outQuotient, u32 outFlag, u32 outExtra)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08959180(game, a0, a1);
    const u32 flag = word(game, record + 0xA4u);
    u32 found = 0u;
    if (flag != 0u) {
        const s32 span = s32_at(game, record + 0x38u) - s32_at(game, record);
        put(game, outQuotient, static_cast<u32>(span / 3));
        put(game, outFlag, flag);
        put(game, outExtra, word(game, record + 0xA8u));
        found = 1u;
    }
    return found;
}

// If 0x0895B59C(object) succeeds and the flag word at 0x08CF35DC is set, stores the float at word(object + 8) + 0x780
// at *out and returns 1; otherwise 0.
GT_FUNCTION(0x0895B5B0u, func_0895B5B0, Word, (Game &game, u32 object, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 called_ok = func_0895B59C(game, object);
    u32 result = 0u;
    if (called_ok != 0u && word(game, 0x08CF35DCu) != 0u) {
        const float value = float_at(game, word(game, object + 8u) + 0x780u);
        put_float(game, out, value);
        result = 1u;
    }
    return result;
}

// If 0x0895B59C(object) succeeds and the flag word at 0x08CF35CC is set, stores the float at word(object + 8) + 0x77C
// at *out and returns 1; otherwise 0.
GT_FUNCTION(0x0895B60Cu, func_0895B60C, Word, (Game &game, u32 object, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 called_ok = func_0895B59C(game, object);
    u32 result = 0u;
    if (called_ok != 0u && word(game, 0x08CF35CCu) != 0u) {
        const float value = float_at(game, word(game, object + 8u) + 0x77Cu);
        put_float(game, out, value);
        result = 1u;
    }
    return result;
}

// If the world is ready (0x0895B59C, flag at 0x08CF35A0), the car state at word(object + 8) is not mode 2, not flagged
// at +0xE, not at full grip (+0x564 == 1.0f) and has a slip record at +0x778: stores the record's +0xC and +0x10
// floats at a and b, the world's +0x24 and +0x28 words at c and d, and returns 1; otherwise 0.
GT_FUNCTION(0x0895B668u, func_0895B668, Word, (Game &game, u32 object, u32 outA, u32 outB, u32 outC, u32 outD)) {
    Frame frame(game, 0x20u);
    const u32 ready = func_0895B59C(game, object);
    u32 result = 0u;
    if (ready != 0u && word(game, 0x08CF35A0u) != 0u) {
        const u32 state = word(game, object + 8u);
        if (s8_at(game, state + 3u) != 2 && u8_at(game, state + 0xEu) == 0u && float_at(game, state + 0x564u) != 1.0f &&
            word(game, state + 0x778u) != 0u) {
            const u32 slip = state + 0x778u;
            const float first = float_at(game, slip + 0xCu);
            const float second = float_at(game, slip + 0x10u);
            put_float(game, outA, first);
            put_float(game, outB, second);
            put(game, outC, word(game, 0x08CF35A0u + 0x24u));
            put(game, outD, word(game, 0x08CF35A0u + 0x28u));
            result = 1u;
        }
    }
    return result;
}

// Evaluates the curve at a0 (kind at +0: 1 quadratic, 2 a curve through 0x08B49D7C, 3 an eighth power, else the identity)
// at |x| for float argument x, mirrored for a negative x; stores the slope at *a1 when a1 is non-zero; returns f0.
GT_FUNCTION(0x08960BE8u, func_08960BE8, Float, (Game &game, u32 curve, u32 slope_out, float x)) {
    Frame frame(game, 0x20u);
    const float magnitude = x < 0.0f ? -x : x;
    float value;
    switch (word(game, curve)) {
    case 1u: {
        const float centre = float_at(game, curve + 4u);
        const float scale = float_at(game, curve + 0xCu);
        const float offset = float_at(game, curve + 8u);
        const float delta = magnitude - centre;
        value = psp_mul(delta, psp_mul(delta, scale)) + offset;
        if (slope_out != 0u) put_float(game, slope_out, psp_mul(delta, scale + scale));
        break;
    }
    case 2u: {
        const float shaped = func_08B49D7C(game, magnitude - float_at(game, curve + 4u));
        const float scale = float_at(game, curve + 0xCu);
        const float offset = float_at(game, curve + 8u);
        value = psp_mul(shaped, scale) + offset;
        if (slope_out != 0u) {
            const float divisor = shaped < float_of(0x3C23D70Au) ? float_of(0x3CA3D70Au) : shaped + shaped;
            put_float(game, slope_out, scale / divisor);
        }
        break;
    }
    case 3u: {
        const float scale = float_at(game, curve + 0xCu);
        const float offset = float_at(game, curve + 8u);
        const float square = psp_mul(magnitude, magnitude);
        const float fourth = psp_mul(square, square);
        const float cube = psp_mul(magnitude, square);
        value = psp_mul(fourth, psp_mul(fourth, scale)) + psp_mul(magnitude, offset);
        if (slope_out != 0u)
            put_float(game, slope_out, offset + psp_mul(cube, psp_mul(fourth, psp_mul(scale, float_of(0x41000000u)))));
        break;
    }
    default:
        value = magnitude;
        if (slope_out != 0u) put_float(game, slope_out, 1.0f);
        break;
    }
    if (x < 0.0f) value = -value;
    return value;
}

// For every node before the sentinel a0, calls the virtual +0x10 of the object at node + 8 with the object, then calls
// 0x08BBC0A0(sentinel) and makes the sentinel an empty list.
GT_FUNCTION(0x08961310u, func_08961310, Void, (Game &game, u32 sentinel)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, sentinel);
    while (node != sentinel) {
        const u32 object = word(game, node + 8u);
        call_virtual(game, object, 0x10u, {object});
        node = word(game, node);
    }
      // the sentinel: an empty list's 0x08BBC0A0 leaves it
    func_08BBC0A0(game, sentinel);
    put(game, sentinel + 4u, sentinel);
    put(game, sentinel, sentinel);
}

} // namespace gt::game
