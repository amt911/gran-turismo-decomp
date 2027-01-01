// Structured rewrites of functions from 08B1A9E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shutdown walk: under the heap lock sets the shutdown flag 0x08D689E0, reads and sets the walked flag 0x08D68A2F,
// then unless the walk was already done calls the +8 hook of every entry in the list at 0x08D773DC with its +0xC
// argument, and finally tail-calls the finalizer at 0x08D68A28 when there is one. v0 ends as the finalizer address.
GT_FUNCTION(0x08B1A9E4u, run_shutdown_callbacks, Void, (Game &game)) {
    constexpr u32 kShutdownLock = &g_shutdown_lock;
    constexpr u32 kShutdownFlag = &g_shutdown_flag;
    constexpr u32 kWalkedFlag = &g_shutdown_walked_flag;
    constexpr u32 kShutdownList = &g_shutdown_callbacks;
    constexpr u32 kFinalizer = &g_shutdown_finalizer;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, kShutdownLock);
    put8(game, kShutdownFlag, 1u);
    const u32 walked = u8_at(game, kWalkedFlag);
    gt_libc_page_heap_heap_unlock(game, kShutdownLock);
    put8(game, kWalkedFlag, 1u);
    if (walked != 0u) {
        return;
    }
    for (Ptr<Object_08B1A9E4_node> node = word(game, kShutdownList); node != 0u; node = node->next) {
        const Ptr<Object_08B1A9E4_entry> entry = node->entry;
        const u32 callback = entry->callback;
        if (callback != 0u) call_pointer(game, callback, {entry->callback_argument});
    }
    const u32 finalizer = word(game, kFinalizer);
    if (finalizer != 0u) {
        frame.close();
        call_address(game, finalizer, {});
        return;
    }
}

// Initialises the 16-byte node at `node`: the rank at +4 is set to `rank`, the links/fields to -1 or 0.
GT_FUNCTION(0x08B26C84u, init_tree_node, Void, (Game &game, Ptr<Object_08B26C84> node, u32 rank)) {
    node->rank = rank;
    node->second_child = 0xFFFFu;
    node->code_length = 0u;
    node->key = 0u;
    node->next = 0xFFFFu;
    node->first_child = 0xFFFFu;
    node->code = 0u;
}

// Clears the object: words +0x4, +0x8, +0xC and the 16 words from +0x10 to +0x4C, then +0x54 = -1 and +0x50 = 0.
// Returns -1.
GT_FUNCTION(0x08B2C2E0u, clear_all_fields, Word, (Game &game, Ptr<Object_08B2C2E0> self)) {
    self->first_free_block = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    for (u32 i = 0u; i < 16u; ++i) self->free_lists[i] = 0u;
    self->min_block_size = 0xFFFFFFFFu;
    self->boundary_block = 0u;
    return 0xFFFFFFFFu;
}

} // namespace gt::game
