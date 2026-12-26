// Structured rewrites of functions from 08B4C030 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B4C030 {

using namespace gt::game::structured;

namespace {

// Copies the three words of a vector, one after the other.
static void copy_vector_643(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}
// Copies the four words of a quaternion, one after the other.
static void copy_quad_643(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

} // namespace st_08B4C030
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B4C030;

// Has 0x08B4BFE0 fill a local at the bottom of the frame and passes it to 0x08B4B6B0, with the object as source and destination.
GT_FUNCTION(0x08B4C030u, func_08B4C030, Void, (Game &game, u32 object, float f0)) {
    Frame frame(game, 0x20u);
    func_08B4BFE0(game, frame.at(0u), f0);
    func_08B4B6B0(game, object, object, frame.at(0u));
}

// Has 0x08B4E734 fill the object from the second argument, then ends in 0x08B4DFF4 on the object.
GT_FUNCTION(0x08B4E758u, func_08B4E758, Void, (Game &game, u32 object, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08B4E734(game, object, a1);
    }
    func_08B4DFF4(game, object);
}

// Blends two four-word values (a1, a2) into a0 by the weight f12: a plain copy at 0 or 1, else both are scaled
// (0x08B4A6A0, by 1 - weight and by weight) in frame copies and combined by 0x08B4A890.
GT_FUNCTION(0x08B4FA78u, func_08B4FA78, Void, (Game &game, u32 result, u32 first, u32 second, float weight)) {
    Frame frame(game, 0x50u);
    if (weight == 0.0f) {
        copy_quad_643(game, result, first);
        return;
    }
    if (weight == 1.0f) {
        copy_quad_643(game, result, second);
        return;
    }
    const u32 scaled_first = frame.at(0x10u);
    const u32 scaled_second = frame.at(0u);
    const u32 sum = frame.at(0x20u);
    copy_quad_643(game, scaled_first, first);
    func_08B4A6A0(game, scaled_first, 1.0f - weight);
    copy_quad_643(game, scaled_second, second);
    func_08B4A6A0(game, scaled_second, weight);
    copy_quad_643(game, sum, scaled_first);
    func_08B4A890(game, sum, sum, scaled_second);
    const u32 x = word(game, sum), y = word(game, sum + 4u), z = word(game, sum + 8u), w = word(game, sum + 0xCu);
    put(game, result + 4u, y);
    put(game, result, x);
    put(game, result + 0xCu, w);
    put(game, result + 8u, z);
}

// Blends into the quaternion a0 (0x08B4FA78, same arguments) and normalises it; one of zero length becomes (0, 0, 0, 1).
GT_FUNCTION(0x08B4FBBCu, func_08B4FBBC, Void, (Game &game, u32 object, u32 a1, u32 a2, float f0)) {
    float inverse_length;
    {
        Frame frame(game, 0x10u);
        func_08B4FA78(game, object, a1, a2, f0);
        const float length_squared = func_08B4A744(game, object);
        if (length_squared == 0.0f) {
            put_float(game, object + 0xCu, 1.0f);
            put_float(game, object + 8u, 0.0f);
            put_float(game, object, 0.0f);
            put_float(game, object + 4u, 0.0f);
            return;
        }
        inverse_length = 1.0f / std::sqrt(length_squared);
    }
    func_08B4A6A0(game, object, inverse_length);
}

// Builds into a0 the rotation given by the vectors a1, a2, a3, t0: it aligns by the normalised crosses a1 x a2 and a3 x t0,
// then 0x08B4BCC0 turns about the second cross by the angle left to a3, times f12.
GT_FUNCTION(0x08B50174u, func_08B50174, Void, (Game &game, u32 result, u32 first, u32 second, u32 third, u32 fourth, float scale)) {
    Frame frame(game, 0x70u);
    const u32 normal = frame.at(0u);
    const u32 axis = frame.at(0xCu);
    const u32 other = frame.at(0x18u);
    const u32 turned = frame.at(0x24u);
    const u32 scratch = frame.at(0x30u);
    func_08B4A9D0(game, scratch, first, second);
    copy_vector_643(game, normal, scratch);
    func_08B4A9D0(game, scratch, third, fourth);
    copy_vector_643(game, axis, scratch);
    const float normal_length = std::sqrt(func_08B4A720(game, normal));
    func_08B4A5E8(game, normal, 1.0f / normal_length);
    const float axis_length = std::sqrt(func_08B4A720(game, axis));
    func_08B4A5E8(game, axis, 1.0f / axis_length);
    if (-0.5f < func_08B4A9A0(game, normal, axis)) {
        func_08B4FE74(game, result, normal, axis);
    } else {
        func_08B4BB00(game, result, first, float_of(0x3FC90FDBu));  // pi / 2
        func_08B4BA68(game, result, other, normal);
        func_08B4FE74(game, scratch, other, axis);
        func_08B4B864(game, result, scratch);
    }
    func_08B4BA68(game, result, turned, first);
    float cosine = func_08B4A9A0(game, turned, third);
    if (cosine < -1.0f) cosine = -1.0f;
    else if (!(cosine < 1.0f)) cosine = 1.0f;  // NaN too
    float angle = func_08B49F3C(game, cosine);
    func_08B4A9D0(game, scratch, turned, third);
    copy_vector_643(game, other, scratch);
    if (func_08B4A9A0(game, axis, other) < 0.0f) angle = float_of(0x40C90FDBu) - angle;  // 2 pi - angle
    func_08B4BCC0(game, result, axis, psp_mul(angle, scale));
}

// Destructor: puts back the class's table and ends in virtual +4 of the object held at +0xC20, if there is one.
GT_FUNCTION(0x08B5168Cu, func_08B5168C, Word, (Game &game, u32 object)) {
    const u32 held = word(game, object + 0xC20u);
    put(game, object, 0x08CDAC58u);
    if (held == 0u) {
        return 0x08CDAC58u;
    }
    const u32 table = word(game, held);
    low_word_before(game, table);
    return call_address(game, word(game, table + 4u), {held, held}).v0;
}

// Sets four fields of the object a0: +0xC from the fifth argument, +0x10, +4 and +8 from a1, a2 and a3.
GT_FUNCTION(0x08B51740u, func_08B51740, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4)) {
    put(game, object + 0xCu, a4);
    put(game, object + 0x10u, a1);
    put(game, object + 4u, a2);
    put(game, object + 8u, a3);
}

// Calls 0x08B520F8 with the signed byte a1 until it succeeds (returns 1); gives up with 0 when 0x08B51F74 answers nonzero.
GT_FUNCTION(0x08B52148u, func_08B52148, Word, (Game &game, u32 object, u32 a1)) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
    Frame frame(game, 0x10u);
    while (func_08B520F8(game, object, value) == 0u) {
        if (func_08B51F74(game, object) != 0u) {
            return 0u;
        }
    }
    return 1u;
}

// Steps through the entries of 0x08B51F38, storing at a1 each one's signed byte +4 (0 when its byte +0xC is clear);
// returns 1 at the first nonzero one, 0 when there are no more entries.
GT_FUNCTION(0x08B521A8u, func_08B521A8, Word, (Game &game, u32 object, u32 output)) {
    Frame frame(game, 0x10u);
    s32 value;
    do {
        const u32 entry = func_08B51F38(game, object);
        if (entry == 0u) {
            return 0u;
        }
        value = u8_at(game, entry + 0xCu) != 0u ? s8_at(game, entry + 4u) : 0;
        put8(game, output, static_cast<u32>(value));
    } while (value == 0);
    return 1u;
}

// Advances the counter at a0 by a1 or a3, chosen by the unsigned bounds a2 and t0; a zero counter stays zero. Returns it.
GT_FUNCTION(0x08B522BCu, func_08B522BC, Void, (Game &game, u32 counter, u32 step, u32 bound, u32 other_step, u32 other_bound)) {
    const u32 value = word(game, counter);
    u32 next = 0u;
    if (value != 0u) {
        if (other_bound != 0u && bound < other_bound) {
            next = value + (value < other_bound ? step : other_step);
        } else if (other_bound == 0u && other_step == 0u) {
            next = value + step;
        } else {
            next = value + (value < bound ? other_step : step);
        }
    }
    put(game, counter, next);
}

// Sets entry a1 of the 8-byte entries at a0+0x48 (word a2, halfword t0) and the object's byte +0x24 (a3).
GT_FUNCTION(0x08B52308u, func_08B52308, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 entry = object + a1 * 8u;
    put16(game, entry + 0x4Cu, a4);
    put(game, entry + 0x48u, a2);
    put8(game, object + 0x24u, a3);
}

// Gets a block of a1 bytes from 0x08B59AC8 and, when there is one and a2 is not null, copies a2 into it. Returns the block.
GT_FUNCTION(0x08B527B4u, func_08B527B4, Word, (Game &game, u32, u32 size, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 block = func_08B59AC8(game, size);
    if (block != 0u && source != 0u) gt_libc_memcpy(game, block, source, size);
    return block;
}

} // namespace gt::game
