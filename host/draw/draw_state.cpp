#include "gt/render/draw_state.hpp"

#include <algorithm>
#include <bit>

namespace gt::render {
namespace {

float number(std::uint32_t value) { return std::bit_cast<float>(value << 8u); }  // without its low 8 bits
constexpr std::uint32_t bits(std::uint32_t value, unsigned first, unsigned count) { return value >> first & ((1u << count) - 1u); }

// Three for each light, one after another.
template <typename Change> void of_light(DrawState &state, std::uint32_t place, Change change) { change(state.lights[place / 3u], place % 3u); }

void texture_use(DrawState::Texture &texture, std::uint32_t value) {
    texture.function = bits(value, 0u, 3u);
    texture.with_alpha = bits(value, 8u, 1u) != 0u;
    texture.twice = bits(value, 16u, 1u) != 0u;
}

// The commands that come in rows: one for each light, for each size of the texture, for each axis.
void apply_to_one_of_several(DrawState &state, Command which, std::uint32_t value) {
    const auto from = [which](Command first) { return static_cast<std::uint32_t>(which) - static_cast<std::uint32_t>(first); };
    const auto within = [&from](Command first, std::uint32_t count) { return from(first) < count; };  // below `first` it goes round, and is large
    const bool on = (value & 1u) != 0u;
    DrawState::Texture &texture = state.texture;
    if (within(Command::Light0, 4u)) { state.lights[from(Command::Light0)].on = on; return; }
    if (within(Command::ScreenScaleX, 3u)) { state.screen.scale[from(Command::ScreenScaleX)] = number(value); return; }
    if (within(Command::ScreenCentreX, 3u)) { state.screen.centre[from(Command::ScreenCentreX)] = number(value); return; }
    if (within(Command::TextureScaleU, 2u)) { texture.scale[from(Command::TextureScaleU)] = number(value); return; }
    if (within(Command::TextureOffsetU, 2u)) { texture.offset[from(Command::TextureOffsetU)] = number(value); return; }
    if (within(Command::ScreenOffsetX, 2u)) { state.screen.offset[from(Command::ScreenOffsetX)] = static_cast<float>(bits(value, 0u, 16u)) / 16.0f; return; }
    if (within(Command::LightType0, 4u)) {
        DrawState::Light &light = state.lights[from(Command::LightType0)];
        light.gives = bits(value, 0u, 2u), light.kind = bits(value, 8u, 2u);
        return;
    }
    if (within(Command::LightPosition0X, 12u)) return of_light(state, from(Command::LightPosition0X), [&](DrawState::Light &light, std::uint32_t axis) { light.position[axis] = number(value); });
    if (within(Command::LightDirection0X, 12u)) return of_light(state, from(Command::LightDirection0X), [&](DrawState::Light &light, std::uint32_t axis) { light.direction[axis] = number(value); });
    if (within(Command::LightWeakens0, 12u)) return of_light(state, from(Command::LightWeakens0), [&](DrawState::Light &light, std::uint32_t power) { light.weakens[power] = number(value); });
    if (within(Command::LightColour0, 12u))
        return of_light(state, from(Command::LightColour0), [&](DrawState::Light &light, std::uint32_t colour) { (colour == 0u ? light.ambient : colour == 1u ? light.diffuse : light.specular) = value; });
    if (within(Command::LightExponent0, 4u)) { state.lights[from(Command::LightExponent0)].exponent = number(value); return; }
    if (within(Command::LightCutoff0, 4u)) { state.lights[from(Command::LightCutoff0)].cutoff = number(value); return; }
    if (within(Command::Texture0, 8u)) {
        std::uint32_t &address = texture.sizes[from(Command::Texture0)].address;
        address = (address & 0x0F000000u) | (value & 0x00FFFFF0u);
        return;
    }
    if (within(Command::TextureWidth0, 8u)) {
        DrawState::TextureSize &size = texture.sizes[from(Command::TextureWidth0)];
        size.row = std::max(1u, bits(value, 0u, 11u));
        size.address = (size.address & 0x00FFFFFFu) | bits(value, 16u, 4u) << 24u;
        return;
    }
    if (within(Command::TextureSize0, 8u)) {
        DrawState::TextureSize &size = texture.sizes[from(Command::TextureSize0)];
        size.width = 1u << bits(value, 0u, 4u), size.height = 1u << bits(value, 8u, 4u);
        return;
    }
}

} // namespace

void apply(DrawState &state, Command which, std::uint32_t value) {
    value &= 0x00FFFFFFu;
    const bool on = (value & 1u) != 0u;
    DrawState::Texture &texture = state.texture;

    switch (which) {
    case Command::VertexFormat: state.vertex_format = value, state.on_screen = bits(value, 23u, 1u) != 0u; break;
    case Command::Lighting: state.lighting = on; break;
    case Command::DepthClip: state.screen.depth_clip = on; break;
    case Command::HideFace: state.screen.cull = on; break;
    case Command::FrontFace: state.screen.counter_clockwise = on; break;
    case Command::SmoothShading: state.screen.flat = !on; break;
    case Command::ReverseNormals: state.normals_reversed = on; break;

    case Command::MaterialFromVertex: state.material.from_vertex = bits(value, 0u, 3u); break;
    case Command::MaterialEmitted: state.material.emitted = value; break;
    case Command::MaterialAmbient: state.material.ambient = value; break;
    case Command::MaterialDiffuse: state.material.diffuse = value; break;
    case Command::MaterialSpecular: state.material.specular = value; break;
    case Command::MaterialAlpha: state.material.alpha = bits(value, 0u, 8u); break;
    case Command::MaterialShine: state.material.shine = number(value); break;
    case Command::AmbientColour: state.ambient = value; break;
    case Command::AmbientAlpha: state.ambient_alpha = bits(value, 0u, 8u); break;

    case Command::Picture: state.target.address = 0x04000000u | (value & 0x001FFFF0u); break;
    case Command::PictureWidth: state.target.stride = value & 0x7FCu; break;
    case Command::Depth: state.depth.address = 0x04000000u | (value & 0x001FFFF0u); break;
    case Command::DepthWidth: state.depth.stride = value & 0x7FCu; break;
    case Command::RegionStart: state.region.x0 = bits(value, 0u, 10u), state.region.y0 = bits(value, 10u, 10u); break;
    case Command::RegionEnd: state.region.x1 = value == 0u ? 1023u : bits(value, 0u, 10u), state.region.y1 = value == 0u ? 1023u : bits(value, 10u, 10u); break;
    case Command::PictureFormat: state.target.format = bits(value, 0u, 2u); break;
    case Command::ScissorStart:
        state.scissor.x0 = static_cast<std::int32_t>(bits(value, 0u, 10u)), state.scissor.y0 = static_cast<std::int32_t>(bits(value, 10u, 10u));
        break;
    case Command::ScissorEnd:
        state.scissor.x1 = static_cast<std::int32_t>(bits(value, 0u, 10u)), state.scissor.y1 = static_cast<std::int32_t>(bits(value, 10u, 10u));
        state.scissor.whole = value == 0u;
        break;
    case Command::Clear: state.clear = {on, bits(value, 8u, 1u) != 0u, bits(value, 9u, 1u) != 0u, bits(value, 10u, 1u) != 0u}; break;

    case Command::BlendOn: state.blend.on = on; break;
    case Command::Blend: state.blend.source = bits(value, 0u, 4u), state.blend.destination = bits(value, 4u, 4u), state.blend.operation = bits(value, 8u, 3u); break;
    case Command::BlendColourA: state.blend.fixed_source = value; break;
    case Command::BlendColourB: state.blend.fixed_destination = value; break;
    case Command::ColourKept: state.kept_bits = (state.kept_bits & 0xFF000000u) | value; break;
    case Command::AlphaKept: state.kept_bits = (state.kept_bits & 0x00FFFFFFu) | bits(value, 0u, 8u) << 24u; break;
    case Command::AlphaTestOn: state.alpha.on = on; break;
    case Command::AlphaTest: state.alpha = {state.alpha.on, bits(value, 0u, 3u), bits(value, 8u, 8u), bits(value, 16u, 8u)}; break;
    case Command::StencilTestOn: state.stencil.on = on; break;
    case Command::StencilTest: state.stencil = {state.stencil.on, bits(value, 0u, 3u), bits(value, 8u, 8u), bits(value, 16u, 8u)}; break;
    case Command::StencilAction: state.stencil_action = {bits(value, 0u, 3u), bits(value, 8u, 3u), bits(value, 16u, 3u)}; break;
    case Command::DepthTestOn: state.depth.test = on; break;
    case Command::DepthTest: state.depth.comparison = bits(value, 0u, 3u); break;
    case Command::DepthKept: state.depth.write = !on; break;

    case Command::Fog: state.fog.on = on; break;
    case Command::FogColour: state.fog.colour = value; break;
    case Command::FogEnd: state.fog.end = number(value); break;
    case Command::FogScale: state.fog.slope = number(value); break;

    case Command::Texture: texture.on = on; break;
    case Command::TextureMapping: texture.mapping = bits(value, 0u, 2u), texture.mapping_from = bits(value, 8u, 2u); break;
    case Command::TextureShade: texture.shade_lights = {bits(value, 0u, 2u), bits(value, 8u, 2u)}; break;
    case Command::TextureMode: texture.in_blocks = on, texture.smallest = bits(value, 16u, 3u); break;
    case Command::TextureFormat: texture.format = bits(value, 0u, 4u); break;
    case Command::TextureFilter:
        texture.small_linear = on, texture.between_sizes_linear = bits(value, 1u, 1u) != 0u;
        texture.has_sizes = bits(value, 2u, 1u) != 0u, texture.big_linear = bits(value, 8u, 1u) != 0u;
        break;
    case Command::TextureWrap: texture.clamp_u = on, texture.clamp_v = bits(value, 8u, 1u) != 0u; break;
    case Command::TextureLevel: texture.size_from = bits(value, 0u, 2u), texture.size_more = static_cast<std::int8_t>(bits(value, 16u, 8u)); break;
    case Command::TextureSlope: texture.size_slope = number(value); break;
    case Command::TextureUse: texture_use(texture, value); break;
    case Command::TextureColour: texture.colour = value; break;
    case Command::Palette: texture.palette.address = (texture.palette.address & 0x0F000000u) | (value & 0x00FFFFF0u); break;
    case Command::PaletteTop: texture.palette.address = (texture.palette.address & 0x00FFFFFFu) | bits(value, 16u, 4u) << 24u; break;
    case Command::PaletteFormat:
        texture.palette.format = bits(value, 0u, 2u), texture.palette.shift = bits(value, 2u, 5u);
        texture.palette.mask = bits(value, 8u, 8u), texture.palette.first = bits(value, 16u, 5u) << 4u;
        break;
    default: apply_to_one_of_several(state, which, value); break;
    }
}

} // namespace gt::render
