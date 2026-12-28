// Structured rewrites of functions from 089BF71C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089B.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Under the mutex at self+0x2B0, calls virtual +0x78 of the object at self+0x264 with the second argument, then unlocks.
GT_FUNCTION(0x089BF71Cu, func_089BF71C, Void, (Game &game, Ptr<Object_089BF71C> self, u32 value)) {
    const u32 mutex = self + 0x2B0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, mutex);
        const u32 member = self->f264;
        if (member == 0u) gt_core_null_object_check(game);
        call_virtual(game, member, 0x78u, {member, value});
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

} // namespace gt::game
