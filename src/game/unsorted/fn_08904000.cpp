// Functions from 08904000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/video_memory.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// cast_segment_down_to_floor(this, context, p): y = p[1]; unless y < this[9] (the float at +0x24): f = min(y, this[0xC]) (this[0xC] is +0x30), and intersect_segment_with_tree_3(this, context, this + 0x20, &v, &w, 0, the halfword at +0x4C minus 1, 0) runs with the
// frame v = {p[0], f, p[2]} and w = {p[0], this[9], p[2]}. v0 = 0 when y < this[9], else the call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): y below the limit (the `bc1t` lands on the epilogue with v0 = 0 from its delay slot).
GT_FUNCTION(0x08904A04u, cast_segment_down_to_floor, Word, (Game &game, Ptr<Object_08903350> self, Ptr<Object_088D2D10_1> context, Ptr<Vector3> vector)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float[3], local_0, 0u);
    GT_LOCAL(float[3], local_C, 0xCu);
    const float y = vector->y;
    const float limit = self->limit;
    if (y < limit) return 0u;
    const float upper = self->upper;
    const float x = vector->x;
    float f = y;
    local_0[0] = x;
    if (upper < y) f = upper;
    const u32 count = self->level_count - 1u;
    const float z = vector->z;
    local_0[1] = f;
    local_C[0] = x;
    local_C[1] = limit;
    local_C[2] = z;
    local_0[2] = z;
    return intersect_segment_with_tree_3(game, self, context, address_of(self->f20), &local_0[0], &local_C[0], 0u, count, 0u);
}

// get_distance_along_track_2(self, point, cache; float result): the best fractional position of `point` over the polyline records of a group. cache +4 (a signed
// key) <= 0 asks cast_segment_down_to_floor(self, scratch, point) with scratch[0x30] = 0 and scratch[0x34] = -1 first (0.0f, with nothing changed, when it answers 0;
// its two words go to cache +4 and +0). The group is the record self[0x7C] + 16 * key: count = its halfword [2] and start = its halfword [4] (-1.0f when
// the range is empty). For every index k of the range the points a = self[0x60] + 40 * self[0x64][2 * k] and b = the next one (index + 1, or 0 when it
// equals the halfword self[0x3C]) are tried with locate_point_in_quad(scratch, point, a, b, a + 0xC, b + 0xC) and, when that answers 0,
// locate_point_in_quad(scratch, point, a + 0xC, b + 0xC, a + 0x18, b + 0x18); an answer gives scratch[8] (a distance): when |scratch[8]| is below the best so far
// (FLT_MAX at the start) the position is a[0x24] + (b[0x24] (+ self[0x14] when it is below a[0x24]) - a[0x24]) * scratch[0] (wrapped by subtracting
// self[0x14] when above it) and the best becomes |scratch[8]|. The result is the last position (-1.0f when nothing was found).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent
// read-only review, branch targets and delay slots included): `if (signed_of(key) <= 0) {`; `if (call_set(rt, ctx, 0x08904A04u,
// {self, frame.at(0u), p}) == 0u) {`; `key = word(rt, frame.at(0x34u));`; `if (!(signed_of(start) < signed_of(end))) {`;
// `const u32 b = (next == limit ? 0u : next * 40u) + base;`; `if (!(magnitude < best_distance)) continue;`;
// `if (next_position < first_position) next_position = next_position + total;`; `if (total < position) position = position - total;`.
GT_FUNCTION(0x08904E08u, get_distance_along_track_2, Float, (Game &game, Ptr<Object_08903350> self, Ptr<Vector3> point, Ptr<Object_08904E08_2> cache)) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_088D2D10_1, local_0, 0u);
    u32 key = cache->key;
    if (signed_of(key) <= 0) {
        local_0.f34 = 0xFFFFFFFFu;
        local_0.f30 = 0u;
        if (cast_segment_down_to_floor(game, self, &local_0, point) == 0u) {
            return 0.0f;
        }
        key = local_0.f34;
        const u32 found = local_0.f30;
        cache->key = key;
        cache->found = found;
    }
    const Ptr<Object_08903B30_cell> group = self->cells + (key << 4u);
    float position = -1.0f;
    const u32 length = static_cast<u32>(static_cast<s32>(static_cast<s16>(group->length)));
    const u32 start = static_cast<u32>(static_cast<s32>(static_cast<s16>(group->start)));
    const u32 end = start + length;
    if (!(signed_of(start) < signed_of(end))) {
        return position;
    }
    const u32 count = end - start;
    u32 index_offset = start << 1u;
    float best_distance = std::bit_cast<float>(0x7F7FFFFFu);
    for (u32 k = 0u; k != count; ++k, index_offset += 2u) {
        const Ptr<Object_08905000_3> points = self->points;
        const u32 limit = self->record_count;
        const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, index_offset + self->index_table_offset)))));
        const Ptr<Object_08905000_3> a = points + index * 40u;
        const u32 next = index + 1u;
        const Ptr<Object_08904E08_b> b = (next == limit ? 0u : next * 40u) + points;
        const Ptr<Object_08905594_2> a_middle = address_of(a->fC);
        const Ptr<Object_08904E08_b_c> b_middle = address_of(b->middle_point);
        float distance;
        if (locate_point_in_quad(game, pointer_cast<Vector3>(&local_0), pointer_cast<Object_08905000_2>(point), address_of(a->f0), address_of(b->first_point),
                          pointer_cast<Vector3>(a_middle), pointer_cast<Vector3>(b_middle)) == 0u) {
            distance = local_0.z;
            if (locate_point_in_quad(game, pointer_cast<Vector3>(&local_0), pointer_cast<Object_08905000_2>(point), a_middle, address_of(b_middle->point),
                              address_of(a->f18), address_of(b->f18)) == 0u) continue;
            distance = local_0.z;
        } else {
            distance = local_0.z;
        }
        const float magnitude = std::fabs(distance);
        if (!(magnitude < best_distance)) continue;
        const float first_position = a->track_position;
        float next_position = b->f24;
        const float total = self->period;
        if (next_position < first_position) next_position = next_position + total;
        position = first_position + hot::psp_mul(next_position - first_position, local_0.x);
        best_distance = magnitude;
        if (total < position) position = position - total;
    }
    return position;
}

// intersect_line_2(self, a1, a2, a3) -> 0 when clip_line_to_box(self + 0x20, &a, &b, a2, a3) fails, otherwise
// intersect_segment_with_tree_3(self, a1, self + 0x20, &a, &b, 0, self->+0x4C (halfword) - 1, 0); a and b sit at frame +0 and +0xC.
GT_FUNCTION(0x08905500u, intersect_line_2, Word, (Game &game, Ptr<Object_08903350> self, Ptr<Object_088D2D10_1> second, u32 third, Ptr<float> fourth)) {
    const Ptr<float> part = address_of(self->f20);
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088FB728_1, first_out, 0u);
    GT_LOCAL(Vector3, second_out, 0xCu);
    if (clip_line_to_box(game, part, &first_out, &second_out, third, fourth) == 0u) {
        return 0u;
    }
    return intersect_segment_with_tree_3(game, self, second, part, &first_out.point.x, &second_out.x, 0u, self->level_count - 1u, 0u);
}

// 0x089057C8: builds a rotation matrix at a0 from a1's yaw (+0x24), two half-word extents (+0x10/+0x14) and a scale pair
// (+0x18..+0x20); v0 ends as a0+4.
GT_FUNCTION(0x089057C8u, build_rotated_scaled_transform, Word, (Game &game, Ptr<Object_089057C8> self, Ptr<Object_089057C8_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const s32 extent_x = static_cast<s32>(source->extent_x);
    const s32 extent_y = static_cast<s32>(source->extent_y);
    self->extent_x = static_cast<u32>(extent_x);
    self->extent_y = static_cast<u32>(extent_y);
    const float radians = 0.017453292f;
    const float angle = source->angle * radians;
    compute_sine_and_cosine(game, &local_0, &local_4, angle);
    const float sine = local_0;
    const float cosine = local_4;
    const float neg_x = -source->f18;
    const float scale_y = source->scale_y;
    const float scale_z = source->scale_z;
    const float cosine_y = scale_y * cosine;
    const float sine_y = scale_y * sine;
    const float z_cosine = scale_z * cosine_y;
    const float x_sine = sine_y * neg_x;
    const float z_sine = scale_z * sine_y;
    const float x_cosine = cosine_y * neg_x;
    const float diff = x_sine - z_cosine;
    const float sum = x_cosine + z_sine;
    const float half_extent_x = static_cast<float>((extent_x / 2));
    const float half_extent_y = static_cast<float>((extent_y / 2));
    self->first_cosine_y = cosine_y;
    self->negative_sine_y = -sine_y;
    self->position_x = sum + half_extent_x;
    self->position_y = diff + half_extent_y;
    self->f24 = 0u;
    self->first_sine_y = sine_y;
    self->second_cosine_y = cosine_y;
    self->fC = 0u;
    self->f18 = 0u;
    return self + 0x4u;
}

GT_FUNCTION(0x089058D8u, Class_08CC5470_build_scaled_translated_matrix, Void, (Game &game, Ptr<Object_089058D8> source, Ptr<Vector4> offsets, Ptr<Object_089058D8_2> out)) {
    // Builds a scaled and translated 3x3 matrix (rows of three floats at a2) from a0 and a1.
    const u32 width_bits = source->width_bits;
    float scale_x = offsets->z;
    const u32 height_bits = source->height_bits;
    const float width = static_cast<float>(static_cast<s32>(width_bits));
    float scale_y = offsets->w;
    const float height = static_cast<float>(static_cast<s32>(height_bits));
    const float first = source->f4;
    scale_x = scale_x / width;
    scale_y = scale_y / height;
    out->matrix_00 = hot::psp_mul(scale_x, first);
    out->matrix_10 = hot::psp_mul(scale_x, source->f10);
    const float move_x = offsets->x;
    out->translation_x = source->translation_x + move_x;
    out->matrix_01 = hot::psp_mul(scale_y, source->f8);
    out->matrix_11 = hot::psp_mul(scale_y, source->f14);
    const float base_y = source->translation_y;
    const float move_y = offsets->y;
    out->matrix_22 = 1.0f;
    const float total = base_y + move_y;
    out->matrix_02 = 1.0f;
    out->translation_y = total;
    out->matrix_12 = 1.0f;
}

// Copies the global word at 08CE9F2C to *destination.
GT_FUNCTION(0x08905964u, func_08905964, Void, (Game &game, Ptr<u32> destination)) {
    *destination = g_playback_total;
}

// Copies the global float at 08CE9F28 to *destination.
GT_FUNCTION(0x08905974u, func_08905974, Float, (Game &game, Ptr<float> destination)) {
    const float value = g_playback_time;
    *destination = value;
    return value;
}

GT_FUNCTION(0x0890599Cu, release_video_memory, Void, (Game &game, Ptr<Object_0890599C> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0890599C> self = value;
        const u32 member = self->f0;
        if (member != 0u) {
            render::give_video_memory(game, member);
            self->f0 = 0u;
        }
    }
}

GT_FUNCTION(0x089059D4u, release_video_buffers, Void, (Game &game, Ptr<Object_089059D4> self)) {
    {
        GT_FRAME(0x10u);
        for (u32 offset = 0x58u; offset < 0x98u; offset += 0x10u) release_video_memory(game, self + offset);
    }
    release_video_memory(game, address_of(self->video_memory));
}

GT_FUNCTION(0x08905A94u, release_members_and_buffers, Void, (Game &game, Ptr<Object_089059D4> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        release_members_3(game, self->members);
    }
    if (flag != 0u) release_video_buffers(game, self);
}

GT_FUNCTION(0x089060C8u, apply_child_keyframes, Void, (Game &game, Ptr<Object_089060C8> self)) {
    {
        GT_FRAME(0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) apply_inner_keyframes(game, word(game, self + offset));
    }
    apply_inner_keyframes(game, self->inner_keyframes);
}

GT_FUNCTION(0x0890610Cu, set_up_resources_and_playback, Void, (Game &game, Ptr<Object_088853F0_1> self)) {
    if (self == 0u) return;
    {
        GT_FRAME(0x10u);
        set_up_loaded_resources(game, self);
    }
    const Ptr<Object_08AF7FF8_1> list = self->track;
    initialize_playback_state(game, list->header, list, &g_resource_playback_state, 2u);
}

GT_FUNCTION(0x08906160u, set_up_resources_and_textures, Void, (Game &game, Ptr<Object_08906160> self)) {
    u32 handle;
    {
        GT_FRAME(0x10u);
        for (const u32 offset : {4u, 8u, 0xCu, 0x10u, 0x14u, 0x18u}) set_up_resources_and_playback(game, word(game, self + offset));
        handle = self->handle;
    }
    if (handle != 0u) place_all_textures(game, handle, 0xFFFFFFFFu);
}

GT_FUNCTION(0x089061D0u, func_089061D0, Void, (Game &game, Ptr<Object_0890153C> self)) {
    set_up_resources_and_textures(game, pointer_cast<Object_08906160>(self->resource_holder.f0));
}

GT_FUNCTION(0x08906304u, evaluate_plane_at_point, Float, (Game &game, Ptr<Vector4> self, Ptr<Object_08885790_position> object)) {
    float x_term = float_at(game, object);
    float position_y = float_of(object->position_y);
    const float answer = self->x;
    float y_term = self->y;
    const float position_z = float_of(object->position_z);
    const float answer_2 = hot::psp_mul(answer, x_term);
    y_term = hot::psp_mul(y_term, position_y);
    x_term = self->z;
    position_y = self->w;
    const float answer_3 = answer_2 + y_term;
    x_term = hot::psp_mul(x_term, position_z);
    const float answer_4 = answer_3 + x_term;
    return answer_4 + position_y;
}

GT_FUNCTION(0x0890633Cu, func_0890633C, Void, (Game &)) {
}

GT_FUNCTION(0x08906344u, func_08906344, Void, (Game &)) {
}

GT_FUNCTION(0x0890634Cu, func_0890634C, Void, (Game &game, u32 value)) {
    g_08CE9F3C = value;
}

GT_FUNCTION(0x08906358u, func_08906358, Void, (Game &)) {
}

GT_FUNCTION(0x08906360u, func_08906360, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08906368u, func_08906368, Void, (Game &)) {
}

GT_FUNCTION(0x08906370u, func_08906370, Word, (Game &)) {
    return 0u;
}

// func_0890638C(this, x): stores x at +0x154 of *this.
GT_FUNCTION(0x0890638Cu, func_0890638C, Void, (Game &game, Ptr<Object_08906378> self, float value)) {
    const Ptr<Object_0890638C_object> object = self->f0;
    object->f154 = std::bit_cast<u32>(value);
}

// func_08906398(holder) -> the byte at +0x158 of the object it points to.
GT_FUNCTION(0x08906398u, func_08906398, Word, (Game &game, Ptr<Object_08906378> self)) {
    return self->f0->f158;
}

// 0x089063A8: reads the 48-byte entry entry_index of table's table at +0x30 and tests its halfword at +0x2E: for a1 == 2 returns 1 when
// bit 2 (0x4) is clear, for a1 == 1 when bit 3 (0x8) is clear, and 1 for any other a1 (leaf, no calls).
GT_FUNCTION(0x089063A8u, is_entry_allowed_for_kind, Word, (Game &game, Ptr<Object_088853F0_1> table, u32 kind, u32 entry_index)) {
    const Ptr<Object_089063A8_entry> entry = table->entries + ((entry_index << 6) - (entry_index << 4));
    if (kind == 2u) {
        return (entry->kind_flags & 0x4u) == 0u ? 1u : 0u;
    } else if (kind == 1u) {
        return (entry->kind_flags & 0x8u) == 0u ? 1u : 0u;
    } else {
        return 1u;
    }
}

// apply_keyframes_if_ready(this): when func_08906398(this) holds, apply_child_keyframes on the word at +0x48 of the object
// at +0x14 of *this.
GT_FUNCTION(0x08906498u, apply_keyframes_if_ready, Void, (Game &game, Ptr<Object_08906378> self)) {
    u32 holds;
    {
        GT_FRAME(0x10u);
        holds = func_08906398(game, self);
    }
    if (holds == 0u) return;
    const Ptr<Object_0890638C_object> object = self->f0;
    const Ptr<Object_08906498_inner> inner = object->inner;
    apply_child_keyframes(game, inner->child_keyframes);
}

// Fills `record` from the state self[0] and submits its parts to record[4] / record[0xC]; returns 0 if 0x08906398(self) fails or record[4]
// is null, else 1.
// Arguments: self, record, (unused), object with a virtual at +0x5C, fields, and a flag byte for the second field.
GT_FUNCTION(0x089064D8u, submit_record_parts, Word, (Game &game, Ptr<Object_089064D8> self, Ptr<Object_088FC45C_1> record, u32, u32 object, u32 fields, u32 flag)) {
    flag &= 0xFFu;
    GT_FRAME(0x20u);
    if (func_08906398(game, pointer_cast<Object_08906378>(self)) == 0u || record->first_child == 0u) return 0u;
    forward_argument_to_children(game, record, fields + 8u);
    if (flag != 0u) func_08909998(game, record, fields + 4u);
    record->f1C = self->f0->f13C;
    record->f20 = self->f0->f14C;

    const Ptr<Object_089064D8_base> base = self->f0;
    const u32 answer = call_virtual(game, object, 0x5Cu, {object}).v0;
    const Ptr<Object_08905AE4_holder> table = self->f0->sprites->holder;
    const u32 inverted = bit_field(answer, 7, 1) ^ 1u;
    const u32 made = func_08BD2D74(game, inverted, table->f28, table->f38);
    reset_record_for_new_key(game, address_of(base->record), made);
    func_08AF1DC8(game, record->first_child, base + 0x1Cu, 0x189u);

    Ptr<Object_089064D8_base> state = self->f0;
    if (state->f68 != 0u) {
        func_08AF1DC8(game, record->first_child, state + 0x64u, 0x60000u);
        state = self->f0;
    }
    if (state->f84 != 0u) {
        func_08AF1DC8(game, record->first_child, state + 0x80u, 0x20u);
        state = self->f0;
    }
    set_up_sprites(game, state->sprites);
    state = self->f0;
    if (state->fE8 != 0u) {
        func_08AF1DC8(game, record->last_child, state + 0xE4u, 8u);
        state = self->f0;
    }
    if (state->fCC != 0u) {
        func_08AF1DC8(game, record->last_child, state + 0xC8u, 0x20u);
    }
    return 1u;
}

// get_second_list_value_at with other constants:
GT_FUNCTION(0x08907654u, get_first_list_value_at, Word, (Game &game, Ptr<Object_08907654> self, u32 index)) {
    u32 result = 0u;
    if (self == __builtin_bswap32(self->self_reference)) {
        const bool in_range = static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(self->count));
        if (in_range) {
            const Ptr<Object_08907654_entry> entry = __builtin_bswap32(self->entries) + (index << 5);
            result = __builtin_bswap32(entry->f4);
        }
    }
    return result;
}

// Lookup in a self-referencing table with byte-swapped fields: when word(self + 4) is self and a1 < word(self + 0x18), returns
// the byte-swapped word at +4 of entry a1 (32 bytes each, from word(self + 0x1C)); otherwise 0. v0 and v1 hold the result.
GT_FUNCTION(0x089076F0u, get_second_list_value_at, Word, (Game &game, Ptr<Object_08907694> self, u32 index)) {
    u32 result = 0u;
    if (self == __builtin_bswap32(self->header_offset)) {
        const bool in_range = static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(self->second_list_count));
        if (in_range) {
            const Ptr<Object_089076F0_entry> entry = __builtin_bswap32(self->second_list_pointer) + (index << 5);
            result = __builtin_bswap32(entry->f4);
        }
    }
    return result;
}

// 0x08907910 (a0 = a table of 0x10-byte rows with its count in word +0, f12 = a float; f0 = the interpolated float): the row pair is chosen from the count and
// the float. Below 2 rows the single row is 0 with its neighbour -1 (count 1) or 2 with 0 (0 rows). Otherwise the floats at base +0x14, +0x24, +0x34, … are
// searched for the first above f12: the found step i gives rows i (at base + (i << 4)) and i - 1 (at base + ((2 i) << 3)), and a float below all of them gives
// the last pair (count - 1, count - 2). The two rows' +4 words are the span's ends: the difference, 1.0 when it is zero, plus the two rows' +8 and +0xC words
// and the +0x10 word of the first feed a cubic (the -2.0 and 3.0 coefficients), added to the second row's +8 word times the span.
GT_FUNCTION(0x08907910u, interpolate_cubic_by_key, Float, (Game &game, Ptr<Object_08907910> base, float value)) {
    const u32 count = base->count;
    u32 low_index;
    u32 high_index;
    if (static_cast<s32>(count) < 2) {
        if (count == 1u) {
            low_index = 0u;
            high_index = 0xFFFFFFFFu;
        } else {
            low_index = 2u;
            high_index = 0u;
        }
    } else {
        u32 position = count - 1u;
        Ptr<Object_08907910_cursor> cursor = address_of(base->f14);
        for (u32 step = 1u; step < count; ++step) {
            if (value < cursor->f0) {
                position = step;
                break;
            }
            ++cursor;
        }
        low_index = position << 1u;
        high_index = position - 1u;
    }
    const u32 low = base + (low_index << 3u);
    const float high_begin = base->f4[high_index].f0;
    const float low_begin = float_at(game, low + 0x4u);
    float span = low_begin - high_begin;
    if (span == 0.0f) span = 1.0f;
    const float high_start = base->f4[high_index].f4;
    const float low_start = float_at(game, low + 0x8u);
    const float offset = value - high_begin;
    const float control = base->f4[high_index].fC;
    const float slope = low_start - high_start;
    const float low_end = float_at(game, low + 0xCu);
    const float t = offset / span;
    const float slope_t = slope / span;
    const float doubled = hot::psp_mul(control, -2.0f);
    const float sum = control + low_end;
    const float doubled_t = doubled - low_end;
    const float scaled = hot::psp_mul(slope_t, -2.0f);
    const float triple = hot::psp_mul(slope_t, 3.0f);
    const float a = sum + scaled;
    const float b = doubled_t + triple;
    const float c = hot::psp_mul(t, a);
    const float d = b + c;
    const float e = hot::psp_mul(t, d);
    const float f = control + e;
    const float g = hot::psp_mul(t, f);
    return high_start + hot::psp_mul(span, g);
}

// interpolate_by_key(this, bool on): interpolate_cubic_by_key when on, interpolate_linear_by_key otherwise.
GT_FUNCTION(0x08907A44u, interpolate_by_key, Float, (Game &game, u32 object, u32 on_flag, float f0_given)) {
    const u32 is_on = on_flag & 0xFFu;
    return call_address(game, is_on != 0u ? 0x08907910u : 0x08907874u, {object, is_on}, {f0_given}).f0;
}

// count_inner_steps(this): the whole number of rows between two floats: a = trunc(this[6] / this[5]), b = trunc(this[9][1] / this[5]) (this[9] is the pointer at
// +0x24); v0 = max(a - b - 1, 1).
// Branches the routes do not take (checked against the asm by hand): the `max` answering 1 (a difference below 2); the compared cases always answer the
// difference.
GT_FUNCTION(0x08907AA0u, count_inner_steps, Word, (Game &game, Ptr<Object_08907AA0> self)) {
    const Ptr<Object_08918D88_2> other = self->entries;
    const float row_size = self->row_size, end = self->end;
    const float start = other->start_time;
    const float end_rows = end / row_size, start_rows = start / row_size;
    const s32 end_row = static_cast<s32>(truncated_word(end_rows));
    const s32 start_row = static_cast<s32>(truncated_word(start_rows));
    const s32 rows = end_row - start_row - 1;
    return static_cast<u32>(rows > 1 ? rows : 1);
}

// Binary search over 124-byte records by their float key: index of the last one not above x, or -1.
GT_FUNCTION(0x08907B3Cu, find_record_index_by_key, Word, (Game &game, Ptr<Object_08907A60> self, float x)) {
    const Ptr<Object_08907A60_origin> records = self->records;
    if (x < records->begin) return 0xFFFFFFFFu;
    s32 high = static_cast<s32>(self->record_count);
    if (high <= 0) return 0xFFFFFFFFu;
    s32 low = 0;
    do {
        const s32 middle = static_cast<s32>(static_cast<u32>(high) + static_cast<u32>(low)) >> 1;
        const Ptr<Object_08907B3C_record> record = (static_cast<u32>(middle) << 7) - (static_cast<u32>(middle) << 2) + records;
        if (x < record->key) high = middle;
        else low = middle + 1;
    } while (low < high);
    return static_cast<u32>(low - 1);
}

// Last key below the time of a frame, -1 when none.
GT_FUNCTION(0x08907CB4u, find_key_index_before_frame, Word, (Game &game, Ptr<Object_08907CB4> self, u32 a1, float offset)) {
    const float step = static_cast<float>(static_cast<s32>(a1));
    const u32 count = self->count;
    const float limit = hot::psp_mul(step, self->step_scale) + offset;
    s32 index = static_cast<s32>(count - 1u);
    if (index >= 0) {
        const Ptr<float> keys = self->keys;
        while (index >= 0 && !(keys[index] < limit)) --index;
    } else {
        index = -1;
    }
    return static_cast<u32>(index);
}

// An element of the word array, -1 when out of range or absent.
GT_FUNCTION(0x08907D30u, get_word_at_index, Word, (Game &game, Ptr<Object_08907D30> self, s32 index)) {
    u32 value = 0xFFFFFFFFu;
    if (index < static_cast<s32>(self->count)) {
        const Ptr<u32> items = self->items;
        if (items != 0u) value = items[index];
    }
    return value;
}

GT_FUNCTION(0x08907D5Cu, func_08907D5C, Word, (Game &game, Ptr<Object_08907D5C> self)) {
    return self->f2C;
}

GT_FUNCTION(0x08907D64u, func_08907D64, Word, (Game &)) {
    return 0u;
}

// Grid walk: from the cell that find_entry_index_by_key picks for the start key, walks the cells backward and then forward, and stores in `results`
// (at most `limit`) the pointers to those whose range f10..f14 holds the key. The key shifts by `period` when a walk wraps. Returns the number stored.
GT_FUNCTION(0x08907E44u, collect_cells_containing_key, Word, (Game &game, Ptr<Object_08907D5C> self, Ptr<u32> results, u32 limit, u32 first, float start_key, float max_reach, float period)) {
    GT_FRAME(0x30u);

    float ahead_key = start_key;

    const u32 base_result = func_08907D64(game);
    const u32 span_result = func_08907D5C(game, self);
    const u32 start_result = find_entry_index_by_key(game, self, first, start_key);
    u32 ahead_step = start_result;

    // how far behind the first cell the backward walk goes: a quarter of the period, at most `max_reach`
    float reach = hot::psp_mul(period, 0.25f);
    if (!(reach <= max_reach)) reach = max_reach;
    u32 count = 0;
    if (signed_of(ahead_step) < 0) {
        return 0u;
    }
    Ptr<Object_08907D6C_table> table = self->table;
    u32 ahead_index = base_result + ahead_step;
    u32 behind_index = ahead_index;
    u32 behind_step = ahead_step;
    Ptr<u32> output = results;
    float origin = float_at(game, table + ((behind_index << 6) - (behind_index << 4)) + 0x10u);
    float behind_key = ahead_key;

    for (;;) {
        {
            const Ptr<Object_08907E44_cell> cell = table + ((behind_index << 6) - (behind_index << 4));
            const float cell_start = cell->f10;
            behind_step -= 1u;
            if ((origin - cell_start) < reach && signed_of(count) < signed_of(limit)) {
                if (signed_of(behind_step) < 0) {
                    origin = origin + period;
                    behind_key = behind_key + period;
                    behind_step += span_result;
                }
                behind_index = behind_step + base_result;
                const Ptr<Object_08907E44_cell2> previous = table + ((behind_index << 6) - (behind_index << 4));
                if (previous->f10 <= behind_key) {
                    if (behind_key < previous->end_key) {
                        *output = previous;
                        count += 1u;
                        ++output;
                        table = self->table;
                    }
                }
                continue;
            }
        }
        for (;;) {
            const Ptr<Object_08907E44_cell_v2> cell = table + ((ahead_index << 6) - (ahead_index << 4));
            const float cell_start = cell->f10;
            ahead_step += 1u;
            const bool more = signed_of(ahead_step) < signed_of(span_result);
            ahead_index = base_result + ahead_step;
            if (!(cell_start <= ahead_key)) {
                return count;
            }
            if (!(signed_of(count) < signed_of(limit))) {
                return count;
            }
            if (ahead_key < cell->f14) {
                results[count] = cell;
                count += 1u;
                table = self->table;
            }
            if (!more) {
                ahead_key = ahead_key - period;
                ahead_step -= span_result;
                ahead_index = base_result + ahead_step;
            }
        }
    }
}

} // namespace gt::game
