// Functions from 088AC000 on, in address order.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088AC0C4u, clamp_magnitude, Float, (Game &, float value)) {
    const float limit = std::bit_cast<float>(0x427B53D2u);
    if (std::fabs(value) < limit) {
        return value;
    }
    const bool negative = value < 0.0f;
    const float clamped_value = negative ? std::bit_cast<float>(0xC27B53D2u) : limit;
    return clamped_value;
}

// ---------------------------------------------------------------------------------------------------
// 0x088AC6DC (a0 = self, a1 = other, f0 ignored): 1 when the segment from self to other crosses the ring
// of eight 0x44-byte records each object holds from +0x64 (the pairs wrap around: record 7 to record 0
// first), 0 otherwise. The first two tests cull on the height (|self+0x10 - other+0x10| <= 4.0) and on
// the radius sum at +0x3C4 against the horizontal distance. The ring walk keeps the furthest crossing
// (f18/f19/f21), halves it and hands both objects the two float arguments 0x088AC66C takes.
// Only the last comparison's sign survives each step, as in the asm.
GT_FUNCTION(0x088AC6DCu, resolve_outline_collision, Void, (Game &game, Ptr<Object_088AB42C> self, Ptr<Object_088AB42C> other)) {
    GT_FRAME(0x20u);
    const float height = self->pose.fC - other->pose.fC;
    if (4.0f < std::fabs(height)) {
        return;
    }
    const float other_z = other->pose.x;
    const float self_z = self->pose.x;
    const float self_x = self->pose.y;
    const float other_x = other->pose.y;
    const float radius_self = self->radius;
    const float delta_z = other_z - self_z;
    const float radius_other = other->radius;
    const float delta_x = other_x - self_x;
    const float squared_z = delta_z * delta_z;
    const float squared_x = delta_x * delta_x;
    const float radius_sum = radius_self + radius_other;
    const float distance = std::sqrt(squared_z + squared_x);
    if (radius_sum < distance) {
        return;
    }
    float best_distance = 0.0f;
    float best_x = 0.0f;
    float best_y = 0.0f;
    Ptr<Object_088AB6C4_entry> other_record = address_of(other->outline);
    for (u32 outer = 0u; outer < 8u; ++outer, ++other_record) {
        const float point_x = other_record->point.x;
        const float point_y = other_record->point.y;
        float near_x = 0.0f;
        float near_y = 0.0f;
        float near_distance = 0.0f;
        Ptr<Object_088AB6C4_entry> a = address_of(self->f240);
        Ptr<Object_088AB6C4_entry> b = address_of(self->outline);
        bool exhausted = true;
        bool crossed = false;
        for (u32 inner = 0u; inner < 8u; ++inner) {
            const float a_x = a->point.x;
            const float a_y = a->point.y;
            const float b_x = b->point.x;
            const float b_y = b->point.y;
            const float point_to_a_y = point_y - a_y;
            const float point_to_a_x = point_x - a_x;
            const float a_to_b_x = b_x - a_x;
            const float a_to_b_y = b_y - a_y;
            const float side_1 = a_to_b_x * point_to_a_y;
            const float side_2 = a_to_b_y * point_to_a_x;
            const float side_3 = delta_z * point_to_a_y;
            const float side_4 = delta_x * point_to_a_x;
            const float first_cross = side_1 - side_2;
            const float second_cross = side_3 - side_4;
            if (first_cross < 0.0f) {
                // Out of the inner ring: the asm's jump skips the best-value update below.
                exhausted = false;
                break;
            }
            // After the first crossing of this point only the inner-ring test goes on.
            if (crossed || second_cross < 0.0f) {
                a = b;
                ++b;
                continue;
            }
            const float point_to_b_y = point_y - b_y;
            const float point_to_b_x = point_x - b_x;
            const float third_cross = delta_z * point_to_b_y - delta_x * point_to_b_x;
            if (0.0f < third_cross) {
                a = b;
                ++b;
                continue;
            }
            const float denominator = second_cross - third_cross;
            const float scale = denominator != 0.0f ? second_cross / denominator : 0.0f;
            const float offset_y = scale * a_to_b_y - point_to_a_y;
            const float offset_x = scale * a_to_b_x - point_to_a_x;
            crossed = true;
            near_y = offset_y;
            near_x = offset_x;
            near_distance = delta_z * offset_x + delta_x * offset_y;
            a = b;
            ++b;
        }
        if (exhausted && best_distance < near_distance) {
            best_y = near_y;
            best_x = near_x;
            best_distance = near_distance;
        }
    }
    if (!(0.0f < best_distance)) {
        return;
    }
    const float half = 0.5f;
    const float scaled_y = best_y * half;
    const float scaled_x = best_x * half;
    translate_body_and_corners(game, other, scaled_x, scaled_y);
    translate_body_and_corners(game, self, -scaled_x, -scaled_y);
}

// ---- 0x088ACD24: for each of the eight 0x44-byte entries at self+0x60 whose word at +0x24 has bit 1 set, build two
// vectors (entry+0x14/+0x18 and a 68-byte-stride table entry), test the angle between them (outside [0,1] clears the
// entry's bit 1), and otherwise offset self+8 and entry+8 by a half-scale cross product, plus a second correction on
// self+0x3C / entry+0x3C when the cross of two stored vectors points back. v0 = 8 on exit. ----
GT_FUNCTION(0x088ACD24u, resolve_corner_contacts, Void, (Game &game, Ptr<Object_088AB42C> self)) {
    GT_FRAME(0x70u);
    const Ptr<Object_088AB868_2> pair_value = address_of(self->motion);
    GT_LOCAL(float[2], first, 0u);
    GT_LOCAL(Object_08B4ABCC, forward, 8u);
    GT_LOCAL(Object_08B4ABCC_1, side, 0x10u);
    GT_LOCAL(Object_08B4ABCC, stored, 0x18u);
    GT_LOCAL(float[2], offset, 0x20u);
    u32 entry = self + 0x60u;
    for (u32 index = 0u; index != 8u; ++index) {
        if ((word(game, entry + 0x24u) & 2u) == 0u) {
            entry += 0x44u;
            continue;
        }
        u32 row = word(game, entry + 0x44u);
        const Ptr<Object_088ACD24_table> table = word(game, entry + 0x40u);
        forward.x = float_at(game, entry + 0x14u);
        forward.y = float_at(game, entry + 0x18u);
        const Ptr<float> target = address_of(table->samples[row].f4);
        subtract_vector2(game, &forward.x, &forward.x, target);
        row = (row + 1u) & 7u;
        const Ptr<Object_088ACD24_sample> sample = address_of(table->samples[row]);
        side.x = sample->f4;
        side.y = sample->f8;
        subtract_vector2(game, &side.x, &side.x, target);
        const float length = dot_vector2(game, pointer_cast<Object_08B4ABCC>(&side), &side);
        const float inverse = 1.0f / length;
        const float cosine = hot::psp_mul(inverse, dot_vector2(game, &forward, &side));
        if (cosine < 0.0f || 1.0f < cosine) {
            put(game, entry + 0x24u, word(game, entry + 0x24u) & ~2u);
            entry += 0x44u;
            continue;
        }
        if (0.0f < cross_vector2(game, pointer_cast<Object_088AB868_2>(&forward), pointer_cast<Object_088AB868_2>(&side))) {
            put(game, entry + 0x24u, word(game, entry + 0x24u) & ~2u);
        } else {
            first[0] = side.x;
            first[1] = side.y;
            scale_vector2(game, &first[0], cosine);
            offset[0] = first[0];
            offset[1] = first[1];
            subtract_vector2(game, &offset[0], &offset[0], &forward.x);
            scale_vector2(game, &offset[0], 0.5f);
            add_vector2(game, address_of(self->pose.x), address_of(self->pose.x), &offset[0]);
            subtract_vector2(game, address_of(table->f8), address_of(table->f8), &offset[0]);
        }
        stored.x = pair_value->x;
        stored.y = pair_value->y;
        subtract_vector2(game, &stored.x, &stored.x, address_of(table->f3C));
        if (cross_vector2(game, pointer_cast<Object_088AB868_2>(&stored), pointer_cast<Object_088AB868_2>(&side)) < 0.0f) {
            const float scale = hot::psp_mul(inverse, dot_vector2(game, &stored, &side));
            scale_vector2(game, &side.x, scale);
            subtract_vector2(game, &side.x, &side.x, &stored.x);
            scale_vector2(game, &side.x, 0.5f);
            add_vector2(game, address_of(pair_value->x), address_of(pair_value->x), &side.x);
            subtract_vector2(game, address_of(table->f3C), address_of(table->f3C), &side.x);
        }
        entry += 0x44u;
    }
}

GT_FUNCTION(0x088AD9B8u, set_box_and_rebuild_corners, Void, (Game &game, Ptr<Object_088AB45C> object, float first, float second, float third, float fourth, float fifth, float sixth)) {
    bits(object->first_extent) = bits_of(first);
    bits(object->second_extent) = bits_of(second);
    bits(object->third_extent) = bits_of(third);
    bits(object->fourth_extent) = bits_of(fourth);
    object->f42C = bits_of(fifth);
    const float scaled_sixth = hot::psp_mul(g_box_corner_scale, sixth);
    object->f430 = bits_of(scaled_sixth);
    rebuild_box_corners(game, object);
}

// 0x088AD9E0 (a0 = object): the per-frame pass over the eight 0x44-byte slots at a0+0x44*k (flags word +0x84, node at
// +0x98, the frame's point at +0x70 and chain at +0x80). Each live slot walks its node path, normalises the segment
// direction, and accumulates into the object's +0x48. v0 = 8 (the loop counter's last value).
GT_FUNCTION(0x088AD9E0u, resolve_corner_path_contacts, Void, (Game &game, Ptr<Object_088AB42C> self)) {
    GT_FRAME(0x80u);
    GT_LOCAL(float[2], local_0, 0u);
    GT_LOCAL(Object_08B4ABCC, local_8, 8u);
    GT_LOCAL(Object_08B4ABCC_1, local_10, 0x10u);
    GT_LOCAL(float[2], local_18, 0x18u);
    GT_LOCAL(Object_088AB868_2, local_20, 0x20u);
    const Ptr<Object_088AB868_2> aim = address_of(self->motion);     // +0x38(sp)
    const Ptr<float> base = address_of(self->pose.x);     // +0x30(sp)
    Ptr<Object_088AD9E0_chain> chain = self + 0x80u;
    Ptr<Object_088ABCA8_entry> point = self + 0x70u;
    u32 slot = self;
    for (u32 round = 0u;;) {
        if ((word(game, slot + 0x84u) & 1u) != 0u) {
            const Ptr<Object_088AD9E0_flags> flags = slot + 0x84u;
            Ptr<Object_088AD9E0_node> node = word(game, slot + 0x98u);
            u32 next = node + 0x10u;
            if (s16(node->offset) < 0) next += (static_cast<u32>(static_cast<s16>(node->offset)) << 4);
            const Ptr<Object_088AB868_2> direction = address_of(chain->direction);
            const Ptr<Object_088AD9E0_forward> forward = address_of(point->forward);
            local_8.y = point->forward.y + node->y;
            local_8.x = point->forward.x - node->x;
            float projection = dot_vector2(game, &local_8, pointer_cast<Object_08B4ABCC_1>(direction));
            bool have_segment = false;
            if (!(projection < 0.0f)) {
                const float near = float_at(game, next);
                const float far = float_at(game, next + 8u);
                const float cross = hot::psp_mul(near - node->x, direction->x) -
                                    hot::psp_mul(far - node->y, direction->y);
                if (cross < projection) {
                    u32 other = next + 0x10u;
                    if (s16_at(game, next + 0xCu) < 0) other += (static_cast<u32>(static_cast<s16>(u16_at(game, (next + 0xCu)))) << 4);
                    local_10.x = float_at(game, other) - near;
                    local_10.y = far - float_at(game, other + 8u);
                    node = next;
                    have_segment = true;
                }
            } else {
                const Ptr<Object_088AD9E0_link> link = word(game, slot + 0x98u);
                u32 other = link - 0x10u;
                if (s16(link->link_offset) > 0) other += (static_cast<u32>(static_cast<s16>(link->link_offset)) << 4);
                local_10.y = float_at(game, other + 8u) - node->y;
                local_10.x = node->x - float_at(game, other);
                node = other;
                have_segment = true;
            }
            if (have_segment) {
                const float norm = std::sqrt(func_08B4A708(game, pointer_cast<Object_088AB868_2>(&local_10)));
                scale_vector2(game, &local_10.x, 1.0f / norm);
                chain->direction.x = local_10.x;
                direction->y = local_10.y;
                put(game, slot + 0x98u, node);
                local_8.y = forward->y + node->y;
                local_8.x = point->forward.x - node->x;
                projection = dot_vector2(game, &local_8, &local_10);
            }
            bool clear = false;
            const float reach = cross_vector2(game, aim, direction);
            if (0.0f <= reach) {
                const float ahead = cross_vector2(game, pointer_cast<Object_088AB868_2>(&local_8), direction);
                if (0.0f < ahead) {
                    local_10.y = hot::psp_mul(projection, direction->y) -
                                                        node->y - forward->y;
                    local_10.x = hot::psp_mul(projection, direction->x) + node->x -
                                                        forward->x;
                    add_vector2(game, base, base, &local_10.x);
                    local_18[1] = aim->y;
                    local_18[0] = self->motion.x;
                    const float length = dot_vector2(game, pointer_cast<Object_08B4ABCC>(direction), pointer_cast<Object_08B4ABCC_1>(aim));
                    local_0[0] = direction->x;
                    local_0[1] = direction->y;
                    scale_vector2(game, &local_0[0], length);
                    self->motion.x = local_0[0];
                    aim->y = local_0[1];
                    subtract_vector2(game, &local_18[0], &local_18[0], address_of(aim->x));
                    local_20.y = forward->y;
                    local_20.x = forward->x;
                    subtract_vector2(game, &local_20.x, &local_20.x, base);
                    const float energy = self->motion.fC;
                    const float ahead_gain = cross_vector2(game, &local_20, pointer_cast<Object_088AB868_2>(&local_18[0]));
                    const float scale = hot::psp_mul(ahead_gain, self->mass) *
                                        (-1.0f / self->inertia);
                    self->motion.fC = energy + scale;
                } else {
                    clear = true;
                }
            } else {
                clear = true;
            }
            if (clear) {
                const u32 live = flags->live_flags;
                flags->live_flags = live & ~1u;
            }
        }
        ++round;
        ++chain;
        ++point;
        slot += 0x44u;
        if (round == 8u) break;
    }
}

// Contact step between two bodies: the impulse from `object`'s entry number +0x3D0 in `other` moves both velocities (+0x3C) and
// angular velocities (+0x48); with a part at +0x3FC and a strong enough impulse it also records an event at +0x400..+0x43F.
// Returns the length of the impulse.
GT_FUNCTION(0x088AE41Cu, apply_two_body_impulse, Float, (Game &game, Ptr<Object_088AB42C> object, Ptr<Object_088AB42C> other)) {
    GT_FRAME(0xD0u);
    const u32 entry_at = frame.at(0x84u);
    const u32 point_at = frame.at(0x80u);
    GT_LOCAL(float, sine_at, 0u);
    GT_LOCAL(float, cosine_at, 4u);
    GT_LOCAL(float, other_sine_at, 8u);
    GT_LOCAL(float, other_cosine_at, 0xCu);
    GT_LOCAL(float[2], other_change, 0x10u);
    GT_LOCAL(float[2], change, 0x18u);
    GT_LOCAL(Object_088ACFD8_1, impulse, 0x20u);
    GT_LOCAL(Object_088AB868, arm, 0x28u);
    GT_LOCAL(Object_088AB868, other_arm, 0x30u);
    GT_LOCAL(Object_08B4BA68_1, position, 0x38u);
    GT_LOCAL(Vector4, rotation, 0x44u);
    GT_LOCAL(Vector4, other_rotation, 0x54u);
    const u32 matrix = frame.at(0x64u);

    put(game, entry_at, other + object->outer_index * 0x44u + 0x60u);
    compute_sine_and_cosine(game, &sine_at, &cosine_at, object->pose.angle);
    compute_sine_and_cosine(game, &other_sine_at, &other_cosine_at, other->pose.angle);
    const float other_sine = other_sine_at;
    const float sine = sine_at;
    const float cosine = cosine_at;
    const float other_cosine = other_cosine_at;
    const Ptr<Object_088AE41C_contact> contact = word(game, entry_at) + 4u;
    const Ptr<Object_088AB868_2> point = object + 0x3F0u;
    put(game, point_at, point);
    rotation.w = cosine;
    other_rotation.z = -other_sine;
    rotation.x = cosine;
    other_rotation.y = other_sine;
    other_rotation.w = other_cosine;
    other_rotation.x = other_cosine;
    rotation.y = sine;
    rotation.z = -sine;
    compute_two_body_impulse(game, object, &impulse, &rotation, &other_rotation, other);
    push_apart_along_normal(game, object, &rotation, &other_rotation, other);
    func_08B4D0C8(game, pointer_cast<Object_08B4D0C8>(&rotation));
    func_08B4D0C8(game, pointer_cast<Object_08B4D0C8>(&other_rotation));

    const u32 flags = bits(contact->flags.offer);
    contact->f3C = object;
    bits(contact->flags.offer) = flags | 0x2u;
    contact->inner_index = object->inner_index;
    const float mass = object->mass;
    const float impulse_y = impulse.impulse_y;
    const float impulse_x = impulse.impulse_x;
    change[1] = impulse_y;
    change[0] = impulse_x;
    scale_vector2(game, &change[0], 1.0f / mass);
    add_vector2(game, address_of(object->motion.x), address_of(object->motion.x), &change[0]);
    multiply_matrix2_by_vector_copy(game, &arm, &rotation, pointer_cast<Object_088AB868_2>(&impulse));
    float spin = object->motion.fC;
    const float torque = cross_vector2(game, word(game, point_at), pointer_cast<Object_088AB868_2>(&arm));
    const float inertia = object->inertia;
    const float other_mass = other->mass;
    const float again_x = impulse.impulse_x;
    const float again_y = impulse.impulse_y;
    other_change[0] = again_x;
    other_change[1] = again_y;
    spin += psp_mul(torque, 1.0f / inertia);
    object->motion.fC = spin;
    scale_vector2(game, &other_change[0], 1.0f / other_mass);
    subtract_vector2(game, address_of(other->motion.x), address_of(other->motion.x), &other_change[0]);
    multiply_matrix2_by_vector_copy(game, &other_arm, &other_rotation, pointer_cast<Object_088AB868_2>(&impulse));
    float other_spin = other->motion.fC;
    const float other_torque = cross_vector2(game, address_of(contact->flags), pointer_cast<Object_088AB868_2>(&other_arm));
    const float other_inertia = other->inertia;
    const Ptr<Car> part = bits(object->contact_result.f1C);
    other_spin += psp_mul(other_torque, -1.0f / other_inertia);
    other->motion.fC = other_spin;

    if (part != 0u) {
        const float strength = dot_vector2(game, pointer_cast<Object_08B4ABCC>(&impulse), pointer_cast<Object_08B4ABCC_1>(&impulse));
        object->impulse_strength = strength;
        if (float_of(0x4BE4E1C0u) < strength) {
            const float point_x = object->contact_result.f10;
            const Ptr<Car> first_part = bits(object->contact_result.f1C);
            const float point_y = float_at(game, word(game, point_at) + 0x4u);
            position.vector.x = point_x;
            position.vector.y = 0.0f;
            position.vector.z = -point_y;
            const float angle_x = blend_base_vector_x(game, first_part, 0.0f);
            const float angle_y = blend_base_vector_z(game, bits(object->contact_result.f1C), 0.0f);
            const float angle_z = blend_base_vector_y(game, bits(object->contact_result.f1C), 0.0f);
            quaternion_from_euler_add_w(game, matrix, angle_x, angle_y, -angle_z);
            func_08B4BAA8(game, matrix, &position);

            const float origin_x = object->wheel_pose.x;
            const float local_x = position.vector.x;
            const float origin_z = object->wheel_pose.fC;
            float world_y = position.vector.y;
            const float world_x = local_x + origin_x;
            const Ptr<Car> height_part = bits(object->contact_result.f1C);
            world_y += origin_z;
            object->contact_result.offer = world_x;
            const float height = func_089552E8(game, height_part);
            const float lift = psp_mul(height, float_of(0x3E99999Au));
            float world_z = position.vector.z;
            world_y += lift;
            put_float(game, object + 0x404u, world_y);
            world_z -= object->wheel_pose.y;
            put_float(game, object + 0x408u, world_z);
            const Ptr<Object_088AE41C_entry> entry = word(game, entry_at);
            const float normal_x = entry->normal_x;
            const float normal_y = entry->normal_y;
            put_float(game, object + 0x40Cu, -normal_x);
            object->normal_y = normal_y;
            put(game, object + 0x410u, 0u);
            object->f43F = 1u;
        }
    }
    return std::sqrt(func_08B4A708(game, pointer_cast<Object_088AB868_2>(&impulse)));
}

// 0x088AECC8 (a0 = the vehicle state): one steering/attitude step, all floats. The frame builds a point
// pair at sp (0x08B67C24 with the float at +0x14 gives sp+0 / sp+4), a zero point at sp+0x28 from the
// object selected by the index at +0x3DC (records of 0x28 bytes from +0x280, the object at +0x28 of the
// record holds two floats pitted against the object's +0x8 / +0xC), 0x08B4AD90 builds the pair at sp+0x18
// from sp+0x48 and the record's +0x14; the heading pair at sp+0x20 is the +0x3C / +0x40 pair plus that
// pair scaled by the float at +0x48. 0x088AD680 and 0x088ACA78 integrate (sp+0x10 / sp+0x20 / sp+0x30), the
// cross product of sp+0x28 with sp+0x10 over +0x430 updates the float at +0x48, the merged pair at sp+0x8
// is scaled by 1/+0x42C and added into the +0x3C pair, and the heading at +0x44 grows by (sp+0x38)/+0x42C.
// The +0x44 clamp only fires for an unordered / negative value; when the heading is positive and the +0x3C
// pair is longer than 5.0 the heading is negated. With the word at +0x3FC set, +0x400..+0x418 are filled
// (0x089552E8's +0xC float times 0.3 into +0x404) and +0x43F is set. v0 is not a result: $f0 = sqrt of the
// squared length of sp+0x10.
GT_FUNCTION(0x088AECC8u, apply_single_body_impulse, Float, (Game &game, Ptr<Object_088AB42C> self)) {
    GT_FRAME(0x90u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float[2], local_8, 8u);
    GT_LOCAL(Object_088AD680_1, local_10, 0x10u);
    GT_LOCAL(Object_088AB868, local_18, 0x18u);
    GT_LOCAL(Object_088ACA78_2, local_20, 0x20u);
    GT_LOCAL(Vector4, local_48, 0x48u);
    const float one = 1.0f;
    compute_sine_and_cosine(game, &local_0, &local_4, self->pose.angle);
    const float sine = local_0;
    const float cosine = local_4;
    const u32 block = self + 0x280u + self->other_index * 0x28u;
    local_48.z = -sine;
    local_48.y = sine;
    local_48.w = cosine;
    local_48.x = cosine;
    const Ptr<Object_088AECC8_link> link = word(game, block + 0x28u);
    put_float(game, frame.at(0x28u), link->f0 - self->pose.x);
    put_float(game, frame.at(0x2Cu), -link->f8 - self->pose.y);
    multiply_matrix2_by_vector_copy(game, &local_18, &local_48, block + 0x14u);
    const float speed = self->motion.fC;
    const float along = hot::psp_mul(speed, float_at(game, frame.at(0x28u)));
    const float across = hot::psp_mul(speed, float_at(game, frame.at(0x2Cu)));
    local_20.position_y = self->motion.y + along;
    local_20.position_x = self->motion.x - across;
    compute_impulse_vector(game, self, &local_10, address_of(local_20), pointer_cast<Object_088AB868_2>(&local_18), frame.at(0x28u));
    compute_capped_projection_direction(game, self, pointer_cast<Object_088AB868_2>(&local_10), &local_20, frame.at(0x30u));
    float travelled = self->motion.fC;
    const float cross = cross_vector2(game, frame.at(0x28u), pointer_cast<Object_088AB868_2>(&local_10));
    const float inverse_side = one / self->inertia;
    const float inverse_turn = one / self->mass;
    const float merged_x = local_10.f4 + float_at(game, frame.at(0x34u));
    const float merged_y = local_10.x_component + float_at(game, frame.at(0x30u));
    local_8[1] = merged_x;
    local_8[0] = merged_y;
    local_10.x_component = merged_y;
    local_10.f4 = merged_x;
    travelled = travelled + hot::psp_mul(cross, inverse_side);
    self->motion.fC = travelled;
    scale_vector2(game, &local_8[0], inverse_turn);
    add_vector2(game, address_of(self->motion.x), address_of(self->motion.x), &local_8[0]);
    const float turn_rate = one / self->mass;
    const float previous = self->motion.f8;
    const float heading = previous + hot::psp_mul(float_at(game, frame.at(0x38u)), turn_rate);
    self->motion.f8 = heading;
    float clamped = heading;
    // The heading stops at zero when it crosses it (the compare uses the value before the step).
    if (0.0f <= previous) {
        if (heading < 0.0f) {
            clamped = 0.0f;
            self->motion.f8 = 0.0f;
        }
    } else if (0.0f < heading) {
        clamped = 0.0f;
        self->motion.f8 = 0.0f;
    }
    if (0.0f < clamped) {
        if (5.0f < std::sqrt(func_08B4A708(game, address_of(self->motion)))) {
            self->motion.f8 = -self->motion.f8;
        }
    }
    if (bits(self->contact_result.f1C) != 0u) {
        put_float(game, self + 0x40Cu, -float_of(local_18.x));
        self->normal_y = float_of(local_18.y);
        put(game, self + 0x410u, 0u);
        const float squared = dot_vector2(game, pointer_cast<Object_08B4ABCC>(&local_10), pointer_cast<Object_08B4ABCC_1>(&local_10));
        self->impulse_strength = squared;
        self->contact_result.offer = float_at(game, frame.at(0x28u)) + self->wheel_pose.x;
        float drift = self->wheel_pose.fC;
        put_float(game, frame.at(0x44u), -float_at(game, frame.at(0x2Cu)));
        put_float(game, frame.at(0x3Cu), float_at(game, frame.at(0x28u)));
        put_float(game, frame.at(0x40u), 0.0f);
        const float rate = func_089552E8(game, bits(self->contact_result.f1C));
        drift = drift + hot::psp_mul(rate, 0.3f);
        put_float(game, self + 0x404u, drift);
        put_float(game, self + 0x408u, float_at(game, frame.at(0x44u)) - self->wheel_pose.y);
        self->f43F = 1u;
    }
    return std::sqrt(func_08B4A708(game, pointer_cast<Object_088AB868_2>(&local_10)));
}

// Class_08CC2EE8_probe_ground_under_contact(this, contact) -> whether the course (+0x4) has ground under the contact point (raised by
// 2): cast_down_to_floor's hit fills the contact's normal and surface (+0xC..+0x34) and clears +0x2C; a miss
// sets +0x2C.
GT_FUNCTION(0x088AEFD4u, Class_08CC2EE8_probe_ground_under_contact, Word, (Game &game, Ptr<Object_088AEFD4> self, Ptr<Object_088AEFD4_1> contact)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Vector3, local_0, 0u);
    put(game, frame.at(64u), 0xFFFFFFFFu);
    bits(local_0.x) = contact->x;
    bits(local_0.y) = std::bit_cast<u32>(contact->y + 2.0f);
    bits(local_0.z) = contact->z;
    put(game, frame.at(60u), 0u);
    const u32 hit = cast_down_to_floor(game, self->f4, frame.at(12u), &local_0);
    if (hit != 0u) {
        contact->f30 = word(game, frame.at(60u));
        contact->f34 = word(game, frame.at(64u));
        contact->fC = word(game, frame.at(16u));
        for (u32 i = 0; i < 6u; ++i) contact->f10[i] = word(game, frame.at(32u + 4u * i));
        contact->f2D = static_cast<u8>(word(game, frame.at(24u)));
        contact->f2F = static_cast<u8>(word(game, frame.at(28u)));
        contact->f2C = 0u;
    } else {
        contact->f2C = 1u;
    }
    return hit;
}

// Sets the default values of the a1 record; answers 1.
GT_FUNCTION(0x088AF0B0u, Class_08CC2F00_set_default_values, Word, (Game &game, Ptr<Object_088AF0B0>, Ptr<Object_088AF0B0_1> record)) {
    record->f10 = 1.0f;
    record->f30 = 0xFFFFFFFFu;
    record->f34 = 0xFFFFFFFFu;
    record->f2C = 0u;
    record->fC = 0u;
    record->f18 = 0u;
    record->f1C = 1.0f;
    record->f20 = 0u;
    record->f24 = 0u;
    record->f14 = 0u;
    record->f2D = 0u;
    record->f2F = 0u;
    return 1u;
}

GT_FUNCTION(0x088AF0F8u, func_088AF0F8, Void, (Game &game, Ptr<Object_088AF0F8> self)) {
    self->method_table = methods_08CC2F48;
    operator_delete(game, self);
}

// Allocates and constructs an array of 0x440-byte elements plus a table of pointers, cleared.
GT_FUNCTION(0x088AF108u, Class_08CC2F18_allocate_element_arrays, Word, (Game &game, Ptr<Object_088AF0F8> self, u32 count)) {
    GT_FRAME(0x20u);
    u32 bytes = count << 6u;
    const Ptr<Object_088ABCA8_1> first = static_cast<u32>(operator_new_array(game, bytes));
    bytes += count << 10u;
    self->pose_array = first;
    const Ptr<Object_088AF108_block> block = static_cast<u32>(operator_new_array(game, bytes + 4u));
    block->count = count;
    const Ptr<Object_088AB42C> elements = address_of(block->elements);
    if (count != 0u) {
        Ptr<Object_088AB42C> element = elements;
        u32 index = 0u;
        do {
            Class_08CC2ED8_construct(game, element);
            index += 1u;
            ++element;
        } while (index != count);
    }
    self->record_array = elements;
    const Ptr<u32> pointers = static_cast<u32>(operator_new_array(game, count << 2u));
    self->element_pointers = pointers;
    self->f20 = 1u;
    self->element_count = count;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        Ptr<u32> slot = 0u;
        do {
            const Ptr<u32> base = self->element_pointers;
            slot = address_of(base[index]);
            index += 1u;
            *slot = 0u;
        } while (count != index);
        return slot;
    }
    return 1u;
}

GT_FUNCTION(0x088AF2A4u, func_088AF2A4, Void, (Game &game, Ptr<Object_088AF0F8> self, u32 second, Ptr<Object_08891080_2> first)) {
    self->user_data = first;
    self->callback = second;
}

// Sets word index of the array at +8 to 1.
GT_FUNCTION(0x088AF2B0u, func_088AF2B0, Word, (Game &game, Ptr<Object_088AF0F8> self, u32 index)) {
    const Ptr<u32> items = self->element_pointers;
    items[index] = 1u;
    return items;
}

// Clears entry index of the array at +8.
GT_FUNCTION(0x088AF310u, func_088AF310, Word, (Game &game, Ptr<Object_088AF0F8> self, u32 index)) {
    const Ptr<u32> base = self->element_pointers;
    base[index] = 0u;
    return base;
}

// func_088C50C4 with other constants:
GT_FUNCTION(0x088AF324u, func_088AF324, Word, (Game &game, Ptr<Object_088AF0F8> self, u32 index)) {
    return self->pose_array + (index << 6);
}

// Stores a byte in entry `index` (0x440 bytes each) of the table at +0x10.
GT_FUNCTION(0x088AF334u, set_entry_byte, Void, (Game &game, Ptr<Object_088AF334> self, u32 index, u32 value)) {
    const Ptr<Object_088AF334_entry> entry = (index << 6) + (index << 10) + self->entries;
    entry->f43E = static_cast<u8>(value);
}

GT_FUNCTION(0x088AF350u, Class_08CC2F18_advance_particle, Void, (Game &game, Ptr<Object_088AF0F8> self, u32 index)) {
    // Advances one particle's position (+0x0) and one more value (+0x20) by their rates times the step.
    const Ptr<u32> flags = self->element_pointers;
    if (flags == 0) return;
    const Ptr<Object_088ABCA8_1> entries = self->pose_array;
    if (entries == 0) return;
    const u32 active = flags[index];
    if (active == 0) return;
    const Ptr<Object_088ABCA8_1> entry = entries + (index << 6);
    const float step = entry->step;
    for (u32 axis = 0; axis < 3; ++axis) {
        const float rate = entry->rates[axis];
        const float current = entry->positions[axis];
        entry->positions[axis] = current + hot::psp_mul(step, rate);
    }
    const float rate = entry->angular_rate;
    const float current = entry->angle;
    entry->angle = current + hot::psp_mul(step, rate);
}

// 0x088AF3C8 (set, value): over the set's records (stride 0x440 at +0x10, count at +4, an index table at +8) it finds
// the highest word at +0x3F8 and collects the indices whose entry exists and whose +0x3F8 word equals `threshold`; two rounds of
// contact tests and record updates follow, picking the closest hit (float at +0x3C8). Returns 1 when threshold < highest.
GT_FUNCTION(0x088AF3C8u, step_group_collisions, Word, (Game &game, Ptr<Object_088AF0F8> self, u32 value_to_match)) {
    const s32 threshold = static_cast<s32>(value_to_match);
    GT_FRAME(0x80u);
    const s32 count = static_cast<s32>(self->element_count);
    s32 highest = -1;
    Frame list_block(game, (static_cast<u32>(count) * 4u + 0x1Eu) & ~15u);  // where the original keeps `list`; the callees' frames go below
    std::vector<u32> list;
    auto record = [&](u32 index) { return self->record_array + index * 0x440u; };
    if (count > 0) {
        s32 limit = count;
        u32 offset = 0u;
        for (s32 index = 0; index < limit; ++index) {
            const s32 value = static_cast<s32>(word(game, self->record_array + offset + 0x3F8u));
            if (highest < value) highest = value;
            offset += 0x440u;
            const u32 entry = self->element_pointers[index];
            if (entry != 0u && threshold == value) {
                list.push_back(static_cast<u32>(index));
                limit = static_cast<s32>(self->element_count);
            }
        }
    }
    const u32 listed = static_cast<u32>(list.size());
    if (listed == 0u) return threshold < highest ? 1u : 0u;
    for (u32 i = 0u; i < listed; ++i) {
        const u32 index = list[i];
        const Ptr<Object_088ABCA8_1> pose = self->pose_array + index * 0x40u;
        set_pose(game, record(index), pose);
    }
    for (u32 round = 0u; round != 2u; ++round) {
        if (self->f20 != 0u) {
            // Contact pairs among the listed records, both orders.
            for (u32 i = 0u; i + 1u < listed; ++i) {
                const Ptr<Object_088AB42C> first = record(list[i]);
                for (u32 j = i + 1u; j < listed; ++j) {
                    const Ptr<Object_088AB42C> second = record(list[j]);
                    if (first->f43E != 0u && second->f43E != 0u) {
                        resolve_outline_collision(game, first, second);
                        resolve_outline_collision(game, second, record(list[i]));
                    }
                }
            }
        }
        for (u32 i = 0u; i < listed; ++i) {
            const u32 index = list[i];
            resolve_corner_contacts(game, record(index));
            resolve_corner_path_contacts(game, record(index));
            update_swept_bounding_box(game, record(index));
        }
        // Scan the listed records for the closest one that passes 0x088AB884.
        float best = 2.0f;
        bool found = false;
        s32 best_index = -1;
        s32 partner = -1;
        for (u32 i = 0u; i < listed; ++i) {
            const u32 index = list[i];
            const Ptr<Object_088ABCA8_1> shape = self->pose_array + index * 0x40u;
            const Ptr<Object_088AB42C> entry_record = record(index);
            const u32 context = self->source_object;
            const u32 shape_first = shape->shape_first;
            const u32 shape_second = shape->shape_second;
            if (find_nearest_segment_hit(game, entry_record, context, shape_first, shape_second) != 0u) {
                const float distance = entry_record->hit_distance;
                if (distance < best) {
                    best = distance;
                    best_index = static_cast<s32>(index);
                    found = true;
                }
            }
        }
        if (self->f20 != 0u) {
            for (u32 i = 0u; i < listed; ++i) {
                const u32 outer = list[i];
                const Ptr<Object_088AB42C> outer_record = record(outer);
                if (outer_record->f43E == 0u) continue;
                for (u32 j = 0u; j != listed; ++j) {
                    if (i == j) continue;
                    const u32 other = list[j];
                    const Ptr<Object_088AB42C> other_record = record(other);
                    if (other_record->f43E == 0u) continue;
                    if (test_body_contact(game, outer_record, other_record) == 0u) continue;
                    const float distance = outer_record->hit_distance;
                    if (best <= distance) continue;
                    best = distance;
                    partner = static_cast<s32>(other);
                    best_index = static_cast<s32>(outer);
                    found = true;
                }
            }
        }
        if (!found) break;
        if (best_index < 0) continue;
        for (u32 i = 0u; i < listed; ++i) move_to_time(game, record(list[i]), best);
        const Ptr<Object_088AB42C> winner = record(static_cast<u32>(best_index));
        u32 mode = 1u;
        if (partner < 0) {
            mode = 0u;
            if (winner->f43A != 0u) {
                best = update_motion_state(game, winner);
            } else if (winner->f43B == 0u) {
                best = 0.0f;
            } else {
                best = apply_single_body_impulse(game, winner);
            }
            partner = -1;
        } else {
            best = apply_two_body_impulse(game, winner, record(static_cast<u32>(partner)));
        }
        const Ptr<Car> winner_target = bits(winner->contact_result.f1C);
        if (winner_target != 0u) apply_group_collision_impact(game, winner_target, mode, 0u, best);
        if (partner >= 0) {
            const Ptr<Car> partner_target = word(game, record(static_cast<u32>(partner)) + 0x3FCu);
            if (partner_target != 0u) apply_group_collision_impact(game, partner_target, mode, 0u, best);
        }
        const u32 callback = self->callback;
        if (callback != 0u) {
            const Ptr<Object_08891080_2> user = self->user_data;
            call_pointer(game, callback, {static_cast<u32>(best_index), static_cast<u32>(partner), user}, {best});
        }
    }
    for (u32 i = 0u; i < listed; ++i) {
        const u32 index = list[i];
        const Ptr<Object_088ABCA8_1> shape = self->pose_array + index * 0x40u;
        const Ptr<Object_088AB42C> entry_record = record(index);
        const u32 context = self->source_object;
        const u32 shape_first = shape->shape_first;
        const u32 shape_second = shape->shape_second;
        visit_segments_near_points(game, entry_record, context, shape_first, shape_second);
        const Ptr<Object_088AB42C> moved_record = record(index);
        const Ptr<Object_088ABCA8_1> pose = self->pose_array + index * 0x40u;
        export_positions_and_angle(game, pointer_cast<Object_088AC10C>(moved_record), pose);
    }
    return threshold < highest ? 1u : 0u;
}

// Class_08CC2F18_step_all_group_collisions(this): step_group_collisions(this, i) for i = 0, 1, ... while it holds, when +0x8, +0xC and
// +0x14 are all set.
GT_FUNCTION(0x088AF9F4u, Class_08CC2F18_step_all_group_collisions, Word, (Game &game, Ptr<Object_088AF0F8> self)) {
    Ptr<Object_088AB42C> result = 0u;
    for (const u32 offset : {0x8u, 0xCu, 0x14u}) {
        const Ptr<Object_088AB42C> answer = word(game, self + offset);
        result = answer;
        if (answer == 0u) return result;
    }
    GT_FRAME(0x10u);
    for (u32 i = 0u;; ++i) {
        const Ptr<Object_088AB42C> answer_2 = step_group_collisions(game, self, i);
        result = answer_2;
        if (answer_2 == 0u) break;
    }
    return result;
}

// Class_08CC2F18_construct_2 with other constants:
GT_FUNCTION(0x088AFA54u, Class_08CC2F18_construct, Void, (Game &game, Ptr<Object_088AF0F8> self)) {
    self->method_table = methods_08CC2F18;
    self->f20 = 1u;
    for (u32 offset = 4u; offset <= 28u; offset += 4u) put(game, self + offset, 0u);
}

// Class_08CC2F18_construct_2(this): vtable 0x08CC2F18, byte +0x20 = 1, the words +0x4..+0x1C cleared.
GT_FUNCTION(0x088AFA88u, Class_08CC2F18_construct_2, Void, (Game &game, Ptr<Object_088AF0F8> self)) {
    self->method_table = methods_08CC2F18;
    self->f20 = 1u;
    for (u32 offset = 4u; offset <= 28u; offset += 4u) put(game, self + offset, 0u);
}

GT_FUNCTION(0x088AFABCu, func_088AFABC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2F48;
    return methods_08CC2F48;
}

GT_FUNCTION(0x088AFACCu, func_088AFACC, Word, (Game &game, Ptr<Object_088AF0F8> self)) {
    self->method_table = methods_08CC2F48;
    return methods_08CC2F48;
}

// func_08929C64 with other constants:
GT_FUNCTION(0x088AFADCu, func_088AFADC, Word, (Game &game, Ptr<Object_088AEFD4> self)) {
    self->method_table = methods_08CC2EE8;
    self->f4 = 0u;
    return methods_08CC2EE8;
}

// func_088AFAF0 / func_088AFB14(this): base constructors, storing the vtable (and clearing +0x4).
GT_FUNCTION(0x088AFAF0u, func_088AFAF0, Void, (Game &game, Ptr<Object_088AF0B0> self)) {
    constexpr u32 kVtable2EE8 = methods_08CC2EE8;
    self->method_table = kVtable2EE8;
    self->f4 = 0u;
}

GT_FUNCTION(0x088AFB04u, func_088AFB04, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2158;
    return methods_08CC2158;
}

GT_FUNCTION(0x088AFB14u, func_088AFB14, Word, (Game &game, Ptr<Object_088AEFD4> self)) {
    constexpr u32 kVtable2158 = methods_08CC2158;
    self->method_table = kVtable2158;
    return kVtable2158;
}

GT_FUNCTION(0x088AFB24u, func_088AFB24, Void, (Game &game, Ptr<Object_088AEFD4> self)) {
    self->method_table = methods_08CC2158;
    operator_delete(game, self);
}

GT_FUNCTION(0x088AFB34u, func_088AFB34, Void, (Game &)) {
}

} // namespace gt::game
