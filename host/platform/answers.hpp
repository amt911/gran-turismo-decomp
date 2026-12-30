// The host's answers to the PSP's system functions. Generated from config/platform.tsv (tools/host_names.py).
// An address of the game is a u32; a negative s32 is an error of the PSP.
#pragma once

#include "gt/memory.hpp"

namespace gt::host {

using s64 = std::int64_t;
using u64 = std::uint64_t;

// Threads, what they wait for (semaphores, flags, mutexes) and interrupts.
s32 register_sub_intr_handler(u32 interrupt, u32 slot, u32 handler, u32 argument);  // sceKernelRegisterSubIntrHandler
s32 release_sub_intr_handler(u32 interrupt, u32 slot);  // sceKernelReleaseSubIntrHandler
s32 enable_sub_intr(u32 interrupt, u32 slot);  // sceKernelEnableSubIntr
s32 cpu_suspend_intr();  // sceKernelCpuSuspendIntr
s32 try_lock_lw_mutex(u32 mutex, s32 count);  // sceKernelTryLockLwMutex
s32 unlock_lw_mutex(u32 mutex, s32 count);  // sceKernelUnlockLwMutex
s32 lock_lw_mutex_cb(u32 mutex, s32 count, u32 timeout);  // sceKernelLockLwMutexCB
void cpu_resume_intr(u32 state);  // sceKernelCpuResumeIntr
s32 lock_lw_mutex(u32 mutex, s32 count, u32 timeout);  // sceKernelLockLwMutex
s32 create_fixed_pool(u32 name, s32 partition, u32 attributes, u32 block_bytes, u32 blocks, u32 options);  // sceKernelCreateFpl
s32 delay_thread(u32 microseconds);  // sceKernelDelayThread
s32 wakeup_thread(s32 thread);  // sceKernelWakeupThread
s32 create_semaphore(u32 name, u32 attributes, s32 count, s32 max_count, u32 options);  // sceKernelCreateSema
s32 set_event_flag(s32 flag, u32 bits);  // sceKernelSetEventFlag
s32 create_callback(u32 name, u32 function, u32 argument);  // sceKernelCreateCallback
s32 change_current_thread_attr(u32 clear, u32 set);  // sceKernelChangeCurrentThreadAttr
s32 delete_fixed_pool(s32 pool);  // sceKernelDeleteFpl
s32 delete_callback(s32 callback);  // sceKernelDeleteCallback
s32 delete_event_flag(s32 flag);  // sceKernelDeleteEventFlag
s32 start_thread(s32 thread, s32 argument_bytes, u32 argument);  // sceKernelStartThread
s32 wait_thread_end(s32 thread, u32 timeout);  // sceKernelWaitThreadEnd
s32 delete_semaphore(s32 semaphore);  // sceKernelDeleteSema
s32 get_thread_id();  // sceKernelGetThreadId
s32 check_callback();  // sceKernelCheckCallback
s32 terminate_delete_thread(s32 thread);  // sceKernelTerminateDeleteThread
s32 signal_semaphore(s32 semaphore, s32 count);  // sceKernelSignalSema
s32 wait_event_flag(s32 flag, u32 bits, u32 mode, u32 found, u32 timeout);  // sceKernelWaitEventFlag
s32 create_thread(u32 name, u32 entry, u32 priority, s32 stack_bytes, u32 attributes, u32 options);  // sceKernelCreateThread
s32 wait_semaphore(s32 semaphore, s32 count, u32 timeout);  // sceKernelWaitSema
s32 get_thread_stack_free_size(s32 thread);  // sceKernelGetThreadStackFreeSize
s32 create_event_flag(u32 name, u32 attributes, u32 bits, u32 options);  // sceKernelCreateEventFlag
s32 delete_lw_mutex(u32 mutex);  // sceKernelDeleteLwMutex
s32 try_allocate_from_fixed_pool(s32 pool, u32 block);  // sceKernelTryAllocateFpl
s32 change_thread_priority(s32 thread, s32 priority);  // sceKernelChangeThreadPriority
s32 resume_thread(s32 thread);  // sceKernelResumeThread
s32 exit_delete_thread(s32 status);  // sceKernelExitDeleteThread
s32 sleep_thread_cb();  // sceKernelSleepThreadCB
s32 refer_thread_status(u32 thread, u32 status);  // sceKernelReferThreadStatus
s32 get_thread_current_priority();  // sceKernelGetThreadCurrentPriority
s32 suspend_thread(s32 thread);  // sceKernelSuspendThread
s32 sleep_thread();  // sceKernelSleepThread
s32 delete_thread(s32 thread);  // sceKernelDeleteThread
s32 exit_thread(s32 status);  // sceKernelExitThread
s32 create_lw_mutex(u32 mutex, u32 name, u32 attributes, s32 count, u32 options);  // sceKernelCreateLwMutex
s32 delete_mutex(s32 mutex);  // sceKernelDeleteMutex
s32 unlock_mutex(s32 mutex, s32 count);  // sceKernelUnlockMutex
s32 lock_mutex(s32 mutex, s32 count, u32 timeout);  // sceKernelLockMutex
s32 create_mutex(u32 name, u32 attributes, s32 count, u32 options);  // sceKernelCreateMutex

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

// Sound: output, the mixer of voices (SAS), ATRAC3 and MP3.
s32 atrac_set_data(s32 atrac, u32 buffer, u32 bytes);  // sceAtracSetData
s32 atrac_reinit(s32 atrac3, s32 atrac3plus);  // sceAtracReinit
s32 atrac_get_next_sample(s32 atrac, u32 samples);  // sceAtracGetNextSample
s32 atrac_get_stream_data_info(s32 atrac, u32 write_position, u32 writable_bytes, u32 read_offset);  // sceAtracGetStreamDataInfo
s32 atrac_release_atrac_id(s32 atrac);  // sceAtracReleaseAtracID
s32 atrac_decode_data(s32 atrac, u32 out, u32 samples, u32 end, u32 remaining_frames);  // sceAtracDecodeData
s32 atrac_get_atrac_id(u32 codec);  // sceAtracGetAtracID
s32 atrac_set_data_and_get_id(u32 buffer, u32 bytes);  // sceAtracSetDataAndGetID
s32 atrac_add_stream_data(s32 atrac, u32 bytes);  // sceAtracAddStreamData
s32 atrac_set_loop_num(s32 atrac, s32 loops);  // sceAtracSetLoopNum
s32 atrac_get_remain_frame(s32 atrac, u32 remaining_frames);  // sceAtracGetRemainFrame
s32 atrac_get_sound_sample(s32 atrac, u32 end_sample, u32 loop_start, u32 loop_end);  // sceAtracGetSoundSample
s32 atrac_get_max_sample(s32 atrac, u32 samples);  // sceAtracGetMaxSample
s32 atrac_is_second_buffer_needed(s32 atrac);  // sceAtracIsSecondBufferNeeded
s32 audio_output2_reserve(s32 samples);  // sceAudioOutput2Reserve
s32 audio_output2_output_blocking(u32 volume, u32 buffer);  // sceAudioOutput2OutputBlocking
s32 audio_output2_release();  // sceAudioOutput2Release
s32 audio_output_blocking(s32 channel, u32 volume, u32 buffer);  // sceAudioOutputBlocking
s32 audio_output_panned_blocking(s32 channel, u32 left, u32 right, u32 buffer);  // sceAudioOutputPannedBlocking
s32 audio_ch_reserve(s32 channel, s32 samples, s32 format);  // sceAudioChReserve
s32 audio_ch_release(s32 channel);  // sceAudioChRelease
s32 audio_change_channel_config(s32 channel, s32 format);  // sceAudioChangeChannelConfig
s32 audio_get_channel_rest_length(s32 channel);  // sceAudioGetChannelRestLength
s32 audio_change_channel_volume(s32 channel, u32 left, u32 right);  // sceAudioChangeChannelVolume
s32 audio_set_channel_data_len(s32 channel, s32 samples);  // sceAudioSetChannelDataLen
s32 audio_output_panned(s32 channel, u32 left, u32 right, u32 buffer);  // sceAudioOutputPanned
s32 mp3_init_resource();  // sceMp3InitResource
s32 sas_set_adsr(u32 core, s32 voice, s32 flags, s32 attack, s32 decay, s32 sustain, s32 release);  // __sceSasSetADSR
s32 sas_rev_param(u32 core, s32 delay, s32 feedback);  // __sceSasRevParam
u32 sas_get_pause_flag(u32 core);  // __sceSasGetPauseFlag
s32 sas_rev_type(u32 core, s32 type);  // __sceSasRevType
s32 sas_init(u32 core, u32 grain, u32 max_voices, u32 output_mode, u32 sample_rate);  // __sceSasInit
s32 sas_set_volume(u32 core, s32 voice, s32 left, s32 right, s32 effect_left, s32 effect_right);  // __sceSasSetVolume
s32 sas_core_with_mix(u32 core, u32 in_out, s32 left, s32 right);  // __sceSasCoreWithMix
s32 sas_set_sl(u32 core, s32 voice, s32 level);  // __sceSasSetSL
u32 sas_get_end_flag(u32 core);  // __sceSasGetEndFlag
s32 sas_get_envelope_height(u32 core, s32 voice);  // __sceSasGetEnvelopeHeight
s32 sas_set_key_on(u32 core, s32 voice);  // __sceSasSetKeyOn
s32 sas_set_pause(u32 core, u32 voices, s32 pause);  // __sceSasSetPause
s32 sas_set_voice(u32 core, s32 voice, u32 data, s32 bytes, s32 loop);  // __sceSasSetVoice
s32 sas_set_adsr_mode(u32 core, s32 voice, s32 flags, s32 attack, s32 decay, s32 sustain, s32 release);  // __sceSasSetADSRmode
s32 sas_set_key_off(u32 core, s32 voice);  // __sceSasSetKeyOff
s32 sas_core(u32 core, u32 out);  // __sceSasCore
s32 sas_set_pitch(u32 core, s32 voice, s32 pitch);  // __sceSasSetPitch
s32 sas_set_noise(u32 core, s32 voice, s32 frequency);  // __sceSasSetNoise
s32 sas_set_simple_adsr(u32 core, s32 voice, u32 first, u32 second);  // __sceSasSetSimpleADSR
s32 sas_rev_evol(u32 core, u32 left, u32 right);  // __sceSasRevEVOL
s32 sas_get_outputmode(u32 core);  // __sceSasGetOutputmode
s32 sas_rev_von(u32 core, s32 dry, s32 wet);  // __sceSasRevVON

// Films: PSMF files and the MPEG decoder.
s32 mpeg_avc_decode(u32 mpeg, u32 unit, u32 frame_width, u32 buffer, u32 init);  // sceMpegAvcDecode
s32 mpeg_ringbuffer_destruct(u32 ring);  // sceMpegRingbufferDestruct
s32 mpeg_init_au(u32 mpeg, u32 buffer, u32 unit);  // sceMpegInitAu
s32 mpeg_query_stream_offset(u32 mpeg, u32 header, u32 offset);  // sceMpegQueryStreamOffset
s32 mpeg_ringbuffer_construct(u32 ring, u32 packets, u32 data, u32 bytes, u32 callback, u32 callback_argument);  // sceMpegRingbufferConstruct
s32 mpeg_register_stream(u32 mpeg, u32 stream, u32 number);  // sceMpegRegistStream
s32 mpeg_avc_decode_flush(u32 mpeg);  // sceMpegAvcDecodeFlush
s32 mpeg_unregister_stream(u32 mpeg, s32 stream);  // sceMpegUnRegistStream
s32 mpeg_delete(u32 mpeg);  // sceMpegDelete
s32 mpeg_query_stream_size(u32 header, u32 bytes);  // sceMpegQueryStreamSize
s32 mpeg_init();  // sceMpegInit
s32 mpeg_atrac_decode(u32 mpeg, u32 unit, u32 buffer, s32 init);  // sceMpegAtracDecode
s32 mpeg_finish();  // sceMpegFinish
s32 mpeg_get_pcm_au(u32 mpeg, s32 stream, u32 unit, u32 attributes);  // sceMpegGetPcmAu
s32 mpeg_avc_decode_mode(u32 mpeg, u32 mode);  // sceMpegAvcDecodeMode
s32 mpeg_malloc_avc_es_buf(u32 mpeg);  // sceMpegMallocAvcEsBuf
s32 mpeg_ringbuffer_put(u32 ring, u32 packets, u32 available);  // sceMpegRingbufferPut
s32 mpeg_ringbuffer_available_size(u32 ring);  // sceMpegRingbufferAvailableSize
s32 mpeg_query_pcm_es_size(u32 mpeg, u32 elementary_bytes, u32 output_bytes);  // sceMpegQueryPcmEsSize
s32 mpeg_query_mem_size(s32 mode);  // sceMpegQueryMemSize
s32 mpeg_free_avc_es_buf(u32 mpeg, s32 buffer);  // sceMpegFreeAvcEsBuf
u32 mpeg_ringbuffer_query_mem_size(s32 packets);  // sceMpegRingbufferQueryMemSize
s32 mpeg_create(u32 mpeg, u32 data, u32 bytes, u32 ring, u32 frame_width, u32 mode, u32 ddr_top);  // sceMpegCreate
s32 mpeg_get_atrac_au(u32 mpeg, u32 stream, u32 unit, u32 attributes);  // sceMpegGetAtracAu
s32 mpeg_query_atrac_es_size(u32 mpeg, u32 elementary_bytes, u32 output_bytes);  // sceMpegQueryAtracEsSize
s32 mpeg_get_avc_au(u32 mpeg, u32 stream, u32 unit, u32 attributes);  // sceMpegGetAvcAu
s32 psmf_get_video_info(u32 psmf, u32 info);  // scePsmfGetVideoInfo
s32 psmf_verify_psmf(u32 header);  // scePsmfVerifyPsmf
s32 psmf_specify_stream(u32 psmf, s32 stream);  // scePsmfSpecifyStream
s32 psmf_query_stream_offset(u32 header, u32 offset);  // scePsmfQueryStreamOffset
s32 psmf_get_number_of_specific_streams(u32 psmf, s32 type);  // scePsmfGetNumberOfSpecificStreams
s32 psmf_get_presentation_start_time(u32 psmf, u32 time);  // scePsmfGetPresentationStartTime
s32 psmf_get_ep_with_timestamp(u32 psmf, u32 time, u32 entry);  // scePsmfGetEPWithTimestamp
s32 psmf_query_stream_size(u32 header, u32 bytes);  // scePsmfQueryStreamSize
s32 psmf_check_ep_map(u32 psmf);  // scePsmfCheckEPmap
s32 psmf_get_presentation_end_time(u32 psmf, u32 time);  // scePsmfGetPresentationEndTime
s32 psmf_set_psmf(u32 psmf, u32 header);  // scePsmfSetPsmf
s32 psmf_get_current_stream_type(u32 psmf, u32 type, u32 channel);  // scePsmfGetCurrentStreamType
s32 psmf_get_psmf_version(u32 psmf);  // scePsmfGetPsmfVersion

// The console's fonts.
s32 font_flush(u32 font);  // sceFontFlush
s32 font_find_optimum_font(u32 library, u32 style, u32 error);  // sceFontFindOptimumFont
s32 font_get_font_info(u32 font, u32 info);  // sceFontGetFontInfo
s32 font_close(u32 font);  // sceFontClose
s32 font_done_lib(u32 library);  // sceFontDoneLib
u32 font_open_user_file(u32 library, u32 path, u32 mode, u32 error);  // sceFontOpenUserFile
u32 font_new_lib(u32 parameters, u32 error);  // sceFontNewLib
u32 font_open(u32 library, u32 index, u32 mode, u32 error);  // sceFontOpen
s32 font_get_char_glyph_image_clip(u32 font, u32 code, u32 image, s32 clip_x, s32 clip_y, s32 clip_width, s32 clip_height);  // sceFontGetCharGlyphImage_Clip
s32 font_get_char_info(u32 font, u32 code, u32 info);  // sceFontGetCharInfo
s32 font_set_alt_character_code(u32 library, u32 code);  // sceFontSetAltCharacterCode

// The screen and the graphics chip's lists.
s32 display_set_mode(s32 mode, s32 width, s32 height);  // sceDisplaySetMode
s32 display_set_frame_buf(u32 buffer, s32 buffer_width, s32 format, s32 sync);  // sceDisplaySetFrameBuf
s32 display_wait_vblank();  // sceDisplayWaitVblank
s32 display_wait_vblank_start_cb();  // sceDisplayWaitVblankStartCB
s32 ge_list_sync(u32 list, u32 mode);  // sceGeListSync
s32 ge_unset_callback(u32 callback);  // sceGeUnsetCallback
u32 ge_edram_get_size();  // sceGeEdramGetSize
s32 ge_set_callback(u32 callbacks);  // sceGeSetCallback
s32 ge_list_enqueue(u32 list, u32 stall, s32 callback, u32 options);  // sceGeListEnQueue
s32 ge_draw_sync(u32 mode);  // sceGeDrawSync
u32 ge_edram_get_addr();  // sceGeEdramGetAddr

// Buttons and stick.
s32 ctrl_set_sampling_mode(u32 mode);  // sceCtrlSetSamplingMode
s32 ctrl_read_buffer_positive(u32 data, u32 count);  // sceCtrlReadBufferPositive
s32 ctrl_set_sampling_cycle(u32 cycle);  // sceCtrlSetSamplingCycle

// The console's own dialogs: saved games, messages, network settings.
s32 utility_load_module(u32 module);  // sceUtilityLoadModule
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
s32 power_set_clock_frequency(u32 pll, u32 cpu, u32 bus);  // scePowerSetClockFrequency350
s32 power_get_cpu_clock_frequency_int();  // scePowerGetCpuClockFrequencyInt
s32 power_tick(s32 type);  // sceKernelPowerTick

}  // namespace gt::host
