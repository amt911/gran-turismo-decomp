// The four stacks of matrices, their products and their inverses.
#include "gt/functions/08B5.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08B5.hpp"
#include "gt/vector_math.hpp"

#include <bit>
#include <utility>

namespace gt::game {

using namespace structured;
using render::Pending;

namespace {

// The matrix that the drawing uses, on top of the stack, is now `matrix`.
void set_current_matrix(Game &game, Ptr<render::Matrices> block, const math::Matrix &matrix) {
    math::store(game, block->top[block->stack], matrix);
    block->unsent_word |= block->touches_unsent_word;
    block->stale |= block->touches_stale;
}
math::Matrix current_matrix(Game &game, Ptr<render::Matrices> block) { return math::load_matrix(game, block->top[block->stack]); }

// What the original leaves in v0 after a rotation: 1 / 90 as a float, its scale of the angle.
constexpr u32 kOneOver90 = 0x3C360B61u;

} // namespace

// Is any part of the box between two corners inside the view? The eight corners go through the block's projection x world matrix; 0 when all of them are
// beyond one same side of the view, 1 otherwise.
GT_FUNCTION(0x08B55BC0u, is_box_visible, Word, (Game &game, Ptr<render::Matrices> block, math::Vector lowest, math::Vector highest)) {
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{31u, 0x0u}});
    const math::Matrix matrix = math::load_matrix(game, get_projection_world_matrix(game, block));
    // For each of the three axes: is every corner so far beyond that side of the view?
    bool all_below[3] = {true, true, true}, all_above[3] = {true, true, true};
    for (u32 corner = 0u; corner < 8u; ++corner) {
        const math::Vector at = math::transform(matrix, {(corner & 1u) != 0u ? highest.x : lowest.x, (corner & 2u) != 0u ? highest.y : lowest.y,
                                                         (corner & 4u) != 0u ? highest.z : lowest.z, 1.0f});
        const float axes[3] = {at.x, at.y, at.z};
        for (u32 axis = 0u; axis < 3u; ++axis) {
            all_below[axis] &= std::signbit(at.w + axes[axis]);
            all_above[axis] &= std::signbit(at.w - axes[axis]);
        }
    }
    const auto any = [](const bool (&of)[3]) { return of[0] || of[1] || of[2]; };
    return any(all_below) || any(all_above) ? 0u : 1u;
}

// Builds in a0 a 4x4 orthographic projection matrix from left/right (f12, f13), top/bottom (f14, f15) and the two depth
// planes (f16, f17).
GT_FUNCTION(0x08B55E30u, build_ortho_matrix_2, Void, (Game &game, Ptr<Object_08B55E30> matrix, float left, float value, float bottom, float top, float nearest, float farthest)) {
    const float x0 = left, x1 = value;
    const float y0 = bottom, y1 = top;
    const float z0 = nearest, z1 = farthest;
    const float one = g_ortho_matrix_one;
    const float inverse_x = one / (x0 - x1);
    const float inverse_y = one / (y0 - y1);
    const float inverse_z = one / (z0 - z1);
    const float scale = g_ortho_matrix_scale;
    matrix->f3C = one;
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u}) put(game, matrix + offset, 0u);
    matrix->x_translation = psp_mul(inverse_x, x0 + x1);
    matrix->f0 = psp_mul(inverse_x, scale);
    matrix->f14 = psp_mul(inverse_y, scale);
    matrix->f28 = inverse_z + inverse_z;
    matrix->y_translation = psp_mul(inverse_y, y0 + y1);
    matrix->z_translation = psp_mul(inverse_z, z0 + z1);
    matrix->f24 = 0u;
    matrix->f2C = 0u;
}

// self (a0): builds a 0x50-byte frame buffer with 0x08B55E30(sp) and passes it to 0x08B566E0(self, sp).
GT_FUNCTION(0x08B55EC0u, apply_ortho_matrix, Void, (Game &game, Ptr<render::Matrices> self, float left, float value, float bottom, float top, float nearest, float farthest)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B55E30, local_0, 0u);
    build_ortho_matrix_2(game, &local_0, left, value, bottom, top, nearest, farthest);
    func_08B566E0(game, self, address_of(local_0));
}

GT_FUNCTION(0x08B55EF4u, PspLists_orthographic, Void, (Game &game, float left, float right, float bottom, float top, float nearest, float farthest)) {
    render_state->pending |= Pending::Matrices;
    apply_ortho_matrix(game, address_of(render_state->matrices), left, right, bottom, top, nearest, farthest);
}

// Turns the current matrix about the z axis, by an angle in degrees.
GT_FUNCTION(0x08B55F14u, rotate_current_matrix_z, Word, (Game &game, Ptr<render::Matrices> self, float angle)) {
    set_current_matrix(game, self, current_matrix(game, self) * math::rotation_about_z(math::sine_cosine_of_degrees(angle)));
    return kOneOver90;
}

GT_FUNCTION(0x08B55FB0u, PspLists_rotate_z, Word, (Game &game, float angle)) {
    render_state->pending |= Pending::Matrices;
    return rotate_current_matrix_z(game, address_of(render_state->matrices), angle);
}

// Turns the current matrix about the y axis, by an angle in degrees.
GT_FUNCTION(0x08B55FD0u, rotate_current_matrix_y, Word, (Game &game, Ptr<render::Matrices> stack, float value)) {
    set_current_matrix(game, stack, current_matrix(game, stack) * math::rotation_about_y(math::sine_cosine_of_degrees(value)));
    return kOneOver90;
}

// PspLists_rotate_y: sets bit 1 of the state block's flag word (+0x6C) and tail-calls rotate_current_matrix_y(0x08D6D0E0).
GT_FUNCTION(0x08B5606Cu, PspLists_rotate_y, Word, (Game &game, float angle)) {
    u32 pending_flags = 0u;
    pending_flags = render_state->pending | Pending::Matrices;
    render_state->pending = pending_flags;
    return rotate_current_matrix_y(game, address_of(render_state->matrices), angle);
}

// Turns the current matrix about the x axis, by an angle in degrees.
GT_FUNCTION(0x08B5608Cu, rotate_current_matrix_x, Word, (Game &game, Ptr<render::Matrices> block, float angle)) {
    set_current_matrix(game, block, current_matrix(game, block) * math::rotation_about_x(math::sine_cosine_of_degrees(angle)));
    return kOneOver90;
}

GT_FUNCTION(0x08B56128u, PspLists_rotate_x, Word, (Game &game, float angle)) {
    render_state->pending |= Pending::Matrices;
    return rotate_current_matrix_x(game, address_of(render_state->matrices), angle);
}

// Turns the current matrix about an axis of any length, by an angle in degrees.
GT_FUNCTION(0x08B56148u, rotate_current_matrix_about_axis, Void, (Game &game, Ptr<render::Matrices> stack, float value, float rotation_axis_x, float rotation_axis_y, float rotation_axis_z)) {
    const math::Vector axis{rotation_axis_x, rotation_axis_y, rotation_axis_z};
    set_current_matrix(game, stack, current_matrix(game, stack) * math::rotation_about(axis, math::sine_cosine_of_degrees(value)));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B56250: the matrices become pending, and the tail call 0x08B56148 with the
// command block 0x08D6D0E0. The flag store is the jump's delay slot; v0 is the state block address the asm leaves.
// ---------------------------------------------------------------------------------------------------------------
GT_FUNCTION(0x08B56250u, PspLists_rotate, Void, (Game &game, float angle, float x, float y, float z)) {
    const u32 flags = render_state->pending | Pending::Matrices;
    render_state->pending = flags;
    rotate_current_matrix_about_axis(game, address_of(render_state->matrices), angle, x, y, z);
}

// 0x08B56270 (a0 = a matrix holder, f12 / f13 / f14 = three scales): the matrix is the word at
// a0 + 0xD00 + 4 * word(a0 + 0xD10); its column C020 is scaled by f12, C030 by f13 and C010 by f14, and the four words
// at +0xD18..+0xD24 are ORed in pairs (v0 = the first pair, v1 = the second). No frame.
GT_FUNCTION(0x08B56270u, scale_matrix, Void, (Game &game, Ptr<render::Matrices> self, float scale_x, float scale_y, float scale_z)) {
    const u32 address = self->top[self->stack];
    math::Matrix matrix = math::load_matrix(game, address);
    matrix.column[0] = matrix.column[0] * scale_x;
    matrix.column[1] = matrix.column[1] * scale_y;
    matrix.column[2] = matrix.column[2] * scale_z;
    self->unsent_word = self->unsent_word | self->touches_unsent_word;
    self->stale = self->stale | self->touches_stale;
    for (u32 i = 0u; i != 3u; ++i) math::store(game, address + 0x10u * i, matrix.column[i]);
}

GT_FUNCTION(0x08B562E0u, PspLists_scale, Void, (Game &game, float x, float y, float z)) {
    render_state->pending |= Pending::Matrices;
    scale_matrix(game, address_of(render_state->matrices), x, y, z);
}

// Moves the current matrix.
GT_FUNCTION(0x08B56300u, translate_matrix_2, Word, (Game &game, Ptr<render::Matrices> block, float translation_x, float translation_y, float translation_z)) {
    math::Matrix matrix = current_matrix(game, block);
    matrix.column[3] = math::transform(matrix, {translation_x, translation_y, translation_z, 1.0f});
    set_current_matrix(game, block, matrix);
    return bits_of(translation_z);  // what the original leaves in v0
}

GT_FUNCTION(0x08B56364u, PspLists_translate, Word, (Game &game, float x, float y, float z)) {
    render_state->pending |= Pending::Matrices;
    return translate_matrix_2(game, address_of(render_state->matrices), x, y, z);
}

// 0x08B56384 (a0 = this): ORs the pairs at +0xD18/+0xD20 and +0xD1C/+0xD24 back into +0xD18/+0xD1C, takes the record at
// this + 0xD00 + (this->0xD10) * 4 and hands it to 0x08B57F2C(record, record). v0 = the +0xD18 word.
GT_FUNCTION(0x08B56384u, invert_matrix_2, Void, (Game &game, Ptr<render::Matrices> self)) {
    const u32 index = self->stack;
    const u32 first = self->unsent_word | self->touches_unsent_word;
    const u32 second = self->stale | self->touches_stale;
    const u32 record = self->top[index];
    self->unsent_word = first;
    self->stale = second;
    invert_matrix(game, record, record);
}

// PspLists_invert_matrix(): bit 1 of the flags, then invert_matrix_2(block) (tail call).
GT_FUNCTION(0x08B563C0u, PspLists_invert_matrix, Void, (Game &game)) {
    render_state->pending = render_state->pending | Pending::Matrices;
    invert_matrix_2(game, address_of(render_state->matrices));
}

// 0x08B563E0: transposes the current matrix in place and merges the pending words.
GT_FUNCTION(0x08B563E0u, transpose_matrix_2, Void, (Game &game, Ptr<render::Matrices> block)) {
    const u32 address = block->top[block->stack];
    const math::Matrix matrix = math::load_matrix(game, address);
    block->unsent_word = block->unsent_word | block->touches_unsent_word;
    block->stale = block->stale | block->touches_stale;
    math::store(game, address, math::transposed(matrix));
}

// PspLists_transpose_matrix(): transpose_matrix_2(0x08D6D0E0) and then the graphics library's flag word (+0x6C of its state) gets bit 1 set. v0 = the new flags, v1 = the state's
// address.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B56434u, PspLists_transpose_matrix, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        transpose_matrix_2(game, address_of(render_state->matrices));
    }
    const u32 flags = render_state->pending | Pending::Matrices;
    render_state->pending = flags;
}

// Clears three words of the current entry and ORs the pending 64-bit flags into the accumulated ones.
GT_FUNCTION(0x08B56468u, clear_translation_2, Void, (Game &game, Ptr<render::Matrices> self)) {
    const u32 index = self->stack;
    const Ptr<render::Matrix> matrix = self->top[index];
    matrix->column[3u].x = 0.0f;
    matrix->column[3u].z = 0.0f;
    matrix->column[3u].y = 0.0f;
    const u32 low = self->unsent_word;
    const u32 high = self->stale;
    const u32 add_low = self->touches_unsent_word;
    const u32 add_high = self->touches_stale;
    self->unsent_word = low | add_low;
    self->stale = high | add_high;
}

// PspLists_clear_translation(): the flag word D_08D6CE6C gets bit 2 and the tail jump clear_translation_2(0x08D6D0E0) follows (v0 = 0x08D6CE00, v1 = the new flags).
GT_FUNCTION(0x08B564A8u, PspLists_clear_translation, Void, (Game &game)) {
    const u32 flags = render_state->pending | Pending::Matrices;
    render_state->pending = flags;
    clear_translation_2(game, address_of(render_state->matrices));
}

// 0x08B564C8: overwrites the current matrix with the identity (vmidt M000) and merges the pending words; v0 is the matrix.
GT_FUNCTION(0x08B564C8u, load_identity_2, Void, (Game &game, Ptr<render::Matrices> block)) {
    set_current_matrix(game, block, math::kIdentity);
}

GT_FUNCTION(0x08B56510u, PspLists_load_identity, Void, (Game &game)) {
    render_state->pending |= Pending::Matrices;
    load_identity_2(game, address_of(render_state->matrices));
}

// Multiplies the current matrix by the one at `source`, at any address.
GT_FUNCTION(0x08B56530u, multiply_matrix_unaligned_2, Void, (Game &game, Ptr<render::Matrices> self, u32 source)) {
    multiply_current_matrix(game, self, math::load_matrix(game, source));
}

// Sets bit 1 of the graphics state's flag word (0x08D6CE00 + 0x6C, also left in v0) and tail-calls 0x08B56530(0x08D6D0E0, a0).
GT_FUNCTION(0x08B565F8u, PspLists_multiply_matrix_unaligned, Void, (Game &game, u32 matrix)) {
    const u32 flags = render_state->pending | Pending::Matrices;
    render_state->pending = flags;
    multiply_matrix_unaligned_2(game, address_of(render_state->matrices), matrix);
}

// Multiplies the current matrix by another one.
GT_FUNCTION(0x08B5661Cu, multiply_current_matrix, Word, (Game &game, Ptr<render::Matrices> self, math::Matrix by)) {
    set_current_matrix(game, self, current_matrix(game, self) * by);
    return self->unsent_word;
}

// Multiplies the current matrix by the one at `source`.
GT_FUNCTION(0x08B56674u, multiply_matrix_2, Word, (Game &game, Ptr<render::Matrices> self, u32 source)) {
    return multiply_current_matrix(game, self, math::load_matrix(game, source));
}

// PspLists_multiply_matrix(x): bit 1 of the flags, then multiply_matrix_2(block, x).
GT_FUNCTION(0x08B566BCu, PspLists_multiply_matrix, Word, (Game &game, u32 matrix)) {
    render_state->pending |= Pending::Matrices;
    return multiply_matrix_2(game, address_of(render_state->matrices), matrix);
}

// Multiplies the current matrix by the one at `matrix`.
GT_FUNCTION(0x08B566E0u, func_08B566E0, Void, (Game &game, Ptr<render::Matrices> self, u32 matrix)) {
    multiply_current_matrix(game, self, math::load_matrix(game, matrix));
}

// (a0, out, transpose_word, flag_word, t0): the matrix 0x08B56FAC(a0, t0, flag_word & 0xFF) returns, written to the unaligned `out`, as it is
// when the low byte of transpose_word is 0, else transposed.
GT_FUNCTION(0x08B566F8u, get_matrix_unaligned, Void, (Game &game, Ptr<render::Matrices> self, u32 out, u32 transpose_word, u32 flag_word, u32 source)) {
    const bool transpose = (transpose_word & 0xFFu) != 0u;
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const math::Matrix matrix = math::load_matrix(game, get_matrix_or_inverse(game, self, source, flag));
    math::store(game, out, transpose ? math::transposed(matrix) : matrix);
}

// Calls 0x08B566F8 on the command block 0x08D6D0E0 with a1, the low bytes of a2 and a3 as booleans, and a0 last.
GT_FUNCTION(0x08B56790u, PspLists_get_matrix, Void, (Game &game, u32 which, u32 out, u32 transposed, u32 inverted)) {
    const u32 first_flag = (transposed & 0xFFu) != 0u ? 1u : 0u;
    const u32 second_flag = (inverted & 0xFFu) != 0u ? 1u : 0u;
    get_matrix_unaligned(game, address_of(render_state->matrices), out, first_flag, second_flag, which);
}

// ---- 0x08B567B0: the 0x40-byte record selected by a0->+0xD10 at a0 + 0xD00 is copied to a1 (a column a row at a time,
// svl/svr); v0 = a0 + the index * 4. ----
GT_FUNCTION(0x08B567B0u, store_matrix_2, Void, (Game &game, Ptr<render::Matrices> self, u32 destination)) {
    math::store(game, destination, math::load_matrix(game, self->top[self->stack]));
}

GT_FUNCTION(0x08B567F4u, PspLists_store_matrix, Void, (Game &game, u32 out)) {
    store_matrix_2(game, address_of(render_state->matrices), out);
}

// a0 = the object, a1 = a matrix: copies it to the current entry ([a0 + 0xD00 + 4 * [a0 + 0xD10]]) and merges the
// dirty bits of +0xD20 / +0xD24 into +0xD18 / +0xD1C.
GT_FUNCTION(0x08B56804u, load_aligned_matrix, DoubleWord, (Game &game, Ptr<Object_08B56804> self, u32 source)) {
    const u32 target = self->targets[self->depth];
    const u32 low = self->low | self->extra_low;
    const u32 high = self->high | self->fD24;
    const math::Matrix matrix = math::load_matrix(game, source);
    self->low = low;
    self->high = high;
    math::store(game, target, matrix);
    return pair(low, high);
}

// load_aligned_matrix for a source that need not be 16-byte aligned: sixteen lv.s.
GT_FUNCTION(0x08B56858u, load_matrix_2, Word, (Game &game, Ptr<render::Matrices> self, u32 source)) {
    const u32 target = self->top[self->stack];
    const u32 low = self->unsent_word | self->touches_unsent_word;
    const u32 high = self->stale | self->touches_stale;
    const math::Matrix matrix = math::load_matrix(game, source);
    self->unsent_word = low;
    self->stale = high;
    math::store(game, target, matrix);
    return low;
}

// PspLists_load_matrix(matrix = a0): the graphics library's flag word D_08D6CE6C gets bit 2 and the tail jump load_matrix_2(0x08D6D0E0, matrix) follows (v1 = 0x08D6CE00, v0 = the new flags).
GT_FUNCTION(0x08B568DCu, PspLists_load_matrix, Word, (Game &game, u32 matrix)) {
    const u32 flags = render_state->pending | Pending::Matrices;
    render_state->pending = flags;
    return load_matrix_2(game, address_of(render_state->matrices), matrix);
}

// self (a0): takes 0x40 off the slot word at self + 0xD00 + 4 * word(self + 0xD10), then ORs the 64-bit mask at
// self + 0xD20 into the 64-bit flags at self + 0xD18 (v0 = low, v1 = high).
GT_FUNCTION(0x08B56900u, pop_matrix_2, Word, (Game &game, Ptr<render::Matrices> self)) {
    const u32 stack = self->stack;
    self->top[stack] = self->top[stack] - 0x40u;
    const u32 flags_low = self->unsent_word | self->touches_unsent_word;
    const u32 flags_high = self->stale | self->touches_stale;
    self->unsent_word = flags_low;
    self->stale = flags_high;
    return flags_low;
}

// The same with bit 1 of the flags set first.
GT_FUNCTION(0x08B56940u, PspLists_pop_matrix, Word, (Game &game)) {
    render_state->pending |= Pending::Matrices;
    return pop_matrix_2(game, address_of(render_state->matrices));
}

// ---- 0x08B56960: copies the 0x40-byte record a0->+0xD10 selects at a0 + 0xD00 to its +0x40 and advances the
// pointer; v0 = the new pointer. The four quad columns stay in C000-C030, as the original leaves them. ----
GT_FUNCTION(0x08B56960u, push_matrix_2, Word, (Game &game, Ptr<render::Matrices> self)) {
    const u32 index = self->stack;
    const u32 source = self->top[index];
    const u32 next = source + 0x40u;
    math::store(game, next, math::load_matrix(game, source));
    self->top[index] = next;
    return next;
}

GT_FUNCTION(0x08B569A0u, PspLists_push_matrix, Word, (Game &game)) {
    return push_matrix_2(game, address_of(render_state->matrices));
}

// Caches the index a1 at +0xD10. When it changes, the halfword of table 0x08C9566C (index 2*a1) goes to +0xD20 and +0xD22 and
// the word of table 0x08C9565C (index 4*a1) to +0xD24. v0 = that word (its address when unchanged), v1 = the halfword (or 0x08C9566C).
GT_FUNCTION(0x08B569ACu, select_matrices_2, Void, (Game &game, Ptr<render::Matrices> self, u32 index)) {
    const u32 cached = self->stack;
    const Ptr<Object_08B569AC_word_entry> word_entry = (index << 2) + data_matrix_word_entries;
    const Ptr<u16> half_entry = (index << 1) + data_matrix_half_entries;
    if (index != cached) {
        const u32 half = *half_entry;
        const u32 value = word_entry->f0;
        self->stack = index;
        self->touches_unsent = half;
        self->touches_stale = value;
        self->fD22 = half;
    }
}

// PspLists_select_matrices(x): select_matrices_2(block, x); PspLists_push_matrix(): push_matrix_2(block); PspLists_store_matrix(x): store_matrix_2(block, x).
GT_FUNCTION(0x08B56A00u, PspLists_select_matrices, Void, (Game &game, u32 which)) {
    select_matrices_2(game, address_of(render_state->matrices), which);
}

GT_FUNCTION(0x08B56A10u, reset_two_floats_and_word, Void, (Game &game, Ptr<Object_08B56A10> self)) {
    float initial_value = 0.0f;
    initial_value = g_reset_first_initial_value;
    self->f10 = 0u;
    self->first_float = bits_of(initial_value);
    initial_value = g_reset_second_initial_value;
    self->second_float = bits_of(initial_value);
}

// a0 = the object: copies the matrix at [a0 + 0xD00] to +0x700 and sets the dirty bits 0x01C001C0 / 0x01C00180.
GT_FUNCTION(0x08B56A30u, keep_world_matrix, DoubleWord, (Game &game, Ptr<render::Matrices> self)) {
    const u32 low = self->unsent_word | 0x01C001C0u;
    const u32 high = self->stale | 0x01C00180u;
    math::store(game, address_of(self->kept_world), math::load_matrix(game, self->world));
    self->unsent_word = low;
    self->stale = high;
    return pair(low, high);
}

// 0x08B56A88: when bit 9 is set, 0x08B55E30 builds a matrix in the frame from (0, f1, f2, 0, f3, f4) = the floats at +0xD30 /
// +0xD34 / +0xD28 / +0xD2C; its fourth column gains the third column times *(+0xD38), the third column becomes zero and the
// result is stored at +0x7C0. v0 is block + 0x7C0 either way.
GT_FUNCTION(0x08B56A88u, get_flattened_ortho_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    GT_FRAME(0x50u);
    const float left = 0.0f;
    const float top = 0.0f;
    const u32 flags = block->stale;
    if ((flags & 0x200u) != 0u) {
        const float right = block->fD30;
        const float bottom = block->fD34;
        const float nearest = block->fD28;
        const float farthest = block->fD2C;
        block->stale = flags & ~0x200u;
        build_ortho_matrix_2(game, frame.at(0u), left, right, bottom, top, nearest, farthest);
        math::Matrix matrix = math::load_matrix(game, frame.at(0u));
        matrix.column[3] = matrix.column[3] + matrix.column[2] * block->fD38;
        matrix.column[2] = {};
        math::store(game, address_of(block->f7C0), matrix);
    }
    return address_of(block->f7C0);
}

GT_FUNCTION(0x08B56B10u, get_projection_fourth_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x1000u) != 0u) {
        block->stale = flags & ~0x1000u;
        math::store(game, address_of(block->projection_fourth), math::load_matrix(game, block->projection) * math::load_matrix(game, block->fourth));
    }
    return address_of(block->projection_fourth);
}

// 0x08B56B70: initialises the state block: the pointer table (+0xD00 the block, +0xD04 / +0xD08 / +0xD0C the matrices at +0x400 /
// +0x500 / +0x580), sixteen words cleared from +0xD3C, the pending and merge words, the stack index, 0x08B56A10 on +0xD28 / +0xD20,
// and the identity in the three matrices at +0x8C0, +0x700 and +0xA80 and in the one at +0x730.
GT_FUNCTION(0x08B56B70u, initialize_matrix_state, Void, (Game &game, Ptr<render::Matrices> block)) {
    GT_FRAME(0x10u);
    block->projection = address_of(block->projection_stack[0u]);
    block->texture = address_of(block->texture_stack[0u]);
    block->fourth = address_of(block->fourth_stack[0u]);
    block->world = address_of(block->world_stack[0u]);
    for (u32 index = 0u; index != 16u; ++index) block->fD3C[index] = 0u;
    block->unsent_word = 0u;
    block->stale = 0u;
    block->stack = 0u;
    block->touches_unsent = 0xCB1u;
    block->touches_stale = 0x0CB10CB0u;
    block->fD22 = 0xCB1u;
    reset_two_floats_and_word(game, pointer_cast<Object_08B56A10>(address_of(block->fD28)));
    for (const u32 matrix : {u32{address_of(block->identity)}, u32{address_of(block->kept_world)}, u32{address_of(block->inverse[6u])}}) math::store(game, matrix, math::kIdentity);
}

GT_FUNCTION(0x08B56C34u, get_projection_world_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x10u) != 0u) {
        block->stale = flags & ~0x10u;
        math::store(game, address_of(block->projection_world), math::load_matrix(game, block->projection) * math::load_matrix(game, block->world));
    }
    return address_of(block->projection_world);
}

GT_FUNCTION(0x08B56C94u, get_texture_world_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x20u) != 0u) {
        block->stale = flags & ~0x20u;
        math::store(game, address_of(block->texture_world), math::load_matrix(game, block->texture) * math::load_matrix(game, block->world));
    }
    return address_of(block->texture_world);
}

// 0x08B56CF4: when bit 8 is set, matrix at +0x780 = *(+0xD04) x the matrix at +0x700 (vmmul M000, E200, M100).
GT_FUNCTION(0x08B56CF4u, get_projection_kept_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x100u) != 0u) {
        block->stale = flags & ~0x100u;
        math::store(game, address_of(block->projection_kept), math::load_matrix(game, block->projection) * math::load_matrix(game, address_of(block->kept_world)));
    }
    return address_of(block->projection_kept);
}

// 0x08B56D4C (a0 = object): with bit 10 of the word at +0xD1C set, clears it, takes the matrix 0x08B56A88(object) and the
// one at *(object + 0xD00), multiplies them (vmmul.q M000, E200, M100) and stores the four columns at +0x840 .. +0x870;
// v0 = object + 0x800 either way. The earlier draft loaded the second matrix into C000..C030 instead of C100..C130 and
// multiplied M200 (the untransposed operand), so C000 and the stored matrix came out zero.
GT_FUNCTION(0x08B56D4Cu, update_combined_matrix, Word, (Game &game, Ptr<render::Matrices> self)) {
    GT_FRAME(0x10u);
    const u32 flags = self->stale;
    if ((flags & 0x400u) != 0u) {
        self->stale = flags & ~0x400u;
        const math::Matrix flattened = math::load_matrix(game, get_flattened_ortho_matrix(game, self));
        math::store(game, address_of(self->fourth_world), flattened * math::load_matrix(game, self->world));
    }
    return address_of(self->f7C0_world);
}

GT_FUNCTION(0x08B56DC0u, get_fourth_world_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x800u) != 0u) {
        block->stale = flags & ~0x800u;
        math::store(game, address_of(block->fourth_world), math::load_matrix(game, block->fourth) * math::load_matrix(game, block->world));
    }
    return address_of(block->fourth_world);
}

// Dispatches a selector (a1) below 16 on object a0 through the table at 0x08C95674: some entries return a word field or an interior
// address of the object, eight tail-call a handler with a0 = object, any other entry or a selector >= 16 returns 0.
GT_FUNCTION(0x08B56E20u, get_matrix_by_selector, Word, (Game &game, Ptr<render::Matrices> object, u32 selector)) {
    if (selector >= 0x10u) {
        return 0u;
    }
    const u32 entry = methods_08C95674[selector];
    switch (entry) {
    case 0x08B56E50u: return object->world;
    case 0x08B56E58u: return object->projection;
    case 0x08B56E60u: return object->texture;
    case 0x08B56E68u: return object->fourth;
    case 0x08B56E80u: return address_of(object->kept_world);
    case 0x08B56EB8u: return address_of(object->identity);
    case 0x08B56E70u: return get_projection_world_matrix(game, object);
    case 0x08B56E78u: return get_texture_world_matrix(game, object);
    case 0x08B56E88u: return get_world_since_kept(game, object);
    case 0x08B56E90u: return get_projection_kept_matrix(game, object);
    case 0x08B56E98u: return get_flattened_ortho_matrix(game, object);
    case 0x08B56EA0u: return update_combined_matrix(game, object);
    case 0x08B56EA8u: return get_fourth_world_matrix(game, object);
    case 0x08B56EB0u: return get_projection_fourth_matrix(game, object);
    default: return 0u;
    }
}

// Returns the 0x40-byte item a1 of the object a0 (item 15 is the one at +0x8C0). When the item's bit is pending in the
// mask at +0xD1C, clears it and refreshes the item first.
GT_FUNCTION(0x08B56EC0u, get_inverse_matrix, Word, (Game &game, Ptr<render::Matrices> object, u32 index)) {
    GT_FRAME(0x10u);
    const u32 item = object + index * 0x40u + 0x900u;
    const u32 bit = 1u << ((index + 0x10u) & 31u);
    if (index == 0xFu) {
        return address_of(object->identity);
    }
    const u32 pending = object->stale;
    if ((bit & pending) != 0u) {
        object->stale = pending & ~bit;
        const u32 source = get_matrix_by_selector(game, object, index);
        invert_matrix(game, item, source);
    }
    return item;
}

// 0x08B56F34: when bit 7 is set, matrix at +0x740 = (0x08B56EC0(block, 6) matrix) x *(+0xD00); v0 is block + 0x740 either way.
GT_FUNCTION(0x08B56F34u, get_world_since_kept, Word, (Game &game, Ptr<render::Matrices> block)) {
    GT_FRAME(0x10u);
    const u32 flags = block->stale;
    if ((flags & 0x80u) != 0u) {
        block->stale = flags & ~0x80u;
        const math::Matrix inverse = math::load_matrix(game, get_inverse_matrix(game, block, 6u));
        math::store(game, address_of(block->since_kept), inverse * math::load_matrix(game, block->world));
    }
    return address_of(block->since_kept);
}

GT_FUNCTION(0x08B56FACu, get_matrix_or_inverse, Word, (Game &game, Ptr<render::Matrices> matrices, u32 source, u32 flag)) {
    const u32 flag_byte = flag & (0xFFu);
    return call_address(game, flag_byte == 0u ? 0x08B56E20u : 0x08B56EC0u, {matrices, source, flag_byte}).v0;
}

// Puts in `target` the inverse of the matrix at `source` (the same place, often), or leaves it as it was when the determinant is 0.
//
// The inverse is the matrix of the cofactors, turned over its diagonal, by 1 / determinant. The cofactors of the first row come from three numbers of the other
// columns each; the others from the 2x2 determinants of two columns, which two rows of the result share.
GT_FUNCTION(0x08B57F2Cu, invert_matrix, Void, (Game &game, u32 target, u32 source)) {
    const math::Matrix from = math::load_matrix(game, source);
    const auto &column = from.column;

    // The cofactors of the first row, without their signs: the determinant of the other three columns, without their first number.
    const auto cofactor = [](const math::Vector &a, const math::Vector &b, const math::Vector &c) {
        const float one_way = math::dot3({a.y * b.z, a.w * b.y, a.z * b.w}, {c.w, c.z, c.y});
        const float other_way = math::dot3({a.w * b.z, a.z * b.y, a.y * b.w}, {c.y, c.w, c.z});
        return one_way - other_way;
    };
    const float first = column[0].x * cofactor(column[1], column[2], column[3]), second = column[1].x * cofactor(column[0], column[2], column[3]);
    const float third = column[2].x * cofactor(column[0], column[1], column[3]), fourth = column[3].x * cofactor(column[0], column[1], column[2]);
    const float determinant = 0.0f + first - second + third - fourth;
    if (determinant == 0.0f) return;

    // By another column, this matrix of the 2x2 determinants of columns `a` and `b` gives a row of cofactors.
    const auto of_two = [](const math::Vector &a, const math::Vector &b) -> math::Matrix {
        const float xy = a.x * b.y - b.x * a.y, zw = a.z * b.w - b.z * a.w, yw = a.y * b.w - b.y * a.w;
        const float yz = a.y * b.z - b.y * a.z, wx = a.w * b.x - b.w * a.x, zx = a.z * b.x - b.z * a.x;
        return {{{{0.0f, zw, yw, yz}, {zw, 0.0f, wx, zx}, {-yw, wx, 0.0f, xy}, {yz, -zx, xy, 0.0f}}}};
    };
    const math::Matrix last_two = of_two(column[2], column[3]), first_two = of_two(column[0], column[1]);
    math::Matrix cofactors = math::transposed({{{math::transform(last_two, column[1]), math::transform(last_two, column[0]),
                                                 math::transform(first_two, column[3]), math::transform(first_two, column[2])}}});
    for (u32 i = 0u; i < 4u; ++i) {  // every other sign, as on a chessboard
        math::Vector &one = cofactors.column[i];
        if (i % 2u == 0u) one.y = -one.y, one.w = -one.w;
        else one.x = -one.x, one.z = -one.z;
    }
    const float inverse = 1.0f / determinant;
    for (math::Vector &one : cofactors.column) one = one * inverse;
    math::store(game, target, cofactors);
}

} // namespace gt::game
