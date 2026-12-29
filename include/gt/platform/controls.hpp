// Buttons and stick. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 ctrl_set_sampling_mode = 0x08C7ABE8u;
inline constexpr u32 ctrl_read_buffer_positive = 0x08C7ABF0u;
inline constexpr u32 ctrl_set_sampling_cycle = 0x08C7ABF8u;
}  // namespace stub

// sceCtrlSetSamplingMode
inline s32 ctrl_set_sampling_mode(Game &game, u32 mode) { return signed_of(call_address(game, stub::ctrl_set_sampling_mode, {mode}).v0); }

// sceCtrlReadBufferPositive
inline s32 ctrl_read_buffer_positive(Game &game, u32 data, u32 count) {
    return signed_of(call_address(game, stub::ctrl_read_buffer_positive, {data, count}).v0);
}

// sceCtrlSetSamplingCycle
inline s32 ctrl_set_sampling_cycle(Game &game, u32 cycle) { return signed_of(call_address(game, stub::ctrl_set_sampling_cycle, {cycle}).v0); }

}  // namespace gt::platform
