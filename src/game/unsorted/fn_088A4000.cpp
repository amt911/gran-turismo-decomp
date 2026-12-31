// Functions from 088A4000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// set_car_parameter_2(this): CarParameter::deep_copy(this + 0x8), then cache_car_color_and_name(this) (tail call).
GT_FUNCTION(0x088A403Cu, set_car_parameter_2, Void, (Game &game, Ptr<Object_088A3710> self, Ptr<Object_0881AFA0_1> source)) {
    {
        GT_FRAME(0x10u);
        (void)CarParameter_deep_copy(game, address_of(self->car_parameters), source);
    }
    cache_car_color_and_name(game, pointer_cast<Object_088A3654>(self));
}

// has_same_car_code_2(this) -> has_same_car_code(this + 8).
GT_FUNCTION(0x088A41CCu, has_same_car_code_2, Word, (Game &game, Ptr<Object_088A41CC> holder, u32 item)) {
    GT_FRAME(0x10u);
    return has_same_car_code(game, address_of(holder->car_code), item);
}

// Stores the value at +0x2FC and passes on the member at +8.
GT_FUNCTION(0x088A41E8u, func_088A41E8, Word, (Game &game, Ptr<Object_088A41E8> self, u32 color)) {
    self->color = color;
    const u32 car_parameter = self + 0x8u;
    return CarParameter_set_color(game, car_parameter, color);
}

GT_FUNCTION(0x088A41F4u, func_088A41F4, Word, (Game &game, Ptr<Object_088A41F4> self)) {
    return self->f2FC;
}

GT_FUNCTION(0x088A41FCu, Class_08CC29A8_is_car_state_flag_set, Word, (Game &game, Ptr<Object_088A3654> self)) {
    GT_FRAME(0x10u);
    return is_car_state_flag_set(game, self);
}

GT_FUNCTION(0x088A4218u, get_member_flag_if_enabled, Word, (Game &game, Ptr<Object_088A4218> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (call_pointer(game, self->method_table->f64, {self}).v0 != 0u && self->enabled_flag != 0u)
        result = self->member_data->f43F;
    return result;
}

// get_enabled_member_data(this) -> this->+0x1E4 + 0x400 when get_member_flag_if_enabled(this) holds, else 0.
GT_FUNCTION(0x088A4264u, get_enabled_member_data, Word, (Game &game, Ptr<Object_088A4218> self)) {
    GT_FRAME(0x10u);
    return get_member_flag_if_enabled(game, self) != 0u ? self->member_data + 0x400u : 0u;
}

GT_FUNCTION(0x088A429Cu, func_088A429C, Word, (Game &game, Ptr<Object_088A4218> self)) {
    return self->member_data + static_cast<std::uint32_t>(1036);
}

GT_FUNCTION(0x088A42A8u, func_088A42A8, Float, (Game &game, Ptr<Object_088A4218> self)) {
    return self->member_data->f418;
}

GT_FUNCTION(0x088A42B4u, func_088A42B4, Word, (Game &)) {
    return 0u;
}

// Class_08CC29A8_set_or_derive_transform(this, const float *matrix): copies the matrix (16 floats to +0x278) and its position row to
// +0x2B8; without one, takes the position (+0x2A8.. via blend_key_vector_x / blend_key_vector_y / blend_key_vector_z) and
// direction (blend_base_vector_x / blend_base_vector_z / blend_base_vector_y) of the attached path (+0x18), or resets both
// (identity from func_08B4E648, the virtual +0x30).
GT_FUNCTION(0x088A42BCu, Class_08CC29A8_set_or_derive_transform, Void, (Game &game, Ptr<Object_088A3654> self, Ptr<Object_088A42BC_1> matrix)) {
    if (matrix != 0u) {
        for (u32 i = 0u; i < 16u; ++i) bits(self->sub_object.f190.matrix.fC8[i]) = matrix->matrix[i];
        bits(self->sub_object.f190.matrix.fC8[16u]) = matrix->matrix[12u];
        bits(self->sub_object.f190.matrix.fC8[19u]) = matrix->matrix[15u];
        bits(self->sub_object.f190.matrix.fC8[17u]) = matrix->matrix[13u];
        bits(self->sub_object.f190.matrix.fC8[18u]) = matrix->matrix[14u];
        return;
    }
    GT_FRAME(0x60u);
    if (self->car == 0u) {
        (void)func_08B4E648(game, frame.at(0u));
        call_pointer(game, word(game, self->method_table[0u] + 48u), {self, frame.at(0u)});
        for (u32 at = 696u; at <= 724u; at += 4u) put(game, self + at, 0u);
        return;
    }
    const auto sample = [&](u32 function) { return call_address(game, function, {self->car}, {0.0f}).f0; };
    self->sub_object.f190.matrix.fC8[12u] = sample(0x08956184u);
    self->sub_object.f190.matrix.fC8[13u] = sample(0x08956098u);
    self->sub_object.f190.matrix.fC8[14u] = sample(0x0895601Cu);
    const float px = sample(0x08956184u), py = sample(0x08956098u), pz = sample(0x0895601Cu);
    self->sub_object.f190.matrix.fC8[16u] = px;
    self->sub_object.f190.matrix.fC8[17u] = py;
    self->sub_object.f190.matrix.fC8[19u] = 0.0f;
    self->sub_object.f190.matrix.fC8[18u] = pz;
    const float dx = sample(0x08956200u), dy = sample(0x089562D0u), dz = sample(0x08956268u);
    self->sub_object.f190.matrix.fC8[20u] = dx;
    self->sub_object.f190.matrix.fC8[21u] = dy;
    self->sub_object.f190.matrix.fC8[22u] = dz;
    self->sub_object.f190.matrix.fC8[23u] = 0.0f;
}

GT_FUNCTION(0x088A444Cu, get_car_velocity, Void, (Game &game, Ptr<Object_088A444C> self, Ptr<Object_088A444C_1> object)) {
    GT_FRAME(0x10u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, self + offset, 0u);
    const Ptr<Car> owner = object->owner;
    if (owner != 0u) get_velocity(game, owner, self);
}

// Class_08CC29A8_reset_at_position_and_angles(this, const float pos[3], const float angles[3]): reset_entry_tables_2(+0x20, +0x18), then this's
// virtual +0x30 gets the transform at pos rotated by the three angles (rotate_about_x / rotate_about_y /
// rotate_about_z), and call_virtual_and_set_flag(this).
GT_FUNCTION(0x088A4498u, Class_08CC29A8_reset_at_position_and_angles, Void, (Game &game, Ptr<Object_088A3654> self, u32 pos, Ptr<Vector3> angles)) {
    GT_FRAME(0x50u);
    (void)reset_entry_tables_2(game, address_of(self->sub_object), self->car);
    const u32 matrix = frame.at(0u);
    for (u32 k = 0u; k < 12u; k += 4u) put(game, matrix + 48u + k, word(game, pos + k));
    put_float(game, matrix + 60u, 1.0f);
    for (const u32 at : {0u, 20u, 40u}) put_float(game, matrix + at, 1.0f);
    for (const u32 at : {16u, 32u, 4u, 36u, 8u, 24u, 12u, 28u, 44u}) put(game, matrix + at, 0u);
    (void)rotate_about_x(game, matrix, angles->x);
    (void)rotate_about_y(game, matrix, angles->y);
    (void)rotate_about_z(game, matrix, angles->z);
    call_pointer(game, word(game, self->method_table[0u] + 48u), {self, matrix});
    call_virtual_and_set_flag(game, self);
}

GT_FUNCTION(0x088A4630u, do_nothing, Void, (Game &, Ptr<Object_088A444C_1> object)) {
}

// do_nothing with other constants:
GT_FUNCTION(0x088A464Cu, Class_08CC29A8_get_car_state_first_float, Float, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> answer = self->car;
    if (answer != 0u) {
        const Ptr<CarState> answer_2 = answer->state;
        return answer_2->f6D8; }
    return 0.0f;
}

GT_FUNCTION(0x088A4668u, Class_08CC29A8_get_car_state_second_float, Float, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> answer = self->car;
    if (answer != 0u) {
        const Ptr<CarState> answer_2 = answer->state;
        return answer_2->planar_speed; }
    return 0.0f;
}

// Class_08CC29A8_get_car_three_floats(float out[4], source) -> out: the three floats func_089564D8 / func_089564F0 /
// func_089564E4 give for source's +0x18 object (all 0 without it).
GT_FUNCTION(0x088A4684u, Class_08CC29A8_get_car_three_floats, Word, (Game &game, Ptr<Object_088A3654> out, Ptr<Object_088A4684_1> source)) {
    for (u32 i = 0; i < 4u; ++i) out->method_table[i] = 0u;
    if (source->f18 != 0u) {
        GT_FRAME(0x10u);
        u32 at = out;
        for (const u32 getter : {0x089564D8u, 0x089564F0u, 0x089564E4u}) {
            const float value = call_address(game, getter, {source->f18}).f0;
            put(game, at, std::bit_cast<u32>(value));
            at += 4u;
        }
    }
    return out;
}

GT_FUNCTION(0x088A46F4u, Class_08CC29A8_get_car_record_float, Float, (Game &game, Ptr<Object_088A3654> self)) {
    const Ptr<Car> answer = self->car;
    if (answer != 0u) {
        const Ptr<CarRecord> answer_2 = answer->record;
        return answer_2->mass; }
    return 0.0f;
}

// Class_08CC29A8_get_wheel_mount(out, car, i) -> out: wheel i's mount (32-byte entries at +0x44 of the car's member
// get_nested_member_word gives): position and angles negated (angles in degrees to radians), size +0x18, +0x1C; zeros
// with size 50 without it.
GT_FUNCTION(0x088A4710u, Class_08CC29A8_get_wheel_mount, Word, (Game &game, Ptr<Object_088A3654> out, Ptr<Object_088A4710_1> car, u32 i)) {
    for (u32 at = 0; at < 24u; at += 4u) put(game, out + at, 0u);
    out->car = std::bit_cast<u32>(50.0f);
    out->f1C = 0u;
    u32 member;
    {
        GT_FRAME(0x10u);
        member = get_nested_member_word(game, address_of(car->f270));
    }
    if (member == 0u) return out;
    const Ptr<Object_088A4710_entry> entry = Ptr<Object_088A4710_member>(member)->f44 + (i << 5);
    const float radians = std::bit_cast<float>(0x3C8EFA35u);
    out->method_table[1u] = std::bit_cast<u32>(-entry->f4);
    out->method_table[0u] = std::bit_cast<u32>(-entry->f0);
    out->car_parameter.car_parameter[0u].f0 = std::bit_cast<u32>(-entry->f8);
    const float pitch = hot::psp_mul(-entry->pitch, radians);
    const float roll = hot::psp_mul(-entry->roll, radians);
    const float yaw = hot::psp_mul(-entry->yaw, radians);
    out->car_parameter.info_object = std::bit_cast<u32>(yaw);
    out->f14 = roll;
    out->secondary_method_table = std::bit_cast<u32>(pitch);
    out->car = entry->car;
    out->f1C = entry->f1C;
    return out;
}

// Class_08CC29A8_has_entry_flag_set(this) -> bit 5 of the halfword get_nested_member_word(this + 0x270) points to, 0 for null.
GT_FUNCTION(0x088A4800u, Class_08CC29A8_has_entry_flag_set, Word, (Game &game, Ptr<Object_088A3654> self)) {
    u32 entry;
    {
        GT_FRAME(0x10u);
        entry = get_nested_member_word(game, self + 0x270u);
    }
    return entry != 0u ? (u32(*Ptr<u16>{entry}) >> 5) & 1u : 0u;
}

// Class_08CC29A8_is_path_point_set(this, i) -> whether point i (32 bytes) of the path get_nested_member_word(this + 0x270) gives is
// set (any of its first three floats non-zero); 0 out of range.
GT_FUNCTION(0x088A4830u, Class_08CC29A8_is_path_point_set, Word, (Game &game, Ptr<Object_088A3654> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    GT_FRAME(0x10u);
    const Ptr<Object_088A4830_path> path = get_nested_member_word(game, self + 0x270u);
    u32 result = 0u;
    if (path != 0u && i < static_cast<s32>(path->point_count)) {
        const Ptr<Vector3> point = path->points + (static_cast<u32>(i) << 5);
        result = point->x == 0.0f && point->y == 0.0f && point->z == 0.0f ? 0u : 1u;
    }
    return result;
}

// 0x088A4A9C (a0 = object): constructor. Vtable 0x08CC29A8, the sub-objects at +8 / +0x20 / +0x270 built in place, the
// block at +0x318, then 4 x 0x18, 4 x 0x1C and 4 x 0xC element loops (a counter running 3 -> -1, four passes each), the
// 0x08B4E648 temporary on the frame for 0x088A42BC, and an 0x80-byte clear at +0x1E8; v0 is that clear's result.
GT_FUNCTION(0x088A4A9Cu, construct_object_with_1400_value, Word, (Game &game, Ptr<Object_088A3654> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_088A42BC_1, local_0, 0u);
    self->method_table[0u] = methods_08CC29A8;
    self->method_table[1u] = 0u;
    create_car_parameter(game, address_of(self->car_parameter), 0u);
    self->secondary_method_table = methods_08CC2AC8;
    self->f14 = 1400.0f;
    self->car = 0u;
    self->sub_object.method_table = pointer_cast<Object_08899D84_0>(methods_08CC2CB8);
    self->sub_object.secondary_method_table = methods_08CC2DDC;
    self->sub_object.is_active = 1u;
    self->sub_object.inner_object = self;
    self->sub_object.car_parameters = 0u;
    self->sub_object.f1C = 0.0f;
    self->sub_object.active_value = 1.0f;
    self->sub_object.blend_value = 0.0f;
    self->sub_object.f38 = 0u;
    self->sub_object.f39 = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_088A4A9C_element> element = self + 0x5Cu + i * 0x18u;
        element->f0 = 0u;
        element->f4 = 1.0f;
        element->f8 = 0u;
        element->fC[0u] = 0u;
    }
    self->sub_object.fA0 = 0x12345678u;
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_088A95A4> element = self + 0xC4u + i * 0x1Cu;
        element->method_table = methods_08CC2DF8;
        element->index = 0u;
        element->child = 0u;
        element->secondary_method_table = methods_08CC2E78;
        element->f10 = 0u;
        element->f14 = 0u;
        element->f18 = 0u;
    }
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_088A9858> element = self + 0x134u + i * 0xCu;
        element->method_table = methods_08CC2E48;
        element->index = 0u;
        element->source = 0u;
    }
    put(game, self + 0x1C0u, 0u);
    put(game, self + 0x1C4u, 0u);
    put(game, self + 0x1C8u, 0u);
    put(game, self + 0x1CCu, 0u);
    put8(game, self + 0x1D0u, 0u);
    put(game, self + 0x1D4u, 0u);
    put(game, self + 0x1D8u, 0u);
    put16(game, self + 0x1DCu, 0u);
    put16(game, self + 0x1DEu, 0u);
    self->sub_object.f20[0u] = 0.0f;
    self->sub_object.f24 = 0u;
    self->sub_object.f28 = 0u;
    self->sub_object.f2C = 0u;
    reset_entry_tables_2(game, address_of(self->sub_object), 0u);
    put8(game, self + 0x269u, 1u);
    put(game, self + 0x1E0u, 0u);
    self->sub_object.f190.matrix.state.f0 = 0u;
    put8(game, self + 0x268u, 0u);
    self->sub_object.f190.matrix.fB8[1u] = 0.0f;
    create_shared_instance(game, self + 0x270u);
    self->sub_object.f190.matrix.fC8[40u] = float_of(methods_08CC2C30);
    put8(game, self + 0x2F8u, 1u);
    self->sub_object.f190.matrix.fC8[33u] = 0.0f;
    self->sub_object.f190.matrix.fC8[38u] = 0.0f;
    self->sub_object.f190.matrix.fC8[41u] = float_of(methods_08CC2C4C);
    put16(game, self + 0x324u, 0xFFFFu);
    self->sub_object.f190.matrix.fC8[42u] = 0.0f;
    put(game, self + 0x328u, 0u);
    put(game, self + 0x334u, 0u);
    put(game, self + 0x330u, 0u);
    put(game, self + 0x32Cu, 0u);
    put(game, self + 0x338u, 0u);
    put(game, self + 0x340u, 0u);
    put(game, self + 0x33Cu, 0u);
    put(game, self + 0x344u, 0xFFFFFFFFu);
    put(game, self + 0x348u, 0u);
    build_slot_table_3(game, self + 0x41Cu, self + 0x34Cu, self + 0x40Cu, 4u);
    func_08B4E648(game, address_of(local_0));
    Class_08CC29A8_set_or_derive_transform(game, self, &local_0);
    self->sub_object.f190.matrix.fC8[24u] = 0.0f;
    self->sub_object.f190.matrix.fC8[25u] = 0.0f;
    self->sub_object.f190.matrix.fC8[26u] = 0.0f;
    self->sub_object.f190.matrix.fC8[27u] = 0.0f;
    self->sub_object.f190.matrix.fC8[28u] = 0.0f;
    self->sub_object.f190.matrix.fC8[29u] = 0.0f;
    self->sub_object.f190.matrix.fC8[30u] = 0.0f;
    self->sub_object.f190.matrix.fC8[31u] = 0.0f;
    return gt_libc_memset(game, self + 0x1E8u, 0u, 0x80u);
}

// construct_mcar_object_member(self): a constructor. self[0] = D_08CC29A8 (0x08CC29A8), self[4] = 0, create_car_parameter(self + 8, 0), self[0x10] = D_08CC2AC8, self[0x14] =
// 1375.0f (0x44AF0000), self[0x18] = 0, self[0x20] = D_08CC2CB8 and the block at self + 0x20 (b): b[4] = D_08CC2DDC, b[8] = self, b[0x18] = 1, b[0x30] =
// 1.0f and zeroed fields; four 0x18-byte entries from self + 0x5C ({0, 1.0f, 0, byte 0}),
// b[0xA0] = 0x12345678, four 0x1C-byte entries from b + 0xA4 (D_08CC2DF8 / D_08CC2E78 vtable words and zeros), four 0xC-byte entries from b + 0x114
// (D_08CC2E48), the fields 0x1A0-0x1BE of b, reset_entry_tables_2(b, 0), self[0x268] / [0x269], create_shared_instance(self + 0x270), the block at self + 0x318 (D_08CC2C30,
// D_08CC2C4C, -1 halfword / words), build_slot_table_3(self + 0x41C, self + 0x34C, self + 0x40C, 4),
// an identity matrix on the stack (func_08B4E648) handed to Class_08CC29A8_set_or_derive_transform(self, matrix), the fields 0x2D8-0x2F4 and memset(self + 0x1E8, 0, 0x80).
GT_FUNCTION(0x088A4D18u, construct_mcar_object_member, Void, (Game &game, Ptr<Object_088A3654> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_088A42BC_1, local_0, 0u);
    self->method_table[0u] = methods_08CC29A8;
    self->method_table[1u] = 0u;  // the delay slot of the jal
    create_car_parameter(game, address_of(self->car_parameter), 0u);
    const u32 one_bits = 0x3F800000u;
    self->secondary_method_table = methods_08CC2AC8;
    self->sub_object.method_table = pointer_cast<Object_08899D84_0>(methods_08CC2CB8);
    const Ptr<Object_08899D84> block = address_of(self->sub_object);
    self->f14 = float_of(0x44AF0000u);
    self->car = 0u;
    block->secondary_method_table = methods_08CC2DDC;
    block->is_active = 1u;
    block->inner_object = self;
    block->car_parameters = 0u;
    block->f1C = 0.0f;
    bits(block->active_value) = one_bits;
    block->blend_value = 0.0f;
    block->f38 = 0u;
    block->f39 = 0u;
    for (u32 entry = self + 0x5Cu, i = 0u; i != 4u; ++i, entry += 0x18u) {
        put(game, entry, 0u);
        put(game, entry + 4u, one_bits);
        put(game, entry + 8u, 0u);
        put8(game, entry + 0xCu, 0u);
    }
    block->fA0 = 0x12345678u;
    for (u32 entry = block + 0xA4u, i = 0u; i != 4u; ++i, entry += 0x1Cu) {
        const Ptr<Object_088A4D18_v0> inner = entry + 0xCu;
        put(game, entry, methods_08CC2DF8);
        put(game, entry + 4u, 0u);
        put(game, entry + 8u, 0u);
        put(game, entry + 0xCu, methods_08CC2E78);
        inner->fC = 0u;
        inner->f4 = 0u;
        inner->f8 = 0u;
    }
    for (u32 entry = block + 0x114u, i = 0u; i != 4u; ++i, entry += 0xCu) {
        Ptr<Object_088A4D18_v1>(entry)->f0 = methods_08CC2E48;
        Ptr<Object_088A4D18_v1>(entry)->f4 = 0u;
        Ptr<Object_088A4D18_v1>(entry)->f8 = 0u;
    }
    put(game, block + 0x1A0u, 0u);
    put(game, block + 0x1A4u, 0u);
    put(game, block + 0x1A8u, 0u);
    put(game, block + 0x1ACu, 0u);
    put8(game, block + 0x1B0u, 0u);
    put(game, block + 0x1B4u, 0u);
    put(game, block + 0x1B8u, 0u);
    put16(game, block + 0x1BCu, 0u);
    put16(game, block + 0x1BEu, 0u);
    block->f20[0u] = 0.0f;
    block->f24 = 0u;
    block->f28 = 0u;
    block->f2C = 0u;  // the delay slot of the jal
    reset_entry_tables_2(game, block, 0u);
    put8(game, self + 0x269u, 1u);
    put(game, self + 0x1E0u, 0u);
    self->sub_object.f190.matrix.state.f0 = 0u;
    put8(game, self + 0x268u, 0u);
    self->sub_object.f190.matrix.fB8[1u] = 0.0f;  // the delay slot of the jal
    create_shared_instance(game, self + 0x270u);
    self->sub_object.f190.matrix.fC8[40u] = float_of(methods_08CC2C30);
    const u32 base_318 = self + 0x318u;
    const Ptr<Object_088A4D18_t0> first_triple = self + 0x32Cu;
    const Ptr<Object_088A4D18_t1> second_triple = self + 0x338u;
    put8(game, self + 0x2F8u, 1u);
    self->sub_object.f190.matrix.fC8[33u] = 0.0f;
    self->sub_object.f190.matrix.fC8[38u] = 0.0f;
    put(game, base_318 + 4u, methods_08CC2C4C);
    put16(game, base_318 + 0xCu, 0xFFFFFFFFu);
    put(game, base_318 + 8u, 0u);
    put(game, base_318 + 0x10u, 0u);
    first_triple->f8 = 0u;
    first_triple->f4 = 0u;
    put(game, self + 0x32Cu, 0u);
    put(game, self + 0x338u, 0u);
    second_triple->f8 = 0u;
    second_triple->f4 = 0u;
    put(game, base_318 + 0x2Cu, 0xFFFFFFFFu);
    put(game, base_318 + 0x30u, 0u);  // the delay slot of the jal
    build_slot_table_3(game, self + 0x41Cu, self + 0x34Cu, self + 0x40Cu, 4u);
    func_08B4E648(game, address_of(local_0));
    Class_08CC29A8_set_or_derive_transform(game, self, &local_0);
    const Ptr<Object_088A3FD0_result> first_quad = self + 0x2D8u;
    const Ptr<Object_088A3FD8_result> second_quad = self + 0x2E8u;
    self->sub_object.f190.matrix.fC8[24u] = 0.0f;
    first_quad->fC = 0u;
    first_quad->f4 = 0u;
    first_quad->f8 = 0u;
    self->sub_object.f190.matrix.fC8[28u] = 0.0f;
    second_quad->fC = 0u;
    second_quad->f4 = 0u;
    second_quad->f8 = 0u;  // the delay slot of the jal
    gt_libc_memset(game, self + 0x1E8u, 0u, 0x80u);
}

// 0x088A4F94 (a0 = this): a destructor. Vtable words, 0x088A3750(this), the member at +0x318 (0x088A8420, then 0x08BAE078 / 0x08B35254 on
// its handles at +0x338 / +0x33C and 0x08BAC238 / 0x08B35254 on +0x32C / +0x330), the object at +0x274 (virtual slot 0 with the word at +0x270;
// both cleared), the four 0xC-byte sub-objects at +0x134..+0x158 and the four 0x1C-byte ones at +0xC4..+0x118 destroyed in reverse
// (slot 0 of each), 0x088A7548(this + 8). v0 = 0x08CC2AE8 (the final vtable word).
GT_FUNCTION(0x088A4F94u, destroy_car_object_member, Word, (Game &game, Ptr<Object_088A4F94> self)) {
    GT_FRAME(0x30u);
    self->method_table = methods_08CC29A8;
    Class_08CC29A8_reset_and_detach_car(game, pointer_cast<Object_088A3654>(self));
    const Ptr<Object_088A7C14> member = address_of(self->member);
    member->method_table = methods_08CC2C30;
    member->bodies[0u].f0 = methods_08CC2C4C;
    release_loaded_model(game, pointer_cast<Object_088A8420>(member));
    func_08BAE078(game, word(game, self + 0x338u), word(game, self + 0x33Cu));
    if (word(game, self + 0x338u) != 0u) gt_libc_free(game, word(game, self + 0x338u));
    func_08BAC238(game, word(game, self + 0x32Cu), word(game, self + 0x330u));
    if (word(game, self + 0x32Cu) != 0u) gt_libc_free(game, word(game, self + 0x32Cu));
    member->bodies[0u].f0 = methods_08CC2A98;
    member->method_table = methods_08CC2AB0;
    const Ptr<Object_088A4F94_owned> owned = self->owned_object;
    if (owned != 0u) {
        const u32 target = owned->f0->f0;
        call_pointer(game, target, {owned, self->f270});
        self->owned_object = 0u;
        self->f270 = 0u;
    }
    const Ptr<Object_0886FA90> base = address_of(self->base);
    base->method_table = methods_08CC2CB8;
    base->secondary_method_table = methods_08CC2DDC;
    if (self + 0x134u != 0u && self + 0x134u != self + 0x164u) {
        u32 sub_object = self + 0x164u;
        for (u32 left = 4u; left != 0u; --left) {
            sub_object -= 0xCu;
            call_address(game, word(game, word(game, sub_object)), {sub_object});
        }
    }
    if (base + 0xA4u != 0u && base + 0xA4u != base + 0x114u) {
        u32 sub_object = base + 0x114u;
        for (u32 left = 4u; left != 0u; --left) {
            sub_object -= 0x1Cu;
            call_address(game, word(game, word(game, sub_object)), {sub_object});
        }
    }
    base->method_table = methods_08CBF428;
    base->secondary_method_table = methods_08CC16A0;
    self->secondary_method_table = methods_08CC2AD8;
    release_info_and_object(game, address_of(self->info_and_object));
    self->method_table = methods_08CC2AE8;
    return methods_08CC2AE8;
}

// Class_08CC2BD0_destroy_and_free(this): destructor — vtable 0x08CC2BD0, the three 384-byte members at +0x38 destroyed
// (func_08932448, last first), then operator_delete(this).
GT_FUNCTION(0x088A53E4u, Class_08CC2BD0_destroy_and_free, Void, (Game &game, Ptr<Object_088A532C> self)) {
    self->method_table = methods_08CC2BD0;
    if (self + 56u != 0u) {
        GT_FRAME(0x10u);
        for (u32 member = self + 1208u; member != self + 56u;) {
            member -= 384u;
            func_08932448(game);
        }
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x088A5740u, func_088A5740, Word, (Game &)) {
    return 432u;
}

GT_FUNCTION(0x088A579Cu, is_current_record_key_equal, Word, (Game &game, Ptr<Object_088A5450> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0892C4B8_1> target = self->level_record;
    if (target != 0u) {
        const Ptr<Object_0892C9F0> element = self + 0x38u + static_cast<u32>(static_cast<s8>(self->level_records.f4[0u])) * 384u;
        const u64 pair = func_08932558(game, element); // the element's two words
        return is_key_equal(game, target, 0u, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    }
    return 0u;
}

// A constant: 0x65.
GT_FUNCTION(0x088A57F4u, func_088A57F4, Word, (Game &)) {
    return 0x65u;
}

GT_FUNCTION(0x088A57FCu, func_088A57FC, Word, (Game &game)) {
    return func_088A5740(game);
}

// 0x088A5804 (self = object): v0 = the halfword at +0x4BE of the word at +0, bytes swapped.
GT_FUNCTION(0x088A5804u, CarParameter_tuner_id, Word, (Game &game, Ptr<Object_088A5804> self)) {
    return __builtin_bswap16(static_cast<u16>((self->f0->f4BE)));
}

GT_FUNCTION(0x088A5814u, func_088A5814, Void, (Game &game, Ptr<Object_0881AFA0_1> first, Ptr<Object_0881AFA0_1> second)) {
    (void)first;
    (void)second;
    copy_record_void_2(game, first->car_parameter[0u].f0, second->car_parameter[0u].f0);
}

GT_FUNCTION(0x088A5944u, CarParameter_team_id, Word, (Game &game, Ptr<Object_088A5944> self)) {
    const u32 value = self->team_id;
    return static_cast<u32>(s8_at(game, value + 45u));
}

GT_FUNCTION(0x088A5950u, CarParameter_set_team_id, Word, (Game &game, Ptr<Object_088A5950> self, u32 value)) {
    const Ptr<Object_088A5950_result> result = self->f0;
    result->team_id = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088A5968u, CarParameter_set_race_class_id, Word, (Game &game, Ptr<Object_0881AFA0_1> self, u32 race_class_id)) {
    const Ptr<Object_088A5450> result = self->car_parameter[0u].f0;
    put8(game, result + 46u, static_cast<u8>(race_class_id));
    return result;
}

GT_FUNCTION(0x088A5984u, func_088A5984, Word, (Game &game, Ptr<Object_088A5928> self)) {
    return self->f0->f4D0;
}

// func_088A5990(this, v): the object's (+0x0) +0x4D0 = v.
GT_FUNCTION(0x088A5990u, func_088A5990, Void, (Game &game, Ptr<Object_088A5990> request, u32 value)) {
    request->f0->f4D0 = value;
}

// 0x088A5A90 (self = object): v0 = the signed halfword at +0x1A70 of the word at +0x4C8 of the word at +0.
GT_FUNCTION(0x088A5A90u, CarParameter_weight, Word, (Game &game, Ptr<Object_088A5A90> self)) {
    const Ptr<Object_088A5A90_inner> inner = self->f0->f4C8;
    return static_cast<u32>(inner->weight);
}

// ---- 0x088A5AA0: the float at the frame (filled by 0x088A5A48(this, &frame, &frame + 4)) divides
// (float)(int)0x088A5A90(this); v0 keeps that int, f0 the quotient. ----
GT_FUNCTION(0x088A5AA0u, CarParameter_pwr, Float, (Game &game, Ptr<Object_088A5A90> self)) {
    float divisor;
    s32 value;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        GT_LOCAL(u32, local_4, 4u);
        CarParameter_power(game, self, &local_0, &local_4);
        value = static_cast<s32>(CarParameter_weight(game, self));
        divisor = float_of(local_0);
    }
    const float converted = static_cast<float>(value);
    return converted / divisor;
}

GT_FUNCTION(0x088A5AF4u, copy_engine_curve, Void, (Game &game, Ptr<Object_088A5AF4> record, Ptr<Object_088A5AF4_1> destination)) {
    const Ptr<Object_088A5AF4_base> base = record->f0->f4C8;
    for (Ptr<Object_088A5AF4_source> source = address_of(base->engine_curve); source != base + 0x1C30u; ++source, ++destination) {
        const u32 first = source->f0;
        const u32 second = source->f4;
        const u32 third = source->f8;
        const u32 fourth = source->fC;
        destination->f0 = first;
        destination->f4 = second;
        destination->f8 = third;
        destination->fC = fourth;
    }
}

// Calls compute_performance_ratings on the record at 0x690 of the block that the holder's 0x4C8 points to.
GT_FUNCTION(0x088A5CC0u, func_088A5CC0, Void, (Game &game, Ptr<Object_088A5CC0> self, Ptr<float> out_first, u32 out_second, u32 out_third, u32 out_fourth, u32 out_fifth)) {
    const Ptr<Object_088A5CC0_holder> holder = self->holder;
    compute_performance_ratings(game, address_of(holder->f4C8->f690), out_first, out_second, out_third, out_fourth, out_fifth);
}

// end_info_2 / CarParameter::end_info(this): operator_delete releases the object +0x4C4 / +0x4C8 of the object +0x0 (the second only
// when the byte +0x4CC is 0), and the member is cleared.
GT_FUNCTION(0x088A5CD8u, end_info_2, Void, (Game &game, Ptr<Object_088A5CD8> self)) {
    GT_FRAME(0x10u);
    (void)operator_delete(game, self->f0->f4C4);
    self->f0->f4C4 = 0u;
}

GT_FUNCTION(0x088A5D0Cu, func_088A5D0C, Word, (Game &game, Ptr<Object_088A5D0C> self)) {
    return self->f0->f4C4;
}

GT_FUNCTION(0x088A5D18u, func_088A5D18, Word, (Game &game, Ptr<Object_088A5D18> self)) {
    return self->f0->f4C4;
}

GT_FUNCTION(0x088A5D24u, func_088A5D24, Word, (Game &game, Ptr<Object_088A5D24> converted)) {
    const u32 value = converted->f0;
    return static_cast<u32>(s8_at(game, value + 8u));
}

GT_FUNCTION(0x088A5D30u, func_088A5D30, Word, (Game &game, Ptr<Object_088A5D30> converted, u32 value)) {
    const Ptr<Object_088A5D30_result> result = converted->f0;
    result->f8 = static_cast<u8>(value);
    return result;
}

// 0x088A5D3C (self = object, obtain_id = a halfword): v0 = word(self); stores obtain_id (low 16 bits, bytes swapped) at its +0x4B8.
GT_FUNCTION(0x088A5D3Cu, CarParameter_set_obtain_id, Word, (Game &game, Ptr<Object_088A5D3C> self, u32 obtain_id)) {
    const Ptr<Object_088A5D3C_result> holder = self->f0;
    holder->obtain_id = static_cast<u16>(__builtin_bswap16(static_cast<u16>((obtain_id & 0xFFFFu))));
    return holder;
}

// 0x088A5DB8(holder, argument): when is_current_record_key_equal(word(holder)) answers 0 the object is created (flag kept) and
// create_level_record_data runs; then find_entry_by_rank_and_value(word(holder)->+0x4C0, 0x1A, argument) runs, the creation path releases with
// release_and_clear_held_object, and v0 is 1 unless both answer words are -1 (v1 stays -1, as the listing leaves it).
GT_FUNCTION(0x088A5DB8u, CarParameter_has_tire_category, Word, (Game &game, Ptr<Object_088A5DB8> holder, u32 argument_value)) {
    GT_FRAME(0x20u);
    bool created = false;
    u32 object;
    if (is_current_record_key_equal(game, holder->record) == 0u) {
        created = true;
        create_level_record_data(game, holder->record);
        object = holder->record;
    } else {
        object = holder->record;
    }
    const u64 answer = find_entry_by_rank_and_value(game, Ptr<Object_088A5450>(object)->level_record, 0x1Au, argument_value);
    if (created) release_and_clear_held_object(game, holder->record);
    high_word_before(game, 0xFFFFFFFFu);
    return static_cast<u32>(answer) != 0xFFFFFFFFu || static_cast<u32>(answer >> 32) != 0xFFFFFFFFu ? 1u : 0u;
}

GT_FUNCTION(0x088A5E54u, CarParameter_begin_parts_change, Void, (Game &game, Ptr<Object_088A5E54> self)) {
    create_level_record_data(game, self->record);
}

// 0x088A5F60: calls 0x088A5F00 on a0 and a1. When it returns non-zero, copies the object *a1 into the object *a0 (the eight words at
// +0x28..+0x24, the bytes at +0x2C..+0x2E and the word at +0x30) and returns 1; otherwise returns 0.
GT_FUNCTION(0x088A5F60u, copy_settings_if_same_car, Word, (Game &game, Ptr<Object_0881AFA0_1> destination, Ptr<Object_088A4068_1> source)) {
    GT_FRAME(0x10u);
    const u32 answer = has_same_car_code(game, destination, source);
    u32 copied = 0u;
    if (answer != 0u) {
        const Ptr<Object_088A5F60_from> from = source->f0;
        const Ptr<Object_088A5450> to = destination->car_parameter[0u].f0;
        copied = 1u;
        constexpr u32 offsets[8] = {0x28u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu, 0x20u, 0x24u};
        u32 values[8];
        for (int i = 0; i < 8; ++i) values[i] = word(game, from + offsets[i]);
        for (int i = 0; i < 8; ++i) put(game, to + offsets[i], values[i]);
        put8(game, to + 0x2Cu, from->f2C);
        put8(game, to + 0x2Du, from->f2D);
        put8(game, to + 0x2Eu, from->f2E);
        put(game, to + 0x30u, from->f30);
    }
    return copied;
}

// 0x088A6028 (self = a pointer to a holder): 1 when the current record (index * 384, as 0x088A6364 reads it) holds two -1
// words at +8 and +0xC, else 0.
GT_FUNCTION(0x088A6028u, CarParameter_is_vacant, Word, (Game &game, Ptr<Object_088A6028> self)) {
    const Ptr<Object_088A6028_holder> holder = self->holder;
    const Ptr<Object_088A6028_record> record = address_of(holder[holder->record_index].f30);
    u32 vacant = 0u;
    if (record->f8 == 0xFFFFFFFFu && record->fC == 0xFFFFFFFFu) vacant = 1u;
    return vacant;
}

// build_current_entry_parameters(this) -> build_parameters_from_spec(entry i (384 bytes) at +0x38 of *this), i the signed byte at +0x8.
GT_FUNCTION(0x088A6068u, build_current_entry_parameters, Void, (Game &game, Ptr<Object_0881AFA0_1> self, Ptr<Object_088A6068_1> out)) {
    const Ptr<Object_088A5450> object = self->car_parameter[0u].f0;
    const u32 i = static_cast<u32>(s8(object->level_records.f4[0u]));
    build_parameters_from_spec(game, object + i * 384u + 0x38u, out);
}

// 0x088A627C (a0 = object): when the byte at +0x4CC of the object word(a0) is set, clears it and calls 0x088A5A0C; then
// 0x088A61A4(object) and the byte is set again on the object word(a0) reads afterwards. v0 = 1.
GT_FUNCTION(0x088A627Cu, CarParameter_permanently_begin_info, Void, (Game &game, Ptr<Object_088A61A4> self)) {
    const Ptr<Object_088A61A4_base> object = self->f0;
    GT_FRAME(0x10u);
    if (object->is_initialized != 0u) {
        object->is_initialized = 0u;
        CarParameter_end_info(game, self);
    }
    CarParameter_begin_info(game, self);
    self->f0->is_initialized = 1u;
}

// 0x088A6364 (a0 = a pointer to a holder, max_speed = a byte): records the byte in the holder's current record (holder->8 signed
// byte index * 384) at +0x15A, then 0x0892ED70(record + 0x38) finishes. v0 = the index << 7 the original leaves.
GT_FUNCTION(0x088A6364u, CarParameter_set_quicktune_maxspeed, Void, (Game &game, Ptr<Object_088A6364> self, u32 max_speed)) {
    const Ptr<Object_088A6364_holder> holder = self->holder;
    put8(game, holder + (static_cast<u32>(holder->record_index) * 384u) + 0x15Au, max_speed);
    const Ptr<Object_088A6364_holder> next = self->holder;
    const s32 next_index = next->record_index;
    load_gear_ratios(game, next + static_cast<u32>(next_index * 384) + 0x38u);
}

GT_FUNCTION(0x088A6AB4u, func_088A6AB4, Word, (Game &game, Ptr<Object_088661B8_3> self, Ptr<u8> buffer)) {
    return serialize_selected_block(game, self->selected_block, buffer);
}

GT_FUNCTION(0x088A6C54u, func_088A6C54, Word, (Game &game, Ptr<Object_088A6C54> self)) {
    const u32 value = self->f0;
    return (__builtin_bswap32(word(game, value + 0x30u)) >> 1) & 1u;
}

GT_FUNCTION(0x088A6C68u, func_088A6C68, Word, (Game &)) {
    return 388u;
}

GT_FUNCTION(0x088A6C70u, func_088A6C70, Word, (Game &)) {
    return 1216u;
}

GT_FUNCTION(0x088A6C78u, func_088A6C78, Word, (Game &game)) {
    return func_088A6C70(game);
}

// func_088A6DE4(holder) -> a tail jump to deserialize_car_parameter(holder->+0).
GT_FUNCTION(0x088A6DE4u, func_088A6DE4, Word, (Game &game, Ptr<Object_0881AFA0_1> self, Ptr<Object_088A6C80_1> source)) {
    return deserialize_car_parameter(game, self->car_parameter[0u].f0, source);
}

// Clears a buffer and copies a record of 0x30 + 0x480 + 8 bytes into it; returns the end of the buffer.
GT_FUNCTION(0x088A6DECu, serialize_car_parameter, Word, (Game &game, Ptr<Object_088A6DEC> self, Ptr<Object_088A6DEC_1> out)) {
    GT_FRAME(0x10u);
    const u32 size = func_088A6C70(game);
    gt_libc_memset(game, pointer_cast<u8>(out), 0u, size);
    const auto store = [&](Ptr<Object_088A6DEC_address_store> address, u32 value, bool aligned) {
        if (aligned) {
            address->f0 = value;
        } else {
            for (u32 i = 0u; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
        }
    };
    const auto copy = [&](u32 to, Ptr<Object_088A6DEC_from_copy> from, u32 end) {
        const bool aligned = ((from | to) & 3u) == 0u;
        do {
            const u32 w0 = from->f0;
            const u32 w1 = from->f4;
            const u32 w2 = from->f8;
            const u32 w3 = from->fC;
            store(to, w0, aligned);
            store(to + 4u, w1, aligned);
            store(to + 8u, w2, aligned);
            store(to + 0xCu, w3, aligned);
            ++from;
            to += 0x10u;
        } while (from != end);
    };
    copy(out, address_of(self->f4), self + 0x34u);
    copy(out + 0x30u, address_of(self->f38), self + 0x4B8u);
    const auto load = [&](Ptr<u8> address) {
        u32 value = 0u;
        for (u32 i = 0u; i < 4u; ++i) value |= u32(address[i]) << (8u * i);
        return value;
    };
    const u32 tail0 = load(address_of(self->f4B8));
    const u32 tail1 = load(address_of(self->f4BC));
    store(address_of(out->f0[75u]), tail0, false);
    store(out + 0x30u + 0x480u + 4u, tail1, false);
    return out + size;
}

// func_088A6F74(holder) -> a tail jump to serialize_car_parameter(holder->+0).
GT_FUNCTION(0x088A6F74u, func_088A6F74, Word, (Game &game, Ptr<Object_088A6F74> self, Ptr<Object_088A6DEC_1> out)) {
    return serialize_car_parameter(game, self->car_parameter, out);
}

GT_FUNCTION(0x088A719Cu, CarParameter_clear, Word, (Game &game, Ptr<Object_0881AFA0_1> self)) {
    return reset_car_parameter_record(game, self->car_parameter[0u].f0);
}

// func_088A7308(handle) -> read_serialized_data of the handle's object (+0x0).
GT_FUNCTION(0x088A7308u, func_088A7308, Word, (Game &game, Ptr<Object_08866510_3> self, u32 source)) {
    return read_serialized_data(game, self->serialized_data, source);
}

GT_FUNCTION(0x088A7398u, Class_08CC2BD0_clone, Word, (Game &game, Ptr<Object_088A532C> argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088A5450> block = static_cast<u32>(operator_new(game, 0x4D8u));
    construct_car_parameter(game, block);
    copy_from_3(game, block, pointer_cast<Object_088A5450_1>(argument_value));
    return block;
}

GT_FUNCTION(0x088A746Cu, CarParameter_quality_flag, Word, (Game &game, Ptr<Object_088A746C> handle)) {
    const u32 value = handle->quality_flag;
    return __builtin_bswap32(word(game, value + 48u));
}

// When the byte at +0x4CC of the object is set, it is cleared and CarParameter_end_info runs on this. Then the child at +4 (if
// any) is released through its vtable slot 0 with the word at +0 as argument, and both words are cleared.
GT_FUNCTION(0x088A75A0u, release_info_and_child, Word, (Game &game, Ptr<Object_088A75A0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088A75A0_arg> obj = self->info;
    const u32 flag = obj->f4CC;
    u32 result = flag;
    if (flag != 0u) {
        obj->f4CC = 0u;
        result = CarParameter_end_info(game, self);
    }
    const Ptr<Object_088A75A0_child> child = self->child;
    if (child != 0u) {
        const Ptr<Object_088A75A0_arg> arg = self->info;
        const u32 fn = child->method_table->f0;
        result = call_pointer(game, fn, {child, arg}).v0;
        self->info = 0u;
        self->child = 0u;
    }
    return result;
}

// 0x088A75F8 (self = object): v0 = the halfword at +0x4B8 of the word at +0, bytes swapped.
GT_FUNCTION(0x088A75F8u, CarParameter_obtain_id, Word, (Game &game, Ptr<Object_088A75F8> self)) {
    return __builtin_bswap16(static_cast<u16>((self->car_parameter->f4B8)));
}

// 0x088A7618 (self = object): v0 = the halfword at +0x4BC of the word at +0, bytes swapped.
GT_FUNCTION(0x088A7618u, CarParameter_pp_scratch, Word, (Game &game, Ptr<Object_088A7618> self)) {
    return __builtin_bswap16(static_cast<u16>((self->car_parameter->f4BC)));
}

// 0x088A7A74 (a0 = out pair, flag_word = byte): builds the object with 0x08B2B3EC(0x4D8)+0x088A73E4 (vtable 0x08CC2BE8) or
// 0x08B62344(0x4D8)+0x088A7310, stores it at *out and the 0x08D75F28 one-time table (0x08D75F30, 0x08CC2C00) at out+4,
// then tail calls 0x088A719C(out).
GT_FUNCTION(0x088A7A74u, create_car_parameter_2, Word, (Game &game, Ptr<Object_0881AFA0_1> out, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    u32 object;
    if (flag != 0u) {
        const Ptr<Object_088A5450> allocated = func_08B2B3EC(game, 0x4D8u);
        func_088A73E4(game, allocated);
        allocated->method_table = methods_08CC2BE8;
        object = allocated;
    } else {
        const Ptr<Object_088A5450> allocated = static_cast<u32>(operator_new(game, 0x4D8u));
        construct_car_parameter(game, allocated);
        object = allocated;
    }
    out->car_parameter[0u].f0 = object;
    if (g_08D75F28->is_initialized == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75F28))) != 0u) {
            g_car_parameter = methods_08CC2C00;
            cxa_guard_release(game, &g_08D75F28);
        }
    }
    out->info_object = pointer_cast<Object_08BAE120>(&g_car_parameter);
    frame.close();
    return CarParameter_clear(game, out);
}

// copy_mcar_parameter_object(holder *out, const handle *source, bool pooled): out = a new 1240-byte race object (pooled:
// func_08B2B3EC, func_088A73E4, vtable 0x08CC2BE8; else operator_new / construct_car_parameter) with the shared
// static 0x08D75F30 (vtable 0x08CC2C00), then copy_from_3(it, the source's object).
GT_FUNCTION(0x088A7B3Cu, copy_mcar_parameter_object, Void, (Game &game, Ptr<Object_0881AFA0_1> out, Ptr<Object_08857B24_1> source, u32 pooled)) {
    constexpr Ptr<u8> kGuard = pointer_cast<u8>(&g_08D75F28);
    constexpr u32 kStatic = &g_car_parameter;
    {
        GT_FRAME(0x20u);
        u32 object;
        if ((pooled & 0xFFu) != 0u) {
            object = func_08B2B3EC(game, 1240u);
            (void)func_088A73E4(game, object);
            Ptr<Object_088A5450>(object)->method_table = methods_08CC2BE8;
        } else {
            object = static_cast<u32>(operator_new(game, 1240u));
            (void)construct_car_parameter(game, object);
        }
        out->car_parameter[0u].f0 = object;
        if (*kGuard == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(kGuard))) != 0u) {
            put(game, kStatic, methods_08CC2C00);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(kGuard));
        }
    }
    const Ptr<Object_088A5450> object = out->car_parameter[0u].f0;
    const u32 shared = source->shared;  // both read before out[4] is written
    out->info_object = kStatic;
    copy_from_3(game, object, shared);
}

GT_FUNCTION(0x088A7C14u, func_088A7C14, Void, (Game &game, Ptr<Object_088A7C14> self, Ptr<Object_088A386C_1> first, u32 second)) {
    self->f10[0u].f0 = second;
    self->bodies[0u].f4 = first;
}

GT_FUNCTION(0x088A7C5Cu, func_088A7C5C, Void, (Game &)) {
}

GT_FUNCTION(0x088A7C64u, func_088A7C64, Void, (Game &)) {
}

// Pair setters: func_088A7C6C (+0x2C, +0x30), func_088A7C14 (+0x8, +0x10), func_088E7E94 (+0x24, +0x28).
GT_FUNCTION(0x088A7C6Cu, func_088A7C6C, Void, (Game &game, Ptr<Object_088A7C14> self, u32 first, u32 second)) {
    self->f2C[0u].f4 = second;
    self->f2C[0u].f0 = first;
}

// 0x088A7CE8 (a0 = object, a1 = entity, a2 = id, a3 = another id, f12/f13/f14 = three floats): pushes a 3-row transform built from the
// entity onto the stack at object+0x104, unless that stack is empty and its first entry's float at +0xC is not below f12.
GT_FUNCTION(0x088A7CE8u, Class_08CC2C30_insert_entity_transform_sorted, Word,
            (Game &game, Ptr<Object_088A7C78> object, u32 entity, u32 id, u32 other, float value_a, float value_b, float value_c)) {
    GT_FRAME(0xF0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32[6], local_8, 8u);
    GT_LOCAL(u32[4], local_20, 0x20u);
    GT_LOCAL(Vector3, local_30, 0x30u);
    GT_LOCAL(Vector3, local_3C, 0x3Cu);
    GT_LOCAL(Vector3, local_48, 0x48u);
    GT_LOCAL(Object_08BAE2B0, local_54, 0x54u);
    GT_LOCAL(u32[4], local_60, 0x60u);
    GT_LOCAL(Object_0896108C_1, local_70, 0x70u);
    const Ptr<Object_0896108C> stack = address_of(object->f104);
    if (stack->count == stack->capacity) {
        const Ptr<Object_088A7CE8_answer> answer = pointer_cast<Object_088A7CE8_answer>(object->f104.items);
        const Ptr<Object_088A7CE8_answer> result = answer;
        const u32 value = answer->f0;
        if (!(float_at(game, value + 0xCu) < value_a)) return result;
    }
    GuestResult r = call_address(game, 0x08BAE264u, {entity + 0x50u, id});
    local_20[0] = r.v0;
    local_20[1] = r.v1;
    r = call_address(game, 0x08BAE250u, {entity + 0x38u, address_of(local_20[0])});
    local_20[2] = r.v0;
    local_20[3] = r.v1;
    const Ptr<Object_088A7CE8_pair_value> pair_value = r.v1;
    const Ptr<Vector3> pair_low = pair_value->f0;
    const Ptr<Vector3> pair_high = pair_value->f4;
    compute_cross_product(game, &local_54, pair_low, pair_high);
    add_vector3_2(game, &local_30.x, local_20[2], &local_54.x);
    const Ptr<Object_088A7CE8_matrix> matrix = func_08BAC230(game, entity);
    local_4 = matrix;
    local_60[0] = matrix->f0 ^ (1u << 31);
    local_60[1] = matrix->f4 ^ (1u << 31);
    local_60[2] = matrix->f8 ^ (1u << 31);
    local_60[3] = matrix->fC;
    r = call_address(game, 0x08BAE278u, {address_of(local_60[0]), id});
    local_8[4] = r.v0;
    local_8[5] = r.v1;
    rotate_vector_by_quaternion(game, &local_3C, r.v0, r.v1);
    r = call_address(game, 0x08BAE278u, {address_of(local_60[0]), other});
    local_8[2] = r.v0;
    local_8[3] = r.v1;
    rotate_vector_by_quaternion(game, &local_48, r.v0, r.v1);
    r = call_address(game, 0x08BAE278u, {address_of(local_60[0]), address_of(local_30)});
    local_8[0] = r.v0;
    local_8[1] = r.v1;
    r = call_address(game, 0x08BAE28Cu, {address_of(local_8[0])});
    local_0 = r.v0;
    rotate_vector_by_quaternion(game, pointer_cast<Vector3>(&local_54), word(game, r.v0), word(game, r.v0 + 4u));
    negate_vector3(game, &local_30.x, &local_54.x);
    copy_vector3_2(game, pointer_cast<Object_08BAE294>(&local_70), &local_3C);
    copy_vector3_2(game, frame.at(0x80u), &local_30);
    copy_vector3_2(game, frame.at(0x90u), &local_48);
    local_70.fC = value_a;
    put_float(game, frame.at(0x8Cu), value_b);
    put_float(game, frame.at(0x9Cu), value_c);
    return insert_sorted_by_float(game, stack, &local_70);
}

// When the matrix at self+0x104 is empty and its holder's vtable float +0xC is not below `near_limit`, returns the holder. Else
// combines the transforms of `second` and `first`, rotates third / fourth / position by the inverse quaternion of `first` and
// passes three 4-vectors (their w from the floats) to insert_sorted_by_float(self+0x104, records), returning its result.
GT_FUNCTION(0x088A7F1Cu, Class_08CC2C30_insert_relative_transform_sorted, Word, (Game &game, Ptr<Object_088A7C78> self, u32 first, u32 second, u32 third, u32 extra, u32 fourth,
                                                  float near_limit, float second_w, float third_w)) {
    GT_FRAME(0x110u);
    GT_LOCAL(Vector3, local_3C, 0x3Cu);
    GT_LOCAL(float, local_48, 0x48u);
    GT_LOCAL(Vector3, local_54, 0x54u);
    GT_LOCAL(Vector3, local_60, 0x60u);
    GT_LOCAL(Object_08BAE2B0, local_6C, 0x6Cu);
    GT_LOCAL(Object_0896108C_1, local_88, 0x88u);
    const Ptr<Object_0896108C> matrix = address_of(self->f104);
    if (matrix->count == matrix->capacity) {
        const Ptr<Object_088A7F1C_holder> holder = matrix->items;
        const Ptr<Object_088A7F1C_table> table = holder->f0[0u];
        if (!(table->sort_key < near_limit)) return holder;
    }
    // Stores a returned pair in two frame slots.
    const auto spill = [&](u64 result, u32 low_slot, u32 high_slot) {
        put(game, frame.at(low_slot), static_cast<u32>(result));
        put(game, frame.at(high_slot), static_cast<u32>(result >> 32));
    };

    const u64 second_offset = func_08BAE264(game, second + 0x50u, extra);
    spill(second_offset, 0x2Cu, 0x30u);
    spill(second_offset, 0xC0u, 0xC4u);
    const u64 second_transform = func_08BAE250(game, second + 0x38u, frame.at(0x2Cu));
    spill(second_transform, 0x34u, 0x38u);
    spill(second_transform, 0xC0u, 0xC4u);
    const Ptr<Object_088A7F1C_second_record> second_record = word(game, frame.at(0x38u));
    compute_cross_product(game, &local_6C, second_record->f0, second_record->f4);
    add_vector3_2(game, &local_3C.x, word(game, frame.at(0x34u)), &local_6C.x);

    const u64 first_offset = func_08BAE264(game, first + 0x50u, third);
    spill(first_offset, 0x1Cu, 0x20u);
    spill(first_offset, 0xC0u, 0xC4u);
    const u64 first_transform = func_08BAE250(game, first + 0x38u, frame.at(0x1Cu));
    spill(first_transform, 0x24u, 0x28u);
    spill(first_transform, 0xC0u, 0xC4u);
    const Ptr<Object_088A7F1C_first_record> first_record = word(game, frame.at(0x28u));
    compute_cross_product(game, &local_6C, first_record->f0, first_record->f4);
    add_vector3_2(game, &local_48, word(game, frame.at(0x24u)), &local_6C.x);
    subtract_vector3_in_place(game, address_of(local_3C), address_of(local_48));

    const Ptr<Vector4> quaternion = func_08BAC230(game, first);
    put(game, frame.at(0u), quaternion);
    put_float(game, frame.at(0x78u), -quaternion->x);
    put_float(game, frame.at(0x7Cu), -quaternion->y);
    put_float(game, frame.at(0x80u), -quaternion->z);
    put_float(game, frame.at(0x84u), quaternion->w);

    // Rotates `vector` by the inverse quaternion into `out`, keeping the returned pair in the frame.
    const auto rotate = [&](u32 vector, Ptr<Vector3> out, u32 low_slot, u32 high_slot) {
        const u64 result = func_08BAE278(game, frame.at(0x78u), vector);
        spill(result, 0xC0u, 0xC4u);
        spill(result, low_slot, high_slot);
        rotate_vector_by_quaternion(game, out, static_cast<u32>(result), static_cast<u32>(result >> 32));
    };
    rotate(third, &local_54, 0x14u, 0x18u);
    rotate(fourth, &local_60, 0xCu, 0x10u);
    rotate(address_of(local_3C), &local_3C, 0x4u, 0x8u);

    copy_vector3_2(game, pointer_cast<Object_08BAE294>(&local_88), &local_54);
    copy_vector3_2(game, frame.at(0x98u), &local_3C);
    copy_vector3_2(game, frame.at(0xA8u), &local_60);
    local_88.fC = near_limit;
    put_float(game, frame.at(0xA4u), second_w);
    put_float(game, frame.at(0xB4u), third_w);
    return insert_sorted_by_float(game, matrix, &local_88);
}

} // namespace gt::game
