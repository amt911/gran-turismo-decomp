// What a draw is made with, with names: where it draws, how it mixes, which texture, fog and light. The game's graphics library changes it, and each draw takes
// it as it is at that moment. `apply` is the only place where a command of the PSP's graphics chip becomes one of these fields.
//
// The matrices are apart (lcs::GeTransformState): they come one number at a time, with a place that goes on, and the renderer has always had them with a name.
// A colour is red in the low byte, as the game keeps it.
#pragma once

#include "gt/render/commands.hpp"

#include <array>
#include <cstdint>

namespace gt::render {

struct DrawState {
    struct Target {
        std::uint32_t address = 0x04000000u, stride = 0u, format = 0u;  // the picture, in the video memory
        bool operator==(const Target &) const = default;
    };
    struct Scissor {
        std::int32_t x0 = 0, y0 = 0, x1 = 0, y1 = 0;
        bool whole = true;  // no end was given: as wide as the picture, and the 272 lines of the screen
        bool operator==(const Scissor &) const = default;
    };
    struct Region {  // of the screen, for a box that is looked at to know whether something is seen
        std::uint32_t x0 = 0u, y0 = 0u, x1 = 1023u, y1 = 1023u;
        bool operator==(const Region &) const = default;
    };
    struct Clear {
        bool on = false, colour = false, alpha = false, depth = false;
        bool operator==(const Clear &) const = default;
    };
    struct Blend {
        bool on = false;
        std::uint32_t source = 0u, destination = 0u, operation = 0u;
        std::uint32_t fixed_source = 0u, fixed_destination = 0u;
        bool operator==(const Blend &) const = default;
    };
    struct Test {  // of the alpha or of the stencil
        bool on = false;
        std::uint32_t comparison = 0u, value = 0u, mask = 0u;
        bool operator==(const Test &) const = default;
    };
    struct StencilAction {
        std::uint32_t fails = 0u, depth_fails = 0u, passes = 0u;
        bool operator==(const StencilAction &) const = default;
    };
    struct Depth {
        std::uint32_t address = 0x04000000u, stride = 0u;  // the picture of depths
        bool test = false, write = true;
        std::uint32_t comparison = 0u;
        bool operator==(const Depth &) const = default;
    };
    struct Fog {
        bool on = false;
        std::uint32_t colour = 0u;
        float end = 0.0f, slope = 0.0f;
        bool operator==(const Fog &) const = default;
    };
    struct TextureSize {  // one of the eight, 0 the biggest
        std::uint32_t address = 0u, row = 1u, width = 1u, height = 1u;
        bool operator==(const TextureSize &) const = default;
    };
    struct Palette {
        std::uint32_t address = 0u, format = 0u, shift = 0u, mask = 0u, first = 0u;
        bool operator==(const Palette &) const = default;
    };
    struct Texture {
        bool on = false, in_blocks = false;
        std::uint32_t format = 0u, smallest = 0u;  // `smallest`: the number of the last size
        std::array<TextureSize, 8> sizes{};
        Palette palette{};
        bool small_linear = false, between_sizes_linear = false, has_sizes = false, big_linear = false;
        bool clamp_u = false, clamp_v = false;
        std::uint32_t size_from = 0u;  // how the size is chosen; 1: always the one that `size_more` says
        std::int32_t size_more = 0;    // sixteenths of a size
        float size_slope = 0.0f;
        std::uint32_t function = 0u, colour = 0u;
        bool with_alpha = false, twice = false;
        std::uint32_t mapping = 0u, mapping_from = 0u;
        std::array<std::uint32_t, 2> shade_lights{};
        std::array<float, 2> scale{}, offset{};
        bool operator==(const Texture &) const = default;
    };
    struct Screen {  // from the picture's space to the screen
        std::array<float, 3> scale{}, centre{};
        std::array<float, 2> offset{};
        bool depth_clip = false, cull = false, counter_clockwise = false, flat = true;
        bool operator==(const Screen &) const = default;
    };
    struct Material {
        std::uint32_t from_vertex = 0u;  // bit 0 ambient, 1 diffuse, 2 specular
        std::uint32_t ambient = 0u, diffuse = 0u, specular = 0u, emitted = 0u, alpha = 0u;
        float shine = 0.0f;
        bool operator==(const Material &) const = default;
    };
    struct Light {
        bool on = false;
        std::uint32_t gives = 0u, kind = 0u;  // `kind`: 0 from afar, 1 a point, 2 or more a spot
        std::array<float, 3> position{}, direction{}, weakens{};
        float exponent = 0.0f, cutoff = 0.0f;
        std::uint32_t ambient = 0u, diffuse = 0u, specular = 0u;
        bool operator==(const Light &) const = default;
    };

    std::uint32_t vertex_format = 0u;
    bool on_screen = false;  // the vertices are points of the screen already
    bool normals_reversed = false;
    Target target{};
    Scissor scissor{};
    Region region{};
    Clear clear{};
    Blend blend{};
    Test alpha{}, stencil{};
    StencilAction stencil_action{};
    Depth depth{};
    std::uint32_t kept_bits = 0u;  // of each point of the picture, which are not written
    Fog fog{};
    Texture texture{};
    Screen screen{};
    bool lighting = false;
    std::uint32_t ambient = 0u, ambient_alpha = 0u;  // the light of the whole scene
    Material material{};
    std::array<Light, 4> lights{};

    bool operator==(const DrawState &) const = default;
};

// Whether a command changes the state. An address, a draw, a matrix, a copy and the list itself do not, and they are most of what is read.
constexpr bool of_state(Command which) {
    const auto number = static_cast<std::uint32_t>(which);
    return number >= static_cast<std::uint32_t>(Command::VertexFormat) && which != Command::Offset && !(which >= Command::BoneMatrixRow && which <= Command::TextureMatrix) && number < static_cast<std::uint32_t>(Command::CopyStart);
}

// Of the state and nothing else: said again with the value that it has, there is nothing to do. The level of the texture is changed by others too, and who
// writes the textures on the disk looks at the load of the palette.
constexpr bool only_state(Command which) { return of_state(which) && which != Command::TextureLevel && which != Command::PaletteLoad; }

// A command that is not of the state changes nothing.
void apply(DrawState &state, Command which, std::uint32_t value);

} // namespace gt::render
