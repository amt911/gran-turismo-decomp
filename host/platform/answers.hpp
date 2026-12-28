// The host's answers to the PSP's system functions. Generated from config/platform.tsv (tools/host_names.py).
// An address of the game is a u32; a negative s32 is an error of the PSP.
#pragma once

#include "gt/memory.hpp"

namespace gt::host {

using s64 = std::int64_t;
using u64 = std::uint64_t;

// The time of day, the time since the start, alarms.
u32 get_system_time_low();  // sceKernelGetSystemTimeLow
s32 set_alarm(u32 microseconds, u32 handler, u32 argument);  // sceKernelSetAlarm
s32 cancel_alarm(s32 alarm);  // sceKernelCancelAlarm
u64 get_system_time_wide();  // sceKernelGetSystemTimeWide
s32 libc_gettimeofday(u32 time, u32 zone);  // sceKernelLibcGettimeofday
u32 libc_clock();  // sceKernelLibcClock
s32 libc_time(u32 time);  // sceKernelLibcTime
u64 rtc_get_accumulative_time();  // sceRtcGetAccumulativeTime
s32 rtc_convert_utc_to_local_time(u32 utc, u32 local);  // sceRtcConvertUtcToLocalTime
s32 rtc_get_current_tick(u32 tick);  // sceRtcGetCurrentTick
s32 rtc_set_tick(u32 date, u32 tick);  // sceRtcSetTick
s32 rtc_get_current_clock_local_time(u32 date);  // sceRtcGetCurrentClockLocalTime

// Blocks of the console's memory, and the processor's cache.
u32 total_free_mem_size();  // sceKernelTotalFreeMemSize
s32 alloc_memory_block(u32 name, u32 type, u32 bytes, u32 options);  // SysMemUserForUser_FE707FDF
s32 free_memory_block(u32 block);  // SysMemUserForUser_50F61D8A
u32 max_free_mem_size();  // sceKernelMaxFreeMemSize
s32 get_memory_block_address(u32 block, u32 address);  // SysMemUserForUser_DB83A952
s32 alloc_partition_memory(s32 partition, u32 name, s32 type, u32 bytes, u32 address);  // sceKernelAllocPartitionMemory
u32 get_block_head_addr(s32 block);  // sceKernelGetBlockHeadAddr
s32 free_partition_memory(s32 block);  // sceKernelFreePartitionMemory
void dcache_writeback_all();  // sceKernelDcacheWritebackAll
void dcache_writeback_invalidate_all();  // sceKernelDcacheWritebackInvalidateAll
void dcache_invalidate_range(u32 address, u32 bytes);  // sceKernelDcacheInvalidateRange
void dcache_writeback_invalidate_range(u32 address, u32 bytes);  // sceKernelDcacheWritebackInvalidateRange
void dcache_writeback_range(u32 address, u32 bytes);  // sceKernelDcacheWritebackRange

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

// The program and its modules.
void exit_game();  // sceKernelExitGame
s32 register_exit_callback(s32 callback);  // sceKernelRegisterExitCallback
s32 unload_module(u32 module);  // sceKernelUnloadModule
s32 stop_module(u32 module, u32 argument_bytes, u32 argument, u32 result, u32 options);  // sceKernelStopModule
s32 get_module_id_by_address(u32 address);  // sceKernelGetModuleIdByAddress
s32 get_module_id();  // sceKernelGetModuleId
s32 start_module(u32 module, u32 argument_bytes, u32 argument, u32 result, u32 options);  // sceKernelStartModule
s32 get_module_id_list(u32 list, u32 bytes, u32 count);  // sceKernelGetModuleIdList
s32 query_module_info(u32 module, u32 info);  // sceKernelQueryModuleInfo
s32 load_module(u32 path, u32 flags, u32 options);  // sceKernelLoadModule
s32 stop_unload_self_module_with_status(u32 status, u32 argument_bytes, u32 argument, u32 result, u32 options);  // sceKernelStopUnloadSelfModuleWithStatus
s32 set_compiled_sdk_version(s32 version);  // sceKernelSetCompiledSdkVersion500_505
s32 set_compiler_version(s32 version);  // sceKernelSetCompilerVersion
s32 np_drm_set_licensee_key(u32 key);  // sceNpDrmSetLicenseeKey

// Buttons and stick.
s32 ctrl_set_sampling_mode(u32 mode);  // sceCtrlSetSamplingMode
s32 ctrl_set_sampling_cycle(u32 cycle);  // sceCtrlSetSamplingCycle

// The console's own dialogs: saved games, messages, network settings.
s32 utility_msg_dialog_init_start(u32 parameters);  // sceUtilityMsgDialogInitStart
s32 utility_get_system_param_string(u32 id, u32 text, s32 bytes);  // sceUtilityGetSystemParamString
s32 utility_msg_dialog_abort();  // sceUtilityMsgDialogAbort
s32 utility_netconf_init_start(u32 parameters);  // sceUtilityNetconfInitStart
s32 utility_savedata_init_start(u32 parameters);  // sceUtilitySavedataInitStart
s32 utility_netconf_get_status();  // sceUtilityNetconfGetStatus
s32 utility_msg_dialog_shutdown_start();  // sceUtilityMsgDialogShutdownStart
s32 utility_savedata_get_status();  // sceUtilitySavedataGetStatus
s32 utility_netconf_update(s32 speed);  // sceUtilityNetconfUpdate
s32 utility_msg_dialog_update(s32 speed);  // sceUtilityMsgDialogUpdate
s32 utility_savedata_shutdown_start();  // sceUtilitySavedataShutdownStart
s32 utility_msg_dialog_get_status();  // sceUtilityMsgDialogGetStatus
s32 utility_get_system_param_int(u32 id, u32 value);  // sceUtilityGetSystemParamInt
s32 utility_savedata_update(s32 speed);  // sceUtilitySavedataUpdate
s32 utility_unload_module(u32 module);  // sceUtilityUnloadModule
s32 utility_netconf_shutdown_start();  // sceUtilityNetconfShutdownStart

// The network: access points and games between consoles.
s32 net_init(u32 pool_bytes, u32 callout_priority, u32 callout_stack, u32 interrupt_priority, u32 interrupt_stack);  // sceNetInit
s32 wlan_get_ether_addr(u32 address);  // sceWlanGetEtherAddr
u32 wlan_get_switch_state();  // sceWlanGetSwitchState

// The console itself: power, USB, headphones, language of its menu.
u32 hprm_is_headphone_exist();  // sceHprmIsHeadphoneExist
s32 impose_set_language_mode(s32 language, s32 buttons);  // sceImposeSetLanguageMode
s32 power_register_callback(s32 slot, s32 callback);  // scePowerRegisterCallback
s32 power_unregister_callback(s32 slot);  // scePowerUnregisterCallback
s32 power_get_cpu_clock_frequency_int();  // scePowerGetCpuClockFrequencyInt
s32 power_tick(s32 type);  // sceKernelPowerTick

}  // namespace gt::host
