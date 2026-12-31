// Films: PSMF files and the MPEG decoder. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 mpeg_avc_decode = 0x08C7AD20u;
inline constexpr u32 mpeg_ringbuffer_destruct = 0x08C7AD28u;
inline constexpr u32 mpeg_init_au = 0x08C7AD30u;
inline constexpr u32 mpeg_query_stream_offset = 0x08C7AD38u;
inline constexpr u32 mpeg_ringbuffer_construct = 0x08C7AD40u;
inline constexpr u32 mpeg_register_stream = 0x08C7AD48u;
inline constexpr u32 mpeg_avc_decode_flush = 0x08C7AD50u;
inline constexpr u32 mpeg_unregister_stream = 0x08C7AD58u;
inline constexpr u32 mpeg_delete = 0x08C7AD60u;
inline constexpr u32 mpeg_query_stream_size = 0x08C7AD68u;
inline constexpr u32 mpeg_init = 0x08C7AD70u;
inline constexpr u32 mpeg_atrac_decode = 0x08C7AD78u;
inline constexpr u32 mpeg_finish = 0x08C7AD80u;
inline constexpr u32 mpeg_get_pcm_au = 0x08C7AD88u;
inline constexpr u32 mpeg_avc_decode_mode = 0x08C7AD90u;
inline constexpr u32 mpeg_malloc_avc_es_buf = 0x08C7AD98u;
inline constexpr u32 mpeg_ringbuffer_put = 0x08C7ADA0u;
inline constexpr u32 mpeg_ringbuffer_available_size = 0x08C7ADA8u;
inline constexpr u32 mpeg_query_pcm_es_size = 0x08C7ADB0u;
inline constexpr u32 mpeg_query_mem_size = 0x08C7ADB8u;
inline constexpr u32 mpeg_free_avc_es_buf = 0x08C7ADC0u;
inline constexpr u32 mpeg_ringbuffer_query_mem_size = 0x08C7ADC8u;
inline constexpr u32 mpeg_create = 0x08C7ADD0u;
inline constexpr u32 mpeg_get_atrac_au = 0x08C7ADD8u;
inline constexpr u32 mpeg_query_atrac_es_size = 0x08C7ADE0u;
inline constexpr u32 mpeg_get_avc_au = 0x08C7ADE8u;
inline constexpr u32 psmf_get_video_info = 0x08C7AF80u;
inline constexpr u32 psmf_verify_psmf = 0x08C7AF88u;
inline constexpr u32 psmf_specify_stream = 0x08C7AF90u;
inline constexpr u32 psmf_query_stream_offset = 0x08C7AF98u;
inline constexpr u32 psmf_get_number_of_specific_streams = 0x08C7AFA0u;
inline constexpr u32 psmf_get_presentation_start_time = 0x08C7AFA8u;
inline constexpr u32 psmf_get_ep_with_timestamp = 0x08C7AFB0u;
inline constexpr u32 psmf_query_stream_size = 0x08C7AFB8u;
inline constexpr u32 psmf_check_ep_map = 0x08C7AFC0u;
inline constexpr u32 psmf_get_presentation_end_time = 0x08C7AFC8u;
inline constexpr u32 psmf_set_psmf = 0x08C7AFD0u;
inline constexpr u32 psmf_get_current_stream_type = 0x08C7AFD8u;
inline constexpr u32 psmf_get_psmf_version = 0x08C7AFE0u;
}  // namespace stub

// sceMpegAvcDecode
inline s32 mpeg_avc_decode(Game &game, u32 mpeg, u32 unit, u32 frame_width, u32 buffer, u32 init) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_avc_decode, &host::mpeg_avc_decode, mpeg, unit, frame_width, buffer, init);
    return signed_of(call_address(game, stub::mpeg_avc_decode, {mpeg, unit, frame_width, buffer, init}).v0);
}

// sceMpegRingbufferDestruct
inline s32 mpeg_ringbuffer_destruct(Game &game, u32 ring) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_ringbuffer_destruct, &host::mpeg_ringbuffer_destruct, ring);
    return signed_of(call_address(game, stub::mpeg_ringbuffer_destruct, {ring}).v0);
}

// sceMpegInitAu
inline s32 mpeg_init_au(Game &game, u32 mpeg, u32 buffer, u32 unit) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_init_au, &host::mpeg_init_au, mpeg, buffer, unit);
    return signed_of(call_address(game, stub::mpeg_init_au, {mpeg, buffer, unit}).v0);
}

// sceMpegQueryStreamOffset
inline s32 mpeg_query_stream_offset(Game &game, u32 mpeg, u32 header, u32 offset) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_query_stream_offset, &host::mpeg_query_stream_offset, mpeg, header, offset);
    return signed_of(call_address(game, stub::mpeg_query_stream_offset, {mpeg, header, offset}).v0);
}

// sceMpegRingbufferConstruct
inline s32 mpeg_ringbuffer_construct(Game &game, u32 ring, u32 packets, u32 data, u32 bytes, u32 callback, u32 callback_argument) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_ringbuffer_construct, &host::mpeg_ringbuffer_construct, ring, packets, data,
        bytes, callback, callback_argument);
    return signed_of(call_address(game, stub::mpeg_ringbuffer_construct, {ring, packets, data, bytes, callback, callback_argument}).v0);
}

// sceMpegRegistStream
inline s32 mpeg_register_stream(Game &game, u32 mpeg, u32 stream, u32 number) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_register_stream, &host::mpeg_register_stream, mpeg, stream, number);
    return signed_of(call_address(game, stub::mpeg_register_stream, {mpeg, stream, number}).v0);
}

// sceMpegAvcDecodeFlush
inline s32 mpeg_avc_decode_flush(Game &game, u32 mpeg) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_avc_decode_flush, &host::mpeg_avc_decode_flush, mpeg);
    return signed_of(call_address(game, stub::mpeg_avc_decode_flush, {mpeg}).v0);
}

// sceMpegUnRegistStream
inline s32 mpeg_unregister_stream(Game &game, u32 mpeg, s32 stream) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_unregister_stream, &host::mpeg_unregister_stream, mpeg, stream);
    return signed_of(call_address(game, stub::mpeg_unregister_stream, {mpeg, static_cast<u32>(stream)}).v0);
}

// sceMpegDelete
inline s32 mpeg_delete(Game &game, u32 mpeg) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_delete, &host::mpeg_delete, mpeg);
    return signed_of(call_address(game, stub::mpeg_delete, {mpeg}).v0);
}

// sceMpegQueryStreamSize
inline s32 mpeg_query_stream_size(Game &game, u32 header, u32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_query_stream_size, &host::mpeg_query_stream_size, header, bytes);
    return signed_of(call_address(game, stub::mpeg_query_stream_size, {header, bytes}).v0);
}

// sceMpegInit
inline s32 mpeg_init(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_init, &host::mpeg_init);
    return signed_of(call_address(game, stub::mpeg_init, {}).v0);
}

// sceMpegAtracDecode
inline s32 mpeg_atrac_decode(Game &game, u32 mpeg, u32 unit, u32 buffer, s32 init) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_atrac_decode, &host::mpeg_atrac_decode, mpeg, unit, buffer, init);
    return signed_of(call_address(game, stub::mpeg_atrac_decode, {mpeg, unit, buffer, static_cast<u32>(init)}).v0);
}

// sceMpegFinish
inline s32 mpeg_finish(Game &game) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_finish, &host::mpeg_finish);
    return signed_of(call_address(game, stub::mpeg_finish, {}).v0);
}

// sceMpegGetPcmAu
inline s32 mpeg_get_pcm_au(Game &game, u32 mpeg, s32 stream, u32 unit, u32 attributes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_get_pcm_au, &host::mpeg_get_pcm_au, mpeg, stream, unit, attributes);
    return signed_of(call_address(game, stub::mpeg_get_pcm_au, {mpeg, static_cast<u32>(stream), unit, attributes}).v0);
}

// sceMpegAvcDecodeMode
inline s32 mpeg_avc_decode_mode(Game &game, u32 mpeg, u32 mode) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_avc_decode_mode, &host::mpeg_avc_decode_mode, mpeg, mode);
    return signed_of(call_address(game, stub::mpeg_avc_decode_mode, {mpeg, mode}).v0);
}

// sceMpegMallocAvcEsBuf
inline s32 mpeg_malloc_avc_es_buf(Game &game, u32 mpeg) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_malloc_avc_es_buf, &host::mpeg_malloc_avc_es_buf, mpeg);
    return signed_of(call_address(game, stub::mpeg_malloc_avc_es_buf, {mpeg}).v0);
}

// sceMpegRingbufferPut
inline s32 mpeg_ringbuffer_put(Game &game, u32 ring, u32 packets, u32 available) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_ringbuffer_put, &host::mpeg_ringbuffer_put, ring, packets, available);
    return signed_of(call_address(game, stub::mpeg_ringbuffer_put, {ring, packets, available}).v0);
}

// sceMpegRingbufferAvailableSize
inline s32 mpeg_ringbuffer_available_size(Game &game, u32 ring) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_ringbuffer_available_size, &host::mpeg_ringbuffer_available_size, ring);
    return signed_of(call_address(game, stub::mpeg_ringbuffer_available_size, {ring}).v0);
}

// sceMpegQueryPcmEsSize
inline s32 mpeg_query_pcm_es_size(Game &game, u32 mpeg, u32 elementary_bytes, u32 output_bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_query_pcm_es_size, &host::mpeg_query_pcm_es_size, mpeg, elementary_bytes,
        output_bytes);
    return signed_of(call_address(game, stub::mpeg_query_pcm_es_size, {mpeg, elementary_bytes, output_bytes}).v0);
}

// sceMpegQueryMemSize
inline s32 mpeg_query_mem_size(Game &game, s32 mode) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_query_mem_size, &host::mpeg_query_mem_size, mode);
    return signed_of(call_address(game, stub::mpeg_query_mem_size, {static_cast<u32>(mode)}).v0);
}

// sceMpegFreeAvcEsBuf
inline s32 mpeg_free_avc_es_buf(Game &game, u32 mpeg, s32 buffer) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_free_avc_es_buf, &host::mpeg_free_avc_es_buf, mpeg, buffer);
    return signed_of(call_address(game, stub::mpeg_free_avc_es_buf, {mpeg, static_cast<u32>(buffer)}).v0);
}

// sceMpegRingbufferQueryMemSize
inline u32 mpeg_ringbuffer_query_mem_size(Game &game, s32 packets) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_ringbuffer_query_mem_size, &host::mpeg_ringbuffer_query_mem_size, packets);
    return call_address(game, stub::mpeg_ringbuffer_query_mem_size, {static_cast<u32>(packets)}).v0;
}

// sceMpegCreate
inline s32 mpeg_create(Game &game, u32 mpeg, u32 data, u32 bytes, u32 ring, u32 frame_width, u32 mode, u32 ddr_top) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_create, &host::mpeg_create, mpeg, data, bytes, ring, frame_width, mode, ddr_top);
    return signed_of(call_address(game, stub::mpeg_create, {mpeg, data, bytes, ring, frame_width, mode, ddr_top}).v0);
}

// sceMpegGetAtracAu
inline s32 mpeg_get_atrac_au(Game &game, u32 mpeg, u32 stream, u32 unit, u32 attributes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_get_atrac_au, &host::mpeg_get_atrac_au, mpeg, stream, unit, attributes);
    return signed_of(call_address(game, stub::mpeg_get_atrac_au, {mpeg, stream, unit, attributes}).v0);
}

// sceMpegQueryAtracEsSize
inline s32 mpeg_query_atrac_es_size(Game &game, u32 mpeg, u32 elementary_bytes, u32 output_bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_query_atrac_es_size, &host::mpeg_query_atrac_es_size, mpeg, elementary_bytes,
        output_bytes);
    return signed_of(call_address(game, stub::mpeg_query_atrac_es_size, {mpeg, elementary_bytes, output_bytes}).v0);
}

// sceMpegGetAvcAu
inline s32 mpeg_get_avc_au(Game &game, u32 mpeg, u32 stream, u32 unit, u32 attributes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::mpeg_get_avc_au, &host::mpeg_get_avc_au, mpeg, stream, unit, attributes);
    return signed_of(call_address(game, stub::mpeg_get_avc_au, {mpeg, stream, unit, attributes}).v0);
}

// scePsmfGetVideoInfo
inline s32 psmf_get_video_info(Game &game, u32 psmf, u32 info) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_get_video_info, &host::psmf_get_video_info, psmf, info);
    return signed_of(call_address(game, stub::psmf_get_video_info, {psmf, info}).v0);
}

// scePsmfVerifyPsmf
inline s32 psmf_verify_psmf(Game &game, u32 header) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_verify_psmf, &host::psmf_verify_psmf, header);
    return signed_of(call_address(game, stub::psmf_verify_psmf, {header}).v0);
}

// scePsmfSpecifyStream
inline s32 psmf_specify_stream(Game &game, u32 psmf, s32 stream) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_specify_stream, &host::psmf_specify_stream, psmf, stream);
    return signed_of(call_address(game, stub::psmf_specify_stream, {psmf, static_cast<u32>(stream)}).v0);
}

// scePsmfQueryStreamOffset
inline s32 psmf_query_stream_offset(Game &game, u32 header, u32 offset) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_query_stream_offset, &host::psmf_query_stream_offset, header, offset);
    return signed_of(call_address(game, stub::psmf_query_stream_offset, {header, offset}).v0);
}

// scePsmfGetNumberOfSpecificStreams
inline s32 psmf_get_number_of_specific_streams(Game &game, u32 psmf, s32 type) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_get_number_of_specific_streams, &host::psmf_get_number_of_specific_streams, psmf,
        type);
    return signed_of(call_address(game, stub::psmf_get_number_of_specific_streams, {psmf, static_cast<u32>(type)}).v0);
}

// scePsmfGetPresentationStartTime
inline s32 psmf_get_presentation_start_time(Game &game, u32 psmf, u32 time) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_get_presentation_start_time, &host::psmf_get_presentation_start_time, psmf, time);
    return signed_of(call_address(game, stub::psmf_get_presentation_start_time, {psmf, time}).v0);
}

// scePsmfGetEPWithTimestamp
inline s32 psmf_get_ep_with_timestamp(Game &game, u32 psmf, u32 time, u32 entry) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_get_ep_with_timestamp, &host::psmf_get_ep_with_timestamp, psmf, time, entry);
    return signed_of(call_address(game, stub::psmf_get_ep_with_timestamp, {psmf, time, entry}).v0);
}

// scePsmfQueryStreamSize
inline s32 psmf_query_stream_size(Game &game, u32 header, u32 bytes) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_query_stream_size, &host::psmf_query_stream_size, header, bytes);
    return signed_of(call_address(game, stub::psmf_query_stream_size, {header, bytes}).v0);
}

// scePsmfCheckEPmap
inline s32 psmf_check_ep_map(Game &game, u32 psmf) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_check_ep_map, &host::psmf_check_ep_map, psmf);
    return signed_of(call_address(game, stub::psmf_check_ep_map, {psmf}).v0);
}

// scePsmfGetPresentationEndTime
inline s32 psmf_get_presentation_end_time(Game &game, u32 psmf, u32 time) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_get_presentation_end_time, &host::psmf_get_presentation_end_time, psmf, time);
    return signed_of(call_address(game, stub::psmf_get_presentation_end_time, {psmf, time}).v0);
}

// scePsmfSetPsmf
inline s32 psmf_set_psmf(Game &game, u32 psmf, u32 header) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_set_psmf, &host::psmf_set_psmf, psmf, header);
    return signed_of(call_address(game, stub::psmf_set_psmf, {psmf, header}).v0);
}

// scePsmfGetCurrentStreamType
inline s32 psmf_get_current_stream_type(Game &game, u32 psmf, u32 type, u32 channel) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_get_current_stream_type, &host::psmf_get_current_stream_type, psmf, type, channel);
    return signed_of(call_address(game, stub::psmf_get_current_stream_type, {psmf, type, channel}).v0);
}

// scePsmfGetPsmfVersion
inline s32 psmf_get_psmf_version(Game &game, u32 psmf) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::psmf_get_psmf_version, &host::psmf_get_psmf_version, psmf);
    return signed_of(call_address(game, stub::psmf_get_psmf_version, {psmf}).v0);
}

}  // namespace gt::platform
