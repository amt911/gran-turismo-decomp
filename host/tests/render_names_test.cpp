// The names of the game's graphics library (config/render.tsv, tools/render_names.py). Each function that writes commands is called by its name, what is
// pending is sent, and the commands that came out have to be the ones that this test says and that the table gives as the evidence of the name: two names that
// were swapped would write each other's. For the matrices it is the numbers that say which is which.
#include "game_window.hpp"
#include "platform/answers.hpp"
#include "fiber.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/meshes.hpp"
#include "gt/render/pictures.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/shapes.hpp"
#include "gt/render/texture_copies.hpp"
#include "gt/render/textures.hpp"
#include "gt/render/transforms.hpp"

#include <array>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

using gt::Game;
using gt::Ptr;
using gt::game::render_state;
using gt::game::Vector3;
using u32 = std::uint32_t;
namespace render = gt::render;
using render::Command;

int failures = 0;
void check(bool condition, const std::string &what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what.c_str());
    ++failures;
}

constexpr u32 kList = 0x09000000u, kVertices = 0x09010000u, kData = 0x09020000u, kCallerReturn = 0x08A00000u;
constexpr Ptr<float> kNumbers = kData;

// ---- The game's own data that the library reads: made here, with the meaning that its code gives it.

void game_data(psprecomp::GuestMemory &memory) {
    for (u32 at = 0x08CB6180u; at < 0x08CB6210u; at += 4u) memory.store32(at, 0x3F800000u);  // the constants: all 1
    memory.store32(0x08CB61B4u, 0xC0000000u);                                                 // -2, of the orthographic projection
    constexpr std::array<u32, 12> writers = {0x08B59728u, 0x08B59508u, 0x08B595C8u, 0x08B5965Cu, 0x08B5940Cu, 0x08B593B4u,
                                             0x08B59394u, 0x08B597B4u, 0x08B59360u, 0x08B59334u, 0x08B5985Cu, 0x08B5927Cu};
    for (u32 n = 0u; n < 12u; ++n) memory.store32(0x08CE0E54u - 4u * (32u - n), writers[n]);
    for (u32 n = 0u; n < 4u; ++n) {
        memory.store32(0x08C9565Cu + 4u * n, 0xFFFFFFFFu);  // what a change of this stack makes old: everything
        memory.store16(0x08C9566Cu + 2u * n, static_cast<std::uint16_t>(n < 3u ? 1u << n : 0u));
    }
    constexpr std::array<u32, 16> by_number = {0x08B56E50u, 0x08B56E58u, 0x08B56E60u, 0x08B56E68u, 0x08B56E70u, 0x08B56E78u, 0x08B56E80u, 0x08B56E88u,
                                               0x08B56E90u, 0x08B56E98u, 0x08B56EA0u, 0x08B56EA8u, 0x08B56EB0u, 0u,          0u,          0x08B56EB8u};
    for (u32 n = 0u; n < 16u; ++n) memory.store32(0x08C95674u + 4u * n, by_number[n]);
}

void fresh(Game &game) {
    for (u32 at = 0u; at < 0x12F0u; at += 4u) game.rt.memory().store32(gt::address_of(render_state->vblanks) - 0x20u + at, 0u);
    for (u32 at = 0u; at < 0x400u; at += 4u) game.rt.memory().store32(kData + at, 0u);
    render_state->list = kList;
    render_state->vertices_top = kVertices;
    render_state->switches_ours = 0x3FFFFu;
    for (u32 n = 0u; n < 12u; ++n) render_state->texture_commands[n] = render::command(Command::TextureMapping + n);  // as 08B5A344 leaves them
    auto &blocks = render_state->video_blocks;
    for (u32 at = 0x200u; at < 0x206u; ++at) game.rt.memory().store8(gt::address_of(blocks) + at, 0xFFu);  // the lists of pieces: nobody is in them
    auto &matrices = render_state->matrices;
    matrices.world = gt::address_of(matrices.world_stack[0]);
    matrices.projection = gt::address_of(matrices.projection_stack[0]);
    matrices.texture = gt::address_of(matrices.texture_stack[0]);
    matrices.fourth = gt::address_of(matrices.fourth_stack[0]);
    matrices.stack = 4u;  // none: the first call of select_matrices reads the masks
    for (const u32 which : {3u, 2u, 1u, 0u}) {
        render::select_matrices(game, which);
        render::load_identity(game);
    }
    render_state->pending = 0u;
    matrices.unsent = 0u;
}

std::vector<u32> written() {
    std::vector<u32> words;
    const Ptr<render::OpenList> open = render_state->open_list;  // its own numbers come before its commands
    const u32 start = open != 0u ? u32(open->start) : kList, end = Ptr<render::List>(render_state->list).address;
    for (u32 at = start; at < end; at += 4u) words.push_back(*Ptr<u32>(at));
    return words;
}

// ---- The commands by name, from their header, and the evidence of each function, from the table.

std::map<std::string, u32> commands;
std::map<std::string, std::string> evidence;

void read_files() {
    std::string line;
    std::ifstream header(GT_COMMANDS_HEADER);
    while (std::getline(header, line)) {
        const auto equals = line.find(" = 0x");
        if (line.starts_with("    ") && equals != std::string::npos)
            commands[line.substr(4u, equals - 4u)] = static_cast<u32>(std::stoul(line.substr(equals + 3u), nullptr, 16));
    }
    std::ifstream table(GT_RENDER_TABLE);
    while (std::getline(table, line)) {
        std::istringstream columns(line);
        std::string address, name, result, why;
        std::getline(columns, address, '\t'), std::getline(columns, name, '\t'), std::getline(columns, result, '\t'), std::getline(columns, why);
        if (!line.starts_with("#") && name != "-") evidence[name] = why;
    }
}

struct Expected {
    u32 command;
    int value;  // -1: any
};
std::vector<Expected> parsed(const std::string &text) {  // Name, Name+n, Name*times, 0xNN, each with =value or without
    std::vector<Expected> out;
    std::istringstream words(text);
    for (std::string word; words >> word;) {
        const auto equals = word.find('='), plus = word.find('+'), times = word.find('*');
        const std::string name = word.substr(0u, std::min(std::min(equals, plus), times));
        const u32 first = name.starts_with("0x") ? static_cast<u32>(std::stoul(name, nullptr, 16)) : commands.contains(name) ? commands[name] : 0u;
        out.insert(out.end(), times == std::string::npos ? 1u : std::stoul(word.substr(times + 1u)),
                   {first + (plus == std::string::npos ? 0u : static_cast<u32>(std::stoul(word.substr(plus + 1u)))),
                    equals == std::string::npos ? -1 : std::stoi(word.substr(equals + 1u))});
    }
    return out;
}

std::string shown(const std::vector<u32> &words) {
    std::string out;
    for (const u32 word : words) {
        std::string name = "?";
        for (const auto &[one, number] : commands)
            if (number == word >> 24u) name = one;
        char text[64];
        std::snprintf(text, sizeof text, " %s(%02X)=%X", name.c_str(), word >> 24u, word & 0xFFFFFFu);
        out += text;
    }
    return out;
}

// ---- The functions that work on matrices and points, by the numbers that they leave: four to a column, the translation in the last one.

using Numbers = std::array<float, 16>;
constexpr u32 kOut = kData + 0x200u, kMatrix = kData + 0x100u, kPoint = kData + 0x40u;
Numbers read(u32 at) {
    Numbers m;
    for (u32 n = 0u; n < 16u; ++n) m[n] = Ptr<float>(at)[n];
    return m;
}
void write(u32 at, std::initializer_list<float> numbers) {
    for (const float number : numbers) *Ptr<float>(at) = number, at += 4u;
}
Numbers top(Game &g) { return render::store_matrix(g, kOut), read(kOut); }
constexpr Numbers kIdentity = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
bool with(const Numbers &m, std::initializer_list<std::pair<u32, float>> others) {  // the identity but for these
    Numbers wanted = kIdentity;
    for (const auto &[at, number] : others) wanted[at] = number;
    for (u32 n = 0u; n < 16u; ++n)
        if (std::fabs(m[n] - wanted[n]) > 1e-5f) return false;
    return true;
}
bool numbers_at(u32 at, std::initializer_list<float> wanted) {
    for (const float number : wanted) {
        if (std::fabs(*Ptr<float>(at) - number) > 1e-5f) return false;
        at += 4u;
    }
    return true;
}

void twice_and_moved(Game &g) {
    render::translate(g, 10.0f, 20.0f, 30.0f), render::scale(g, 2.0f, 2.0f, 2.0f);
    write(kPoint, {1.0f, 2.0f, 3.0f, 0.0f});
}

struct NumbersCase {
    const char *name;
    std::function<bool(Game &)> right;
};
const std::vector<NumbersCase> &numbers_cases() {
    static const std::vector<NumbersCase> all = {
        {"load_identity", [](Game &g) { return render::translate(g, 1.0f, 2.0f, 3.0f), render::load_identity(g), with(top(g), {}); }},
        {"store_matrix", [](Game &g) { return with(top(g), {}); }},
        {"load_matrix",
         [](Game &g) {
             write(kMatrix, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16});
             return render::load_matrix(g, kMatrix), top(g) == read(kMatrix);
         }},
        {"translate", [](Game &g) { return render::translate(g, 1.0f, 2.0f, 3.0f), with(top(g), {{12u, 1.0f}, {13u, 2.0f}, {14u, 3.0f}}); }},
        {"scale", [](Game &g) { return render::scale(g, 2.0f, 3.0f, 4.0f), with(top(g), {{0u, 2.0f}, {5u, 3.0f}, {10u, 4.0f}}); }},
        // A quarter turn, in degrees: x goes to y, y to z, z to x.
        {"rotate_z", [](Game &g) { return render::rotate_z(g, 90.0f), with(top(g), {{0u, 0.0f}, {1u, 1.0f}, {4u, -1.0f}, {5u, 0.0f}}); }},
        {"rotate_x", [](Game &g) { return render::rotate_x(g, 90.0f), with(top(g), {{5u, 0.0f}, {6u, 1.0f}, {9u, -1.0f}, {10u, 0.0f}}); }},
        {"rotate_y", [](Game &g) { return render::rotate_y(g, 90.0f), with(top(g), {{0u, 0.0f}, {2u, -1.0f}, {8u, 1.0f}, {10u, 0.0f}}); }},
        {"rotate", [](Game &g) { return render::rotate(g, 90.0f, 0.0f, 0.0f, 3.0f), with(top(g), {{0u, 0.0f}, {1u, 1.0f}, {4u, -1.0f}, {5u, 0.0f}}); }},
        {"multiply_matrix",
         [](Game &g) {  // the new one first: what is moved is then made twice as large
             render::translate(g, 1.0f, 2.0f, 3.0f), render::store_matrix(g, kMatrix), render::load_identity(g), render::scale(g, 2.0f, 2.0f, 2.0f);
             return render::multiply_matrix(g, kMatrix), with(top(g), {{0u, 2.0f}, {5u, 2.0f}, {10u, 2.0f}, {12u, 2.0f}, {13u, 4.0f}, {14u, 6.0f}});
         }},
        {"multiply_matrix_unaligned",
         [](Game &g) {
             render::translate(g, 1.0f, 2.0f, 3.0f), render::store_matrix(g, kMatrix), render::load_identity(g), render::scale(g, 2.0f, 2.0f, 2.0f);
             for (u32 n = 64u; n-- != 0u;) g.rt.memory().store8(kMatrix + 1u + n, g.rt.memory().load8(kMatrix + n));
             return render::multiply_matrix_unaligned(g, kMatrix + 1u),
                    with(top(g), {{0u, 2.0f}, {5u, 2.0f}, {10u, 2.0f}, {12u, 2.0f}, {13u, 4.0f}, {14u, 6.0f}});
         }},
        {"invert_matrix",
         [](Game &g) {
             render::scale(g, 2.0f, 2.0f, 2.0f), render::translate(g, 1.0f, 2.0f, 3.0f);
             return render::invert_matrix(g), with(top(g), {{0u, 0.5f}, {5u, 0.5f}, {10u, 0.5f}, {12u, -1.0f}, {13u, -2.0f}, {14u, -3.0f}});
         }},
        {"transpose_matrix",
         [](Game &g) { return render::translate(g, 1.0f, 2.0f, 3.0f), render::transpose_matrix(g), with(top(g), {{3u, 1.0f}, {7u, 2.0f}, {11u, 3.0f}}); }},
        {"clear_translation",
         [](Game &g) {
             render::scale(g, 2.0f, 3.0f, 4.0f), render::translate(g, 1.0f, 2.0f, 3.0f);
             return render::clear_translation(g), with(top(g), {{0u, 2.0f}, {5u, 3.0f}, {10u, 4.0f}});
         }},
        {"push_matrix",
         [](Game &g) {  // the new top is a copy, and the old one stays under it
             render::translate(g, 1.0f, 2.0f, 3.0f), render::push_matrix(g);
             const bool copied = with(top(g), {{12u, 1.0f}, {13u, 2.0f}, {14u, 3.0f}});
             render::load_identity(g), render::pop_matrix(g);
             return copied && with(top(g), {{12u, 1.0f}, {13u, 2.0f}, {14u, 3.0f}});
         }},
        {"pop_matrix", [](Game &g) { return render::push_matrix(g), render::scale(g, 2.0f, 2.0f, 2.0f), render::pop_matrix(g), with(top(g), {}); }},
        {"select_matrices",
         [](Game &g) {  // 1: the projection's; the world's (0) stays as it was
             render::select_matrices(g, 1u), render::scale(g, 2.0f, 2.0f, 2.0f);
             const bool changed = with(read(render_state->matrices.projection), {{0u, 2.0f}, {5u, 2.0f}, {10u, 2.0f}});
             return render::select_matrices(g, 0u), changed && with(top(g), {});
         }},
        {"get_matrix",
         [](Game &g) {
             render::translate(g, 1.0f, 2.0f, 3.0f), render::select_matrices(g, 1u);
             render::get_matrix(g, 0u, kOut, 0u, 0u);
             const bool as_it_is = with(read(kOut), {{12u, 1.0f}, {13u, 2.0f}, {14u, 3.0f}});
             render::get_matrix(g, 0u, kOut, 1u, 0u);
             const bool transposed = with(read(kOut), {{3u, 1.0f}, {7u, 2.0f}, {11u, 3.0f}});
             return render::get_matrix(g, 0u, kOut, 0u, 1u), as_it_is && transposed && with(read(kOut), {{12u, -1.0f}, {13u, -2.0f}, {14u, -3.0f}});
         }},
        {"orthographic",
         [](Game &g) {  // the screen: its corners go to -1 and 1, the top one up
             return render::orthographic(g, 0.0f, 480.0f, 272.0f, 0.0f, -1.0f, 1.0f),
                    with(top(g), {{0u, 2.0f / 480.0f}, {5u, -2.0f / 272.0f}, {10u, -1.0f}, {12u, -1.0f}, {13u, 1.0f}, {14u, 0.0f}});
         }},
        // A point through them. The world's matrix makes it twice as large and moves it.
        {"transform_point", [](Game &g) { return twice_and_moved(g), render::transform_point(g, kOut, kPoint), numbers_at(kOut, {12.0f, 24.0f, 36.0f}); }},
        {"transform_point_to_vector",
         [](Game &g) { return twice_and_moved(g), render::transform_point_to_vector(g, kOut, kPoint), numbers_at(kOut, {12.0f, 24.0f, 36.0f, 1.0f}); }},
        {"transform_vector", [](Game &g) { return twice_and_moved(g), render::transform_vector(g, kOut, kPoint), numbers_at(kOut, {2.0f, 4.0f, 6.0f, 0.0f}); }},
        {"transform_point_back",
         [](Game &g) {
             twice_and_moved(g), write(kPoint, {12.0f, 24.0f, 36.0f});
             return render::transform_point_back(g, kOut, kPoint), numbers_at(kOut, {1.0f, 2.0f, 3.0f});
         }},
        {"transform_point_with",
         [](Game &g) {
             twice_and_moved(g), render::select_matrices(g, 1u);
             render::transform_point_with(g, 0u, kOut, kPoint, 0u, 0u);
             const bool as_it_is = numbers_at(kOut, {12.0f, 24.0f, 36.0f});
             render::transform_point_with(g, 0u, kOut, kPoint, 1u, 0u);
             const bool transposed = numbers_at(kOut, {2.0f, 4.0f, 6.0f, 141.0f});
             return render::transform_point_with(g, 0u, kOut, kPoint, 0u, 1u), as_it_is && transposed && numbers_at(kOut, {-4.5f, -9.0f, -13.5f});
         }},
        {"transform_direction_with",
         [](Game &g) { return twice_and_moved(g), render::transform_direction_with(g, 0u, kOut, kPoint, 0u, 0u), numbers_at(kOut, {2.0f, 4.0f, 6.0f}); }},
        {"transform_vector_with",
         [](Game &g) { return twice_and_moved(g), render::transform_vector_with(g, 0u, kOut, kPoint, 0u, 0u), numbers_at(kOut, {2.0f, 4.0f, 6.0f, 0.0f}); }},
        {"sin_cos", [](Game &g) { return render::sin_cos(g, kOut, kOut + 4u, 30.0f), numbers_at(kOut, {0.5f, 0.8660254f}); }},
    };
    return all;
}

struct Case {
    const char *name;
    const char *writes;
    std::function<void(Game &)> run;
};

// Runs `body` as a decompiled function that the dispatcher entered, until the thread is back at its caller.
void on_a_fiber(psprecomp::Runtime &rt, std::function<void(Game &)> body) {
    static std::function<void(Game &)> current;
    current = std::move(body);
    psprecomp::AllegrexContext ctx{};
    ctx.gpr[29] = 0x09F00000u, ctx.gpr[31] = kCallerReturn;
    gt::fiber::run(rt, ctx, [](psprecomp::Runtime &r, psprecomp::AllegrexContext &c) { Game game{r, c}; current(game); }, 0x08900A00u);
    for (int step = 0; step < 4096 && ctx.pc != kCallerReturn && !rt.stopped(); ++step) {
        const auto function = rt.function_at(ctx.pc);
        if (function == nullptr) break;
        function(rt, ctx);
    }
    check(ctx.pc == kCallerReturn && ctx.gpr[29] == 0x09F00000u && !rt.stopped(), "the thread is back at its caller " + rt.stop_reason());
}

const std::vector<Case> &cases() {
    static const std::vector<Case> all = {
        // Whether a point is drawn, and how it is mixed.
        {"enable", "Light0=1", [](Game &g) { render::enable(g, 101u); }},
        {"disable", "Light0=0",
         [](Game &g) {
             render_state->switches = render_state->switches_sent = 2u;
             render::disable(g, 101u);
         }},
        {"set_alpha_test", "AlphaTest", [](Game &g) { render::set_alpha_test(g, 1u, 2u, 3u); }},
        {"set_alpha_test_scaled", "AlphaTest", [](Game &g) { render::set_alpha_test_scaled(g, 1u, 0.5f); }},
        {"set_stencil_test", "StencilTest", [](Game &g) { render::set_stencil_test(g, 1u, 2u, 3u); }},
        {"set_stencil_action", "StencilAction", [](Game &g) { render::set_stencil_action(g, 0u, 0x10u, 0x20u); }},
        {"set_depth_test", "DepthTest", [](Game &g) { render::set_depth_test(g, 1u); }},
        {"set_depth_written", "DepthKept", [](Game &g) { render::set_depth_written(g, 1u); }},
        {"set_colour_written", "ColourKept", [](Game &g) { render::set_colour_written(g, 1u, 1u, 1u, 1u); }},
        {"set_blend", "Blend", [](Game &g) { render::set_blend(g, 0u, 2u, 3u); }},
        {"set_blend_factors", "Blend", [](Game &g) { render::set_blend_factors(g, 2u, 3u); }},
        {"set_blend_operation", "Blend",
         [](Game &g) {
             render_state->blend_source = render_state->blend_target = 2u;
             render::set_blend_operation(g, 1u);
         }},
        {"set_blend_preset", "Blend BlendColourA BlendColourB", [](Game &g) { render::set_blend_preset(g, 0x64u, 0.5f); }},
        {"set_culled_side", "FrontFace=0",
         [](Game &g) {
             render_state->front_face = 1u;
             render::set_culled_side(g, 1u);
         }},
        {"set_front_face", "FrontFace=0",
         [](Game &g) {
             render_state->culled_side = 1u;
             render::set_front_face(g, 1u);
         }},
        {"set_scissor", "ScissorStart ScissorEnd", [](Game &g) { render::set_scissor(g, 1u, 2u, 3u, 4u); }},
        {"set_viewport", "ScreenScaleX ScreenScaleY ScreenCentreX ScreenCentreY ScissorStart ScissorEnd",
         [](Game &g) { render::set_viewport(g, 1u, 2u, 3u, 4u); }},
        {"set_depth_range", "ScreenScaleZ ScreenCentreZ DepthLowest DepthHighest", [](Game &g) { render::set_depth_range(g, 0.0f, 1.0f); }},
        {"set_depth_offset", "ScreenScaleZ ScreenCentreZ DepthLowest DepthHighest", [](Game &g) { render::set_depth_offset(g, 0.5f); }},
        {"clear", "Clear Base Vertices VertexFormat Draw Clear", [](Game &g) { render::clear(g, 2u); }},
        // Colours, lights and fog.
        {"set_ambient", "AmbientColour AmbientAlpha", [](Game &g) { render::set_ambient(g, 0u, 0x11223344u); }},
        {"set_ambient_from", "AmbientColour=0 AmbientAlpha=0", [](Game &g) { render::set_ambient_from(g, 0u, kData); }},
        {"set_separate_specular", "SeparateSpecular", [](Game &g) { render::set_separate_specular(g, 3u, 1u); }},
        {"set_material_colour", "MaterialAmbient MaterialDiffuse MaterialAlpha", [](Game &g) { render::set_material_colour(g, 0u, 2u, 0x11223344u); }},
        {"set_material_shine", "MaterialShine", [](Game &g) { render::set_material_shine(g, 0u, 2.0f); }},
        {"set_material_from_vertex", "MaterialFromVertex", [](Game &g) { render::set_material_from_vertex(g, 0u, 1u); }},
        {"set_light_colour", "0x8F", [](Game &g) { render::set_light_colour(g, 101u, 0u, 0x11223344u); }},
        {"set_light_number", "0x7B", [](Game &g) { render::set_light_number(g, 101u, 8u, 1.0f); }},
        {"set_light", "0x90", [](Game &g) { render::set_light(g, 101u, 1u, kNumbers); }},
        {"set_fog_colour", "FogColour", [](Game &g) { render::set_fog_colour(g, 0.1f, 0.2f, 0.3f); }},
        {"set_fog_range", "FogEnd FogScale", [](Game &g) { render::set_fog_range(g, 1.0f, 2.0f); }},
        {"set_dither", "Dither0 Dither0+1 Dither0+2 Dither0+3", [](Game &g) { render::set_dither(g, kData); }},
        // Textures.
        {"set_texture", "Texture0 TextureWidth0 TextureMapping+3 TextureMapping+11", [](Game &g) { render::set_texture(g, 0u, 0x04100000u, 3u, 64u); }},
        {"flush_texture", "TextureMapping+11", [](Game &g) { render::flush_texture(g); }},
        {"resend_texture", "TextureMapping",
         [](Game &g) {
             render_state->texture_given = 1u;
             render::resend_texture(g, 1u);
         }},
        {"set_texture_option", "TextureMapping+9", [](Game &g) { render::set_texture_option(g, 0u, 1u); }},
        {"set_texture_offset", "TextureOffsetU TextureOffsetV", [](Game &g) { render::set_texture_offset(g, 1.0f, 2.0f); }},
        {"set_texture_scale", "TextureScaleU TextureScaleV", [](Game &g) { render::set_texture_scale(g, 1.0f, 2.0f); }},
        {"set_texture_size", "TextureSize0=1286", [](Game &g) { render::set_texture_size(g, 0u, 64u, 32u); }},
        {"set_texture_size_powers", "TextureSize0=1286", [](Game &g) { render::set_texture_size_powers(g, 0u, 6u, 5u); }},
        {"use_texture", "Base Call TextureMapping+11",
         [](Game &g) {
             g.rt.memory().store32(kData, 0x09000100u);
             render::use_texture(g, kData);
         }},
        {"make_palette_copies",
         "Base Jump CopyFromPlace CopyToPlace CopySize CopyStart Return Texture0 TextureWidth0 Palette PaletteTop TextureSize0 "
         "TextureOffsetU TextureOffsetV TextureScaleU TextureScaleV TextureMapping+2 TextureMapping+3 TextureMapping+4 TextureMapping+5 TextureMapping+6 "
         "TextureMapping+7 TextureMapping+11",
         [](Game &g) { render::make_palette_copies(g, 0x04000000u, 0x04001000u, 64u, 1u); }},
        {"copy_palettes", "CopyFrom CopyFromWidth CopyTo CopyToWidth Base Call TextureSync",
         [](Game &g) { render::copy_palettes(g, 0x04000000u, 0x04001000u); }},
        // Vertices.
        {"set_vertices", "Base Vertices", [](Game &g) { render::set_vertices(g, kVertices); }},
        {"set_vertex_format", "VertexFormat", [](Game &g) { render::set_vertex_format(g, 0u, 0u, 0u, 0u, 3u, 0u); }},
        {"draw_vertices", "Draw", [](Game &g) { render::draw_vertices(g, 3u, 3u); }},
        {"draw_line", "Base Vertices VertexFormat Draw", [](Game &g) { render::draw_line(g, kData, kData + 0x10u); }},
        {"fill_rectangle", "Base Vertices VertexFormat Draw", [](Game &g) { render::fill_rectangle(g, 1u, 2u, 3u, 4u); }},
        {"fill_rectangle_in_space", "Base Vertices VertexFormat Draw", [](Game &g) { render::fill_rectangle_in_space(g, 1.0f, 2.0f, 3.0f, 4.0f); }},
        {"draw_textured_rectangle", "Base Vertices VertexFormat Draw", [](Game &g) { render::draw_textured_rectangle(g, 1u, 2u, 3u, 4u, 0u, 0u, 2u, 2u); }},
        {"draw_textured_rectangle_scaled", "Base Vertices VertexFormat Draw",
         [](Game &g) { render::draw_textured_rectangle_scaled(g, 1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 0.0f, 1.0f, 1.0f); }},
        {"draw_points", "Base Vertices VertexFormat Draw", [](Game &g) { render::draw_points(g, 0u, kData, 3u, kData + 0x100u); }},
        {"draw_coloured_points", "Base Vertices VertexFormat Draw",
         [](Game &g) { render::draw_coloured_points(g, 0u, kData, 3u, kData + 0x100u, kData + 0x200u); }},
        {"draw_textured_points", "Base Vertices VertexFormat Draw",
         [](Game &g) { render::draw_textured_points(g, 0u, kData, 3u, kData + 0x100u, kData + 0x200u, 0u, 1.0f); }},
        {"set_morph", "Morph0 Morph1", [](Game &g) { render::set_morph(g, 0.25f); }},
        // Pictures and lists.
        {"draw_into_picture",
         "Picture PictureWidth PictureFormat RegionStart RegionEnd ScreenScaleX ScreenScaleY ScreenCentreX ScreenCentreY ScissorStart ScissorEnd ScreenOffsetX "
         "ScreenOffsetY",
         [](Game &g) { render::draw_into_picture(g, kData); }},
        {"use_picture_as_depth",
         "Depth DepthWidth ScreenScaleZ ScreenCentreZ DepthLowest DepthHighest ScreenScaleX ScreenScaleY ScreenCentreX ScreenCentreY ScissorStart ScissorEnd",
         [](Game &g) { render::use_picture_as_depth(g, kData); }},
        {"begin_list", "Offset Base ViewMatrixRow ViewMatrix*12",
         [](Game &g) {
             render::begin_list(g);
             render_state->pending = render_state->switches_forced = 0u;  // everything has to be sent again
             render_state->matrices.unsent = 0u;
         }},
        {"end_list", "Finish End",
         [](Game &g) {
             render_state->uncached = 1u;
             render_state->open_list = kData;
             render::end_list(g);
         }},
        {"send_pending", "Blend BlendColourA BlendColourB",
         [](Game &g) {
             render_state->pending = render::Pending::Blend;
             render::send_pending(g);
         }},
    };
    return all;
}

// The dispatcher's part of --decomp on: the function of the address that is called.
void installed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static const auto functions = [] {
        std::map<u32, gt::DecompiledFn> all;
        for (const auto &one : gt::decompiled_functions()) all[one.address] = one.fn;
        return all;
    }();
    const u32 address = ctx.pc;
    gt::fiber::run(rt, ctx, functions.at(address), address);
}

// 08B57F2C, which is not decompiled yet: a0 = the inverse of the matrix a1, or as it was when there is none. The original's code, run on three matrices,
// gives the inverse of two and leaves the target of the third, whose columns depend on each other.
void inverse(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    std::array<std::array<double, 8>, 4> row{};
    for (u32 r = 0u; r < 4u; ++r)
        for (u32 c = 0u; c < 4u; ++c) row[r][c] = Ptr<float>(ctx.gpr[5])[4u * c + r], row[r][4u + c] = r == c ? 1.0 : 0.0;
    ctx.pc = ctx.gpr[31];
    for (u32 n = 0u; n < 4u; ++n) {
        u32 largest = n;
        for (u32 r = n + 1u; r < 4u; ++r)
            if (std::fabs(row[r][n]) > std::fabs(row[largest][n])) largest = r;
        if (row[largest][n] == 0.0) return;
        std::swap(row[n], row[largest]);
        for (const double by = row[n][n]; double &number : row[n]) number /= by;
        for (u32 r = 0u; r < 4u; ++r)
            if (const double by = row[r][n]; r != n)
                for (u32 c = 0u; c < 8u; ++c) row[r][c] -= by * row[n][c];
    }
    for (u32 r = 0u; r < 4u; ++r)
        for (u32 c = 0u; c < 4u; ++c) *Ptr<float>(ctx.gpr[4] + 4u * (4u * c + r)) = static_cast<float>(row[r][4u + c]);
}

void the_commands(psprecomp::Runtime &rt) {
    std::set<std::string> seen;
    for (const Case &one : cases()) {
        const std::string name = one.name;
        seen.insert(name);
        std::vector<u32> words;
        on_a_fiber(rt, [&](Game &game) {
            fresh(game);
            one.run(game);
            render::send_pending(game);
            words = written();
        });
        const auto expected = parsed(one.writes);
        bool same = expected.size() == words.size();
        for (std::size_t n = 0u; same && n < words.size(); ++n)
            same = expected[n].command != 0u && expected[n].command == words[n] >> 24u &&
                   (expected[n].value < 0 || static_cast<u32>(expected[n].value) == (words[n] & 0xFFFFFFu));
        check(same, name + " writes" + shown(words) + ", not " + one.writes);
        check(evidence.contains(name) && evidence[name] == std::string("writes ") + one.writes, name + ": the table says `" + evidence[name] + "`");
    }
    for (const auto &[name, why] : evidence)
        if (why.starts_with("writes")) check(seen.contains(name), name + ": the table says that it writes commands, and nobody calls it here");
}

void the_numbers(psprecomp::Runtime &rt) {
    std::set<std::string> seen;
    for (const NumbersCase &one : numbers_cases()) {
        seen.insert(one.name);
        bool right = false;
        on_a_fiber(rt, [&](Game &game) { fresh(game), right = one.right(game); });
        std::string left;
        for (const float number : read(kOut)) left += ' ' + std::to_string(number);
        check(right, std::string(one.name) + " leaves other numbers:" + left);
        check(evidence.contains(one.name) && evidence[one.name].starts_with("numbers: "),
              std::string(one.name) + ": the table does not say that its numbers are checked");
    }
    for (const auto &[name, why] : evidence)
        if (why.starts_with("numbers: ")) check(seen.contains(name), name + ": the table says that its numbers are checked, and nobody calls it here");
}

// A mod that hooks the address of a function of the library is called by those who use the name.
int heard = 0;
void hook(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ++heard;
    ctx.gpr[4] += 100u;  // and it can change what is asked for
    installed(rt, ctx);
}
void the_hook(psprecomp::Runtime &rt) {
    constexpr u32 kSetScissor = 0x08B58978u;
    const auto left = [&rt] {
        u32 x = 0u;
        on_a_fiber(rt, [&](Game &game) { fresh(game), render::set_scissor(game, 1u, 2u, 3u, 4u), x = render_state->scissor_x; });
        return x;
    };
    check(left() == 1u && heard == 0, "without a hook the function is called directly");
    const auto original = rt.function_at(kSetScissor);
    rt.register_function(kSetScissor, &hook, "hook");
    gt::hold_direct_calls(kSetScissor, true);
    check(left() == 101u && heard == 1, "a hook at the address hears the call by name and changes it");
    rt.register_function(kSetScissor, original, "set_scissor");
    gt::hold_direct_calls(kSetScissor, false);
    check(left() == 1u && heard == 1, "and it is called directly again when the mod goes");
}

}  // namespace

// ---- What the library calls outside itself, and no function that this test calls needs. The two of the C library do their work.
namespace gt::host {
s32 change_current_thread_attr(u32, u32) { return {}; }
s32 create_lw_mutex(u32, u32, u32, s32, u32) { return {}; }
void dcache_writeback_all() {}
s32 delete_lw_mutex(u32) { return {}; }
s32 display_set_frame_buf(u32, s32, s32, s32) { return {}; }
s32 display_set_mode(s32, s32, s32) { return {}; }
s32 ge_draw_sync(u32) { return {}; }
u32 ge_edram_get_addr() { return {}; }
u32 ge_edram_get_size() { return {}; }
s32 ge_list_enqueue(u32, u32, s32, u32) { return {}; }
s32 ge_list_sync(u32, u32) { return {}; }
s32 ge_set_callback(u32) { return {}; }
s32 ge_unset_callback(u32) { return {}; }
}  // namespace gt::host
namespace gt::game {
GT_FUNCTION(0x08B84B5Cu, func_08B84B5C, Word, (Game &, u32, u32, u32)) { return 0u; }
GT_FUNCTION(0x08C53CC4u, func_08C53CC4, Void, (Game &, u32, Ptr<Object_08B531B4>)) {}
GT_FUNCTION(0x08C53CDCu, func_08C53CDC, Void, (Game &, u32, Ptr<Object_08C53CDC_1>)) {}
GT_FUNCTION(0x08B79A88u, gt_libc_memcpy, Word, (Game &game, Ptr<Object_0880D054_2> dest, Ptr<u8> from, u32 count)) {
    for (u32 n = 0u; n < count; ++n) game.rt.memory().store8(dest + n, game.rt.memory().load8(from + n));
    return dest;
}
GT_FUNCTION(0x08B36018u, gt_libc_memset, Word, (Game &game, Ptr<u8> dest, u32 value, u32 count)) {
    for (u32 n = 0u; n < count; ++n) game.rt.memory().store8(dest + n, static_cast<std::uint8_t>(value));
    return dest;
}
}  // namespace gt::game

std::vector<gt::DecompiledFunction> &gt::decompiled_functions() {  // host/diff_harness.cpp's, which needs the whole host
    static std::vector<DecompiledFunction> table;
    return table;
}

int main() {
#ifdef GT_PLAIN_MEMORY
    const gt::GameWindow window;
    psprecomp::Runtime rt(window.ram(), window.video());
    rt.memory().give(gt::GameWindow::kStacks, window.stacks());
    gt::fiber::stacks_from(window.stacks());
#else
    psprecomp::Runtime rt;
#endif
    gt::use_memory(rt.memory());
    psprecomp::set_runtime_thread_identity(1, "A");
    for (const auto &one : gt::decompiled_functions()) {
        rt.register_function(one.address, &installed, one.name);
        gt::allow_direct_calls(one.address);
    }
    rt.register_function(0x08B57F2Cu, &inverse, "inverse");
    read_files();
    check(commands.size() > 80u && evidence.size() > 100u, "the names of the commands and the table are read");
    game_data(rt.memory());
    the_commands(rt);
    the_numbers(rt);
    the_hook(rt);
    if (failures != 0) return 1;
    std::puts("render_names tests passed");
}
