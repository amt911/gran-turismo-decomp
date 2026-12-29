// The program and its modules. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 exit_game = 0x08C7A8B8u;
inline constexpr u32 register_exit_callback = 0x08C7A8C0u;
inline constexpr u32 unload_module = 0x08C7A8C8u;
inline constexpr u32 stop_module = 0x08C7A8D0u;
inline constexpr u32 get_module_id_by_address = 0x08C7A8D8u;
inline constexpr u32 get_module_id = 0x08C7A8E0u;
inline constexpr u32 start_module = 0x08C7A8E8u;
inline constexpr u32 get_module_id_list = 0x08C7A8F0u;
inline constexpr u32 query_module_info = 0x08C7A8F8u;
inline constexpr u32 load_module = 0x08C7A900u;
inline constexpr u32 stop_unload_self_module_with_status = 0x08C7A908u;
inline constexpr u32 set_compiled_sdk_version = 0x08C7A940u;
inline constexpr u32 set_compiler_version = 0x08C7A958u;
inline constexpr u32 np_drm_edata_setup_key = 0x08C7AFE8u;
inline constexpr u32 np_drm_set_licensee_key = 0x08C7AFF0u;
inline constexpr u32 preacc_049d3ece = 0x08C7B200u;
inline constexpr u32 preacc_110e318b = 0x08C7B208u;
inline constexpr u32 preacc_2ec3f4d9 = 0x08C7B210u;
inline constexpr u32 preacc_7ada3927 = 0x08C7B218u;
inline constexpr u32 preacc_86debd66 = 0x08C7B220u;
inline constexpr u32 preacc_a0eaf444 = 0x08C7B228u;
inline constexpr u32 preacc_ad639111 = 0x08C7B230u;
inline constexpr u32 preacc_b03ff882 = 0x08C7B238u;
}  // namespace stub

// sceKernelExitGame
inline void exit_game(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::exit_game, &host::exit_game);
    call_address(game, stub::exit_game, {});
}

// sceKernelRegisterExitCallback
inline s32 register_exit_callback(Game &game, s32 callback) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::register_exit_callback, &host::register_exit_callback, callback);
    return signed_of(call_address(game, stub::register_exit_callback, {static_cast<u32>(callback)}).v0);
}

// sceKernelUnloadModule
inline s32 unload_module(Game &game, u32 module) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::unload_module, &host::unload_module, module);
    return signed_of(call_address(game, stub::unload_module, {module}).v0);
}

// sceKernelStopModule
inline s32 stop_module(Game &game, u32 module, u32 argument_bytes, u32 argument, u32 result, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::stop_module, &host::stop_module, module, argument_bytes, argument, result, options);
    return signed_of(call_address(game, stub::stop_module, {module, argument_bytes, argument, result, options}).v0);
}

// sceKernelGetModuleIdByAddress
inline s32 get_module_id_by_address(Game &game, u32 address) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_module_id_by_address, &host::get_module_id_by_address, address);
    return signed_of(call_address(game, stub::get_module_id_by_address, {address}).v0);
}

// sceKernelGetModuleId
inline s32 get_module_id(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_module_id, &host::get_module_id);
    return signed_of(call_address(game, stub::get_module_id, {}).v0);
}

// sceKernelStartModule
inline s32 start_module(Game &game, u32 module, u32 argument_bytes, u32 argument, u32 result, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::start_module, &host::start_module, module, argument_bytes, argument, result, options);
    return signed_of(call_address(game, stub::start_module, {module, argument_bytes, argument, result, options}).v0);
}

// sceKernelGetModuleIdList
inline s32 get_module_id_list(Game &game, u32 list, u32 bytes, u32 count) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::get_module_id_list, &host::get_module_id_list, list, bytes, count);
    return signed_of(call_address(game, stub::get_module_id_list, {list, bytes, count}).v0);
}

// sceKernelQueryModuleInfo
inline s32 query_module_info(Game &game, u32 module, u32 info) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::query_module_info, &host::query_module_info, module, info);
    return signed_of(call_address(game, stub::query_module_info, {module, info}).v0);
}

// sceKernelLoadModule
inline s32 load_module(Game &game, u32 path, u32 flags, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::load_module, &host::load_module, path, flags, options);
    return signed_of(call_address(game, stub::load_module, {path, flags, options}).v0);
}

// sceKernelStopUnloadSelfModuleWithStatus (the table of PPSSPP v1.19.3)
inline s32 stop_unload_self_module_with_status(Game &game, u32 status, u32 argument_bytes, u32 argument, u32 result, u32 options) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::stop_unload_self_module_with_status, &host::stop_unload_self_module_with_status,
        status, argument_bytes, argument, result, options);
    return signed_of(call_address(game, stub::stop_unload_self_module_with_status, {status, argument_bytes, argument, result, options}).v0);
}

// sceKernelSetCompiledSdkVersion500_505 (the table of PPSSPP v1.19.3)
inline s32 set_compiled_sdk_version(Game &game, s32 version) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::set_compiled_sdk_version, &host::set_compiled_sdk_version, version);
    return signed_of(call_address(game, stub::set_compiled_sdk_version, {static_cast<u32>(version)}).v0);
}

// sceKernelSetCompilerVersion
inline s32 set_compiler_version(Game &game, s32 version) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::set_compiler_version, &host::set_compiler_version, version);
    return signed_of(call_address(game, stub::set_compiler_version, {static_cast<u32>(version)}).v0);
}

// sceNpDrmEdataSetupKey
inline s32 np_drm_edata_setup_key(Game &game, u32 file) { return signed_of(call_address(game, stub::np_drm_edata_setup_key, {file}).v0); }

// sceNpDrmSetLicenseeKey
inline s32 np_drm_set_licensee_key(Game &game, u32 key) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::np_drm_set_licensee_key, &host::np_drm_set_licensee_key, key);
    return signed_of(call_address(game, stub::np_drm_set_licensee_key, {key}).v0);
}

// scesupPreAcc 049D3ECE: nobody published it
inline u32 preacc_049d3ece(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_049d3ece, arguments).v0; }

// scesupPreAcc 110E318B: nobody published it
inline u32 preacc_110e318b(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_110e318b, arguments).v0; }

// scesupPreAcc 2EC3F4D9: nobody published it
inline u32 preacc_2ec3f4d9(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_2ec3f4d9, arguments).v0; }

// scesupPreAcc 7ADA3927: nobody published it
inline u32 preacc_7ada3927(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_7ada3927, arguments).v0; }

// scesupPreAcc 86DEBD66: nobody published it
inline u32 preacc_86debd66(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_86debd66, arguments).v0; }

// scesupPreAcc A0EAF444: nobody published it
inline u32 preacc_a0eaf444(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_a0eaf444, arguments).v0; }

// scesupPreAcc AD639111: nobody published it
inline u32 preacc_ad639111(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_ad639111, arguments).v0; }

// scesupPreAcc B03FF882: nobody published it
inline u32 preacc_b03ff882(Game &game, std::initializer_list<u32> arguments) { return call_address(game, stub::preacc_b03ff882, arguments).v0; }

}  // namespace gt::platform
