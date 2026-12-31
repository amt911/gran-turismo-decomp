// The four stacks of matrices, their products and their inverses.
#include "gt/functions/08B5.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08B5.hpp"
#include "gt/vfpu.hpp"

#include <bit>
#include <utility>

namespace gt::game {

using namespace structured;
using render::Pending;

namespace {

// What `mfv` reads from the vector unit. It passes through a spare word of the frame, which gets its old value back.
u32 vector_scalar(Game &game, u32 scalar, u32 spare) {
    const u32 kept = word(game, spare);
    vfpu::store_scalar(game.rt, game.ctx, scalar, spare);
    const u32 bits = word(game, spare);
    put(game, spare, kept);
    return bits;
}

// Multiplies the current matrix by a rotation about one axis through the angle f12
// (degrees; the angle is reduced modulo 4 turns of 0.25 with vf2iz, then vrot builds sine and cosine into two columns of the identity)
// and marks what is out of date. v0 is the constant 0x3C360B61 (the angle scale, left by the original).
u32 rotate_current_matrix(Game &game, Ptr<render::Matrices> block, float value, u32 identity_column, u32 first_column, u32 first_pattern, u32 second_column, u32 second_pattern) {
    const u32 angle = std::bit_cast<u32>(value);
    const u32 matrix = block->top[block->stack];
    const u32 unsent = block->unsent_word | block->touches_unsent_word;
    vfpu::move_to(game.ctx, angle, 0x08u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 3u, column, matrix + 16u * column);
    vfpu::unit(game.ctx, identity_column, 4u);
    block->unsent_word = unsent;
    vfpu::unit(game.ctx, 3u, 4u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 0x28u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x48u, 0x08u, 0x28u, 1u);
    vfpu::load_half(game.ctx, 0x08u, 0x3400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x28u, 0x48u, 0x08u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 0x28u, 0x28u, 0u, 1u);
    vfpu::int_to_float(game.ctx, 0x28u, 0x28u, 0u, 1u);
    vfpu::load_half(game.ctx, 0x08u, 0x4400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x28u, 0x28u, 0x08u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x48u, 0x48u, 0x28u, 1u);
    vfpu::rotation(game.ctx, first_column, 0x48u, 4u, first_pattern);
    vfpu::rotation(game.ctx, second_column, 0x48u, 4u, second_pattern);
    vfpu::matrix_multiply(game.ctx, 4u, 0x2Cu, 0u, 4u);
    block->stale |= block->touches_stale;
    for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 4u + column, matrix + 16u * column);
    return 0x3C360B61u;   // the constant the original leaves in v0
}

} // namespace

// Box visibility test (box in the VFPU, block = the graphics library's command block): the eight corners go through the block's
// current matrix into clip coordinates; 0 when some clip plane has every corner outside it, 1 otherwise. Matrix 4 columns are kept.
GT_FUNCTION(0x08B55BC0u, is_box_visible, Word, (Game &game, Ptr<render::Matrices> block)) {
    // VFPU register numbers
    constexpr u32 kC000 = 0x00u;
    constexpr u32 kC010 = 0x01u;
    constexpr u32 kC020 = 0x02u;
    constexpr u32 kC400 = 0x10u;
    constexpr u32 kC410 = 0x11u;
    constexpr u32 kE100 = 0x24u;
    constexpr u32 kS000 = 0x00u;
    constexpr u32 kS001 = 0x20u;
    constexpr u32 kS010 = 0x01u;
    constexpr u32 kS011 = 0x21u;
    constexpr u32 kS012 = 0x41u;
    constexpr u32 kS400 = 0x10u;
    constexpr u32 kS401 = 0x30u;
    constexpr u32 kS402 = 0x50u;
    constexpr u32 kS410 = 0x11u;
    constexpr u32 kS411 = 0x31u;
    constexpr u32 kS412 = 0x51u;
    constexpr u32 kCorners[8][3] = {
        {kS400, kS401, kS402}, {kS410, kS411, kS412}, {kS400, kS401, kS412}, {kS410, kS411, kS402},
        {kS400, kS411, kS402}, {kS410, kS401, kS412}, {kS400, kS411, kS412}, {kS410, kS401, kS402},
    };
    constexpr u32 kSignBytes = 0x00808080u;
    constexpr u32 kReplicateW = 0xFFu;
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{31u, 0x0u}});
    vfpu::store_quad(game.rt, game.ctx, kC410, frame.at(0x20u));
    vfpu::unary(game.ctx, 0u, kC410, kC010, 4u);
    vfpu::store_quad(game.rt, game.ctx, kC400, frame.at(0x10u));
    vfpu::unary(game.ctx, 0u, kC400, kC000, 4u);
    const u32 matrix = get_projection_world_matrix(game, block);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, matrix + 0x10u * column);
    u32 plus_mask = kSignBytes;   // of (w + x, w + y, w + z, 2w): lane 3 carries the sign of w
    u32 minus_mask = kSignBytes;  // of (w - x, w - y, w - z, 0): lane 3 is never negative
    u32 visible = 0u;
    for (u32 corner = 0u; corner < 8u; ++corner) {
        // The first corner's difference goes to C010, the other seven's to C020.
        const u32 difference = corner == 0u ? kC010 : kC020;
        vfpu::unary(game.ctx, 0u, kS010, kCorners[corner][0], 1u);
        vfpu::unary(game.ctx, 0u, kS011, kCorners[corner][1], 1u);
        vfpu::unary(game.ctx, 0u, kS012, kCorners[corner][2], 1u);
        vfpu::transform(game.ctx, kC000, kE100, kC010, 4u, 3u);
        vfpu::prefix(game.ctx, 0u, kReplicateW);
        vfpu::binary(game.ctx, vfpu::Binary::Sub, difference, kC000, kC000, 4u);
        vfpu::prefix(game.ctx, 0u, kReplicateW);
        vfpu::binary(game.ctx, vfpu::Binary::Add, kC000, kC000, kC000, 4u);
        vfpu::pack_ints(game.ctx, 1u, kS000, kC000, 4u);
        vfpu::pack_ints(game.ctx, 1u, kS001, difference, 4u);
        minus_mask &= vector_scalar(game, kS001, frame.at(0x4u));
        plus_mask &= vector_scalar(game, kS000, frame.at(0x4u));
        if ((plus_mask | minus_mask) == 0u) {
            visible = 1u;
            break;
        }
    }
    vfpu::load_quad(game.rt, game.ctx, kC410, frame.at(0x20u));
    vfpu::load_quad(game.rt, game.ctx, kC400, frame.at(0x10u));
    return visible;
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

// 0x08B55F14 (a0 = an object, f12 = degrees): the 4x4 matrix at +0xD00 + 4 * word(+0xD10) is multiplied by a rotation about
// the third axis (the angle in quarter turns, reduced modulo 4 first: vrot gives the sine and cosine in C000 / C010, C020 and
// C030 are the unit vectors) and stored back; the words at +0xD18 / +0xD1C are OR'ed with +0xD20 / +0xD24. v0 = 0x3C360B61.
GT_FUNCTION(0x08B55F14u, rotate_current_matrix_z, Word, (Game &game, Ptr<render::Matrices> self, float angle)) {
    const u32 angle_bits = std::bit_cast<u32>(angle);
    const u32 index = self->stack;
    const u32 flags_a = self->unsent_word;
    const u32 extra_a = self->touches_unsent_word;
    const u32 matrix = self->top[index];
    vfpu::move_to(game.ctx, angle_bits, 0x08u);                       // mtv S200
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 0x0Cu + column, matrix + 0x10u * column);
    vfpu::unit(game.ctx, 0x02u, 4u);                                  // vidt.q C020
    self->unsent_word = flags_a | extra_a;
    vfpu::unit(game.ctx, 0x03u, 4u);                                  // vidt.q C030
    vfpu::move_to(game.ctx, 0x3C360B61u, 0x28u);                      // mtv S201 (1 / 90)
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x48u, 0x08u, 0x28u, 1u);  // vmul.s S202, S200, S201
    vfpu::load_half(game.ctx, 0x08u, 0x3400u);                        // vfim.s S200, 0.25
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x28u, 0x48u, 0x08u, 1u);  // vmul.s S201, S202, S200
    vfpu::float_to_int(game.ctx, 17u, 0x28u, 0x28u, 0u, 1u);          // vf2iz.s S201, S201, 0
    vfpu::int_to_float(game.ctx, 0x28u, 0x28u, 0u, 1u);               // vi2f.s S201, S201, 0
    vfpu::load_half(game.ctx, 0x08u, 0x4400u);                        // vfim.s S200, 4
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x28u, 0x28u, 0x08u, 1u);  // vmul.s S201, S201, S200
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x48u, 0x48u, 0x28u, 1u);  // vsub.s S202, S202, S201
    vfpu::rotation(game.ctx, 0x00u, 0x48u, 4u, 4u);                   // vrot.q C000, S202, [C, S, 0, 0]
    vfpu::rotation(game.ctx, 0x01u, 0x48u, 4u, 17u);                  // vrot.q C010, S202, [-S, C, 0, 0]
    vfpu::matrix_multiply(game.ctx, 0x04u, 0x2Cu, 0x00u, 4u);         // vmmul.q M100, E300 (encoded 0x2C), M000
    self->stale |= self->touches_stale;
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0x04u + column, matrix + 0x10u * column);
    return 0x3C360B61u;
}

GT_FUNCTION(0x08B55FB0u, PspLists_rotate_z, Word, (Game &game, float angle)) {
    render_state->pending |= Pending::Matrices;
    return rotate_current_matrix_z(game, address_of(render_state->matrices), angle);
}

// Rotates the current matrix of the stack at a0 by f12 degrees and marks it dirty.
GT_FUNCTION(0x08B55FD0u, rotate_current_matrix_y, Word, (Game &game, Ptr<render::Matrices> stack, float value)) {
    const u32 angle = std::bit_cast<u32>(value);
    const u32 index = stack->stack;
    const u32 flags = stack->unsent_word;
    const u32 mask = stack->touches_unsent_word;
    const u32 matrix = stack->top[index];
    const u32 dirty = flags | mask;
    vfpu::move_to(game.ctx, angle, 8u);
    vfpu::load_quad(game.rt, game.ctx, 12u, matrix);
    vfpu::load_quad(game.rt, game.ctx, 13u, matrix + 0x10u);
    vfpu::load_quad(game.rt, game.ctx, 14u, matrix + 0x20u);
    vfpu::load_quad(game.rt, game.ctx, 15u, matrix + 0x30u);
    vfpu::unit(game.ctx, 1u, 4u);
    stack->unsent_word = dirty;
    vfpu::unit(game.ctx, 3u, 4u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 40u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 8u, 40u, 1u);
    vfpu::load_half(game.ctx, 8u, 0x3400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 40u, 72u, 8u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 40u, 40u, 0u, 1u);
    vfpu::int_to_float(game.ctx, 40u, 40u, 0u, 1u);
    vfpu::load_half(game.ctx, 8u, 0x4400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 40u, 40u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 72u, 72u, 40u, 1u);
    vfpu::rotation(game.ctx, 0u, 72u, 4u, 24u);
    vfpu::rotation(game.ctx, 2u, 72u, 4u, 2u);
    vfpu::matrix_multiply(game.ctx, 4u, 44u, 0u, 4u);
    const u32 other_flags = stack->stale;
    const u32 other_mask = stack->touches_stale;
    const u32 other_dirty = other_flags | other_mask;
    stack->stale = other_dirty;
    vfpu::store_quad(game.rt, game.ctx, 4u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 5u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 6u, matrix + 0x20u);
    vfpu::store_quad(game.rt, game.ctx, 7u, matrix + 0x30u);
    return 0x3C360B61u;
}

// PspLists_rotate_y: sets bit 1 of the state block's flag word (+0x6C) and tail-calls rotate_current_matrix_y(0x08D6D0E0).
GT_FUNCTION(0x08B5606Cu, PspLists_rotate_y, Word, (Game &game, float angle)) {
    u32 pending_flags = 0u;
    pending_flags = render_state->pending | Pending::Matrices;
    render_state->pending = pending_flags;
    return rotate_current_matrix_y(game, address_of(render_state->matrices), angle);
}

// 0x08B5608C rotates in the plane of the columns 1 and 2 ([0, C, S] and [0, -S, C]); the same routine with columns 0 and 1 is 0x08B55F14,
// which no synthetic case reached and is left recompiled.
GT_FUNCTION(0x08B5608Cu, rotate_current_matrix_x, Word, (Game &game, Ptr<render::Matrices> block, float angle)) {
    return rotate_current_matrix(game, block, angle, 0u, 1u, 9u, 2u, 22u);
}

GT_FUNCTION(0x08B56128u, PspLists_rotate_x, Word, (Game &game, float angle)) {
    render_state->pending |= Pending::Matrices;
    return rotate_current_matrix_x(game, address_of(render_state->matrices), angle);
}

// Rotates the current matrix of the stack at a0 by f12 degrees around the axis (f13, f14, f15) and marks it dirty.
GT_FUNCTION(0x08B56148u, rotate_current_matrix_about_axis, Void, (Game &game, Ptr<render::Matrices> stack, float value, float rotation_axis_x, float rotation_axis_y, float rotation_axis_z)) {
    const u32 index = stack->stack;
    const u32 flags = stack->unsent_word;
    const u32 other_flags = stack->stale;
    const u32 mask = stack->touches_unsent_word;
    const u32 other_mask = stack->touches_stale;
    const u32 matrix = stack->top[index];
    const u32 dirty = flags | mask;
    const u32 other_dirty = other_flags | other_mask;
    vfpu::load_quad(game.rt, game.ctx, 12u, matrix);
    vfpu::load_quad(game.rt, game.ctx, 13u, matrix + 0x10u);
    vfpu::load_quad(game.rt, game.ctx, 14u, matrix + 0x20u);
    vfpu::load_quad(game.rt, game.ctx, 15u, matrix + 0x30u);
    const u32 axis_x = std::bit_cast<u32>(rotation_axis_x);
    stack->unsent_word = dirty;
    vfpu::move_to(game.ctx, axis_x, 9u);
    const u32 axis_y = std::bit_cast<u32>(rotation_axis_y);
    stack->stale = other_dirty;
    vfpu::move_to(game.ctx, axis_y, 41u);
    const u32 angle = std::bit_cast<u32>(value);
    const u32 axis_z = std::bit_cast<u32>(rotation_axis_z);
    vfpu::move_to(game.ctx, angle, 8u);
    vfpu::move_to(game.ctx, axis_z, 73u);
    vfpu::dot(game.ctx, 105u, 9u, 9u, 3u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 40u);
    vfpu::unary(game.ctx, 17u, 105u, 105u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 72u, 8u, 40u, 1u);
    vfpu::scale(game.ctx, 9u, 9u, 105u, 3u);
    vfpu::load_half(game.ctx, 8u, 0x3400u);
    vfpu::vector_init(game.ctx, 105u, 1u, false);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 40u, 72u, 8u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 40u, 40u, 0u, 1u);
    vfpu::int_to_float(game.ctx, 40u, 40u, 0u, 1u);
    vfpu::load_half(game.ctx, 8u, 0x4400u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 40u, 40u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 72u, 72u, 40u, 1u);
    vfpu::vector_init(game.ctx, 104u, 1u, true);
    vfpu::rotation(game.ctx, 8u, 72u, 2u, 1u);
    vfpu::unary(game.ctx, 2u, 72u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 104u, 104u, 40u, 1u);
    vfpu::scale(game.ctx, 10u, 9u, 104u, 3u);
    vfpu::unary(game.ctx, 0u, 4u, 40u, 1u);
    vfpu::scale(game.ctx, 32u, 9u, 10u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 5u, 72u, 73u, 1u);
    vfpu::scale(game.ctx, 33u, 9u, 42u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 6u, 8u, 41u, 1u);
    vfpu::scale(game.ctx, 34u, 9u, 74u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 36u, 8u, 73u, 1u);
    vfpu::unit(game.ctx, 35u, 4u);
    vfpu::unary(game.ctx, 0u, 37u, 40u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 38u, 72u, 9u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 68u, 72u, 41u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 69u, 8u, 9u, 1u);
    vfpu::unary(game.ctx, 0u, 70u, 40u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 32u, 32u, 36u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 33u, 33u, 37u, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 34u, 34u, 38u, 3u);
    vfpu::matrix_multiply(game.ctx, 8u, 44u, 0u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 8u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 9u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 10u, matrix + 0x20u);
    vfpu::store_quad(game.rt, game.ctx, 11u, matrix + 0x30u);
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
    const u32 matrix = self->top[self->stack];
    vfpu::move_to(game.ctx, std::bit_cast<u32>(scale_x), 0u);        // mtv v0, S000
    vfpu::load_quad(game.rt, game.ctx, 2u, matrix);                           // lv.q C020, 0x0
    vfpu::move_to(game.ctx, std::bit_cast<u32>(scale_y), 32u);       // mtv a1, S001
    vfpu::load_quad(game.rt, game.ctx, 3u, matrix + 0x10u);                   // lv.q C030, 0x10
    vfpu::load_quad(game.rt, game.ctx, 1u, matrix + 0x20u);                   // lv.q C010, 0x20
    vfpu::move_to(game.ctx, std::bit_cast<u32>(scale_z), 64u);       // mtv a1, S002
    const u32 low = self->unsent_word;
    const u32 high = self->stale;
    vfpu::scale(game.ctx, 1u, 1u, 64u, 4u);                              // vscl.q C010, C010, S002
    const u32 extra_low = self->touches_unsent_word;
    vfpu::scale(game.ctx, 2u, 2u, 0u, 4u);                               // vscl.q C020, C020, S000
    const u32 extra_high = self->touches_stale;
    vfpu::scale(game.ctx, 3u, 3u, 32u, 4u);                              // vscl.q C030, C030, S001
    self->unsent_word = low | extra_low;
    self->stale = high | extra_high;
    vfpu::store_quad(game.rt, game.ctx, 1u, matrix + 0x20u);
    vfpu::store_quad(game.rt, game.ctx, 2u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 3u, matrix + 0x10u);
    // The registers the asm leaves behind on the exit: a1 = f14's bits (the last `mfc1 a1, f14`), a2 = the
    // second word of the first OR, a3 = the second word of the second OR, t0 = the matrix pointer.
}

GT_FUNCTION(0x08B562E0u, PspLists_scale, Void, (Game &game, float x, float y, float z)) {
    render_state->pending |= Pending::Matrices;
    scale_matrix(game, address_of(render_state->matrices), x, y, z);
}

// 0x08B56300: transforms (f12, f13, f14, 1) by the current matrix's transpose (vhtfm4 C010, E100, C000) and stores it as the
// matrix's fourth column (+0x30); merges the pending words; v0 ends as the bits of f14, v1 as the merged high word.
GT_FUNCTION(0x08B56300u, translate_matrix_2, Word, (Game &game, Ptr<render::Matrices> block, float translation_x, float translation_y, float translation_z)) {
    u32 result = 0u;
    const u32 matrix = block->top[block->stack];
    vfpu::move_to(game.ctx, std::bit_cast<u32>(translation_x), 0x00u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, matrix + 16u * column);
    vfpu::move_to(game.ctx, std::bit_cast<u32>(translation_y), 0x20u);
    vfpu::move_to(game.ctx, std::bit_cast<u32>(translation_z), 0x40u);
    {
        const u32 low = block->unsent_word | block->touches_unsent_word;
        const u32 high = block->stale | block->touches_stale;
        block->unsent_word = low;
        block->stale = high;
    }
    result = std::bit_cast<u32>(translation_z);   // mfc1 v0, f14 after the merge: v0 ends as the third float's bits
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 3u);
    vfpu::store_quad(game.rt, game.ctx, 1u, matrix + 0x30u);
    return result;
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
    const u32 matrix = block->top[block->stack];
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 0u, column, matrix + 16u * column);
    {
        const u32 low = block->unsent_word | block->touches_unsent_word;
        const u32 high = block->stale | block->touches_stale;
        block->unsent_word = low;
        block->stale = high;
    }
    for (unsigned row = 0u; row < 4u; ++row) vfpu::store_quad(game.rt, game.ctx, 0x20u + 0u * 4u + row, matrix + 16u * row);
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
    const u32 matrix = block->top[block->stack];
    vfpu::matrix_init(game.ctx, 0u, 4u, 3u);
    {
        const u32 low = block->unsent_word | block->touches_unsent_word;
        const u32 high = block->stale | block->touches_stale;
        block->unsent_word = low;
        block->stale = high;
    }
    for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, matrix + 16u * column);
}

GT_FUNCTION(0x08B56510u, PspLists_load_identity, Void, (Game &game)) {
    render_state->pending |= Pending::Matrices;
    load_identity_2(game, address_of(render_state->matrices));
}

// Loads the unaligned 4x4 matrix of words at `source` into the VFPU registers S000..S033, then calls 0x08B5661C on `self`.
GT_FUNCTION(0x08B56530u, multiply_matrix_unaligned_2, Void, (Game &game, Ptr<render::Matrices> self, u32 source)) {
    for (u32 column = 0u; column < 4u; ++column) {
        for (u32 row = 0u; row < 4u; ++row) {
            const u32 value = unaligned_word(game, source + 0x10u * column + 4u * row);
            vfpu::move_to(game.ctx, value, column + row * 0x20u);
        }
    }
    multiply_current_matrix(game, self);
}

// Sets bit 1 of the graphics state's flag word (0x08D6CE00 + 0x6C, also left in v0) and tail-calls 0x08B56530(0x08D6D0E0, a0).
GT_FUNCTION(0x08B565F8u, PspLists_multiply_matrix_unaligned, Void, (Game &game, u32 matrix)) {
    const u32 flags = render_state->pending | Pending::Matrices;
    render_state->pending = flags;
    multiply_matrix_unaligned_2(game, address_of(render_state->matrices), matrix);
}

// 0x08B5661C (a0 = an object): the 4x4 matrix at the object's +0xD00 + 4 * word(+0xD10) is multiplied by M000
// (vmmul.q M100, M200, M000) and stored back; the words at +0xD18 / +0xD1C are OR'ed with +0xD20 / +0xD24.
GT_FUNCTION(0x08B5661Cu, multiply_current_matrix, Word, (Game &game, Ptr<render::Matrices> self)) {
    constexpr u32 kTransposedMatrix2 = 0x28u;
    const u32 index = self->stack;
    const u32 flags_a = self->unsent_word;
    const u32 flags_b = self->stale;
    const u32 matrix = self->top[index];
    const u32 extra_a = self->touches_unsent_word;
    const u32 extra_b = self->touches_stale;
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 8u + column, matrix + 0x10u * column);
    vfpu::matrix_multiply(game.ctx, 4u, kTransposedMatrix2, 0u, 4u);
    self->unsent_word = flags_a | extra_a;
    self->stale = flags_b | extra_b;
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    return flags_a | extra_a;
}

// 0x08B56674 (self = the command block, a1 = the source): sixteen lv.s (S000,S020,S040,S060,S001,...) of the source's
// 0x40 bytes; the tail jump keeps self / a1 as they are.
GT_FUNCTION(0x08B56674u, multiply_matrix_2, Word, (Game &game, Ptr<render::Matrices> self, u32 source)) {
    for (u32 column = 0u; column != 4u; ++column)
        for (u32 row = 0u; row != 4u; ++row)
            vfpu::load_scalar(game.rt, game.ctx, column + row * 0x20u, source + 0x10u * column + 4u * row);
    return multiply_current_matrix(game, self);
}

// PspLists_multiply_matrix(x): bit 1 of the flags, then multiply_matrix_2(block, x).
GT_FUNCTION(0x08B566BCu, PspLists_multiply_matrix, Word, (Game &game, u32 matrix)) {
    render_state->pending |= Pending::Matrices;
    return multiply_matrix_2(game, address_of(render_state->matrices), matrix);
}

// 0x08B566E0 (a1 = four matrix columns): loads VFPU C000..C030 from a1 and tail calls multiply_current_matrix.
GT_FUNCTION(0x08B566E0u, func_08B566E0, Void, (Game &game, Ptr<render::Matrices> self, u32 matrix)) {
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 0u, column, matrix + 0x10u * column);
    multiply_current_matrix(game, self);
}

// (a0, out, transpose_word, flag_word, t0): the matrix 0x08B56FAC(a0, t0, flag_word & 0xFF) returns, written to the unaligned `out`, as it is
// when the low byte of transpose_word is 0, else transposed.
GT_FUNCTION(0x08B566F8u, get_matrix_unaligned, Void, (Game &game, Ptr<render::Matrices> self, u32 out, u32 transpose_word, u32 flag_word, u32 source)) {
    const u32 transpose = transpose_word & 0xFFu;
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const u32 matrix = get_matrix_or_inverse(game, self, source, flag);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, matrix + 0x10u * column);
    // C000.. are registers 0..3, the rows R000.. are 0x20..0x23.
    const u32 first = transpose != 0u ? 0x20u : 0x00u;
    for (u32 line = 0u; line < 4u; ++line) {
        vfpu::store_quad_left(game.rt, game.ctx, first + line, out + 0x10u * line + 0xCu);
        vfpu::store_quad_right(game.rt, game.ctx, first + line, out + 0x10u * line);
    }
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
    const u32 index = self->stack;
    const u32 source = self->top[index];
    ; // lw $v1, 0xD00($v0): v1 stays the record pointer at exit
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, source);
    vfpu::load_column(game.rt, game.ctx, 0u, 1u, source + 0x10u);
    vfpu::load_column(game.rt, game.ctx, 0u, 2u, source + 0x20u);
    vfpu::load_column(game.rt, game.ctx, 0u, 3u, source + 0x30u);
    vfpu::store_quad_left(game.rt, game.ctx, 0u, destination + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 0u, destination);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, destination + 0x1Cu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, destination + 0x10u);
    vfpu::store_quad_left(game.rt, game.ctx, 2u, destination + 0x2Cu);
    vfpu::store_quad_right(game.rt, game.ctx, 2u, destination + 0x20u);
    vfpu::store_quad_left(game.rt, game.ctx, 3u, destination + 0x3Cu);
    vfpu::store_quad_right(game.rt, game.ctx, 3u, destination + 0x30u);
}

GT_FUNCTION(0x08B567F4u, PspLists_store_matrix, Void, (Game &game, u32 out)) {
    store_matrix_2(game, address_of(render_state->matrices), out);
}

// a0 = the object, a1 = a matrix: copies it to the current entry ([a0 + 0xD00 + 4 * [a0 + 0xD10]]) and merges the
// dirty bits of +0xD20 / +0xD24 into +0xD18 / +0xD1C.
GT_FUNCTION(0x08B56804u, load_aligned_matrix, DoubleWord, (Game &game, Ptr<Object_08B56804> self, u32 source)) {
    const u32 depth = self->depth;
    u32 low = self->low;
    u32 high = self->high;
    const u32 extraLow = self->extra_low;
    const u32 extraHigh = self->fD24;
    low |= extraLow;
    high |= extraHigh;
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, source + 0x10u * column);
    self->low = low;
    self->high = high;
    const u32 target = self->targets[depth];
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, column, target + 0x10u * column);
    return pair(low, high);
}

// load_aligned_matrix for a source that need not be 16-byte aligned: sixteen lv.s.
GT_FUNCTION(0x08B56858u, load_matrix_2, Word, (Game &game, Ptr<render::Matrices> self, u32 source)) {
    const u32 depth = self->stack;
    u32 low = self->unsent_word;
    u32 high = self->stale;
    const u32 extraLow = self->touches_unsent_word;
    const u32 extraHigh = self->touches_stale;
    const u32 target = self->top[depth];
    low |= extraLow;
    high |= extraHigh;
    for (u32 column = 0u; column < 4u; ++column)
        for (u32 row = 0u; row < 4u; ++row)
            vfpu::load_scalar(game.rt, game.ctx, column + row * 0x20u, source + 0x10u * column + 4u * row);
    self->unsent_word = low;
    self->stale = high;
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, column, target + 0x10u * column);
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
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, source);
    vfpu::load_column(game.rt, game.ctx, 0u, 1u, source + 0x10u);
    vfpu::load_column(game.rt, game.ctx, 0u, 2u, source + 0x20u);
    vfpu::load_column(game.rt, game.ctx, 0u, 3u, source + 0x30u);
    const u32 next = source + 0x40u;
    vfpu::store_quad(game.rt, game.ctx, 0u, source + 0x40u);
    vfpu::store_quad(game.rt, game.ctx, 1u, source + 0x50u);
    vfpu::store_quad(game.rt, game.ctx, 2u, source + 0x60u);
    vfpu::store_quad(game.rt, game.ctx, 3u, source + 0x70u);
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
    u32 high = self->stale;
    u32 low = self->unsent_word;
    const u32 source = self->world;
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, source + 0x10u * column);
    low |= 0x01C001C0u;
    high |= 0x01C00180u;
    vfpu::store_quad(game.rt, game.ctx, 0x00u, address_of(self->kept_world));
    self->unsent_word = low;
    vfpu::store_quad(game.rt, game.ctx, 0x01u, address_of(self->kept_world.column[1u]));
    vfpu::store_quad(game.rt, game.ctx, 0x02u, address_of(self->kept_world.column[2u]));
    self->stale = high;
    vfpu::store_quad(game.rt, game.ctx, 0x03u, address_of(self->kept_world.column[3u]));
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
        {
            u32 address = frame.at(0u);
            for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 0u, column, address + 16u * column);
        }
        vfpu::load_scalar(game.rt, game.ctx, 4u, address_of(block->fD38));
        vfpu::scale(game.ctx, 4u, 2u, 4u, 4u);
        vfpu::vector_init(game.ctx, 2u, 4u, false);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 3u, 3u, 4u, 4u);
        {
            u32 address = address_of(block->f7C0);
            for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
        }
    }
    return address_of(block->f7C0);
}

GT_FUNCTION(0x08B56B10u, get_projection_fourth_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x1000u) == 0u) return address_of(block->projection_fourth);
    const u32 left_matrix = block->projection;
    const u32 right_matrix = block->fourth;
    block->stale = flags & ~0x1000u;
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, right_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = address_of(block->projection_fourth);
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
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
    vfpu::matrix_init(game.ctx, 0u, 4u, 3u);
    for (unsigned column = 0u; column < 4u; ++column) {
        vfpu::store_quad(game.rt, game.ctx, column, address_of(block->identity) + 16u * column);
        vfpu::store_quad(game.rt, game.ctx, column, address_of(block->kept_world) + 16u * column);
        vfpu::store_quad(game.rt, game.ctx, column, address_of(block->inverse[6u]) + 16u * column);
    }
}

GT_FUNCTION(0x08B56C34u, get_projection_world_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x10u) == 0u) return address_of(block->projection_world);
    const u32 left_matrix = block->projection;
    const u32 right_matrix = block->world;
    block->stale = flags & ~0x10u;
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, right_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = address_of(block->projection_world);
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
    }
    return address_of(block->projection_world);
}

GT_FUNCTION(0x08B56C94u, get_texture_world_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x20u) == 0u) return address_of(block->texture_world);
    const u32 left_matrix = block->texture;
    const u32 right_matrix = block->world;
    block->stale = flags & ~0x20u;
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, right_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = address_of(block->texture_world);
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
    }
    return address_of(block->texture_world);
}

// 0x08B56CF4: when bit 8 is set, matrix at +0x780 = *(+0xD04) x the matrix at +0x700 (vmmul M000, E200, M100).
GT_FUNCTION(0x08B56CF4u, get_projection_kept_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x100u) == 0u) return address_of(block->projection_kept);
    const u32 left_matrix = block->projection;
    {
        u32 address = address_of(block->kept_world);
        for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, address + 16u * column);
    }
    block->stale = flags & ~0x100u;
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = address_of(block->projection_kept);
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
    }
    return address_of(block->projection_kept);
}

// 0x08B56D4C (a0 = object): with bit 10 of the word at +0xD1C set, clears it, takes the matrix 0x08B56A88(object) and the
// one at *(object + 0xD00), multiplies them (vmmul.q M000, E200, M100) and stores the four columns at +0x840 .. +0x870;
// v0 = object + 0x800 either way. The earlier draft loaded the second matrix into C000..C030 instead of C100..C130 and
// multiplied M200 (the untransposed operand), so C000 and the stored matrix came out zero.
GT_FUNCTION(0x08B56D4Cu, update_combined_matrix, Word, (Game &game, Ptr<render::Matrices> self)) {
    constexpr u32 kTransposedMatrix2 = 0x28u;
    GT_FRAME(0x10u);
    const u32 flags = self->stale;
    const u32 cleared = flags & ~0x400u;
    ;  // `ins $v1, $zero, 10, 1`, in the branch's delay slot
    if ((flags & 0x400u) != 0u) {
        self->stale = cleared;  // the jal's delay slot
        const u32 matrix = get_flattened_ortho_matrix(game, self);
        for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 8u + column, matrix + 0x10u * column);
        const u32 other = self->world;
        for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, other + 0x10u * column);
        vfpu::matrix_multiply(game.ctx, 0u, kTransposedMatrix2, 4u, 4u);
        for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, column, address_of(self->fourth_world) + 0x10u * column);
    }
    return address_of(self->f7C0_world);
}

GT_FUNCTION(0x08B56DC0u, get_fourth_world_matrix, Word, (Game &game, Ptr<render::Matrices> block)) {
    const u32 flags = block->stale;
    if ((flags & 0x800u) == 0u) return address_of(block->fourth_world);
    const u32 left_matrix = block->fourth;
    const u32 right_matrix = block->world;
    block->stale = flags & ~0x800u;
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, right_matrix + 16u * column);
    vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
    {
        u32 address = address_of(block->fourth_world);
        for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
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
        const u32 left_matrix = get_inverse_matrix(game, block, 6u);
        for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 2u, column, left_matrix + 16u * column);
        {
            u32 address = block->world;
            for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, address + 16u * column);
        }
        vfpu::matrix_multiply(game.ctx, 0u, 0x28u, 4u, 4u);
        {
            u32 address = address_of(block->since_kept);
            for (unsigned column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, game.ctx, 0u * 4u + column, address + 16u * column);
        }
    }
    return address_of(block->since_kept);
}

GT_FUNCTION(0x08B56FACu, get_matrix_or_inverse, Word, (Game &game, Ptr<render::Matrices> matrices, u32 source, u32 flag)) {
    const u32 flag_byte = flag & (0xFFu);
    return call_address(game, flag_byte == 0u ? 0x08B56E20u : 0x08B56EC0u, {matrices, source, flag_byte}).v0;
}

// Puts in `target` the inverse of the matrix at `source` (the same place, often), or leaves it as it was when the determinant is 0. The vector unit's registers
// are written as `C120`: matrix 1, column 2, from row 0 on; `R120` is a row.
//
// The inverse is the matrix of the cofactors, turned over its diagonal, by 1 / determinant. The cofactors of the first row come from three numbers of the other
// columns each; the others from the 2x2 determinants of two columns, which two rows of the result share.
GT_FUNCTION(0x08B57F2Cu, invert_matrix, Void, (Game &game, u32 target, u32 source)) {
    using vfpu::Binary;
    auto &ctx = game.ctx;
    // The order of the numbers that a prefix takes from a register, and with which sign (0: a zero).
    constexpr u32 kXzyw = 0xD8u, kYxzw = 0xE1u, kZyxw = 0xC6u;
    constexpr u32 k0zyy = 0x1058u, k0wwz = 0x10BCu, kX0wz = 0x20B0u, kY0xx = 0x2001u;
    constexpr u32 kXyzwMinusYw = 0xA00E4u, kXyzwMinusY = 0x200E4u;
    constexpr u32 kKeepXz = 0x500u, kKeepYw = 0xA00u;  // numbers of the target that are not written
    const auto order = [&](u32 of_source, u32 of_target) { vfpu::prefix(ctx, 0u, of_source), vfpu::prefix(ctx, 1u, of_target); };

    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, ctx, column, source + 16u * column);

    // Rows 1 to 3 of two of the other columns, multiplied crosswise (C100-C130 one way, C200-C230 the other), and by the third column.
    constexpr u32 kOthers[4][3] = {{0x41u, 0x42u, 0x43u}, {0x40u, 0x42u, 0x43u}, {0x40u, 0x41u, 0x43u}, {0x40u, 0x41u, 0x42u}};
    for (const auto &[first_register, way] : {std::pair{4u, kXzyw}, {8u, kZyxw}}) {
        for (u32 column = 0u; column < 4u; ++column) {
            order(way, kYxzw);
            vfpu::binary(ctx, Binary::Mul, first_register + column, kOthers[column][0], kOthers[column][1], 3u);
        }
        for (u32 column = 0u; column < 4u; ++column) {
            vfpu::prefix(ctx, 1u, way == kXzyw ? kZyxw : kXzyw);
            vfpu::dot(ctx, first_register + column, first_register + column, kOthers[column][2], 3u);
        }
    }
    vfpu::binary(ctx, Binary::Sub, 0x24u, 0x24u, 0x28u, 4u);  // R100: the cofactors, without their signs
    vfpu::binary(ctx, Binary::Mul, 0x25u, 0x20u, 0x24u, 4u);  // R101: by the first row
    vfpu::prefix(ctx, 0u, kXyzwMinusYw);
    vfpu::sum(ctx, 0x08u, 0x25u, 4u);  // S200: the determinant
    constexpr u32 kIsZero = 8u;
    vfpu::compare(ctx, 0x08u, 0x08u, 1u, kIsZero);
    const u32 determinant = ctx.vfpu_scalar_bits(0x08u);
    if (vfpu::condition(ctx, 0u)) return;

    // The 2x2 determinants of columns `a` and `b`, laid out in matrix 1 so that by another column they give a row of cofactors.
    const auto two_rows = [&](u32 a, u32 b, u32 row, u32 by_first, u32 by_second) {
        order(k0zyy, k0wwz);
        vfpu::binary(ctx, Binary::Mul, 4u, a, b, 4u);
        order(kX0wz, kY0xx);
        vfpu::binary(ctx, Binary::Mul, 5u, a, b, 4u);
        order(k0zyy, k0wwz);
        vfpu::binary(ctx, Binary::Mul, 6u, b, a, 4u);
        order(kX0wz, kY0xx);
        vfpu::binary(ctx, Binary::Mul, 7u, b, a, 4u);
        vfpu::binary(ctx, Binary::Sub, 4u, 4u, 6u, 4u);
        vfpu::binary(ctx, Binary::Sub, 5u, 5u, 7u, 4u);
        vfpu::unary(ctx, 0u, 0x66u, 0x24u, 2u);
        vfpu::unary(ctx, 0u, 0x67u, 0x05u, 2u);
        vfpu::prefix(ctx, 0u, kXyzwMinusY);
        vfpu::unary(ctx, 0u, 0x64u, 0x44u, 3u);
        vfpu::prefix(ctx, 0u, kXyzwMinusY);
        vfpu::unary(ctx, 0u, 0x65u, 0x45u, 2u);
        vfpu::transform(ctx, row, 0x24u, by_first, 4u, 4u);
        vfpu::transform(ctx, row + 1u, 0x24u, by_second, 4u, 4u);
    };
    two_rows(2u, 3u, 0x28u, 1u, 0u);
    two_rows(0u, 1u, 0x2Au, 3u, 2u);

    for (u32 column = 0u; column < 4u; ++column) {  // every other sign, as on a chessboard
        vfpu::prefix(ctx, 2u, column % 2u == 0u ? kKeepXz : kKeepYw);
        vfpu::unary(ctx, 2u, 8u + column, 8u + column, 4u);
    }
    vfpu::move_to(ctx, determinant, 0u);
    vfpu::unary(ctx, 16u, 0u, 0u, 1u);  // 1 / determinant
    vfpu::matrix_scale(ctx, 0x28u, 0x28u, 0u, 4u);
    for (u32 column = 0u; column < 4u; ++column) vfpu::store_quad(game.rt, ctx, 8u + column, target + 16u * column);
}

} // namespace gt::game
