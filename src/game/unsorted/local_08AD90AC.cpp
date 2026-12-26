// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08AD90ACu, func_08AD90AC, Void, (Game &game, u32 host)) {
    constexpr u32 state = 0x08D405D0u;
    constexpr u32 log_flags = 0x08CDFB3Cu;
    constexpr u32 logger = 0x08CDFB40u;
    constexpr u32 source_name = 0x08C9085Cu;
    Frame frame(game, 0x20u);
    const auto log_error = [&](u32 line, u32 message) {
        if ((word(game, log_flags) & 1u) != 0u) func_08AD83B8(game, word(game, logger), source_name, line, message);
    };

    if (word(game, state) != 0u) {
        log_error(0x266u, 0x08C908BCu);
        return;
    }
    if ((word(game, log_flags) & 4u) != 0u) func_08AD8464(game, 0x08C908D8u);
    for (u32 offset = 4u; offset <= 0x28u; offset += 4u) put(game, state + offset, 0u);
    put(game, state, 0u);

    const u32 first_handle = func_08AEB850(game, 0x08C908FCu);
    put(game, state + 0x24u, first_handle);
    u32 second_handle = 0u;
    if (first_handle != 0u) {
        second_handle = func_08AEB850(game, 0x08C9090Cu);
        put(game, state + 0x28u, second_handle);
    }
    if (second_handle == 0u) {
        log_error(0x273u, 0x08C9091Cu);
        tear_down_modules(game, state);
        return;
    }
    put(game, state + 8u, func_08AEB954(game));
    put(game, state + 0x20u, 0x2000u);
    put(game, state + 0x14u, 0xFFFFFFFFu);
    func_08AD8960(game, host, 0x08C90934u, state + 0xCu, 0u);
    func_08AD8960(game, host, 0x08C90944u, state + 0x1Cu, 0x20u);

    const u32 block = func_08AD84B4(game, word(game, state + 0x1Cu) * 32u + 0x20u, 1u);
    if (block == 0u) {
        log_error(0x284u, 0x08C9098Cu);
        tear_down_modules(game, state);
        return;
    }
    put(game, state + 0x18u, block);
    // Two 16-byte headers at the start of the block, each pointing at its own run of 16-byte elements after them.
    u32 elements = block + 0x20u;
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 header = word(game, state + 0x18u) + i * 16u;
        put(game, header, elements);
        const u32 capacity = word(game, state + 0x1Cu);
        put(game, header + 0xCu, 0u);
        elements += capacity * 16u;
        put(game, header + 4u, 0u);
        put(game, header + 8u, 0u);
    }
    if (func_08AEAD38(game, host) == 0u || func_08AD9F10(game, host) == 0u || func_08ADB3E8(game, host) == 0u ||
        func_08AE6620(game, host) == 0u || func_08AE2D38(game, host) == 0u || func_08ADDE30(game, host) == 0u || func_08AE9F98(game) == 0u) {
        tear_down_modules(game, state);
        return;
    }
    func_08AD97D8(game, 1u);
    const u32 flags = word(game, log_flags);
    put(game, state, 1u);
    if ((flags & 4u) != 0u) {
        func_08AD8464(game, 0x08C90978u, word(game, state + 0x10u));
        if ((word(game, log_flags) & 4u) != 0u) func_08AD8464(game, 0x08C90954u);
    }
}

} // namespace gt::game
