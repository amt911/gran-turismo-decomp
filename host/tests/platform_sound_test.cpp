// Unit tests for the sound of the console: the channels, the songs and the synthesizer (host/platform/{channels,songs,voices}.cpp). Plain executable,
// run by CTest.
#include "platform/answers.hpp"
#include "platform/sound.hpp"
#include "platform_stand_in.hpp"
#include "test_runtime.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <string_view>

extern "C" {
#include <libavutil/log.h>
}

namespace {

namespace host = gt::host;
using gt::s32;
using gt::u32;

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr s32 error(u32 code) { return static_cast<s32>(code); }
constexpr u32 kBuffer = 0x08900000u, kOut = 0x08910000u, kSaid = 0x08920000u, kCore = 0x08930000u, kNowhere = 0x10u;

u32 said(u32 word = 0u) { return host::memory().load32(kSaid + word * 4u); }
std::int16_t sample(u32 number) { return static_cast<std::int16_t>(host::memory().load16(kOut + number * 2u)); }

void channels() {
    constexpr s32 kNoFree = error(0x80260001u), kBusy = error(0x80260002u), kWrongChannel = error(0x80260003u), kWrongSamples = error(0x80260006u);
    host::start_sound();
    now = 1'000'000u;
    check(host::audio_ch_reserve(-1, 0, 0) == kWrongSamples && host::audio_ch_reserve(-1, 100, 0) == kWrongSamples && host::audio_ch_reserve(-1, 65536, 0) == kWrongSamples &&
              host::audio_ch_reserve(-1, -64, 0) == kWrongSamples,
          "how many samples: a multiple of 64");
    check(host::audio_ch_reserve(2, 4416, 0) == 2 && host::audio_ch_reserve(2, 64, 0) == kNoFree && host::audio_ch_reserve(8, 64, 0) == kNoFree, "one that is chosen");
    bool in_order = true;
    for (const s32 next : {0, 1, 3, 4, 5, 6, 7}) in_order = host::audio_ch_reserve(-1, 4416, 0) == next && in_order;
    check(in_order && host::audio_ch_reserve(-1, 4416, 0) == kNoFree, "or the first that is free");
    check(host::audio_ch_release(5) == 0 && host::audio_ch_release(5) == kNoFree && host::audio_ch_release(8) == kWrongChannel && host::audio_ch_release(-1) == kWrongChannel && channels_emptied == 9, "given back once");
    check(host::audio_change_channel_config(5, 0) == kNoFree && host::audio_set_channel_data_len(5, 64) == kNoFree && host::audio_change_channel_volume(5, 1u, 1u) == kNoFree &&
              host::audio_output_panned(5, 1u, 1u, kBuffer) == kNoFree && host::send_to_channel(9, 1u, 1u, kBuffer).answer == kWrongChannel,
          "nothing to do with one that is not open");

    // 4,416 samples last 100,136 microseconds.
    for (u32 i = 0u; i < 4416u * 2u; ++i) host::memory().store16(kBuffer + i * 2u, static_cast<std::uint16_t>(i));
    check(host::audio_get_channel_rest_length(0) == 0 && host::audio_get_channel_rest_length(5) == 0 && host::audio_get_channel_rest_length(8) == kWrongChannel, "nothing sounds yet");
    check(host::audio_output_panned(0, 0x100u, 0x200u, kBuffer) == 4416 && heard.size() == 1u && heard[0].channel == 0u && heard[0].stereo && heard[0].left == 0x100u && heard[0].right == 0x200u &&
              heard[0].start == now && heard[0].sound.size() == 8832u && heard[0].sound[8831] == 8831,
          "a buffer, with its volumes");
    check(host::audio_output_panned(0, 1u, 1u, kBuffer) == kBusy && host::audio_get_channel_rest_length(0) == 4416, "one at a time for who does not wait");
    now += 50'000u;
    check(host::audio_get_channel_rest_length(0) == 2211, "half of it has sounded");
    const auto second = host::send_to_channel(0, 1u, 1u, kBuffer), third = host::send_to_channel(0, 1u, 1u, kBuffer);
    check(second.answer == 4416 && second.wait == 50'136u && heard[1].start == 1'100'136u && third.wait == 150'272u && heard[2].start == 1'200'272u, "who waits, waits for what is before it");
    now = 5'000'000u;
    check(host::audio_change_channel_config(0, 0x10) == 0 && host::audio_set_channel_data_len(0, 128) == 0 && host::audio_set_channel_data_len(0, 100) == kWrongSamples && host::audio_change_channel_volume(0, 1u, 1u) == 0,
          "changed while it is open");
    check(host::audio_output_panned(0, 1u, 1u, kBuffer) == 128 && !heard[3].stereo && heard[3].sound.size() == 128u && heard[3].start == now, "after a silence it begins at once, on one side");
    now = 6'000'000u;
    check(host::audio_output_panned(0, 1u, 1u, 0u) == 128 && heard.size() == 4u && host::audio_get_channel_rest_length(0) == 128, "no buffer: as long as one, in silence");

    check(host::main_output_samples() == 0u && host::audio_output2_release() == error(0x80260008u) && host::audio_output2_reserve(1024) == 0 && host::main_output_samples() == 1024u &&
              host::audio_output2_release() == 0 && host::main_output_samples() == 0u,
          "the main output");
    host::audio_output2_reserve(1024);
    host::start_sound();
    check(host::main_output_samples() == 0u && host::audio_ch_release(0) == kNoFree, "a new start has nothing open");
}

// The beginning of a song: 10 frames of 0x100 bytes, of which `here` bytes of the file are in the buffer.
void song(u32 here, u32 codec = 0xFFFEu, u32 samples = 20000u, u32 loop_start = 0u, u32 loop_end = 0u) {
    std::vector<std::uint8_t> file;
    const auto name = [&](std::string_view text) { file.insert(file.end(), text.begin(), text.end()); };
    const auto number = [&](u32 value, int bytes = 4) { for (int i = 0; i < bytes; ++i) file.push_back(static_cast<std::uint8_t>(value >> (8 * i))); };
    name("RIFF"), number(0u), name("WAVE");
    name("fmt "), number(16u), number(codec, 2), number(2u, 2), number(44100u), number(0u), number(0x100u, 2), number(0u, 2);
    name("odd!"), number(3u), number(0u);
    if (samples != 0u) name("fact"), number(4u), number(samples);
    if (loop_end != 0u) {
        name("smpl"), number(60u);
        for (u32 i = 0u; i < 15u; ++i) number(i == 7u ? 1u : i == 11u ? loop_start : i == 12u ? loop_end : 0u);
    }
    name("data"), number(0xA00u);
    file.resize(file.size() + 0xA00u);
    const u32 bytes = static_cast<u32>(file.size()) - 8u;
    for (int i = 0; i < 4; ++i) file[4u + static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(bytes >> (8 * i));
    host::memory().copy_in(kBuffer, std::span(file).first(std::min<std::size_t>(here, file.size())));
}

void songs() {
    constexpr s32 kNoFree = error(0x80630003u), kNoSong = error(0x80630005u), kUnknown = error(0x80630006u), kWrongAddress = error(0x800200D3u);
    constexpr u32 kHeader = 12u + 24u + 12u + 12u + 8u, kFile = kHeader + 0xA00u;
    host::start_sound();
    song(kFile);
    check(host::atrac_set_data_and_get_id(kBuffer, 8u) == kUnknown && host::atrac_set_data_and_get_id(kNowhere, 0x400u) == kUnknown && host::atrac_set_data_and_get_id(kOut, 0x400u) == kUnknown, "not a song");
    check(host::atrac_set_data_and_get_id(kBuffer, kHeader - 4u) == kUnknown, "a beginning without the sound's place");
    check(host::atrac_set_data_and_get_id(kBuffer, 0x400u) == 0 && host::atrac_get_atrac_id(0x1000u) == 1 && host::atrac_get_atrac_id(0x1001u) == 2 && host::atrac_set_data_and_get_id(kBuffer, 0x400u) == 3, "the first place that is free");
    host::atrac_get_atrac_id(0x1000u), host::atrac_get_atrac_id(0x1000u);
    check(host::atrac_get_atrac_id(0x1000u) == kNoFree && host::atrac_set_data_and_get_id(kBuffer, 0x400u) == kNoFree, "six at most");
    check(host::atrac_release_atrac_id(3) == 0 && host::atrac_release_atrac_id(3) == kNoSong && host::atrac_release_atrac_id(-1) == kNoSong && host::atrac_release_atrac_id(6) == kNoSong, "given back once");
    check(host::atrac_get_max_sample(1, kSaid) == 0 && said() == 2048u && host::atrac_get_max_sample(2, kSaid) == 0 && said() == 1024u && host::atrac_get_max_sample(0, kNowhere) == kWrongAddress, "samples of a frame, in each format");
    check(host::atrac_decode_data(1, kOut, kSaid, kSaid + 4u, kSaid + 8u) == 0 && said(0) == 0u && said(1) == 1u && said(2) == 0u, "a place without a song has ended");
    check(host::atrac_get_remain_frame(1, kSaid) == 0 && said() == ~0u && host::atrac_get_stream_data_info(1, kSaid, kSaid + 4u, kSaid + 8u) == 0 && said(1) == 0u && host::atrac_add_stream_data(1, 1u) == error(0x80630009u) && host::atrac_add_stream_data(1, 0u) == 0,
          "and nothing to bring");
    check(host::atrac_is_second_buffer_needed(0) == 0 && host::atrac_is_second_buffer_needed(3) == kNoSong && host::atrac_reinit(1, 1) == 0, "no second buffer");

    // 0x400 bytes at a time, round and round.
    check(host::atrac_get_sound_sample(0, kSaid, kSaid + 4u, kSaid + 8u) == 0 && said(0) == 19999u && said(1) == ~0u && said(2) == ~0u && host::atrac_get_next_sample(0, kSaid) == 0 && said() == 2048u, "what it is");
    check(host::atrac_get_stream_data_info(0, kSaid, kSaid + 4u, kSaid + 8u) == 0 && said(0) == kBuffer && said(1) == kHeader && said(2) == 0x400u, "room for what is not sound");
    check(host::atrac_get_remain_frame(0, kSaid) == 0 && said() == 3u, "three whole frames");
    check(host::atrac_decode_data(0, kOut, kSaid, kSaid + 4u, kSaid + 8u) == 0 && said(0) == 2048u && said(1) == 0u && said(2) == 2u, "one frame");
    check(host::atrac_add_stream_data(0, kHeader + 1u) == error(0x80630013u) && host::atrac_add_stream_data(0, kHeader) == 0 && host::atrac_add_stream_data(0, 1u) == error(0x80630013u), "no more than what there was room for");
    host::atrac_get_stream_data_info(0, kSaid, kSaid + 4u, kSaid + 8u);
    check(said(0) == kBuffer + kHeader && said(1) == 0x100u && said(2) == 0x400u + kHeader, "after it");
    check(host::atrac_get_stream_data_info(0, 0u, kNowhere, 0u) == kWrongAddress && host::atrac_get_stream_data_info(0, 0u, 0u, 0u) == 0 && host::atrac_decode_data(0, kOut, kNowhere, 0u, 0u) == kWrongAddress &&
              host::atrac_decode_data(0, kNowhere, kSaid, 0u, 0u) == kWrongAddress,
          "what is not asked for is not said");
    u32 brought = 0x400u + kHeader, frames = 1u;
    while (host::atrac_get_remain_frame(0, kSaid) == 0 && said() != ~0u && frames < 20u) {
        host::atrac_get_stream_data_info(0, 0u, kSaid, 0u);
        brought += said();
        host::atrac_add_stream_data(0, said());
        host::atrac_decode_data(0, 0u, 0u, 0u, 0u), ++frames;
    }
    check(brought == kFile, "all of it, and not a byte more");
    while (host::atrac_decode_data(0, kOut, kSaid, kSaid + 4u, 0u) == 0 && said(1) == 0u && frames < 20u) ++frames;
    check(frames == 9u && said(0) == 20000u - 9u * 2048u && host::atrac_get_next_sample(0, kSaid) == 0 && said() == 0u, "the last frame is short, and it is the end");

    // A loop, in the old format: its sound is not decoded, and all the rest is the same.
    song(kFile + 68u, 0x0270u, 3000u, 1000u, 2999u);
    check(host::atrac_set_data(3, kBuffer, 0x400u) == kNoSong && host::atrac_set_data(0, kOut, 0x400u) == kUnknown && host::atrac_set_data(0, kBuffer, kFile + 68u) == 0, "another song in the same place");
    check(host::atrac_get_sound_sample(0, kSaid, kSaid + 4u, kSaid + 8u) == 0 && said(0) == 2999u && said(1) == 1000u && said(2) == 2999u, "where its loop is");
    host::memory().store32(kOut, 0x12345678u);
    check(host::atrac_set_loop_num(0, 1) == 0 && host::atrac_set_loop_num(3, 1) == kNoSong && host::atrac_decode_data(0, kOut, kSaid, kSaid + 4u, 0u) == 0 && said(0) == 1024u && host::memory().load32(kOut) == 0u, "silence");
    std::vector<u32> counts;
    do host::atrac_decode_data(0, kOut, kSaid, kSaid + 4u, 0u), counts.push_back(said(0));
    while (said(1) == 0u && counts.size() < 20u);
    check(counts == std::vector<u32>{1024u, 952u, 1024u, 976u}, "once more from the loop, and then the end");
    song(kFile + 68u, 0x0270u, 3000u, 3000u, 3000u);
    host::atrac_set_data(0, kBuffer, kFile + 68u), host::atrac_set_loop_num(0, -1);
    for (int i = 0; i < 4; ++i) host::atrac_decode_data(0, kOut, kSaid, kSaid + 4u, 0u);
    check(said(0) == 0u && said(1) == 1u, "a loop with nothing in it is the end, or the game would wait for ever");
    song(kFile, 0x0001u);
    check(host::atrac_set_data(0, kBuffer, kFile) == kUnknown && host::atrac_get_sound_sample(0, kSaid, 0u, 0u) == 0 && said() == 2999u, "a file of another kind changes nothing");
    song(kFile - 12u, 0xFFFEu, 0u);
    check(host::atrac_set_data(0, kBuffer, kFile - 12u) == 0 && host::atrac_get_sound_sample(0, kSaid, 0u, 0u) == 0 && said() == 20479u, "without a count, all the frames");
}

void voices() {
    constexpr s32 kNotStarted = error(0x80420100u);
    host::start_sound();
    check(host::sas_core(kCore, kOut) == kNotStarted && host::sas_get_end_flag(kCore) == static_cast<u32>(kNotStarted), "not started");
    check(host::sas_init(kCore + 4u, 256u, 32u, 0u, 44100u) == error(0x80420005u) && host::sas_init(kCore, 100u, 32u, 0u, 44100u) == error(0x80420001u) && host::sas_init(kCore, 256u, 33u, 0u, 44100u) == error(0x80420002u) &&
              host::sas_init(kCore, 256u, 32u, 2u, 44100u) == error(0x80420003u) && host::sas_init(kCore, 256u, 32u, 0u, 48000u) == error(0x80420004u),
          "what it does not accept");
    check(host::sas_init(kCore, 64u, 32u, 0u, 44100u) == 0 && host::sas_get_end_flag(kCore) == ~0u && host::sas_get_outputmode(kCore) == 0 && host::sas_get_end_flag(kCore + 64u) == static_cast<u32>(kNotStarted), "started: no voice sounds");
    // One block with 28 samples of 0x1000, each a guess (the one before) and no error, after a first one of 0x1000; it repeats.
    const std::array<std::uint8_t, 32> steady{0x00, 6, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x00, 3, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11};
    host::memory().copy_in(kBuffer, steady);
    check(host::sas_set_voice(kCore, 3, kBuffer, 32, 1) == 0 && host::sas_set_voice(kCore, 32, kBuffer, 32, 1) == error(0x80420010u) && host::sas_set_voice(kCore, 3, kBuffer, 20, 1) == error(0x80420014u) &&
              host::sas_set_voice(kCore, 3, kBuffer, 32, 2) == error(0x80420015u),
          "a recording");
    check(host::sas_set_volume(kCore, 3, 0x1000, -0x800, 0, 0) == 0 && host::sas_set_volume(kCore, 3, 0x1001, 0, 0, 0) == error(0x80420018u) && host::sas_set_pitch(kCore, 3, 0x4001) == error(0x80420012u), "its volume");
    check(host::sas_set_key_off(kCore, 3) == error(0x80420016u) && host::sas_set_key_on(kCore, 3) == 0 && host::sas_set_key_on(kCore, 3) == error(0x80420016u) && host::sas_get_end_flag(kCore) == ~8u, "its key goes down once");
    check(host::sas_core(kCore, kOut) == 0 && sample(0) == 0x200 && sample(1) == -0x100 && sample(14) == 0x1000 && sample(126) == 0x1000 && sample(127) == -0x800, "it rises in eight samples, and stays");
    check(host::sas_get_envelope_height(kCore, 3) == 0x40000000 && host::sas_core_with_mix(kCore, kOut, 0x800, 0x1000) == 0 && sample(0) == 0x200 / 2 + 0x1000 && sample(1) == -0x100 - 0x800, "over half of what was there");
    host::sas_set_pause(kCore, 8u, 1);
    check(host::sas_get_pause_flag(kCore) == 8u && host::sas_core(kCore, kOut) == 0 && sample(0) == 0 && host::sas_set_key_off(kCore, 3) == error(0x80420016u), "paused");
    host::sas_set_pause(kCore, ~0u, 0);
    check(host::sas_set_key_off(kCore, 3) == 0 && host::sas_core(kCore, kOut) == 0 && sample(0) == 0xF80 && sample(60) == 0x80 && sample(62) == 0 && host::sas_get_end_flag(kCore) == ~0u, "its key goes up, and it falls in 32");

    // What goes to the echo, heard as it is and then with a delay of 64 samples.
    host::sas_set_volume(kCore, 3, 0, 0, 0x1000, 0x1000), host::sas_set_key_on(kCore, 3), host::sas_core(kCore, kOut);
    check(sample(20) == 0 && host::sas_rev_von(kCore, 1, 1) == 0 && host::sas_rev_evol(kCore, 0x800u, 0x1001u) == error(0x80420023u) && host::sas_rev_evol(kCore, 0x800u, 0x1000u) == 0 && host::sas_core(kCore, kOut) == 0 && sample(20) == 0x800 && sample(21) == 0x1000, "the echo's volume");
    check(host::sas_rev_type(kCore, 9) == error(0x80420020u) && host::sas_rev_type(kCore, 0) == 0 && host::sas_rev_param(kCore, 128, 0) == error(0x80420022u) && host::sas_rev_param(kCore, 0, 128) == error(0x80420021u) && host::sas_rev_param(kCore, 0, 64) == 0, "a room");
    host::sas_core(kCore, kOut);
    check(sample(21) == 0x1000 && host::sas_core(kCore, kOut) == 0 && sample(21) == 0x2000 && host::sas_core(kCore, kOut) == 0 && sample(21) == 0x2800, "what comes back, and half of that again");

    // Noise, with an envelope of its own, and each mix apart.
    check(host::sas_init(kCore, 64u, 32u, 1u, 44100u) == 0 && host::sas_get_outputmode(kCore) == 1 && host::sas_core_with_mix(kCore, kOut, 0, 0) == error(0x800001FFu), "each mix apart");
    check(host::sas_set_noise(kCore, 0, 64) == error(0x80420011u) && host::sas_set_noise(kCore, 0, 63) == 0 && host::sas_set_volume(kCore, 0, 0x1000, 0, 0, 0x800) == 0, "noise");
    check(host::sas_set_adsr(kCore, 0, 1, -1, 0, 0, 0) == error(0x80420019u) && host::sas_set_adsr(kCore, 0, 15, 0x20000000, 0x10000000, 0, 0x40000000) == 0 && host::sas_set_adsr_mode(kCore, 0, 1, 1, 0, 0, 0) == error(0x80420013u) &&
              host::sas_set_adsr_mode(kCore, 0, 4, 1, 0, 0, 0) == 0 && host::sas_set_sl(kCore, 0, 0x20000000) == 0 && host::sas_set_simple_adsr(kCore, 0, 0u, 0x2000u) == error(0x80420013u),
          "an envelope");
    host::sas_set_key_on(kCore, 0), host::sas_core(kCore, kOut);
    const auto size = [](u32 number) { return std::abs(sample(number)); };
    check(size(31) == 0 && size(32) == 6144 && size(33) == 12288 && size(34) == 9216 && size(35) == 6144 && size(63) == 6144, "a wait of 32, up in two, down to its half, and there it stays");
    check(size(64 + 40) == 0 && size(128 + 40) == 0 && size(192 + 33) == 6144 && host::sas_get_envelope_height(kCore, 0) == 0x20000000, "left, right, and what goes to the echo");
    host::sas_set_simple_adsr(kCore, 0, 0x000Fu, 0x001Du);
    host::sas_set_key_off(kCore, 0), host::sas_core(kCore, kOut);
    check(host::sas_get_envelope_height(kCore, 0) == 0x20000000 - 64, "the short form of an envelope: one less in each sample");
    check(host::sas_core(kCore, kNowhere) == error(0x80420014u), "nowhere to leave it");
}

}  // namespace

int main() {
    av_log_set_level(AV_LOG_QUIET);  // the song of the test has no real sound inside
    gt::TestRuntime runtime;
    host::start_console(runtime);
    channels();
    songs();
    voices();
    if (failures == 0) std::puts("platform_sound: ok");
    return failures == 0 ? 0 : 1;
}
