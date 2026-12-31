// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// A NaN in the first operand is the result (made quiet), as in the original's arithmetic, whichever way the compiler orders the two.
float quiet(float value) { return float_of(bits_of(value) | 0x00400000u); }
float left_first_mul(float a, float b) { return std::isnan(a) ? quiet(a) : psp_mul(a, b); }
float left_first_add(float a, float b) { return std::isnan(a) ? quiet(a) : a + b; }
float left_first_sub(float a, float b) { return std::isnan(a) ? quiet(a) : a - b; }

} // namespace

// Updates the box of `self`: scales the direction at +0x3C by the time passed since +4, moves the point at +8 along it
// and stores the two corners (+0x4C, +0x54), widened by the margin at +0x3C4, and their size (+0x5C).
GT_FUNCTION(0x088AC8F0u, update_swept_bounding_box, Void, (Game &game, Ptr<Object_088AB42C> self)) {
    GT_FRAME(0x30u);
    const Saved saved(game, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    save_floats(game, frame, 0x20u, 1u);
    const Ptr<Object_088AC5AC_member> direction = address_of(self->f2C);
    const Ptr<Object_088AC1D4_total> position = self + 0x1Cu;
    float step = left_first_sub(self->wheel_pose.f0, self->pose.f0);
    const float scale = self->scale;
    const float first = self->motion.x;
    const float second = self->motion.y;
    step = left_first_mul(step, scale);
    direction->f0 = first;
    direction->f4 = second;
    scale_vector2(game, address_of(direction->f0), step);
    const float scaled_y = left_first_mul(step, self->motion.fC);
    const float scaled_x = left_first_mul(step, self->motion.f8);
    position->f0 = self->pose.f4;
    self->extent_x = scaled_x;
    self->extent_y = scaled_y;
    position->f4 = self->pose.f8;
    add_vector2(game, address_of(position->f0), address_of(position->f0), address_of(direction->f0));
    self->wheel_pose.fC = left_first_add(self->pose.fC, self->extent_x);
    self->wheel_pose.f10 = left_first_add(self->pose.f10, self->extent_y);
    const float sign_x = self->f2C.f0;
    const float low_x = self->pose.f4;
    const float high_y = self->pose.f8;
    const float low_y = self->wheel_pose.f8;
    const float high_x = self->wheel_pose.f4;
    const float margin = self->radius;
    float corner_a;
    float corner_b;
    if (sign_x < 0.0f) {
        corner_a = left_first_sub(high_x, margin);
        corner_b = left_first_add(margin, low_x);
    } else {
        corner_a = left_first_sub(low_x, margin);
        corner_b = left_first_add(margin, high_x);
    }
    float corner_c;
    float corner_d;
    if (self->f2C.f4 < 0.0f) {
        corner_c = left_first_add(high_y, margin);
        corner_d = left_first_sub(low_y, margin);
    } else {
        corner_c = left_first_add(low_y, margin);
        corner_d = left_first_sub(high_y, margin);
    }
    self->motion.f10 = corner_a;
    self->motion.f14 = corner_d;
    self->motion.f18 = corner_b;
    self->motion.f1C = corner_c;
    self->motion.offer = left_first_sub(self->motion.f18, self->motion.f10);
    put_float(game, self + 0x60u, left_first_sub(self->motion.f1C, self->motion.f14));
    high_word_before(game, self + 0x4Cu);
    place_wheel_points_at_pose(game, self, address_of(self->wheel_pose), 0u);
    self->f43B = 0u;
    self->f439 = 0u;
    self->f43A = 0u;
}

} // namespace gt::game
