// Functions from 0891C000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x0891C290: the 0x08CC5CA0 vtable at +0, 0x089263EC on the three 0x08CC6178 blocks at +0x2C, +0x58 and +0x84,
// 0x08926488(table, 1) on each, then the tail call to 0x0891AA34 with a0 = this.
GT_FUNCTION(0x0891C290u, construct_camera_then_reset, Word, (Game &game, Ptr<Object_0891A698> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08926784> first = address_of(self->angle_x);
    const Ptr<Object_08926784> second = address_of(self->f58);
    const Ptr<Object_08926784> third = address_of(self->angle_z);
    self->method_table = pointer_cast<Object_0891A2C0_vt>(methods_08CC5CA0);
    self->f4 = 0u;
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(first));
    self->angle_x.method_table = methods_08CC6178;
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(second));
    self->f58.method_table = methods_08CC6178;
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(third));
    self->angle_z.method_table = methods_08CC6178;
    set_values_and_notify(game, pointer_cast<Object_08926488>(first), &g_08CDDBB8, 1u);
    set_values_and_notify(game, pointer_cast<Object_08926488>(second), &g_08CDDBD0, 1u);
    set_values_and_notify(game, pointer_cast<Object_08926488>(third), &g_08CDDBB8, 1u);
    frame.close();
    return Class_08CC5CA0_reset_camera(game, self);
}

// func_0891C35C(object = a0): object[0] = 0x08CC5CA0 (a vtable), object[4] = 0, three embedded members at +0x2C / +0x58 / +0x84 are constructed with Class_08CC6130_construct_2(member) and get the vtable word 0x08CC6178 stored (+0x2C and +0x58 in the delay slots of the calls, +0x84 after the third), then set_values_and_notify(member, name, 1) with the names 0x08CDDBB8 / 0x08CDDBD0 / 0x08CDDBB8; finally the tail jump Class_08CC5CA0_reset_camera(object).
GT_FUNCTION(0x0891C35Cu, func_0891C35C, Word, (Game &game, Ptr<Object_0891A698> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08926784> member_a = address_of(object->angle_x);
    const Ptr<Object_08926784> member_b = address_of(object->f58);
    const Ptr<Object_08926784> member_c = address_of(object->angle_z);
    object->method_table = pointer_cast<Object_0891A2C0_vt>(methods_08CC5CA0);
    object->f4 = 0u;  // the delay slot of the first jal
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(member_a));
    member_a->method_table = methods_08CC6178;
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(member_b));
    member_b->method_table = methods_08CC6178;
    Class_08CC6130_construct_2(game, pointer_cast<Object_08926398>(member_c));
    member_c->method_table = methods_08CC6178;
    set_values_and_notify(game, pointer_cast<Object_08926488>(member_a), &g_08CDDBB8, 1u);
    set_values_and_notify(game, pointer_cast<Object_08926488>(member_b), &g_08CDDBD0, 1u);
    set_values_and_notify(game, pointer_cast<Object_08926488>(member_c), &g_08CDDBB8, 1u);
    return Class_08CC5CA0_reset_camera(game, object);
}

GT_FUNCTION(0x0891C428u, Class_08CC5C48_construct, Void, (Game &game, Ptr<Object_0891A6BC> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC60B8_construct_2(game, address_of(self->method_table));
    }
    self->method_table = methods_08CC5C48;
    u32 object;
    {
        GT_FRAME(0x10u);
        object = static_cast<u32>(operator_new(game, 240u));
        (void)func_0891C35C(game, object);
    }
    self->child = object;
    self->kind = 0u;
    func_0891A6BC(game, self);
}

// 0x0891C480 (a0 = self): 0x08926D60(self); self's vtable = 0x08CC5C48; block = 0x08B62344(0xF0); 0x0891C35C(block);
// self+0x1F8 = block, self+0x1FC = 0; tail call 0x0891A6BC(self).
GT_FUNCTION(0x0891C480u, Class_08CC5C48_construct_2, Void, (Game &game, Ptr<Object_0891A6BC> self)) {
    GT_FRAME(0x10u);
    Class_08CC60B8_construct_2(game, address_of(self->method_table));
    self->method_table = methods_08CC5C48;
    const Ptr<Object_0891A698> block = static_cast<u32>(operator_new(game, 0xF0u));
    func_0891C35C(game, block);
    self->child = block;
    self->kind = 0u;
    frame.close();
    func_0891A6BC(game, self);
}

// Class_08CC5BF0_construct / Class_08CC5C48_construct(this): Class_08CC60B8_construct_2(this), vtable 0x08CC5BF0 / 0x08CC5C48, +0x1F8 = a new 240-byte object
// (operator_new) constructed by func_0891C35C; the second also +0x1FC = 0 and func_0891A6BC(this) (tail call).
GT_FUNCTION(0x0891C4D8u, Class_08CC5BF0_construct, Void, (Game &game, Ptr<Object_0891A568> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC60B8_construct_2(game, address_of(self->method_table));
    }
    self->method_table = methods_08CC5BF0;
    GT_FRAME(0x10u);
    const Ptr<Object_0891A698> object = static_cast<u32>(operator_new(game, 240u));
    (void)func_0891C35C(game, object);
    self->child = object;
}

// Class_08CC5BF0_construct_2 (a0 = object): Class_08CC60B8_construct_2(object) touches the base vtable, 0x08CC5BF0 replaces it, operator_new(0xF0)
// allocates the member initialised by func_0891C35C and kept at +0x1F8; v0 is that call's.
GT_FUNCTION(0x0891C528u, Class_08CC5BF0_construct_2, Word, (Game &game, Ptr<Object_0891A568> self)) {
    GT_FRAME(0x10u);
    Class_08CC60B8_construct_2(game, address_of(self->method_table));
    self->method_table = methods_08CC5BF0;
    const Ptr<Object_0891A698> block = static_cast<u32>(operator_new(game, 0xF0u));
    const u32 result = func_0891C35C(game, block);
    self->child = block;
    return result;
}

GT_FUNCTION(0x0891C578u, func_0891C578, Word, (Game &game, Ptr<Object_0891C578> self)) {
    self->method_table = methods_08CC5CC0;
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0891C588u, Class_08CC5CC0_destroy, Word, (Game &game, Ptr<Object_0891C578> self)) {
    self->method_table = methods_08CC5CC0;
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0891C598u, Class_08CC5CC0_destroy_and_free, Void, (Game &game, Ptr<Object_0891C578> self)) {
    self->method_table = methods_08CC5CC0;
    {
        GT_FRAME(0x10u);
        func_08925FF8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x0891C5CCu, func_0891C5CC, Void, (Game &)) {
}

GT_FUNCTION(0x0891C5D4u, func_0891C5D4, Void, (Game &)) {
}

// Constructors with base Class_08CC60B8_construct_2: Class_08CC5D18_construct_2 (vtable 0x08CC5D18, +0x1FC = +0x1E0 = 0), Class_08CC5B98_construct_2 (vtable
// 0x08CC5B98).
GT_FUNCTION(0x0891C614u, Class_08CC5D18_construct_2, Void, (Game &game, Ptr<Object_0891C614> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC60B8_construct_2(game, address_of(self->method_table));
    }
    self->method_table = methods_08CC5D18;
    self->member_list = 0u;
    self->target_object = 0u;
}

GT_FUNCTION(0x0891C674u, func_0891C674, Word, (Game &game, Ptr<Object_0891C614> self)) {
    return func_089260D8(game, self->member_list);
}

GT_FUNCTION(0x0891C6A0u, func_0891C6A0, Word, (Game &game, Ptr<Object_0891C6A0> self)) {
    self->method_table = pointer_cast<Object_0891C6A0_0>(methods_08CC5D70);
    return func_08925FF8(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x0891C6B0u, Class_08CC5D70_destroy, Word, (Game &game, Ptr<Object_0891C6A0> self)) {
    self->method_table = pointer_cast<Object_0891C6A0_0>(methods_08CC5D70);
    return func_08925FF8(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x0891C6C0u, Class_08CC5D70_destroy_and_free, Void, (Game &game, Ptr<Object_0891C6A0> self)) {
    self->method_table = pointer_cast<Object_0891C6A0_0>(methods_08CC5D70);
    {
        GT_FRAME(0x10u);
        func_08925FF8(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

// Class_08CC5D70_get_one_or_default_word(this) -> 1 when is_neither_flag_set(the object at +0x1E0) holds, else the word at 0x08C8A87C.
GT_FUNCTION(0x0891C6F4u, Class_08CC5D70_get_one_or_default_word, Word, (Game &game, Ptr<Object_0891C6A0> self)) {
    constexpr u32 kFallbackA87C = &g_default_flags;
    u32 result;
    {
        GT_FRAME(0x10u);
        result = is_neither_flag_set(game, self->target);
    }
    return result != 0u ? 1u : word(game, kFallbackA87C);
}

GT_FUNCTION(0x0891C760u, func_0891C760, Void, (Game &)) {
}

// Class_08CC5D70_set_value_and_reset_state(this, v): the virtual +0x44(this), then +0x230 = v, +0x224 = -1, +0x218 = +0x21C = +0x228 = 0, byte
// +0x22C = 0.
GT_FUNCTION(0x0891C768u, Class_08CC5D70_set_value_and_reset_state, Void, (Game &game, Ptr<Object_0891C6A0> self, u32 v)) {
    {
        GT_FRAME(0x10u);
        call_pointer(game, self->method_table->f44, {self, v});
    }
    self->mode = v;
    self->mode_index = 0xFFFFFFFFu;
    self->elapsed_time = 0.0f;
    self->phase_index = 0u;
    self->scaled_value = 0u;
    self->f22C = 0u;
}

GT_FUNCTION(0x0891C7BCu, func_0891C7BC, Void, (Game &)) {
}

// Class_08CC5CC0_construct_2 with other constants:
GT_FUNCTION(0x0891E058u, Class_08CC5CC0_construct, Void, (Game &game, Ptr<Object_0891C578> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC60B8_construct_2(game, address_of(self->method_table));
    }
    self->method_table = methods_08CC5CC0;
    for (const u32 offset : {512u, 524u}) put(game, self + offset, 0u);
    self->row_c.z = float_of(0x3F800000u);
    for (const u32 offset : {508u, 504u, 520u, 516u, 532u, 528u, 540u, 548u, 544u, 552u, 560u, 556u}) put(game, self + offset, 0u);
    self->f234 = float_of(0x42380000u);
    self->f240 = 0u;
    self->step_accumulator = 0.0f;
    self->phase = 0u;
}

// Class_08CC5CC0_construct_2(this): Class_08CC60B8_construct_2(this), vtable 0x08CC5CC0, members cleared, +0x218 = 1.0, +0x234 = 46.0, ...
GT_FUNCTION(0x0891E0F8u, Class_08CC5CC0_construct_2, Void, (Game &game, Ptr<Object_0891C578> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC60B8_construct_2(game, address_of(self->method_table));
    }
    self->method_table = methods_08CC5CC0;
    for (const u32 offset : {512u, 524u}) put(game, self + offset, 0u);
    self->row_c.z = float_of(0x3F800000u);
    for (const u32 offset : {508u, 504u, 520u, 516u, 532u, 528u, 540u, 548u, 544u, 552u, 560u, 556u}) put(game, self + offset, 0u);
    self->f234 = float_of(0x42380000u);
    self->f240 = 0u;
    self->step_accumulator = 0.0f;
    self->phase = 0u;
}

// Class_08CC5D70_construct_2(this): Class_08CC60B8_construct_2(this), vtable 0x08CC5D70, members cleared, +0x210 = 46.0 (0x42380000), +0x224 = -1.
GT_FUNCTION(0x0891E220u, Class_08CC5D70_construct_2, Void, (Game &game, Ptr<Object_0891C6A0> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CC60B8_construct_2(game, pointer_cast<u32>(self));
    }
    self->method_table = pointer_cast<Object_0891C6A0_0>(methods_08CC5D70);
    for (const u32 offset : {504u, 512u, 508u, 516u, 524u, 520u}) put(game, self + offset, 0u);
    self->f210 = float_of(0x42380000u);
    self->mode_index = 0xFFFFFFFFu;
    for (const u32 offset : {560u, 532u, 536u, 540u, 544u, 552u}) put(game, self + offset, 0u);
    self->f22C = 0u;
    self->weight = 0.0f;
    self->phase = 0.0f;
}

GT_FUNCTION(0x0891E2A8u, interpolate_row_by_kind, Void, (Game &game, Ptr<float> dest, Ptr<Object_0891C6A0> state, Ptr<Object_0891E2A8_2> source, float t)) {
    constexpr u32 kWeight = 0x234u;
    constexpr u32 kPhase = 0x238u;
    const u32 kind = source->kind;
    Frame frame(game, 0x40u);
    for (u32 i = 0u; i < 16u; ++i) put(game, frame.at(i * 4u), source->f0[i]);
    const auto slot = [&](u32 index) { return float_at(game, frame.at(index * 4u)); };
    const Ptr<float> weight_at = address_of(state->weight);

    if (kind != 1u && kind != 2u) {
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float b = slot(3u + i);
            const float da = slot(8u + i) - a;
            const float db = slot(11u + i) - b;
            dest[i] = a + t * da;
            dest[i + 3u] = b + t * db;
        }
        const float a = slot(6u);
        const float b = slot(7u);
        const float da = slot(14u) - a;
        const float db = slot(15u) - b;
        dest[6u] = a + t * da;
        dest[7u] = b + t * db;
        return;
    }

    if (kind == 1u) {
        float phase = state->phase;
        if (1.0f - t < 0.5f) {
            phase = phase - 4.0f;
        } else {
            phase = phase + 4.0f;
        }
        state->phase = phase;
        float weight = *weight_at + phase;
        *weight_at = weight;
        if (weight < 0.0f) {
            weight = 0.0f;
            *weight_at = 0.0f;
        }
        if (1.0f < weight) {
            weight = 1.0f;
            *weight_at = 1.0f;
        }
        *weight_at = weight;
        float factor = weight;
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float b = slot(3u + i);
            const float da = slot(8u + i) - a;
            const float db = slot(11u + i) - b;
            dest[i] = a + da * factor;
            dest[i + 3u] = b + db * *weight_at;
            factor = *weight_at;
        }
    } else {
        const float scale = t * 130.0f;
        const float divisor = (t * 60.0f + 100.0f) - 30.0f;
        *weight_at = scale / divisor;
        for (u32 i = 0u; i < 3u; ++i) {
            const float a = slot(i);
            const float da = slot(8u + i) - a;
            const float factor = *weight_at;
            const float b = slot(3u + i);
            const float db = slot(11u + i) - b;
            dest[i] = a + da * factor;
            dest[i + 3u] = b + db * *weight_at;
        }
    }
    const float a = slot(6u);
    const float b = slot(7u);
    const float da = slot(14u) - a;
    const float db = slot(15u) - b;
    dest[6u] = a + da * *weight_at;
    dest[7u] = b + db * *weight_at;
}

// 0x0891E5BC (out = a0, target = a1, pose = a2, index = a3): with two objects looked up at `index` and the next
// stride in the pose's list, builds a matrix from their virtual +0x38 / +0x3C vectors, turns it with the +0x20..
// +0x28 floats, prints it with a 4x4 frame at sp + 0x80 and classifies target->+0x218 into target->+0x224 (1/0/3/2
// above 5, above 0, below -5, below 0), then passes min(target->+0x218 / 30, 1) in f12 and the state's 0x48-byte
// table row (0x08CF213C + state * 72) to interpolate_row_by_kind(out, target, row). Returns out; a missing object stores 0
// first and still reaches the table.
GT_FUNCTION(0x0891E5BCu, update_pose_between_two_vehicles, Void, (Game &game, Ptr<float> out, Ptr<Object_0891C6A0> target, Ptr<Object_08865F04_2> pose, u32 index)) {
    // The original spills only f20 (the `swc1 f20` of the first jal's delay slot, `lwc1 f20` before `jr`).
    Frame frame(game, 0x140u);

    // a0 = pose, a1 = index, and a2 / a3 still hold the pose and the index the prologue never overwrites: the callee
    // reads a3 (its starting index) before writing it.
    const u32 count = find_position_of_id(game, pose, index);
    const u32 stride = get_id_at_position(game, pose, count + 1u);
    const u32 first = get_entry_vehicle_2(game, pose, index);
    const u32 second = get_entry_vehicle_2(game, pose, stride);
    // The `sw zero, 0x224(target)` sits in the delay slot of the first `beqz`, so both paths reset the state; only the
    // object block overwrites it again, and only when its score leaves 5 < value, 0 < value, value < -5, value < 0.
    target->mode_index = 0u;
    if (first != 0u && second != 0u) {
        // first's +0x38 vector (with its w) at sp + 0x10, its +0x3C vector at sp + 0x20, second's +0x38 at sp + 0x30,
        // then the first one again (w = 1) at sp + 0. The original sets f20 = 1.0 before the first virtual call and
        // writes it out as the 1.0 of every w below.
        const Ptr<Vector4> first_a = call_virtual(game, first, 0x38u, {first}).v0;
        put_float(game, frame.at(0x10u), first_a->x);
        put_float(game, frame.at(0x14u), first_a->y);
        put_float(game, frame.at(0x18u), first_a->z);
        put_float(game, frame.at(0x1Cu), first_a->w);
        const Ptr<Vector4> first_b = call_virtual(game, first, 0x3Cu, {first}).v0;
        put_float(game, frame.at(0x20u), first_b->x);
        put_float(game, frame.at(0x24u), first_b->y);
        put_float(game, frame.at(0x28u), first_b->z);
        put_float(game, frame.at(0x2Cu), first_b->w);

        // second's xyz: the original loads all three before the 1.0 stores below, so a second object whose +0x38
        // points into this frame is read as it stands.
        const Ptr<Vector3> second_a = call_virtual(game, second, 0x38u, {second}).v0;
        put_float(game, frame.at(0x30u), second_a->x);
        put_float(game, frame.at(0x34u), second_a->y);
        const float second_z = second_a->z;
        put_float(game, frame.at(0x1Cu), 1.0f);
        put_float(game, frame.at(0x00u), float_at(game, frame.at(0x10u)));
        put_float(game, frame.at(0x38u), second_z);
        put_float(game, frame.at(0x3Cu), 1.0f);
        put_float(game, frame.at(0x04u), float_at(game, frame.at(0x14u)));
        put_float(game, frame.at(0x08u), float_at(game, frame.at(0x18u)));
        put_float(game, frame.at(0x0Cu), 1.0f);

        subtract_vector4(game, frame.at(0x00u), frame.at(0x00u), frame.at(0x30u));
        func_08B4E648(game, frame.at(0x40u));

        // The 4x4 at sp + 0x80: identity with the first object's +0x3C xyz (+0x10 .. +0x18) as its translation.
        put_float(game, frame.at(0xB0u), float_at(game, frame.at(0x10u)));
        put_float(game, frame.at(0xB4u), float_at(game, frame.at(0x14u)));
        put_float(game, frame.at(0xB8u), float_at(game, frame.at(0x18u)));
        put_float(game, frame.at(0x80u), 1.0f);
        put(game, frame.at(0x90u), 0u);
        put(game, frame.at(0xA0u), 0u);
        put(game, frame.at(0x84u), 0u);
        put_float(game, frame.at(0x94u), 1.0f);
        put(game, frame.at(0xA4u), 0u);
        put(game, frame.at(0x88u), 0u);
        put(game, frame.at(0x98u), 0u);
        put_float(game, frame.at(0xA8u), 1.0f);
        put(game, frame.at(0x8Cu), 0u);
        put(game, frame.at(0x9Cu), 0u);
        put(game, frame.at(0xACu), 0u);
        put_float(game, frame.at(0xBCu), 1.0f);
        func_08B4E9D4(game, frame.at(0x40u), frame.at(0x80u));

        // The three turns read their angle at the call (one call between each, as in the original), the last one
        // negated by the `neg.s f12` of its delay slot.
        rotate_about_y(game, frame.at(0x40u), float_at(game, frame.at(0x24u)));
        rotate_about_x(game, frame.at(0x40u), float_at(game, frame.at(0x20u)));
        rotate_about_z(game, frame.at(0x40u), -float_at(game, frame.at(0x28u)));
        // func_08B507B8 only forwards: `j func_08B50D70`, which precedes its own shared tail with `j set_inverse_4x4`
        // and `a1 = a0` (a2 / a3 are its a0 + 8 / a0 + 0xC, written before any read), so only a0 is passed.
        func_08B507B8(game, frame.at(0x40u));
        put_float(game, frame.at(0x3Cu), 1.0f);
        transform_vector4_by_matrix(game, frame.at(0x30u), frame.at(0x40u), frame.at(0x30u));

        const float value = float_at(game, frame.at(0x30u));
        if (5.0f < value) target->mode_index = 1u;
        else if (0.0f < value) target->mode_index = 0u;
        else if (value < -5.0f) target->mode_index = 3u;
        else if (value < 0.0f) target->mode_index = 2u;
    }

    // scale = min(target->+0x218 / 30, 1) goes to the callee in f12: the `bc1tl` skips its `mov.s f12, f2` (f2 = 1.0)
    // when 1.0 < scale is false, so f12 keeps the quotient.
    const float fraction = target->elapsed_time / 30.0f;
    const float scale = (1.0f < fraction) ? 1.0f : fraction;

    // The state's 0x48-byte row (0x08CF213C + state * 72) is copied to sp + 0xC0 with the row's first 17 words loaded
    // before any store and its +0x44 word only after them, so a row that aliases this frame is copied as the original
    // copies it. The loads of +0x38 / +0x14 / +0x34 also leave f13 / f14 / f15 for the callee: they hold the row's
    // values from before the stores too.
    const Ptr<Object_0891E5BC_row> row = &g_vehicle_pose_table + target->mode_index * 72u;
    const u32 source[17] = {row->f0, row->f4, row->f8,
                            row->fC, row->f10, row->f14,
                            row->f18, row->f1C, row->f20,
                            row->f24, row->f28, row->f2C,
                            row->f30, row->f34, row->f38,
                            row->f3C, row->f40};
    put(game, frame.at(0xC0u), source[0]);
    put(game, frame.at(0xC4u), source[1]);
    put(game, frame.at(0xC8u), source[2]);
    put(game, frame.at(0xCCu), source[3]);
    put(game, frame.at(0xD0u), source[4]);
    put(game, frame.at(0xD4u), source[5]);
    put(game, frame.at(0xD8u), source[6]);
    put(game, frame.at(0xDCu), source[7]);
    put(game, frame.at(0xE0u), source[8]);
    put(game, frame.at(0xE4u), source[9]);
    put(game, frame.at(0xE8u), source[10]);
    put(game, frame.at(0xECu), source[11]);
    put(game, frame.at(0xF0u), source[12]);
    put(game, frame.at(0xF4u), source[13]);
    put(game, frame.at(0xF8u), source[14]);
    put(game, frame.at(0xFCu), source[15]);
    // The 18th word is a float in the original (`lwc1 f0, 0x44(v1)` between the two stores below), the same bits.
    const u32 last = row->f44;
    put(game, frame.at(0x100u), source[16]);
    put(game, frame.at(0x104u), last);
    interpolate_row_by_kind(game, out, target, frame.at(0xC0u), scale);
}

// 0x0891EB20(self = a0, ramp = a1, flag = listed): advances the four-phase ramp held on `ramp` (float value at +0x218,
// phase at +0x21C, "started" flag at +0x220, row at +0x224, table selector at +0x228), clamps the progress to 1.0 and
// calls 0x0891E2A8(self, ramp, &copy, progress) with one 0x48-byte row of the table the selector picks
// (1: 0x08CF2604, 2: 0x08CF252C, 3: 0x08CF2454, else 0x08CF26DC), row `ramp->+0x224`, copied onto the frame. Phase 0
// with a negative row first draws a seed (0x08B1ED60(0x08CF28A8) -> 0x08B1EFF8 -> x4, trunc.w.s) into +0x228, or 3 when
// the flag byte is set; phase 3 clears the ramp's +0x1E0 side (0x089281E4) and moves to phase 4. v0 = self.
// The compared cases need a1 = a ramp object whose +0x218..+0x228 and +0x1E0 live in guest memory (shapes: a1 struct 576).
GT_FUNCTION(0x0891EB20u, advance_four_phase_ramp, Void, (Game &game, Ptr<float> self, Ptr<Object_0891C6A0> ramp, u32 listed)) {
    const u32 flag = listed & 0xFFu;
    Frame frame(game, 0x70u);
    const u32 state = ramp->phase_index;
    float progress = 0.0f;
    if (state == 0u) {
        const float value = ramp->elapsed_time;
        progress = value / 180.0f;
        if (static_cast<s32>(ramp->mode_index) < 0) {
            ramp->mode_index = 0u;
            const u32 seed = step_random_state(game, &g_08CF28A8);
            const float scaled = convert_bits_to_unit_float(game, seed) * 4.0f;
            ramp->scaled_value = truncated_word(scaled);
            if (flag != 0u) ramp->scaled_value = 3u;
        }
        if (180.0f <= value) {
            ramp->f220 = 0u;
            ramp->phase_index = state + 1u;
        }
    } else if (state == 1u) {
        if (ramp->f220 == 0u) {
            ramp->f220 = 1u;
            ramp->fC0 = 1u;
        }
        const float value = ramp->elapsed_time;
        ramp->mode_index = 1u;
        if (240.0f <= value) {
            ramp->phase_index = 2u;
            ramp->f220 = 0u;
        }
        progress = (value - 180.0f) / 60.0f;
    } else if (state == 2u) {
        if (ramp->f220 == 0u) {
            ramp->f220 = 1u;
            ramp->fC0 = 1u;
        }
        const float value = ramp->elapsed_time;
        ramp->mode_index = 2u;
        if (300.0f <= value) {
            ramp->phase_index = 3u;
            ramp->f220 = 0u;
        }
        progress = (value - 240.0f) / 60.0f;
    } else if (state == 3u) {
        if (ramp->f220 == 0u) {
            ramp->f220 = 1u;
            ramp->fC0 = 1u;
        }
        set_mode_and_apply(game, ramp->target, 0u);
        ramp->f220 = 0u;
        ramp->phase_index += 1u;
    }
    if (1.0f < progress) progress = 1.0f;
    const u32 selector = ramp->scaled_value;
    u32 base = &g_four_phase_table_default;
    if (selector == 1u) base = &g_four_phase_table_one;
    else if (selector == 2u) base = &g_four_phase_table_two;
    else if (selector == 3u) base = &g_four_phase_table_three;
    const u32 entry = base + ramp->mode_index * 72u;
    for (u32 offset = 0u; offset <= 0x44u; offset += 4u) put(game, frame.at(offset), word(game, entry + offset));
    interpolate_row_by_kind(game, self, ramp, frame.at(0u), progress);
}

// One camera update for `self` from `car`, `info` and `index`: adds info+0xC to the float self+0x218, picks a pose from the
// camera mode self+0x230 (checking the car name against five strings), builds the object/look matrices and view self+0x10,
// clamps the field of view self+0x80 and fills self+0x1E4 / +0x50 / +0x60. Returns self+0x1E4.
GT_FUNCTION(0x0891F6CCu, Class_08CC5D70_update_camera, Word, (Game &game, Ptr<Object_0891C6A0> self, Ptr<Object_08865F04_2> car, Ptr<Object_0891F6CC_2> info, u32 index)) {
    GT_FRAME(0x1C0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const float pi = std::bit_cast<float>(0x40490FDBu);
    const float two_pi = std::bit_cast<float>(0x40C90FDBu);
    self->elapsed_time += static_cast<float>(signed_of(info->time_delta));
    for (u32 i = 0u; i < 5u; ++i) put(game, at(0x2Cu + i * 4u), table_camera_parameters[i]);
    u32 listed = 0u;
    for (u32 i = 0u; i < 5u; ++i) {
        const Ptr<u8> name = func_088DA458(game, car);
        if (static_cast<u32>(gt_libc_strcmp(game, name, word(game, at(0x2Cu + i * 4u)))) == 0u) listed = 1u;
    }
    u32 pose;
    const u32 mode = self->mode;
    if (mode == 1u) {
        pose = at(0x60u);
        advance_timed_row_pose(game, pointer_cast<float>(Ptr<Object_0891F6CC_pose>(pose)), self, car);
    } else if (mode == 2u) {
        pose = at(0x40u);
        update_pose_between_two_vehicles(game, pointer_cast<float>(Ptr<Object_0891F6CC_pose>(pose)), self, car, index);
    } else if (is_neither_flag_set(game, self->target) != 0u) {
        pose = at(0xA0u);
        advance_four_phase_ramp(game, pointer_cast<float>(Ptr<Object_0891F6CC_pose>(pose)), self, listed);
    } else {
        pose = at(0x80u);
        advance_three_phase_ramp(game, pointer_cast<float>(Ptr<Object_0891F6CC_pose>(pose)), self, listed);
    }
    const Ptr<Object_0891F6CC_eye> eye = address_of(self->eye);
    for (u32 i = 0u; i < 6u; ++i) eye->f0[i] = Ptr<Object_0891F6CC_pose>(pose)->f0[i];
    bits(self->f210) = Ptr<Object_0891F6CC_pose>(pose)->f1C;
    bits(self->f214) = Ptr<Object_0891F6CC_pose>(pose)->f18;
    const Ptr<Object_0891F6CC_view> view = address_of(self->view);
    const u32 object_matrix = at(0xC0u);
    const u32 look_matrix = at(0x100u);
    func_08B4E648(game, view);
    func_08B4E648(game, object_matrix);
    func_08B4E648(game, look_matrix);
    const Ptr<u32> out = address_of(self->f1E4);
    const auto clear = [&] {
        *out = 0u;
        out[3u] = 0u;
        out[1u] = 0u;
        out[2u] = 0u;
    };
    if (signed_of(index) < 0 || get_entry_type(game, car, index) != 1u) {
        clear();
        return out;
    }
    const u32 point = get_entry_vehicle_2(game, car, index);
    if (point == 0u) {
        clear();
        return out;
    }
    const Ptr<u32> position = call_virtual(game, point, 0x38u, {point}).v0;
    for (u32 i = 0u; i < 4u; ++i) put(game, at(0xCu + i * 4u), position[i]);
    const Ptr<u32> direction = call_virtual(game, point, 0x3Cu, {point}).v0;
    for (u32 i = 0u; i < 4u; ++i) put(game, at(0x1Cu + i * 4u), direction[i]);
    const u32 translate = at(0x140u);
    const auto translation = [&](u32 x, u32 y, u32 z) {
        put(game, at(0x170u), x);
        put(game, at(0x174u), y);
        put(game, at(0x178u), z);
        for (const u32 one : {0x140u, 0x154u, 0x168u, 0x17Cu}) put_float(game, at(one), 1.0f);
        for (const u32 zero : {0x150u, 0x160u, 0x144u, 0x164u, 0x148u, 0x158u, 0x14Cu, 0x15Cu, 0x16Cu})
            put(game, at(zero), 0u);
    };
    translation(word(game, at(0xCu)), word(game, at(0x10u)), word(game, at(0x14u)));
    func_08B4E9D4(game, object_matrix, translate);
    rotate_about_y(game, object_matrix, float_at(game, at(0x20u)));
    rotate_about_x(game, object_matrix, float_at(game, at(0x1Cu)));
    rotate_about_z(game, object_matrix, -float_at(game, at(0x24u)));
    const Ptr<Object_0891F6CC_delta> delta = at(0u);
    bits(delta->f0.y) = self->eye.f0[4u];
    bits(delta->f0.z) = self->eye.f0[5u];
    bits(delta->f0.x) = self->eye.f0[3u];
    subtract_vector3(game, address_of(delta->f0.x), address_of(delta->f0.x), pointer_cast<float>(eye));
    const float length = get_squared_length_vector3(game, address_of(delta->f0));
    scale_vector3(game, address_of(delta->f0.x), 1.0f / std::sqrt(length));
    put_float(game, at(0x1Cu), compute_arcsine_checked(game, delta->f0.y));
    const float heading = compute_arctangent2_checked(game, delta->f0.x, delta->f0.z) - pi;
    put_float(game, at(0x20u), heading);
    put_float(game, at(0x24u), psp_mul(self->f214, std::bit_cast<float>(0x3C8EFA35u)));
    if (pi < heading) put_float(game, at(0x20u), heading - two_pi);
    else if (heading < -pi) put_float(game, at(0x20u), heading + two_pi);
    const float roll = self->f210;
    self->roll = roll;
    if (roll < std::bit_cast<float>(0x3DCCCCCDu)) self->roll = float_of(0x3DCCCCCDu);
    if (80.0f < self->roll) self->roll = 80.0f;
    translation(eye->f0[0u], eye->f0[1u], eye->f0[2u]);
    func_08B4E9D4(game, look_matrix, translate);
    rotate_about_y(game, look_matrix, float_at(game, at(0x20u)));
    rotate_about_x(game, look_matrix, float_at(game, at(0x1Cu)));
    rotate_about_z(game, look_matrix, float_at(game, at(0x24u)));
    func_08B4E9D4(game, view, object_matrix);
    func_08B4E9D4(game, view, look_matrix);
    for (u32 i = 0u; i < 4u; ++i) out[i] = view->f30[i];
    for (u32 i = 0u; i < 4u; ++i) self->f50[i] = out[i];
    self->f60 = word(game, at(0x1Cu));
    self->f64 = word(game, at(0x20u));
    self->f68 = word(game, at(0x24u));
    self->f6C = 0u;
    return out;
}

// Class_08CC5F00_construct(this, a, b): constructor — base func_08925FE4(this, a, b), vtable 0x08CC5F00, +0x8 = b,
// +0xC cleared.
GT_FUNCTION(0x0891FC94u, Class_08CC5F00_construct, Void, (Game &game, Ptr<Object_0891FC94> self, u32 value, Ptr<Object_0891FC34_3> b)) {
    {
        GT_FRAME(0x10u);
        (void)func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    }
    self->f8 = b;
    self->method_table = methods_08CC5F00;
    self->fC = 0u;
}

// Class_08CC5FE0_construct(this, a, b, c): func_08925FE4(this, a), +0x8 = c, vtable 0x08CC5FE0, +0xC = b.
GT_FUNCTION(0x0891FCD8u, Class_08CC5FE0_construct, Void, (Game &game, Ptr<Object_0891FCD8> self, Ptr<Object_0891FC34> value, Ptr<Object_0891FC34_2> b, Ptr<Object_0891FC34_3> c)) {
    {
        GT_FRAME(0x10u);
        (void)func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    }
    self->f8 = c;
    self->method_table = methods_08CC5FE0;
    self->fC = b;
}

// Class_08CC5FA0_construct(this, a, b): func_08925FE4(this, a), +0x8 = b, vtable 0x08CC5FA0.
GT_FUNCTION(0x0891FD28u, Class_08CC5FA0_construct, Void, (Game &game, Ptr<Object_0891FD28> self, u32 value, Ptr<Object_0891FC34_3> b)) {
    {
        GT_FRAME(0x10u);
        (void)func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    }
    self->f8 = b;
    self->method_table = methods_08CC5FA0;
}

// 0x0891FEF0: a call on this, then -1 at +0x248.
GT_FUNCTION(0x0891FEF0u, Class_08CC5DC8_reset_rig_and_clear_index, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x10u);
    reset_camera_rig(game, pointer_cast<Object_08926C2C>(self));
    self->index = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x0891FF1Cu, func_0891FF1C, Void, (Game &)) {
}

// Class_08CC5DC8_initialize_and_set_state(this, v): func_089260D8(this), then +0x1FC = v.
GT_FUNCTION(0x0891FF24u, Class_08CC5DC8_initialize_and_set_state, Void, (Game &game, Ptr<Object_0891FC34_3> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        (void)func_089260D8(game, self);
    }
    self->state = value;
}

// Classifies the state at +0x1FC through the original's jump table.
GT_FUNCTION(0x0891FFCCu, Class_08CC5DC8_classify_state, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    const u32 state = self->state;
    u32 result = 2u;
    if (state < 0x22u) {
        const u32 target = methods_08C8A648[state];
        if (target == 0x0891FFF8u) result = 1u;
        else if (target == 0x08920008u) result = 0u;
        else if (target == 0x08920010u) result = 3u;
    }
    return result;
}

} // namespace gt::game
