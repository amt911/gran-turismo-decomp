// The host's answers to the PSP's system functions. Generated from config/platform.tsv (tools/host_names.py).
// An address of the game is a u32; a negative s32 is an error of the PSP.
#pragma once

#include "gt/memory.hpp"

namespace gt::host {

using s64 = std::int64_t;
using u64 = std::uint64_t;

// Files, directories and the disc.
s32 mkdir(u32 path, s32 mode);  // sceIoMkdir
s32 write(s32 file, u32 data, s32 bytes);  // sceIoWrite
s32 devctl(u32 device, u32 command, u32 in, s32 in_bytes, u32 out, s32 out_bytes);  // sceIoDevctl
s32 ioctl(s32 file, u32 command, u32 in, s32 in_bytes, u32 out, s32 out_bytes);  // sceIoIoctl
s32 read(s32 file, u32 data, s32 bytes);  // sceIoRead
s32 rename(u32 old_path, u32 new_path);  // sceIoRename
s32 close(s32 file);  // sceIoClose
s32 getstat(u32 path, u32 status);  // sceIoGetstat
s32 dopen(u32 path);  // sceIoDopen
s32 dread(s32 directory, u32 entry);  // sceIoDread
s32 dclose(s32 directory);  // sceIoDclose
s32 remove(u32 path);  // sceIoRemove
s32 open(u32 path, s32 flags, s32 mode);  // sceIoOpen
s32 rmdir(u32 path);  // sceIoRmdir
s64 lseek(s32 file, s64 offset, s32 whence);  // sceIoLseek
s32 standard_input();  // sceKernelStdin
s32 standard_output();  // sceKernelStdout
s32 standard_error();  // sceKernelStderr
s32 print(u32 text);  // sceKernelPrintf
s32 umd_get_disc_info(u32 info);  // sceUmdGetDiscInfo
s32 umd_check_medium();  // sceUmdCheckMedium
s32 umd_cancel_wait_drive_stat();  // sceUmdCancelWaitDriveStat
u32 umd_get_drive_stat();  // sceUmdGetDriveStat
s32 umd_replace_prohibit();  // sceUmdReplaceProhibit
s32 umd_wait_drive_stat(u32 state);  // sceUmdWaitDriveStat
s32 umd_register_callback(u32 callback);  // sceUmdRegisterUMDCallBack
s32 umd_unregister_callback(s32 callback);  // sceUmdUnRegisterUMDCallBack
s32 umd_activate(s32 mode, u32 drive);  // sceUmdActivate

}  // namespace gt::host
