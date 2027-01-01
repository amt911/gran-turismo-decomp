// Functions that share the helpers of this file.
#include "gt/types/088F.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}

float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}

float psp_sqrt(float a) {
    return a < 0.0f ? std::bit_cast<float>(0x7FC00000u) : std::sqrt(a);
}

} // namespace

// self[0x10] * |a1| / object[0xC].
GT_FUNCTION(0x088F6DC4u, get_scaled_length_quotient, Float, (Game &game, Ptr<Object_088F6DC4> self, Ptr<Vector3> vector, Ptr<Object_088F6DC4_2> object)) {
    const float x = vector->x;
    const float y = vector->y;
    const float z = vector->z;
    const float factor = self->factor;
    const float divisor = object->divisor;
    const float length = psp_sqrt(psp_add(psp_add(hot::psp_mul(x, x), hot::psp_mul(y, y)), hot::psp_mul(z, z)));
    return hot::psp_mul(factor, length) / divisor;
}

// Sets the two corners of a rectangle from position and size.
GT_FUNCTION(0x089E0440u, set_texture_rect, Word, (Game &game, Ptr<mImageFace> self, float x, float y, float width, float height)) {
    const float right = psp_add(x, width);
    const float bottom = psp_add(y, height);
    const float left = psp_add(x, 0.0f);
    const float top = psp_add(y, 0.0f);
    self->f1F8 = right;
    self->texture_bottom_2 = bottom;
    self->texture_top_1 = top;
    self->texture_left_2 = left;
    self->texture_rect[0u].f0 = left;
    self->texture_rect[0u].f4 = top;
    self->texture_right_1 = right;
    self->texture_bottom_1 = bottom;
    return update_boxes_match_flag(game, self);
}

// Adds a scalar to the four floats.
GT_FUNCTION(0x08B4A638u, add_scalar_to_vector4, Void, (Game &game, Ptr<Vector4> self, float scalar)) {
    const float x = self->x;
    const float y = self->y;
    const float z = self->z;
    const float w = self->w;
    const float new_x = psp_add(x, scalar);
    const float new_y = psp_add(scalar, y);
    const float new_w = psp_add(scalar, w);
    const float new_z = psp_add(scalar, z);
    self->x = new_x;
    self->w = new_w;
    self->y = new_y;
    self->z = new_z;
}

// Subtracts a scalar from the four floats.
GT_FUNCTION(0x08B4A66Cu, subtract_scalar_from_vector4, Void, (Game &game, Ptr<Vector4> self, float scalar)) {
    const float x = self->x;
    const float y = self->y;
    const float z = self->z;
    const float w = self->w;
    const float new_x = psp_sub(x, scalar);
    const float new_y = psp_sub(y, scalar);
    const float new_w = psp_sub(w, scalar);
    const float new_z = psp_sub(z, scalar);
    self->x = new_x;
    self->w = new_w;
    self->y = new_y;
    self->z = new_z;
}

} // namespace gt::game
