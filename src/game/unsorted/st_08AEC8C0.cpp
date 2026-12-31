// Structured rewrites of functions from 08AEC8C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shifts the argument registers down (a2 = a1, a3 = a2, t0 = a3, t2 = t0, t3 = t1), zeroes a1 and t1, puts -1 on the
// stack, and calls 0x08AED688 with all eight argument registers set.
GT_FUNCTION(0x08AED98Cu, open_channel_entry_mode_zero, Word, (Game &game, u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0xFFFFFFFFu);
    return open_channel_entry(game, arg0, 0u, arg1, arg2, arg3, 0u, arg4, arg5);
}

// When 0x08D41AD0 + 0x4DC is set, tears down the sound session: stops the handle +0x4EC (platform::signal_semaphore / platform::wait_thread_end /
// platform::delete_thread, clearing +0x4E8), closes the handles +0x4FC..+0x4F0 (platform::delete_event_flag / platform::delete_semaphore) and frees +0x500 (0x08AD85C8);
// then zeroes the 8 words at +0x514 and returns that address.
GT_FUNCTION(0x08AEE490u, shut_down_sound_session, Void, (Game &game)) {
    constexpr u32 kBlock = &g_08D41AD0;
    GT_FRAME(0x10u);
    if (word(game, kBlock + 0x4DCu) == 0u) {
        return;
    }
    if (signed_of(word(game, kBlock + 0x4ECu)) >= 0) {
        put(game, kBlock + 0x4E8u, 0u);
        platform::signal_semaphore(game, word(game, kBlock + 0x4F0u), 1);
        platform::wait_thread_end(game, word(game, kBlock + 0x4ECu), 0u);
        platform::delete_thread(game, word(game, kBlock + 0x4ECu));
        put(game, kBlock + 0x4ECu, 0xFFFFFFFFu);
    }
    if (signed_of(word(game, kBlock + 0x4FCu)) >= 0) {
        platform::delete_event_flag(game, word(game, kBlock + 0x4FCu));
        put(game, kBlock + 0x4FCu, 0xFFFFFFFFu);
    }
    if (signed_of(word(game, kBlock + 0x4F8u)) >= 0) {
        platform::delete_semaphore(game, word(game, kBlock + 0x4F8u));
        put(game, kBlock + 0x4F8u, 0xFFFFFFFFu);
    }
    if (signed_of(word(game, kBlock + 0x4F4u)) >= 0) {
        platform::delete_semaphore(game, word(game, kBlock + 0x4F4u));
        put(game, kBlock + 0x4F4u, 0xFFFFFFFFu);
    }
    if (signed_of(word(game, kBlock + 0x4F0u)) >= 0) {
        platform::delete_semaphore(game, word(game, kBlock + 0x4F0u));
        put(game, kBlock + 0x4F0u, 0xFFFFFFFFu);
    }
    if (word(game, kBlock + 0x500u) != 0u) {
        call_hook_if_non_null(game, word(game, kBlock + 0x500u));
        put(game, kBlock + 0x500u, 0u);
    }
    const Ptr<Object_08AEE490_cleared> cleared = kBlock + 0x514u;
    cleared->f0 = 0u;
    cleared->f4 = 0u;
    cleared->f8 = 0u;
    cleared->fC = 0u;
    cleared->f10 = 0u;
    cleared->f14 = 0u;
    cleared->f18 = 0u;
    cleared->f1C = 0u;
}

// Polls the word at a0 up to ten times, calling platform::delay_thread(100000) between polls; returns the word when it turns non-zero,
// else the last wait's answer.
GT_FUNCTION(0x08AEE6E0u, wait_for_nonzero_word, Void, (Game &game, Ptr<Object_08AEE6E0> pointer)) {
    GT_FRAME(0x10u);
    for (u32 tries = 0u;;) {
        const u32 value = pointer->stop_flag;
        ++tries;
        if (value != 0u) {
            return;
        }
        platform::delay_thread(game, 100000u);
        if (tries >= 10u) return;
    }
}

} // namespace gt::game
