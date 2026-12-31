// Structured rewrites of functions from 08A1D904 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A2.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1D904 {

using namespace gt::game::structured;

} // namespace st_08A1D904
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A1D904;

// Tail call to 0x08A1D728 with a0 = the word at 0x08CF6460; no arguments of its own.
GT_FUNCTION(0x08A1D904u, mSaveDataUtilPSP_fill_class, Word, (Game &game)) {
    return mSaveDataUtilPSP_register_members(game, g_m_save_data_util_psp_class);
}

// Tail call to 0x08A4D2F8 with a0 = the word at 0x08CF68E8; no arguments of its own.
GT_FUNCTION(0x08A1EC0Cu, MAX_LAPTIME1000_ClearFontCache, Word, (Game &game)) {
    return func_08A4D2F8(game, g_game_global);
}

// Tail call to 0x08A20AE4 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A20B34u, mStreamPlayer_enlist_at_start, Word, (Game &game)) {
    return mStreamPlayer_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A21054 with a0 = the word at 0x08CF6484; no arguments of its own.
GT_FUNCTION(0x08A211B0u, mStreamPlayer_fill_class, Word, (Game &game)) {
    return mStreamPlayer_register_members(game, g_m_stream_player_class);
}

// Constructor of self (a0): calls 0x08A76ACC(self), then stores vtable 0x08CD0808 at +0, 1.0f at +0x1C and 0 at
// +0x14 and +0x18.
GT_FUNCTION(0x08A21550u, mSoundEffect_construct, Void, (Game &game, Ptr<mSoundEffect> self)) {
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f1C = 1.0f;
    self->method_table = methods_of_mSoundEffect;
    self->second_sound = 0u;
    self->first_sound = 0u;
}

// Tail call to 0x08A21634 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A21684u, mSoundEffect_enlist_at_start, Word, (Game &game)) {
    return mSoundEffect_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A21AF8 with a0 = the word at 0x08CF64A0; no arguments of its own.
GT_FUNCTION(0x08A21C3Cu, mSoundEffect_fill_class, Word, (Game &game)) {
    return mSoundEffect_register_members(game, g_m_sound_effect_class);
}

// Tail call to 0x08A21EE4 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A21F78u, mSoundContext_enlist_at_start, Void, (Game &game)) {
    mSoundContext_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A22E38 with a0 = the word at 0x08CF64BC; no arguments of its own.
GT_FUNCTION(0x08A2310Cu, mSoundContext_fill_class, Word, (Game &game)) {
    return mSoundContext_register_members(game, g_m_sound_context_class);
}

// Tail call to 0x08A239C0 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A23A10u, mEngineSound_enlist_at_start, Word, (Game &game)) {
    return mEngineSound_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game

