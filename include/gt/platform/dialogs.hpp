// The console's own dialogs: saved games, messages, network settings. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 utility_load_module = 0x08C7B168u;
inline constexpr u32 utility_msg_dialog_init_start = 0x08C7B170u;
inline constexpr u32 utility_get_system_param_string = 0x08C7B178u;
inline constexpr u32 utility_msg_dialog_abort = 0x08C7B180u;
inline constexpr u32 utility_netconf_init_start = 0x08C7B188u;
inline constexpr u32 utility_savedata_init_start = 0x08C7B190u;
inline constexpr u32 utility_netconf_get_status = 0x08C7B198u;
inline constexpr u32 utility_msg_dialog_shutdown_start = 0x08C7B1A0u;
inline constexpr u32 utility_savedata_get_status = 0x08C7B1A8u;
inline constexpr u32 utility_netconf_update = 0x08C7B1B0u;
inline constexpr u32 utility_msg_dialog_update = 0x08C7B1B8u;
inline constexpr u32 utility_savedata_shutdown_start = 0x08C7B1C0u;
inline constexpr u32 utility_msg_dialog_get_status = 0x08C7B1C8u;
inline constexpr u32 utility_get_system_param_int = 0x08C7B1D0u;
inline constexpr u32 utility_savedata_update = 0x08C7B1D8u;
inline constexpr u32 utility_unload_module = 0x08C7B1E0u;
inline constexpr u32 utility_netconf_shutdown_start = 0x08C7B1E8u;
}  // namespace stub

// sceUtilityLoadModule
inline s32 utility_load_module(Game &game, u32 module) { return signed_of(call_address(game, stub::utility_load_module, {module}).v0); }

// sceUtilityMsgDialogInitStart
inline s32 utility_msg_dialog_init_start(Game &game, u32 parameters) {
    return signed_of(call_address(game, stub::utility_msg_dialog_init_start, {parameters}).v0);
}

// sceUtilityGetSystemParamString
inline s32 utility_get_system_param_string(Game &game, u32 id, u32 text, s32 bytes) {
    return signed_of(call_address(game, stub::utility_get_system_param_string, {id, text, static_cast<u32>(bytes)}).v0);
}

// sceUtilityMsgDialogAbort
inline s32 utility_msg_dialog_abort(Game &game) { return signed_of(call_address(game, stub::utility_msg_dialog_abort, {}).v0); }

// sceUtilityNetconfInitStart
inline s32 utility_netconf_init_start(Game &game, u32 parameters) { return signed_of(call_address(game, stub::utility_netconf_init_start, {parameters}).v0); }

// sceUtilitySavedataInitStart
inline s32 utility_savedata_init_start(Game &game, u32 parameters) { return signed_of(call_address(game, stub::utility_savedata_init_start, {parameters}).v0); }

// sceUtilityNetconfGetStatus
inline s32 utility_netconf_get_status(Game &game) { return signed_of(call_address(game, stub::utility_netconf_get_status, {}).v0); }

// sceUtilityMsgDialogShutdownStart
inline s32 utility_msg_dialog_shutdown_start(Game &game) { return signed_of(call_address(game, stub::utility_msg_dialog_shutdown_start, {}).v0); }

// sceUtilitySavedataGetStatus
inline s32 utility_savedata_get_status(Game &game) { return signed_of(call_address(game, stub::utility_savedata_get_status, {}).v0); }

// sceUtilityNetconfUpdate
inline s32 utility_netconf_update(Game &game, s32 speed) { return signed_of(call_address(game, stub::utility_netconf_update, {static_cast<u32>(speed)}).v0); }

// sceUtilityMsgDialogUpdate
inline s32 utility_msg_dialog_update(Game &game, s32 speed) {
    return signed_of(call_address(game, stub::utility_msg_dialog_update, {static_cast<u32>(speed)}).v0);
}

// sceUtilitySavedataShutdownStart
inline s32 utility_savedata_shutdown_start(Game &game) { return signed_of(call_address(game, stub::utility_savedata_shutdown_start, {}).v0); }

// sceUtilityMsgDialogGetStatus
inline s32 utility_msg_dialog_get_status(Game &game) { return signed_of(call_address(game, stub::utility_msg_dialog_get_status, {}).v0); }

// sceUtilityGetSystemParamInt
inline s32 utility_get_system_param_int(Game &game, u32 id, u32 value) {
    return signed_of(call_address(game, stub::utility_get_system_param_int, {id, value}).v0);
}

// sceUtilitySavedataUpdate
inline s32 utility_savedata_update(Game &game, s32 speed) { return signed_of(call_address(game, stub::utility_savedata_update, {static_cast<u32>(speed)}).v0); }

// sceUtilityUnloadModule
inline s32 utility_unload_module(Game &game, u32 module) { return signed_of(call_address(game, stub::utility_unload_module, {module}).v0); }

// sceUtilityNetconfShutdownStart
inline s32 utility_netconf_shutdown_start(Game &game) { return signed_of(call_address(game, stub::utility_netconf_shutdown_start, {}).v0); }

}  // namespace gt::platform
