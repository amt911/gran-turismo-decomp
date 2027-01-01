// Structured rewrites of functions from 08AF4294 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Applies the holder's object (word at +4, else the word at +8) to self: runs the object's virtual at vtable + 8 with
// (self, object), or builds a record on the stack (0x08B4E648) and applies it (0x08B4E734). Returns self in v0.
GT_FUNCTION(0x08AF4294u, Class_08CD7240_get_source_projection_matrix, Word, (Game &game, u32 self, Ptr<Object_08AF3084_1> holder)) {
    GT_FRAME(0x50u);
    Ptr<Object_08AF3084_object> object = holder->primary_object;
    if (object == 0u) object = holder->fallback_object;
    if (object != 0u) {
        call_virtual(game, object, 8u, {self, object});
    } else {
        func_08B4E648(game, frame.at(0u));
        copy_matrix4_vfpu(game, self, frame.at(0u));
    }
    return self;
}

// Fills the result record (a0) from the source (a1): +4 = 0x08B65F0C(1 / source[+0x14]) * 0x42E52EE0, +0x10 =
// source[+0x14] / source[0], +8 = 0x08AF49B4(source), +0xC = 0x08AF49D0(source).
GT_FUNCTION(0x08AF4504u, get_perspective_parameters, Void, (Game &game, Ptr<Object_08872834_1> result, Ptr<Object_08AF4504_1> source)) {
    GT_FRAME(0x10u);
    const float inverse = compute_arctangent_2(game, 1.0f / source->vertical_divisor);
    result->angle = inverse * float_of(0x42E52EE0u);
    result->aspect_ratio = source->vertical_divisor / source->horizontal_divisor;
    const float value_b = divide_by_value_minus_one(game, source);
    result->f8 = value_b;
    const float value_c = divide_by_value_plus_one(game, source);
    result->fC = value_c;
}

// Builds a record (self = a0) from the source (a1) and amount (f12): asks the source's virtual +0xC for a vector in
// the stack slot, 0x08AF4478(self, vector, amount), the source's virtual +8 into the frame, then 0x08AF4504.
GT_FUNCTION(0x08AF4580u, build_camera_from_source, Void, (Game &game, Ptr<Object_08872548_1> self, u32 source, float amount)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(Object_08AF4504_1, local_0, 0u);
    const u32 vector = frame.at(0x40u);
    call_virtual(game, source, 0xCu, {vector, source}, {amount});
    set_look_at_pulled_back(game, self, vector, amount);
    call_virtual(game, source, 8u, {address_of(local_0), source});
    get_perspective_parameters(game, pointer_cast<Object_08872834_1>(self), &local_0);
}

// index = 0x08AF5668(self); returns 0 when index is negative, else self[+0x9C] + index * 128.
GT_FUNCTION(0x08AF569Cu, find_128_byte_element_by_key, Word, (Game &game, Ptr<Object_088A7C20> self, u32 key, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    const u32 index = find_keyed_entry_value(game, self, key, second, third);
    if (signed_of(index) < 0) {
        return 0u;
    }
    return self->entries_base + index * 128u;
}

// Builds the out matrix (a0): translation from the position a1 (0x08B4E9D4) and the matrix of the vector a2
// (0x08B4B114) sent to out. With axis a3 non-zero and order t0 under 6, runs the three axis setters
// 0x08B4F2E4/0x08B4F3B0/0x08B4F47C in the order's permutation. v0 = last call, or order < 6 when axis is 0.
GT_FUNCTION(0x08AF5830u, build_transform_matrix_3, Void, (Game &game, u32 out, Ptr<Object_08AF5830_1> position, Ptr<Object_08AF5830_2> vector, u32 axis, u32 order)) {
    GT_FRAME(0xB0u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x80u, position->f0);
    put(game, sp + 0x84u, position->f4);
    put(game, sp + 0x88u, position->position_z);
    put_float(game, sp + 0x8Cu, 1.0f);
    put_float(game, sp + 0x50u, 1.0f);
    put_float(game, sp + 0x64u, 1.0f);
    put_float(game, sp + 0x78u, 1.0f);
    for (const u32 offset : {0x60u, 0x70u, 0x54u, 0x74u, 0x58u, 0x68u, 0x5Cu, 0x6Cu, 0x7Cu}) put(game, sp + offset, 0u);
    func_08B4E9D4(game, out, sp + 0x50u);
    put(game, sp, vector->vector_x);
    put(game, sp + 4u, vector->vector_y);
    put(game, sp + 8u, vector->vector_z);
    put(game, sp + 0xCu, vector->vector_w);
    build_matrix4_from_quaternion_translation(game, sp, sp + 0x10u, 0.0f, 0.0f, 0.0f);
    func_08B4E9D4(game, out, sp + 0x10u);
    if (axis == 0u) {
        return;
    }
    if (order >= 6u) {
        return;
    }
    static constexpr u32 kSetters[3] = {0x08B4F2E4u, 0x08B4F3B0u, 0x08B4F47Cu};
    static constexpr u32 kOffsets[3] = {0u, 4u, 8u};
    static constexpr unsigned kOrders[6][3] = {{2u, 1u, 0u}, {0u, 2u, 1u}, {1u, 0u, 2u},
                                              {1u, 2u, 0u}, {2u, 0u, 1u}, {0u, 1u, 2u}};
    for (unsigned step = 0; step < 3u; ++step) {
        const unsigned slot = kOrders[order][step];
        call_address(game, kSetters[slot], {out}, {float_at(game, axis + kOffsets[slot])});
    }
}

// When object[+0x9C] is set: builds the optional whole vector (a3, default 0/0/0/1) at sp + 0xC and the optional part
// vector (t0, default 0/0/0) at sp, then calls 0x08AF5D60(object, u16[+0x8C], whole, part, a1, a2). v0 = flag if clear.
GT_FUNCTION(0x08AF61A4u, compose_tree_from_optional_vectors, Void,
            (Game &game, Ptr<Object_08AF5D60> object, Ptr<Object_08AF5D60_4> forwarded_1, Ptr<Object_08AF5D60_4> forwarded_2, Ptr<Vector4> whole_source, Ptr<Vector3> part_source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float[3], local_0, 0u);
    GT_LOCAL(Vector4, local_C, 0xCu);
    const Ptr<Object_08AF5D60_node> flag = object->f9C;
    if (flag == 0u) {
        return;
    }
    float whole_x = 0.0f, whole_y = 0.0f, whole_z = 0.0f, whole_w = 1.0f;
    if (whole_source != 0u) {
        whole_x = whole_source->x;
        whole_y = whole_source->y;
        whole_z = whole_source->z;
        whole_w = whole_source->w;
    }
    float part_x = 0.0f, part_y = 0.0f, part_z = 0.0f;
    if (part_source != 0u) {
        part_x = part_source->x;
        part_y = part_source->y;
        part_z = part_source->z;
    }
    local_C.x = whole_x;
    local_C.y = whole_y;
    local_C.z = whole_z;
    local_C.w = whole_w;
    local_0[0] = part_x;
    local_0[1] = part_y;
    local_0[2] = part_z;
    compose_node_tree_transforms(game, object, object->f8C, &local_C, &local_0[0], forwarded_1, forwarded_2);
}

// Copies the 3-float vector at a2 to the stack, 0x08AF56D8(answer, a3, t0, t1), then 0x08B4BAA8(self, sp),
// 0x08B4AA34(a1, a1, sp) and 0x08B4B858(self, answer).
GT_FUNCTION(0x08AF639Cu, rotate_vector_and_add_offset, Void, (Game &game, Ptr<Vector4> self, Ptr<float> other, Ptr<Object_08AF639C_2> vector, Ptr<Vector4> source, Ptr<Vector3> offsets, u32 mode)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B4BA68_1, sp, 0u);
    GT_LOCAL(Vector4, answer, 0xCu);
    rotate_vector_by_order(game, &answer, source, offsets, mode);
    bits(sp.vector.x) = vector->vector_x;
    bits(sp.vector.y) = vector->vector_y;
    bits(sp.vector.z) = vector->vector_z;
    func_08B4BAA8(game, self, &sp);
    add_vector3(game, other, other, &sp.vector.x);
    func_08B4B858(game, self, &answer);
}

} // namespace gt::game
