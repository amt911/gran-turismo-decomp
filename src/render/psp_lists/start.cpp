// Starting and stopping the library.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/platform/screen.hpp"
#include "gt/platform/threads.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"

namespace gt::game {

using namespace structured;
using render::Command;

// Initialises the display state block at 0x08D6CE00: clears it, fills its settings and a 12-word command table,
// starts the display through the 0x08C7Axxx calls and sets up two buffers. No arguments.
GT_FUNCTION(0x08B5A344u, PspLists_start_library, Void, (Game &game)) {
    constexpr Ptr<render::State> state = &render_state;
    const Ptr<u32> command_table = address_of(render_state->texture_commands[0]);
    GT_FRAME(0x20u);
    g_psp_lists_running = 1u;
    platform::change_current_thread_attr(game, 0u, 0x4000u);
    gt_libc_memset(game, pointer_cast<u8>(state), 0u, 0x12F0u);

    const float scale = g_library_start_scale;
    state->switches = 0x20u;
    state->depth_test = 4u;
    state->depth_far = scale;
    state->culled_side = 2u;
    state->blend_source = 1u;
    state->blend_target = 0u;
    state->uncached = 0u;
    state->clear_depth = scale;
    bits(state->depth_near) = 0u;
    state->front_face = 0u;
    for (u32 which = 0u; which != 12u; ++which) command_table[which] = render::command(Command::TextureMapping + which);

    state->palette_mask = 0xFFu;
    state->f255 = 1u;
    state->texture_given = 0u;
    state->texture_changed = 0u;
    state->f12E0 = 0u;
    state->f12E4 = 0u;
    platform::display_set_mode(game, 0, 0x1E0, 0x110);
    platform::ge_list_enqueue(game, data_psp_list_item, 0u, -1, 0u);
    const u32 field_2C = platform::ge_edram_get_size(game);
    state->video_memory_bytes = field_2C;
    const u32 field_28 = platform::ge_edram_get_addr(game);
    state->video_memory = field_28;
    state->smooth_shading = 1u;
    platform::create_lw_mutex(game, state, text_08CB5774, 0x300u, 0, 0u);
    state->vblanks = 0u;
    state->vblank_handler = 0u;
    set_sub_interrupt_handler(game, 0u, 0x08B5A330u, state);

    // Two (function, argument) pairs on the stack.
    put(game, frame.at(0x8u), 0x08B5A314u);
    put(game, frame.at(0x4u), state);
    put(game, frame.at(0xCu), state);
    put(game, frame.at(0x0u), 0x08B5A2F8u);
    const u32 field_30 = platform::ge_set_callback(game, frame.at(0x0u));
    state->callback = field_30;
    initialize_matrix_state(game, address_of(render_state->matrices));

    const s32 bytes = signed_of(state->video_memory_bytes);
    const u32 base = state->video_memory;
    func_08B59C90(game, address_of(render_state->video_blocks), base, static_cast<u32>(bytes / 0x2000 - 1));
}

// Shuts down the graphics library (state block 0x08D6CE00) and clears the byte at 0x08D6E0F0.
GT_FUNCTION(0x08B5A4FCu, PspLists_stop_library, Word, (Game &game)) {
    u32 result = 0u;
    const Ptr<render::State> state = &render_state;
    GT_FRAME(0x10u);
    platform::delete_lw_mutex(game, state);
    platform::ge_unset_callback(game, state->callback);
    result = set_sub_interrupt_handler(game, state->vblank_handler, 0u, 0u);
    g_psp_lists_running = 0u;
    return result;
}

GT_FUNCTION(0x08B5A548u, func_08B5A548, Void, (Game &)) {
}

GT_FUNCTION(0x08B5A550u, func_08B5A550, Void, (Game &)) {
}

} // namespace gt::game
