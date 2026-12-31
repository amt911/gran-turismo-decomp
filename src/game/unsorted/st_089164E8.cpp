// Structured rewrites of functions from 089164E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds four quad output records (out, out+0x10, out+0x20, out+0x30) from a holder's vector (+4) and a parameter angle:
// two 0x088D32E0 samples are combined, cross products and unit vectors are computed, and the matrix 0x08B4A774 transforms each quad.
GT_FUNCTION(0x089164E8u, build_oriented_quads, Void, (Game &game, Ptr<Object_089164E8> holder, Ptr<Object_089164E8_1> out, float parameter)) {
    const u32 one = 0x3F800000u;
    const u32 half = 0x3F000000u;
    const u32 minus_half = 0xBF000000u;
    const u32 fifth = 0x3E4CCCCDu;
    const u32 six_fifths = 0x3F99999Au;
    GT_FRAME(0x100u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_089164E8_1> first_quad = out;
    const Ptr<Object_089164E8_second_quad> second_quad = address_of(out->second_quad);
    const Ptr<Object_089164E8_third_quad> third_quad = address_of(out->third_quad);
    const Ptr<Object_089164E8_fourth_quad> fourth_quad = address_of(out->fourth_quad);
    get_node_floor_position(game, sp + 0xCu, holder->floor_node, 6u, parameter);
    put(game, sp + 0x28u, word(game, sp + 0xCu));
    put(game, sp + 0x2Cu, word(game, sp + 0x10u));
    put(game, sp + 0x30u, word(game, sp + 0x14u));
    put(game, sp + 0x34u, one);
    get_node_floor_position(game, sp, holder->floor_node, 6u, parameter + 1.0f);
    const u32 first_x = word(game, sp + 0x28u);
    const u32 first_y = word(game, sp + 0x2Cu);
    const u32 first_z = word(game, sp + 0x30u);
    const u32 sample_x = word(game, sp + 0u);
    const u32 sample_y = word(game, sp + 4u);
    const u32 sample_z = word(game, sp + 8u);
    put(game, sp + 0x18u, first_x);
    put(game, sp + 0x1Cu, first_y);
    put(game, sp + 0x20u, first_z);
    put(game, sp + 0x38u, sample_x);
    put(game, sp + 0x3Cu, sample_y);
    put(game, sp + 0x40u, sample_z);
    put(game, sp + 0xCu, sample_x);
    put(game, sp + 0x10u, sample_y);
    put(game, sp + 0x14u, sample_z);
    put(game, sp + 0x5Cu, one);
    put(game, sp + 0x34u, one);
    put(game, sp + 0x44u, one);
    put(game, sp + 0x24u, one);
    put(game, sp + 0x58u, 0u);
    put(game, sp + 0x60u, 0u);
    put(game, sp + 0x64u, 0u);
    subtract_vector4(game, sp + 0x18u, sp + 0x18u, sp + 0x38u);
    put(game, sp + 0x34u, one);
    put(game, sp + 0x48u, word(game, sp + 0x18u));
    put(game, sp + 0x4Cu, word(game, sp + 0x1Cu));
    put(game, sp + 0x50u, word(game, sp + 0x20u));
    put(game, sp + 0x54u, 0u);
    const float first_length = std::sqrt(get_squared_length_vector4(game, sp + 0x48u));
    scale_vector4(game, sp + 0x48u, 1.0f / first_length);
    put(game, sp + 0x64u, 0u);
    const float second_length = std::sqrt(get_squared_length_vector4(game, sp + 0x58u));
    scale_vector4(game, sp + 0x58u, 1.0f / second_length);
    cross_vector3(game, sp + 0x78u, sp + 0x58u, sp + 0x48u);
    const u32 cross_x = word(game, sp + 0x78u);
    const u32 cross_y = word(game, sp + 0x7Cu);
    const u32 cross_z = word(game, sp + 0x80u);
    put(game, sp + 0xA0u, word(game, sp + 0x58u));
    put(game, sp + 0xA4u, word(game, sp + 0x5Cu));
    put(game, sp + 0xA8u, word(game, sp + 0x60u));
    put(game, sp + 0xACu, word(game, sp + 0x64u));
    put(game, sp + 0xB0u, word(game, sp + 0x48u));
    put(game, sp + 0xB4u, word(game, sp + 0x4Cu));
    put(game, sp + 0xB8u, word(game, sp + 0x50u));
    put(game, sp + 0xBCu, word(game, sp + 0x54u));
    put(game, sp + 0xC0u, word(game, sp + 0x28u));
    put(game, sp + 0xC4u, word(game, sp + 0x2Cu));
    put(game, sp + 0xC8u, word(game, sp + 0x30u));
    put(game, sp + 0xCCu, word(game, sp + 0x34u));
    put(game, sp + 0x90u, cross_x);
    put(game, sp + 0x94u, cross_y);
    put(game, sp + 0x98u, cross_z);
    put(game, sp + 0x9Cu, 0u);
    put(game, sp + 0x68u, cross_x);
    put(game, sp + 0x6Cu, cross_y);
    put(game, sp + 0x70u, cross_z);
    put(game, sp + 0x74u, 0u);
    first_quad->f0 = half;
    first_quad->f4 = fifth;
    first_quad->z = 0u;
    first_quad->fC = one;
    second_quad->x = minus_half;
    second_quad->y = fifth;
    second_quad->z = 0u;
    second_quad->w = one;
    third_quad->x = minus_half;
    third_quad->y = six_fifths;
    third_quad->f8 = 0u;
    third_quad->w = one;
    fourth_quad->x = half;
    fourth_quad->y = six_fifths;
    fourth_quad->f8 = 0u;
    fourth_quad->w = one;
    const u32 matrix = sp + 0x90u;
    transform_vector4_by_matrix(game, first_quad, matrix, first_quad);
    transform_vector4_by_matrix(game, second_quad, matrix, second_quad);
    transform_vector4_by_matrix(game, third_quad, matrix, third_quad);
    transform_vector4_by_matrix(game, fourth_quad, matrix, fourth_quad);
}

// Projects the position through camera (self + 8 + index*4) and the clip/view/projection matrices and writes the screen point to out:
// returns 1 and the half-space coordinates when depth >= 0, else 0 and (0, 0).
GT_FUNCTION(0x08918498u, project_point_to_screen_3, Word, (Game &game, Ptr<Object_08918498> self, u32 index, Ptr<Vector3> position, Ptr<Object_08918498_3> out)) {
    GT_FRAME(0xD0u);
    const u32 clip = frame.at(0u);
    const u32 view = frame.at(0x10u);
    const u32 projection = frame.at(0x20u);
    const u32 matrix = frame.at(0x60u);
    const Ptr<Object_0891FC34_3> camera = self->cameras[index];
    const float x = position->x;
    const float y = position->y;
    const float z = position->z;
    get_inverse_current_matrix(game, matrix, camera);
    put_float(game, clip, x);
    put_float(game, clip + 4u, y);
    put_float(game, clip + 8u, z);
    put_float(game, clip + 0xCu, 1.0f);
    transform_vector4_by_matrix(game, view, matrix, clip);
    const float view_x = float_at(game, view);
    const float view_y = float_at(game, view + 4u);
    const float view_z = float_at(game, view + 8u);
    const float view_w = float_at(game, view + 0xCu);
    build_projection_matrix(game, projection, camera);
    put_float(game, view, view_x);
    put_float(game, view + 4u, view_y);
    put_float(game, view + 8u, view_z);
    put_float(game, view + 0xCu, view_w);
    transform_vector4_by_matrix(game, clip, projection, view);
    const float depth = float_at(game, clip + 8u);
    const float w = float_at(game, clip + 0xCu);
    const float clip_x = float_at(game, clip);
    const float clip_y = float_at(game, clip + 4u);
    if (depth < 0.0f) {
        out->f0 = 0.0f;
        out->f4 = 0.0f;
        return 0u;
    }
    out->f0 = psp_mul(clip_x / w, 0.5f) + 0.5f;
    out->f4 = 0.5f - psp_mul(clip_y / w, 0.5f);
    return 1u;
}

// Zeroes the four output words (a0), then for each of the a3 list entries (a2) that is not null calls 0x08907A44(entry, byte 0x08CF212C)
// with f12 = the fill value and stores f0 into the entry's slot; returns the output.
GT_FUNCTION(0x08918CDCu, interpolate_values_by_key, Void, (Game &game, Ptr<float> out, Ptr<Object_08918B40>, Ptr<u32> list, u32 count, float fill)) {
    GT_FRAME(0x30u);
    *out = 0.0f;
    out[1u] = 0.0f;
    out[2u] = 0.0f;
    out[3u] = 0.0f;
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; i < count; ++i) {
            const u32 entry = list[i];
            if (entry != 0u) {
                const float value = interpolate_by_key(game, entry, g_interpolation_flag, fill);
                out[i] = value;
            }
        }
    }
}

// With the owner's field +0x61C, 0x088D390C(owner->0x61C, frame, frame + 0xC, 6) fills the frame from the record's float +0xC (f13 = 0);
// its six floats become the block's +0x40 and +0x50 triples, then 0x088D2BC8(owner->0x61C, record->+0xC) is stored at record +0xC.
GT_FUNCTION(0x0891A8F0u, set_view_from_track_position, Void, (Game &game, Ptr<Object_0891A698> record, Ptr<Object_0886CBE8_1> block, Ptr<Object_08865F04_2> owner)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector3, local_C, 0xCu);
    compute_view_from_track(game, pointer_cast<Object_088C9544_1>(owner->race_session.channel.tail), frame.at(0u), &local_C, 6u, record->fC, 0.0f);
    block->position.x = float_at(game, frame.at(0u));
    block->position.y = float_at(game, frame.at(4u));
    block->position.z = float_at(game, frame.at(8u));
    block->rotation_x = local_C.x;
    block->rotation_y = local_C.y;
    block->rotation_z = local_C.z;
    const float value = wrap_by_selected_period(game, pointer_cast<Object_088C9544_1>(owner->race_session.channel.tail), record->fC);
    record->fC = value;
}

// Stores the vtable 0x08CC5DC8 at a0 and destroys the 13 objects at a0 + 0x250 + 4*i through their virtual +4 (clearing each word),
// then tail-calls 0x08925FF8(a0).
GT_FUNCTION(0x0891FDE8u, Class_08CC5DC8_destroy, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    {
        GT_FRAME(0x20u);
        self->method_table = pointer_cast<Object_0891C64C_table>(methods_08CC5DC8);
        for (u32 i = 0u; i < 13u; ++i) {
            const u32 object = self->slots[i].f0;
            if (object != 0u) {
                call_virtual(game, object, 4u, {object});
                self->slots[i].f0 = 0u;
            }
        }
    }
    return func_08925FF8(game, pointer_cast<u32>(self));
}

// Constructs the object: 0x08925FE4(self), vtable 0x08CC5EC0, 0x08926398 on the five members (+0x1C, +0x48, +0x74, +0xA0, +0xCC),
// stores a2 at +8, then 0x08926488(member, name, 1) on each with its name string, the last one as a tail call.
GT_FUNCTION(0x08922CF8u, Class_08CC5EC0_construct_2, Void, (Game &game, Ptr<Object_08920BA8> self, Ptr<Object_0891FC34> value, Ptr<Object_0891FC34_3> extra)) {
    {
        GT_FRAME(0x20u);
        func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
        self->method_table = methods_08CC5EC0;
        for (u32 i = 0u; i < 5u; ++i) Class_08CC6130_construct(game, address_of(self->tilt_filters[i]));
        self->owner = extra;
        set_values_and_notify(game, self + 0x1Cu, &g_08CDDD08, 1u);
        set_values_and_notify(game, self + 0x48u, &g_08CDDCD8, 1u);
        set_values_and_notify(game, self + 0x74u, &g_08CDDCF0, 1u);
        set_values_and_notify(game, self + 0xA0u, &g_08CDDCF0, 1u);
    }
    set_values_and_notify(game, self + 0xCCu, &g_08CDDCF0, 1u);
}

} // namespace gt::game
