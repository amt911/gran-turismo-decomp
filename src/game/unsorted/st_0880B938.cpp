// Structured rewrites of functions from 0880B938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Under the lock at self, passes the frame interval (word +0xF0 of the object at 0x08CFFAAC, times 1e-6,
// clamped to [1/60, 0.05]) to 0x08869444 for the member at self + 0x30.
GT_FUNCTION(0x0880B938u, update_menu_locked, Word, (Game &game, Ptr<Object_0880B5E8> self)) {
    const Ptr<Object_0880B938_source> source = g_global_manager;
    {
        GT_FRAME(0x20u);
        const float shortest = float_of(0x3C888889u);
        const float longest = float_of(0x3D4CCCCEu);
        float interval = static_cast<float>(source->interval) * float_of(0x358637BDu);
        if (interval < shortest) {
            interval = shortest;
        } else if (!(interval < longest)) {
            interval = longest;
        }
        gt_libc_page_heap_heap_lock(game, self);
        update_menu(game, self + 0x30u, interval);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

} // namespace gt::game
