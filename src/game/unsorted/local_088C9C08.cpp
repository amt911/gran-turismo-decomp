// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/transforms.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_words(Game &game, u32 to, u32 from, u32 words) {
    for (u32 index = 0u; index != words; ++index) put(game, to + 4u * index, word(game, from + 4u * index));
}

u32 float_to_u32(float value) {
    if (value >= 2147483648.0f) return static_cast<u32>(gt::trunc_word(value - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}

u32 pack_alpha(float value) {
    const u32 index = float_to_u32(value);
    return index < 0x100u ? ((index << 24u) | 0x00FFFFFFu) : 0xFFFFFFFFu;
}

} // namespace

// 0x088C9C08 (a0 = this, a1 = the argument handed on): the sprite-batch builder its sibling 0x088C9F48 calls. With
// word(this + 0x28) rows it runs, 0x3F0 bytes per row and two passes of 20 records of 0x18 bytes per row (the blocks at
// this + 0xAB0 + 24*index + pass*0x1F8 + row*0x3F0): each record's four 0x18-byte corner vectors (offset +0xC of the
// record and of the next one, plus the two records themselves) are read into the frame by 0x088C98F0, run through
// 0x08B5A7F0, and the four vertices (0x18 bytes each: 0, 0.0f, the colour, the three floats) are written into a
// 0x60-byte object from 0x08B550E0(0x60). The colour is 0xFFFFFFFF and the two "alpha" fields are 204.0f, except the
// first record's first alpha (0.0f) and the last record's others (0.0f, which keeps the sibling colour); then
// 0x08B569A0(the third vertex), 0x08B56510, 0x08B555F8(object), 0x08B556A0(0, 0, 0x103, 0, 3, 0x103),
// 0x08B55588(4, 4) and 0x08B56940 run per record. v0 = word(this + 0x28) when it is not positive (0 at the end).
// The four-byte colour field of a vertex is (alpha << 24) | 0xFFFFFF for an alpha under 0x100, else 0xFFFFFFFF; the
// second pair ORs (alpha << 24) or 0x00FF0000 into the colour already built.
GT_FUNCTION(0x088C9C08u, draw_quad_rows, Void, (Game &game, Ptr<Object_088C9918> self, u32 argument_value)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_088C98F0_1, local_10, 0x10u);
    GT_LOCAL(Object_088C98F0_1, local_20, 0x20u);
    GT_LOCAL(Object_088C98F0_1, local_30, 0x30u);
    get_active_object_vector(game, argument_value);
    render::select_matrices(game, 0u);
    const s32 rows = signed_of(self->row_count);
    if (rows <= 0) {
        return;
    }
    const float one = 1.0f;
    u32 row_offset = 0u;  // sp + 0x48
    for (s32 row = 0; row < rows; ++row) {
        u32 pass = 0u;        // sp + 0x40
        u32 block = 0u;       // fp
        do {
            for (u32 index = 0u; index != 20u; ++index) {
                const Ptr<Object_088C9C08_record> record = self + 0xAB0u + 24u * index + block + row_offset;
                const Ptr<Object_088C9C08_next_record> next_record = self + 0xAB0u + 24u * (index + 1u) + block + row_offset;
                const float first_alpha = index == 0u ? 0.0f : 204.0f;
                const Ptr<Object_088C7948_out> object = render::take_vertices(game, 0x60u);
                const u32 colour = pack_alpha(first_alpha);
                copy_vector_as_point_2(game, address_of(record->fC), frame.at(0x00u));
                copy_vector_as_point_2(game, address_of(record->f0), &local_10);
                copy_vector_as_point_2(game, address_of(next_record->f0), &local_20);
                copy_vector_as_point_2(game, address_of(next_record->fC), &local_30);
                for (u32 corner = 0u; corner != 4u; ++corner)
                    render::transform_vector(game, frame.at(0x10u * corner), frame.at(0x10u * corner));
                object->first_u = 0.0f;
                object->first_v = 0.0f;
                object->first_colour = colour;
                object->first_x = word(game, frame.at(0x00u));
                object->first_y = word(game, frame.at(0x04u));
                object->first_z = word(game, frame.at(0x08u));
                object->second_u = one;
                object->second_v = 0.0f;
                object->second_colour = colour;
                object->second_x = local_10.x_component;
                object->second_y = local_10.y_component;
                object->second_z = local_10.z_component;
                const float second_alpha = index == 19u ? 0.0f : 204.0f;
                const u32 second = float_to_u32(second_alpha);
                const u32 second_colour = (second < 0x100u ? (second << 24u) : 0x00FF0000u) | colour;
                object->third_u = 0.0f;
                object->third_v = one;
                object->third_colour = second_colour;
                object->third_x = local_30.x_component;
                object->third_y = local_30.y_component;
                object->third_z = local_30.z_component;
                object->fourth_u = one;
                object->fourth_v = one;
                object->fourth_colour = second_colour;
                object->fourth_x = local_20.x_component;
                object->fourth_y = local_20.y_component;
                object->fourth_z = local_20.z_component;
                render::push_matrix(game);
                render::load_identity(game);
                render::set_vertices(game, object);
                render::set_vertex_format(game, 0u, 0u, 0x103u, 0u, 3u, 0x103u);
                render::draw_vertices(game, 4u, 4u);
                render::pop_matrix(game);
            }
            ++pass;
            block += 0x1F8u;
        } while (pass != 2u);
        row_offset += 0x3F0u;
    }
}

// 0x08C4C0A0 (a0 = vector, a1 = position, a2 = count, a3 = value): the same fill-insert for 112-byte elements
// (0xB6DB6DB7 after an arithmetic >> 4, so element = 0x70). Same shape as fill_insert_records_2: room path (the value to the
// frame temporary at +0xC, copy_112_byte_records constructing the last `count` elements past the end, the backwards element
// copy, fill_112_byte_record_range filling) or the tail path (fill_112_byte_records, copy_112_byte_records_2, fill_112_byte_record_range), and the full path
// (gt_libc_malloc allocation with throw_length_error(0x08CB4AFC) beyond 0x2492492, copy_112_byte_records_3 prefix and tail,
// fill_112_byte_records_2 copies, func_08C498B4 destruction, gt_libc_free free). v0 = block + bytes on the full path, the last
// call's answer otherwise, and the caller's own v0 when count is 0.
GT_FUNCTION(0x08C4C0A0u, insert_112_byte_copies, Void, (Game &game, Ptr<Object_08B05DC4> vector, Ptr<Object_08C4B078> position, u32 count, u32 value)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(u32, local_8, 8u);
    put(game, frame.at(0x80u), count);
    if (count == 0u) return;
    constexpr u32 kElement = 0x70u;              // 112 bytes
    constexpr u32 kInverseSeven = 0xB6DB6DB7u;   // / 7 after an arithmetic >> 4, i.e. / 112 bytes
    const u32 end = vector->end;
    const u32 spare = static_cast<u32>(signed_of(vector->capacity - end) >> 4) * kInverseSeven;
    if (spare < count) {
        const u32 begin = vector->begin;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 4) * kInverseSeven;
        local_8 = size;
        if (0x2492492u - size < count) throw_length_error(game, text_08CB4AFC);
        const u32 grow = count < size ? size : count;  // _M_check_len's max(size, count)
        const u32 length = size + grow;
        u32 bytes = 0u;
        u32 block = 0u;
        u32 front = begin;
        if (length < size) {
            bytes = 0xFFFFFFE0u;
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
            front = vector->begin;
        } else if (length != 0u) {
            bytes = (length << 7) - (length << 4);  // 112 * length
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
            front = vector->begin;
        }
        const u32 prefix_end = copy_112_byte_records_3(game, front, position, block);
        fill_112_byte_records_2(game, prefix_end, count, value);
        const u32 new_end =
            copy_112_byte_records_3(game, position, vector->end, prefix_end + count * kElement);
        func_08C498B4(game, vector->begin, vector->end);
        const u32 old = vector->begin;
        if (old != 0u) gt_libc_free(game, old);
        vector->capacity = block + bytes;
        vector->end = new_end;
        vector->begin = block;
        return;
    }
    const u32 temporary = frame.at(0xCu);
    copy_words(game, temporary, value, 28u);
    const u32 after_units = static_cast<u32>(signed_of(end - position) >> 4);
    const u32 after = after_units * kInverseSeven;
    if (count < after) {
        copy_112_byte_records(game, end - count * kElement, end, end);
        const u32 source_end = end - count * kElement;
        const u32 moved = static_cast<u32>(signed_of(source_end - position) >> 4) * kInverseSeven;
        vector->end += count * kElement;
        if (signed_of(moved) > 0) {
            u32 from = source_end;
            u32 to = end;
            for (u32 index = 0u; index != moved; ++index) {
                from -= kElement;
                to -= kElement;
                copy_words(game, to, from, 28u);
            }
        }
         // the fill leaves v0 alone for an empty range
        fill_112_byte_record_range(game, position, position + count * kElement, temporary);
        return;
    }
    fill_112_byte_records(game, end, count - after, temporary);
    vector->end += (count - after) * kElement;
    copy_112_byte_records_2(game, position, end, vector->end);
    vector->end += (after_units << 4);
    fill_112_byte_record_range(game, position, end, temporary);
}

} // namespace gt::game
