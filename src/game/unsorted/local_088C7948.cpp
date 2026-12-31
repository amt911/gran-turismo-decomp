// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/transforms.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

u32 sprite_colour(float raw, float limit) {
    float value = 255.0f;
    if (raw < limit) {
        const float unit = hot::psp_mul(raw, 0.125f);
        if (unit < 0.0f) {
            value = 0.0f;
        } else if (!(1.0f < unit)) {
            value = hot::psp_mul(unit, 255.0f);
        }
    }
    u32 bits;
    if (value >= 2147483648.0f) {
        bits = static_cast<u32>(trunc_w_s(value - 2147483648.0f)) | 0x80000000u;
    } else {
        bits = static_cast<u32>(trunc_w_s(value));
    }
    return bits < 0x100u ? (bits << 24) | 0x00FFFFFFu : 0xFFFFFFFFu;
}

} // namespace

// 0x088C7948 (a0 ignored, a1 = four vertices, flag_word = flag): the sprite quad with alpha from raw / 8, the second vertex variant
// when the low byte of flag_word is set.
GT_FUNCTION(0x088C7948u, draw_sprite_quad, Void, (Game &game, Ptr<Object_088C7948>, Ptr<Object_088C7948_1> vertices, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x90u);
    vertices->fC = 1.0f;
    render::transform_vector_with(game, 0u, frame.at(0u), vertices, 0u, 0u);
    render::transform_vector_with(game, 1u, frame.at(0x10u), frame.at(0u), 0u, 0u);
    const u32 colour = sprite_colour(float_at(game, frame.at(0x18u)), 8.0f);
    const Ptr<Object_088C7948_out> out = render::take_vertices(game, 0x60u);
    render::select_matrices(game, 0u);
    const u32 projected = frame.at(0x20u);
    for (u32 index = 0u; index != 4u; ++index) {
        vertices[index].fC = 1.0f;
        render::transform_vector(game, projected + index * 0x10u, vertices + index * 0x10u);
    }
    // Four 0x18-byte vertices (u, v, colour, x, y, z). `out` may be any address, so loads and stores keep the original order.
    const auto copy = [&](u32 to, u32 from) { put(game, out + to, word(game, frame.at(from))); };
    out->first_colour = colour;
    if (flag == 0u) {
        out->first_u = 1.0f;
        out->first_v = 1.0f;
        copy(0xCu, 0x20u);
        copy(0x10u, 0x24u);
        const u32 z0 = word(game, frame.at(0x28u));
        out->second_u = 0.0f;
        out->first_z = z0;
        out->second_v = 1.0f;
        out->second_colour = colour;
        copy(0x24u, 0x30u);
        copy(0x28u, 0x34u);
        const u32 z1 = word(game, frame.at(0x38u));
        out->third_u = 1.0f;
        out->second_z = z1;
        out->third_v = 0.0f;
        out->third_colour = colour;
        copy(0x3Cu, 0x50u);
        copy(0x40u, 0x54u);
        const u32 z2 = word(game, frame.at(0x58u));
        out->fourth_colour = colour;
        out->third_z = z2;
        out->fourth_u = 0.0f;
    } else {
        out->first_u = 0.0f;
        out->first_v = 1.0f;
        copy(0xCu, 0x20u);
        copy(0x10u, 0x24u);
        const u32 z0 = word(game, frame.at(0x28u));
        out->second_u = 1.0f;
        out->first_z = z0;
        out->second_v = 1.0f;
        out->second_colour = colour;
        copy(0x24u, 0x30u);
        copy(0x28u, 0x34u);
        const u32 z1 = word(game, frame.at(0x38u));
        out->third_u = 0.0f;
        out->second_z = z1;
        out->third_v = 0.0f;
        out->third_colour = colour;
        copy(0x3Cu, 0x50u);
        copy(0x40u, 0x54u);
        const u32 z2 = word(game, frame.at(0x58u));
        out->fourth_u = 1.0f;
        out->third_z = z2;
        out->fourth_colour = colour;
    }
    out->fourth_v = 0.0f;
    copy(0x54u, 0x40u);
    copy(0x58u, 0x44u);
    copy(0x5Cu, 0x48u);
    render::push_matrix(game);
    render::load_identity(game);
    render::set_vertices(game, out);
    render::set_vertex_format(game, 0u, 0u, 0x103u, 0u, 3u, 0x103u);
    render::draw_vertices(game, 4u, 4u);
    render::pop_matrix(game);
}

} // namespace gt::game
