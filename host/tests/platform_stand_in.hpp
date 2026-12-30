// What the answers of host/platform/ ask the kernel, the script of the buttons and what plays the sound and shows the pictures, for tests that have none of them.
#pragma once

#include "ge_gpu_backend.hpp"
#include "kernel_isolation.hpp"
#include "lcs_audio_output.hpp"
#include "pad_script.hpp"
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "platform/screen.hpp"
#include "texture_dump.hpp"

#include <array>
#include <utility>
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

inline std::vector<gt::host::Picture> shown;
inline std::vector<gt::u32> lists;
inline gt::host::Drawn drawn{};     // what the next list ends with
inline std::vector<int> waited;     // until all is drawn, and why
inline std::vector<std::array<gt::u32, 4>> called;  // when a list is drawn: callback, function, number, argument

void gt::host::show(const Picture &picture) { shown.push_back(picture); }
gt::host::Drawn gt::host::draw(u32 list) {
    lists.push_back(list);
    return drawn;
}
void gt::host::wait_until_drawn(int why) { waited.push_back(why); }
void gt::host::call_when_drawn(s32 callback, u32 function, u32 number, u32 argument) { called.push_back({static_cast<u32>(callback), function, number, argument}); }

inline std::vector<std::pair<gt::u32, std::size_t>> pictures_written;  // where, and how many bytes

void lcs::ge_gpu_backend_note_guest_write(std::uint32_t address, std::uint32_t bytes) noexcept { pictures_written.emplace_back(address, bytes); }
bool gt::texture_dump::enabled() noexcept { return false; }
void gt::texture_dump::note_video(std::uint32_t, std::size_t) {}

inline bool isolated = false;  // in a case of the harness
inline int refused = 0;        // what such a case cannot do

bool gt::kernel_isolated() noexcept { return isolated; }
void gt::break_kernel_isolation(const char *) noexcept { ++refused; }
bool gt::kernel_isolation_broken() noexcept { return false; }

// Answers that are in host/gt_kernel.cpp.
gt::s32 gt::host::ctrl_read_buffer_positive(u32, u32) { return 0; }
gt::s32 gt::host::display_wait_vblank() { return 0; }
gt::s32 gt::host::display_wait_vblank_start_cb() { return 0; }
gt::s32 gt::host::audio_output2_output_blocking(u32, u32) { return 0; }
