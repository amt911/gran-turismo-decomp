// Functions from 0890C000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/meshes.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/textures.hpp"
#include "gt/render/transforms.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Scales the float vector at a1 (x, y, z, w) by the scalar f12 into the vector at a0; w is copied, not scaled.
// Products are taken in the operand order of the original. v0 = a0.
GT_FUNCTION(0x0890E370u, scale_vector_xyz, Word, (Game &game, Ptr<Vector4> dst, Ptr<Vector4> src, float scale)) {
    float scaled_x = src->x;
    scaled_x = hot::psp_mul(scaled_x, scale);
    bits(dst->x) = bits_of(scaled_x);
    float scaled_y = src->y;
    scaled_y = hot::psp_mul(scale, scaled_y);
    bits(dst->y) = bits_of(scaled_y);
    scaled_x = src->z;
    const float scaled_z = hot::psp_mul(scale, scaled_x);
    bits(dst->z) = bits_of(scaled_z);
    scaled_y = src->w;
    bits(dst->w) = bits_of(scaled_y);
    return dst;
}

// set_adjusted_fog_range(flag, x, y, z) -> render::set_fog_range(p, (y - p * k) / (1 - k)) for k = min(z, 0.99) and p =
// flag ? -1000000 : x.
GT_FUNCTION(0x0890E3A4u, set_adjusted_fog_range, Word, (Game &game, u32 open_start, float x, float y, float z)) {
    const float limit = std::bit_cast<float>(0x3F7D70A4u);
    const float k = z < limit ? z : limit;
    const float p = (open_start & 0xFFu) != 0u ? -1000000.0f : x;
    const float q = (y - hot::psp_mul(p, k)) / (1.0f - k);
    GT_FRAME(0x30u);
    return render::set_fog_range(game, p, q);
}

// set_up_lit_render_pass(self, mode, size): sets up a pass of four draw-state objects, the ids 0x65 .. 0x68. The projection matrix is rebuilt for near self+4 and far
// self+0xC
// (when func_08AF2924(mode) answers zero, the near plane is first scaled by two factors that depend on self+8), then the view is placed from self+0x20 and
// self+0x30.
// Up to three vectors are scaled by 0.5 (times size, when it is not null) and bound as lights to 0x65, 0x66 and 0x67; 0x67 also gets a vector taken from the
// stored matrix.
// 0x65 is enabled and 0x66 .. 0x68 disabled, the ambient colour comes from self+0x3DC, and the result is that of setting the mesh ambient to self+0x10.
GT_FUNCTION(0x0890E41Cu, set_up_lit_render_pass, Word, (Game &game, Ptr<Object_0887C894> self, u32 mode, Ptr<Vector3> size)) {
    GT_FRAME(0x100u);
    GT_LOCAL(Vector4, local_0, 0u);
    GT_LOCAL(Vector4, local_10, 0x10u);
    GT_LOCAL(Vector4, local_20, 0x20u);
    GT_LOCAL(Object_08AF4504_1, matrix, 0x50u);
    set_2d_render_states(game);
    render::select_matrices(game, 1u);
    render::store_matrix(game, address_of(matrix));
    if (func_08AF2924(game, mode) != 0u) {
        set_depth_planes(game, &matrix, self->near_depth, self->far_depth);
    } else {
        const float base = self->near_depth;
        const float first_factor = compute_power(game, std::bit_cast<float>(0x3E9C88BBu), self->power);
        const float scaled = hot::psp_mul(base, first_factor);
        const float second_factor = compute_power(game, matrix.vertical_divisor, self->power);
        set_depth_planes(game, &matrix, hot::psp_mul(scaled, second_factor), self->far_depth);
    }
    render::load_matrix(game, address_of(matrix));
    render::select_matrices(game, 0u);
    func_08AF7DF4(game, self->f20, self->f24, self->f28);
    const Ptr<Object_0890E41C_s0> part = address_of(self->part);
    set_scaled_fog_colour(game, 1.0f, 1.0f, 1.0f);
    set_adjusted_fog_range(game, 0u, self->fog_start, self->fog_end, self->f38);
    float half_x = 0.5f;
    if (size != 0u) half_x = hot::psp_mul(size->x, half_x);
    const Ptr<Vector4> vector_0 = scale_vector_xyz(game, &local_0, self + 0x4Cu, half_x);
    float half_y = 0.5f;
    if (size != 0u) half_y = hot::psp_mul(size->y, half_y);
    const Ptr<Vector4> vector_1 = scale_vector_xyz(game, &local_10, address_of(part->f20), half_y);
    Ptr<Vector4> vector_4 = address_of(part->vector_4);
    if (size != 0u) vector_4 = scale_vector_xyz(game, &local_20, vector_4, size->z);
    render::set_light(game, 0x65u, 0u, address_of(vector_0->x));
    render::set_light(game, 0x65u, 1u, address_of(vector_1->x));
    render::set_light(game, 0x65u, 4u, address_of(vector_4->x));
    render::set_light(game, 0x65u, 0xDu, pointer_cast<float>(part));
    const float half_turn = std::bit_cast<float>(0x43340000u);
    render::set_light_number(game, 0x65u, 7u, half_turn);
    render::set_light(game, 0x66u, 0u, address_of(vector_0->x));
    render::set_light(game, 0x66u, 1u, address_of(vector_1->x));
    render::set_light_colour(game, 0x66u, 4u, 0u);
    render::set_light(game, 0x66u, 0xDu, pointer_cast<float>(part));
    render::set_light_number(game, 0x66u, 7u, half_turn);
    render::select_matrices(game, 0u);
    render::store_matrix(game, frame.at(0x90u));
    put(game, frame.at(0x30u), word(game, frame.at(0x98u)));
    put(game, frame.at(0x38u), word(game, frame.at(0xB8u)));
    put(game, frame.at(0x34u), word(game, frame.at(0xA8u)));
    put(game, frame.at(0x3Cu), 0u);
    render::set_light_colour(game, 0x67u, 0u, 0u);
    render::set_light_colour(game, 0x67u, 1u, 0u);
    render::set_light(game, 0x67u, 4u, address_of(vector_4->x));
    render::set_light(game, 0x67u, 0xDu, frame.at(0x30u));
    render::set_light_number(game, 0x67u, 7u, half_turn);
    render::set_mesh_lights(game, 1u, 0u, 1u, 2u);
    render::enable(game, 0x65u);
    render::disable(game, 0x66u);
    render::disable(game, 0x67u);
    render::disable(game, 0x68u);
    put(game, frame.at(0x40u), bits(self->f3DC));
    put(game, frame.at(0x44u), bits(self->f3E0));
    put(game, frame.at(0x48u), bits(self->f3E4));
    put_float(game, frame.at(0x4Cu), 1.0f);
    render::set_ambient_from(game, 0u, frame.at(0x40u));
    render::enable(game, 0x64u);
    const float mesh_ambient = self->mesh_ambient;
    return render::set_mesh_ambient(game, mesh_ambient, mesh_ambient, mesh_ambient, 1.0f);
}

// Static constructor: builds the two singletons' records.
GT_FUNCTION(0x0890E764u, construct_static_records, Word, (Game &game, u32 initialize, u32 priority)) {
    GT_FRAME(0x10u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const Ptr<Object_0890E764_first> first = func_08B9BFC0(game);
    const u32 first_value = func_08B9BF48(game);
    first->f8 = first_value;
    first->text = text_08CA175C;
    const Ptr<Object_0890E764_second> second = func_08B9BED0(game);
    const u32 second_value = func_08B9BFC0(game);
    second->f8 = second_value;
    second->f4 = text_08CA1768;
    return text_08CA1768;
}

// Draws the three nested slices of the scene described by block, using owner for the shared source object,
// then releases the slices and returns the result of the last release call.
GT_FUNCTION(0x0890E900u, Class_08CC57B0_draw_nested_scene_slices, Word, (Game &game, Ptr<u32> block, u32 owner)) {
    GT_FRAME(0x470u);
    GT_LOCAL(Object_08AFA5C0, local_1C4, 0x1C4u);
    GT_LOCAL(Object_08AFA5C0, local_298, 0x298u);
    put(game, frame.at(0x408u), block);
    put(game, frame.at(0x40Cu), owner);
    const Ptr<Object_0890E900_source> source = func_08AF2834(game, owner);
    const s32 rows = static_cast<s32>(source->f18);
    const s32 count = static_cast<s32>(source->count);
    for (u32 slice = 0u; slice < 3u; ++slice) Class_08CD77F0_construct(game, frame.at(0xF0u + 0xD4u * slice));

    const s32 half_h = static_cast<s32>(static_cast<u32>(rows) + (static_cast<u32>(rows) >> 31u)) >> 1;
    const s32 half_v = static_cast<s32>(static_cast<u32>(count) + (static_cast<u32>(count) >> 31u)) >> 1;
    put(game, frame.at(0x404u), static_cast<u32>(half_h));
    create_textured_picture(game, frame.at(0xF0u), static_cast<u32>(half_h), static_cast<u32>(half_v), 0u, 0u, 0u);
    const s32 quarter_h = (rows < 0 ? rows + 3 : rows) >> 2;
    const s32 quarter_v = (count < 0 ? count + 3 : count) >> 2;
    create_textured_picture(game, &local_1C4, static_cast<u32>(quarter_h), static_cast<u32>(quarter_v), 0u, 0u, 0u);
    const s32 eighth_h = (rows < 0 ? rows + 7 : rows) >> 3;
    const s32 eighth_v = (count < 0 ? count + 7 : count) >> 3;
    put(game, frame.at(0x400u), static_cast<u32>(eighth_h));
    create_textured_picture(game, &local_298, static_cast<u32>(eighth_h), static_cast<u32>(eighth_v), 0u, 0u, 0u);

    // A slice without its +4 or +8 word is not drawn: the three slices are released without the source.
    const bool empty = word(game, frame.at(0xF4u)) == 0u || word(game, frame.at(0xF8u)) == 0u ||
                       local_1C4.picture[0].f4 == 0u || local_1C4.picture[0].f8 == 0u ||
                       local_298.picture[0].f4 == 0u || local_298.picture[0].f8 == 0u;
    if (!empty) {
        disable_render_states(game);
        render::enable(game, 0x6Du);
        call_virtual(game, source, 0x24u, {frame.at(0x370u), source});

        u32 from = frame.at(0x370u);
        u32 to = frame.at(0x68u);
        do {
            const u32 first_word = word(game, from);
            const u32 second_word = word(game, from + 4u);
            const u32 third_word = word(game, from + 8u);
            const u32 fourth_word = word(game, from + 0xCu);
            put(game, to, first_word);
            put(game, to + 4u, second_word);
            put(game, to + 8u, third_word);
            put(game, to + 0xCu, fourth_word);
            from += 0x10u;
            to += 0x10u;
        } while (from != frame.at(0x3F0u));
        const u32 tail_second = word(game, from + 4u);
        const u32 tail_first = word(game, from);
        put(game, to + 4u, tail_second);
        put(game, to, tail_first);
        const float half_h_float = static_cast<float>(static_cast<s32>(word(game, frame.at(0x404u))));
        render::use_texture(game, frame.at(0x68u));

        const float rows_float = static_cast<float>(rows);
        const float count_float = static_cast<float>(count);
        render::enable(game, 2u);
        render::set_colour_from(game, 1.0f, 1.0f, 1.0f, 1.0f);

        call_virtual(game, frame.at(0xF0u), 0x18u, {frame.at(0xF0u)});
        subdivide_quad_segments(game, 0.0f, 0.0f, half_h_float, static_cast<float>(half_v), 0.0f, 0.0f, rows_float, count_float);
        put(game, frame.at(0x410u), frame.at(0xF0u));
        call_virtual(game, frame.at(0xF0u), 0x3Cu, {frame.at(0xF0u), 0u, 0u});

        call_virtual(game, address_of(local_1C4), 0x18u, {address_of(local_1C4)});
        subdivide_quad_segments(game, 0.0f, 0.0f, static_cast<float>(quarter_h), static_cast<float>(quarter_v), 0.0f, 0.0f, half_h_float, static_cast<float>(half_v));
        call_virtual(game, address_of(local_1C4), 0x3Cu, {address_of(local_1C4), 0u, 0u});

        call_virtual(game, address_of(local_298), 0x18u, {address_of(local_298)});
        const float eighth_h_float = static_cast<float>(static_cast<s32>(word(game, frame.at(0x400u))));
        subdivide_quad_segments(game, 0.0f, 0.0f, eighth_h_float, static_cast<float>(eighth_v), 0.0f, 0.0f, static_cast<float>(quarter_h), static_cast<float>(quarter_v));

        render::select_matrices(game, 1u);
        render::store_matrix(game, frame.at(0x28u));

        const Ptr<Object_0890E900_block_ptr> block_ptr = word(game, frame.at(0x408u));
        const float matrix = float_at(game, frame.at(0x3Cu));
        const float depth = block_ptr->depth;
        const float base = block_ptr->base;
        const float product = psp_mul(psp_mul(depth, matrix), 0.5f);
        const float range = depth / count_float;
        const float ratio = psp_mul(product, base) / (product + base);
        const float squared = psp_mul(ratio, ratio);
        const float remainder = psp_mul(base, squared);
        call_virtual(game, source, 0x18u, {source});

        render::enable(game, 0x70u);
        render::enable(game, 0x6Du);
        render::set_depth_written(game, 0u);

        const u32 view = g_nested_scene_view;
        for (u32 slice = 0u; slice < 3u; ++slice) {
            const u32 object = frame.at(0xF0u + 0xD4u * slice);
            for (u32 step = 0u; step != 2u; ++step) {
                const Ptr<Object_0890E900_step_block> step_block = word(game, frame.at(0x408u));
                const float table = float_at(game, data_scene_slice_values + 4u * slice);
                const float depth_word = step_block->depth_word;
                const float margin = ratio - step_block->margin;
                float value = psp_mul(range, (table + static_cast<float>(step)) - 1.0f);
                value = psp_mul(value, depth_word);
                value = psp_mul(value, margin);
                put_float(game, frame.at(0x4u), remainder / (squared + value));
                put_float(game, frame.at(0x0u), remainder / (squared - value));
                call_virtual(game, object, 0x3Cu, {object, 0u, 0u});
                for (u32 edge = 0u; edge != 2u; ++edge) {
                    const float entry = float_at(game, frame.at(4u * edge));
                    if (entry < 0.0f) continue;
                    put_float(game, frame.at(0x10u), -entry);
                    put(game, frame.at(0x8u), view);
                    put(game, frame.at(0xCu), g_frame_field_0c);
                    put(game, frame.at(0x14u), g_frame_field_14);
                    render::transform_vector(game, frame.at(0x18u), frame.at(0x8u));
                    const float second = float_at(game, frame.at(0x24u));
                    const float first = float_at(game, frame.at(0x20u));
                    if (first < -second) continue;
                    if (second < first) continue;
                    const float scaled = psp_mul(psp_mul(first / second, 0.5f) + 0.5f, 65535.0f);
                    render::set_flat_depth(game, truncated_word(scaled));
                    render::set_depth_test(game, edge != 0u ? 4u : 6u);
                    if (slice != 0u) {
                        render::disable(game, 0x8002u);
                        render::set_colour_from(game, 1.0f, 1.0f, 1.0f, 1.0f);
                    } else {
                        render::enable(game, 0x8002u);
                        render::set_blend_factors(game, 0x302u, 0x303u);
                        render::set_colour_from(game, 1.0f, 1.0f, 1.0f, 0.5f);
                    }
                    const Ptr<Object_0890E900_drawn> drawn = word(game, frame.at(0x410u));
                    subdivide_quad_segments(game, 0.0f, 0.0f, rows_float, count_float, 0.0f, 0.0f, static_cast<float>(static_cast<s32>(drawn->f4)), static_cast<float>(static_cast<s32>(drawn->f8)));
                }
            }
            put(game, frame.at(0x410u), word(game, frame.at(0x410u)) + 0xD4u);
        }
        render::set_depth_test(game, 5u);
        render::set_depth_written(game, 1u);
        render::disable(game, 0x70u);
        render::select_matrices(game, 0u);
        render::enable(game, 0x6Du);
        call_both_sources(game, word(game, frame.at(0x40Cu)));
    }

    u32 result = 0u;
    for (u32 slice = 0u; slice < 3u; ++slice) {
        const u32 object = frame.at(0x298u - 0xD4u * slice);
        result = call_virtual(game, object, 0u, {object}).v0;
    }
    return result;
}

// func_0892A3E4 with other constants:
GT_FUNCTION(0x0890F1A0u, func_0890F1A0, Void, (Game &game, Ptr<Object_0890F1A0> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

// func_0890F1B0(this): +0x8 = +0x0 = +0x4 = 0.
GT_FUNCTION(0x0890F1B0u, func_0890F1B0, Void, (Game &game, Ptr<Object_0890F10C> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->block = 0u;
}

GT_FUNCTION(0x0890F65Cu, func_0890F65C, Void, (Game &)) {
}

// 0x0890F90C (a0 = object, a1 = argument, a2 = holder with a vtable, f12 = scale): the holder's virtuals +0x6C and +0x7C and the object's bytes
// +0 / +1 pick a pair (zw_value, y_value): (10, 0) | (0.5, 1) | (1, 0); it is stored at +0x18 + {0xC, 4, 8}; then 0x082B47B4(a1, f12 = x * x * y with
// x = +0x18, y = +4), 0x082B4BDC(a0 + 8, scale) and a tail call of 0x082B4BDC(a0 + 0x18, scale).
GT_FUNCTION(0x0890F90Cu, update_ramp_targets, Void, (Game &game, Ptr<Object_0890F90C> object, Ptr<Object_0890F664_1> argument_value, Ptr<Object_08867D0C_1> holder, float scale)) {
    const Ptr<Vector4> block = address_of(object->f18);
    {
        GT_FRAME(0x20u);
        float zw_value;
        float y_value;
        const u32 first = call_pointer(game, holder->method_table->f6C, {holder}, {scale}).v0;
        bool far_pair = false;
        if (first == 0u) {
            far_pair = true;
        } else {
            const u32 second = call_pointer(game, holder->method_table->f7C, {holder}).v0;
            if (second != 0u) {
                far_pair = true;
            } else if (object->f0 != 0u) {
                far_pair = true;
            }
        }
        if (far_pair) {
            zw_value = 10.0f;
            y_value = 0.0f;
        } else if (object->f1 != 0u) {
            zw_value = 0.5f;
            y_value = 1.0f;
        } else {
            zw_value = 1.0f;
            y_value = 0.0f;
        }
        block->w = zw_value;
        block->y = y_value;
        block->z = zw_value;
        const float x = object->f18.x;
        const float y = object->y;
        const float product = hot::psp_mul(x, hot::psp_mul(x, y));
        func_08AB87B4(game, argument_value, product);
        approach_target_value_3(game, address_of(object->target), scale);
    }
    approach_target_value_3(game, block, scale);
}

// reset_mrace_sound_state with other constants:
GT_FUNCTION(0x0890FA08u, reset_state_3, Void, (Game &game, Ptr<Object_0890F878> self)) {
    self->f1 = 1u;
    self->f4 = 0x3F800000u;
    self->f0 = 0u;
    self->f2 = 0u;
    {
        GT_FRAME(0x10u);
        (void)reset_ramp_state_2(game, address_of(self->f8));
        (void)reset_ramp_state_2(game, address_of(self->f18));
    }
    self->f29 = 0xFFu;
    self->f28 = 0xFFu;
    self->f2A = 0u;
    self->f2C = 0u;
    init_record_defaults(game, self);
}

// reset_mrace_sound_state(this): byte +0x1 = 1, +0x4 = 1.0, bytes +0x0 = +0x2 = 0, reset_ramp_state_2(this + 8) and (this + 0x18),
// bytes +0x29 = +0x28 = -1, byte +0x2A = 0, +0x2C = 0, then init_record_defaults(this) (tail call).
GT_FUNCTION(0x0890FA6Cu, reset_mrace_sound_state, Word, (Game &game, Ptr<Object_0890F878> self)) {
    self->f1 = 1u;
    self->f4 = 0x3F800000u;
    self->f0 = 0u;
    self->f2 = 0u;
    {
        GT_FRAME(0x10u);
        (void)reset_ramp_state_2(game, address_of(self->f8));
        (void)reset_ramp_state_2(game, address_of(self->f18));
    }
    self->f29 = 0xFFu;
    self->f28 = 0xFFu;
    self->f2A = 0u;
    self->f2C = 0u;
    return init_record_defaults(game, self);
}

// update_targets_from_list(this, a, b, list, x): with a and a list, a pending reset (+0x2) first clears this (func_08AB8870(a),
// +0x28 / +0x29 = 0xFF, +0x2A, +0x8, +0x18 = 0, +0x80 / +0x84 = 0xDEADBEEF); then, when the list has items
// (virtual +0x8), update_ramp_targets(this, a, b, x) and update_target_by_node_kind(this, a, b, list, x).
GT_FUNCTION(0x0890FDA4u, update_targets_from_list, Void, (Game &game, Ptr<Object_0890F90C> self, Ptr<Object_0890F664_1> a, Ptr<Object_08867D0C_1> b, Ptr<Object_08867DE8_2> list, float x)) {
    if (a == 0u || list == 0u) return;
    {
        GT_FRAME(0x30u);
        if (self->f2 != 0u) {
            self->f2 = 0u;
            (void)func_08AB8870(game, a);
            self->f29 = 0xFFu;
            self->state = 0xFFu;
            self->f2A = 0u;
            self->target.x = 0.0f;
            self->f18.x = 0.0f;
            self->previous = 0xDEADBEEFu;
            self->f84 = 0xDEADBEEFu;
        }
        const u32 answer = call_pointer(game, list->holder->f8, {list}).v0;
        if (static_cast<s32>(answer) <= 0) return;
        (void)update_ramp_targets(game, self, a, b, x);
    }
    update_target_by_node_kind(game, self, a, b, list, x);
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x0890FEB0 (208 insns): per-frame update of a camera-like object (self = a0, out = a1, obj = a2 with a vtable).
// The float argument (f12) is kept across the calls. Frame 0x80.
GT_FUNCTION(0x0890FEB0u, update_crossfaded_slots, Word, (Game &game, Ptr<Object_0890FEB0> self, Ptr<Object_0890F664_1> out, Ptr<Object_0890FEB0_2> obj, float fa)) {
    GT_FRAME(0x80u);
    const u32 state = call_pointer(game, obj->f0->f24, {obj}, {fa}).v0;
    const s32 st = self->st;
    const u32 old80 = self->f80;
    self->f80 = state;

    bool rebuild;
    if (st < 0) {
        self->st = 0;
        rebuild = true;
    } else {
        rebuild = state != old80;
    }

    // `sw $v0/$a0, 0x30($sp)` on both paths: a0 = self + 0x70 (the delay slot of the compare), reloaded for 0x08AB8930 below
    put(game, frame.at(0x30u), self + 0x70u);

    if (rebuild) {
        self->f58 = self->f30;
        self->f5C = self->f34;
        self->f60 = self->f38;
        self->f64 = self->f3C;
        self->f68 = self->f40;
        self->f6C = self->f44;
        self->f70 = self->f48.x;
        self->f74 = self->f48.y;
        self->f78 = self->f48.z;
        self->f7C = self->f48.w;

        const u32 ub = u8(self->st);
        const s32 ramp_flag = self->ramp_flag;
        const s32 flipped = static_cast<s8>(1 - static_cast<s32>(ub));  // `seb`
        self->st = static_cast<u32>(flipped);
        s32 other = -1;
        if (ramp_flag != 0) other = static_cast<s8>(1 - flipped);
        self->f29 = static_cast<u32>(other);
        self->fC = 1.0f;
        self->f8 = 0.0f;

        const u32 mode = call_pointer(game, obj->f0->f60, {obj}).v0;
        const float interval = (mode == 4u) ? 2.0f : 10.0f;
        self->f14 = interval;
        self->interval = interval;
        func_08AB8720(game, out);
    }

    // Common tail (both paths).
    const u32 scratch = frame.at(0x0Cu);
    call_pointer(game, obj->f0->f10, {obj, scratch});
    self->f30 = float_at(game, scratch);
    self->f34 = float_at(game, scratch + 4u);
    self->f38 = float_at(game, scratch + 8u);

    call_pointer(game, obj->f0->f14, {obj, frame.at(0x18u)});
    self->f48.x = float_at(game, frame.at(0x18u));
    self->f48.y = float_at(game, frame.at(0x1Cu));
    self->f48.z = float_at(game, frame.at(0x20u));
    self->f48.w = float_at(game, frame.at(0x24u));

    call_pointer(game, obj->f0->f18, {obj, scratch});
    self->f3C = float_at(game, scratch);
    self->f40 = float_at(game, scratch + 4u);
    self->f44 = float_at(game, scratch + 8u);

    self->ramp_flag = 1u;
    set_second_vector3(game, out, static_cast<u32>(self->st), self + 0x30u);
    func_08AB8930(game, out, static_cast<u32>(self->st), address_of(self->f48));
    set_first_vector3(game, out, static_cast<u32>(self->st), self + 0x3Cu);

    // The +0x64..+0x6C floats go to the stack argument, then the call takes f12 (the entry's f12, kept in f20).
    GT_LOCAL(float[3], vec, 0u);
    vec[0] = self->f64;
    vec[1] = self->f68;
    vec[2] = self->f6C;
    scale_vector3(game, &vec[0], fa);

    add_vector3(game, address_of(self->f58), address_of(self->f58), &vec[0]);
    set_second_vector3(game, out, static_cast<u32>(1 - self->st), self + 0x58u);
    func_08AB8930(game, out, static_cast<u32>(1 - self->st), word(game, frame.at(0x30u)));
    set_first_vector3(game, out, static_cast<u32>(1 - self->st), self + 0x64u);
    func_08AB897C(game, out, static_cast<u32>(self->st), 0u, self->f8);

    const s32 side = self->st;
    const s32 ramp = self->f29;
    float blend = 0.0f;
    if (ramp >= 0) blend = 1.0f - self->f8;
    return func_08AB897C(game, out, static_cast<u32>(1 - side), 1u, blend);
}

} // namespace gt::game
