// Sound: output, the mixer of voices (SAS), ATRAC3 and MP3. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 atrac_set_data = 0x08C7AB18u;
inline constexpr u32 atrac_reinit = 0x08C7AB20u;
inline constexpr u32 atrac_get_next_sample = 0x08C7AB28u;
inline constexpr u32 atrac_get_stream_data_info = 0x08C7AB30u;
inline constexpr u32 atrac_release_atrac_id = 0x08C7AB38u;
inline constexpr u32 atrac_decode_data = 0x08C7AB40u;
inline constexpr u32 atrac_get_atrac_id = 0x08C7AB48u;
inline constexpr u32 atrac_set_data_and_get_id = 0x08C7AB50u;
inline constexpr u32 atrac_add_stream_data = 0x08C7AB58u;
inline constexpr u32 atrac_set_loop_num = 0x08C7AB60u;
inline constexpr u32 atrac_get_remain_frame = 0x08C7AB68u;
inline constexpr u32 atrac_get_sound_sample = 0x08C7AB70u;
inline constexpr u32 atrac_get_max_sample = 0x08C7AB78u;
inline constexpr u32 atrac_is_second_buffer_needed = 0x08C7AB80u;
inline constexpr u32 audio_output2_reserve = 0x08C7AB88u;
inline constexpr u32 audio_output2_output_blocking = 0x08C7AB90u;
inline constexpr u32 audio_output2_release = 0x08C7AB98u;
inline constexpr u32 audio_output_blocking = 0x08C7ABA0u;
inline constexpr u32 audio_output_panned_blocking = 0x08C7ABA8u;
inline constexpr u32 audio_ch_reserve = 0x08C7ABB0u;
inline constexpr u32 audio_ch_release = 0x08C7ABB8u;
inline constexpr u32 audio_change_channel_config = 0x08C7ABC0u;
inline constexpr u32 audio_get_channel_rest_length = 0x08C7ABC8u;
inline constexpr u32 audio_change_channel_volume = 0x08C7ABD0u;
inline constexpr u32 audio_set_channel_data_len = 0x08C7ABD8u;
inline constexpr u32 audio_output_panned = 0x08C7ABE0u;
inline constexpr u32 mp3_reserve_handle = 0x08C7ACC0u;
inline constexpr u32 mp3_notify_add_stream_data = 0x08C7ACC8u;
inline constexpr u32 mp3_init_resource = 0x08C7ACD0u;
inline constexpr u32 mp3_term_resource = 0x08C7ACD8u;
inline constexpr u32 mp3_set_loop_num = 0x08C7ACE0u;
inline constexpr u32 mp3_init = 0x08C7ACE8u;
inline constexpr u32 mp3_get_max_output_sample = 0x08C7ACF0u;
inline constexpr u32 mp3_get_sampling_rate = 0x08C7ACF8u;
inline constexpr u32 mp3_get_info_to_add_stream_data = 0x08C7AD00u;
inline constexpr u32 mp3_decode = 0x08C7AD08u;
inline constexpr u32 mp3_check_stream_data_needed = 0x08C7AD10u;
inline constexpr u32 mp3_release_handle = 0x08C7AD18u;
inline constexpr u32 sas_set_adsr = 0x08C7B020u;
inline constexpr u32 sas_get_all_envelope_heights = 0x08C7B028u;
inline constexpr u32 sas_rev_param = 0x08C7B030u;
inline constexpr u32 sas_get_pause_flag = 0x08C7B038u;
inline constexpr u32 sas_rev_type = 0x08C7B040u;
inline constexpr u32 sas_init = 0x08C7B048u;
inline constexpr u32 sas_set_volume = 0x08C7B050u;
inline constexpr u32 sas_core_with_mix = 0x08C7B058u;
inline constexpr u32 sas_set_sl = 0x08C7B060u;
inline constexpr u32 sas_get_end_flag = 0x08C7B068u;
inline constexpr u32 sas_get_envelope_height = 0x08C7B070u;
inline constexpr u32 sas_set_key_on = 0x08C7B078u;
inline constexpr u32 sas_set_pause = 0x08C7B080u;
inline constexpr u32 sas_set_voice = 0x08C7B088u;
inline constexpr u32 sas_set_adsr_mode = 0x08C7B090u;
inline constexpr u32 sas_set_key_off = 0x08C7B098u;
inline constexpr u32 sas_core = 0x08C7B0A0u;
inline constexpr u32 sas_set_pitch = 0x08C7B0A8u;
inline constexpr u32 sas_set_noise = 0x08C7B0B0u;
inline constexpr u32 sas_get_grain = 0x08C7B0B8u;
inline constexpr u32 sas_set_simple_adsr = 0x08C7B0C0u;
inline constexpr u32 sas_set_grain = 0x08C7B0C8u;
inline constexpr u32 sas_rev_evol = 0x08C7B0D0u;
inline constexpr u32 sas_get_outputmode = 0x08C7B0D8u;
inline constexpr u32 sas_set_voice_pcm = 0x08C7B0E0u;
inline constexpr u32 sas_set_outputmode = 0x08C7B0E8u;
inline constexpr u32 sas_rev_von = 0x08C7B0F0u;
}  // namespace stub

// sceAtracSetData
inline s32 atrac_set_data(Game &game, s32 atrac, u32 buffer, u32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_set_data, &host::atrac_set_data, atrac, buffer, bytes);
    return signed_of(call_address(game, stub::atrac_set_data, {static_cast<u32>(atrac), buffer, bytes}).v0);
}

// sceAtracReinit
inline s32 atrac_reinit(Game &game, s32 atrac3, s32 atrac3plus) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_reinit, &host::atrac_reinit, atrac3, atrac3plus);
    return signed_of(call_address(game, stub::atrac_reinit, {static_cast<u32>(atrac3), static_cast<u32>(atrac3plus)}).v0);
}

// sceAtracGetNextSample
inline s32 atrac_get_next_sample(Game &game, s32 atrac, u32 samples) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_get_next_sample, &host::atrac_get_next_sample, atrac, samples);
    return signed_of(call_address(game, stub::atrac_get_next_sample, {static_cast<u32>(atrac), samples}).v0);
}

// sceAtracGetStreamDataInfo
inline s32 atrac_get_stream_data_info(Game &game, s32 atrac, u32 write_position, u32 writable_bytes, u32 read_offset) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_get_stream_data_info, &host::atrac_get_stream_data_info, atrac, write_position,
        writable_bytes, read_offset);
    return signed_of(call_address(game, stub::atrac_get_stream_data_info, {static_cast<u32>(atrac), write_position, writable_bytes, read_offset}).v0);
}

// sceAtracReleaseAtracID
inline s32 atrac_release_atrac_id(Game &game, s32 atrac) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_release_atrac_id, &host::atrac_release_atrac_id, atrac);
    return signed_of(call_address(game, stub::atrac_release_atrac_id, {static_cast<u32>(atrac)}).v0);
}

// sceAtracDecodeData
inline s32 atrac_decode_data(Game &game, s32 atrac, u32 out, u32 samples, u32 end, u32 remaining_frames) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_decode_data, &host::atrac_decode_data, atrac, out, samples, end, remaining_frames);
    return signed_of(call_address(game, stub::atrac_decode_data, {static_cast<u32>(atrac), out, samples, end, remaining_frames}).v0);
}

// sceAtracGetAtracID
inline s32 atrac_get_atrac_id(Game &game, u32 codec) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_get_atrac_id, &host::atrac_get_atrac_id, codec);
    return signed_of(call_address(game, stub::atrac_get_atrac_id, {codec}).v0);
}

// sceAtracSetDataAndGetID
inline s32 atrac_set_data_and_get_id(Game &game, u32 buffer, u32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_set_data_and_get_id, &host::atrac_set_data_and_get_id, buffer, bytes);
    return signed_of(call_address(game, stub::atrac_set_data_and_get_id, {buffer, bytes}).v0);
}

// sceAtracAddStreamData
inline s32 atrac_add_stream_data(Game &game, s32 atrac, u32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_add_stream_data, &host::atrac_add_stream_data, atrac, bytes);
    return signed_of(call_address(game, stub::atrac_add_stream_data, {static_cast<u32>(atrac), bytes}).v0);
}

// sceAtracSetLoopNum
inline s32 atrac_set_loop_num(Game &game, s32 atrac, s32 loops) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_set_loop_num, &host::atrac_set_loop_num, atrac, loops);
    return signed_of(call_address(game, stub::atrac_set_loop_num, {static_cast<u32>(atrac), static_cast<u32>(loops)}).v0);
}

// sceAtracGetRemainFrame
inline s32 atrac_get_remain_frame(Game &game, s32 atrac, u32 remaining_frames) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_get_remain_frame, &host::atrac_get_remain_frame, atrac, remaining_frames);
    return signed_of(call_address(game, stub::atrac_get_remain_frame, {static_cast<u32>(atrac), remaining_frames}).v0);
}

// sceAtracGetSoundSample
inline s32 atrac_get_sound_sample(Game &game, s32 atrac, u32 end_sample, u32 loop_start, u32 loop_end) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_get_sound_sample, &host::atrac_get_sound_sample, atrac, end_sample, loop_start,
        loop_end);
    return signed_of(call_address(game, stub::atrac_get_sound_sample, {static_cast<u32>(atrac), end_sample, loop_start, loop_end}).v0);
}

// sceAtracGetMaxSample
inline s32 atrac_get_max_sample(Game &game, s32 atrac, u32 samples) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_get_max_sample, &host::atrac_get_max_sample, atrac, samples);
    return signed_of(call_address(game, stub::atrac_get_max_sample, {static_cast<u32>(atrac), samples}).v0);
}

// sceAtracIsSecondBufferNeeded
inline s32 atrac_is_second_buffer_needed(Game &game, s32 atrac) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::atrac_is_second_buffer_needed, &host::atrac_is_second_buffer_needed, atrac);
    return signed_of(call_address(game, stub::atrac_is_second_buffer_needed, {static_cast<u32>(atrac)}).v0);
}

// sceAudioOutput2Reserve
inline s32 audio_output2_reserve(Game &game, s32 samples) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_output2_reserve, &host::audio_output2_reserve, samples);
    return signed_of(call_address(game, stub::audio_output2_reserve, {static_cast<u32>(samples)}).v0);
}

// sceAudioOutput2OutputBlocking
inline s32 audio_output2_output_blocking(Game &game, u32 volume, u32 buffer) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_output2_output_blocking, &host::audio_output2_output_blocking, volume, buffer);
    return signed_of(call_address(game, stub::audio_output2_output_blocking, {volume, buffer}).v0);
}

// sceAudioOutput2Release
inline s32 audio_output2_release(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_output2_release, &host::audio_output2_release);
    return signed_of(call_address(game, stub::audio_output2_release, {}).v0);
}

// sceAudioOutputBlocking
inline s32 audio_output_blocking(Game &game, s32 channel, u32 volume, u32 buffer) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_output_blocking, &host::audio_output_blocking, channel, volume, buffer);
    return signed_of(call_address(game, stub::audio_output_blocking, {static_cast<u32>(channel), volume, buffer}).v0);
}

// sceAudioOutputPannedBlocking
inline s32 audio_output_panned_blocking(Game &game, s32 channel, u32 left, u32 right, u32 buffer) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_output_panned_blocking, &host::audio_output_panned_blocking, channel, left,
        right, buffer);
    return signed_of(call_address(game, stub::audio_output_panned_blocking, {static_cast<u32>(channel), left, right, buffer}).v0);
}

// sceAudioChReserve
inline s32 audio_ch_reserve(Game &game, s32 channel, s32 samples, s32 format) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_ch_reserve, &host::audio_ch_reserve, channel, samples, format);
    return signed_of(call_address(game, stub::audio_ch_reserve, {static_cast<u32>(channel), static_cast<u32>(samples), static_cast<u32>(format)}).v0);
}

// sceAudioChRelease
inline s32 audio_ch_release(Game &game, s32 channel) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_ch_release, &host::audio_ch_release, channel);
    return signed_of(call_address(game, stub::audio_ch_release, {static_cast<u32>(channel)}).v0);
}

// sceAudioChangeChannelConfig
inline s32 audio_change_channel_config(Game &game, s32 channel, s32 format) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_change_channel_config, &host::audio_change_channel_config, channel, format);
    return signed_of(call_address(game, stub::audio_change_channel_config, {static_cast<u32>(channel), static_cast<u32>(format)}).v0);
}

// sceAudioGetChannelRestLength
inline s32 audio_get_channel_rest_length(Game &game, s32 channel) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_get_channel_rest_length, &host::audio_get_channel_rest_length, channel);
    return signed_of(call_address(game, stub::audio_get_channel_rest_length, {static_cast<u32>(channel)}).v0);
}

// sceAudioChangeChannelVolume
inline s32 audio_change_channel_volume(Game &game, s32 channel, u32 left, u32 right) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_change_channel_volume, &host::audio_change_channel_volume, channel, left, right);
    return signed_of(call_address(game, stub::audio_change_channel_volume, {static_cast<u32>(channel), left, right}).v0);
}

// sceAudioSetChannelDataLen
inline s32 audio_set_channel_data_len(Game &game, s32 channel, s32 samples) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_set_channel_data_len, &host::audio_set_channel_data_len, channel, samples);
    return signed_of(call_address(game, stub::audio_set_channel_data_len, {static_cast<u32>(channel), static_cast<u32>(samples)}).v0);
}

// sceAudioOutputPanned
inline s32 audio_output_panned(Game &game, s32 channel, u32 left, u32 right, u32 buffer) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::audio_output_panned, &host::audio_output_panned, channel, left, right, buffer);
    return signed_of(call_address(game, stub::audio_output_panned, {static_cast<u32>(channel), left, right, buffer}).v0);
}

// sceMp3ReserveMp3Handle
inline s32 mp3_reserve_handle(Game &game, u32 parameters) { return signed_of(call_address(game, stub::mp3_reserve_handle, {parameters}).v0); }

// sceMp3NotifyAddStreamData
inline s32 mp3_notify_add_stream_data(Game &game, u32 mp3, s32 bytes) {
    return signed_of(call_address(game, stub::mp3_notify_add_stream_data, {mp3, static_cast<u32>(bytes)}).v0);
}

// sceMp3InitResource
inline s32 mp3_init_resource(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mp3_init_resource, &host::mp3_init_resource);
    return signed_of(call_address(game, stub::mp3_init_resource, {}).v0);
}

// sceMp3TermResource
inline s32 mp3_term_resource(Game &game) { return signed_of(call_address(game, stub::mp3_term_resource, {}).v0); }

// sceMp3SetLoopNum
inline s32 mp3_set_loop_num(Game &game, u32 mp3, s32 loops) { return signed_of(call_address(game, stub::mp3_set_loop_num, {mp3, static_cast<u32>(loops)}).v0); }

// sceMp3Init
inline s32 mp3_init(Game &game, u32 mp3) { return signed_of(call_address(game, stub::mp3_init, {mp3}).v0); }

// sceMp3GetMaxOutputSample
inline s32 mp3_get_max_output_sample(Game &game, u32 mp3) { return signed_of(call_address(game, stub::mp3_get_max_output_sample, {mp3}).v0); }

// sceMp3GetSamplingRate
inline s32 mp3_get_sampling_rate(Game &game, u32 mp3) { return signed_of(call_address(game, stub::mp3_get_sampling_rate, {mp3}).v0); }

// sceMp3GetInfoToAddStreamData
inline s32 mp3_get_info_to_add_stream_data(Game &game, u32 mp3, u32 destination, u32 writable_bytes, u32 source_offset) {
    return signed_of(call_address(game, stub::mp3_get_info_to_add_stream_data, {mp3, destination, writable_bytes, source_offset}).v0);
}

// sceMp3Decode
inline s32 mp3_decode(Game &game, u32 mp3, u32 out) { return signed_of(call_address(game, stub::mp3_decode, {mp3, out}).v0); }

// sceMp3CheckStreamDataNeeded
inline s32 mp3_check_stream_data_needed(Game &game, u32 mp3) { return signed_of(call_address(game, stub::mp3_check_stream_data_needed, {mp3}).v0); }

// sceMp3ReleaseMp3Handle
inline s32 mp3_release_handle(Game &game, u32 mp3) { return signed_of(call_address(game, stub::mp3_release_handle, {mp3}).v0); }

// __sceSasSetADSR
inline s32 sas_set_adsr(Game &game, u32 core, s32 voice, s32 flags, s32 attack, s32 decay, s32 sustain, s32 release) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_adsr, &host::sas_set_adsr, core, voice, flags, attack, decay, sustain, release);
    return signed_of(call_address(game, stub::sas_set_adsr, {core, static_cast<u32>(voice), static_cast<u32>(flags), static_cast<u32>(attack),
        static_cast<u32>(decay), static_cast<u32>(sustain), static_cast<u32>(release)}).v0);
}

// __sceSasGetAllEnvelopeHeights
inline s32 sas_get_all_envelope_heights(Game &game, u32 core, u32 heights) {
    return signed_of(call_address(game, stub::sas_get_all_envelope_heights, {core, heights}).v0);
}

// __sceSasRevParam
inline s32 sas_rev_param(Game &game, u32 core, s32 delay, s32 feedback) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_rev_param, &host::sas_rev_param, core, delay, feedback);
    return signed_of(call_address(game, stub::sas_rev_param, {core, static_cast<u32>(delay), static_cast<u32>(feedback)}).v0);
}

// __sceSasGetPauseFlag
inline u32 sas_get_pause_flag(Game &game, u32 core) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_get_pause_flag, &host::sas_get_pause_flag, core);
    return call_address(game, stub::sas_get_pause_flag, {core}).v0;
}

// __sceSasRevType
inline s32 sas_rev_type(Game &game, u32 core, s32 type) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_rev_type, &host::sas_rev_type, core, type);
    return signed_of(call_address(game, stub::sas_rev_type, {core, static_cast<u32>(type)}).v0);
}

// __sceSasInit
inline s32 sas_init(Game &game, u32 core, u32 grain, u32 max_voices, u32 output_mode, u32 sample_rate) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_init, &host::sas_init, core, grain, max_voices, output_mode, sample_rate);
    return signed_of(call_address(game, stub::sas_init, {core, grain, max_voices, output_mode, sample_rate}).v0);
}

// __sceSasSetVolume
inline s32 sas_set_volume(Game &game, u32 core, s32 voice, s32 left, s32 right, s32 effect_left, s32 effect_right) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_volume, &host::sas_set_volume, core, voice, left, right, effect_left,
        effect_right);
    return signed_of(call_address(game, stub::sas_set_volume, {core, static_cast<u32>(voice), static_cast<u32>(left), static_cast<u32>(right),
        static_cast<u32>(effect_left), static_cast<u32>(effect_right)}).v0);
}

// __sceSasCoreWithMix
inline s32 sas_core_with_mix(Game &game, u32 core, u32 in_out, s32 left, s32 right) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_core_with_mix, &host::sas_core_with_mix, core, in_out, left, right);
    return signed_of(call_address(game, stub::sas_core_with_mix, {core, in_out, static_cast<u32>(left), static_cast<u32>(right)}).v0);
}

// __sceSasSetSL
inline s32 sas_set_sl(Game &game, u32 core, s32 voice, s32 level) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_sl, &host::sas_set_sl, core, voice, level);
    return signed_of(call_address(game, stub::sas_set_sl, {core, static_cast<u32>(voice), static_cast<u32>(level)}).v0);
}

// __sceSasGetEndFlag
inline u32 sas_get_end_flag(Game &game, u32 core) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_get_end_flag, &host::sas_get_end_flag, core);
    return call_address(game, stub::sas_get_end_flag, {core}).v0;
}

// __sceSasGetEnvelopeHeight
inline s32 sas_get_envelope_height(Game &game, u32 core, s32 voice) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_get_envelope_height, &host::sas_get_envelope_height, core, voice);
    return signed_of(call_address(game, stub::sas_get_envelope_height, {core, static_cast<u32>(voice)}).v0);
}

// __sceSasSetKeyOn
inline s32 sas_set_key_on(Game &game, u32 core, s32 voice) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_key_on, &host::sas_set_key_on, core, voice);
    return signed_of(call_address(game, stub::sas_set_key_on, {core, static_cast<u32>(voice)}).v0);
}

// __sceSasSetPause
inline s32 sas_set_pause(Game &game, u32 core, u32 voices, s32 pause) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_pause, &host::sas_set_pause, core, voices, pause);
    return signed_of(call_address(game, stub::sas_set_pause, {core, voices, static_cast<u32>(pause)}).v0);
}

// __sceSasSetVoice
inline s32 sas_set_voice(Game &game, u32 core, s32 voice, u32 data, s32 bytes, s32 loop) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_voice, &host::sas_set_voice, core, voice, data, bytes, loop);
    return signed_of(call_address(game, stub::sas_set_voice, {core, static_cast<u32>(voice), data, static_cast<u32>(bytes), static_cast<u32>(loop)}).v0);
}

// __sceSasSetADSRmode
inline s32 sas_set_adsr_mode(Game &game, u32 core, s32 voice, s32 flags, s32 attack, s32 decay, s32 sustain, s32 release) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_adsr_mode, &host::sas_set_adsr_mode, core, voice, flags, attack, decay,
        sustain, release);
    return signed_of(call_address(game, stub::sas_set_adsr_mode, {core, static_cast<u32>(voice), static_cast<u32>(flags), static_cast<u32>(attack),
        static_cast<u32>(decay), static_cast<u32>(sustain), static_cast<u32>(release)}).v0);
}

// __sceSasSetKeyOff
inline s32 sas_set_key_off(Game &game, u32 core, s32 voice) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_key_off, &host::sas_set_key_off, core, voice);
    return signed_of(call_address(game, stub::sas_set_key_off, {core, static_cast<u32>(voice)}).v0);
}

// __sceSasCore
inline s32 sas_core(Game &game, u32 core, u32 out) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_core, &host::sas_core, core, out);
    return signed_of(call_address(game, stub::sas_core, {core, out}).v0);
}

// __sceSasSetPitch
inline s32 sas_set_pitch(Game &game, u32 core, s32 voice, s32 pitch) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_pitch, &host::sas_set_pitch, core, voice, pitch);
    return signed_of(call_address(game, stub::sas_set_pitch, {core, static_cast<u32>(voice), static_cast<u32>(pitch)}).v0);
}

// __sceSasSetNoise
inline s32 sas_set_noise(Game &game, u32 core, s32 voice, s32 frequency) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_noise, &host::sas_set_noise, core, voice, frequency);
    return signed_of(call_address(game, stub::sas_set_noise, {core, static_cast<u32>(voice), static_cast<u32>(frequency)}).v0);
}

// __sceSasGetGrain
inline s32 sas_get_grain(Game &game, u32 core) { return signed_of(call_address(game, stub::sas_get_grain, {core}).v0); }

// __sceSasSetSimpleADSR
inline s32 sas_set_simple_adsr(Game &game, u32 core, s32 voice, u32 first, u32 second) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_set_simple_adsr, &host::sas_set_simple_adsr, core, voice, first, second);
    return signed_of(call_address(game, stub::sas_set_simple_adsr, {core, static_cast<u32>(voice), first, second}).v0);
}

// __sceSasSetGrain
inline s32 sas_set_grain(Game &game, u32 core, s32 grain) { return signed_of(call_address(game, stub::sas_set_grain, {core, static_cast<u32>(grain)}).v0); }

// __sceSasRevEVOL
inline s32 sas_rev_evol(Game &game, u32 core, u32 left, u32 right) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_rev_evol, &host::sas_rev_evol, core, left, right);
    return signed_of(call_address(game, stub::sas_rev_evol, {core, left, right}).v0);
}

// __sceSasGetOutputmode
inline s32 sas_get_outputmode(Game &game, u32 core) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_get_outputmode, &host::sas_get_outputmode, core);
    return signed_of(call_address(game, stub::sas_get_outputmode, {core}).v0);
}

// __sceSasSetVoicePCM
inline s32 sas_set_voice_pcm(Game &game, u32 core, s32 voice, u32 data, s32 samples, s32 loop) {
    return signed_of(call_address(game, stub::sas_set_voice_pcm, {core, static_cast<u32>(voice), data, static_cast<u32>(samples), static_cast<u32>(loop)}).v0);
}

// __sceSasSetOutputmode
inline s32 sas_set_outputmode(Game &game, u32 core, u32 mode) { return signed_of(call_address(game, stub::sas_set_outputmode, {core, mode}).v0); }

// __sceSasRevVON
inline s32 sas_rev_von(Game &game, u32 core, s32 dry, s32 wet) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::sas_rev_von, &host::sas_rev_von, core, dry, wet);
    return signed_of(call_address(game, stub::sas_rev_von, {core, static_cast<u32>(dry), static_cast<u32>(wet)}).v0);
}

}  // namespace gt::platform
