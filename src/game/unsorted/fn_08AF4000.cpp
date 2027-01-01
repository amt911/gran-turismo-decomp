// Functions from 08AF4000 on, in address order.
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/globals/08D4F.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/pictures.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/textures.hpp"
#include "gt/render/transforms.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Asks virtual +0x28 of the first of the two children; 5500.0f without any.
GT_FUNCTION(0x08AF4010u, get_child_value_default_5500, Float, (Game &game, Ptr<Object_08AF4010> self)) {
    Ptr<Object_08AF4010_child> child = self->f4;
    if (child == 0u) {
        child = self->second_child;
        float_before(game, std::bit_cast<float>(0x45ABE000u));
        const float result = std::bit_cast<float>(0x45ABE000u);
        if (child == 0u) return result;
    }
    const Ptr<Object_08AF4010_table> table = child->method_table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {child}).f0;
}

// func_08AF4054(this, x): +0x8 = x, +0x4 = 0. func_08AF26C0(this, x): +0x50 of *this = x.
GT_FUNCTION(0x08AF4054u, func_08AF4054, Void, (Game &game, Ptr<Object_08AF4054> self, u32 value)) {
    self->f8 = value;
    self->f4 = 0u;
}

// get_source_view_matrix(this, source) -> this: the virtual +0xC (this, object) of source's +0x4 or +0x8 object,
// or func_08B4E648 / copy_matrix4_vfpu with a fresh local when it has neither.
GT_FUNCTION(0x08AF4088u, get_source_view_matrix, Word, (Game &game, Ptr<u32> self, Ptr<Object_08AF3000_1> source)) {
    GT_FRAME(0x50u);
    Ptr<Object_08AF3000_handler> object = source->handler;
    if (object == 0u) object = source->fallback_handler;
    if (object != 0u) (void)call_pointer(game, object->f0->fC, {self, object});
    else {
        (void)func_08B4E648(game, frame.at(0u));
        (void)copy_matrix4_vfpu(game, self, frame.at(0u));
    }
    return self;
}

// Forwards vtable slot 0x10 to the first of the two children; 1.0 without one.
GT_FUNCTION(0x08AF40F0u, get_child_factor_default_one, Float, (Game &game, Ptr<Object_08AF40F0> self)) {
    Ptr<Object_08AF40F0_child> child = self->f4;
    if (child == 0u) {
        child = self->second_child;
        float_before(game, 1.0f);
        if (child == 0u) return 1.0f;
    }
    const Ptr<Object_08AF40F0_table> table = child->method_table;
    const u32 method = table->f10;
    low_word_before(game, method);
    return call_pointer(game, method, {child}).f0;
}

// Forwards a virtual size query to the first child present; 8.0 by default.
GT_FUNCTION(0x08AF418Cu, get_child_size_default_eight, Float, (Game &game, Ptr<Object_08AF418C> self)) {
    Ptr<Object_08AF418C_child> child = self->first_child;
    if (child == 0u) {
        child = self->f8;
        float_before(game, 8.0f);
        if (child == 0u) return 8.0f;
    }
    const Ptr<Object_08AF418C_vtable> vtable = child->method_table;
    const u32 target = vtable->target;
    low_word_before(game, target);
    return call_pointer(game, target, {child}).f0;
}

// get_child_value_default_5500 with other constants:
GT_FUNCTION(0x08AF41CCu, get_child_value_default_thousandth, Float, (Game &game, Ptr<Object_08AF41CC> self)) {
    Ptr<Object_08AF41CC_child> child = self->first_child;
    if (child == 0u) {
        child = self->second_child;
        float_before(game, std::bit_cast<float>(0x3A83126Fu));
        const float result = std::bit_cast<float>(0x3A83126Fu);
        if (child == 0u) return result;
    }
    const Ptr<Object_08AF41CC_table> table = child->method_table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {child}).f0;
}

GT_FUNCTION(0x08AF4210u, get_child_value_default_small, Float, (Game &game, Ptr<Object_08AF4210> self)) {
    Ptr<Object_08AF4210_child> child = self->first_child;
    if (child == 0u) {
        child = self->f8;
        float_before(game, std::bit_cast<float>(0x3CBF258Cu));
        const float result = std::bit_cast<float>(0x3CBF258Cu);
        if (child == 0u) return result;
    }
    const Ptr<Object_08AF4210_table> table = child->method_table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {child}).f0;
}

// get_child_factor_default_one with other constants:
GT_FUNCTION(0x08AF4254u, get_child_scale_default_one, Float, (Game &game, Ptr<Object_08AF4254> self)) {
    Ptr<Object_08AF4254_child> child = self->f4;
    if (child == 0u) {
        child = self->f8;
        float_before(game, 1.0f);
        if (child == 0u) return 1.0f;
    }
    const Ptr<Object_08AF4254_table> table = child->method_table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {child}).f0;
}

GT_FUNCTION(0x08AF42FCu, func_08AF42FC, Void, (Game &game, Ptr<Object_08872548_1> self, float x, float y, float z)) {
    bits(self->f2C.z) = bits_of(z);
    bits(self->f2C.x) = bits_of(x);
    bits(self->f2C.y) = bits_of(y);
}

GT_FUNCTION(0x08AF430Cu, func_08AF430C, Void, (Game &game, Ptr<Object_08872548_1> self, float x, float y, float z)) {
    bits(self->f20.z) = bits_of(z);
    bits(self->f20.x) = bits_of(x);
    bits(self->f20.y) = bits_of(y);
}

// Sets the vector at +0x14 of the object.
GT_FUNCTION(0x08AF431Cu, func_08AF431C, Void, (Game &game, Ptr<Object_08872548_1> self, float x, float y, float z)) {
    bits(self->f14.z) = bits_of(z);
    bits(self->f14.x) = bits_of(x);
    bits(self->f14.y) = bits_of(y);
}

// Class_08CD72C0_build_look_at_from_fields(a0, a1): build_look_at_matrix with the eight floats a1[5..12] (f12-f19) and a1[13] on the stack. v0 = a0.
GT_FUNCTION(0x08AF432Cu, Class_08CD72C0_build_look_at_from_fields, Word, (Game &game, Ptr<Object_08872548_1> self, Ptr<Object_08872834_1> source)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), source->f34);
    (void)build_look_at_matrix(game, pointer_cast<Object_0886CBE8_1>(self), source->f14, source->f18, source->f1C, source->f20, source->f24, source->f28, source->f2C, source->f30);
    return self;
}

GT_FUNCTION(0x08AF437Cu, func_08AF437C, Float, (Game &game, Ptr<Object_08AF437C> self)) {
    return self->f38;
}

GT_FUNCTION(0x08AF4384u, func_08AF4384, Float, (Game &game, Ptr<Object_08AF4384> self)) {
    return self->f3C;
}

GT_FUNCTION(0x08AF438Cu, func_08AF438C, Float, (Game &game, Ptr<Object_08AF438C> self)) {
    return self->f40;
}

GT_FUNCTION(0x08AF4394u, func_08AF4394, Float, (Game &game, Ptr<Object_08AF4394> self)) {
    return self->f44;
}

GT_FUNCTION(0x08AF439Cu, func_08AF439C, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08AF43ACu, func_08AF43AC, Float, (Game &game, Ptr<Object_08AF43AC> self)) {
    return self->f4C;
}

// func_XXXXXXXX (copy_three): see copy_three.
GT_FUNCTION(0x08AF43B4u, set_position_3, Void, (Game &game, Ptr<Object_08AF43B4> self, Ptr<Object_08AF43B4_1> source)) {
    self->position_x = bits(source->position[0u]);
    const u32 middle = bits(source->position[1u]);
    self->position_y = middle;
    const u32 last = bits(source->position[2u]);
    self->position_z = last;
}

GT_FUNCTION(0x08AF43D0u, set_forward_vector, Void, (Game &game, Ptr<Object_08872548_1> self, Ptr<Object_08AF43D0_1> source)) {
    bits(self->f20.x) = source->x;
    const u32 middle = source->y;
    bits(self->f20.y) = middle;
    const u32 last = source->z;
    bits(self->f20.z) = last;
}

GT_FUNCTION(0x08AF43ECu, set_up_vector, Void, (Game &game, Ptr<Object_08AF43EC> self, Ptr<Object_08AF43EC_1> source)) {
    self->up_x = bits(source->up_x);
    const u32 middle = bits(source->up_y);
    self->up_y = middle;
    const u32 last = bits(source->up_z);
    self->up_z = last;
}

// func_XXXXXXXX (float_setter): see float_setter.
GT_FUNCTION(0x08AF4458u, func_08AF4458, Void, (Game &game, Ptr<Object_08AF4458> self, float value)) {
    self->f4 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08AF4460u, func_08AF4460, Void, (Game &game, Ptr<Object_08872548_1> member, float value)) {
    member->f10 = value;
}

GT_FUNCTION(0x08AF4468u, func_08AF4468, Void, (Game &game, Ptr<Object_08AF4468> self, float value)) {
    self->f8 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08AF4470u, func_08AF4470, Void, (Game &game, Ptr<Object_08AF4470> self, float value)) {
    self->fC = std::bit_cast<u32>(value);
}

// build_perspective_from_parameters(o, p) -> o: build_perspective_matrix(floats p[1] * 0.0174533, p[4], p[2], p[3]).
GT_FUNCTION(0x08AF4604u, build_perspective_from_parameters, Word, (Game &game, Ptr<Object_0886CBE8_1> o, Ptr<Object_08872834_1> p)) {
    GT_FRAME(0x10u);
    const float radians = hot::psp_mul(p->angle, std::bit_cast<float>(0x3C8EFA35u));
    (void)build_perspective_matrix(game, o, radians, p->aspect_ratio, p->f8, p->fC);
    return o;
}

// func_08AF484C(object): sets its vtable (a base destructor or constructor).
GT_FUNCTION(0x08AF484Cu, func_08AF484C, Word, (Game &game, Ptr<u32> object)) {
    constexpr u32 kVtable72F8 = methods_08CD72F8;
    *object = kVtable72F8;
    return kVtable72F8;
}

GT_FUNCTION(0x08AF485Cu, Class_08CD72F8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD72F8;
    return methods_08CD72F8;
}

GT_FUNCTION(0x08AF486Cu, Class_08CD72F8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD72F8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08AF487Cu, copy_global_matrix, Word, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        copy_matrix4_vfpu(game, self, &g_global_matrix);
        return self;
    }
}

GT_FUNCTION(0x08AF48ACu, func_08AF48AC, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08AF48CCu, func_08AF48CC, Float, (Game &)) {
    return std::bit_cast<float>(0x3A83126Fu);
}

GT_FUNCTION(0x08AF48E0u, func_08AF48E0, Float, (Game &)) {
    return std::bit_cast<float>(0x3CBF258Cu);
}

GT_FUNCTION(0x08AF48F4u, func_08AF48F4, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08AF4904u, func_08AF4904, Float, (Game &)) {
    return std::bit_cast<float>(0x45ABE000u);
}

// Half of the product of +0x14 and the argument.
GT_FUNCTION(0x08AF4918u, func_08AF4918, Void, (Game &, u32, float)) {
}

// 0x08AF4930 (a0 = the object; v0 = f0 = an angle in degrees): 0x08B65F0C is called twice with f12 = (word +0x24 + 1) / word +0x14 and
// (word +0x24 - 1) / word +0x14; f0 is the absolute difference of the two results, times 180 and divided by pi.
GT_FUNCTION(0x08AF4930u, get_vertical_field_of_view, Float, (Game &game, Ptr<Object_08AF4930> self)) {
    GT_FRAME(0x20u);
    const float center = self->center;
    const float scale = self->scale;
    const float upper_ratio = (center + 1.0f) / scale;
    const float upper = compute_arctangent_2(game, upper_ratio);
    const float lower_ratio = (center - 1.0f) / scale;
    const float answer_2 = compute_arctangent_2(game, lower_ratio);
    const float span = hot::psp_mul(std::fabs(upper - answer_2), 180.0f);
    return span / std::bit_cast<float>(0x40490FDBu);
}

// 0x08AF49EC (72 B): float ratio: (field +0x20 - 1.0) * scale(a0) / field +0x00; f0 result.
GT_FUNCTION(0x08AF49ECu, get_left_plane, Float, (Game &game, Ptr<Object_08AF4504_1> self)) {
    GT_FRAME(0x20u);
    float t = self->horizontal_offset;
    t = true ? t - 1.0f : t + 1.0f;
    const float scale = divide_by_value_minus_one(game, self);
    const float product = hot::psp_mul(t, scale);
    const float divisor = self->horizontal_divisor;
    return product / divisor;
}

// 0x08AF4A34 (72 B): float ratio: (field +0x20 + 1.0) * scale(a0) / field +0x00.
GT_FUNCTION(0x08AF4A34u, get_right_plane, Float, (Game &game, Ptr<Object_08AF4504_1> self)) {
    GT_FRAME(0x20u);
    float t = self->horizontal_offset;
    t = false ? t - 1.0f : t + 1.0f;
    const float scale = divide_by_value_minus_one(game, self);
    const float product = hot::psp_mul(t, scale);
    const float divisor = self->horizontal_divisor;
    return product / divisor;
}

// 0x08AF4A7C (72 B): float ratio: (field +0x24 + 1.0) * scale(a0) / field +0x14.
GT_FUNCTION(0x08AF4A7Cu, get_top_plane, Float, (Game &game, Ptr<Object_08AF4504_1> self)) {
    GT_FRAME(0x20u);
    float t = self->vertical_offset;
    t = false ? t - 1.0f : t + 1.0f;
    const float scale = divide_by_value_minus_one(game, self);
    const float product = hot::psp_mul(t, scale);
    const float divisor = self->vertical_divisor;
    return product / divisor;
}

// 0x08AF4AC4 (72 B): float ratio: (field +0x24 - 1.0) * scale(a0) / field +0x14.
GT_FUNCTION(0x08AF4AC4u, get_bottom_plane, Float, (Game &game, Ptr<Object_08AF4504_1> self)) {
    GT_FRAME(0x20u);
    float t = self->vertical_offset;
    t = true ? t - 1.0f : t + 1.0f;
    const float scale = divide_by_value_minus_one(game, self);
    const float product = hot::psp_mul(t, scale);
    const float divisor = self->vertical_divisor;
    return product / divisor;
}

GT_FUNCTION(0x08AF4B0Cu, func_08AF4B0C, Float, (Game &game, Ptr<Object_08AF4B0C> self)) {
    const float divisor = self->inverse_x;
    const float answer = self->inverse_y;
    return answer / divisor;
}

// set_depth_planes(this, near, far): the depth terms of a projection — +0x28 = -(far + near) / (far - near),
// +0x38 = -2 far near / (far - near); a zero plane comes from divide_by_value_minus_one (near) or divide_by_value_plus_one
// (far), nothing when both are zero.
GT_FUNCTION(0x08AF4B4Cu, set_depth_planes, Void, (Game &game, Ptr<Object_08AF4504_1> self, float near_plane, float far_plane)) {
    float depth_term = 0.0f;
    if (near_plane == 0.0f) {
        if (far_plane == 0.0f) {
            depth_term = 0.0f;
            return;
        }
        GT_FRAME(0x20u);
        near_plane = divide_by_value_minus_one(game, self);
    } else if (far_plane == 0.0f) {
        GT_FRAME(0x20u);
        far_plane = divide_by_value_plus_one(game, self);
    }
    const float product = hot::psp_mul(hot::psp_mul(far_plane, -2.0f), near_plane);
    const float sum = -(far_plane + near_plane);
    const float depth = far_plane - near_plane;
    depth_term = product / depth;
    self->depth_term = depth_term;
    self->depth_ratio = sum / depth;
}

// Static constructor: identity 4x4 matrix at 0x08D47080.
GT_FUNCTION(0x08AF4BF8u, init_identity_matrix, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const Ptr<Object_08AF4BF8_matrix> matrix = &g_global_matrix;
    matrix->f3C = 1.0f;
    matrix->f0 = 1.0f;
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u}) put(game, matrix + offset, 0u);
    matrix->diagonal_1 = 1.0f;
    for (const u32 offset : {0x24u, 0x34u, 0x8u, 0x18u}) put(game, matrix + offset, 0u);
    matrix->f28 = 1.0f;
    for (const u32 offset : {0x38u, 0xCu, 0x1Cu, 0x2Cu}) put(game, matrix + offset, 0u);
    return 0xFFFFu;
}

// 0x08AF4CBC: vtable slot +8 of *a0 with (sp, a0), then get_vertical_field_of_view(sp); v0 = the second call.
GT_FUNCTION(0x08AF4CBCu, get_vertical_field_of_view_2, Float, (Game &game, Ptr<Object_08AF4CBC> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08AF4930, local_0, 0u);
    const u32 target = self->f0->f8;
    call_pointer(game, target, {address_of(local_0), self});
    return get_vertical_field_of_view(game, &local_0);
}

GT_FUNCTION(0x08AF4DC4u, load_global_matrix, Word, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        copy_matrix4_vfpu(game, self, &g_global_matrix);
        return self;
    }
}

// construct_viewport_bounds(this, a, b) -> this: a viewport over (a, b) (defaults func_08AFAA04 / func_08AFAA1C), the
// rest cleared, +0x30 = -1.
GT_FUNCTION(0x08AF4DF4u, construct_viewport_bounds, Void, (Game &game, Ptr<Object_08AF4DF4> self, u32 a, u32 b)) {
    {
        GT_FRAME(0x10u);
        if (a == 0u) a = func_08AFAA04(game);
        if (b == 0u) b = func_08AFAA1C(game);
    }
    self->f8 = a;
    self->fC = b;
    self->f30 = 0xFFFFFFFFu;
    self->f0 = a;
    self->f4 = b;
    for (u32 offset = 0x10u; offset <= 0x28u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0x2Cu; offset <= 0x2Eu; ++offset) put8(game, self + offset, 0u);
}

GT_FUNCTION(0x08AF4E94u, func_08AF4E94, Void, (Game &)) {
}

GT_FUNCTION(0x08AF4E9Cu, func_08AF4E9C, Void, (Game &game, Ptr<Object_08AF4E9C> self)) {
    self->channel_shown[1u] = 0u;
    self->channel_shown[0u] = 0u;
}

// create_screen_pictures(this): bytes +0x426 and +0x427 = 0; create_textured_picture(r, 480, 272, mode, 0, 0) on this (1), this + 0xD4 (1) and this +
// 0x350 (11), then func_08AF4E9C(this) (tail call).
GT_FUNCTION(0x08AF4EA8u, create_screen_pictures, Void, (Game &game, Ptr<Object_08AF4E9C> self)) {
    self->f426 = 0u;
    self->f427 = 0u;
    {
        GT_FRAME(0x10u);
        (void)create_textured_picture(game, address_of(self->pictures[0u]), 480u, 272u, 1u, 0u, 0u);
        (void)create_textured_picture(game, address_of(self->pictures[1u]), 480u, 272u, 1u, 0u, 0u);
        (void)create_textured_picture(game, address_of(self->pictures[4u]), 480u, 272u, 11u, 0u, 0u);
    }
    func_08AF4E9C(game, self);
}

// func_08AF4F24(this, i): the flag byte i at +0x424 = 1.
GT_FUNCTION(0x08AF4F24u, func_08AF4F24, Void, (Game &game, Ptr<Object_08AF4E9C> tracker, u32 index)) {
    tracker->channel_shown[index] = 1u;
}

// show_channel_picture(this, i): under the lock at 0x08D470C4, channel i (enabled by byte +0x424 + i) gets
// render::show_picture on its 212-byte block at +0x1D4 when both +0x427 and +0x426 are set, else at +0x2C;
// +0x426 = +0x427. A disabled channel gets render::show_screen(0).
GT_FUNCTION(0x08AF4F90u, show_channel_picture, Void, (Game &game, Ptr<Object_08AF4E9C> self, u32 i)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, &g_static_mutex);
        if (self->channel_shown[i] == 0u) {
            (void)render::show_screen(game, 0u);
        } else {
            const bool both = self->f427 != 0u && self->f426 != 0u;
            (void)render::show_picture(game, self + i * 212u + (both ? 468u : 44u));
            self->f426 = static_cast<u8>(self->f427);
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_static_mutex);
}

// compute_projected_ratio(a, b, c) -> |d / dot_product(...) * c+0x38 / s^2| from the frame render::transform_vector_with(0, &f, a,
// 1, 1) and render::transform_point fill; -1 when the frame's +0xC is not positive.
GT_FUNCTION(0x08AF52E4u, compute_projected_ratio, Float, (Game &game, Ptr<Vector4> a, u32 b, Ptr<Object_08AF52E4_2> c)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Vector3, local_0, 0u);
    (void)render::transform_vector_with(game, 0u, frame.at(12u), a, 1u, 1u);
    float result = -1.0f;
    if (!(float_at(game, frame.at(24u)) <= 0.0f)) {
        (void)render::transform_point(game, pointer_cast<Vector4>(&local_0), b);
        float scaled = local_0.z;
        const float divisor = dot_product(game, &local_0, frame.at(12u));
        const float s = local_0.z;
        scaled = scaled / divisor;
        const float factor = c->f38 / hot::psp_mul(s, s);
        result = std::bit_cast<float>(std::bit_cast<u32>(hot::psp_mul(scaled, factor)) & 0x7FFFFFFFu);
    }
    return result;
}

// build_oblique_projection_matrix(float out[16], const float n[3], const float p[4]): the matrix I - p n^T / (n . p) (rows of
// four; the last column 0, 0, 0, 1), p re-read for each element.
GT_FUNCTION(0x08AF5394u, build_oblique_projection_matrix, Void, (Game &game, Ptr<Object_08AF5394> out, Ptr<Vector3> n, Ptr<float> p)) {
    const float n0 = n->x, n1 = n->y, n2 = n->z;
    const float p0 = *p;
    const float inverse = 1.0f / (hot::psp_mul(n0, p0) + hot::psp_mul(n1, p[1u]) + hot::psp_mul(n2, p[2u]));
    const float s[3] = {hot::psp_mul(n0, inverse), hot::psp_mul(n1, inverse), hot::psp_mul(n2, inverse)};
    out->projection_00 = 1.0f - hot::psp_mul(p0, s[0]);
    for (u32 row = 0u; row < 4u; ++row) {
        for (u32 column = row == 0u ? 1u : 0u; column < 3u; ++column) {
            const float element = p[row];
            if (column == 2u) out[row].fC = row == 3u ? 1.0f : 0.0f;
            const float product = hot::psp_mul(s[column], element);
            put_float(game, out + row * 16u + column * 4u, (row == column ? 1.0f : 0.0f) - product);
        }
    }
}

GT_FUNCTION(0x08AF54ACu, func_08AF54AC, Void, (Game &)) {
}

GT_FUNCTION(0x08AF54B4u, func_08AF54B4, Void, (Game &)) {
}

// 0x08AF5630 (a0 = record, a1 = value): 0x08C3FD78(*[a0+0xA0], u16[a0+0x9A], 4, a1) gives an entry whose word +0 is
// the answer (0 when null).
GT_FUNCTION(0x08AF5630u, get_record_value_or_zero, Word, (Game &game, Ptr<Object_08AF5630> self, u32 second)) {
    GT_FRAME(0x10u);
    const u32 table = self->table;
    const u32 half = self->half;
    const Ptr<Object_08C3FC14_result> found = find_record_by_two_words(game, table, half, 4u, second);
    u32 value = 0u;
    if (found != 0u) value = found->f0;
    return value;
}

// Calls func_08B4E648 and copy_matrix4_vfpu on two stack buffers (sp+0x40 and sp), then build_node_tree_matrices with five arguments.
GT_FUNCTION(0x08AF5B68u, build_root_tree_matrices, Word, (Game &game, Ptr<Object_08AF5A4C> self, Ptr<Object_08AF5A4C_3> out, Ptr<Object_08AF5830_1> keys)) {
    GT_FRAME(0xA0u);
    const u32 sp = frame.at(0u);
    const u32 buffer = sp + 0x40u;
    const Ptr<Object_08AF5A4C_node> field = self->nodes;
    if (field == 0u) {
        return field;
    }
    func_08B4E648(game, buffer);
    const u32 count = static_cast<u32>(self->count);
    copy_matrix4_vfpu(game, sp, buffer);
    return build_node_tree_matrices(game, self, count, sp, out, keys);
}

// Widens three pairs of bounds with the points that a record's flags select.
GT_FUNCTION(0x08AF5F54u, widen_bounds_by_flags, Void, (Game &game, Ptr<float> bounds, Ptr<Object_08AF5F54_1> record)) {
    u32 points = record;
    for (u32 i = 0u; i != 3u; ++i) {
        if (((u32(record->axis_mask) >> i) & 1u) != 0u) {
            u32 flags = record->fF;
            if (((flags >> i) & 1u) != 0u) {
                float upper = float_at(game, points + 0x28u);
                const float current = bounds[3u];
                if (upper < current) upper = current;
                bounds[3u] = upper;
                flags = record->fF;
            }
            if ((flags & (8u << i)) != 0u) {
                float lower = float_at(game, points + 0x34u);
                const float current = bounds[3u];
                if (!(lower < current)) lower = current;
                bounds[3u] = lower;
            }
        } else {
            bounds[3u] = float_at(game, points + 0x5Cu);
        }
        u32 other = record->fE;
        if ((other & (9u >> i)) != 0u) {
            if (((other >> i) & 1u) != 0u) {
                float upper = float_at(game, points + 0x10u);
                const float current = *bounds;
                if (upper < current) upper = current;
                *bounds = upper;
                other = record->fE;
            }
            if ((other & (8u << i)) != 0u) {
                float lower = float_at(game, points + 0x1Cu);
                const float current = *bounds;
                if (!(lower < current)) lower = current;
                *bounds = lower;
            }
        } else {
            *bounds = float_at(game, points + 0x50u);
        }
        ++bounds;
        points += 4u;
    }
}

// Widens three per-axis maxima and minima by the bounds of a flagged source.
GT_FUNCTION(0x08AF6084u, merge_flagged_bounds, Void, (Game &game, Ptr<float> bounds, Ptr<Object_08AF6084_1> source)) {
    const auto widen = [&game](Ptr<float> at, Ptr<float> from, bool upper) {
        const float candidate = *from;
        const float current = *at;
        const bool below = candidate < current;
        *at = upper ? (below ? current : candidate) : (below ? candidate : current);
    };
    for (u32 axis = 0u; axis != 3u; ++axis) {
        if (((u32(source->axis_mask) >> axis) & 1u) != 0u) {
            u32 sides = source->side_flags;
            if (((sides >> axis) & 1u) != 0u) {
                widen(address_of(bounds[3u]), address_of(source->f28[axis]), true);
                sides = source->side_flags;
            }
            if ((sides & (8u << axis)) != 0u) widen(address_of(bounds[3u]), address_of(source->flagged_second_bounds[axis]), false);
        }
        u32 flags = source->flags;
        if ((flags & (9u >> axis)) != 0u) {
            if (((flags >> axis) & 1u) != 0u) {
                widen(address_of(*bounds), address_of(source->first_bounds[axis]), true);
                flags = source->flags;
            }
            if ((flags & (8u << axis)) != 0u) widen(address_of(*bounds), address_of(source->flagged_first_bounds[axis]), false);
        }
        ++bounds;
    }
}

GT_FUNCTION(0x08AF6434u, func_08AF6434, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7348;
    return methods_08CD7348;
}

GT_FUNCTION(0x08AF6444u, Class_08CD7348_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7348;
    return methods_08CD7348;
}

GT_FUNCTION(0x08AF6454u, Class_08CD7348_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7348;
    operator_delete(game, self);
}

GT_FUNCTION(0x08AF6464u, func_08AF6464, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AF646Cu, func_08AF646C, Float, (Game &)) {
    return 0.0f;
}

// Runs the script byte code of the machine `vm` from `offset` in its code, on a value stack in the frame, until the outer return, the stack
// leaves its bounds or 10000 instructions have run. vm: +0 code, +4 and +8 global tables. `object` answers the two call opcodes.
GT_FUNCTION(0x08AF6474u, run_script_bytecode, Void, (Game &game, Ptr<Object_08AF6474> vm, u32 offset, Ptr<Object_08AF6474_2> object)) {
    enum Opcode : u32 {
        kPushLocal = 0x10u,
        kPushImmediate = 0x11u,
        kPushTable = 0x12u,
        kPopLocal = 0x13u,
        kPopTable = 0x14u,
        kReserve = 0x20u,
        kPushFrameBase = 0x21u,
        kCall = 0x22u,
        kReturn = 0x23u,
        kJumpAbsolute = 0x24u,
        kJumpRelative = 0x25u,
        kJumpZero = 0x26u,
        kJumpNonZero = 0x27u,
        kPop = 0x28u,
        kAdd = 0x30u,
        kSub = 0x31u,
        kMul = 0x32u,
        kDiv = 0x33u,
        kMod = 0x34u,
        kLess = 0x35u,
        kLessEqual = 0x36u,
        kGreater = 0x37u,
        kGreaterEqual = 0x38u,
        kEqual = 0x39u,
        kNotEqual = 0x3Au,
        kNegate = 0x3Bu,
        kIntToFloat = 0x3Cu,
        kAnd = 0x40u,
        kOr = 0x41u,
        kXor = 0x42u,
        kShiftLeft = 0x44u,
        kShiftRight = 0x45u,
        kBitwiseNot = 0x46u,
        kFloatAdd = 0x80u,
        kFloatSub = 0x81u,
        kFloatMul = 0x82u,
        kFloatDiv = 0x83u,
        kFloatMod = 0x84u,
        kFloatLess = 0x85u,
        kFloatLessEqual = 0x86u,
        kFloatGreater = 0x87u,
        kFloatGreaterEqual = 0x88u,
        kFloatEqual = 0x89u,
        kFloatNotEqual = 0x8Au,
        kFloatNegate = 0x8Bu,
        kFloatToInt = 0x8Cu,
        kRandom = 0xA0u,
        kSin = 0xA1u,
        kCos = 0xA2u,
        kTan = 0xA3u,
        kSqrt = 0xA4u,
        kHalfCosine = 0xA5u,
        kPow = 0xB0u,
        kAtan2 = 0xB1u,
        kFraction = 0xB2u,
        kCallWord = 0xC0u,
        kCallFloat = 0xC1u,
    };
    // The prologue spins `v0 = 0x113` down to -1 without touching memory; the next instruction reloads v0 from vm + 0,
    // so the spin has no observable effect and is omitted.
    GT_FRAME(0x490u);

    const u32 stack_low = frame.at(0x10u);
    const u32 stack_high = frame.at(0x410u);
    Ptr<u8> ip = vm->bytecode + offset;
    u32 stack = frame.at(0x14u);
    u32 frame_base = frame.at(0x10u);
    u32 instructions = 0u;

    const auto byte = [&game](Ptr<u8> address) { return u32(*address); };
    const auto half_le = [&game](Ptr<Object_08AF6474_address_half_le> address) {
        return (u32(address->f1) << 8u) | address->f0;
    };
    const auto signed_half_le = [&half_le](Ptr<Object_08AF6474_address_half_le> address) { return static_cast<s32>(static_cast<s16>(static_cast<u16>(half_le(address)))); };

    bool finished = false;
    while (!finished) {
        ++instructions;
        if (instructions == 0x2711u) {
            break;
        }
        if (stack < stack_low) {
            break;
        }
        if (!(stack < stack_high)) {
            break;
        }
        const u32 opcode = byte(ip);
        if (opcode - 0x10u >= 0xB2u) {
            ++ip;
            continue;
        }
        switch (opcode) {
        case kPushLocal: {  // push local[sign-extended 16-bit big-endian index]
            const s32 index = static_cast<s16>(static_cast<u16>((byte(address_of(ip[2u])) << 8u) | byte(address_of(ip[1u]))));
            stack += 4u;
            put(game, stack, word(game, frame_base + static_cast<u32>(index) * 4u));
            ip += 3u;
            break;
        }
        case kPushImmediate: {  // push little-endian immediate
            const u32 immediate = byte(address_of(ip[1u])) | (byte(address_of(ip[2u])) << 8u) | (byte(address_of(ip[3u])) << 16u) | (byte(address_of(ip[4u])) << 24u);
            stack += 4u;
            put(game, stack, immediate);
            ip += 5u;
            break;
        }
        case kPushTable: {  // push global table[15-bit index], bit 15 picks vm[1] over vm[2]
            const u32 index = half_le(ip + 1u);
            const Ptr<u32> table = vm->table[index >> 15u];
            stack += 4u;
            put(game, stack, table[index & 0x7FFFu]);
            ip += 3u;
            break;
        }
        case kPopLocal: {  // pop into local[sign-extended 16-bit big-endian index]
            const s32 index = static_cast<s16>(static_cast<u16>((byte(address_of(ip[2u])) << 8u) | byte(address_of(ip[1u]))));
            const u32 top = word(game, stack);
            stack -= 4u;
            put(game, frame_base + static_cast<u32>(index) * 4u, top);
            ip += 3u;
            break;
        }
        case kPopTable: {  // pop into global table[15-bit index], bit 15 picks vm[1] over vm[2]
            const u32 index = half_le(ip + 1u);
            const Ptr<u32> table = vm->table[index >> 15u];
            const u32 top = word(game, stack);
            stack -= 4u;
            table[index & 0x7FFFu] = top;
            ip += 3u;
            break;
        }
        case kReserve:  // reserve a byte-count of stack words
            stack += byte(address_of(ip[1u])) * 4u;
            ip += 2u;
            break;
        case kPushFrameBase:  // push the frame base one word above the stack pointer and skip a word
            put(game, stack + 4u, frame_base);
            stack += 8u;
            ++ip;
            break;
        case kCall: {  // call: save the return address, frame below it, jump to base + offset
            const u32 arguments = byte(address_of(ip[1u]));
            const u32 target = half_le(ip + 2u);
            const Ptr<Object_08AF6474_slot> slot = stack - arguments * 4u;
            slot->f0 = ip + 4u;
            frame_base = slot - 4u;
            ip = vm->bytecode + target;
            break;
        }
        case kReturn: {  // return: move the top to the caller's argument slot, restore the frame
            if (frame_base == stack_low) {
                finished = true;
                break;
            }
            const u32 arguments = byte(address_of(ip[1u]));
            const u32 top = word(game, stack);
            const Ptr<Object_08AF6474_old_frame> old_frame = frame_base;
            stack = old_frame - 4u;
            put(game, old_frame - arguments * 4u - 4u, top);
            ip = old_frame->ip;
            frame_base = old_frame->frame_base;
            break;
        }
        case kJumpAbsolute:  // jump to base + little-endian 16-bit offset
            ip = vm->bytecode + half_le(ip + 1u);
            break;
        case kJumpRelative:  // jump ip + 3 + sign-extended 16-bit offset
            ip = ip + 3u + static_cast<u32>(signed_half_le(ip + 1u));
            break;
        case kJumpZero: {  // pop, jump when the value is zero
            const s32 offset = signed_half_le(ip + 1u);
            const u32 top = word(game, stack);
            stack -= 4u;
            ip = top == 0u ? address_of(ip[offset + 3u]) : address_of(ip[3u]);
            break;
        }
        case kJumpNonZero: {  // pop, jump when the value is not zero
            const s32 offset = signed_half_le(ip + 1u);
            const u32 top = word(game, stack);
            stack -= 4u;
            ip = top != 0u ? address_of(ip[offset + 3u]) : address_of(ip[3u]);
            break;
        }
        case kPop:  // pop
            stack -= 4u;
            ++ip;
            break;
        case kAdd: {  // add
            const u32 a = word(game, stack - 4u);
            const u32 b = word(game, stack);
            put(game, stack - 4u, a + b);
            stack -= 4u;
            ++ip;
            break;
        }
        case kSub: {  // sub
            const u32 a = word(game, stack - 4u);
            const u32 b = word(game, stack);
            put(game, stack - 4u, a - b);
            stack -= 4u;
            ++ip;
            break;
        }
        case kMul: {  // mul (low 32 bits)
            const u32 a = word(game, stack - 4u);
            const u32 b = word(game, stack);
            put(game, stack - 4u, a * b);
            stack -= 4u;
            ++ip;
            break;
        }
        case kDiv: {  // signed div; a zero divisor pops without touching the word below
            const u32 divisor = word(game, stack);
            if (divisor != 0u) {
                const s32 dividend = s32_at(game, stack - 4u);
                put(game, stack - 4u, static_cast<u32>(quotient(dividend, static_cast<s32>(divisor))));
            }
            stack -= 4u;
            ++ip;
            break;
        }
        case kMod: {  // signed remainder (the div runs even for a zero divisor)
            const s32 dividend = static_cast<s32>(word(game, stack - 4u));
            const s32 divisor = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, static_cast<u32>(remainder(dividend, divisor)));
            stack -= 4u;
            ++ip;
            break;
        }
        case kLess: {  // signed less than
            const s32 a = static_cast<s32>(word(game, stack - 4u)), b = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, a < b ? 1u : 0u);
            stack -= 4u;
            ++ip;
            break;
        }
        case kLessEqual: {  // signed less or equal
            const s32 a = static_cast<s32>(word(game, stack - 4u)), b = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, b < a ? 0u : 1u);
            stack -= 4u;
            ++ip;
            break;
        }
        case kGreater: {  // signed greater than
            const s32 a = static_cast<s32>(word(game, stack - 4u)), b = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, b < a ? 1u : 0u);
            stack -= 4u;
            ++ip;
            break;
        }
        case kGreaterEqual: {  // signed greater or equal
            const s32 a = static_cast<s32>(word(game, stack - 4u)), b = static_cast<s32>(word(game, stack));
            put(game, stack - 4u, a < b ? 0u : 1u);
            stack -= 4u;
            ++ip;
            break;
        }
        case kEqual: {  // equal
            const u32 a = word(game, stack - 4u);
            const u32 b = word(game, stack);
            put(game, stack - 4u, (a ^ b) == 0u ? 1u : 0u);
            stack -= 4u;
            ++ip;
            break;
        }
        case kNotEqual: {  // not equal
            const u32 a = word(game, stack - 4u);
            const u32 b = word(game, stack);
            put(game, stack - 4u, (a ^ b) != 0u ? 1u : 0u);
            stack -= 4u;
            ++ip;
            break;
        }
        case kNegate:  // negate the top word
            put(game, stack, 0u - word(game, stack));
            ++ip;
            break;
        case kIntToFloat:  // integer to float on the top word
            put_float(game, stack, static_cast<float>(static_cast<s32>(word(game, stack))));
            ++ip;
            break;
        case kAnd: {  // and
            const u32 a = word(game, stack - 4u);
            const u32 b = word(game, stack);
            put(game, stack - 4u, a & b);
            stack -= 4u;
            ++ip;
            break;
        }
        case kOr: {  // or
            const u32 a = word(game, stack - 4u);
            const u32 b = word(game, stack);
            put(game, stack - 4u, a | b);
            stack -= 4u;
            ++ip;
            break;
        }
        case kXor: {  // xor
            const u32 a = word(game, stack - 4u);
            const u32 b = word(game, stack);
            put(game, stack - 4u, a ^ b);
            stack -= 4u;
            ++ip;
            break;
        }
        case kShiftLeft:  // logical shift left by one, in place
            put(game, stack, word(game, stack) << 1u);
            ++ip;
            break;
        case kShiftRight:  // arithmetic shift right by one, in place
            put(game, stack, static_cast<u32>(static_cast<s32>(word(game, stack)) >> 1));
            ++ip;
            break;
        case kBitwiseNot:  // bitwise not of the top word, in place (nor $v0, $zero, $v0)
            put(game, stack, ~word(game, stack));
            ++ip;
            break;
        case kFloatAdd: {  // float add
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a + b);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatSub: {  // float sub
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a - b);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatMul: {  // float mul (the PSP's inf * 0 NaN)
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, psp_mul(a, b));
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatDiv: {  // float div; a zero divisor pops without touching the word below
            const float divisor = float_at(game, stack);
            if (divisor != 0.0f) {
                const float dividend = float_at(game, stack - 4u);
                put_float(game, stack - 4u, dividend / divisor);
            }
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatMod: {  // fmod: 0x08B6728C(a, b)
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            const float quotient = compute_float_remainder_checked(game, a, b);
            put_float(game, stack - 4u, quotient);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatLess: {  // float less than
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a < b ? 1.0f : 0.0f);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatLessEqual: {  // float less or equal
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a <= b ? 1.0f : 0.0f);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatGreater: {  // float greater than
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, b < a ? 1.0f : 0.0f);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatGreaterEqual: {  // float greater or equal
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, b <= a ? 1.0f : 0.0f);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatEqual: {  // float equal
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a == b ? 1.0f : 0.0f);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatNotEqual: {  // float not equal
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            put_float(game, stack - 4u, a == b ? 0.0f : 1.0f);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFloatNegate: {  // float negate, in place (sign bit, as neg.s)
            const u32 bits = word(game, stack) ^ (1u << 31u);
            put(game, stack, bits);
            ++ip;
            break;
        }
        case kFloatToInt: {  // float to int (trunc.w.s) stored as word bits, in place
            put(game, stack, truncated_word(float_at(game, stack)));
            ++ip;
            break;
        }
        case kRandom: {  // random: x * 2^-31 * (float)(signed 0x08B7AD4C())
            const float scale = std::bit_cast<float>(0x30000000u);
            float scaled = psp_mul(float_at(game, stack), scale);
            const u32 random = get_random_number_2(game);
            scaled = psp_mul(scaled, static_cast<float>(static_cast<s32>(random)));
            put_float(game, stack, scaled);
            ++ip;
            break;
        }
        case kSin: {  // sin: 0x08B66524
            const float value = float_at(game, stack);
            put_float(game, stack, compute_sine_2(game, value));
            ++ip;
            break;
        }
        case kCos: {  // cos: 0x08B662C4
            const float value = float_at(game, stack);
            put_float(game, stack, compute_cosine_2(game, value));
            ++ip;
            break;
        }
        case kTan: {  // tan: 0x08B66604
            const float value = float_at(game, stack);
            put_float(game, stack, compute_tangent_2(game, value));
            ++ip;
            break;
        }
        case kSqrt: {  // square root
            put_float(game, stack, std::sqrt(float_at(game, stack)));
            ++ip;
            break;
        }
        case kHalfCosine: {  // 0.5 - 0.5 * cos(x)
            const float value = float_at(game, stack);
            const float cosine = compute_cosine_2(game, value);
            put_float(game, stack, psp_mul(cosine, -0.5f) + 0.5f);
            ++ip;
            break;
        }
        case kPow: {  // pow: 0x08B67720(a, b)
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            const float power = raise_to_power_checked(game, a, b);
            put_float(game, stack - 4u, power);
            stack -= 4u;
            ++ip;
            break;
        }
        case kAtan2: {  // atan2: 0x08B66FBC(a, b)
            const float a = float_at(game, stack - 4u), b = float_at(game, stack);
            const float angle = compute_arctangent2_checked(game, a, b);
            put_float(game, stack - 4u, angle);
            stack -= 4u;
            ++ip;
            break;
        }
        case kFraction: {  // fractional part of a / b, computed as (1/b) * (a - b * trunc(a/b))
            const float b = float_at(game, stack);
            const float a = float_at(game, stack - 4u);
            const float reciprocal = 1.0f / b;
            const float ratio = psp_mul(a, reciprocal);
            const u32 truncated = truncated_word(ratio);
            const float whole = static_cast<float>(static_cast<s32>(truncated));
            const float rest = a - psp_mul(b, whole);
            put_float(game, stack - 4u, psp_mul(reciprocal, rest));
            stack -= 4u;
            ++ip;
            break;
        }
        case kCallWord: {  // call object[0][8](object, first16, &global[second15]); bit 15 picks vm[1] over vm[2]
            const u32 first = half_le(ip + 1u);
            const u32 second = half_le(ip + 3u);
            stack += 4u;
            u32 returned = 0u;
            if (object != 0u) {
                const u32 table = vm->table[second >> 15u];
                returned = call_virtual(game, object, 8u, {object, first, table + (second & 0x7FFFu) * 4u}).v0;
            }
            put(game, stack, returned);
            ip += 5u;
            break;
        }
        case kCallFloat: {  // call object[0][12](object, first16, &global[second15]) and push the float result
            const u32 first = half_le(ip + 1u);
            const u32 second = half_le(ip + 3u);
            stack += 4u;
            float returned = 0.0f;
            if (object != 0u) {
                const u32 table = vm->table[second >> 15u];
                float_before(game, 0.0f);  // f0 is 0 at the call: an answer that sets nothing pushes zero
                returned = call_virtual(game, object, 0xCu, {object, first, table + (second & 0x7FFFu) * 4u}).f0;
            }
            put_float(game, stack, returned);
            ip += 5u;
            break;
        }
        default:  // reserved jump-table slots and unassigned bytes: a one-byte nop
            ++ip;
            break;
        }
    }
}

GT_FUNCTION(0x08AF6CE0u, func_08AF6CE0, Word, (Game &game, Ptr<Object_08AF6CE0> texture)) {
    return render::use_texture(game, texture);
}

// func_08AF6D14(p) -> whether the word at p is 0x74585333 (it adds 0x8BA7ACCD and tests for 0).
GT_FUNCTION(0x08AF6D14u, func_08AF6D14, Word, (Game &game, Ptr<Object_08AF6D14> self)) {
    return self->magic + 0x8BA7ACCDu == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AF6E90u, func_08AF6E90, Word, (Game &game, Ptr<Object_0890153C> self)) {
    const Ptr<s16> inner = self->f30;
    if (inner != 0u) return u16_at(game, inner);
    return 1u;
}

// find_entry_index_by_name(this, name) -> the index of the entry (152 bytes, name at +0x94, count at +0x14) whose name
// gt_libc_strcmp matches, or -1.
GT_FUNCTION(0x08AF6EA8u, find_entry_index_by_name, Word, (Game &game, Ptr<Object_088C7844_1> self, Ptr<u8> name)) {
    const auto count = static_cast<s32>(self->entry_count);
    GT_FRAME(0x20u);
    const Ptr<Object_08AF6CE0> entries = self->entries;
    for (s32 i = 0; i < count; ++i) {
        if (gt_libc_strcmp(game, name, entries[i].f94) == 0u) {
            return static_cast<u32>(i);
        }
    }
    return 0xFFFFFFFFu;
}

// Address of the 0x98-byte entry whose u16 id at +0x8C equals a1, or 0.
GT_FUNCTION(0x08AF6F1Cu, find_entry_by_id_2, Word, (Game &game, Ptr<Object_08AF6F1C> table, u32 id)) {
    const u32 count = table->count;
    Ptr<Object_08AF6F1C_result> result = 0u;
    if (count != 0u) {
        Ptr<Object_08AF6F1C_result> entry = table->entries;
        u32 index = 0u;
        do {
            if (entry->id == id) {
                result = entry;
                break;
            }
            ++index;
            ++entry;
        } while (index != count);
    }
    return result;
}

// Lowest non-zero value among the records' table slots.
GT_FUNCTION(0x08AF6F6Cu, get_lowest_nonzero_value, Word, (Game &game, Ptr<Object_08AF6F6C> self)) {
    const u32 count = self->f14;
    s32 lowest = 0;
    if (count != 0u) {
        Ptr<Object_08AF6F6C_record> record = self->records;
        const Ptr<Object_08AF6F6C_slot> table = self->table;
        for (u32 i = 0u; i != count; ++i) {
            const Ptr<Object_08AF6F6C_slot> slot = (static_cast<u32>(record->slot_index) << 5) + table;
            ++record;
            const s32 value = static_cast<s32>(slot->f0);
            if (lowest == 0 || value < lowest) lowest = value;
        }
    }
    return static_cast<u32>(lowest);
}

GT_FUNCTION(0x08AF7030u, reset_records_by_kind, Void, (Game &game, Ptr<Object_0890153C> self, u32 value)) {
    const auto kind = static_cast<s32>(value);
    GT_FRAME(0x20u);
    for (s32 i = 0; i < static_cast<s32>(self->entry_count); ++i) {
        const Ptr<Object_08AF6FE0> entry = self->entries.f0 + static_cast<u32>(i) * 28u;
        if (kind < 0 || u32(entry->record_kind) == static_cast<u32>(kind)) reset_record_state_2(game, entry);
    }
}

GT_FUNCTION(0x08AF70B4u, func_08AF70B4, Void, (Game &game, Ptr<Object_08AF70B4> entry)) {
    const u32 answer = entry->f14 - 1u;
    entry->f14 = answer;
}

// Entry walkers by kind: visit_entries_of_kind (func_08AF70B4), reset_records_by_kind (reset_record_state_2).
GT_FUNCTION(0x08AF70C4u, visit_entries_of_kind, Void, (Game &game, Ptr<Object_08AF70C4> self, u32 value)) {
    const auto kind = static_cast<s32>(value);
    GT_FRAME(0x20u);
    for (s32 i = 0; i < static_cast<s32>(self->entry_count); ++i) {
        const Ptr<Object_08AF70B4> entry = self->entries + static_cast<u32>(i) * 28u;
        if (kind < 0 || u32(entry->kind) == static_cast<u32>(kind)) func_08AF70B4(game, entry);
    }
}

// apply_blended_keyframes(this): apply_blended_keyframe(entry, &material entry's index (12 bytes, +0x2C)) for each 28-byte
// entry at +0x38 (count +0x34).
GT_FUNCTION(0x08AF7214u, apply_blended_keyframes, Void, (Game &game, Ptr<Object_0890153C> self)) {
    GT_FRAME(0x10u);
    for (s32 i = 0; i < static_cast<s32>(self->entry_count); ++i) {
        const Ptr<Object_08AF6FE0> entry = self->entries.f0 + static_cast<u32>(i) * 28u;
        const u32 index = entry->index;
        apply_blended_keyframe(game, entry, self->flag_records.f0 + index * 12u);
    }
}

// Clears the byte at +0xB when the one at +8 is not negative.
GT_FUNCTION(0x08AF7290u, func_08AF7290, Word, (Game &game, Ptr<Object_08AF7290> self)) {
    const s32 state = self->f8;
    if (state >= 0) self->fB = 0u;
    return static_cast<u32>(state);
}

// refresh_video_memory_copy(this): refreshes the cached handle +0x1C (render::copy_to_video_memory / func_08B52814(0x88EB, +0x4,
// +0x0)) unless already valid (bit 7 of +0x8); 0 without +0x0.
GT_FUNCTION(0x08AF72A4u, refresh_video_memory_copy, Void, (Game &game, Ptr<Object_08AF72A4> self)) {
    const Ptr<u8> source = self->source;
    if (source == 0u) {
        self->f1C = 0u;
        return;
    }
    const u32 answer = static_cast<u32>(s8(self->f8));
    if (static_cast<s32>(answer) < 0) return;
    GT_FRAME(0x10u);
    if (self->fB == 0u) {
        const Ptr<Object_0880D054_2> answer_2 = render::copy_to_video_memory(game, 0x88EBu, self->f4, source);
        self->f1C = answer_2;
        self->f8 = static_cast<u8>(self->f8 | 0x80u);
    } else {
        const Ptr<Object_0880D054_2> answer_3 = func_08B52814(game, 0x88EBu, self->f4, source);
        self->f1C = answer_3;
    }
}

// release_video_copy(this): unless bit 5 of the flags byte at +0x8 is set, clears bit 7 (after
// render::free_video_copy(+0x1C) when it was set).
GT_FUNCTION(0x08AF7320u, release_video_copy, Void, (Game &game, Ptr<Object_08AF7320> self)) {
    u32 flags = self->flags;
    const u32 answer = flags & 32u;
    if (answer != 0u) return;
    if ((flags & 0x80u) != 0u) {
        {
            GT_FRAME(0x10u);
            (void)render::free_video_copy(game, self->f1C);
        }
        flags = self->flags;
    }
    const u32 answer_2 = flags & 127u;
    self->flags = static_cast<u8>(answer_2);
}

// Sets or clears bit 5 of the flag byte at +8.
GT_FUNCTION(0x08AF7374u, set_keep_video_copy, Word, (Game &game, Ptr<Object_08AF7374> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    u32 flags = self->flags;
    if (enable != 0u) {
        flags |= 0x20u;
    } else {
        flags &= ~0x20u;
    }
    self->flags = static_cast<u8>(flags);
    return flags;
}

// refresh_video_copy(this): refreshes the cached handle +0x8 (as refresh_video_memory_copy) for the buffer +0x4 of half(+0x2)
// elements of 4 or 2 bytes (byte +0x1 is 3 for 4).
GT_FUNCTION(0x08AF7398u, refresh_video_copy, Void, (Game &game, Ptr<Object_08AF7398> self)) {
    const u32 flags = self->flags;
    if (static_cast<s8>(flags) < 0) return;
    const u32 element = self->f1 != 3u ? 2u : 4u;
    const u32 size = element * self->f2;
    {
        bool first = (flags & 1u) != 0u;
        u32 data = self->f4;
        Ptr<Object_08AF7398_out> out = address_of(self->output);
        GT_FRAME(0x10u);
        const u32 answer = call_address(game, first ? 0x08B527B4u : 0x08B52814u, {0x88EBu, size, data}).v0;
        out->f0 = answer;
        if (first) self->flags = static_cast<u8>(self->flags | 0x80u);
    }
}

// release_video_copy_2(this): clears bit 7 of the first byte, calling render::free_video_copy(the word at +0x8) first
// when it is set.
GT_FUNCTION(0x08AF7420u, release_video_copy_2, Word, (Game &game, Ptr<Object_08AF7420> self)) {
    u32 value = self->f0;
    if ((value & 0x80u) != 0u) {
        {
            GT_FRAME(0x10u);
            (void)render::free_video_copy(game, self->f8);
        }
        value = self->f0;
    }
    self->f0 = static_cast<u8>(value & 0x7Fu);
    return value & 0x7Fu;
}

// rebase_and_advance_counter(this, rect): clamp_rect_relocation_step(rect, this + 0x94), then advance_nonzero_counter(this, rect[0], rect[2],
// rect[1], rect[3]).
GT_FUNCTION(0x08AF7460u, rebase_and_advance_counter, Void, (Game &game, Ptr<Object_08AF7460> self, Ptr<Object_08AF7460_1> rect)) {
    {
        GT_FRAME(0x10u);
        clamp_rect_relocation_step(game, rect, self + 0x94u);
    }
    advance_nonzero_counter(game, self, rect->self_delta, rect->old_self, rect->base_delta, rect->old_base);
}

GT_FUNCTION(0x08AF74ACu, visit_entries_with_flag, Word, (Game &game, Ptr<Object_08AF74AC> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08C40088, local_30, 0x30u);
    const u32 count = static_cast<u16>(self->count);
    const u32 begin = self->f1C;
    const u32 end = begin + (count << 5);
    const u32 vtable = 0x08AF7374u;
    put(game, frame.at(0x00u), vtable);
    put(game, frame.at(0x04u), 0u);
    put8(game, frame.at(0x08u), static_cast<u8>(flag));
    put(game, frame.at(0x18u), vtable);
    put(game, frame.at(0x1Cu), 0u);
    put8(game, frame.at(0x20u), static_cast<u8>(flag));
    return visit_entries_copy_range_header(game, &local_30, begin, end, frame.at(0u));
}

// 0x08AF75DC (a0 = object): call_method_on_entry_rows(base, base + (index << 5), block) with base = object[+0x1C], index = the halfword at +0x16
// and block = { 0x08AF7290, 0 } on the stack.
GT_FUNCTION(0x08AF75DCu, call_method_on_entries, Word, (Game &game, Ptr<Object_08AF75DC> self)) {
    GT_FRAME(0x30u);
    const u32 index = self->index;
    const u32 base = self->base;
    const u32 block = frame.at(0u);
    put(game, block, 0x08AF7290u);
    put(game, block + 4u, 0u);
    return static_cast<u32>(call_method_on_entry_rows(game, base, base + (index << 5), block));
}

// rebase_and_mark_nonempty(this, x): clamp_element_flag_relocation(x, this); marks the byte at +0xB when x's range (+0x0 / +0x4,
// or +0xC set) is not empty.
GT_FUNCTION(0x08AF7684u, rebase_and_mark_nonempty, Void, (Game &game, Ptr<Object_08AF7684> self, Ptr<Object_08AF7460_1> x)) {
    {
        GT_FRAME(0x10u);
        (void)clamp_element_flag_relocation(game, x, self);
    }
    const u32 answer = x->old_base;
    const u32 value = x->base_delta;
    if (answer == 0u && value == 0u) return;
    const u32 first = x->self_delta;
    if (first != value) self->is_nonempty = 1u;
}

GT_FUNCTION(0x08AF76E8u, func_08AF76E8, Void, (Game &game, u32 object, Ptr<Object_08AF7460_1> limits)) {
    func_08C4063C(game, limits, (object + 0x4u));
}

// func_08AF76F8(this, x): rebase_array_and_elements(x, this + 8, the half +0x4) (tail call).
GT_FUNCTION(0x08AF76F8u, func_08AF76F8, Void, (Game &game, Ptr<Object_08AF76F8> self, Ptr<Object_08AF7460_1> delta)) {
    rebase_array_and_elements(game, delta, self + 8u, self->count);
}

GT_FUNCTION(0x08AF770Cu, func_08AF770C, Void, (Game &game, u32 object, Ptr<Object_08AF7460_1> limits)) {
    func_08C407B4(game, limits, (object + 0x4u));
}

// relocate_track_block(this, base): relocates a loaded track block to its new address and data base — the pointer
// fields (+0xC, +0x18, +0x1C, +0x28, +0x2C, +0x30, +0x38, counts beside them) fixed by the
// clamp_rect_relocation_step family from {this - old this, base - old base}.
GT_FUNCTION(0x08AF771Cu, relocate_track_block, Void, (Game &game, Ptr<Object_0890153C> self, u32 base)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0890153C> old_self = self->old_self;
    const u32 old_base = self->old_base;
    GT_LOCAL(Object_08AF7460_1, delta, 0u);
    delta.base_delta = base - old_base;
    delta.self_delta = self - old_self;
    delta.old_base = old_base;
    delta.old_self = old_self;
    if (base == 0u) {
        delta.old_base = 0u;
        delta.base_delta = 0u;
    }
    self->old_base = base;
    self->old_self = self;
    (void)clamp_rect_relocation_step(game, &delta, self + 0xCu);
    (void)rebase_counter_record_array(game, &delta, address_of(self->texture_entries), self->texture_count);
    (void)rebase_marked_record_array(game, &delta, address_of(self->texture_rows), self->row_count);
    (void)rebase_array_and_elements_2(game, address_of(delta), self + 0x28u, self->f24);
    (void)rebase_flag_record_array(game, &delta, address_of(self->flag_records), self->flag_record_count);
    (void)select_relocated_request_base(game, pointer_cast<Object_08C401C4>(&delta), self + 0x30u);
    rebase_entry_array(game, &delta, address_of(self->entries), self->entry_count);
}

// advance_entries_by_kind(this, kind, x): advance_along_segments(entry, x) for each 28-byte entry of `kind` (all for a
// negative kind).
GT_FUNCTION(0x08AF7A70u, advance_entries_by_kind, Void, (Game &game, Ptr<Object_08AF7A70> self, u32 flag, float x)) {
    const auto kind = static_cast<s32>(flag);
    GT_FRAME(0x30u);
    for (s32 i = 0; i < static_cast<s32>(self->entry_count); ++i) {
        const Ptr<Object_08AF77DC> entry = self->f38 + static_cast<u32>(i) * 28u;
        if (kind < 0 || u32(entry->kind) == static_cast<u32>(kind))
            advance_along_segments(game, entry, x);
    }
}

// True when the value lies in the global range.
GT_FUNCTION(0x08AF7C24u, is_value_in_range, Word, (Game &game, s32 high_side)) {
    const s32 low_side = static_cast<s32>(static_cast<u32>(high_side));
    u32 inside = 1u;
    if (low_side < static_cast<s32>(g_range_low)) inside = 0u;
    else if (static_cast<s32>(g_range_high) < high_side) inside = 0u;
    return inside;
}

// True when the interval [a0, a1] touches the global range.
GT_FUNCTION(0x08AF7C58u, does_interval_overlap_range, Word, (Game &game, s32 high_side, s32 low_side)) {
    u32 inside = 1u;
    if (low_side < static_cast<s32>(g_range_low)) inside = 0u;
    else if (static_cast<s32>(g_range_high) < high_side) inside = 0u;
    return inside;
}

// bind_sprite_texture(i): draws sprite i of the table at 0x08D471C4 (16 bytes each, i offset by 0x08D471BC) with
// the GU calls — unless an owner is set (0x08D471C0), which draws its own 152-byte entry (func_08AF6CE0).
GT_FUNCTION(0x08AF7CC4u, bind_sprite_texture, Void, (Game &game, u32 sprite_index)) {
    const u32 index = g_sprite_index_base + sprite_index;
    if (const Ptr<Object_08AF7CC4_owner> owner = g_sprite_owner; owner != 0u) {
        func_08AF6CE0(game, owner->f18 + index * 152u);
        return;
    }
    if (static_cast<s32>(index) >= 4) return;
    const Ptr<Object_08AF7CC4_entry> entry = &g_sprite_entries + (index << 4);
    const u32 answer = entry->texture_id;
    if (answer == 0u) return;
    {
        GT_FRAME(0x10u);
        (void)render::resend_texture(game, 0xFFFFFFFFu);
        (void)render::set_texture(game, 0u, entry->texture_id, entry->texture_format, entry->f4);
        (void)render::set_texture_size(game, 0u, entry->f4, entry->height);
        (void)render::set_texture_scale(game, 1.0f, 1.0f);
        (void)render::set_texture_offset(game, 0.0f, 0.0f);
        for (const auto [state, value] : {std::pair{3u, 1u}, std::pair{4u, 1u}, std::pair{2u, 0x8000u}, std::pair{0u, 0u},
                                          std::pair{8u, 0u}})
            (void)render::set_texture_option(game, state, value);
    }
    render::set_texture_option(game, 9u, 0u);
}

// Sets the global vector at 0x08D47204.
GT_FUNCTION(0x08AF7DF4u, func_08AF7DF4, Void, (Game &game, float x, float y, float z)) {
    constexpr u32 kGlobalVec3 = &g_fog_colour_scale;
    put(game, kGlobalVec3 + 0x8u, std::bit_cast<u32>(z));
    put(game, kGlobalVec3, std::bit_cast<u32>(x));
    put(game, kGlobalVec3 + 0x4u, std::bit_cast<u32>(y));
}

// render::set_fog_colour with each part of the colour multiplied by the global scale.
GT_FUNCTION(0x08AF7E0Cu, set_scaled_fog_colour, Void, (Game &game, float red, float green, float blue)) {
    constexpr u32 kScaleBy = &g_fog_colour_scale;
    const float scaled_blue = hot::psp_mul(float_at(game, kScaleBy + 0x8u), blue);
    const float scaled_red = hot::psp_mul(float_at(game, kScaleBy), red);
    const float scaled_green = hot::psp_mul(float_at(game, kScaleBy + 0x4u), green);
    render::set_fog_colour(game, scaled_red, scaled_green, scaled_blue);
}

GT_FUNCTION(0x08AF7E30u, func_08AF7E30, Word, (Game &game)) {
    return g_08D47290;
}

GT_FUNCTION(0x08AF7E3Cu, func_08AF7E3C, Word, (Game &game)) {
    return g_08D4728C;
}

GT_FUNCTION(0x08AF7E48u, func_08AF7E48, Word, (Game &game)) {
    return g_08D47288;
}

// Clears five global words.
GT_FUNCTION(0x08AF7E54u, clear_five_globals, Void, (Game &game)) {
    g_08D47290 = 0u;
    g_08D47278 = 0u;
    g_08D4727C = 0u;
    g_08D4728C = 0u;
    g_08D47288 = 0u;
}

GT_FUNCTION(0x08AF7E84u, func_08AF7E84, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08AF7E8Cu, func_08AF7E8C, Float, (Game &)) {
    return 0.0f;
}

// Stores the byte value at 0x08D47275.
GT_FUNCTION(0x08AF7E94u, func_08AF7E94, Word, (Game &game, u32 value)) {
    g_08D47275 = static_cast<u8>(value);
    return 0x08D40000u;
}

// Stores the byte value at 0x08D47274.
GT_FUNCTION(0x08AF7EA0u, func_08AF7EA0, Word, (Game &game, u32 value)) {
    g_08D47274 = static_cast<u8>(value);
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7EACu, func_08AF7EAC, Void, (Game &game, float value)) {
    gt::bits(g_threshold_band) = std::bit_cast<u32>(value);
}

// Sets the word at 0x08D472B0 to 1.
GT_FUNCTION(0x08AF7EB8u, func_08AF7EB8, Word, (Game &game)) {
    g_script_mode = 1u;
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7EC8u, func_08AF7EC8, Word, (Game &game)) {
    g_script_mode = 0u;
    return ((data_08D4F2B0) & 0xFFFF0000u);
}

// Is the global state equal to 1.
GT_FUNCTION(0x08AF7ED4u, func_08AF7ED4, Word, (Game &game)) {
    return g_script_mode == 1u ? 1u : 0u;
}

GT_FUNCTION(0x08AF7EE8u, func_08AF7EE8, Void, (Game &game, u32 value)) {
    g_08D472B4 = value;
}

// Stores the byte value at 0x08D472B8.
GT_FUNCTION(0x08AF7EF4u, func_08AF7EF4, Word, (Game &game, u32 value)) {
    g_08D472B8 = static_cast<u8>(value);
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7F00u, func_08AF7F00, Word, (Game &game, u32 value)) {
    const u32 result = g_size_on_screen_scale;
    g_size_on_screen_scale = value;
    return result;
}

// Stores four floats into globals.
GT_FUNCTION(0x08AF7F10u, set_band_parameters, Void, (Game &game, float first, float second, float third, float fourth)) {
    g_band_scale_factor = first;
    g_band_exponent = second;
    g_band_ratio = third;
    g_band_step_divisor = fourth;
}

GT_FUNCTION(0x08AF7F34u, func_08AF7F34, Void, (Game &game, u32 value)) {
    g_band_position_limit = value;
}

// Stores the byte value at 0x08CE0A0C.
GT_FUNCTION(0x08AF7F40u, func_08AF7F40, Word, (Game &game, u32 value)) {
    g_08CE0A0C = static_cast<u8>(value);
    return 0x08CE0000u;
}

// Stores the byte value at 0x08D47214.
GT_FUNCTION(0x08AF7F4Cu, func_08AF7F4C, Word, (Game &game, u32 value)) {
    g_08D47214 = static_cast<u8>(value);
    return 0x08D40000u;
}

// func_0895DC6C with other constants:
GT_FUNCTION(0x08AF7F58u, func_08AF7F58, Word, (Game &game)) {
    return g_08D47214;
}

// Stores the byte value at 0x08D47213.
GT_FUNCTION(0x08AF7F64u, func_08AF7F64, Word, (Game &game, u32 value)) {
    g_08D47213 = static_cast<u8>(value);
    return 0x08D40000u;
}

// Stores the byte value at 0x08D47212.
GT_FUNCTION(0x08AF7F70u, func_08AF7F70, Word, (Game &game, u32 value)) {
    g_08D47212 = static_cast<u8>(value);
    return 0x08D40000u;
}

// Stores the byte value at 0x08D47211.
GT_FUNCTION(0x08AF7F7Cu, func_08AF7F7C, Word, (Game &game, u32 value)) {
    g_08D47211 = static_cast<u8>(value);
    return 0x08D40000u;
}

// Stores the byte value at 0x08D47210.
GT_FUNCTION(0x08AF7F88u, func_08AF7F88, Word, (Game &game, u32 value)) {
    g_08D47210 = static_cast<u8>(value);
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7F94u, func_08AF7F94, Word, (Game &game)) {
    return g_08D47212;
}

// Stores the byte value at 0x08D47259.
GT_FUNCTION(0x08AF7FA0u, func_08AF7FA0, Word, (Game &game, u32 value)) {
    g_08D47259 = static_cast<u8>(value);
    return 0x08D40000u;
}

GT_FUNCTION(0x08AF7FACu, func_08AF7FAC, Word, (Game &game)) {
    return g_08D47259;
}

// Increments a global counter.
GT_FUNCTION(0x08AF7FB8u, func_08AF7FB8, Word, (Game &game)) {
    const u32 count = g_track_stamp + 1u;
    g_track_stamp = count;
    return count;
}

GT_FUNCTION(0x08AF7FCCu, func_08AF7FCC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AF7FD4u, func_08AF7FD4, Word, (Game &game, Ptr<Object_08AF7FD4> self)) {
    return self->magic_value + 0xB2BBB3CDu == 0u ? 1u : 0u;
}

// Fills a descriptor at a1 from the header at a0: +0 points to a0, +0xC to a1+0x30, and +0x14 / +0x10
// advance by the two 16-bit counts at a0+0x20 and a0+0x1E (times 4); v0 = a1.
GT_FUNCTION(0x08AF7FF8u, init_descriptor_from_header, Word, (Game &game, Ptr<Object_088853F0_1> header, Ptr<Object_08AF7FF8_1> out)) {
    u32 cursor = out + 0x30u;
    out->float_pool = cursor;
    cursor += static_cast<u32>(header->word_count) << 2;
    out->handler_table = cursor;
    const u32 second = static_cast<u32>(header->named_entry_count);
    out->header = header;
    cursor += second << 2;
    out->f10 = cursor;
    return out;
}

} // namespace gt::game
