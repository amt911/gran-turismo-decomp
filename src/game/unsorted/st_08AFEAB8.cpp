// Structured rewrites of functions from 08AFEAB8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFEAB8 {

using namespace gt::game::structured;

namespace {

// Quaternion product a * b of two float4 records (x, y, z, w): the vector part is the cross product plus the mixed
// scalar terms, the scalar part w = aw*bw - (ax*bx + ay*by + az*bz). Result goes to out.
static void quat_product_115(Runtime &rt, u32 out, u32 a, u32 b) {
    const float aw = float_at(rt, a);
    const float ax = float_at(rt, a + 4u);
    const float ay = float_at(rt, a + 8u);
    const float az = float_at(rt, a + 0xCu);
    const float bw = float_at(rt, b);
    const float bx = float_at(rt, b + 4u);
    const float by = float_at(rt, b + 8u);
    const float bz = float_at(rt, b + 0xCu);
    const float x = ax * bw + aw * bx + (ay * bz - az * by);
    const float y = ay * bw + aw * by + (az * bx - ax * bz);
    const float z = az * bw + aw * bz + (ax * by - ay * bx);
    const float w = aw * bw - ax * bx - ay * by - az * bz;
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    put_float(rt, out + 8u, z);
    put_float(rt, out + 0xCu, w);
}

} // namespace

} // namespace st_08AFEAB8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AFEAB8;

// One update step of the object (a0 = self, a1 = input transform, a2 = state): copies the three floats at
// self->[0xD8]+0x24, runs 0x08BAE278 on them, feeds the pair through 0x08C45F6C and 0x08BAC284 into a 3-word result via
// 0x08BAE2FC, stores it at self+0x20..+0x28, and finishes with 0x08AFEA94(self, a2).
GT_FUNCTION(0x08AFEAB8u, update_position, Void, (Game &game, Ptr<Object_08AFD67C> self, u32 input, Ptr<Object_08AFEA94_1> state)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32[4], local_0, 0u);
    GT_LOCAL(u32[3], local_10, 0x10u);
    const Ptr<Object_08AFD67C_vector> position = address_of(self->pool->f24);
    local_10[0] = position->x;
    local_10[1] = position->y;
    local_10[2] = position->z;
    const u64 sampled = func_08BAE278(game, state, address_of(local_10[0]));
    const u32 sampled_low = static_cast<u32>(sampled);
    const u32 sampled_high = static_cast<u32>(sampled >> 32);
    local_0[0] = sampled_low;
    local_0[1] = sampled_high;
    put(game, frame.at(0x40u), sampled_low);
    put(game, frame.at(0x44u), sampled_high);
    const u64 result = func_08C45F6C(game, input, address_of(local_0[0]));
    const u32 result_low = static_cast<u32>(result);
    const Ptr<Object_08AFEAB8_result_high> result_high = static_cast<u32>(result >> 32);
    local_0[2] = result_low;
    put(game, frame.at(0x40u), result_low);
    put(game, frame.at(0x44u), result_high);
    local_0[3] = result_high;
    const Ptr<Vector4> pair_low = result_high->pair_low;
    const Ptr<Vector3> pair_high = result_high->pair_high;
    rotate_vector_by_quaternion(game, frame.at(0x28u), pair_low, pair_high);
    add_vector3_2(game, frame.at(0x1Cu), local_0[2], frame.at(0x28u));
    const u32 x = word(game, frame.at(0x1Cu));
    const u32 y = word(game, frame.at(0x20u));
    const u32 z = word(game, frame.at(0x24u));
    bits(self->position.x) = x;
    bits(self->position.y) = y;
    bits(self->position.z) = z;
    copy_four_words_and_update(game, self, state);
}

// Initialises the vehicle state (self = a0): stores the quad (a3) at self+0..0xC, pair (a2) at self+0x20, triple (t0) or
// zeros at self+0x38, zeroes +0x80..+0x94, fills flags and counters (+0xE2, +0xE0, +0xD0..+0xEC) from record (a1) and the
// flags (t2, t3) and caller stack bytes, then runs the setup calls and ends with 0x08AFFCF4(self).
GT_FUNCTION(0x08B0029Cu, initialize_state, Void,
            (Game &game, Ptr<Object_08AFD524> self, Ptr<Object_088A82F8_2> record, Ptr<Vector3> pair, Ptr<Vector4> quad, Ptr<Vector3> triple, Ptr<Vector3> triple_b, u32 flag_a_word, u32 flag_b_word)) {
    const u32 flag_a = flag_a_word & 0xFFu;
    const u32 flag_b = flag_b_word & 0xFFu;
    Frame frame(game, 0x60u);
    self->f0 = quad->x;
    self->quat_y = quad->y;
    const float quad_z = quad->z;
    const u32 stack_first = u8_at(game, frame.at(0x60u));
    self->quat_z = quad_z;
    const float quad_w = quad->w;
    const u32 stack_third = u8_at(game, frame.at(0x68u));
    self->quat_w = quad_w;
    self->position.x = pair->x;
    self->position.y = pair->y;
    self->position.z = pair->z;
    if (triple != 0u) {
        self->velocity.x = triple->x;
        self->velocity.y = triple->y;
        self->velocity.z = triple->z;
    } else {
        self->velocity.x = 0.0f;
        self->velocity.z = 0.0f;
        self->velocity.y = 0.0f;
    }
    self->f80 = 0u;
    self->f88 = 0u;
    self->f84 = 0u;
    self->f8C = 0u;
    self->f94 = 0u;
    self->f90 = 0u;
    const u32 flags = flag_a | (flag_b != 0u ? 0x10u : 0u) | (stack_first != 0u ? 0x20u : 0u) |
                      (stack_third != 0u ? 0u : 0x80u);
    const u32 stack_second = word(game, frame.at(0x64u));
    self->collision_shape = record;
    self->flags = flags;
    self->chain_head = 0xFFFFu;
    self->collision_limit = 0xFFFFFFFFu;
    self->slot_index = 0xFFFFu;
    self->fE0 = stack_second & 0xFFFFu;
    self->accumulated_impulse = 0.0f;
    self->fDC = 0u;
    const Ptr<Vector3> member = address_of(record->f24);
    put_float(game, frame.at(0x14u), member->x);
    put_float(game, frame.at(0x18u), member->y);
    put_float(game, frame.at(0x1Cu), member->z);
    const u64 forwarded = func_08BAE278(game, self, frame.at(0x14u));
    put(game, frame.at(0u), static_cast<u32>(forwarded));
    put(game, frame.at(4u), static_cast<u32>(forwarded >> 32));
    put(game, frame.at(0x30u), static_cast<u32>(forwarded));
    put(game, frame.at(0x34u), static_cast<u32>(forwarded >> 32));
    rotate_vector_by_quaternion(game, frame.at(0x20u), static_cast<u32>(forwarded), static_cast<u32>(forwarded >> 32));
    add_to_vector3(game, address_of(self->position), frame.at(0x20u));
    self->rank = 0x7FFFu;
    func_08AFEA88(game, pointer_cast<Object_08AFD67C>(self));
    if (triple_b != 0u) {
        const float third_z = triple_b->z;
        const float third_x = triple_b->x;
        const float third_y = triple_b->y;
        put_float(game, frame.at(0x10u), third_z);
        put_float(game, frame.at(8u), third_x);
        put_float(game, frame.at(0xCu), third_y);
    } else {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
        put(game, frame.at(0x10u), 0u);
    }
    set_angular_velocity(game, self, frame.at(8u));
    reset_to_unit_y(game, address_of(self->plane_origin));
    update_bounding_box(game, pointer_cast<Object_08AFD67C>(self));
}

} // namespace gt::game
