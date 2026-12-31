// Structured rewrites of functions from 08ACF390 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D00.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/lists.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Refresh handler for the object at a0: notifies the +0xFC tracker, swaps the global token at 0x08D00414, samples the timer at
// +0xB8 into +0xF0/+0xF4, flips the flag at +0xF8, asks the vtable slot +8 whether to tear down, and reports the timer in seconds.
GT_FUNCTION(0x08ACF390u, Class_08CD6B38_refresh_timer_and_report_seconds, Word, (Game &game, Ptr<Object_08ACEFD4> object)) {
    const Ptr<Object_08AF4E9C> tracker = object + 0xFCu;
    const Ptr<Object_08ACD7F4_1> timer = address_of(object->lock);
    const Ptr<Object_08ACF390_slot> slot = &g_timer_slot;
    u32 token;
    {
        GT_FRAME(0x20u);
        const Saved callers(game.rt, game.ctx, frame, {{31u, 0x14u}});
        func_08AF4F24(game, tracker, object->lock.channel.owner_thread);
        token = platform::get_thread_current_priority(game);
        platform::change_thread_priority(game, 0, 0x10);
        const u32 old = slot->timer;
        const u32 swapped = render::wait_vblanks_since(game, object->vblank_count, old, 1u);
        slot->timer = swapped;
        record_interval(game, timer);
        const u64 pair = get_last_interval(game, timer);
        object->lock.channel.first_node = static_cast<u32>(pair);
        object->lock.channel.last_node = static_cast<u32>(pair >> 32);
        const u32 flag = object->lock.channel.owner_thread ^ 1u;
        object->lock.channel.owner_thread = flag;
        show_channel_picture(game, tracker, flag);
        if (call_virtual(game, object, 8u, {object}).v0 != 0u) render::send_list(game, 0u);
        const u32 answer = get_ranged_priority(game, 6u, 0u);
        func_08B2E0A4(game, answer);
        const float micro = float_of(0x358637BDu);
        const float scale = static_cast<float>(s32_at(game, object + 0xF0u));
        broadcast_float_to_listeners(game, psp_mul(scale, micro));
    }
    return platform::change_thread_priority(game, 0, token);
}

} // namespace gt::game
