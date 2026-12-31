// Structured rewrites of functions from 08B08D30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D47.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If `flag` (a1) is set, tail-calls 0x08B08B60 with the word at *`object` (a0) as its argument.
GT_FUNCTION(0x08B08D30u, func_08B08D30, Void, (Game &game, Ptr<Object_08B08D30> object, Ptr<Object_0885E194_2> flag)) {
    if (flag == 0u) return;
    copy_game_information(game, object->game_information, flag);
}

// Maps the mode in a1: 0x10 gives 4, 0x100 gives 5, others 1, returned in both v0 and v1.
GT_FUNCTION(0x08B093A4u, map_mode_to_kind, DoubleWord, (Game &, u32, u32 mode)) {
    u32 kind = 1u;
    if (mode == 0x10u) kind = 4u;
    else if (mode == 0x100u) kind = 5u;
    return pair(kind, kind);
}

// Calls 0x08B3453C on the string at 0x08D473E8 and returns the low byte of its result.
GT_FUNCTION(0x08B0976Cu, try_lock_global_mutex, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return try_lock_mutex(game, &g_session_mutex) & 0xFFu;
}

// Returns slot `index` (a1) at +0xC4 of the object at *a0 when index < 4, otherwise 1.
GT_FUNCTION(0x08B099A4u, get_timeout, Word, (Game &game, Ptr<Object_08B099A4> object, u32 index)) {
    if (index >= 4u) {
        return 1u;
    }
    return object->f0->fC4[index];
}

// Locks the heap mutex 0x08D473C0, clears the byte at +0x28 of the sub-object at +0xD4 when its +0x29 byte is set,
// and tail-calls guest::heap_unlock with the same mutex.
GT_FUNCTION(0x08B09A7Cu, clear_flag_if_active, Word, (Game &game, Ptr<Object_08B09A7C> object)) {
    {
        Frame frame(game, 0x10u);
        Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        gt_libc_page_heap_heap_lock(game, &g_record_mutex);
        const Ptr<Object_08B09A7C_sub> sub = address_of(object->f0->fD4);
        if (sub->f29 != 0u) {
            if (sub->f28 != 0u) sub->f28 = 0u;
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_record_mutex));
}

} // namespace gt::game
