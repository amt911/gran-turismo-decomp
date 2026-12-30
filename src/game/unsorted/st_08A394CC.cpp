// Structured rewrites of functions from 08A394CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A394CC {

using namespace gt::game::structured;

} // namespace st_08A394CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A394CC;

// Calls 0x08A3972C on the object held in the global at 0x08CF6768.
GT_FUNCTION(0x08A398A4u, mProgress_fill_class, Word, (Game &game)) {
    return mProgress_register_members(game, g_mprogress_class);
}

// Calls 0x08A3995C with (1, 0xFFFF).
GT_FUNCTION(0x08A399ACu, mPipe_enlist_at_start, Word, (Game &game)) {
    return mPipe_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A39FA4 on the object held in the global at 0x08CF6784.
GT_FUNCTION(0x08A3A0E4u, mPipe_fill_class, Word, (Game &game)) {
    return mPipe_register_members(game, g_mpipe_class);
}

// Detaches the handle at +0x18 of the object (a0), if any, and passes it to 0x08ABCC48.
GT_FUNCTION(0x08A3A480u, stop_playback_with_fade, Void, (Game &game, Ptr<mMusic> object, float fade_time)) {
    const Ptr<Object_08ABCC1C> handle = object->playback_handle;
    if (handle == 0u) return;
    object->playback_handle = 0u;
    forward_fade_time(game, handle, fade_time);
}

// Stops the handle of the object (a0): with a positive time (f12) through 0x08A3A480, otherwise at once through
// 0x08ABCC1C, clearing the byte at +0x2C.
GT_FUNCTION(0x08A3A4CCu, stop_playback_2, Void, (Game &game, Ptr<mMusic> object, float fade_time)) {
    if (0.0f < fade_time) {
        stop_playback_with_fade(game, object, fade_time);
        return;
    }
    GT_FRAME(0x10u);
    const Ptr<Object_08ABCC1C> handle = object->playback_handle;
    if (handle != 0u) {
        object->playback_handle = 0u;
        stop_handle_immediately(game, handle);
    }
    object->f2C = 0u;
}

// Restarts the object's (a0) handle from its source at +0x14: stops the old one over the time at +0x28, then starts a
// new one with mode a1 and flag flag_word (byte), fading in over that time if positive; f12 is the scale.
GT_FUNCTION(0x08A3A520u, restart_playback, Void, (Game &game, Ptr<mMusic> object, u32 mode, u32 flag_word, float scale)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08ABC92C> source = object->source;
    if (source == 0u) return;
    stop_playback_2(game, object, object->fade_time);
    const float time = object->fade_time;
    u32 handle;
    if (0.0f < time) {
        handle = forward_value_and_flag_2(game, object->source, mode, flag, time, scale);
    } else {
        handle = forward_value_and_flag(game, object->source, mode, flag, scale);
    }
    object->playback_handle = handle;
}

// Releases the source at +0x14 of the object (a0): stops its handle at once, passes the source to 0x08ABC92C and clears it.
GT_FUNCTION(0x08A3A6FCu, unload_source, Void, (Game &game, Ptr<mMusic> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ABC92C> source = object->source;
    if (source == 0u) return;
    stop_playback_2(game, object, 0.0f);
    release_music_source(game, object->source);
    object->source = 0u;
}

// Replaces the source at +0x14 of the object (a0) with the one 0x08ABC844 makes from a1 and a2.
GT_FUNCTION(0x08A3A73Cu, replace_source, Void, (Game &game, Ptr<mMusic> object, u32 data, u32 value)) {
    GT_FRAME(0x10u);
    unload_source(game, object);
    object->source = find_first_object_answer(game, data, value);
}

// Passes the handle at +0x18 of the object (record), if any, to 0x08ABCCA0.
GT_FUNCTION(0x08A3A7C8u, set_volume_3, Void, (Game &game, Ptr<Object_08A3A7C8> record, float volume)) {
    const Ptr<Object_08ABCCA0> handle = record->f18;
    if (handle != 0u) set_volume_2(game, handle, volume);
}

// Calls 0x08A3A83C with (1, 0xFFFF).
GT_FUNCTION(0x08A3A88Cu, mMusic_enlist_at_start, Word, (Game &game)) {
    return mMusic_enlist_class(game, 1u, 0xFFFFu);
}

// Constructor of the object (a0): base constructor, table 0x08CBB9A0, default fields and the two members at +0x30 and
// +0x34 built by 0x08A76AA0.
GT_FUNCTION(0x08A3AAB8u, mMusic_construct, Void, (Game &game, Ptr<mMusic> object)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
        object->method_table = methods_of_mMusic;
        object->f1C = 0xFFFFFFFFu;
        object->f20 = 1.0f;
        object->f24 = 1u;
        object->source = 0u;
        object->playback_handle = 0u;
        object->fade_time = 0.0f;
        object->f2C = 0u;
        Holder_make_empty(game, object + 0x30u);
    }
    Holder_make_empty(game, object + 0x34u);
}

} // namespace gt::game

