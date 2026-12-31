// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shuts the sub-modules down and releases the two handles and the block held by the module state at `state`.
static void tear_down_modules(Game &game, u32 state) {
    release_global_buffer(game);
    release_global_object_2(game);
    release_and_clear_object(game);
    release_and_clear_table(game);
    release_global_object(game);
    shutdown_entry_system(game);
    shut_down_sound_system(game);
    const u32 second_handle = word(game, state + 0x28u);
    if (second_handle != 0u) release_semaphore_block(game, second_handle);
    const u32 first_handle = word(game, state + 0x24u);
    if (first_handle != 0u) release_semaphore_block(game, first_handle);
    const u32 block = word(game, state + 0x18u);
    if (block != 0u) call_hook_if_non_null(game, block);
}

} // namespace

// Initialises the module whose state is at 0x08D405D0 for the host. Does nothing when already running; tears down when a step fails.
GT_FUNCTION(0x08AD90ACu, initialize_sound_system, Void, (Game &game, Ptr<s8> host)) {
    constexpr Ptr<Object_08AD90AC_state> state = &g_sound_system_state;
    constexpr Ptr<Object_08AD90AC_log_flags> log_flags = &g_log_flags;
    constexpr Ptr<Object_08AD90AC_logger> logger = &g_logger;
    constexpr Ptr<u8> source_name = text_08C9085C;
    GT_FRAME(0x20u);
    const auto log_error = [&](u32 line, u32 message) {
        if ((log_flags->flags & 1u) != 0u) log_formatted_message(game, logger->log_handle, source_name, line, message);
    };

    if (state->f0 != 0u) {
        log_error(0x266u, text_08C908BC);
        return;
    }
    if ((log_flags->flags & 4u) != 0u) print_formatted_message(game, text_08C908D8);
    for (u32 offset = 4u; offset <= 0x28u; offset += 4u) put(game, state + offset, 0u);
    state->f0 = 0u;

    const u32 first_handle = create_semaphore_block(game, text_08C908FC);
    state->f24 = first_handle;
    u32 second_handle = 0u;
    if (first_handle != 0u) {
        second_handle = create_semaphore_block(game, text_08C9090C);
        state->second_handle = second_handle;
    }
    if (second_handle == 0u) {
        log_error(0x273u, text_08C9091C);
        tear_down_modules(game, state);
        return;
    }
    state->f8 = get_current_thread_id(game);
    state->f20 = 0x2000u;
    state->f14 = 0xFFFFFFFFu;
    get_string_or_default_3(game, host, text_08C90934, address_of(state->text_1), 0u);
    get_string_or_default_3(game, host, text_08C90944, address_of(state->text_2), 0x20u);

    const Ptr<Object_08AD90AC_block> block = allocate_aligned_block_2(game, state->text_2.count * 32u + 0x20u, 1u);
    if (block == 0u) {
        log_error(0x284u, text_08C9098C);
        tear_down_modules(game, state);
        return;
    }
    state->f18 = block;
    // Two 16-byte headers at the start of the block, each pointing at its own run of 16-byte elements after them.
    u32 elements = block + 0x20u;
    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<Object_08AD90AC_header> header = address_of(state->f18->f0[i]);
        header->elements = elements;
        const u32 capacity = state->text_2.count;
        header->fC = 0u;
        elements += capacity * 16u;
        header->f4 = 0u;
        header->f8 = 0u;
    }
    if (initialize_audio_system(game, host) == 0u || init_pool_record_2(game, host) == 0u || initialize_node_pool(game, host) == 0u ||
        initialize_pool_table(game, host) == 0u || initialize_manager_pools(game, host) == 0u || initialize_block_pool_2(game, host) == 0u || build_sorted_table_copy(game) == 0u) {
        tear_down_modules(game, state);
        return;
    }
    set_current_index(game, 1u);
    const u32 flags = log_flags->flags;
    state->f0 = 1u;
    if ((flags & 4u) != 0u) {
        print_formatted_message(game, text_08C90978, u32(state->f10));
        if ((log_flags->flags & 4u) != 0u) print_formatted_message(game, text_08C90954);
    }
}

} // namespace gt::game
