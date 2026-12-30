// The channels of the output, and the thread that mixes into them. Generated from config/sound.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B8.hpp"

namespace gt::sound {

// calls audio_ch_reserve
inline u32 start_channels(Game &game) { return game::SoundLibrary_start_channels(game); }

// calls audio_set_channel_data_len
inline void set_channel_length(Game &game, u32 channel, u32 length) { game::SoundLibrary_set_channel_length(game, channel, length); }

// calls audio_change_channel_volume
inline void set_channel_volume(Game &game, u32 channel, u32 left, u32 right) { game::SoundLibrary_set_channel_volume(game, channel, left, right); }

// calls audio_output_panned_blocking
inline void play_and_wait(Game &game, u32 channel, u32 left, u32 right, Ptr<game::Object_08AEC210> buffer) {
    game::SoundLibrary_play_and_wait(game, channel, left, right, buffer);
}

// calls audio_ch_release
inline void release_channels(Game &game) { game::SoundLibrary_release_channels(game); }

// calls audio_change_channel_config
inline void set_channel_format(Game &game, u32 channel, u32 format) { game::SoundLibrary_set_channel_format(game, channel, format); }

}  // namespace gt::sound
