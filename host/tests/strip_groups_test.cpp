// A model is hundreds of short strips with one state. ge_renderer_following_strips gives the card all the ones that follow a draw at once, from what it kept
// the last time (GT patch 0080). What the card gets has to be what it gets strip by strip, always: also when the memory holds another model, when a vertex or
// a level of detail changes, and when the colour of the material does.
#define ge_gpu_backend_active headless_active
#define ge_gpu_backend_graphics_ready headless_ready
#define ge_gpu_backend_accumulate_hardware_triangles headless_accumulate
#define ge_gpu_backend_append_strips headless_append
#define lcs_render_configuration headless_configuration
#include "gt/memory_access.hpp"
#include "../headless_backends.cpp"
#undef ge_gpu_backend_active
#undef ge_gpu_backend_graphics_ready
#undef ge_gpu_backend_accumulate_hardware_triangles
#undef ge_gpu_backend_append_strips
#undef lcs_render_configuration

#include "draw_numbers.hpp"
#include "ge_renderer.hpp"

#include <array>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <tuple>
#include <vector>

namespace {

using u32 = std::uint32_t;

// A vertex as the card gets it, with the level of detail of its draw.
using Vertex = std::tuple<float, float, float, float, float, u32, u32>;
std::vector<Vertex> card;
std::vector<u32> indices;
bool full = false;  // the card takes no more
int appended = 0;
int asked = 0;
lcs::GeGpuHardwareTransform last;  // of the batch that is open

u32 level_word(u32 mode, std::int32_t offset, u32 level) { return mode << 24u | (static_cast<u32>(offset) & 0xFFFu) << 8u | level; }

}  // namespace

namespace lcs {
const LcsConfiguration &lcs_render_configuration() {
    static const LcsConfiguration with_card = [] {
        LcsConfiguration all{};
        all.rendering.backend = RenderingBackend::Vulkan;
        all.initialized = all.rendering.dx12_ge_color = all.rendering.hardware_transform = true;
        return all;
    }();
    return with_card;
}
bool ge_gpu_backend_active() noexcept { return true; }
bool ge_gpu_backend_graphics_ready() noexcept { return true; }
void ge_gpu_backend_accumulate_hardware_triangles(const GeGpuDrawDescriptor &draw, const GeGpuHardwareTransform &transform, std::span<const GeGpuVertex> vertices,
                                                  std::span<const u32> which) noexcept {
    last = transform;
    const u32 first = static_cast<u32>(card.size()), level = level_word(draw.texture_level_mode, draw.texture_level_offset16, draw.texture_selected_level);
    for (const auto &v : vertices) card.emplace_back(v.x, v.y, v.z, v.u, v.v, v.rgba, level);
    for (const u32 index : which) indices.push_back(first + index);
}
bool ge_gpu_backend_append_strips(const GeGpuDrawDescriptor &, const GeGpuHardwareTransform &transform, const GeGpuStrips &strips, std::span<const GeGpuLevel> levels) noexcept {
    ++asked;
    if (full) return false;
    // As the card does: only what has the transform of the batch joins it (ge_gpu_backend_vulkan.cpp).
    if (last.primitive != 3u || std::memcmp(&last, &transform, offsetof(GeGpuHardwareTransform, logical_prim_batches)) != 0) return false;
    ++appended;
    const u32 first = static_cast<u32>(card.size());
    for (const auto &part : strips.parts) {
        const auto &l = levels[part.level];
        for (u32 n = part.first_vertex; n < part.first_vertex + part.vertices; ++n) {
            const auto &v = strips.vertices[n];
            card.emplace_back(v.x, v.y, v.z, v.u, v.v, v.rgba, level_word(l.mode, l.offset16, l.selected));
        }
    }
    for (const u32 index : strips.indices) indices.push_back(first + index);
    return true;
}
}  // namespace lcs

namespace {

int failures = 0;
void check(bool condition, const std::string &what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what.c_str());
    ++failures;
}

constexpr u32 kList = 0x08900000u, kVertices = 0x08910000u, kStride = 12u;  // colour 8888 and three halfwords
constexpr u32 kColoured = 0x00011Cu, kPlain = 0x000100u;                    // with the colour in the vertex, and with the material's

struct Seen {
    std::vector<Vertex> card;
    std::vector<u32> indices;
    gt::render::DrawState drawing;
    u32 vertices;
    bool operator==(const Seen &) const = default;
};

constexpr u32 kLit = 0x000122u, kShiny = 0x000130u;  // with a normal: halfword coordinates; or none, and a colour of 16 bits
lcs::GeTransformState place;                          // where the model and the camera are
u32 light_colour = 0xF0E0D0u;

u32 float24(float value) { return std::bit_cast<u32>(value) >> 8u; }

// One light with a direction, and, for what shines, the coordinates of the texture out of the normals and two lights.
void light(std::array<u32, 256> &commands, bool shines) {
    commands[0x17u] = commands[0x18u] = 1u;
    commands[0x57u] = commands[0x56u] = 0xC0B0A0u, commands[0x54u] = 0x101010u, commands[0x5Cu] = 0x202020u, commands[0x5Du] = 0xFFu;
    commands[0x63u] = float24(0.5f), commands[0x64u] = float24(0.25f), commands[0x65u] = float24(1.0f);
    commands[0x90u] = light_colour, commands[0x66u] = float24(-1.0f), commands[0x67u] = float24(0.5f);
    if (shines) commands[0xC0u] = 2u, commands[0xC1u] = 1u << 8u;
}

std::array<u32, 256> start(u32 type, u32 material) {
    std::array<u32, 256> commands{};
    commands[0x12u] = type, commands[0x55u] = material, commands[0x58u] = 0xFFu, commands[0x9Du] = 512u, commands[0x50u] = 1u;
    return commands;
}

// Draws the list as the reader does (host/gt_ge_exec.cpp): each word, and after a strip what follows it at once, when `groups`.
Seen play(gt::Memory &memory, const std::array<u32, 256> &commands, std::uint64_t revision, bool groups) {
    gt::render::DrawState drawing = state_of(commands);
    card.clear(), indices.clear();
    u32 vertices = kVertices;
    for (u32 pc = kList;;) {
        const u32 word = memory.load32(pc), command = word >> 24u, data = word & 0xFFFFFFu;
        pc += 4u;
        if (command == 0x0Bu) break;
        apply(drawing, static_cast<gt::render::Command>(command), data);
        if (command != 4u) continue;
        lcs::GeRenderStats stats{};
        std::string error;
        check(lcs::render_ge_primitive(memory, drawing, place, vertices, 0u, data, stats, error, 1u, revision, revision, revision), "a strip is drawn: " + error);
        vertices = stats.next_vertex_address;
        if (groups) pc += 4u * lcs::ge_renderer_following_strips(memory, drawing, pc, vertices, revision, place);
    }
    return {card, indices, drawing, vertices};
}

void model(gt::Memory &memory, u32 seed, const std::vector<u32> &words) {
    u32 at = kList;
    for (const u32 word : words) memory.store32(at, word), at += 4u;
    memory.store32(at, 0x0B000000u);
    for (u32 n = 0u; n < 400u; ++n) memory.store32(kVertices + 4u * n, seed + n * 0x01230457u);
}

}  // namespace

int main() {
    setenv("PSPRECOMP_GE_GPU_SKIP_SOFTWARE_RASTER", "1", 1);
    gt::Memory memory;
    std::uint64_t revision = 1u;
    const auto strip = [](u32 count) { return 0x04040000u | count; };
    const auto level = [](u32 value) { return 0xC8000000u | value; };
    const auto both = [&](const std::string &what, u32 type = kColoured, u32 material = 0x102030u) {
        auto commands = start(type, material);
        if (type == kLit || type == kShiny) light(commands, type == kShiny);
        const Seen alone = play(memory, commands, ++revision, false);
        const int before = appended;
        const Seen first = play(memory, commands, ++revision, true), again = play(memory, commands, ++revision, true);
        check(alone == first, what + ": the first time");
        check(alone == again, what + ": and the next");
        return appended - before;
    };
    const std::vector<u32> words = {strip(4), strip(6), level(0x300001u), strip(4), strip(3), level(0u), strip(8), strip(12)};
    model(memory, 0x11111111u, words);
    check(both("a model") == 2, "what follows the first strip goes at once");
    check(card.size() == 37u && indices.size() == 3u * (37u - 2u * 6u), "the model has 37 vertices in six strips");

    memory.store32(kVertices + 20u * kStride + 4u, 0x7A7A7A7Au);
    check(both("a vertex that a mod moved") == 2, "it still goes at once");
    model(memory, 0x22222222u, words);
    both("another model in the same memory");
    model(memory, 0x22222222u, {strip(4), strip(6), level(0x200001u), strip(4), strip(3), level(0u), strip(8), strip(12)});
    both("another level of detail");
    model(memory, 0x22222222u, {strip(4), strip(6), strip(4)});
    both("a shorter one");
    model(memory, 0x22222222u, {strip(4), strip(6), 0x04030003u, strip(4), strip(2), strip(5), strip(5)});
    both("shapes that are not strips, and one too short, cut the group");

    model(memory, 0x33333333u, words);
    both("the colour of the material", kPlain, 0x102030u);
    both("another colour, with the same bytes", kPlain, 0x405060u);
    both("the same bytes with the colour in the vertices", kColoured);

    // What has lights: its colours change with the place of the model, and it goes at once all the same.
    place.world = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
    const auto colours = [] {
        std::set<u32> all;
        for (const Vertex &v : card) all.insert(std::get<5>(v));
        return all;
    };
    const auto numbers = [] {
        std::set<float> all;
        for (const Vertex &v : card) all.insert(std::get<3>(v));
        return all;
    };
    check(both("a model with a light", kLit) == 2, "one with a light goes at once");
    const auto before_turning = colours();
    check(before_turning.size() > 8u, "each vertex has its light: " + std::to_string(before_turning.size()));
    place.world = {0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 3.0f, 0.0f, 0.0f};
    both("the same one, turned", kLit);
    check(colours() != before_turning, "the light falls on another side");
    const auto of_one_light = colours();
    light_colour = 0x204060u;
    both("the same one with another light", kLit);
    check(colours() != of_one_light, "the light has another colour");
    check(both("one that shines", kShiny) == 2, "one that shines goes at once");
    check(numbers().size() > 8u, "each vertex has its place in the reflection: " + std::to_string(numbers().size()));
    both("a coloured one after it", kColoured);

    full = true;
    asked = 0;
    check(both("a card that takes no more") == 0, "then they go one by one");
    check(asked == 2, "and it is asked once for each group, not once for each strip: " + std::to_string(asked));
    full = false;

    // One that changes in every picture.
    for (u32 n = 0u; n < 40u; ++n) {
        model(memory, 0x44444444u + n, words);
        const auto commands = start(kColoured, 0u);
        const Seen alone = play(memory, commands, ++revision, false);
        check(alone == play(memory, commands, ++revision, true), "picture " + std::to_string(n) + " of one that always changes");
    }
    both("and that stops changing");
    if (failures == 0) std::puts("strip_groups tests passed");
    return failures == 0 ? 0 : 1;
}
