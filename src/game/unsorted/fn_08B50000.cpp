// Functions from 08B50000 on, in address order.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// The float of a 2x2 table picked by the parity of the two (incremented) indices.
GT_FUNCTION(0x08B503ACu, get_value_by_parity, Float, (Game &game, Ptr<float> table, u32 index_a, u32 index_b)) {
    const s32 column = static_cast<s32>(index_a + 1u);
    const s32 row = static_cast<s32>(index_b + 1u);
    const s32 index = (row % 2) * 2 + column % 2;
    return table[index];
}

// Writes an orthographic projection matrix for the box (f12, f13) x (f14, f15) x (f16, f17).
GT_FUNCTION(0x08B50424u, build_ortho_matrix, Void,
            (Game &game, Ptr<Object_08B50424> out, float right, float left, float top, float bottom, float far_z, float near_z)) {
    const float width = 1.0f / (right - left);
    const float height = 1.0f / (top - bottom);
    const float depth = 1.0f / (far_z - near_z);
    out->f3C = 1.0f;
    out->f10 = 0u;
    out->f20 = 0u;
    out->f4 = 0u;
    out->f24 = 0u;
    out->f8 = 0u;
    out->f18 = 0u;
    out->f30 = hot::psp_mul(width, right + left);
    out->f0 = hot::psp_mul(width, -2.0f);
    out->f14 = hot::psp_mul(height, -2.0f);
    out->f34 = hot::psp_mul(height, top + bottom);
    out->f28 = depth + depth;
    out->f38 = hot::psp_mul(depth, far_z + near_z);
    out->fC = 0u;
    out->f1C = 0u;
    out->f2C = 0u;
}

// Passes eight floats of the object, and one more on the stack, to 0x08B513B0.
GT_FUNCTION(0x08B504B4u, compute_determinant, Float, (Game &game, Ptr<Object_08B504B4> self)) {
    const float ninth = self->ninth_element;
    const float first = self->first_element, second = self->second_element, third = self->third_element, fourth = self->fourth_element;
    const float fifth = self->fifth_element, sixth = self->f14, seventh = self->seventh_element, eighth = self->eighth_element;
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0x0u), ninth);
    return compute_3x3_determinant(game, first, second, third, fourth, fifth, sixth, seventh, eighth);
}

// Gathers the wrapped 3x3 neighbourhood of a 4x4 float matrix (row i, column j) and returns the callee's measure of it.
GT_FUNCTION(0x08B504F4u, compute_minor_determinant, Float, (Game &game, Ptr<u32> matrix, u32 row, u32 column)) {
    Frame frame(game, 0x40u);
    const u32 row1 = static_cast<u32>(static_cast<s32>(row + 1u) % 4);
    const u32 row2 = static_cast<u32>(static_cast<s32>(row + 2u) % 4);
    const u32 row3 = static_cast<u32>(static_cast<s32>(row + 3u) % 4);
    const u32 column1 = static_cast<u32>(static_cast<s32>(column + 1u) % 4) * 4u;  // where that column starts
    const u32 column2 = static_cast<u32>(static_cast<s32>(column + 2u) % 4) * 4u;
    const u32 column3 = static_cast<u32>(static_cast<s32>(column + 3u) % 4) * 4u;
    const u32 column2_row1 = matrix[row1 + column2];
    const u32 column3_row1 = matrix[row1 + column3];
    const u32 column1_row2 = matrix[column1 + row2];
    const u32 column2_row2 = matrix[column2 + row2];
    const u32 column3_row2 = matrix[column3 + row2];
    const u32 column1_row3 = matrix[column1 + row3];
    const u32 column2_row3 = matrix[column2 + row3];
    const u32 column3_row3 = matrix[column3 + row3];
    const u32 column1_row1 = matrix[row1 + column1];
    put(game, frame.at(0xCu), column2_row1);
    put(game, frame.at(0x0u), column1_row1);
    put(game, frame.at(0x18u), column3_row1);
    put(game, frame.at(0x4u), column1_row2);
    put(game, frame.at(0x10u), column2_row2);
    put(game, frame.at(0x1Cu), column3_row2);
    put(game, frame.at(0x8u), column1_row3);
    put(game, frame.at(0x14u), column2_row3);
    put(game, frame.at(0x20u), column3_row3);
    return compute_determinant(game, frame.at(0x0u));
}

// Passes a 4x4 matrix by value.
GT_FUNCTION(0x08B50698u, compute_determinant_4x4, Float, (Game &game, Ptr<float> matrix)) {
    float values[16];
    for (u32 i = 0u; i < 16u; ++i) values[i] = matrix[i];
    Frame frame(game, 0x30u);
    for (u32 i = 0u; i < 8u; ++i) put_float(game, frame.at(i * 4u), values[8u + i]);
    const float result = compute_4x4_determinant(game, values[0], values[1], values[2], values[3], values[4], values[5], values[6], values[7]);
    return result;
}

// Orthographic projection matrix.
GT_FUNCTION(0x08B50710u, build_frustum_matrix, Void,
            (Game &game, Ptr<Object_08B50710> out, float left, float right, float bottom, float top, float near_plane, float far_plane)) {
    const float inverse_depth = 1.0f / (far_plane - near_plane);
    const float inverse_width = 1.0f / (right - left);
    const float inverse_height = 1.0f / (top - bottom);
    const float depth_offset = hot::psp_mul(near_plane, hot::psp_mul(far_plane, -2.0f));
    const float depth_sum = -(near_plane + far_plane);
    const float doubled_near = near_plane + near_plane;
    out->f2C = -1.0f;
    for (const u32 offset : {0x3Cu, 0x10u, 0x30u, 0x4u, 0x34u}) put(game, out + offset, 0u);
    out->f20 = hot::psp_mul(inverse_width, left + right);
    out->f0 = hot::psp_mul(inverse_width, doubled_near);
    out->f14 = hot::psp_mul(inverse_height, doubled_near);
    out->f24 = hot::psp_mul(inverse_height, bottom + top);
    out->f28 = hot::psp_mul(inverse_depth, depth_sum);
    out->f38 = hot::psp_mul(inverse_depth, depth_offset);
    for (const u32 offset : {0x8u, 0x18u, 0xCu, 0x1Cu}) put(game, out + offset, 0u);
}

GT_FUNCTION(0x08B507B8u, func_08B507B8, Void, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    func_08B50D70(game, self);
}

GT_FUNCTION(0x08B507C0u, func_08B507C0, Void, (Game &game, Ptr<Object_0886CBE8_1> self, Ptr<float> source)) {
    set_inverse_4x4(game, self, source);
}

GT_FUNCTION(0x08B507C8u, func_08B507C8, Float, (Game &game, Ptr<Vector4> self)) {
    return func_08B50C18(game, self);
}

GT_FUNCTION(0x08B507D0u, func_08B507D0, Float, (Game &game, Ptr<Vector4> self, Ptr<Vector4> source)) {
    return set_inverse_2x2(game, self, source);
}

GT_FUNCTION(0x08B507D8u, func_08B507D8, Void, (Game &game, Ptr<Object_08B507D8> self)) {
    func_08B50C84(game, self);
}

GT_FUNCTION(0x08B507E0u, func_08B507E0, Void, (Game &game, Ptr<Object_08B507D8> self, Ptr<Object_08B507D8> source)) {
    set_inverse_3x3(game, self, source);
}

// Loads the four floats of a0 and goes on in 08B513A0.
GT_FUNCTION(0x08B507E8u, func_08B507E8, Float, (Game &game, Ptr<Vector4> vector)) {
    const float vector_w = vector->w;
    const float vector_x = vector->x;
    const float vector_y = vector->y;
    const float vector_z = vector->z;
    return func_08B513A0(game, vector_x, vector_y, vector_z, vector_w);
}

GT_FUNCTION(0x08B50938u, func_08B50938, Void, (Game &game, Ptr<Object_08B50938> source, Ptr<float> out3, Ptr<float> out1, Ptr<float> out2)) {
    get_euler_xyz_from_mat4(game, source, out3, out1, out2);
}

GT_FUNCTION(0x08B50940u, solve_linear_system_4x4_2, Word, (Game &game, u32 matrix, Ptr<float> out, Ptr<float> rhs)) {
    GT_FRAME(0x10u);
    return solve_linear_system_4x4(game, matrix, out, rhs);
}

GT_FUNCTION(0x08B5095Cu, solve_linear_system_3x3_2, Word, (Game &game, Ptr<float> matrix, u32 answer, Ptr<float> rhs)) {
    GT_FRAME(0x10u);
    return solve_linear_system_3x3(game, matrix, answer, rhs);
}

// passes its arguments on to 08C5355C
GT_FUNCTION(0x08B50978u, solve_linear_system_2x2_2, Word, (Game &game, Ptr<Vector4> matrix, u32 answer, Ptr<Object_08B50978_2> rhs)) {
    GT_FRAME(0x10u);
    return solve_linear_system_2x2(game, matrix, answer, rhs);
}

// passes its arguments on to 08C52718
GT_FUNCTION(0x08B50994u, func_08B50994, Void, (Game &game, Ptr<Object_08B4F548_1> record, Ptr<float> zero_out, Ptr<float> angle_out, Ptr<float> other_out)) {
    get_euler_zyx_from_mat3(game, record, zero_out, angle_out, other_out);
}

// passes its arguments on to 08C52670
GT_FUNCTION(0x08B5099Cu, func_08B5099C, Void, (Game &game, Ptr<Object_08B4F548_1> record, Ptr<float> first_out, Ptr<float> second_out, Ptr<float> magnitude_out)) {
    get_euler_yzx_from_mat3(game, record, first_out, second_out, magnitude_out);
}

// passes its arguments on to 08C5380C
GT_FUNCTION(0x08B509A4u, func_08B509A4, Void, (Game &game, Ptr<Object_08B509A4> self, Ptr<float> first_out, Ptr<float> second_out, Ptr<float> third_out)) {
    get_euler_zxy_from_mat3(game, self, first_out, second_out, third_out);
}

// passes its arguments on to 08C538B4
GT_FUNCTION(0x08B509ACu, func_08B509AC, Void, (Game &game, Ptr<Object_08B509AC> self, Ptr<float> third_out, Ptr<float> second_out, Ptr<float> first_out)) {
    get_euler_xzy_from_mat3(game, self, third_out, second_out, first_out);
}

// passes its arguments on to 08C5395C
GT_FUNCTION(0x08B509B4u, func_08B509B4, Void, (Game &game, Ptr<Object_08B509B4> self, Ptr<float> first_out, Ptr<float> third_out, Ptr<float> second_out)) {
    get_euler_yxz_from_mat3(game, self, first_out, third_out, second_out);
}

// passes its arguments on to 08C53A04
GT_FUNCTION(0x08B509BCu, func_08B509BC, Void, (Game &game, Ptr<Object_08B509BC> params, Ptr<float> out_final, Ptr<float> out_first, Ptr<float> out_zeroed)) {
    get_euler_xyz_from_mat3(game, params, out_final, out_first, out_zeroed);
}

// passes its arguments on to 08C52868
GT_FUNCTION(0x08B509C4u, func_08B509C4, Void, (Game &game, Ptr<Object_08B4F8C4_1> matrix, Ptr<float> out_b, Ptr<float> out_a, Ptr<float> out_c)) {
    get_euler_zyx_from_mat4(game, matrix, out_b, out_a, out_c);
}

// passes its arguments on to 08C527C0
GT_FUNCTION(0x08B509CCu, func_08B509CC, Void, (Game &game, Ptr<Object_08B4F8C4_1> matrix, Ptr<float> out_b, Ptr<float> out_c, Ptr<float> out_a)) {
    get_euler_yzx_from_mat4(game, matrix, out_b, out_c, out_a);
}

// passes its arguments on to 08C53AAC
GT_FUNCTION(0x08B509D4u, func_08B509D4, Void, (Game &game, Ptr<Object_08B509D4> params, Ptr<float> out_first, Ptr<float> out_second, Ptr<float> out_final)) {
    get_euler_zxy_from_mat4(game, params, out_first, out_second, out_final);
}

// passes its arguments on to 08C53B54
GT_FUNCTION(0x08B509DCu, func_08B509DC, Void, (Game &game, Ptr<Object_08B509DC> params, Ptr<float> out_final, Ptr<float> out_second, Ptr<float> out_first)) {
    get_euler_xzy_from_mat4(game, params, out_final, out_second, out_first);
}

// passes its arguments on to 08C53BFC
GT_FUNCTION(0x08B509E4u, func_08B509E4, Void, (Game &game, Ptr<Object_08B509E4> params, Ptr<float> out_first, Ptr<float> out_final, Ptr<float> out_second)) {
    get_euler_yxz_from_mat4(game, params, out_first, out_final, out_second);
}

// Orthographic-style projection matrix with its own scale for the diagonal.
GT_FUNCTION(0x08B50B50u, build_scaled_frustum_matrix, Void,
            (Game &game, Ptr<Object_08B50B50> out, float left, float right, float bottom, float top, float near_plane, float far_plane, float scale)) {
    const float inverse_depth = 1.0f / (far_plane - near_plane);
    const float inverse_width = 1.0f / (right - left);
    const float inverse_height = 1.0f / (top - bottom);
    const float depth_offset = hot::psp_mul(near_plane, hot::psp_mul(far_plane, -2.0f));
    const float depth_sum = -(near_plane + far_plane);
    const float doubled_scale = scale + scale;
    out->f2C = -1.0f;
    for (const u32 offset : {0x3Cu, 0x10u, 0x30u, 0x4u, 0x34u}) put(game, out + offset, 0u);
    out->f20 = hot::psp_mul(inverse_width, left + right);
    out->f0 = hot::psp_mul(inverse_width, doubled_scale);
    out->f14 = hot::psp_mul(inverse_height, doubled_scale);
    out->f24 = hot::psp_mul(inverse_height, bottom + top);
    out->f28 = hot::psp_mul(inverse_depth, depth_sum);
    out->f38 = hot::psp_mul(inverse_depth, depth_offset);
    for (const u32 offset : {0x8u, 0x18u, 0xCu, 0x1Cu}) put(game, out + offset, 0u);
}

// Passes the four floats at a1 and the four fields of a0 on.
GT_FUNCTION(0x08B50BF8u, set_inverse_2x2, Float, (Game &game, Ptr<Vector4> self, Ptr<Vector4> source)) {
    const float source_w = source->w;
    const float source_x = source->x;
    const float source_y = source->y;
    const float source_z = source->z;
    return invert_2x2_matrix(game, address_of(self->x), address_of(self->y), address_of(self->z), address_of(self->w), source_x, source_y, source_z, source_w);
}

// Spreads a nine-float matrix into the nine-pointer setter.
GT_FUNCTION(0x08B50C20u, set_inverse_3x3, Void, (Game &game, Ptr<Object_08B507D8> self, Ptr<Object_08B507D8> source)) {
    Frame frame(game, 0x20u);
    const float first = source->first_element, second = source->second_element, third = source->f8, fourth = source->fourth_element;
    const float fifth = source->f10, sixth = source->sixth_element, seventh = source->seventh_element, eighth = source->f1C;
    const u32 ninth = source->ninth_element;
    put(game, frame.at(0x0u), self + 0x20u);
    put(game, frame.at(0x4u), ninth);
    invert_3x3_matrix(game, address_of(self->first_element), address_of(self->second_element), address_of(self->f8), address_of(self->fourth_element), address_of(self->f10), address_of(self->sixth_element),
                  address_of(self->seventh_element), address_of(self->f1C), first, second, third, fourth, fifth, sixth, seventh, eighth);
}

// Inverts the 2x2 matrix (a b; c d) into the four outputs and returns the determinant; a singular matrix leaves them untouched.
GT_FUNCTION(0x08B50D78u, invert_2x2_matrix, Float, (Game &game, Ptr<float> out_a, Ptr<float> out_b, Ptr<float> out_c, Ptr<float> out_d, float a, float b, float c, float d)) {
    const float ad = hot::psp_mul(a, d);
    const float minus_b = -b;
    const float bc = hot::psp_mul(b, c);
    const float minus_c = -c;
    const float determinant = ad - bc;
    if (!(determinant == 0.0f)) {
        const float inverse = 1.0f / determinant;
        const float inverse_d = hot::psp_mul(a, inverse);
        const float inverse_a = hot::psp_mul(d, inverse);
        const float inverse_b = hot::psp_mul(inverse, minus_b);
        const float inverse_c = hot::psp_mul(inverse, minus_c);
        *out_a = inverse_a;
        *out_b = inverse_b;
        *out_c = inverse_c;
        *out_d = inverse_d;
    }
    return determinant;
}

// The determinant of the 2x2 matrix (a b; c d).
GT_FUNCTION(0x08B513A0u, func_08B513A0, Float, (Game &game, float a, float b, float c, float d)) {
    static_cast<void>(game.rt);
    return hot::psp_mul(a, d) - hot::psp_mul(b, c);
}

// 0x08B5156C (a0 = the object, a1 / a2 = two arguments): the vtable 0x08CDAC58 at *this, 0x08B51508(this) stored at
// +0x14, a 0x28-byte node from 0x08B62344 filled by 0x08B52238(node, a1, a2, table) and stored at +0xC20, then the
// words at +0xC, +4 and +8 cleared.
GT_FUNCTION(0x08B5156Cu, Class_08CDAC58_construct, Word, (Game &game, Ptr<Object_08B51508> self, Ptr<u16> first, u32 second)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CDAC58;
    const u32 table = detect_text_encoding(game, self, first);
    self->mode = table;
    const Ptr<Object_08B51EE8> node = static_cast<u32>(operator_new(game, 0x28u));
    const u32 result = construct_text_encoding_node(game, node, pointer_cast<Object_08B52208_1>(first), second, table);
    self->node = node;
    self->third_callback = 0u;
    self->first_callback = 0u;
    self->second_callback = 0u;
    return result;
}

// Class_08CDAC58_destroy_and_free(this): this[0] = 0x08CDAC58; the child this[0xC20 / 4], if set, gets its vtable method at offset 4 called (a0 = child); then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null child (no call; the routes always have a child).
GT_FUNCTION(0x08B516F4u, Class_08CDAC58_destroy_and_free, Void, (Game &game, Ptr<Object_08B51508> self)) {
    const Ptr<Object_08B51EE8> child = self->node;
    self->method_table = methods_08CDAC58;
    if (child != 0u) {
        GT_FRAME(0x10u);
        call_slot(game, child, 4u, {child});
    }
    operator_delete(game, self);
}

// 0x08B51774: reads tokens until a closing '>' (0x3E), recursing at each '<' (0x3C).
GT_FUNCTION(0x08B51774u, skip_angle_bracket_tag, Word, (Game &game, Ptr<Object_08B51508> self)) {
    GT_FRAME(0x30u);
    const u32 text = frame.at(0x1u);
    const u32 text_end = frame.at(0x7u);
    GT_LOCAL(u8, slot, 0u);
    u32 cursor = text;
    do {
        const Ptr<Object_08B51774_token> token = read_next_or_mark_end(game, self->node);
        if (token == 0u) {
            return 0u;
        }
        const u32 character = token->fC == 0u ? 0u : static_cast<u32>(static_cast<s8>(token->character));
        put8(game, cursor++, character);
        if (character == 0x3Eu) {
            return 1u;
        }
        if (character == 0x3Cu) skip_angle_bracket_tag(game, self);
    } while (cursor != text_end);
    if (compare_string_prefix(game, text, text_08CB5768, 6u) == 0u) {
        return skip_until_text_found(game, self->node, text_08CB5770);
    }
    for (;;) {
        if (read_next_nonzero_character(game, self->node, &slot) == 0u) {
            return 0u;
        }
        s8 character = static_cast<s8>(slot);
        if (character == 0x3C) {
            skip_angle_bracket_tag(game, self);
            character = static_cast<s8>(slot);
        }
        if (character == 0x3E) {
            return 1u;
        }
    }
}

// Tokenises the command record (command: text at +0x20, lengths at +0x1C/+0x14, kind at +0x18, context at +0x10, callbacks at +4/+8)
// with 0x08B52238/0x08B51F38 into records at fp+0x28, copies the prefix and the C-string table to stack allocations and
// invokes the callbacks the kind selects (1: +4, 2: +8, 3: both).
GT_FUNCTION(0x08B518F4u, parse_command_and_dispatch, Void, (Game &game, Ptr<Object_08B51508> command)) {
    Frame fixed(game, 0x880u);
    const SavedAndReloaded saved(game, fixed, {{16u, 0x850u}, {17u, 0x854u}, {18u, 0x858u}, {19u, 0x85Cu}, {20u, 0x860u}, {21u, 0x864u},
                                    {22u, 0x868u}, {23u, 0x86Cu}, {30u, 0x870u}, {31u, 0x874u}});
    VariableFrame frame(game, 0u);  // the alloca's below the fixed frame
    const Ptr<Object_08B51EE8> fp = frame.base();
    u32 records = 0u;
    Ptr<Object_08B52208_1> previous = 0u;
    u32 state = 0u;
    u32 counter = 0xFFFFFFFFu;
    Ptr<Object_08B518F4_cursor> cursor = address_of(fp->parse_cursor);
    u32 quoted = 0u;
    fp->command_data = address_of(command->buffer);
    construct_text_encoding_node(game, fp, command + 0x20u, command->tag_length, command->mode);
    fp->is_type_2 = command->tag_type == 2u ? 1u : 0u;
    u32 limit = command->tag_length - 1u;
    for (;;) {
        const Ptr<Object_08B518F4_token> token = read_next_or_mark_end(game, fp);
        if (token == 0u) break;
        const Ptr<Object_08B52208_1> text = fp->cursor;
        s32 first = 0;
        if (token->is_valid != 0u) first = token->first_character;
        const u32 toggle = quoted ^ 1u;
        if (state == 1u && first == 0x3D) {
            cursor->f4 = previous;
            ++cursor;
            records += 1u;
            cursor->f0 = text;
            state = 2u;
        }
        if (first == 0x22) quoted = toggle;
        if (quoted != 0u) {
            counter += 1u;
            previous = text;
            continue;
        }
        if (first == 0x20 || first == 0x09 || first == 0x0D || first == 0x0A) {
            if (limit == command->tag_length - 1u) limit = counter;
            if (state >= 2u) {
                cursor->f4 = previous;
                records += 1u;
                ++cursor;
            }
            cursor->f0 = text;
            state = 1u;
        }
        counter += 1u;
        previous = text;
    }
    if (state >= 2u) {
        put(game, fp + 0x28u + records * 8u + 4u, previous);
        records += 1u;
    }
    const u32 length = limit - fp->is_type_2;
    const Ptr<Object_0880D054_2> prefix = frame.alloca_bytes(length, 0x20u, 4u);
    gt_libc_memset(game, address_of(prefix->buffer[0u]), 0u, length + 2u);
    const Ptr<Object_0880D054_2> source_text = fp->command_data;
    gt_libc_memcpy(game, prefix, source_text + fp->is_type_2, length + 1u);
    const u32 words = records * 4u;
    const Ptr<u32> table = frame.alloca_bytes(words, 0x22u, 4u);
    put(game, table + words, 0u);
    Ptr<u32> pointer_cursor = table;
    Ptr<Object_08B518F4_record_cursor> record_cursor = fp + 0x2Cu;
    for (u32 index = 0u; index < records; ++index) {
        const Ptr<Object_08B518F4_source> start = word(game, record_cursor - 4u);
        const u32 end = record_cursor->end;
        const u32 span = end - start;
        const Ptr<Object_0880D054_2> entry = frame.alloca_bytes(span, 0x1Fu, 4u);
        *pointer_cursor = entry;
        u32 copy_length = span;
        Ptr<Object_08B518F4_source> source = start;
        if (s8(start->first_character) == 0x22) {
            copy_length = span - 2u;
            source = start + 1u;
        }
        gt_libc_memcpy(game, entry, address_of(source->first_character), copy_length);
        ++record_cursor;
        put8(game, *pointer_cursor + copy_length, 0u);
        ++pointer_cursor;
    }
    const u32 kind = command->tag_type;
    if (kind == 1u || kind == 3u) {
        const u32 callback = command->first_callback;
        if (callback != 0u) call_pointer(game, callback, {command->context, prefix, table});
    }
    if (kind == 2u || kind == 3u) {
        const u32 callback = command->second_callback;
        if (callback != 0u) call_pointer(game, callback, {command->context, prefix, table});
    }
    Class_08CDAC68_destroy(game, fp);
}

// --- 0x08B51BF8: the next path segment of a character lexer ---------------------------------------------------------------
// The lexer at this + 0xC20 (0x08B51EE8 advances it: text at +0x18, length at +0x1C, position at +0x20, current character at +8,
// a has-character flag at +0xC, an ASCII flag at +0x10). 0x08B51F38 answers the current character entry (lexer + 4), or 0 at the end.
// The 0x800-byte buffer at this + 0x20 accumulates the characters of one segment; this + 0x18 holds its kind and this + 0x1C its
// length. A '"' toggles the quoted state and is copied like any other character; a '>' outside quotes ends the segment, and when the
// character copied before it was a '/' the segment is closed by a zero byte and the kind becomes 3.
GT_FUNCTION(0x08B51BF8u, read_next_tag_segment, Word, (Game &game, Ptr<Object_08B51508> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0880D054_2> buffer = address_of(self->buffer);
    gt_libc_memset(game, address_of(buffer->buffer[0u]), 0u, 0x800u);
    const Ptr<Object_08B51EE8> entry = self->node;
    gt_libc_memcpy(game, buffer, address_of(entry->buffer), entry->segment_length);
    u32 length = entry->segment_length;
    self->tag_length = 0u;
    const s32 first_character = entry->has_first_character != 0u ? s8(entry->buffer) : 0;
    self->tag_type = first_character == 0x2F ? 2u : 1u;
    u32 quoted = 0u;
    u32 previous = 0u;
    u32 previous_start = 0u;
    for (;;) {
        const Ptr<Object_08B51BF8_current> current = read_next_or_mark_end(game, self->node);
        if (current == 0u) {
            return 0u;
        }
        const s32 character = current->is_valid != 0u ? s32(current->f4) : 0;
        if (character == 0x22) quoted ^= 1u;
        if (character == 0x3E && quoted == 0u) {
            if (previous != 0x2F) break;
            put8(game, buffer + previous_start, 0u);
            length -= 1u;
            self->tag_type = 3u;
            break;
        }
        previous = static_cast<u32>(character);
        previous_start = length;
        const Ptr<Object_08B51EE8> lexer = self->node;
        gt_libc_memcpy(game, buffer + length, address_of(lexer->buffer), lexer->segment_length);
        length += self->node->segment_length;
    }
    self->tag_length = length;
    return self->tag_type;
}

// Takes the next byte of the range [base, base + length) at +0x18 / +0x1C with the cursor at +0x20: when one is left, sets
// the flag at +0xC, the byte at +8, its bit 7 inverted at +0x10, advances the cursor and returns 1; else 0.
GT_FUNCTION(0x08B51EE8u, read_next_byte_invert_bit7, Word, (Game &game, Ptr<Object_08B51EE8> object)) {
    const Ptr<Object_08B52208_1> base = object->base;
    const u32 length = object->length;
    const Ptr<Object_08B52208_1> cursor = object->cursor;
    u32 value = length;
    u32 result = 0u;
    if (cursor < base + length) {
        object->segment_length = 1u;
        result = 1u;
        value = cursor->f0;
        object->buffer = value;
        object->cursor = cursor + 1u;
        object->has_first_character = (~u32(cursor->f0) >> 7u) & 1u;
    }
    return result;
}

GT_FUNCTION(0x08B51F74u, func_08B51F74, Word, (Game &game, Ptr<Object_08B51EE8> self)) {
    return self->at_end;
}

// construct_text_encoding_node with other constants:
GT_FUNCTION(0x08B52208u, func_08B52208, Word, (Game &game, Ptr<Object_08B51EE8> self, Ptr<Object_08B52208_1> source, u32 value_1c, u32 value_14)) {
    self->f14 = value_14;
    self->method_table = pointer_cast<Object_08B5168C_table>(methods_08CDAC68);
    self->second_method_table = methods_08CDAC78;
    self->length = value_1c;
    self->cursor = source;
    self->base = source;
    self->at_end = 0u;
    return methods_08CDAC68;
}

// Initialises the object `self` (two vtable pointers and the fields from the other three arguments, flag at +0x24 cleared); returns 0x08CDAC68.
GT_FUNCTION(0x08B52238u, construct_text_encoding_node, Word, (Game &game, Ptr<Object_08B51EE8> self, Ptr<Object_08B52208_1> source, u32 value_1c, u32 value_14)) {
    self->f14 = value_14;
    self->method_table = pointer_cast<Object_08B5168C_table>(methods_08CDAC68);
    self->second_method_table = methods_08CDAC78;
    self->length = value_1c;
    self->cursor = source;
    self->base = source;
    self->at_end = 0u;
    return methods_08CDAC68;
}

// Class_08CDAC68_destroy with other constants:
GT_FUNCTION(0x08B52268u, reset_node_vtables_destructor, Word, (Game &game, Ptr<Object_08B52268> self)) {
    const u32 value = methods_08CDAC68;
    self->method_table = methods_08CDAC78;
    self->f0 = value;
    return methods_08CDAC78;
}

GT_FUNCTION(0x08B52284u, Class_08CDAC68_destroy, Word, (Game &game, Ptr<Object_08B51EE8> fp)) {
    const Ptr<Object_08B5168C_table> inner = pointer_cast<Object_08B5168C_table>(methods_08CDAC68);
    fp->second_method_table = methods_08CDAC78;
    fp->method_table = inner;
    return methods_08CDAC78;
}

GT_FUNCTION(0x08B522A0u, Class_08CDAC68_destroy_and_free, Void, (Game &game, Ptr<Object_08B51EE8> self)) {
    self->second_method_table = methods_08CDAC78;
    self->method_table = pointer_cast<Object_08B5168C_table>(methods_08CDAC68);
    operator_delete(game, self);
}

} // namespace gt::game
