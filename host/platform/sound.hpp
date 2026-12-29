// The sound: eight channels and the main output (channels.cpp), songs in Sony's ATRAC3+ format (songs.cpp) and the 32 voices of the console's
// synthesizer (voices.cpp).
#pragma once

#include "gt/memory.hpp"

#include <cstdint>

namespace gt::host {

// Before the game starts: nothing sounds. The three of them are called by start_sound.
void start_sound();
void start_songs();
void start_voices();

// Gives a buffer to a channel, after what it already has. `wait` is how long, in microseconds, until this buffer begins to sound.
struct Sent {
    s32 answer{};  // how many samples, or an error
    std::uint64_t wait{};
};
Sent send_to_channel(s32 channel, u32 left, u32 right, u32 buffer);

// The main output is where the game sends all that it has mixed. 0 when it is not open.
u32 main_output_samples();

}  // namespace gt::host
