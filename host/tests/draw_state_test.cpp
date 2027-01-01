// The state of a draw with names (include/gt/render/draw_state.hpp) against the reader of numbers that the renderer has had until now: the same commands, with
// random values, go to both, and after each one what the card would get is the same byte by byte. The reader is in the renderer's source, so the test has it inside.
#include "ge_renderer.cpp"

#include "draw/card_draw.hpp"
#include "gt/render/draw_state.hpp"

#include <random>

namespace {
using gt::render::Command;
using gt::render::DrawState;
int failures = 0;
void check(bool condition, const char *what, unsigned number = 0u) {
    if (condition || ++failures > 20) return;
    std::fprintf(stderr, "FAIL: %s (command %02X)\n", what, number);
}
template <typename T> bool same_bytes(const T &a, const T &b) { return std::memcmp(&a, &b, sizeof(T)) == 0; }

struct Both {
    std::array<std::uint32_t, 256> numbers{};
    DrawState state{};
    void write(std::uint32_t number, std::uint32_t value) {
        numbers[number] = value;
        apply(state, static_cast<Command>(number), value);
    }
    void compare(std::uint32_t number) const {
        lcs::VertexLayout layout{};
        layout.through = (numbers[0x12u] & 0x800000u) != 0u;
        lcs::GeGpuDrawDescriptor was, now;
        lcs::build_draw_state(numbers, layout, was);
        gt::draw::card_draw(state, now);
        check(same_bytes(was, now), "what the card draws with", number);

        for (const bool coloured : {false, true}) {
            const lcs::PreparedLighting light = lcs::prepare_lighting(coloured, numbers);
            check(light.enabled == state.lighting, "the light on", number);
            if (!light.enabled) break;
            check(light.material_update == (coloured ? state.material.from_vertex : 0u), "the colours from the vertex", number);
            const auto colour = [](const lcs::FloatColor &a, std::uint32_t b) {
                return a.r == (b & 0xFFu) / 255.0f && a.g == (b >> 8u & 0xFFu) / 255.0f && a.b == (b >> 16u & 0xFFu) / 255.0f;
            };
            check(light.material_alpha == state.material.alpha / 255.0f && colour(light.material_ambient, state.material.ambient) && colour(light.material_diffuse, state.material.diffuse) &&
                      colour(light.material_specular, state.material.specular) && colour(light.emissive, state.material.emitted), "the material", number);
            check(colour(light.global_ambient, state.ambient) && light.global_ambient.a == state.ambient_alpha / 255.0f, "the light of the scene", number);
            const float shine = state.material.shine;
            check(light.specular_exponent == (!std::isfinite(shine) || shine < 0.0f ? 0.0f : shine), "the shine", number);
            for (std::size_t i = 0; i < 4u; ++i) {
                const auto &a = light.lights[i];
                const auto &b = state.lights[i];
                check(a.enabled == b.on, "a light on", number);
                if (!a.enabled) continue;
                check(a.computation == b.gives && a.type == b.kind && colour(a.ambient, b.ambient) && colour(a.diffuse, b.diffuse) && colour(a.specular, b.specular), "a light", number);
                if (a.type != 0u) check(same_bytes(a.vector, lcs::Vec3{b.position[0], b.position[1], b.position[2]}) &&
                                        same_bytes(a.attenuation, lcs::Vec3{b.weakens[0], b.weakens[1], b.weakens[2]}), "where a light is", number);
                if (a.type >= 2u) check(same_bytes(a.spot_direction, lcs::normalized_or_001({b.direction[0], b.direction[1], b.direction[2]})) &&
                                        a.cutoff == (std::isfinite(b.cutoff) ? b.cutoff : 0.0f) && a.exponent == (!std::isfinite(b.exponent) || b.exponent < 0.0f ? 0.0f : b.exponent), "a spot", number);
            }
        }
        const lcs::GeGpuHardwareTransform screen = lcs::build_gpu_hardware_transform(numbers, {});
        const auto &s = state.screen;
        const float was_screen[] = {screen.viewport_scale_x, screen.viewport_scale_y, screen.viewport_scale_z, screen.viewport_center_x, screen.viewport_center_y, screen.viewport_center_z,
                                    screen.viewport_offset_x, screen.viewport_offset_y, screen.uv_scale_u, screen.uv_scale_v, screen.uv_offset_u, screen.uv_offset_v, screen.fog_end, screen.fog_slope};
        const float now_screen[] = {s.scale[0], s.scale[1], s.scale[2], s.centre[0], s.centre[1], s.centre[2], s.offset[0], s.offset[1],
                                    state.texture.scale[0], state.texture.scale[1], state.texture.offset[0], state.texture.offset[1], state.fog.end, state.fog.slope};
        check(same_bytes(was_screen, now_screen), "from the space to the screen", number);
        check(screen.depth_clip_enabled == s.depth_clip && screen.accept_counter_clockwise == s.counter_clockwise, "the sides and the clip", number);
        check(((numbers[0x1Du] & 1u) != 0u) == s.cull && ((numbers[0x50u] & 1u) == 0u) == s.flat && ((numbers[0x51u] & 1u) != 0u) == state.normals_reversed, "three switches", number);
        check((numbers[0xC0u] & 3u) == state.texture.mapping && (numbers[0xC0u] >> 8u & 3u) == state.texture.mapping_from && (numbers[0xC1u] & 3u) == state.texture.shade_lights[0] &&
                  (numbers[0xC1u] >> 8u & 3u) == state.texture.shade_lights[1], "how the texture is laid", number);
    }
};
} // namespace

int main() {
    std::mt19937 random(20270101u);
    Both both;
    both.compare(0u);  // nothing written yet
    // Every number that there is, also the ones that change no draw, from a state where everything else has any value.
    for (int round = 0; round < 40; ++round)
        for (std::uint32_t number = 0; number < 256u; ++number) {
            both.write(number, random() & 0xFFFFFFu);
            both.compare(number);
        }
    // In any order; half of them with few bits, as the game writes them.
    for (int i = 0; i < 200'000; ++i) {
        const std::uint32_t number = random() & 0xFFu, value = random() & 0xFFFFFFu;
        both.write(number, (random() & 1u) != 0u ? value : value & 0x010103u);
        both.compare(number);
    }
    both.write(0xD5u, 0u);  // the whole width of the picture, which can change after
    both.write(0x9Du, 480u);
    both.compare(0x9Du);

    DrawState state{};  // not the one of before: random bits can be "not a number", which is not equal to itself
    for (const Command which : {Command::Vertices, Command::Draw, Command::Call, Command::End, Command::Base, Command::ViewMatrix, Command::CopyStart, Command::Dither0})
        apply(state, which, 0x123457u);
    check(state == DrawState{}, "what is not of the state changes nothing");
    if (failures == 0) std::puts("draw_state: all checks passed");
    return failures == 0 ? 0 : 1;
}
