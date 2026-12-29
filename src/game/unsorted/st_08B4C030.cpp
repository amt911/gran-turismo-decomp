// Structured rewrites of functions from 08B4C030 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08B4C030u, func_08B4C030, Void, (Game &game, Ptr<Vector4> object, float f0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    func_08B4BFE0(game, &local_0, f0);
    func_08B4B6B0(game, object, object, address_of(local_0));
}

// Has 0x08B4E734 fill the object from the second argument, then ends in 0x08B4DFF4 on the object.
GT_FUNCTION(0x08B4E758u, func_08B4E758, Void, (Game &game, Ptr<Object_08B4DFF4> object, u32 a1)) {
    {
        GT_FRAME(0x10u);
        func_08B4E734(game, object, a1);
    }
    func_08B4DFF4(game, object);
}

// Blends two four-word values (a1, a2) into a0 by the weight f12: a plain copy at 0 or 1, else both are scaled
// (0x08B4A6A0, by 1 - weight and by weight) in frame copies and combined by 0x08B4A890.
GT_FUNCTION(0x08B4FA78u, func_08B4FA78, Void, (Game &game, Ptr<Object_08B4FA78> result, Ptr<Object_088A09DC_1> first, Ptr<Object_088A09DC_1> second, float weight)) {
    GT_FRAME(0x50u);
    if (weight == 0.0f) {
        copy_quad_643(game, result, first);
        return;
    }
    if (weight == 1.0f) {
        copy_quad_643(game, result, second);
        return;
    }
    GT_LOCAL(float, scaled_first, 0x10u);
    GT_LOCAL(float, scaled_second, 0u);
    const u32 sum = frame.at(0x20u);
    copy_quad_643(game, address_of(scaled_first), first);
    func_08B4A6A0(game, &scaled_first, 1.0f - weight);
    copy_quad_643(game, address_of(scaled_second), second);
    func_08B4A6A0(game, &scaled_second, weight);
    copy_quad_643(game, sum, address_of(scaled_first));
    func_08B4A890(game, sum, sum, &scaled_second);
    const u32 x = word(game, sum);
    const u32 y = word(game, sum + 4u);
    const u32 z = word(game, sum + 8u);
    const u32 w = word(game, sum + 0xCu);
    result->f4 = y;
    result->f0 = x;
    result->fC = w;
    result->f8 = z;
}

// Blends into the quaternion a0 (0x08B4FA78, same arguments) and normalises it; one of zero length becomes (0, 0, 0, 1).
GT_FUNCTION(0x08B4FBBCu, func_08B4FBBC, Void, (Game &game, Ptr<Vector4> object, Ptr<Object_088A09DC_1> a1, Ptr<Object_088A09DC_1> a2, float f0)) {
    float inverse_length;
    {
        GT_FRAME(0x10u);
        func_08B4FA78(game, pointer_cast<Object_08B4FA78>(object), a1, a2, f0);
        const float length_squared = func_08B4A744(game, object);
        if (length_squared == 0.0f) {
            object->w = 1.0f;
            object->z = 0.0f;
            object->x = 0.0f;
            object->y = 0.0f;
            return;
        }
        inverse_length = 1.0f / std::sqrt(length_squared);
    }
    func_08B4A6A0(game, address_of(object->x), inverse_length);
}

// Builds into a0 the rotation given by the vectors a1, a2, a3, t0: it aligns by the normalised crosses a1 x a2 and a3 x t0,
// then 0x08B4BCC0 turns about the second cross by the angle left to a3, times f12.
GT_FUNCTION(0x08B50174u, func_08B50174, Void, (Game &game, Ptr<Vector4> result, Ptr<Vector3> first, Ptr<Vector3> second, Ptr<Vector3> third, Ptr<Vector3> fourth, float scale)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Vector3, normal, 0u);
    GT_LOCAL(Vector3, axis, 0xCu);
    GT_LOCAL(Vector3, other, 0x18u);
    GT_LOCAL(Vector3, turned, 0x24u);
    GT_LOCAL(Vector4, scratch, 0x30u);
    func_08B4A9D0(game, pointer_cast<Vector3>(&scratch), first, second);
    copy_vector_643(game, address_of(normal), address_of(scratch));
    func_08B4A9D0(game, pointer_cast<Vector3>(&scratch), third, fourth);
    copy_vector_643(game, address_of(axis), address_of(scratch));
    const float normal_length = std::sqrt(func_08B4A720(game, &normal));
    func_08B4A5E8(game, &normal.x, 1.0f / normal_length);
    const float axis_length = std::sqrt(func_08B4A720(game, &axis));
    func_08B4A5E8(game, &axis.x, 1.0f / axis_length);
    if (-0.5f < func_08B4A9A0(game, &normal, &axis)) {
        func_08B4FE74(game, result, &normal, &axis);
    } else {
        func_08B4BB00(game, result, first, float_of(0x3FC90FDBu));  // pi / 2
        func_08B4BA68(game, result, pointer_cast<Object_08B4BA68_1>(&other), &normal);
        func_08B4FE74(game, &scratch, &other, &axis);
        func_08B4B864(game, result, &scratch);
    }
    func_08B4BA68(game, result, pointer_cast<Object_08B4BA68_1>(&turned), first);
    float cosine = func_08B4A9A0(game, &turned, third);
    if (cosine < -1.0f) cosine = -1.0f;
    else if (!(cosine < 1.0f)) cosine = 1.0f;  // NaN too
    float angle = func_08B49F3C(game, cosine);
    func_08B4A9D0(game, pointer_cast<Vector3>(&scratch), &turned, third);
    copy_vector_643(game, address_of(other), address_of(scratch));
    if (func_08B4A9A0(game, &axis, &other) < 0.0f) angle = float_of(0x40C90FDBu) - angle;  // 2 pi - angle
    func_08B4BCC0(game, result, &axis, psp_mul(angle, scale));
}

// Destructor: puts back the class's table and ends in virtual +4 of the object held at +0xC20, if there is one.
GT_FUNCTION(0x08B5168Cu, func_08B5168C, Word, (Game &game, Ptr<Object_08B51508> object)) {
    const Ptr<Object_08B51EE8> held = object->fC20;
    object->f0 = methods_08CDAC58;
    if (held == 0u) {
        return methods_08CDAC58;
    }
    const Ptr<Object_08B5168C_table> table = held->f0;
    low_word_before(game, table);
    return call_address(game, table->f4, {held, held}).v0;
}

// Sets four fields of the object a0: +0xC from the fifth argument, +0x10, +4 and +8 from a1, a2 and a3.
GT_FUNCTION(0x08B51740u, func_08B51740, Void, (Game &game, Ptr<Object_08B51508> object, u32 a1, u32 a2, u32 a3, u32 a4)) {
    object->fC = a4;
    object->f10 = a1;
    object->f4 = a2;
    object->f8 = a3;
}

// Calls 0x08B520F8 with the signed byte a1 until it succeeds (returns 1); gives up with 0 when 0x08B51F74 answers nonzero.
GT_FUNCTION(0x08B52148u, func_08B52148, Word, (Game &game, Ptr<Object_08B51EE8> object, u32 a1)) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
    GT_FRAME(0x10u);
    while (func_08B520F8(game, object, value) == 0u) {
        if (func_08B51F74(game, object) != 0u) {
            return 0u;
        }
    }
    return 1u;
}

// Steps through the entries of 0x08B51F38, storing at a1 each one's signed byte +4 (0 when its byte +0xC is clear);
// returns 1 at the first nonzero one, 0 when there are no more entries.
GT_FUNCTION(0x08B521A8u, func_08B521A8, Word, (Game &game, Ptr<Object_08B51EE8> object, Ptr<u8> output)) {
    GT_FRAME(0x10u);
    s32 value;
    do {
        const Ptr<Object_08B521A8_entry> entry = func_08B51F38(game, object);
        if (entry == 0u) {
            return 0u;
        }
        value = entry->fC != 0u ? s32(entry->f4) : 0;
        *output = static_cast<u32>(value);
    } while (value == 0);
    return 1u;
}

// Advances the counter at a0 by a1 or a3, chosen by the unsigned bounds a2 and t0; a zero counter stays zero. Returns it.
GT_FUNCTION(0x08B522BCu, func_08B522BC, Void, (Game &game, Ptr<Object_08AF7460> counter, u32 step, u32 bound, u32 other_step, u32 other_bound)) {
    const u32 value = counter->f0;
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
    counter->f0 = next;
}

// Sets entry a1 of the 8-byte entries at a0+0x48 (word a2, halfword t0) and the object's byte +0x24 (a3).
GT_FUNCTION(0x08B52308u, func_08B52308, Void, (Game &game, Ptr<Object_08B52308> object, u32 a1, u32 a2, u32 a3, u32 a4)) {
    object->f48[a1].f4 = a4;
    object->f48[a1].f0 = a2;
    object->f24 = a3;
}

// Gets a block of a1 bytes from 0x08B59AC8 and, when there is one and a2 is not null, copies a2 into it. Returns the block.
GT_FUNCTION(0x08B527B4u, func_08B527B4, Word, (Game &game, u32, u32 size, Ptr<u8> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> block = func_08B59AC8(game, size);
    if (block != 0u && source != 0u) gt_libc_memcpy(game, block, source, size);
    return block;
}

} // namespace gt::game
