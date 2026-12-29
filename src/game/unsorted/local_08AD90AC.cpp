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
    func_08AEA0A4(game);
    func_08ADDF3C(game);
    func_08AE2EB4(game);
    func_08AE687C(game);
    func_08ADB4BC(game);
    func_08AD9FF0(game);
    func_08AEB3BC(game);
    const u32 second_handle = word(game, state + 0x28u);
    if (second_handle != 0u) func_08AEB8C8(game, second_handle);
    const u32 first_handle = word(game, state + 0x24u);
    if (first_handle != 0u) func_08AEB8C8(game, first_handle);
    const u32 block = word(game, state + 0x18u);
    if (block != 0u) func_08AD85C8(game, block);
}

} // namespace

// Initialises the module whose state is at 0x08D405D0 for the host. Does nothing when already running; tears down when a step fails.
GT_FUNCTION(0x08AD90ACu, func_08AD90AC, Void, (Game &game, Ptr<s8> host)) {
    constexpr Ptr<Object_08AD90AC_state> state = &g_08D405D0;
    constexpr Ptr<Object_08AD90AC_log_flags> log_flags = &g_08CDFB3C;
    constexpr Ptr<Object_08AD90AC_logger> logger = &g_08CDFB40;
    constexpr Ptr<u8> source_name = text_08C9085C;
    GT_FRAME(0x20u);
    const auto log_error = [&](u32 line, u32 message) {
        if ((log_flags->f0 & 1u) != 0u) func_08AD83B8(game, logger->f0, source_name, line, message);
    };

    if (state->f0 != 0u) {
        log_error(0x266u, text_08C908BC);
        return;
    }
    if ((log_flags->f0 & 4u) != 0u) func_08AD8464(game, text_08C908D8);
    for (u32 offset = 4u; offset <= 0x28u; offset += 4u) put(game, state + offset, 0u);
    state->f0 = 0u;

    const u32 first_handle = func_08AEB850(game, text_08C908FC);
    state->f24 = first_handle;
    u32 second_handle = 0u;
    if (first_handle != 0u) {
        second_handle = func_08AEB850(game, text_08C9090C);
        state->f28 = second_handle;
    }
    if (second_handle == 0u) {
        log_error(0x273u, text_08C9091C);
        tear_down_modules(game, state);
        return;
    }
    state->f8 = func_08AEB954(game);
    state->f20 = 0x2000u;
    state->f14 = 0xFFFFFFFFu;
    func_08AD8960(game, host, text_08C90934, address_of(state->fC), 0u);
    func_08AD8960(game, host, text_08C90944, address_of(state->f1C), 0x20u);

    const Ptr<Object_08AD90AC_block> block = func_08AD84B4(game, state->f1C.f0 * 32u + 0x20u, 1u);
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
        header->f0 = elements;
        const u32 capacity = state->f1C.f0;
        header->fC = 0u;
        elements += capacity * 16u;
        header->f4 = 0u;
        header->f8 = 0u;
    }
    if (func_08AEAD38(game, host) == 0u || func_08AD9F10(game, host) == 0u || func_08ADB3E8(game, host) == 0u ||
        func_08AE6620(game, host) == 0u || func_08AE2D38(game, host) == 0u || func_08ADDE30(game, host) == 0u || func_08AE9F98(game) == 0u) {
        tear_down_modules(game, state);
        return;
    }
    func_08AD97D8(game, 1u);
    const u32 flags = log_flags->f0;
    state->f0 = 1u;
    if ((flags & 4u) != 0u) {
        func_08AD8464(game, text_08C90978, u32(state->f10));
        if ((log_flags->f0 & 4u) != 0u) func_08AD8464(game, text_08C90954);
    }
}

} // namespace gt::game
