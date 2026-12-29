#include "draw_log.hpp"

#include <bit>
#include <cinttypes>
#include <cstdlib>
#include <type_traits>

namespace gt {
namespace {

class Hash {  // FNV-1a, a word at a time
public:
    void add(std::uint32_t word) { value = (value ^ word) * 0x100000001B3u; }
    std::uint64_t value = 0xCBF29CE484222325u;
};

// Calls visit(word) for each 32 bits of a field.
template <class T, class Visit> void words_of(const T &field, Visit visit) {
    if constexpr (requires { std::begin(field); }) {
        for (const auto &one : field) words_of(one, visit);
    } else if constexpr (std::is_same_v<T, float>) {
        visit(std::bit_cast<std::uint32_t>(field));
    } else {
        visit(static_cast<std::uint32_t>(field));
        if constexpr (sizeof(T) == 8u) visit(static_cast<std::uint32_t>(field >> 32u));
    }
}

// Every field by its name. The test changes each byte of the three structs: one that is missing here fails it.
#define FIELD(name) visit(#name, part.name);
template <class Visit> void fields(const lcs::GeGpuDrawDescriptor &part, Visit visit) {
    FIELD(primitive) FIELD(vertex_count) FIELD(vertex_type) FIELD(framebuffer_address) FIELD(framebuffer_stride) FIELD(framebuffer_format)
    FIELD(texture_format) FIELD(texture_address) FIELD(texture_buffer_width) FIELD(texture_width) FIELD(texture_height) FIELD(texture_function)
    FIELD(texture_use_alpha) FIELD(texture_double_color) FIELD(texture_env) FIELD(clut_address) FIELD(clut_format) FIELD(clut_shift) FIELD(clut_mask)
    FIELD(clut_start) FIELD(clut_checksum) FIELD(texture_content_signature) FIELD(texture_cache_key_hint) FIELD(texture_image_key_hint)
    FIELD(texture_swizzled) FIELD(texture_linear) FIELD(texture_min_linear) FIELD(texture_mag_linear) FIELD(texture_mipmap_enabled)
    FIELD(texture_mipmap_linear) FIELD(texture_max_level) FIELD(texture_level_mode) FIELD(texture_level_offset16) FIELD(texture_lod_slope)
    FIELD(texture_selected_level) FIELD(texture_level_addresses) FIELD(texture_level_buffer_widths) FIELD(texture_level_widths) FIELD(texture_level_heights)
    FIELD(texture_clamp_u) FIELD(texture_clamp_v) FIELD(scissor_x0) FIELD(scissor_y0) FIELD(scissor_x1) FIELD(scissor_y1) FIELD(through)
    FIELD(widescreen_hud) FIELD(texture_enabled) FIELD(blend_enabled) FIELD(blend_equation) FIELD(blend_source_factor) FIELD(blend_dest_factor)
    FIELD(blend_fix_source) FIELD(blend_fix_dest) FIELD(color_write_mask) FIELD(alpha_test_enabled) FIELD(alpha_function) FIELD(alpha_reference)
    FIELD(alpha_mask) FIELD(depth_test_enabled) FIELD(depth_write_enabled) FIELD(depth_function) FIELD(fog_enabled) FIELD(fog_color) FIELD(fog_end)
    FIELD(fog_slope) FIELD(clear_mode) FIELD(clear_color) FIELD(clear_alpha) FIELD(clear_depth) FIELD(stencil_enabled) FIELD(stencil_function)
    FIELD(stencil_reference) FIELD(stencil_mask) FIELD(stencil_fail_op) FIELD(stencil_zfail_op) FIELD(stencil_zpass_op)
    FIELD(nobody_1) FIELD(nobody_2) FIELD(nobody_3) FIELD(nobody_4) FIELD(nobody_5) FIELD(nobody_6) FIELD(nobody_7)  // always 0: patch 0078
}
template <class Visit> void fields(const lcs::GeGpuHardwareTransform &part, Visit visit) {
    FIELD(model_to_clip) FIELD(model_to_view_z) FIELD(viewport_scale_x) FIELD(viewport_scale_y) FIELD(viewport_scale_z) FIELD(viewport_center_x)
    FIELD(viewport_center_y) FIELD(viewport_center_z) FIELD(viewport_offset_x) FIELD(viewport_offset_y) FIELD(uv_scale_u) FIELD(uv_scale_v)
    FIELD(uv_offset_u) FIELD(uv_offset_v) FIELD(fog_end) FIELD(fog_slope) FIELD(depth_clip_enabled) FIELD(cull_enabled) FIELD(accept_counter_clockwise)
    FIELD(primitive) FIELD(vertex_color_affine) FIELD(vertex_color_mul) FIELD(vertex_color_add) FIELD(logical_prim_batches) FIELD(unique_vertices_decoded)
    FIELD(index_reuses) FIELD(nobody_1) FIELD(nobody_2)
}
template <class Visit> void fields(const lcs::GeGpuBatch &part, Visit visit) {
    FIELD(first_vertex) FIELD(vertex_count) FIELD(first_index) FIELD(index_count) FIELD(indexed) FIELD(logical_draw_count) FIELD(hardware_transform)
    FIELD(framebuffer_feedback) FIELD(feedback_address) FIELD(uv_box_valid) FIELD(uv_box)
    fields(part.draw, visit);
    fields(part.transform, visit);
}
#undef FIELD

template <class Visit> void fields(const lcs::GeGpuUploadVertex &v, Visit visit) {
    for (const float x : {v.x, v.y, v.z, v.w}) words_of(x, visit);
    visit(v.rgba);
    for (const float x : {v.u, v.v, v.fog_factor, v.q, v.lod}) words_of(x, visit);
}

void write(std::FILE *file, std::size_t number, const lcs::GeGpuBatch &draw) {  // the fields that are not 0
    std::fprintf(file, "    draw %zu:", number);
    fields(draw, [&](const char *name, const auto &field) {
        bool zero = true;
        words_of(field, [&](std::uint32_t word) { zero = zero && word == 0u; });
        if (zero) return;
        std::fprintf(file, " %s", name);
        words_of(field, [&](std::uint32_t word) { std::fprintf(file, " %08X", word); });
    });
    std::fputc('\n', file);
}

} // namespace

std::uint64_t hash_of(const lcs::GeGpuBatch &draw) {
    Hash hash;
    fields(draw, [&](const char *, const auto &field) { words_of(field, [&](std::uint32_t word) { hash.add(word); }); });
    return hash.value;
}

void DrawLog::add(std::uint64_t vblank, std::span<const lcs::GeGpuBatch> draws, std::span<const lcs::GeGpuUploadVertex> vertices,
                  std::span<const std::uint32_t> indices) {
    Hash of_draws, of_vertices, of_indices;
    for (const lcs::GeGpuBatch &draw : draws) words_of(hash_of(draw), [&](std::uint32_t word) { of_draws.add(word); });
    for (const lcs::GeGpuUploadVertex &vertex : vertices) fields(vertex, [&](std::uint32_t word) { of_vertices.add(word); });
    for (const std::uint32_t index : indices) of_indices.add(index);
    std::fprintf(file_, "%lld vblank %" PRIu64 " draws %zu %016" PRIX64 " vertices %zu %016" PRIX64 " indices %zu %016" PRIX64 "\n", pictures_, vblank, draws.size(),
                 of_draws.value, vertices.size(), of_vertices.value, indices.size(), of_indices.value);
    if (pictures_++ == full_) {
        for (std::size_t i = 0; i != draws.size(); ++i) write(file_, i, draws[i]);
        for (std::size_t i = 0; i != vertices.size(); ++i) {
            std::fprintf(file_, "    vertex %zu:", i);
            fields(vertices[i], [&](std::uint32_t word) { std::fprintf(file_, " %08X", word); });
            std::fputc('\n', file_);
        }
        for (std::size_t i = 0; i != indices.size(); ++i) std::fprintf(file_, "    index %zu: %u\n", i, indices[i]);
    }
    std::fflush(file_);  // a run that is stopped leaves what it had
}

} // namespace gt
