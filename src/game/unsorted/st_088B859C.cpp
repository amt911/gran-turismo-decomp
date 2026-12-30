// Structured rewrites of functions from 088B859C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D75.hpp"
#include "gt/types/088B.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// One-shot guard: a0 must be 1 (else returns 1) and a1 must be 0xFFFF (else returns 0xFFFF); advances the 64-bit
// counter at 0x08D75F48/0x08D75F4C and on (1, 0) sets up and releases the block at 0x08D75F5C then calls 0x08B77B1C.
// Always advances 0x08D75F88/0x08D75F8C; on (1, 0) tail-calls 0x08BB1F48, otherwise returns 1.
GT_FUNCTION(0x088BA30Cu, initialize_static_objects_2, Word, (Game &game, u32 command, u32 value)) {
    GT_FRAME(0x10u);
    if (command != 1u) {
        return 1u;
    }
    if (value != 0xFFFFu) {
        return 0xFFFFu;
    }
    const u32 low = g_static_objects_low;
    const u32 high = g_static_objects_high;
    const u32 next_low = low + 1u;
    const u32 next_high = (next_low < low ? 1u : 0u) + high;
    g_static_objects_low = next_low;
    g_static_objects_high = next_high;
    if (next_low == 1u && next_high == 0u) {
        const Ptr<s8> guard = pointer_cast<s8>(&g_pool_state_is_ready);
        if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            const Ptr<Object_088BA30C_block> block = pointer_cast<Object_088BA30C_block>(&g_pool_state);
            const u32 table = &g_pool_list_sentinel;
            block->f18 = 0x1001u;
            block->fC = table;
            block->f10 = 0u;
            block->f4 = 0u;
            block->f8 = 0u;
            block->f14 = table;
            block->f1C = 0u;
            block->f20 = 0u;
            block->f24 = 0u;
            block->f0 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            libc_atexit(game, 0x088B8234u);
        }
    }
    const u32 low_again = g_static_init_low;
    const u32 high_again = g_static_init_high;
    const u32 next_low_again = low_again + 1u;
    const u32 next_high_again = (next_low_again < low_again ? 1u : 0u) + high_again;
    g_static_init_low = next_low_again;
    g_static_init_high = next_high_again;
    if (next_low_again == 1u && next_high_again == 0u) { frame.close(); return get_size_class_pools(game); }
    return 1u;
}

} // namespace gt::game
