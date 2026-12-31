// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Integrates one step into self; nothing when the scale self->+0xD8->+0x60 is 0. Otherwise builds the step vector,
// adds it to self + 0x38, integrates self + 0x44, updates self + 0x50, and adds rate * factor to self->+0xD4.
GT_FUNCTION(0x08AFEC54u, apply_impulse, Void, (Game &game, Ptr<Object_08AFD524> self, Ptr<Object_08AFEC54_1> first, Ptr<Vector3> second, float factor)) {
    const Ptr<Object_088A82F8_2> holder = self->collision_shape;
    const float scale = holder->scale;
    if (scale == 0.0f) return;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 vector = frame.at(0x10u);
    const u64 step = func_08C45E40(game, first, scale);
    const u32 low = static_cast<u32>(step);
    const Ptr<float> high = static_cast<u32>(step >> 32);
    put(game, frame.at(8u), low);
    put(game, frame.at(0x20u), low);
    put(game, frame.at(0x24u), high);
    put(game, frame.at(0xCu), high);
    scale_vector3_2(game, vector, frame.at(8u), high);
    add_to_vector3(game, address_of(self->velocity), vector);
    add_to_vector3(game, address_of(self->angular_velocity), second);
    const u64 next = func_08C45E2C(game, self + 0x5Cu, self + 0x44u);
    const Ptr<Object_08C468E4_1> low2 = static_cast<u32>(next);
    const Ptr<Vector3> high2 = static_cast<u32>(next >> 32);
    put(game, frame.at(0x20u), low2);
    put(game, frame.at(0x24u), high2);
    local_0 = low2;
    local_4 = high2;
    transform_vector3(game, address_of(self->f50), low2, high2);
    const float before = self->accumulated_impulse;
    const float rate = get_vector_length(game, vector);
    self->accumulated_impulse = before + psp_mul(rate, factor);
}

// One integration step on self; nothing when the scale self->+0xD8->+0x60 is zero. Builds and adds the step vectors,
// integrates self + 0x44, updates self + 0x50, then clears the floats at self + 0x80..+0x94.
GT_FUNCTION(0x08AFF62Cu, integrate_forces, Void, (Game &game, Ptr<Object_08AFF62C> self, u32 second, float step)) {
    const u32 force = self + 0x80u;
    const u32 torque = self + 0x8Cu;
    const Ptr<Object_08AFF62C_holder> holder = self->fD8;
    const float scale = holder->scale;
    if (scale == 0.0f) return;
    GT_FRAME(0xA0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(Vector3, local_28, 0x28u);
    GT_LOCAL(float, local_34, 0x34u);
    u64 value = func_08C45E40(game, force, scale);
    Ptr<Object_08C468E4_1> low = static_cast<u32>(value);
    u32 high = static_cast<u32>(value >> 32);
    local_10[0] = low;
    local_10[1] = high;
    put(game, frame.at(0x50u), low);
    put(game, frame.at(0x54u), high);
    value = func_08C45FB8(game, address_of(local_10[0]), second);
    low = static_cast<u32>(value);
    high = static_cast<u32>(value >> 32);
    local_18[0] = low;
    local_18[1] = high;
    put(game, frame.at(0x50u), low);
    put(game, frame.at(0x54u), high);
    value = func_08C45DC0(game, address_of(local_18[0]), step);
    low = static_cast<u32>(value);
    high = static_cast<u32>(value >> 32);
    put(game, frame.at(0x20u), low);
    put(game, frame.at(0x50u), low);
    put(game, frame.at(0x54u), high);
    put(game, frame.at(0x24u), high);
    const Ptr<Object_08AFF62C_first> first = Ptr<Object_08AFF62C_high>(high)->f0;
    scale_vector3_2(game, frame.at(0x40u), address_of(first->scale), first->vector);
    add_vector3_2(game, &local_34, frame.at(0x40u), Ptr<Object_08AFF62C_high>(high)->f4);
    scale_vector3_2(game, &local_28.x, frame.at(0x20u), &local_34);
    add_to_vector3(game, address_of(self->f38), &local_28);
    value = func_08C45E40(game, torque, step);
    low = static_cast<u32>(value);
    high = static_cast<u32>(value >> 32);
    put(game, frame.at(8u), low);
    put(game, frame.at(0x50u), low);
    put(game, frame.at(0x54u), high);
    put(game, frame.at(0xCu), high);
    scale_vector3_2(game, frame.at(0x40u), frame.at(8u), high);
    add_to_vector3(game, address_of(self->f44), frame.at(0x40u));
    value = func_08C45E2C(game, self + 0x5Cu, self + 0x44u);
    low = static_cast<u32>(value);
    high = static_cast<u32>(value >> 32);
    local_0 = low;
    local_4 = high;
    put(game, frame.at(0x50u), low);
    put(game, frame.at(0x54u), high);
    transform_vector3(game, address_of(self->f50), low, high);
    for (const u32 offset : {0u, 8u, 4u}) put_float(game, force + offset, 0.0f);
    for (const u32 offset : {0u, 8u, 4u}) put_float(game, torque + offset, 0.0f);
}

// Recomputes the bounding box at self + 0x98 / + 0xA4 from the mesh at self + 0xD8; returns the end of the block table.
GT_FUNCTION(0x08AFFCF4u, update_bounding_box, Word, (Game &game, Ptr<Object_08AFD67C> self)) {
    GT_FRAME(0xE0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[4], local_18, 0x18u);
    GT_LOCAL(u32[3], local_28, 0x28u);
    const Ptr<Object_08C45E6C> minimum = address_of(self->box_min);
    const Ptr<Object_08C45E58> maximum = address_of(self->box_max);
    const u64 pair_value = func_08C45F08(game, self, self + 0x20u);
    const Ptr<Vector4> pair_low = static_cast<u32>(pair_value);
    const Ptr<Vector3> pair_high = static_cast<u32>(pair_value >> 32);
    put(game, frame.at(0x90u), pair_low);
    put(game, frame.at(0x94u), pair_high);
    local_18[2] = pair_low;
    local_18[3] = pair_high;
    build_transform_matrix(game, frame.at(0x44u), pair_low, pair_high);
    self->box_min.x = float_of(0x7F7FFFFFu);
    minimum->z = 0x7F7FFFFFu;
    minimum->y = 0x7F7FFFFFu;
    self->box_max.f0 = float_of(0xFF7FFFFFu);
    maximum->z = 0xFF7FFFFFu;
    maximum->y = 0xFF7FFFFFu;
    const Ptr<Object_08B00484_1> pool = self->pool;
    Ptr<Object_08AFFCF4_block> block = address_of(pool->block);
    const Ptr<Object_08AFFCF4_result> end = address_of(block->results[pool->index]);
    put(game, frame.at(0xA0u), end);
    if (block == end) return end;
    for (;;) {
        const u32 last = block + bit_field(block->results[0u].f1FC, 8u, 4u) * 16u;
        put(game, frame.at(4u), block);
        if (last != block) {
            do {
                const u32 element = func_08C45D84(game, frame.at(4u));
                const u64 entry = func_08C45F1C(game, frame.at(0x44u), element);
                const u32 entry_low = static_cast<u32>(entry);
                const u32 entry_high = static_cast<u32>(entry >> 32);
                local_0 = address_of(local_18[0]);
                const Ptr<Object_08AFFCF4_source> source = local_0;
                local_18[0] = entry_low;
                local_18[1] = entry_high;
                put(game, frame.at(0x90u), entry_low);
                put(game, frame.at(0x94u), entry_high);
                transform_vector4(game, frame.at(0x34u), source->input_vector, source->output_vector);
                local_28[0] = word(game, frame.at(0x34u));
                local_28[1] = word(game, frame.at(0x38u));
                local_28[2] = word(game, frame.at(0x3Cu));
                const u64 lower = func_08C45E6C(game, minimum, address_of(local_28[0]));
                const u32 low = static_cast<u32>(lower);
                const u32 low_high = static_cast<u32>(lower >> 32);
                put(game, frame.at(0x10u), low);
                put(game, frame.at(0x14u), low_high);
                put(game, frame.at(0x90u), low);
                put(game, frame.at(0x94u), low_high);
                get_componentwise_min(game, address_of(minimum->x), word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
                const u64 upper = func_08C45E58(game, maximum, address_of(local_28[0]));
                const u32 high = static_cast<u32>(upper);
                const u32 high_extra = static_cast<u32>(upper >> 32);
                put(game, frame.at(8u), high);
                put(game, frame.at(0xCu), high_extra);
                put(game, frame.at(0x90u), high);
                put(game, frame.at(0x94u), high_extra);
                get_componentwise_max(game, address_of(maximum->f0), word(game, frame.at(8u)), word(game, frame.at(0xCu)));
                put(game, frame.at(4u), word(game, frame.at(4u)) + 0x10u);
            } while (last != word(game, frame.at(4u)));
        }
        ++block;
        if (block == word(game, frame.at(0xA0u))) break;
    }
    return end;
}

} // namespace gt::game
