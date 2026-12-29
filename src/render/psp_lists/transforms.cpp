// A point through the matrices of the moment.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// 0x08B5A558 (w = 1) and 0x08B5A5E0 (w = 0): the same for a point a2 and the matrix 0x08B56FAC gives for (a0 = matrix, t0 != 0), with the
// plain matrix (vtfm4 M100) when transposed is non-zero and the transpose (E100, after the plain one has run) otherwise.
void transform_point(Game &game, u32 matrix_source, u32 target, u32 point, u32 transposed, u32 inverted, bool homogeneous_one) {
    const u32 plain = transposed & 0xFFu;
    const u32 flag = inverted & 0xFFu;
    GT_FRAME(0x10u);
    const u32 matrix = func_08B56FAC(game, address_of(render_state->matrices), matrix_source, flag != 0u ? 1u : 0u);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, matrix + 16u * column);
    vfpu::load_scalar(game.rt, game.ctx, 0x00u, point);
    vfpu::load_scalar(game.rt, game.ctx, 0x20u, point + 4u);
    vfpu::load_scalar(game.rt, game.ctx, 0x40u, point + 8u);
    vfpu::vector_init(game.ctx, 0x60u, 1u, homogeneous_one);
    vfpu::transform(game.ctx, 1u, 0x04u, 0u, 4u, 4u);
    if (plain == 0u) vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, target + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, target);
}

u32 current_matrix() {
    return render_state->matrices.top[render_state->matrices.stack];
}

// Appends to the list the four commands that draw the vertices at `vertices` (BASE, VADDR, the
// vertex type and the primitive), moves the write pointer past them and returns where they were written.
static u32 append_draw_644(Ptr<render::State> state, u32 vertices, u32 vertex_type, u32 primitive) {
    const Ptr<render::List> list = state->list;
    list->word[0] = render::base_of(vertices);
    list->word[1] = render::command(render::Command::Vertices, vertices);
    list->word[2] = vertex_type;
    list->word[3] = primitive;
    state->list = list + 0x10u;
    return list;
}

} // namespace

GT_FUNCTION(0x08B5A558u, PspLists_transform_point_with, Void, (Game &game, u32 which, u32 out, u32 point, u32 transposed, u32 inverted)) {
    transform_point(game, which, out, point, transposed, inverted, true);
}

GT_FUNCTION(0x08B5A5E0u, PspLists_transform_direction_with, Void, (Game &game, u32 which, u32 out, u32 direction, u32 transposed, u32 inverted)) {
    transform_point(game, which, out, direction, transposed, inverted, false);
}

// PspLists_transform_vector_with(a0, out, v, transpose, t0 = flag): out = M x v for the 4x4 matrix func_08B56FAC(0x08D6D0E0, a0,
// (t0 & 0xFF) != 0) returns, M taken as stored (vtfm4.q C010, M100, C000, in the bnez's delay slot, so always) and,
// when the low byte of `transpose` is 0, transposed after it (E100), as the asm does.
GT_FUNCTION(0x08B5A668u, PspLists_transform_vector_with, Void, (Game &game, u32 which, u32 out, u32 vector, u32 transposed, u32 inverted)) {
    const u32 transpose = transposed & 0xFFu;
    GT_FRAME(0x10u);
    const u32 invert_flag = inverted & (0xFFu);
    const u32 matrix = func_08B56FAC(game, address_of(render_state->matrices), which, invert_flag != 0u ? 1u : 0u);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, vector + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x04u, 0u, 4u, 4u);
    if (transpose == 0u) vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// 0x08B5A6F0: a1 -> (x, y, z, 1) transformed by the matrix 0x08B56EC0 gives for the shared block (transposed, vtfm4 E100) and
// written to the unaligned buffer a0.
GT_FUNCTION(0x08B5A6F0u, PspLists_transform_point_back, Void, (Game &game, u32 out, u32 point)) {
    GT_FRAME(0x10u);
    const u32 matrix = func_08B56EC0(game, address_of(render_state->matrices), render_state->matrices.stack);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, matrix + 16u * column);
    vfpu::load_scalar(game.rt, game.ctx, 0x00u, point);
    vfpu::load_scalar(game.rt, game.ctx, 0x20u, point + 4u);
    vfpu::load_scalar(game.rt, game.ctx, 0x40u, point + 8u);
    vfpu::vector_init(game.ctx, 0x60u, 1u, true);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// PspLists_transform_point(out, p): out = the first three lanes of current matrix x (p, 1).
GT_FUNCTION(0x08B5A75Cu, PspLists_transform_point, Void, (Game &game, Ptr<Vector4> out, u32 point)) {
    const u32 matrix = current_matrix();
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, point + 4u * row);
    vfpu::vector_init(game.ctx, 0x60u, 1u, true);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, out);
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, out + 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, out + 8u);
}

// PspLists_transform_point_to_vector(out, p): out = current matrix x (p, 1) (vtfm4.q C010, E100, C000 with S003 = 1), stored svl / svr.
GT_FUNCTION(0x08B5A7A8u, PspLists_transform_point_to_vector, Void, (Game &game, u32 out, Ptr<Object_088F7BE8> point)) {
    const u32 matrix = current_matrix();
    for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, point + 4u * row);
    vfpu::vector_init(game.ctx, 0x60u, 1u, true);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// PspLists_transform_vector(out, v): out = current matrix x v (a 4-vector), stored svl / svr.
GT_FUNCTION(0x08B5A7F0u, PspLists_transform_vector, Void, (Game &game, u32 out, u32 vector)) {
    const u32 matrix = current_matrix();
    for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, vector + 4u * row);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// PspLists_set_colour_from(f12..f15 = r, g, b, a): the colour clamped to [0, 1], scaled by 255, rounded and packed into bytes
// (vsat0, vfim 255, vscl, vf2in 23, vi2uc), stored as the word at 0x08D6D0C4.
GT_FUNCTION(0x08B5A838u, PspLists_set_colour_from, Word, (Game &game, float red, float green, float blue, float alpha)) {
    gt::vfpu::move_to(game.ctx, bits_of(red), 0x01u);
    gt::vfpu::move_to(game.ctx, bits_of(green), 0x21u);
    gt::vfpu::move_to(game.ctx, bits_of(blue), 0x41u);
    gt::vfpu::move_to(game.ctx, bits_of(alpha), 0x61u);
    gt::vfpu::unary(game.ctx, 4u, 0u, 1u, 4u);
    gt::vfpu::load_half(game.ctx, 1u, 0x5BF8u);
    gt::vfpu::scale(game.ctx, 0u, 0u, 1u, 4u);
    gt::vfpu::float_to_int(game.ctx, 16u, 0u, 0u, 23u, 4u);
    gt::vfpu::pack_ints(game.ctx, 0u, 0u, 0u, 4u);
    gt::vfpu::store_scalar(game.rt, game.ctx, 0u, address_of(render_state->colour));
    return lui_of(address_of(render_state->colour));
}

// Draws with the current colour between the 2D points a0 and a1 (two floats each, z = 0): two vertices below the pointer
// at state+0x60 and their draw commands. Returns the address of the commands.
GT_FUNCTION(0x08B5A878u, func_08B5A878, Word, (Game &game, Ptr<Object_08B5A878> from, Ptr<Object_08B5A878_1> to)) {
    const Ptr<render::State> state = &render_state;
    GT_FRAME(0x10u);
    const u32 dirty = state->pending;
    if (dirty != 0u) func_08B59118(game, state, dirty);
    const Ptr<Object_08B552EC_end> end = Ptr<Object_08B552EC_end>(state->vertices_top);
    const u32 color = state->colour;
    const Ptr<Object_08B552EC_end> first = end - 0x20u;
    const Ptr<Object_08B5A878_second> second = end - 0x10u;
    state->vertices_top = first;
    first->f0 = color;
    first->f4 = from->f0;
    const float from_y = from->f4;
    first->fC = 0.0f;
    first->f8 = from_y;
    second->f0 = color;
    second->f4 = to->f0;
    const float to_y = to->f4;
    second->fC = 0u;
    second->f8 = to_y;
    return append_draw_644(state, first, render::command(Command::VertexFormat, 0x00019Cu), render::draw(6u, 2u));
}

} // namespace gt::game
