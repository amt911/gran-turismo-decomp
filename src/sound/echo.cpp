// The echo that the mixer puts over its voices.
#include "gt/functions/08B8.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/platform/sound.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The guarded sceSas effect calls: setter(core, first, second), unless the state is 0 or the lock query (state 1) answers 1.
void sas_effect_setter(Game &game, u32 setter, u32 first, u32 second) {
    GT_FRAME(0x10u);
    const u32 state = g_sound_library_state;
    if (state == 0u) return;
    if (state == 1u && platform::sas_get_outputmode(game, data_sound_library_core) == 1) return;
    call_address(game, setter, {data_sound_library_core, first, second});
}

}  // namespace

// __sceSasRevVON(core, first, second) behind the guard.
GT_FUNCTION(0x08B8443Cu, SoundLibrary_switch_echo, Void, (Game &game, u32 dry, u32 wet)) {
    sas_effect_setter(game, platform::stub::sas_rev_von, dry, wet);
}

// __sceSasRevEVOL(core, first, second) behind the guard.
GT_FUNCTION(0x08B844D0u, SoundLibrary_set_echo_volume, Void, (Game &game, u32 left, u32 right)) {
    sas_effect_setter(game, platform::stub::sas_rev_evol, left, right);
}

// __sceSasRevType(core, type) behind the guard of the sound library: nothing is called without its state, or when the
// state is 1 and platform::sas_get_outputmode answers 1.
GT_FUNCTION(0x08B84564u, SoundLibrary_set_echo_type, Void, (Game &game, u32 type)) {
    GT_FRAME(0x10u);
    const u32 state = g_sound_library_state;
    if (state == 0u) return;
    if (state == 1u && platform::sas_get_outputmode(game, data_sound_library_core) == 1) return;
    platform::sas_rev_type(game, data_sound_library_core, type);
}

// __sceSasRevParam(core, first, second) behind the guard.
GT_FUNCTION(0x08B845E8u, SoundLibrary_set_echo_delay, Void, (Game &game, u32 delay, u32 feedback)) {
    sas_effect_setter(game, platform::stub::sas_rev_param, delay, feedback);
}

}  // namespace gt::game
