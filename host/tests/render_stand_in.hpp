// What a test of the game's graphics library (src/render/psp_lists) needs around it: the game's own data that the library reads, a state like the one it has
// after it begins, a thread to run on, and the functions that it calls outside itself. For one source of each test.
#pragma once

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
#include <functional>
#include <map>
#include <utility>
#include <vector>

namespace render_stand_in {

using gt::Game;
using gt::Ptr;
using gt::game::render_state;
using u32 = std::uint32_t;
namespace render = gt::render;
using render::Command;

constexpr u32 kList = 0x09000000u, kVertices = 0x09010000u, kData = 0x09020000u, kCallerReturn = 0x08A00000u;

// ---- The game's own data that the library reads: made here, with the meaning that its code gives it.

inline void game_data(psprecomp::GuestMemory &memory) {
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

inline void fresh(Game &game) {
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

// The dispatcher's part of --decomp on: the function of the address that is called.
inline void installed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static const auto functions = [] {
        std::map<u32, gt::DecompiledFn> all;
        for (const auto &one : gt::decompiled_functions()) all[one.address] = one.fn;
        return all;
    }();
    const u32 address = ctx.pc;
    gt::fiber::run(rt, ctx, functions.at(address), address);
}

// Runs `body` as a decompiled function that the dispatcher entered, until the thread is back at its caller.
inline bool on_a_fiber(psprecomp::Runtime &rt, std::function<void(Game &)> body) {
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
    return ctx.pc == kCallerReturn && ctx.gpr[29] == 0x09F00000u && !rt.stopped();
}

}  // namespace render_stand_in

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
GT_FUNCTION(0x08B84B5Cu, set_sub_interrupt_handler, Word, (Game &, u32, u32, u32)) { return 0u; }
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
