// Drawing with and without lists: the same calls to the graphics library have to give the renderer the same draws, each with the same state. What is behind
// `render_ge_primitive` is not here: this test takes its place and writes down what it is given.
#include "draw/direct.hpp"
#include "ge_gpu_backend.hpp"
#include "ge_renderer.hpp"
#include "gt/render/output.hpp"
#include "lcs_ge_exec.hpp"
#include "lcs_menu.hpp"
#include "render_stand_in.hpp"
#include "texture_dump.hpp"

#include <array>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace {

using namespace render_stand_in;

int failures = 0;
void check(bool condition, const std::string &what) {
    if (condition) return;
    std::fprintf(stderr, "FAIL: %s\n", what.c_str());
    ++failures;
}

struct Draw {
    std::array<u32, 256> commands;
    lcs::GeTransformState transform;
    u32 vertices, indices, word;
    std::vector<u32> data;  // what the vertices were when it was drawn
};
std::vector<Draw> draws;
bool first_matrix = true;  // of this list
bool dumping = false;      // GT_TEXTURE_DUMP
u32 dumped = 0u;           // draws that the dump has seen

constexpr u32 kListBytes = 0x10000u, kPoints = 0x09100000u, kModel = 0x09110000u, kPixels = 0x09120000u;

}  // namespace

namespace lcs {
bool render_ge_primitive(psprecomp::GuestMemory &memory, const std::array<u32, 256> &commands, const GeTransformState &transform, u32 vertices, u32 indices, u32 word,
                         GeRenderStats &stats, std::string &, u32, std::uint64_t, std::uint64_t, std::uint64_t) {
    Draw draw{commands, transform, vertices, indices, word, {}};
    // These say where the commands were, not what is drawn.
    for (const Command flow : {Command::Jump, Command::Call, Command::Return, Command::Base}) draw.commands[static_cast<u32>(flow)] = 0u;
    for (u32 n = 0u; n < 4u; ++n) draw.data.push_back(memory.load32(vertices + 4u * n));
    draws.push_back(std::move(draw));
    stats.next_vertex_address = vertices + (word & 0xFFFFu) * 8u;
    stats.next_index_address = indices;
    return true;
}
// The numbers of the matrices, in the order in which they come, in one.
void update_ge_transform_state(GeTransformState &state, u32 command, u32 data) noexcept {
    if (std::exchange(first_matrix, false)) state = {};
    state.bone_cursor = (state.bone_cursor ^ (command << 24u | data)) * 0x01000193u;
}
void flush_ge_deferred_rasterization(psprecomp::GuestMemory &) {}
void ge_renderer_forget_content_hashes() noexcept {}
void ge_gpu_backend_note_guest_write(u32, u32) noexcept {}
void lcs_set_ge_command(u32) {}
// As the renderer: the strips that follow, all at once and without coming back for each.
u32 ge_renderer_following_strips(const psprecomp::GuestMemory &memory, std::array<u32, 256> &, u32 list, u32 &, std::uint64_t, const GeTransformState &) {
    u32 words = 0u;
    while (memory.load32(list + 4u * words) >> 24u == 0x04u) ++words;
    return words;
}
}  // namespace lcs
namespace gt::texture_dump {
bool enabled() noexcept { return dumping; }
void on_clut_load(const psprecomp::GuestMemory &, const std::array<u32, 256> &) {}
void on_textured_draw(const psprecomp::GuestMemory &, const std::array<u32, 256> &, u32, u32, u32) { ++dumped; }
}  // namespace gt::texture_dump

namespace {

void begin(Game &game, bool direct) {
    gt::draw::use_direct(direct);
    draws.clear();
    first_matrix = true;
    for (u32 at = 0u; at < 0x2000u; at += 4u) game.rt.memory().store32(kList + at, 0u);
    fresh(game);
    render_state->open_list = 0u;
    render_state->ended_list = 0u;
    render_state->uncached = 0u;
    render::set_list_memory(game, kList, kListBytes);
    render_state->uncached = 1u;  // so that `end_list` does not call the console
}

// As the host does with what the game sends.
void send(Game &game) {
    const u32 start = render_state->ended_list->start;
    if (const auto picture = gt::draw::picture_of(start)) lcs::execute_picture_rendered(game.rt.memory(), *picture);
    else lcs::execute_ge_list_rendered(game.rt.memory(), start);
}

void triangle(u32 vertices, u32 colour) {
    render::write(render::command(Command::AmbientColour, colour));
    render::write_draw(&render_state, vertices, 0x1100u, 3u, 3u);
}

void scene(Game &game) {
    render::begin_list(game);
    triangle(kPoints, 1u);
    render::write_call(&render_state, kModel);  // two draws of its own, and its colour stays
    render::write_draw(&render_state, kPoints + 0x40u, 0x1100u, 3u, 3u);
    render::write(render::command(Command::CopyFrom, kPixels), render::command(Command::CopyFromWidth, 0x90010u), render::command(Command::CopyTo, kPoints + 0x80u),
                  render::command(Command::CopyToWidth, 0x90010u), render::command(Command::CopyFromPlace), render::command(Command::CopyToPlace),
                  render::command(Command::CopySize, 3u), render::command(Command::CopyStart, 1u));
    triangle(kPoints + 0x80u, 2u);  // draws what the copy left
    for (u32 n = 0u; n < 5u; ++n) triangle(kPoints + 0x100u + 0x40u * n, 10u + n);
    render::end_list(game);
}

void same(const std::vector<Draw> &a, const std::vector<Draw> &b, const std::string &what) {
    check(a.size() == b.size(), what + ": " + std::to_string(a.size()) + " draws with lists, " + std::to_string(b.size()) + " without");
    for (std::size_t n = 0u; n < std::min(a.size(), b.size()); ++n) {
        const std::string which = what + ", draw " + std::to_string(n);
        for (u32 c = 0u; c < 256u; ++c) check(a[n].commands[c] == b[n].commands[c], which + ": command " + std::to_string(c));
        check(a[n].transform.bone_cursor == b[n].transform.bone_cursor, which + ": the matrices");
        check(a[n].vertices == b[n].vertices && a[n].word == b[n].word && a[n].data == b[n].data, which + ": the vertices");
    }
}

// The reader keeps the state from one list to the next. Each time it starts from the same one, with values that no scene writes: what is missing is seen.
void forget(Game &game) {
    auto &memory = game.rt.memory();
    u32 at = kModel + 0x100u;
    for (const u32 command : {0x12u, 0x5Cu, 0xB2u, 0xB3u, 0xB4u, 0xB5u, 0xEBu, 0xECu, 0xEEu}) memory.store32(at, command << 24u | 0x5A5A5Au), at += 4u;
    memory.store32(at, render::command(Command::CopyStart)), at += 4u;
    memory.store32(at, render::command(Command::End));
    lcs::execute_ge_list_rendered(memory, kModel + 0x100u);
}

std::vector<Draw> drawn(Game &game, bool direct, void (*what)(Game &)) {
    forget(game);
    begin(game, direct);
    what(game);
    send(game);
    return draws;
}

// A list inside another one: each is drawn when it is sent, with its own commands.
void nested(Game &game) {
    render::begin_list(game);
    triangle(kPoints, 1u);
    render::begin_list(game);
    triangle(kPoints + 0x40u, 2u);
    render::end_list(game);
    send(game);
    triangle(kPoints + 0x80u, 3u);
    render::end_list(game);
}

void everything(Game &game) {
    auto &memory = game.rt.memory();
    const auto data = [&] {
        for (u32 at = 0u; at < 0x400u; at += 4u) memory.store32(kPoints + at, 0x1000u + at), memory.store32(kPixels + at, 0xABC000u + at);
        const std::array<u32, 8> model = {render::command(Command::AmbientColour, 7u), render::base_of(kPoints), render::command(Command::Vertices, kPoints + 0xC0u),
                                          render::draw(3u, 3u), render::command(Command::AmbientColour, 8u), render::draw(3u, 3u), render::command(Command::Return), 0u};
        for (u32 n = 0u; n < model.size(); ++n) memory.store32(kModel + 4u * n, model[n]);
    };
    data();
    const auto lists = drawn(game, false, scene);
    data();
    const auto direct = drawn(game, true, scene);
    check(lists.size() == 10u, "the scene has ten draws");
    same(lists, direct, "the scene");
    check(memory.load32(kList + 0x10u) == 0u, "without lists nothing is written in the list");
    check(direct[4].data[0] == 0xABC000u, "the copy between two draws is made in its place");

    same(drawn(game, false, nested), drawn(game, true, nested), "a list inside another");

    // What is written after the draw and before the picture is sent is seen, as with the list: only the commands are kept.
    const auto written_late = [&](bool without) {
        data();
        forget(game);
        begin(game, without);
        scene(game);
        memory.store32(kPoints, 0x77777777u);                                              // a vertex
        memory.store32(kModel, render::command(Command::AmbientColour, 9u));  // and the material of the model
        send(game);
        return draws;
    };
    const auto late_lists = written_late(false), late_direct = written_late(true);
    same(late_lists, late_direct, "data written late");
    check(late_direct[0].data[0] == 0x77777777u && late_direct[0].data != direct[0].data, "the vertex that was written late is the one that is drawn");
    data();

    // The same list sent twice, and memory that is used again by another list.
    begin(game, true);
    scene(game);
    send(game);
    send(game);
    check(draws.size() == 20u, "a list that is sent twice is drawn twice");
    render_state->list = kList;
    render::begin_list(game);
    triangle(kPoints, 5u);
    render::end_list(game);
    draws.clear();
    send(game);
    check(draws.size() == 1u, "the list that takes the place of another is the one that is drawn");

    unsetenv("GT_LIST_LOG"), unsetenv("GT_GE_LOG");
    check(gt::draw::who_reads_lists() == nullptr, "nobody reads the lists");
    setenv("GT_LIST_LOG", "x", 1);
    check(std::string(gt::draw::who_reads_lists()) == "GT_LIST_LOG", "who writes what is in the lists needs them");
    unsetenv("GT_LIST_LOG");

    // The dump of textures keeps the part of each one that the game shows, so it has to see every strip of a model, not only the first of a group.
    const auto strips = [&](bool dump) {
        const std::array<u32, 6> model = {0x1E000001u, render::draw(4u, 4u), render::draw(4u, 5u), render::draw(4u, 6u), render::command(Command::Return), 0u};
        for (u32 n = 0u; n < model.size(); ++n) memory.store32(kModel + 4u * n, model[n]);
        dumping = dump, dumped = 0u;
        begin(game, true);
        render::begin_list(game);
        render::write_call(&render_state, kModel);
        render::end_list(game);
        send(game);
        dumping = false;
        return draws.size();
    };
    check(strips(false) == 1u, "the strips of a model go in a group");
    check(strips(true) == 3u && dumped == 3u, "the dump of textures sees each strip: " + std::to_string(dumped) + " of 3");
    data();

    // What is not a picture of the library is still read from memory.
    check(gt::draw::picture_of(kModel) == nullptr, "a list that the library did not write has no picture");
    gt::draw::use_direct(false);
    check(render::picture() == nullptr, "with lists there is no picture");
}

}  // namespace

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
    game_data(rt.memory());
    check(on_a_fiber(rt, everything), "the thread is back at its caller " + rt.stop_reason());
    if (failures == 0) std::puts("direct_draw tests passed");
    return failures == 0 ? 0 : 1;
}
