// The reader of numbers that the renderer (lcs-recomp, MIT, lcs/host/ge_renderer.cpp, with our patches) had before the state of a draw had names. It is kept as it
// was: draw_state_test.cpp compares with it.
float decode_float24(std::uint32_t data) noexcept {
    return std::bit_cast<float>((data & 0x00FFFFFFu) << 8u);
}
constexpr std::uint32_t data24(std::uint32_t command) { return command & 0x00FFFFFFu; }
std::uint32_t framebuffer_address(const std::array<std::uint32_t, 256> &commands) noexcept {
    return 0x04000000u | (data24(commands[0x9Cu]) & 0x001FFFF0u);
}
std::uint32_t texture_address(const std::array<std::uint32_t, 256> &commands,
                              std::uint32_t level) noexcept {
    level = std::min(level, 7u);
    return (data24(commands[0xA0u + level]) & 0x00FFFFF0u) |
           ((data24(commands[0xA8u + level]) << 8u) & 0x0F000000u);
}
std::int32_t signed_texture_lod_offset16(std::uint32_t texlevel) noexcept {
    const std::uint32_t raw = (texlevel >> 16u) & 0xFFu;
    return (raw & 0x80u) != 0u ? static_cast<std::int32_t>(raw) - 256
                               : static_cast<std::int32_t>(raw);
}

std::uint32_t selected_texture_level(const std::array<std::uint32_t, 256> &commands) noexcept {
    const std::uint32_t texfilter = data24(commands[0xC6u]);
    const bool mip_enabled = (texfilter & 4u) != 0u;
    const std::uint32_t max_level = (data24(commands[0xC2u]) >> 16u) & 7u;
    if (!mip_enabled || max_level == 0u) return 0u;
    const std::uint32_t texlevel = data24(commands[0xC8u]);
    const std::uint32_t mode = texlevel & 3u;
    if (mode != 1u) return 0u;
    const float lod = static_cast<float>(signed_texture_lod_offset16(texlevel)) / 16.0f;
    const bool mip_linear = (texfilter & 2u) != 0u;
    const int selected = mip_linear ? static_cast<int>(std::floor(lod))
                                    : static_cast<int>(std::floor(lod + 0.5f));
    return static_cast<std::uint32_t>(std::clamp(selected, 0, static_cast<int>(max_level)));
}
std::uint32_t clut_address(const std::array<std::uint32_t, 256> &commands) noexcept {
    return (data24(commands[0xB0u]) & 0x00FFFFF0u) | ((data24(commands[0xB1u]) << 8u) & 0x0F000000u);
}

void build_draw_state(const std::array<std::uint32_t, 256> &commands, bool through,
                      GeGpuDrawDescriptor &gpu_draw) {
    std::memset(static_cast<void *>(&gpu_draw), 0, sizeof gpu_draw);
    gpu_draw.vertex_type = data24(commands[0x12u]);
    gpu_draw.framebuffer_address = framebuffer_address(commands);
    gpu_draw.framebuffer_stride = data24(commands[0x9Du]) & 0x7FCu;
    gpu_draw.framebuffer_format = data24(commands[0xD2u]) & 3u;
    gpu_draw.texture_format = data24(commands[0xC3u]) & 0xFu;
    gpu_draw.texture_selected_level=selected_texture_level(commands);
    for(std::uint32_t level=0;level<8;++level){gpu_draw.texture_level_addresses[level]=texture_address(commands,level);gpu_draw.texture_level_buffer_widths[level]=std::max<std::uint32_t>(1u,data24(commands[0xA8u+level])&0x7FFu);const auto sz=data24(commands[0xB8u+level]);gpu_draw.texture_level_widths[level]=1u<<(sz&0xFu);gpu_draw.texture_level_heights[level]=1u<<((sz>>8u)&0xFu);}
    gpu_draw.texture_address=gpu_draw.texture_level_addresses[0];gpu_draw.texture_buffer_width=gpu_draw.texture_level_buffer_widths[0];gpu_draw.texture_width=gpu_draw.texture_level_widths[0];gpu_draw.texture_height=gpu_draw.texture_level_heights[0];
    const std::uint32_t gpu_texfunc = data24(commands[0xC9u]);
    gpu_draw.texture_function = gpu_texfunc & 7u;
    gpu_draw.texture_use_alpha = (gpu_texfunc & 0x100u) != 0u;
    gpu_draw.texture_double_color = (gpu_texfunc & 0x10000u) != 0u;
    gpu_draw.texture_env = data24(commands[0xCAu]) & 0x00FFFFFFu;
    gpu_draw.clut_address = clut_address(commands);
    const std::uint32_t clut_data = data24(commands[0xC5u]);
    gpu_draw.clut_format = clut_data & 3u;
    gpu_draw.clut_shift = (clut_data >> 2u) & 0x1Fu;
    gpu_draw.clut_mask = (clut_data >> 8u) & 0xFFu;
    gpu_draw.clut_start = ((clut_data >> 16u) & 0x1Fu) << 4u;
    const std::uint32_t texture_mode = data24(commands[0xC2u]);
    const std::uint32_t texture_filter = data24(commands[0xC6u]);
    const std::uint32_t texture_level = data24(commands[0xC8u]);
    gpu_draw.texture_swizzled = (texture_mode & 1u) != 0u;
    gpu_draw.texture_min_linear = (texture_filter & 1u) != 0u;
    gpu_draw.texture_mipmap_linear = (texture_filter & 2u) != 0u;
    gpu_draw.texture_mipmap_enabled = (texture_filter & 4u) != 0u;
    gpu_draw.texture_mag_linear = ((texture_filter >> 8u) & 1u) != 0u;
    gpu_draw.texture_linear = gpu_draw.texture_mag_linear;
    gpu_draw.texture_max_level = (texture_mode >> 16u) & 7u;
    gpu_draw.texture_level_mode = texture_level & 3u;
    gpu_draw.texture_level_offset16 = signed_texture_lod_offset16(texture_level);
    gpu_draw.texture_lod_slope = decode_float24(data24(commands[0xD0u]));
    const std::uint32_t texture_wrap = data24(commands[0xC7u]);
    gpu_draw.texture_clamp_u = (texture_wrap & 1u) != 0u;
    gpu_draw.texture_clamp_v = (texture_wrap & 0x100u) != 0u;
    const std::uint32_t gpu_scissor1 = data24(commands[0xD4u]);
    const std::uint32_t gpu_scissor2 = data24(commands[0xD5u]);
    gpu_draw.scissor_x0 = static_cast<std::int32_t>(gpu_scissor1 & 0x3FFu);
    gpu_draw.scissor_y0 = static_cast<std::int32_t>((gpu_scissor1 >> 10u) & 0x3FFu);
    gpu_draw.scissor_x1 = gpu_scissor2 == 0u
        ? static_cast<std::int32_t>(gpu_draw.framebuffer_stride - 1u)
        : static_cast<std::int32_t>(gpu_scissor2 & 0x3FFu);
    gpu_draw.scissor_y1 = gpu_scissor2 == 0u
        ? 271 : static_cast<std::int32_t>((gpu_scissor2 >> 10u) & 0x3FFu);
    gpu_draw.through = through;
    gpu_draw.texture_enabled = (data24(commands[0x1Eu]) & 1u) != 0u;
    gpu_draw.blend_enabled = (data24(commands[0x21u]) & 1u) != 0u;
    const std::uint32_t blend_mode = data24(commands[0xDFu]);
    gpu_draw.blend_source_factor = blend_mode & 0xFu;
    gpu_draw.blend_dest_factor = (blend_mode >> 4u) & 0xFu;
    gpu_draw.blend_equation = (blend_mode >> 8u) & 7u;
    gpu_draw.blend_fix_source = data24(commands[0xE0u]) & 0x00FFFFFFu;
    gpu_draw.blend_fix_dest = data24(commands[0xE1u]) & 0x00FFFFFFu;
    gpu_draw.color_write_mask = data24(commands[0xE8u]) |
        ((data24(commands[0xE9u]) & 0xFFu) << 24u);
    const std::uint32_t alpha_test = data24(commands[0xDBu]);
    gpu_draw.alpha_test_enabled = (data24(commands[0x22u]) & 1u) != 0u;
    gpu_draw.alpha_function = alpha_test & 7u;
    gpu_draw.alpha_reference = (alpha_test >> 8u) & 0xFFu;
    gpu_draw.alpha_mask = (alpha_test >> 16u) & 0xFFu;
    gpu_draw.depth_test_enabled = (data24(commands[0x23u]) & 1u) != 0u;
    gpu_draw.depth_write_enabled = (data24(commands[0xE7u]) & 1u) == 0u;
    gpu_draw.depth_function = data24(commands[0xDEu]) & 7u;
    gpu_draw.fog_enabled = (data24(commands[0x1Fu]) & 1u) != 0u;
    gpu_draw.fog_color = data24(commands[0xCFu]) & 0x00FFFFFFu;
    gpu_draw.fog_end = decode_float24(data24(commands[0xCDu]));
    gpu_draw.fog_slope = decode_float24(data24(commands[0xCEu]));
    const std::uint32_t gpu_clear = data24(commands[0xD3u]);
    gpu_draw.clear_mode = (gpu_clear & 1u) != 0u;
    gpu_draw.clear_color = (gpu_clear & 0x100u) != 0u;
    gpu_draw.clear_alpha = (gpu_clear & 0x200u) != 0u;
    gpu_draw.clear_depth = (gpu_clear & 0x400u) != 0u;
    // GT patch 0064: the stencil, done in ge.frag against a snapshot of the target's alpha.
    const std::uint32_t stencil_test = data24(commands[0xDCu]), stencil_op = data24(commands[0xDDu]);
    gpu_draw.stencil_enabled = (data24(commands[0x24u]) & 1u) != 0u && !gpu_draw.clear_mode &&
                               (data24(commands[0xD2u]) & 3u) != 0u;
    gpu_draw.stencil_function = gpu_draw.stencil_enabled ? stencil_test & 7u : 0u;
    gpu_draw.stencil_reference = gpu_draw.stencil_enabled ? (stencil_test >> 8u) & 0xFFu : 0u;
    gpu_draw.stencil_mask = gpu_draw.stencil_enabled ? (stencil_test >> 16u) & 0xFFu : 0u;
    gpu_draw.stencil_fail_op = gpu_draw.stencil_enabled ? stencil_op & 7u : 0u;
    gpu_draw.stencil_zfail_op = gpu_draw.stencil_enabled ? (stencil_op >> 8u) & 7u : 0u;
    gpu_draw.stencil_zpass_op = gpu_draw.stencil_enabled ? (stencil_op >> 16u) & 7u : 0u;
    gpu_draw.texture_content_signature = 0u;
    gpu_draw.clut_checksum = 0u;
}

