// Buttons and stick. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 ctrl_set_sampling_mode = 0x08C7ABE8u;
inline constexpr u32 ctrl_read_buffer_positive = 0x08C7ABF0u;
inline constexpr u32 ctrl_set_sampling_cycle = 0x08C7ABF8u;
}  // namespace stub

// sceCtrlSetSamplingMode
inline s32 ctrl_set_sampling_mode(Game &game, u32 mode) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ctrl_set_sampling_mode, &host::ctrl_set_sampling_mode, mode);
    return signed_of(call_address(game, stub::ctrl_set_sampling_mode, {mode}).v0);
}

// sceCtrlReadBufferPositive
inline s32 ctrl_read_buffer_positive(Game &game, u32 data, u32 count) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ctrl_read_buffer_positive, &host::ctrl_read_buffer_positive, data, count);
    return signed_of(call_address(game, stub::ctrl_read_buffer_positive, {data, count}).v0);
}

// sceCtrlSetSamplingCycle
inline s32 ctrl_set_sampling_cycle(Game &game, u32 cycle) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ctrl_set_sampling_cycle, &host::ctrl_set_sampling_cycle, cycle);
    return signed_of(call_address(game, stub::ctrl_set_sampling_cycle, {cycle}).v0);
}

}  // namespace gt::platform
