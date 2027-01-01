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
static void copy_vector_643(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(game, to + offset, word(game, from + offset));
}
// Copies the four words of a quaternion, one after the other.
static void copy_quad_643(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, to + offset, word(game, from + offset));
}

} // namespace

} // namespace st_08B4C030
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B4C030;

// Has 0x08B4BFE0 fill a local at the bottom of the frame and passes it to 0x08B4B6B0, with the object as source and destination.
GT_FUNCTION(0x08B4C030u, rotate_about_z_3, Void, (Game &game, Ptr<Vector4> object, float f0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    set_rotation_about_z(game, &local_0, f0);
    multiply_quaternions(game, object, object, address_of(local_0));
}

// Has 0x08B4E734 fill the object from the second argument, then ends in 0x08B4DFF4 on the object.
GT_FUNCTION(0x08B4E758u, set_inverted_rigid_transform, Void, (Game &game, Ptr<Object_08B4DFF4> object, u32 from)) {
    {
        GT_FRAME(0x10u);
        copy_matrix4_vfpu(game, object, from);
    }
    invert_rigid_transform(game, object);
}

// Blends two four-word values (a1, a2) into a0 by the weight f12: a plain copy at 0 or 1, else both are scaled
// (0x08B4A6A0, by 1 - weight and by weight) in frame copies and combined by 0x08B4A890.
GT_FUNCTION(0x08B4FA78u, interpolate_vector4, Void, (Game &game, Ptr<Object_08B4FA78> result, Ptr<Object_088A09DC_1> first, Ptr<Object_088A09DC_1> second, float weight)) {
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
    scale_vector4(game, &scaled_first, 1.0f - weight);
    copy_quad_643(game, address_of(scaled_second), second);
    scale_vector4(game, &scaled_second, weight);
    copy_quad_643(game, sum, address_of(scaled_first));
    add_vector4(game, sum, sum, &scaled_second);
    const u32 x = word(game, sum);
    const u32 y = word(game, sum + 4u);
    const u32 z = word(game, sum + 8u);
    const u32 w = word(game, sum + 0xCu);
    result->y = y;
    result->x = x;
    result->w = w;
    result->z = z;
}

// Blends two quaternions into `quaternion` (0x08B4FA78) and normalises it; one of zero length becomes (0, 0, 0, 1).
GT_FUNCTION(0x08B4FBBCu, interpolate_and_normalize, Void, (Game &game, Ptr<Vector4> quaternion, Ptr<Object_088A09DC_1> first, Ptr<Object_088A09DC_1> second, float weight)) {
    float inverse_length;
    {
        GT_FRAME(0x10u);
        interpolate_vector4(game, pointer_cast<Object_08B4FA78>(quaternion), first, second, weight);
        const float length_squared = get_squared_length_vector4(game, quaternion);
        if (length_squared == 0.0f) {
            quaternion->w = 1.0f;
            quaternion->z = 0.0f;
            quaternion->x = 0.0f;
            quaternion->y = 0.0f;
            return;
        }
        inverse_length = 1.0f / std::sqrt(length_squared);
    }
    scale_vector4(game, address_of(quaternion->x), inverse_length);
}

// Builds into a0 the rotation given by the vectors a1, a2, a3, t0: it aligns by the normalised crosses a1 x a2 and a3 x t0,
// then 0x08B4BCC0 turns about the second cross by the angle left to a3, times f12.
GT_FUNCTION(0x08B50174u, set_rotation_between_vector_pairs, Void, (Game &game, Ptr<Vector4> result, Ptr<Vector3> first, Ptr<Vector3> second, Ptr<Vector3> third, Ptr<Vector3> fourth, float scale)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Vector3, normal, 0u);
    GT_LOCAL(Vector3, axis, 0xCu);
    GT_LOCAL(Vector3, other, 0x18u);
    GT_LOCAL(Vector3, turned, 0x24u);
    GT_LOCAL(Vector4, scratch, 0x30u);
    cross_vector3_interleaved(game, pointer_cast<Vector3>(&scratch), first, second);
    copy_vector_643(game, address_of(normal), address_of(scratch));
    cross_vector3_interleaved(game, pointer_cast<Vector3>(&scratch), third, fourth);
    copy_vector_643(game, address_of(axis), address_of(scratch));
    const float normal_length = std::sqrt(get_squared_length_vector3(game, &normal));
    scale_vector3(game, &normal.x, 1.0f / normal_length);
    const float axis_length = std::sqrt(get_squared_length_vector3(game, &axis));
    scale_vector3(game, &axis.x, 1.0f / axis_length);
    if (-0.5f < dot_vector3(game, &normal, &axis)) {
        set_rotation_between_vectors(game, result, &normal, &axis);
    } else {
        set_from_axis_angle(game, result, first, float_of(0x3FC90FDBu));  // pi / 2
        rotate_vector3(game, result, pointer_cast<Object_08B4BA68_1>(&other), &normal);
        set_rotation_between_vectors(game, &scratch, &other, &axis);
        func_08B4B864(game, result, &scratch);
    }
    rotate_vector3(game, result, pointer_cast<Object_08B4BA68_1>(&turned), first);
    float cosine = dot_vector3(game, &turned, third);
    if (cosine < -1.0f) cosine = -1.0f;
    else if (!(cosine < 1.0f)) cosine = 1.0f;  // NaN too
    float angle = compute_arccosine(game, cosine);
    cross_vector3_interleaved(game, pointer_cast<Vector3>(&scratch), &turned, third);
    copy_vector_643(game, address_of(other), address_of(scratch));
    if (dot_vector3(game, &axis, &other) < 0.0f) angle = float_of(0x40C90FDBu) - angle;  // 2 pi - angle
    integrate_angular_step(game, result, &axis, psp_mul(angle, scale));
}

// Destructor: puts back the class's table and ends in virtual +4 of the object held at +0xC20, if there is one.
GT_FUNCTION(0x08B5168Cu, destroy_held_child_via_vtable, Word, (Game &game, Ptr<Object_08B51508> object)) {
    const Ptr<Object_08B51EE8> held = object->node;
    object->method_table = methods_08CDAC58;
    if (held == 0u) {
        return methods_08CDAC58;
    }
    const Ptr<Object_08B5168C_table> table = held->method_table;
    low_word_before(game, table);
    return call_address(game, table->destroy_method, {held, held}).v0;
}

// Sets four fields of the object.
GT_FUNCTION(0x08B51740u, func_08B51740, Void, (Game &game, Ptr<Object_08B51508> object, u32 value_10, u32 value_4, u32 value_8, u32 value_c)) {
    object->third_callback = value_c;
    object->context = value_10;
    object->first_callback = value_4;
    object->second_callback = value_8;
}

// Calls 0x08B520F8 with the signed byte a1 until it succeeds (returns 1); gives up with 0 when 0x08B51F74 answers nonzero.
GT_FUNCTION(0x08B52148u, skip_until_character, Word, (Game &game, Ptr<Object_08B51EE8> object, u32 a1)) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
    GT_FRAME(0x10u);
    while (read_and_match_character(game, object, value) == 0u) {
        if (func_08B51F74(game, object) != 0u) {
            return 0u;
        }
    }
    return 1u;
}

// Steps through the entries of 0x08B51F38, storing at a1 each one's signed byte +4 (0 when its byte +0xC is clear);
// returns 1 at the first nonzero one, 0 when there are no more entries.
GT_FUNCTION(0x08B521A8u, read_next_nonzero_character, Word, (Game &game, Ptr<Object_08B51EE8> object, Ptr<u8> output)) {
    GT_FRAME(0x10u);
    s32 value;
    do {
        const Ptr<Object_08B521A8_entry> entry = read_next_or_mark_end(game, object);
        if (entry == 0u) {
            return 0u;
        }
        value = entry->is_valid != 0u ? s32(entry->character) : 0;
        *output = static_cast<u32>(value);
    } while (value == 0);
    return 1u;
}

// Advances the counter at a0 by a1 or a3, chosen by the unsigned bounds a2 and t0; a zero counter stays zero. Returns it.
GT_FUNCTION(0x08B522BCu, advance_nonzero_counter, Void, (Game &game, Ptr<Object_08AF7460> counter, u32 step, u32 bound, u32 other_step, u32 other_bound)) {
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

} // namespace gt::game
