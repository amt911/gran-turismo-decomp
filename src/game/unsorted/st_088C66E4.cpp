// Structured rewrites of functions from 088C66E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE3.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/transforms.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Normalizes the 4-float vector at `source` in a scratch copy, rebuilds it on the stack, applies 0x08B4A6A0 with `scale`
// and hands `out` and the copy to 0x08B4A890.
static void rescale_vector_036(Game &game, u32 source, u32 out, float scale) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector4, work, 0x10u);
    GT_LOCAL(float[4], result, 0u);
    const float w = float_at(game, source + 0xCu);
    const float z = float_at(game, source + 0x8u);
    const float y = float_at(game, source + 0x4u);
    const float x = float_at(game, source);
    work.z = z;
    work.w = w;
    work.y = y;
    work.x = x;
    subtract_vector4(game, &work.x, &work.x, out);
    const float squared = get_squared_length_vector4(game, &work);
    scale_vector4(game, &work.x, 1.0f / std::sqrt(squared));
    const float unit_x = work.x;
    const float unit_y = work.y;
    result[0] = unit_x;
    const float unit_z = work.z;
    result[1] = unit_y;
    const float unit_w = work.w;
    result[2] = unit_z;
    result[3] = unit_w;
    scale_vector4(game, &result[0], scale);
    add_vector4(game, out, out, &result[0]);
}

// Advances a 0..1 position by the shortest angle difference divided by `rate`. a0 = the object, a1 = the record,
// a2 = a pointer, f12 = angle, f13 = position, f14 = rate; returns the position unchanged when out of range or no node.
GT_FUNCTION(0x088C66E4u, advance_position_by_angle_error, Float, (Game &game, Ptr<Object_088C66E4> object, Ptr<Object_088C64AC> record, Ptr<Object_088C64AC> pointer, float angle, float position, float rate)) {
    GT_FRAME(0x50u);
    const float height = record->radius;
    if (500.0f < height || height < -500.0f) {
        return position;
    }
    interpolate_path_segment(game, record, pointer, frame.at(0x4u), 0u, position);
    const Ptr<Object_088C66E4_node> node = call_virtual(game, object, 0x20u, {object}).v0;
    const float middle = float_at(game, frame.at(0x8u));
    if (node == 0u) {
        return position;
    }
    const float first = float_at(game, frame.at(0x4u));
    const u32 extra_low = record->f38;
    const u32 extra_high = record->f3C;
    put_float(game, frame.at(0x18u), first);
    const float last = float_at(game, frame.at(0xCu));
    put_float(game, frame.at(0x20u), -middle);
    put(game, frame.at(0x10u), extra_low);
    put(game, frame.at(0x14u), extra_high);
    put_float(game, frame.at(0x1Cu), last);
    const u32 node_method = node->f0->fC;
    low_word_before(game, node->f0);
    const float heading = call_address(game, node_method, {node, frame.at(0x18u), frame.at(0x0u), 0u, extra_low, extra_high}, {angle}).f0;
    const Ptr<Object_088C66E4_table> table = object->f0;
    const u32 step_method = table->step_method;
    float difference = angle - heading;
    low_word_before(game, step_method);
    const float step = call_pointer(game, step_method, {object, table}).f0;
    if (psp_mul(step, 0.5f) < difference) {
        difference = difference - step;
    } else if (difference < psp_mul(step, -0.5f)) {
        difference = difference + step;
    }
    position = position + difference / rate;
    if (1.0f < position) {
        position = 1.0f;
    } else if (position < 0.0f) {
        position = 0.0f;
    }
    return position;
}

// Finds the key interval around f12 in table a0, searching outwards from index a1; writes the upper index to a2 and the
// lower one to a3. Returns 1 below the first key, 2 at or above the last, 3 when found, 0 otherwise.
GT_FUNCTION(0x088C6B34u, find_key_interval, Word, (Game &game, Ptr<Object_088C6B34> table, u32 start, Ptr<Object_088C6B34_2> upper_out, Ptr<Object_088C6B34_3> lower_out, float value)) {
    GT_FRAME(0x40u);
    const u32 count = table->count;
    const Ptr<Object_088C6B34_first_record> first_record = func_088C50C4(game, pointer_cast<Object_088C50C4>(table), 0u);
    if (value < first_record->key) {
        lower_out->index = count - 1u;
        upper_out->f0 = 0u;
        return 1u;
    }
    const u32 final_index = count - 1u;
    const Ptr<Object_088C6B34_final_record> final_record = func_088C50C4(game, pointer_cast<Object_088C50C4>(table), final_index);
    if (final_record->key <= value) {
        lower_out->index = final_index;
        upper_out->f0 = 0u;
        return 2u;
    }
    if (signed_of(count) >= 0) {
        u32 position = start;
        u32 step = 0u;
        do {
            position += (step & 1u) != 0u ? step : 0u - step;
            ++step;
            u32 upper;
            if (signed_of(position) < 0) {
                upper = count + position;
            } else {
                upper = signed_of(position) < signed_of(count) ? position : position - count;
            }
            if (upper != 0u) {
                u32 lower = upper - 1u;
                if (signed_of(lower) < 0) lower += count;
                const Ptr<Object_088C6B34_lower_record> lower_record = func_088C50C4(game, pointer_cast<Object_088C50C4>(table), lower);
                if (!(value < lower_record->key)) {
                    const Ptr<Object_088C6B34_upper_record> upper_record = func_088C50C4(game, pointer_cast<Object_088C50C4>(table), upper);
                    if (!(upper_record->key <= value)) {
                        lower_out->index = lower;
                        upper_out->f0 = upper;
                        return 3u;
                    }
                }
            }
        } while (!(signed_of(count) < signed_of(step)));
    }
    return 0u;
}

// Relocates the block table of object a0 by amount a1, once. Each nonzero slot points at a counted list of 0x40-byte
// records, whose floats at +4 and +8 are negated and +0x24 gets pi added.
GT_FUNCTION(0x088C75C4u, relocate_and_rotate_records, Void, (Game &game, Ptr<Object_088C5BF0_1> object, Ptr<Object_088C5BF0_1> amount)) {
    const Ptr<Object_088C5BF0_1> applied = object->f4;
    if (applied != 0u) {
        return;
    }
    const Ptr<u32> base = object->array;
    u32 count = object->count;
    object->f4 = amount;
    Ptr<u32> slot = base + amount;
    object->array = slot;
    if (count == 0u) {
        return;
    }
    u32 index = 0u;
    do {
        const u32 offset = *slot;
        if (offset != 0u) {
            const Ptr<Object_088C75C4_block> block = offset + object->f4;
            *slot = block;
            const u32 records = block->record_count;
            if (records == 0u) {
                *slot = 0u;
            } else if (signed_of(records) > 0) {
                Ptr<Object_088C75C4_record> record = address_of(block->first_record);
                u32 done = 0u;
                do {
                    const float x = record->x;
                    const float y = record->y;
                    const float heading = record->f24;
                    ++done;
                    record->x = -x;
                    record->y = -y;
                    record->f24 = heading + float_of(0x40490FDBu);
                    ++record;
                } while (records != done);
            }
            count = object->count;
        }
        ++index;
        ++slot;
    } while (index < count);
}

// a0 = 1, a1 = 0xFFFF resets the table at 0x08CE30D4; a0 = 0, a1 = 0xFFFF tail calls 0x08B28DC4 on 0x08CE30F0;
// anything else does nothing.
GT_FUNCTION(0x088C7C40u, init_or_destroy_static_table, Word, (Game &game, u32 mode, u32 selector)) {
    if (mode == 1u && selector == 0xFFFFu) {
        GT_FRAME(0x10u);
        const Ptr<Object_088C7C40_table> table = pointer_cast<Object_088C7C40_table>(&g_track_strip_table);
        table->f10 = 0xFFFFFFFFu;
        table->f18 = 0u;
        table->f4 = 0u;
        table->f8 = 0u;
        table->fC = 0xFFFFFFFFu;
        table->f14 = 0u;
        table->f0 = 0u;
        LightMutex_create(game, &g_static_table_mutex);
        // The original spins in empty delay loops here.
        table->fAC8 = 1u;
        table->fACC = 0u;
        table->fAC4 = 1u;
        return table;
    }
    if (mode == 0u && selector == 0xFFFFu) return LightMutex_delete_mutex(game, &g_static_table_mutex);
    return 0xFFFFu;
}

// Normalizes the vector at a0 and applies it with factor 0.3 to the object at a1.
GT_FUNCTION(0x088C8070u, normalize_and_scale_by_point_three, Void, (Game &game, Ptr<Vector4> source, Ptr<float> out)) {
    rescale_vector_036(game, source, out, float_of(0x3E99999Au));
}

// Builds and draws a strip of 0x13 vertex pairs from the points of object a0, relative to the point of key a1; pairs
// 0 to 0x11 get alpha 127, the first (counter -1) and the last (0x12) alpha 0.
GT_FUNCTION(0x088C8130u, draw_end_faded_strip, Void, (Game &game, Ptr<Object_088C7948> object, u32 key)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Vector4, origin, 0u);
    GT_LOCAL(Object_088C7920_1, scratch, 0x10u);
    const u32 projected = frame.at(0x20u);
    const u32 total_slot = frame.at(0x30u);
    const u32 pair_slot = frame.at(0x34u);
    const u32 block_slot = frame.at(0x38u);
    const Ptr<Vector3> point = get_active_object_vector(game, key);
    const float x = point->x;
    const float y = point->y;
    const float z = point->z;
    origin.x = x;
    origin.y = y;
    origin.z = z;
    origin.w = 1.0f;
    put(game, pair_slot, 0xFFFFFFFFu);
    put(game, total_slot, 0u);
    render::select_matrices(game, 0u);
    const u32 block = render::take_vertices(game, 0x280u);
    put(game, block_slot, block);
    render::select_matrices(game, 0u);
    u32 vertex = word(game, block_slot);
    u32 group = object;
    u32 vertices;
    do {
        vertices = word(game, total_slot);
        const u32 alpha = word(game, pair_slot) < 0x12u ? 127u : 0u;
        const u32 colour = alpha << 24 | 0x00FFFFFFu;
        Ptr<Vector3> source = group + 0x8E4u;
        Ptr<Vector4> out = vertex;
        for (u32 side = 0u; side != 2u; ++side) {
            copy_vector_as_point(game, source, &scratch);
            normalize_and_scale_by_point_three(game, &origin, pointer_cast<float>(&scratch));
            render::transform_vector(game, projected, address_of(scratch));
            bits(out->x) = colour;
            ++vertices;
            ++source;
            out->y = float_at(game, projected);
            out->z = float_at(game, projected + 0x4u);
            out->w = float_at(game, projected + 0x8u);
            ++out;
        }
        const u32 next_pair = word(game, pair_slot) + 1u;
        const u32 next_total = word(game, total_slot) + 2u;
        vertex += 0x20u;
        put(game, pair_slot, next_pair);
        put(game, total_slot, next_total);
        group += 0x18u;
    } while (word(game, pair_slot) != 0x13u);
    render::push_matrix(game);
    render::load_identity(game);
    render::set_vertices(game, word(game, block_slot));
    render::set_vertex_format(game, 0u, 0u, 0x103u, 0u, 3u, 0u);
    render::draw_vertices(game, 4u, vertices);
    render::pop_matrix(game);
}

// Normalizes the vector at a0 and applies it with factor 0.05 to the object at a1.
GT_FUNCTION(0x088CA680u, normalize_and_scale_by_point_05, Void, (Game &game, Ptr<Vector4> source, Ptr<float> out)) {
    rescale_vector_036(game, source, out, float_of(0x3D4CCCCDu));
}

// Asks holder a1 for a placement and writes a 3-float position to a3, scaled by f12; a2, when not null, may adjust it
// (clearing the flag byte selects its own height). a0 = this.
GT_FUNCTION(0x088CB668u, compute_placement_position, Void, (Game &game, Ptr<Object_088CB668> self, Ptr<Object_088CB668_1> holder, Ptr<Object_088C4D5C> adjuster, Ptr<Vector3> output, float scale)) {
    GT_FRAME(0xD0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const Ptr<Object_088CB668_holder_table> holder_table = holder->holder_table;
    const u32 field_5F0 = self->f5F0;
    const u32 field_5F4 = self->f5F4;
    const u32 lookup = holder_table->lookup;
    const u32 object = call_pointer(game, lookup, {holder, self->id}).v0;
    if (object == 0u) return;
    call_virtual(game, object, 0x10u, {object, frame.at(0x0u)});
    const u32 kind = self->mode;
    const Ptr<Object_088CB668_state> state = self->state;
    const u32 variant = kind == 4u ? 2u : 0u;
    put(game, request + 0x4u, variant);
    put(game, request + 0x8u, kind);
    put_float(game, request + 0x10u, scale);
    put(game, request, 3u);
    put(game, request + 0xCu, 0u);
    put(game, request + 0x14u, 0u);
    const u32 state_method = state->method_table->f1C;
    const float lift = float_at(game, frame.at(0x4u));
    const u32 inner = call_pointer(game, state_method, {state, variant, kind, state}).v0;
    call_virtual(game, inner, 0x8u, {inner, self->state, request});
    const float depth = float_at(game, request + 0x2Cu);
    const float across = float_at(game, request + 0x28u);
    const float height = float_at(game, request + 0x30u);
    reset_surface_query_record(game, matrix);
    const float mirrored = -depth;
    const float raised = lift + 1.0f;
    put8(game, frame.at(0x3Cu), 1u);
    output->x = across;
    output->z = mirrored;
    put_float(game, matrix + 0x4u, raised);
    put(game, frame.at(0x40u), field_5F0);
    put(game, frame.at(0x44u), field_5F4);
    put_float(game, matrix, across);
    put_float(game, matrix + 0x8u, mirrored);
    if (adjuster != 0u) call_virtual(game, adjuster, 0x18u, {adjuster, matrix});
    const u32 flag = u8_at(game, frame.at(0x3Cu));
    if (flag != 0u) {
        output->y = height;
    } else {
        output->y = float_at(game, matrix + 0xCu);
    }
}

} // namespace gt::game
