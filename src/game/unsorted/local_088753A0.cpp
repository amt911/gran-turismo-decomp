// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Asks `object` two queries in turn (compare_object_tag_string with the key at 0x08C9FF6C, then get_child with 2); 0 when any step gives nothing.
u32 query_twice(Game &game, u32 object) {
    if (object == 0u) return 0u;
    if (compare_object_tag_string(game, object, text_08C9FF6C) == 0u) return 0u;
    return get_child(game, object, 2u);
}
// Sum and FPU product where, of two NaNs, the first operand's is the result, as in the original (the host compiler may swap them).
float add_in_order(float first, float second) { return std::isnan(first) ? first + first : first + second; }
float multiply_in_order(float first, float second) { return std::isnan(first) ? first + first : psp_mul(first, second); }
// Blend weight of `self`: func_089559C4 plus the bias.
float blend_weight(Game &game, u32 self, float bias) { return add_in_order(func_089559C4(game, self), bias); }
// Blend between a component of the base vector in the object at self+8 and the one at `late` in the key block.
float blend_from_object(Game &game, u32 self, float bias, u32 late, u32 base_offset) {
    GT_FRAME(0x20u);
    const float t = blend_weight(game, self, bias);
    const u32 keys = func_089551B0(game, self);
    const u32 base = word(game, self + 0x8u);
    const float scaled = multiply_in_order(t, float_at(game, keys + late));
    const float based = multiply_in_order(float_at(game, base + base_offset), 1.0f - t);
    return add_in_order(scaled, based);
}
// The same blend with both vectors in the key block; the base is read from a second func_089551B0 call.
float blend_within_keys(Game &game, u32 self, float bias, u32 late, u32 base_offset) {
    GT_FRAME(0x20u);
    const float t = blend_weight(game, self, bias);
    const u32 keys = func_089551B0(game, self);
    const float scaled = multiply_in_order(t, float_at(game, keys + late));
    const float based = multiply_in_order(float_at(game, func_089551B0(game, self) + base_offset), 1.0f - t);
    return add_in_order(scaled, based);
}

} // namespace

// Queries `object` twice and, when both answer, passes the second answer and `extra` to func_088852BC.
GT_FUNCTION(0x088753A0u, forward_second_query_result, Void, (Game &game, u32, u32 object, u32 extra)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088852BC> found = query_twice(game, object);
    if (found == 0u) return;
    frame.close();
    func_088852BC(game, found, extra);
}

// Queries `object` twice and, when both answer, passes the second answer and `extra` to func_088852B4.
GT_FUNCTION(0x088758FCu, forward_queried_object, Void, (Game &game, Ptr<Object_088758FC>, u32 object, u32 extra)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0886AAA4_1> found = query_twice(game, object);
    if (found == 0u) return;
    frame.close();
    func_088852B4(game, found, extra);
}

// Component z of the blend between the key block's two vectors (+0x0 and +0x1C) for `self`, shifted by `bias`.
GT_FUNCTION(0x0895601Cu, blend_key_vector_z, Float, (Game &game, Ptr<Car> self, float bias)) {
    return blend_within_keys(game, self, bias, 0x24u, 0x8u);
}

// Component y of the blend between the key block's two vectors (+0x0 and +0x1C) for `self`, shifted by `bias`.
GT_FUNCTION(0x08956098u, blend_key_vector_y, Float, (Game &game, Ptr<Car> self, float bias)) {
    return blend_within_keys(game, self, bias, 0x20u, 0x4u);
}

// Component x of the blend between the key block's two vectors (+0x0 and +0x1C) for `self`, shifted by `bias`.
GT_FUNCTION(0x08956184u, blend_key_vector_x, Float, (Game &game, Ptr<Car> self, float bias)) {
    return blend_within_keys(game, self, bias, 0x1Cu, 0x0u);
}

// Component x of the blend from the base vector in the object at self+0x8 (+0x6FC) to the key block's +0x34.
GT_FUNCTION(0x08956200u, blend_base_vector_x, Float, (Game &game, Ptr<Car> self, float bias)) {
    return blend_from_object(game, self, bias, 0x34u, 0x6FCu);
}

// Component y of the blend from the base vector in the object at self+0x8 (+0x700) to the key block's +0x38.
GT_FUNCTION(0x08956268u, blend_base_vector_y, Float, (Game &game, Ptr<Car> self, float bias)) {
    return blend_from_object(game, self, bias, 0x38u, 0x700u);
}

// Component z of the blend from the base vector in the object at self+0x8 (+0x704) to the key block's +0x3C.
GT_FUNCTION(0x089562D0u, blend_base_vector_z, Float, (Game &game, Ptr<Car> self, float bias)) {
    return blend_from_object(game, self, bias, 0x3Cu, 0x704u);
}

} // namespace gt::game
