#include "draw/card_draw.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace gt::draw {

std::uint32_t fixed_texture_size(const render::DrawState::Texture &texture) {
    if (!texture.has_sizes || texture.smallest == 0u || texture.size_from != 1u) return 0u;
    const float size = static_cast<float>(texture.size_more) / 16.0f;
    const int chosen = static_cast<int>(std::floor(texture.between_sizes_linear ? size : size + 0.5f));
    return static_cast<std::uint32_t>(std::clamp(chosen, 0, static_cast<int>(texture.smallest)));
}

void card_draw(const render::DrawState &state, lcs::GeGpuDrawDescriptor &draw) {
    std::memset(static_cast<void *>(&draw), 0, sizeof draw);
    draw.vertex_type = state.vertex_format;
    draw.through = state.on_screen;
    draw.framebuffer_address = state.target.address;
    draw.framebuffer_stride = state.target.stride;
    draw.framebuffer_format = state.target.format;
    draw.scissor_x0 = state.scissor.x0;
    draw.scissor_y0 = state.scissor.y0;
    draw.scissor_x1 = state.scissor.whole ? static_cast<std::int32_t>(state.target.stride - 1u) : state.scissor.x1;
    draw.scissor_y1 = state.scissor.whole ? 271 : state.scissor.y1;

    const render::DrawState::Texture &texture = state.texture;
    draw.texture_enabled = texture.on;
    draw.texture_format = texture.format;
    draw.texture_swizzled = texture.in_blocks;
    for (std::size_t i = 0; i < texture.sizes.size(); ++i) {
        draw.texture_level_addresses[i] = texture.sizes[i].address;
        draw.texture_level_buffer_widths[i] = texture.sizes[i].row;
        draw.texture_level_widths[i] = texture.sizes[i].width;
        draw.texture_level_heights[i] = texture.sizes[i].height;
    }
    draw.texture_address = texture.sizes[0].address;
    draw.texture_buffer_width = texture.sizes[0].row;
    draw.texture_width = texture.sizes[0].width;
    draw.texture_height = texture.sizes[0].height;
    draw.texture_selected_level = fixed_texture_size(texture);
    draw.texture_max_level = texture.smallest;
    draw.texture_level_mode = texture.size_from;
    draw.texture_level_offset16 = texture.size_more;
    draw.texture_lod_slope = texture.size_slope;
    draw.texture_min_linear = texture.small_linear;
    draw.texture_mipmap_linear = texture.between_sizes_linear;
    draw.texture_mipmap_enabled = texture.has_sizes;
    draw.texture_mag_linear = draw.texture_linear = texture.big_linear;
    draw.texture_clamp_u = texture.clamp_u;
    draw.texture_clamp_v = texture.clamp_v;
    draw.texture_function = texture.function;
    draw.texture_use_alpha = texture.with_alpha;
    draw.texture_double_color = texture.twice;
    draw.texture_env = texture.colour;
    draw.clut_address = texture.palette.address;
    draw.clut_format = texture.palette.format;
    draw.clut_shift = texture.palette.shift;
    draw.clut_mask = texture.palette.mask;
    draw.clut_start = texture.palette.first;

    draw.blend_enabled = state.blend.on;
    draw.blend_source_factor = state.blend.source;
    draw.blend_dest_factor = state.blend.destination;
    draw.blend_equation = state.blend.operation;
    draw.blend_fix_source = state.blend.fixed_source;
    draw.blend_fix_dest = state.blend.fixed_destination;
    draw.color_write_mask = state.kept_bits;
    draw.alpha_test_enabled = state.alpha.on;
    draw.alpha_function = state.alpha.comparison;
    draw.alpha_reference = state.alpha.value;
    draw.alpha_mask = state.alpha.mask;
    draw.depth_test_enabled = state.depth.test;
    draw.depth_write_enabled = state.depth.write;
    draw.depth_function = state.depth.comparison;
    draw.fog_enabled = state.fog.on;
    draw.fog_color = state.fog.colour;
    draw.fog_end = state.fog.end;
    draw.fog_slope = state.fog.slope;
    draw.clear_mode = state.clear.on;
    draw.clear_color = state.clear.colour;
    draw.clear_alpha = state.clear.alpha;
    draw.clear_depth = state.clear.depth;
    // The stencil is kept in the alpha of the picture: a picture of 16 bits without alpha (format 0) has none, and a clear does not look at it.
    if (state.stencil.on && !state.clear.on && state.target.format != 0u) {
        draw.stencil_enabled = 1u;
        draw.stencil_function = state.stencil.comparison;
        draw.stencil_reference = state.stencil.value;
        draw.stencil_mask = state.stencil.mask;
        draw.stencil_fail_op = state.stencil_action.fails;
        draw.stencil_zfail_op = state.stencil_action.depth_fails;
        draw.stencil_zpass_op = state.stencil_action.passes;
    }
}

} // namespace gt::draw
