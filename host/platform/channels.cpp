// The console's eight channels of sound and its main output. Codes: PPSSPP v1.20.4, Core/HLE/ErrorCodes.h.
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/scheduler.hpp"
#include "platform/sound.hpp"

#include "audio_dump.hpp"
#include "lcs_audio_output.hpp"

#include <algorithm>
#include <array>
#include <utility>
#include <vector>

namespace gt {
namespace {

using host::u64;

constexpr s32 kNoFreeChannel = static_cast<s32>(0x80260001u), kBusy = static_cast<s32>(0x80260002u), kWrongChannel = static_cast<s32>(0x80260003u);
constexpr s32 kNotOpen = kNoFreeChannel;  // the console says the same of both
constexpr s32 kWrongSamples = static_cast<s32>(0x80260006u), kMainOutputNotOpen = static_cast<s32>(0x80260008u);
constexpr u64 kRate = 44'100u, kSecond = 1'000'000u;

struct Channel {
    bool open{};
    u32 samples{};  // of each buffer
    bool stereo{};
    // Its buffers sound one after the other: how many samples it has been given since the last time it had none, and when that was.
    bool queued{};
    u64 queue_start{};
    u64 queued_samples{};

    u64 end() const { return queue_start + queued_samples * kSecond / kRate; }

    // When the new buffer begins to sound.
    u64 add_buffer() {
        if (!queued || end() < host::microseconds()) queued = true, queue_start = host::microseconds(), queued_samples = 0u;
        const u64 start = end();
        queued_samples += samples;
        return start;
    }

    u32 left() const {
        if (!open || !queued || end() <= host::microseconds()) return 0u;
        return static_cast<u32>(std::min<u64>(((end() - host::microseconds()) * kRate + kSecond - 1u) / kSecond, samples));
    }
};

std::array<Channel, 8> channels;
u32 main_output{};

bool good_samples(s32 samples) { return samples > 0 && samples <= 65472 && samples % 64 == 0; }

// 0, or what is wrong with a channel that should be open.
s32 trouble(s32 channel) {
    if (channel < 0 || channel >= static_cast<s32>(channels.size())) return kWrongChannel;
    return channels[static_cast<std::size_t>(channel)].open ? 0 : kNotOpen;
}

Channel &at(s32 channel) { return channels[static_cast<std::size_t>(channel)]; }

}  // namespace

void host::start_sound() {
    channels = {};
    main_output = 0u;
    start_songs();
    start_voices();
}

host::Sent host::send_to_channel(s32 channel, u32 left, u32 right, u32 buffer) {
    if (const s32 wrong = trouble(channel); wrong != 0) return {wrong};
    Channel &to = at(channel);
    const u64 start = to.add_buffer();
    std::vector<std::int16_t> sound(to.samples * (to.stereo ? 2u : 1u));
    const u32 bytes = static_cast<u32>(sound.size() * sizeof(std::int16_t));
    if (buffer != 0u && memory().contains(buffer, bytes)) {
        memory().copy_out(buffer, {reinterpret_cast<std::uint8_t *>(sound.data()), bytes});
        const u32 number = static_cast<u32>(channel);
        audio_dump(number, sound, to.stereo, kRate);
        lcs::audio_output_submit(sound, to.samples, to.stereo, left, right, kRate, number, start, microseconds());
    }
    return {static_cast<s32>(to.samples), start - microseconds()};
}

u32 host::main_output_samples() { return main_output; }

s32 host::audio_ch_reserve(s32 channel, s32 samples, s32 format) {
    if (!good_samples(samples)) return kWrongSamples;
    if (channel < 0) channel = static_cast<s32>(std::ranges::find(channels, false, &Channel::open) - channels.begin());  // the first one that is free
    if (channel >= static_cast<s32>(channels.size()) || at(channel).open) return kNoFreeChannel;
    lcs::audio_output_reset_channel(static_cast<u32>(channel));
    at(channel) = Channel{.open = true, .samples = static_cast<u32>(samples), .stereo = format == 0};
    return channel;
}

s32 host::audio_ch_release(s32 channel) {
    if (const s32 wrong = trouble(channel); wrong != 0) return wrong;
    at(channel) = {};
    lcs::audio_output_reset_channel(static_cast<u32>(channel));
    return 0;
}

s32 host::audio_change_channel_config(s32 channel, s32 format) {
    if (const s32 wrong = trouble(channel); wrong != 0) return wrong;
    at(channel).stereo = format == 0;
    return 0;
}

s32 host::audio_set_channel_data_len(s32 channel, s32 samples) {
    if (const s32 wrong = trouble(channel); wrong != 0) return wrong;
    if (!good_samples(samples)) return kWrongSamples;
    at(channel).samples = static_cast<u32>(samples);
    return 0;
}

// Each buffer brings its own volume, which is the one that is heard.
s32 host::audio_change_channel_volume(s32 channel, u32, u32) { return trouble(channel); }

s32 host::audio_get_channel_rest_length(s32 channel) {
    if (trouble(channel) == kWrongChannel) return kWrongChannel;
    return static_cast<s32>(at(channel).left());
}

s32 host::audio_output_panned(s32 channel, u32 left, u32 right, u32 buffer) {
    if (trouble(channel) == 0 && at(channel).left() != 0u) return kBusy;
    return send_to_channel(channel, left, right, buffer).answer;
}

// The same, and it waits until the channel has room again.
s32 host::audio_output_panned_blocking(s32 channel, u32 left, u32 right, u32 buffer) {
    const Sent sent = send_to_channel(channel, left, right, buffer);
    return sent.answer < 0 ? sent.answer : static_cast<s32>(threads::pause(static_cast<u32>(sent.wait), static_cast<u32>(sent.answer)));
}
s32 host::audio_output_blocking(s32 channel, u32 volume, u32 buffer) { return audio_output_panned_blocking(channel, volume, volume, buffer); }

s32 host::audio_output2_reserve(s32 samples) {
    main_output = static_cast<u32>(samples);
    return 0;
}

s32 host::audio_output2_release() { return std::exchange(main_output, 0u) != 0u ? 0 : kMainOutputNotOpen; }

s32 host::mp3_init_resource() { return 0; }

}  // namespace gt
