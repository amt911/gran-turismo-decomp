// What the answers of host/platform/ ask the kernel, the script of the buttons and what plays the sound, for tests that have none of them.
#pragma once

#include "lcs_audio_output.hpp"
#include "pad_script.hpp"
#include "platform/console.hpp"

#include <vector>

inline std::uint64_t noted_place = 0u;  // where the game last went in a file
inline std::uint64_t now = 0u;          // microseconds since the console's start

void gt::pad_script_note_seek(std::uint64_t offset) { noted_place = offset; }
std::uint64_t gt::pad_script_vblanks() { return 0u; }
std::uint64_t gt::host::microseconds() { return now; }

struct Heard {
    std::uint32_t channel{};
    bool stereo{};
    std::uint32_t left{}, right{};
    std::uint64_t start{};
    std::vector<std::int16_t> sound;
};
inline std::vector<Heard> heard;
inline int channels_emptied = 0;

void lcs::audio_output_submit(std::span<const std::int16_t> pcm, std::uint32_t, bool stereo, std::uint32_t left, std::uint32_t right, std::uint32_t, std::uint32_t channel,
                              std::uint64_t start, std::uint64_t) {
    heard.push_back({channel, stereo, left, right, start, {pcm.begin(), pcm.end()}});
}
void lcs::audio_output_reset_channel(std::uint32_t) { ++channels_emptied; }
