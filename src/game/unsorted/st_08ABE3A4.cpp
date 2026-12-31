// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D40.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Decrements the global counter at 0x08D404D0; when it reaches zero, frees the pointer at 0x08D404CC and clears it.
GT_FUNCTION(0x08AD3B00u, release_shared_buffer, Void, (Game &game)) {
    const u32 count = g_shared_buffer_ref_count - 1u;
    g_shared_buffer_ref_count = count;
    if (count == 0u) {
        GT_FRAME(0x10u);
        const u32 pointer = g_global_record_table;
        gt_libc_free(game, pointer);
        g_global_record_table = 0u;
        return;  // v0 is the result of the free call
    }
}

} // namespace gt::game
