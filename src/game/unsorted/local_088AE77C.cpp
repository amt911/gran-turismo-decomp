// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void put_slot(Game &game, const GuestFrame &frame, u32 offset, float value) {
    put_float(game, frame.at(offset), value);
}

} // namespace

// 0x088AE77C (a0 = object): advances one object's motion state. It builds a rotation basis at sp+0x5C, the
// per-index record's transform at sp+0x30 (0x088AB868), a scaled vector (0x08B4A560), a direction at sp+0x28
// (0x088AD4C4), a second at sp+0x40 (0x088ACA78) and a third at sp+0x38 (0x08B4AD90), combines them
// (0x088AD340), marks and seeds the per-index record at +0x90..+0x98, scales and clamps the accumulator at +0x44,
// builds a matrix at sp+0xD0, applies four rotations to it, multiplies it twice into sp+0xBC and writes the
// resulting axis at +0x40C..+0x414 and +0x418; then, when the pointer at +0x3FC is set, it turns yaw/pitch/roll
// into a matrix at sp+0xBC and writes the position at +0x400..+0x408. f0 returns the square root of 0x08B4A708's
// measurement. The scratch floats live in the frame at the offsets the original uses.
GT_FUNCTION(0x088AE77Cu, update_motion_state, Float, (Game &game, Ptr<Object_088AB42C> self)) {
    Frame frame(game, 0x150u);
    const Ptr<Object_088AB868_2> self_3c = address_of(self->motion);
    compute_sine_and_cosine(game, frame.at(0u), frame.at(4u), self->pose.angle);  // a1 = sp+4 (the cosine out), set at 0x088AE784
    const float base_0 = float_at(game, frame.at(0u));
    const float base_1 = float_at(game, frame.at(4u));
    put_slot(game, frame, 0x60u, base_0);
    put_slot(game, frame, 0x64u, -base_0);
    put_slot(game, frame, 0x54u, -base_0);
    put_slot(game, frame, 0x68u, base_1);
    put_slot(game, frame, 0x4Cu, base_1);
    put_slot(game, frame, 0x50u, base_0);
    put_slot(game, frame, 0x58u, base_1);
    put_slot(game, frame, 0x5Cu, base_1);
    func_08B4D0C8(game, frame.at(0x5Cu));
    const u32 index = bits(self->contact_result.f8);
    const Ptr<Object_088AE77C_record_40> record_40 = self + (index << 5) + (index << 3);  // index * 40
    multiply_matrix2_by_perpendicular(game, frame.at(0x30u), frame.at(0x4Cu), address_of(record_40->f284));
    put_slot(game, frame, 0x10u, float_at(game, frame.at(0x30u)));
    put_slot(game, frame, 0x14u, float_at(game, frame.at(0x34u)));
    scale_vector2(game, frame.at(0x10u), self->motion.fC);
    put_slot(game, frame, 0x18u, self->motion.x);
    put_slot(game, frame, 0x1Cu, self->motion.y);
    subtract_vector2(game, frame.at(0x18u), frame.at(0x18u), frame.at(0x10u));
    put_slot(game, frame, 0x28u, float_at(game, frame.at(0x18u)));
    put_slot(game, frame, 0x2Cu, float_at(game, frame.at(0x1Cu)));
    compute_single_body_impulse(game, self, frame.at(0x20u), frame.at(0x4Cu), frame.at(0x28u));
    compute_capped_projection_direction(game, self, frame.at(0x20u), frame.at(0x28u), frame.at(0x40u));
    multiply_matrix2_by_vector_copy(game, frame.at(0x38u), frame.at(0x5Cu), frame.at(0x20u));
    put_slot(game, frame, 0x24u, float_at(game, frame.at(0x24u)) + float_at(game, frame.at(0x44u)));
    put_slot(game, frame, 0x20u, float_at(game, frame.at(0x20u)) + float_at(game, frame.at(0x40u)));
    advance_point_along_direction(game, self);
    const u32 index_after = bits(self->contact_result.f8);
    const Ptr<Object_088AE77C_record_68> record_68 = self + (index_after << 6) + (index_after << 2);  // index * 68
    record_68->flags |= 1u;
    if (record_68->point == 0u) {
        record_68->point = bits(self->contact_result.fC);
        record_68->contact_result_x = self->contact_result.x;
        record_68->contact_result_y = self->contact_result.y;
    }
    const float rate = self->mass;
    put_slot(game, frame, 0x8u, float_at(game, frame.at(0x20u)));
    put_slot(game, frame, 0xCu, float_at(game, frame.at(0x24u)));
    scale_vector2(game, frame.at(0x8u), 1.0f / rate);  // asm 0x088AE964: div.s f12, 1.0, f12 (f12 = 1 / rate)
    add_vector2(game, address_of(self_3c->x), address_of(self_3c->x), frame.at(0x8u));
    const float before = self->motion.f8;
    const float updated = before + hot::psp_mul(float_at(game, frame.at(0x48u)), 1.0f / self->mass);
    self->motion.f8 = updated;
    if (0.0f <= before) {
        if (updated < 0.0f) self->motion.f8 = 0.0f;
    } else if (0.0f < updated) {
        self->motion.f8 = 0.0f;
    }
    const float axis_x = record_68->contact_result_x;
    const float axis_z = record_68->contact_result_y;
    put_slot(game, frame, 0x70u, 0.0f);
    put_slot(game, frame, 0x6Cu, -axis_z);
    put_slot(game, frame, 0x74u, -axis_x);
    put_slot(game, frame, 0x78u, 0.0f);
    func_08B4E648(game, frame.at(0xD0u));
    const float angle_1 = blend_base_z_by_progress(game, bits(self->contact_result.f1C), 0.0f);
    rotate_about_y(game, frame.at(0xD0u), angle_1);
    const float angle_2 = func_08956338(game, bits(self->contact_result.f1C), 0.0f);
    rotate_about_x(game, frame.at(0xD0u), angle_2);
    const float angle_3 = blend_owner_third_value_by_progress(game, bits(self->contact_result.f1C), 0.0f);
    rotate_about_z(game, frame.at(0xD0u), -angle_3);
    func_08B4E724(game, frame.at(0xD0u), frame.at(0xD0u));
    put_slot(game, frame, 0x7Cu, float_at(game, frame.at(0xD4u)));
    put_slot(game, frame, 0x80u, float_at(game, frame.at(0xE4u)));
    put_slot(game, frame, 0x84u, float_at(game, frame.at(0xF4u)));
    put_slot(game, frame, 0x88u, float_at(game, frame.at(0x104u)));
    cross_vector3(game, frame.at(0xBCu), frame.at(0x6Cu), frame.at(0x7Cu));
    put_slot(game, frame, 0x8Cu, float_at(game, frame.at(0xBCu)));
    put_slot(game, frame, 0x90u, float_at(game, frame.at(0xC0u)));
    put_slot(game, frame, 0x94u, float_at(game, frame.at(0xC4u)));
    cross_vector3(game, frame.at(0xBCu), frame.at(0x7Cu), frame.at(0x8Cu));
    // The original keeps self + 0x40C in a register and stores at +0, +4 and +8 of it.
    put_float(game, self + 0x40Cu, float_at(game, frame.at(0xBCu)));
    self->normal_y = float_at(game, frame.at(0xC4u));
    put_float(game, self + 0x40Cu + 4u, float_at(game, frame.at(0xC0u)));
    put_slot(game, frame, 0xA4u, float_at(game, frame.at(0xC4u)));
    put_slot(game, frame, 0xA0u, float_at(game, frame.at(0xC0u)));
    put_slot(game, frame, 0x9Cu, float_at(game, frame.at(0xBCu)));
    put_slot(game, frame, 0xA8u, 0.0f);
    const float probe = dot_vector2(game, frame.at(0x20u), frame.at(0x20u));
    self->impulse_strength = probe;
    put_slot(game, frame, 0xB0u, self->motion.f8);
    put_slot(game, frame, 0xACu, 0.0f);
    put_slot(game, frame, 0xB4u, 0.0f);
    put_slot(game, frame, 0xB8u, 0.0f);
    const float measured = dot_vector4(game, frame.at(0x9Cu), frame.at(0xACu));
    const float speed = self->motion.f8;
    if (0.0f < speed && measured < 0.0f) self->motion.f8 = speed + hot::psp_mul(measured, speed);
    const u32 index_advance = bits(self->contact_result.f8);
    const Ptr<Object_088AE77C_record_advance> record_advance = self + (index_advance << 5) + (index_advance << 3);  // index * 40
    const float advance_base = self->motion.fC;
    const float advance = cross_vector2(game, address_of(record_advance->f284), frame.at(0x38u));
    self->motion.fC = advance_base + hot::psp_mul(advance, 1.0f / self->inertia);
    if (bits(self->contact_result.f1C) != 0u) {
        const u32 index_entry = bits(self->contact_result.f8);
        const Ptr<Object_088AE77C_record_entry> record_entry = self + (index_entry << 6) + (index_entry << 2);  // index * 68
        const float entry_0 = record_entry->f68;
        const float entry_1 = record_entry->f64;
        put_slot(game, frame, 0x70u, 0.0f);
        put_slot(game, frame, 0x6Cu, entry_1);
        put_slot(game, frame, 0x74u, -entry_0);
        const float yaw = blend_base_vector_x(game, bits(self->contact_result.f1C), 0.0f);
        const float pitch = blend_base_vector_z(game, bits(self->contact_result.f1C), 0.0f);
        const float roll = blend_base_vector_y(game, bits(self->contact_result.f1C), 0.0f);
        quaternion_from_euler_add_w(game, frame.at(0xBCu), yaw, pitch, -roll);
        func_08B4BAA8(game, frame.at(0xBCu), frame.at(0x6Cu));
        const float x = float_at(game, frame.at(0x6Cu)) + self->wheel_pose.x;
        self->contact_result.offer = x;
        const float y = float_at(game, frame.at(0x70u)) + self->wheel_pose.fC;
        const float reach = func_089552E8(game, bits(self->contact_result.f1C));
        // s0 = self + 0x400 in the original; +4 and +8 are stores off it.
        put_float(game, self + 0x400u + 4u, y + hot::psp_mul(reach, float_of(0x3E99999Au)));
        put_float(game, self + 0x400u + 8u, float_at(game, frame.at(0x74u)) - self->wheel_pose.y);
        self->f43F = 1u;
    }
    const float length = func_08B4A708(game, frame.at(0x20u));
    return std::sqrt(length);
}

} // namespace gt::game
