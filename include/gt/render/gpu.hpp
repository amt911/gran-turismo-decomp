// What the graphics library asks of the card, by name. Each of these is one thing that can be asked, and here, and only here, it becomes the word that the
// PSP's chip reads: a fog of a colour, a box outside of which nothing is drawn, a test of the stencil. `write` (output.hpp) sends them. A card that
// takes no words needs another version of this file, not of the library.
#pragma once

#include "gt/memory.hpp"
#include "gt/render/commands.hpp"

namespace gt::render::gpu {

namespace packing {
constexpr u32 pair(u32 x, u32 y) { return (y & 0x3FFu) << 10 | (x & 0x3FFu); }  // a point of the picture
constexpr u32 test(u32 comparison, u32 value, u32 mask) { return (mask & 0xFFu) << 16 | (value & 0xFFu) << 8 | (comparison & 7u); }
constexpr u32 top(u32 address) { return (address >> 24) << 16; }  // an address takes two words: this is what the first leaves out
constexpr u32 row(u32 address, u32 points) { return top(address) | (points & 0x7FFu); }
}  // namespace packing

// Where it draws.
constexpr u32 picture(u32 address) { return command(Command::Picture, address); }
constexpr u32 picture_row(u32 address, u32 points) { return command(Command::PictureWidth, packing::row(address, points)); }
constexpr u32 picture_format(u32 format) { return command(Command::PictureFormat, format & 3u); }
constexpr u32 depth_picture(u32 address) { return command(Command::Depth, address); }
constexpr u32 depth_row(u32 address, u32 points) { return command(Command::DepthWidth, packing::row(address, points)); }
constexpr u32 region_start(u32 x, u32 y) { return command(Command::RegionStart, packing::pair(x, y)); }
constexpr u32 region_end(u32 x, u32 y) { return command(Command::RegionEnd, packing::pair(x, y)); }
constexpr u32 scissor_start(u32 x, u32 y) { return command(Command::ScissorStart, packing::pair(x, y)); }
constexpr u32 scissor_end(u32 x, u32 y) { return command(Command::ScissorEnd, packing::pair(x, y)); }  // the last point that is drawn

// From the picture's space to the screen; `axis`: 0 x, 1 y, 2 z.
constexpr u32 screen_scale(u32 axis, float scale) { return command(Command::ScreenScaleX + axis, scale); }
constexpr u32 screen_centre(u32 axis, float centre) { return command(Command::ScreenCentreX + axis, centre); }
constexpr u32 screen_offset_x(u32 sixteenths) { return command(Command::ScreenOffsetX, sixteenths & 0xFFFFu); }
constexpr u32 screen_offset_y(u32 sixteenths) { return command(Command::ScreenOffsetY, sixteenths & 0xFFFFu); }
constexpr u32 depth_lowest(u32 depth) { return command(Command::DepthLowest, depth); }
constexpr u32 depth_highest(u32 depth) { return command(Command::DepthHighest, depth); }

// What is kept of each point.
constexpr u32 clear(u32 what) { return command(Command::Clear, what); }  // bit 0 on, 8 the colour, 9 the alpha, 10 the depth
constexpr u32 clear_ends() { return command(Command::Clear); }
constexpr u32 alpha_test(u32 comparison, u32 value, u32 mask) { return command(Command::AlphaTest, packing::test(comparison, value, mask)); }
constexpr u32 stencil_test(u32 comparison, u32 value, u32 mask) { return command(Command::StencilTest, packing::test(comparison, value, mask)); }
constexpr u32 stencil_action(u32 fails, u32 depth_fails, u32 passes) { return command(Command::StencilAction, passes << 16 | depth_fails << 8 | fails); }
constexpr u32 depth_test(u32 comparison) { return command(Command::DepthTest, comparison & 7u); }
constexpr u32 depth_written(bool written) { return command(Command::DepthKept, written ? 0u : 1u); }
constexpr u32 colour_written(u32 bits) { return command(Command::ColourKept, ~bits); }
constexpr u32 blend(u32 source, u32 target, u32 operation) { return command(Command::Blend, (operation & 7u) << 8 | target << 4 | (source & 0xFu)); }
constexpr u32 blend_colour_a(u32 colour) { return command(Command::BlendColourA, colour); }
constexpr u32 blend_colour_b(u32 colour) { return command(Command::BlendColourB, colour); }

// Light. A material's `alpha` is its own word, and so is the one of the light of the whole scene.
constexpr u32 smooth_shading(u32 on) { return command(Command::SmoothShading, on & 1u); }
constexpr u32 front_face(u32 counter_clockwise) { return command(Command::FrontFace, counter_clockwise & 1u); }
constexpr u32 material_from_vertex(u32 parts) { return command(Command::MaterialFromVertex, parts & 7u); }
constexpr u32 material_emitted(u32 colour) { return command(Command::MaterialEmitted, colour); }
constexpr u32 material_ambient(u32 colour) { return command(Command::MaterialAmbient, colour); }
constexpr u32 material_diffuse(u32 colour) { return command(Command::MaterialDiffuse, colour); }
constexpr u32 material_specular(u32 colour) { return command(Command::MaterialSpecular, colour); }
constexpr u32 material_alpha(u32 alpha) { return command(Command::MaterialAlpha, alpha); }
constexpr u32 material_shine(float shine) { return command(Command::MaterialShine, shine); }
constexpr u32 ambient_colour(u32 colour) { return command(Command::AmbientColour, colour); }
constexpr u32 ambient_alpha(u32 alpha) { return command(Command::AmbientAlpha, alpha); }
constexpr u32 separate_specular(u32 on) { return command(Command::SeparateSpecular, on & 1u); }
constexpr u32 light_on(u32 light) { return command(Command::Light0 + light); }  // without its value: who keeps it adds that
constexpr u32 light_kind(u32 light, u32 kind) { return command(Command::LightType0 + light, kind << 8 | 1u); }  // 0 from afar, 1 a point, 2 a spot
constexpr u32 light_position(u32 light, u32 axis, float place) { return command(Command::LightPosition0X + (light * 3u + axis), place); }
constexpr u32 light_direction(u32 light, u32 axis, float part) { return command(Command::LightDirection0X + (light * 3u + axis), part); }
constexpr u32 fog_colour(u32 colour) { return command(Command::FogColour, colour); }
constexpr u32 fog_end(float distance) { return command(Command::FogEnd, distance); }
constexpr u32 fog_scale(float scale) { return command(Command::FogScale, scale); }

// Textures; `size`: which of its eight sizes, 0 the biggest.
constexpr u32 texture(u32 size, u32 address) { return command(Command::Texture0 + size, address); }
constexpr u32 texture_row(u32 size, u32 address, u32 points) { return command(Command::TextureWidth0 + size, packing::row(address, points)); }
constexpr u32 texture_size(u32 size, u32 width_power, u32 height_power) { return command(Command::TextureSize0 + size, height_power << 8 | width_power); }
constexpr u32 texture_scale_u(float scale) { return command(Command::TextureScaleU, scale); }
constexpr u32 texture_scale_v(float scale) { return command(Command::TextureScaleV, scale); }
constexpr u32 texture_offset_u(float offset) { return command(Command::TextureOffsetU, offset); }
constexpr u32 texture_offset_v(float offset) { return command(Command::TextureOffsetV, offset); }
constexpr u32 palette(u32 address) { return command(Command::Palette, address); }
constexpr u32 palette_top(u32 address) { return command(Command::PaletteTop, packing::top(address)); }
constexpr u32 dither(u32 row, u32 first, u32 second, u32 third, u32 fourth) { return command(Command::Dither0 + row, fourth << 12 | third << 8 | second << 4 | first); }

// Copies of a block of points from one picture to another.
constexpr u32 copy_from(u32 address) { return command(Command::CopyFrom, address); }
constexpr u32 copy_from_row(u32 address, u32 points) { return command(Command::CopyFromWidth, packing::top(address) | points); }
constexpr u32 copy_to(u32 address) { return command(Command::CopyTo, address); }
constexpr u32 copy_to_row(u32 address, u32 points) { return command(Command::CopyToWidth, packing::top(address) | points); }
constexpr u32 copy_from_place(u32 x, u32 y) { return command(Command::CopyFromPlace, packing::pair(x, y)); }
constexpr u32 copy_to_place(u32 x, u32 y) { return command(Command::CopyToPlace, packing::pair(x, y)); }
constexpr u32 copy_size(u32 width, u32 height) { return command(Command::CopySize, packing::pair(width - 1u, height - 1u)); }
constexpr u32 copy_start() { return command(Command::CopyStart); }
constexpr u32 wait_for_textures() { return command(Command::TextureSync); }

// What is drawn, and the list itself.
constexpr u32 vertices(u32 address) { return command(Command::Vertices, address); }  // after `base_of(address)`
constexpr u32 vertex_format(u32 format) { return command(Command::VertexFormat, format); }
constexpr u32 morph(u32 which, float amount) { return command(Command::Morph0 + which, amount); }
constexpr u32 view_matrix_starts() { return command(Command::ViewMatrixRow); }
constexpr u32 view_matrix(float number) { return command(Command::ViewMatrix, number); }
constexpr u32 offset(u32 address) { return command(Command::Offset, address >> 8); }
constexpr u32 call(u32 list) { return command(Command::Call, list); }  // after `base_of(list)`
constexpr u32 jump(u32 list) { return command(Command::Jump, list); }
constexpr u32 return_to_caller() { return command(Command::Return); }
constexpr u32 finish() { return command(Command::Finish); }
constexpr u32 end() { return command(Command::End); }

}  // namespace gt::render::gpu
