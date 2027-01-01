// What the graphics library asks of the card, against the word that the PSP's chip reads for it: the numbers are written out here as they are in the game's
// own code, and every argument goes through values that do not fit, which the word must cut.
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <random>

#include "gt/render/gpu.hpp"

namespace gpu = gt::render::gpu;
using u32 = std::uint32_t;

namespace {
int failures = 0;
void same(const char *what, u32 got, u32 expected) {
    if (got == expected || ++failures > 20) return;
    std::printf("%s: %08X, and it must be %08X\n", what, got, expected);
}
#define SAME(number, value, ...) same(#__VA_ARGS__, __VA_ARGS__, (number) << 24 | ((value) & 0xFFFFFFu))
}  // namespace

int main() {
    std::mt19937 random(1);
    for (int turn = 0; turn < 20000; ++turn) {
        const u32 a = random(), b = random(), c = random(), d = random();
        const u32 light = random() % 4u, axis = random() % 3u, size = random() % 8u;
        const float f = std::bit_cast<float>(a);
        const u32 test = (c & 0xFFu) << 16 | (b & 0xFFu) << 8 | (a & 7u), pair = (b & 0x3FFu) << 10 | (a & 0x3FFu);
        const u32 top = (a >> 24) << 16, row = top | (b & 0x7FFu);

        SAME(0x9Cu, a, gpu::picture(a)); SAME(0x9Du, row, gpu::picture_row(a, b)); SAME(0xD2u, a & 3u, gpu::picture_format(a));
        SAME(0x9Eu, a, gpu::depth_picture(a)); SAME(0x9Fu, row, gpu::depth_row(a, b));
        SAME(0x15u, pair, gpu::region_start(a, b)); SAME(0x16u, pair, gpu::region_end(a, b));
        SAME(0xD4u, pair, gpu::scissor_start(a, b)); SAME(0xD5u, pair, gpu::scissor_end(a, b));
        SAME(0x42u + axis, a >> 8, gpu::screen_scale(axis, f)); SAME(0x45u + axis, a >> 8, gpu::screen_centre(axis, f));
        SAME(0x4Cu, a & 0xFFFFu, gpu::screen_offset_x(a)); SAME(0x4Du, a & 0xFFFFu, gpu::screen_offset_y(a));
        SAME(0xD6u, a, gpu::depth_lowest(a)); SAME(0xD7u, a, gpu::depth_highest(a));
        SAME(0xD3u, a, gpu::clear(a)); SAME(0xD3u, 0u, gpu::clear_ends());
        SAME(0xDBu, test, gpu::alpha_test(a, b, c)); SAME(0xDCu, test, gpu::stencil_test(a, b, c));
        SAME(0xDDu, (c & 7u) << 16 | (b & 7u) << 8 | (a & 7u), gpu::stencil_action(a & 7u, b & 7u, c & 7u));
        SAME(0xDEu, a & 7u, gpu::depth_test(a)); SAME(0xE7u, a & 1u, gpu::depth_written((a & 1u) == 0u)); SAME(0xE8u, ~a, gpu::colour_written(a));
        SAME(0xDFu, (c & 7u) << 8 | (b & 0xFu) << 4 | (a & 0xFu), gpu::blend(a, b & 0xFu, c));
        SAME(0xE0u, a, gpu::blend_colour_a(a)); SAME(0xE1u, a, gpu::blend_colour_b(a));
        SAME(0x50u, a & 1u, gpu::smooth_shading(a)); SAME(0x9Bu, a & 1u, gpu::front_face(a)); SAME(0x53u, a & 7u, gpu::material_from_vertex(a));
        SAME(0x54u, a, gpu::material_emitted(a)); SAME(0x55u, a, gpu::material_ambient(a)); SAME(0x56u, a, gpu::material_diffuse(a));
        SAME(0x57u, a, gpu::material_specular(a)); SAME(0x58u, a, gpu::material_alpha(a)); SAME(0x5Bu, a >> 8, gpu::material_shine(f));
        SAME(0x5Cu, a, gpu::ambient_colour(a)); SAME(0x5Du, a, gpu::ambient_alpha(a)); SAME(0x5Eu, a & 1u, gpu::separate_specular(a));
        SAME(0x18u + light, 0u, gpu::light_on(light)); SAME(0x5Fu + light, (b & 3u) << 8 | 1u, gpu::light_kind(light, b & 3u));
        SAME(0x63u + light * 3u + axis, a >> 8, gpu::light_position(light, axis, f)); SAME(0x6Fu + light * 3u + axis, a >> 8, gpu::light_direction(light, axis, f));
        SAME(0xCFu, a, gpu::fog_colour(a)); SAME(0xCDu, a >> 8, gpu::fog_end(f)); SAME(0xCEu, a >> 8, gpu::fog_scale(f));
        SAME(0xA0u + size, a, gpu::texture(size, a)); SAME(0xA8u + size, row, gpu::texture_row(size, a, b));
        SAME(0xB8u + size, (b & 0xFFu) << 8 | (a & 0xFFu), gpu::texture_size(size, a & 0xFFu, b & 0xFFu));
        SAME(0x48u, a >> 8, gpu::texture_scale_u(f)); SAME(0x49u, a >> 8, gpu::texture_scale_v(f));
        SAME(0x4Au, a >> 8, gpu::texture_offset_u(f)); SAME(0x4Bu, a >> 8, gpu::texture_offset_v(f));
        SAME(0xB0u, a, gpu::palette(a)); SAME(0xB1u, top, gpu::palette_top(a));
        SAME(0xE2u + light, (d & 15u) << 12 | (c & 15u) << 8 | (b & 15u) << 4 | (a & 15u), gpu::dither(light, a & 15u, b & 15u, c & 15u, d & 15u));
        SAME(0xB2u, a, gpu::copy_from(a)); SAME(0xB3u, top | 0x100u, gpu::copy_from_row(a, 0x100u));
        SAME(0xB4u, a, gpu::copy_to(a)); SAME(0xB5u, top | 0x10u, gpu::copy_to_row(a, 0x10u));
        SAME(0xEBu, pair, gpu::copy_from_place(a, b)); SAME(0xECu, pair, gpu::copy_to_place(a, b));
        SAME(0xEEu, ((b - 1u) & 0x3FFu) << 10 | ((a - 1u) & 0x3FFu), gpu::copy_size(a, b));
        SAME(0xEAu, 0u, gpu::copy_start()); SAME(0xCCu, 0u, gpu::wait_for_textures());
        SAME(0x01u, a, gpu::vertices(a)); SAME(0x12u, a, gpu::vertex_format(a)); SAME(0x2Cu + (b & 1u), a >> 8, gpu::morph(b & 1u, f));
        SAME(0x3Cu, 0u, gpu::view_matrix_starts()); SAME(0x3Du, a >> 8, gpu::view_matrix(f)); SAME(0x13u, a >> 8, gpu::offset(a));
        SAME(0x0Au, a, gpu::call(a)); SAME(0x08u, a, gpu::jump(a)); SAME(0x0Bu, 0u, gpu::return_to_caller());
        SAME(0x0Fu, 0u, gpu::finish()); SAME(0x0Cu, 0u, gpu::end());
    }
    std::printf("gpu words: %s\n", failures == 0 ? "ok" : "WRONG");
    return failures == 0 ? 0 : 1;
}
