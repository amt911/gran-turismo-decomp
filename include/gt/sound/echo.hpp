// The echo that the mixer puts over its voices. Generated from config/sound.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B8.hpp"

namespace gt::sound {

// calls sas_rev_von
inline void switch_echo(Game &game, u32 dry, u32 wet) { game::SoundLibrary_switch_echo(game, dry, wet); }

// calls sas_rev_evol
inline void set_echo_volume(Game &game, u32 left, u32 right) { game::SoundLibrary_set_echo_volume(game, left, right); }

// calls sas_get_outputmode sas_rev_type
inline void set_echo_type(Game &game, u32 type) { game::SoundLibrary_set_echo_type(game, type); }

// calls sas_rev_param
inline void set_echo_delay(Game &game, u32 delay, u32 feedback) { game::SoundLibrary_set_echo_delay(game, delay, feedback); }

}  // namespace gt::sound
