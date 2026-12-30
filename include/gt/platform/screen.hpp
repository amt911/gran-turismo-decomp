// The screen and the graphics chip's lists. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 display_set_mode = 0x08C7AC00u;
inline constexpr u32 display_set_frame_buf = 0x08C7AC08u;
inline constexpr u32 display_wait_vblank = 0x08C7AC10u;
inline constexpr u32 display_wait_vblank_start_cb = 0x08C7AC18u;
inline constexpr u32 ge_list_sync = 0x08C7AC20u;
inline constexpr u32 ge_unset_callback = 0x08C7AC28u;
inline constexpr u32 ge_edram_get_size = 0x08C7AC30u;
inline constexpr u32 ge_set_callback = 0x08C7AC38u;
inline constexpr u32 ge_list_enqueue = 0x08C7AC40u;
inline constexpr u32 ge_draw_sync = 0x08C7AC48u;
inline constexpr u32 ge_edram_get_addr = 0x08C7AC50u;
}  // namespace stub

// sceDisplaySetMode
inline s32 display_set_mode(Game &game, s32 mode, s32 width, s32 height) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::display_set_mode, &host::display_set_mode, mode, width, height);
    return signed_of(call_address(game, stub::display_set_mode, {static_cast<u32>(mode), static_cast<u32>(width), static_cast<u32>(height)}).v0);
}

// sceDisplaySetFrameBuf
inline s32 display_set_frame_buf(Game &game, u32 buffer, s32 buffer_width, s32 format, s32 sync) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::display_set_frame_buf, &host::display_set_frame_buf, buffer, buffer_width, format, sync);
    return signed_of(call_address(game, stub::display_set_frame_buf, {buffer, static_cast<u32>(buffer_width), static_cast<u32>(format),
        static_cast<u32>(sync)}).v0);
}

// sceDisplayWaitVblank
inline s32 display_wait_vblank(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::display_wait_vblank, &host::display_wait_vblank);
    return signed_of(call_address(game, stub::display_wait_vblank, {}).v0);
}

// sceDisplayWaitVblankStartCB
inline s32 display_wait_vblank_start_cb(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::display_wait_vblank_start_cb, &host::display_wait_vblank_start_cb);
    return signed_of(call_address(game, stub::display_wait_vblank_start_cb, {}).v0);
}

// sceGeListSync
inline s32 ge_list_sync(Game &game, u32 list, u32 mode) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ge_list_sync, &host::ge_list_sync, list, mode);
    return signed_of(call_address(game, stub::ge_list_sync, {list, mode}).v0);
}

// sceGeUnsetCallback
inline s32 ge_unset_callback(Game &game, u32 callback) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ge_unset_callback, &host::ge_unset_callback, callback);
    return signed_of(call_address(game, stub::ge_unset_callback, {callback}).v0);
}

// sceGeEdramGetSize
inline u32 ge_edram_get_size(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ge_edram_get_size, &host::ge_edram_get_size);
    return call_address(game, stub::ge_edram_get_size, {}).v0;
}

// sceGeSetCallback
inline s32 ge_set_callback(Game &game, u32 callbacks) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ge_set_callback, &host::ge_set_callback, callbacks);
    return signed_of(call_address(game, stub::ge_set_callback, {callbacks}).v0);
}

// sceGeListEnQueue
inline s32 ge_list_enqueue(Game &game, u32 list, u32 stall, s32 callback, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ge_list_enqueue, &host::ge_list_enqueue, list, stall, callback, options);
    return signed_of(call_address(game, stub::ge_list_enqueue, {list, stall, static_cast<u32>(callback), options}).v0);
}

// sceGeDrawSync
inline s32 ge_draw_sync(Game &game, u32 mode) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ge_draw_sync, &host::ge_draw_sync, mode);
    return signed_of(call_address(game, stub::ge_draw_sync, {mode}).v0);
}

// sceGeEdramGetAddr
inline u32 ge_edram_get_addr(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ge_edram_get_addr, &host::ge_edram_get_addr);
    return call_address(game, stub::ge_edram_get_addr, {}).v0;
}

}  // namespace gt::platform
