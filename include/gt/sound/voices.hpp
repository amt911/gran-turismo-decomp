// The mixer of 32 voices. Generated from config/sound.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B8.hpp"

namespace gt::sound {

// calls sas_core
inline u32 mix(Game &game, u32 output) { return game::SoundLibrary_mix(game, output); }

// calls sas_core_with_mix
inline u32 mix_over(Game &game, u32 output, u32 left, u32 right) { return game::SoundLibrary_mix_over(game, output, left, right); }

// calls sas_init sas_set_pitch sas_set_simple_adsr sas_set_volume
inline u32 start_voices(Game &game, u32 grain) { return game::SoundLibrary_start_voices(game, grain); }

// calls sas_set_key_on
inline u32 key_on(Game &game, u32 voice) { return game::SoundLibrary_key_on(game, voice); }

// calls sas_set_key_off
inline void key_off(Game &game, u32 voice) { game::SoundLibrary_key_off(game, voice); }

// calls sas_set_pause
inline void pause_voice(Game &game, u32 voice, u32 setting) { game::SoundLibrary_pause_voice(game, voice, setting); }

// calls sas_set_volume
inline void set_volume(Game &game, u32 voice, u32 left, u32 right, u32 effect_left, u32 effect_right) {
    game::SoundLibrary_set_volume(game, voice, left, right, effect_left, effect_right);
}

// calls sas_set_pitch
inline void set_pitch(Game &game, u32 voice, u32 pitch) { game::SoundLibrary_set_pitch(game, voice, pitch); }

// calls sas_set_voice
inline void set_samples(Game &game, u32 voice, u32 samples, u32 size, u32 loop) { game::SoundLibrary_set_samples(game, voice, samples, size, loop); }

// calls sas_set_noise
inline void set_noise(Game &game, u32 voice, u32 frequency) { game::SoundLibrary_set_noise(game, voice, frequency); }

// calls sas_set_simple_adsr
inline void set_envelope(Game &game, u32 voice, u32 attack_and_decay, u32 sustain_and_release) {
    game::SoundLibrary_set_envelope(game, voice, attack_and_decay, sustain_and_release);
}

// calls sas_get_end_flag
inline u32 ended_voices(Game &game) { return game::SoundLibrary_ended_voices(game); }

// calls sas_get_envelope_height
inline u32 envelope_height(Game &game, u32 voice) { return game::SoundLibrary_envelope_height(game, voice); }

// read: the mark of started goes back to 0
inline void stop_voices(Game &game) { game::SoundLibrary_stop_voices(game); }

}  // namespace gt::sound
