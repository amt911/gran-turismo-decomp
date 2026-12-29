// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/types/089C.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;
using render::Command;

namespace {

u32 emit_primitive(Game &game, u32 prim, u32 count, u32 vertices, u32 vertex_type) {
    const Ptr<render::List> list = render_state->list;
    const u32 base = render::base_of(vertices);
    const u32 address = render::command(Command::Vertices, vertices);
    const u32 type = render::command(Command::VertexFormat, vertex_type);
    const u32 draw = render::draw(prim, count);
    const u32 end = list + 0x10u;
    list->word[0] = base;
    list->word[1] = address;
    list->word[2] = type;
    list->word[3] = draw;
    render_state->list = end;
    // The registers as the asm leaves them.
    return end;
}

} // namespace

// func_08B53978(prim, uv_matrix, count, uvs, t0 = words, t1 = colors, f12 = alpha): the general form of
// func_08B53898 / func_08B53D2C. With `words` each vertex starts with two of its words (8 bytes a vertex) and is 24 bytes,
// type 0x19F; without, 16 bytes, type 0x19C. With `colors` (four floats a vertex) each vertex's colour is the colour
// clamped to [0, 1] times (255, 255, 255, alpha x 255), packed to bytes (vsat0, vmul, vf2in 23, vi2uc) into the lane
// before (u, v, z); without, the lane holds the float at the state block's +0x2C4 as func_08B53898. count 0 does nothing.
GT_FUNCTION(0x08B53978u, func_08B53978, Void, (Game &game, u32 prim, u32 uv_matrix, u32 count, Ptr<Object_089C5148_3> uvs, Ptr<Object_089C5148_4> words, u32 colors, float f0)) {
    if (count == 0u) return;
    const bool wide = words != 0u;
    const u32 stride = wide ? 24u : 16u;
    const u32 vertices = render_state->vertices_top - count * stride;
    render_state->vertices_top = vertices;
    if (colors != 0u) {
        const u32 alpha = std::bit_cast<u32>(f0);
        vfpu::unary(game.ctx, 0u, 0x01u, 0x00u, 4u);              // vmov.q C010, C000
        vfpu::unary(game.ctx, 0u, 0x02u, 0x00u, 4u);              // vmov.q C020, C000
        if (wide) {
            vfpu::load_scalar(game.rt, game.ctx, 0x01u, uv_matrix);
            vfpu::move_to(game.ctx, alpha, 0x60u);                // mtv S003
            vfpu::load_scalar(game.rt, game.ctx, 0x21u, uv_matrix + 0xCu);
            vfpu::load_scalar(game.rt, game.ctx, 0x41u, uv_matrix + 0x18u);
            vfpu::unary(game.ctx, 0u, 0x04u, 0x00u, 4u);          // vmov.q C100, C000
            vfpu::load_scalar(game.rt, game.ctx, 0x02u, uv_matrix + 4u);
            vfpu::load_half(game.ctx, 0x04u, 0x5BF8u);            // vfim.s S100, 255
            vfpu::load_scalar(game.rt, game.ctx, 0x22u, uv_matrix + 0x10u);
            vfpu::load_half(game.ctx, 0x24u, 0x5BF8u);            // vfim.s S101, 255
            vfpu::load_scalar(game.rt, game.ctx, 0x42u, uv_matrix + 0x1Cu);
            vfpu::load_half(game.ctx, 0x44u, 0x5BF8u);            // vfim.s S102, 255
            vfpu::unary(game.ctx, 0u, 0x05u, 0x01u, 4u);          // vmov.q C110, C010
            vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x64u, 0x64u, 0x04u, 1u);  // vmul.s S103, S103, S100
            vfpu::vector_init(game.ctx, 0x40u, 1u, true);         // vone.s S002
            vfpu::vector_init(game.ctx, 0x63u, 1u, false);        // vzero.s S033 (the blez's delay slot)
            for (u32 i = 0u; i < count && static_cast<s32>(count) > 0; ++i) {
                const u32 at = vertices + 8u + 24u * i;
                vfpu::load_quad(game.rt, game.ctx, 0x01u, colors);     // lv.q C010
                vfpu::load_scalar(game.rt, game.ctx, 0x00u, uvs);
                vfpu::unary(game.ctx, 4u, 0x01u, 0x01u, 4u);      // vsat0.q C010, C010
                vfpu::load_scalar(game.rt, game.ctx, 0x20u, uvs + 4u);
                put(game, at - 8u, bits(words->f0));
                vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x01u, 0x01u, 0x04u, 4u);  // vmul.q C010, C010, C100
                put(game, at - 4u, bits(words->f4));
                colors += 0x10u;
                ++uvs;
                vfpu::float_to_int(game.ctx, 16u, 0x01u, 0x01u, 23u, 4u);  // vf2in.q C010, C010, 23
                vfpu::pack_ints(game.ctx, 0u, 0x03u, 0x01u, 4u);  // vi2uc.q S030, C010
                ++words;
                vfpu::dot(game.ctx, 0x23u, 0x05u, 0x00u, 3u);     // vdot.t S031, C110, C000
                vfpu::dot(game.ctx, 0x43u, 0x02u, 0x00u, 3u);     // vdot.t S032, C020, C000
                vfpu::store_quad_left(game.rt, game.ctx, 0x03u, at + 0xCu);
                vfpu::store_quad_right(game.rt, game.ctx, 0x03u, at);
            }
        } else {
            vfpu::load_scalar(game.rt, game.ctx, 0x01u, uv_matrix);
            vfpu::move_to(game.ctx, alpha, 0x60u);                // mtv S003
            vfpu::load_scalar(game.rt, game.ctx, 0x21u, uv_matrix + 0xCu);
            vfpu::load_scalar(game.rt, game.ctx, 0x41u, uv_matrix + 0x18u);
            vfpu::unary(game.ctx, 0u, 0x04u, 0x00u, 4u);          // vmov.q C100, C000
            vfpu::vector_init(game.ctx, 0x45u, 1u, true);         // vone.s S112
            vfpu::load_half(game.ctx, 0x04u, 0x5BF8u);            // vfim.s S100, 255
            vfpu::load_scalar(game.rt, game.ctx, 0x02u, uv_matrix + 4u);
            vfpu::load_half(game.ctx, 0x24u, 0x5BF8u);            // vfim.s S101, 255
            vfpu::load_scalar(game.rt, game.ctx, 0x22u, uv_matrix + 0x10u);
            vfpu::load_half(game.ctx, 0x44u, 0x5BF8u);            // vfim.s S102, 255
            vfpu::load_scalar(game.rt, game.ctx, 0x42u, uv_matrix + 0x1Cu);
            vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x64u, 0x64u, 0x04u, 1u);  // vmul.s S103, S103, S100
            vfpu::unary(game.ctx, 0u, 0x06u, 0x01u, 4u);          // vmov.q C120, C010
            vfpu::vector_init(game.ctx, 0x63u, 1u, false);        // vzero.s S033 (the blez's delay slot)
            for (u32 i = 0u; i < count && static_cast<s32>(count) > 0; ++i) {
                const u32 at = vertices + 16u * i;
                vfpu::load_quad(game.rt, game.ctx, 0x00u, colors);     // lv.q C000
                vfpu::unary(game.ctx, 0u, 0x01u, 0x05u, 4u);      // vmov.q C010, C110
                vfpu::load_scalar(game.rt, game.ctx, 0x01u, uvs);
                vfpu::unary(game.ctx, 4u, 0x00u, 0x00u, 4u);      // vsat0.q C000, C000
                vfpu::load_scalar(game.rt, game.ctx, 0x21u, uvs + 4u);
                vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x00u, 0x00u, 0x04u, 4u);  // vmul.q C000, C000, C100
                vfpu::unary(game.ctx, 0u, 0x05u, 0x01u, 4u);      // vmov.q C110, C010
                colors += 0x10u;
                ++uvs;
                vfpu::float_to_int(game.ctx, 16u, 0x00u, 0x00u, 23u, 4u);  // vf2in.q C000, C000, 23
                vfpu::pack_ints(game.ctx, 0u, 0x03u, 0x00u, 4u);  // vi2uc.q S030, C000
                vfpu::dot(game.ctx, 0x23u, 0x06u, 0x05u, 3u);     // vdot.t S031, C120, C110
                vfpu::dot(game.ctx, 0x43u, 0x02u, 0x05u, 3u);     // vdot.t S032, C020, C110
                vfpu::store_quad_left(game.rt, game.ctx, 0x03u, at + 0xCu);
                vfpu::store_quad_right(game.rt, game.ctx, 0x03u, at);
            }
        }
    } else {
        vfpu::unary(game.ctx, 0u, 0x01u, 0x00u, 4u);              // vmov.q C010, C000
        if (wide) {
            vfpu::load_scalar(game.rt, game.ctx, 0x00u, uv_matrix);
            vfpu::load_scalar(game.rt, game.ctx, 0x20u, uv_matrix + 0xCu);
            vfpu::load_scalar(game.rt, game.ctx, 0x40u, uv_matrix + 0x18u);
            vfpu::load_scalar(game.rt, game.ctx, 0x02u, address_of(render_state->colour));
        } else {
            vfpu::load_scalar(game.rt, game.ctx, 0x02u, address_of(render_state->colour));
            vfpu::load_scalar(game.rt, game.ctx, 0x00u, uv_matrix);
            vfpu::load_scalar(game.rt, game.ctx, 0x20u, uv_matrix + 0xCu);
            vfpu::load_scalar(game.rt, game.ctx, 0x40u, uv_matrix + 0x18u);
        }
        vfpu::load_scalar(game.rt, game.ctx, 0x01u, uv_matrix + 4u);
        vfpu::vector_init(game.ctx, 0x62u, 1u, false);            // vzero.s S023
        vfpu::vector_init(game.ctx, 0x43u, 1u, true);             // vone.s S032
        vfpu::load_scalar(game.rt, game.ctx, 0x21u, uv_matrix + 0x10u);
        vfpu::load_scalar(game.rt, game.ctx, 0x41u, uv_matrix + 0x1Cu);
        vfpu::unary(game.ctx, 0u, 0x04u, 0x00u, 4u);              // vmov.q C100, C000 (the blez's delay slot)
        for (u32 i = 0u; i < count && static_cast<s32>(count) > 0; ++i) {
            const u32 at = wide ? vertices + 8u + 24u * i : vertices + 16u * i;
            vfpu::unary(game.ctx, 0u, 0x00u, 0x03u, 4u);          // vmov.q C000, C030
            vfpu::load_scalar(game.rt, game.ctx, 0x00u, uvs);
            vfpu::load_scalar(game.rt, game.ctx, 0x20u, uvs + 4u);
            if (wide) {
                put(game, at - 8u, bits(words->f0));
                put(game, at - 4u, bits(words->f4));
                ++words;
            }
            ++uvs;
            vfpu::unary(game.ctx, 0u, 0x03u, 0x00u, 4u);          // vmov.q C030, C000
            vfpu::dot(game.ctx, 0x22u, 0x04u, 0x03u, 3u);         // vdot.t S021, C100, C030
            vfpu::dot(game.ctx, 0x42u, 0x01u, 0x03u, 3u);         // vdot.t S022, C010, C030
            vfpu::store_quad_left(game.rt, game.ctx, 0x02u, at + 0xCu);
            vfpu::store_quad_right(game.rt, game.ctx, 0x02u, at);
        }
    }
    emit_primitive(game, prim, count, vertices, wide ? 0x19Fu : 0x19Cu);
}

} // namespace gt::game
