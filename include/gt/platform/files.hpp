// Files, directories and the disc. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 mkdir = 0x08C7A810u;
inline constexpr u32 write = 0x08C7A818u;
inline constexpr u32 devctl = 0x08C7A820u;
inline constexpr u32 ioctl = 0x08C7A828u;
inline constexpr u32 read = 0x08C7A830u;
inline constexpr u32 rename = 0x08C7A838u;
inline constexpr u32 close = 0x08C7A840u;
inline constexpr u32 getstat = 0x08C7A848u;
inline constexpr u32 dopen = 0x08C7A850u;
inline constexpr u32 dread = 0x08C7A858u;
inline constexpr u32 dclose = 0x08C7A860u;
inline constexpr u32 remove = 0x08C7A868u;
inline constexpr u32 open = 0x08C7A870u;
inline constexpr u32 rmdir = 0x08C7A878u;
inline constexpr u32 lseek = 0x08C7A880u;
inline constexpr u32 standard_input = 0x08C7A910u;
inline constexpr u32 standard_output = 0x08C7A918u;
inline constexpr u32 standard_error = 0x08C7A920u;
inline constexpr u32 print = 0x08C7A960u;
inline constexpr u32 umd_get_disc_info = 0x08C7B100u;
inline constexpr u32 umd_check_medium = 0x08C7B108u;
inline constexpr u32 umd_cancel_wait_drive_stat = 0x08C7B110u;
inline constexpr u32 umd_get_drive_stat = 0x08C7B118u;
inline constexpr u32 umd_replace_prohibit = 0x08C7B120u;
inline constexpr u32 umd_wait_drive_stat = 0x08C7B128u;
inline constexpr u32 umd_register_callback = 0x08C7B130u;
inline constexpr u32 umd_unregister_callback = 0x08C7B138u;
inline constexpr u32 umd_activate = 0x08C7B140u;
}  // namespace stub

// sceIoMkdir
inline s32 mkdir(Game &game, u32 path, s32 mode) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mkdir, &host::mkdir, path, mode);
    return signed_of(call_address(game, stub::mkdir, {path, static_cast<u32>(mode)}).v0);
}

// sceIoWrite
inline s32 write(Game &game, s32 file, u32 data, s32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::write, &host::write, file, data, bytes);
    return signed_of(call_address(game, stub::write, {static_cast<u32>(file), data, static_cast<u32>(bytes)}).v0);
}

// sceIoDevctl
inline s32 devctl(Game &game, u32 device, u32 command, u32 in, s32 in_bytes, u32 out, s32 out_bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::devctl, &host::devctl, device, command, in, in_bytes, out, out_bytes);
    return signed_of(call_address(game, stub::devctl, {device, command, in, static_cast<u32>(in_bytes), out, static_cast<u32>(out_bytes)}).v0);
}

// sceIoIoctl
inline s32 ioctl(Game &game, s32 file, u32 command, u32 in, s32 in_bytes, u32 out, s32 out_bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::ioctl, &host::ioctl, file, command, in, in_bytes, out, out_bytes);
    return signed_of(call_address(game, stub::ioctl, {static_cast<u32>(file), command, in, static_cast<u32>(in_bytes), out, static_cast<u32>(out_bytes)}).v0);
}

// sceIoRead
inline s32 read(Game &game, s32 file, u32 data, s32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::read, &host::read, file, data, bytes);
    return signed_of(call_address(game, stub::read, {static_cast<u32>(file), data, static_cast<u32>(bytes)}).v0);
}

// sceIoRename
inline s32 rename(Game &game, u32 old_path, u32 new_path) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::rename, &host::rename, old_path, new_path);
    return signed_of(call_address(game, stub::rename, {old_path, new_path}).v0);
}

// sceIoClose
inline s32 close(Game &game, s32 file) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::close, &host::close, file);
    return signed_of(call_address(game, stub::close, {static_cast<u32>(file)}).v0);
}

// sceIoGetstat
inline s32 getstat(Game &game, u32 path, u32 status) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::getstat, &host::getstat, path, status);
    return signed_of(call_address(game, stub::getstat, {path, status}).v0);
}

// sceIoDopen
inline s32 dopen(Game &game, u32 path) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::dopen, &host::dopen, path);
    return signed_of(call_address(game, stub::dopen, {path}).v0);
}

// sceIoDread
inline s32 dread(Game &game, s32 directory, u32 entry) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::dread, &host::dread, directory, entry);
    return signed_of(call_address(game, stub::dread, {static_cast<u32>(directory), entry}).v0);
}

// sceIoDclose
inline s32 dclose(Game &game, s32 directory) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::dclose, &host::dclose, directory);
    return signed_of(call_address(game, stub::dclose, {static_cast<u32>(directory)}).v0);
}

// sceIoRemove
inline s32 remove(Game &game, u32 path) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::remove, &host::remove, path);
    return signed_of(call_address(game, stub::remove, {path}).v0);
}

// sceIoOpen
inline s32 open(Game &game, u32 path, s32 flags, s32 mode) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::open, &host::open, path, flags, mode);
    return signed_of(call_address(game, stub::open, {path, static_cast<u32>(flags), static_cast<u32>(mode)}).v0);
}

// sceIoRmdir
inline s32 rmdir(Game &game, u32 path) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::rmdir, &host::rmdir, path);
    return signed_of(call_address(game, stub::rmdir, {path}).v0);
}

// sceIoLseek
inline s64 lseek(Game &game, s32 file, s64 offset, s32 whence) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::lseek, &host::lseek, file, offset, whence);
    const GuestResult result = call_address(game, stub::lseek, {static_cast<u32>(file), 0u, static_cast<u32>(offset), static_cast<u32>(offset >> 32),
        static_cast<u32>(whence)});
    return static_cast<s64>(pair(result.v0, result.v1));
}

// sceKernelStdin
inline s32 standard_input(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::standard_input, &host::standard_input);
    return signed_of(call_address(game, stub::standard_input, {}).v0);
}

// sceKernelStdout
inline s32 standard_output(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::standard_output, &host::standard_output);
    return signed_of(call_address(game, stub::standard_output, {}).v0);
}

// sceKernelStderr
inline s32 standard_error(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::standard_error, &host::standard_error);
    return signed_of(call_address(game, stub::standard_error, {}).v0);
}

// sceKernelPrintf
inline s32 print(Game &game, u32 text) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::print, &host::print, text);
    return signed_of(call_address(game, stub::print, {text}).v0);
}

// sceUmdGetDiscInfo
inline s32 umd_get_disc_info(Game &game, u32 info) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_get_disc_info, &host::umd_get_disc_info, info);
    return signed_of(call_address(game, stub::umd_get_disc_info, {info}).v0);
}

// sceUmdCheckMedium
inline s32 umd_check_medium(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_check_medium, &host::umd_check_medium);
    return signed_of(call_address(game, stub::umd_check_medium, {}).v0);
}

// sceUmdCancelWaitDriveStat
inline s32 umd_cancel_wait_drive_stat(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_cancel_wait_drive_stat, &host::umd_cancel_wait_drive_stat);
    return signed_of(call_address(game, stub::umd_cancel_wait_drive_stat, {}).v0);
}

// sceUmdGetDriveStat
inline u32 umd_get_drive_stat(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_get_drive_stat, &host::umd_get_drive_stat);
    return call_address(game, stub::umd_get_drive_stat, {}).v0;
}

// sceUmdReplaceProhibit
inline s32 umd_replace_prohibit(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_replace_prohibit, &host::umd_replace_prohibit);
    return signed_of(call_address(game, stub::umd_replace_prohibit, {}).v0);
}

// sceUmdWaitDriveStat
inline s32 umd_wait_drive_stat(Game &game, u32 state) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_wait_drive_stat, &host::umd_wait_drive_stat, state);
    return signed_of(call_address(game, stub::umd_wait_drive_stat, {state}).v0);
}

// sceUmdRegisterUMDCallBack
inline s32 umd_register_callback(Game &game, u32 callback) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_register_callback, &host::umd_register_callback, callback);
    return signed_of(call_address(game, stub::umd_register_callback, {callback}).v0);
}

// sceUmdUnRegisterUMDCallBack
inline s32 umd_unregister_callback(Game &game, s32 callback) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_unregister_callback, &host::umd_unregister_callback, callback);
    return signed_of(call_address(game, stub::umd_unregister_callback, {static_cast<u32>(callback)}).v0);
}

// sceUmdActivate
inline s32 umd_activate(Game &game, s32 mode, u32 drive) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::umd_activate, &host::umd_activate, mode, drive);
    return signed_of(call_address(game, stub::umd_activate, {static_cast<u32>(mode), drive}).v0);
}

}  // namespace gt::platform
