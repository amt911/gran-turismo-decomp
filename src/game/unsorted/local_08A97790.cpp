// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;
using render::Command;

namespace {

constexpr u32 kVertexCursor_r185 = data_08D6CE60;
constexpr u32 kGraphicsState_r185 = &g_08D6CE00;
constexpr u32 lane_r185(u32 column, u32 index) { return column + index * 0x20u; }
constexpr u32 kDisplayList_r185 = &g_08D6CE5C;

namespace vfpu {
// The original's compile-time vector operations: the generic source-prefix helper differs for constant-plus-absolute lanes.
template <u32 Destination, u32 Source, u32 Length>
void move_exact(auto &context) {
    float lanes[4]{};
    context.template read_vfpu_vector_with_source_prefix_ct<Source, Length, 0u>(lanes);
    context.template write_vfpu_vector_with_destination_prefix_ct<Destination, Length>(lanes);
}
template <u32 Destination, u32 Source, u32 Target, u32 Length>
void dot_exact(auto &context) {
    context.template execute_vfpu_vdot_ct<Destination, Source, Target, Length>();
}
inline void load_scalar(auto &runtime, auto &context, u32 scalar, u32 address) {
    ::gt::vfpu::load_scalar(runtime, context, scalar, address);
}
inline void vector_init(auto &context, u32 destination, u32 length, bool one) {
    ::gt::vfpu::vector_init(context, destination, length, one);
}
inline void store_quad_left(auto &runtime, auto &context, u32 vector, u32 address) {
    ::gt::vfpu::store_quad_left(runtime, context, vector, address);
}
inline void store_quad_right(auto &runtime, auto &context, u32 vector, u32 address) {
    ::gt::vfpu::store_quad_right(runtime, context, vector, address);
}
} // namespace vfpu

enum class Store { Word, Half, Byte, Float };

u32 store_virtual_at_14(Game &game, u32 self, u32 holder, u32 name, u32 offset, u32 slot, Store kind) {
    GT_FRAME(0x10u);
    const u32 object = word(game, holder + offset);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult result = call_virtual(game, object, slot, {object});
    switch (kind) {
    case Store::Word: put(game, self + 0x14u, result.v0); break;
    case Store::Half: put16(game, self + 0x14u, result.v0); break;
    case Store::Byte: put8(game, self + 0x14u, result.v0); break;
    case Store::Float: put_float(game, self + 0x14u, result.f0); break;
    }
    return result.v0;
}

} // namespace

// func_08AB18FC with other constants:
GT_FUNCTION(0x08A97790u, func_08A97790, Word, (Game &game, Ptr<Object_08A9737C> self, u32 holder)) {
    return store_virtual_at_14(game, self, holder, text_08CB2298, 0u, 0x30u, Store::Byte);
}

// func_08AB18FC with other constants:
GT_FUNCTION(0x08AB18FCu, func_08AB18FC, Word, (Game &game, Ptr<Object_08AB133C> self, u32 holder)) {
    return store_virtual_at_14(game, self, holder, text_08CB3AF0, 0u, 0x44u, Store::Byte);
}

// Draws `count` (a2) 2D points (a3, 8 bytes each) through the 3x3 matrix a1 as the primitive a0: takes count 16-byte vertices
// from the top of the graphics state's vertex area, puts the commands that draw them in the display list and returns the
// advanced list pointer (0 when count is 0).
GT_FUNCTION(0x08B53898u, func_08B53898, Void, (Game &game, u32 primitive, u32 matrix, u32 count, u32 points)) {
    if (count == 0u) return;
    const u32 vertices = word(game, kVertexCursor_r185) - count * 16u;
    put(game, kVertexCursor_r185, vertices);

    vfpu::move_exact<0x01u, 0x00u, 4u>(game.ctx);                                  // vmov.q C010, C000
    vfpu::load_scalar(game.rt, game.ctx, 0x02u, kGraphicsState_r185 + 0x2C4u);     // lv.s S020, 0x2C4
    vfpu::load_scalar(game.rt, game.ctx, 0x00u, matrix);
    vfpu::load_scalar(game.rt, game.ctx, lane_r185(0x00u, 1u), matrix + 0xCu);
    vfpu::load_scalar(game.rt, game.ctx, lane_r185(0x00u, 2u), matrix + 0x18u);
    vfpu::vector_init(game.ctx, lane_r185(0x02u, 3u), 1u, false);                  // vzero.s S023
    vfpu::load_scalar(game.rt, game.ctx, lane_r185(0x01u, 0u), matrix + 4u);
    vfpu::vector_init(game.ctx, lane_r185(0x03u, 2u), 1u, true);                   // vone.s S032
    vfpu::load_scalar(game.rt, game.ctx, lane_r185(0x01u, 1u), matrix + 0x10u);
    vfpu::load_scalar(game.rt, game.ctx, lane_r185(0x01u, 2u), matrix + 0x1Cu);
    vfpu::move_exact<0x04u, 0x00u, 4u>(game.ctx);                                  // vmov.q C100, C000
    if (signed_of(count) > 0) {
        u32 vertex = vertices;
        for (u32 i = 0u; i < count; ++i, vertex += 0x10u) {
            vfpu::move_exact<0x00u, 0x03u, 4u>(game.ctx);                          // vmov.q C000, C030
            vfpu::load_scalar(game.rt, game.ctx, lane_r185(0x00u, 0u), points);
            vfpu::load_scalar(game.rt, game.ctx, lane_r185(0x00u, 1u), points + 4u);
            points += 8u;
            vfpu::move_exact<0x03u, 0x00u, 4u>(game.ctx);                          // vmov.q C030, C000
            vfpu::dot_exact<0x22u, 0x04u, 0x03u, 3u>(game.ctx);
            vfpu::dot_exact<0x42u, 0x01u, 0x03u, 3u>(game.ctx);
            vfpu::store_quad_left(game.rt, game.ctx, 0x02u, vertex + 0xCu);
            vfpu::store_quad_right(game.rt, game.ctx, 0x02u, vertex);
        }
    }
    const Ptr<Object_08B53898_list> list = word(game, kDisplayList_r185);
    const u32 base = render::base_of(vertices);
    const u32 address = render::command(Command::Vertices, vertices);
    const u32 vertex_type = render::command(Command::VertexFormat, 0x00019Cu);
    const u32 prim = render::draw(primitive, count);
    list->f0 = base;
    list->f4 = address;
    list->f8 = vertex_type;
    list->fC = prim;
    put(game, kDisplayList_r185, list + 0x10u);
}

} // namespace gt::game
