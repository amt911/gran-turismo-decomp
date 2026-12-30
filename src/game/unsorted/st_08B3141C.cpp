// Structured rewrites of functions from 08B3141C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3141C {

using namespace gt::game::structured;

// Swaps the shared-pointer handle at `slot` with the held handle at `held_at`: releases the old held handle, takes the
// new one over and retains it, then releases the temporary handle at `slot`.
static void swap_handle_r182(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 held_at) {
    release_block(rt, ctx, word(rt, held_at));
    const u32 next = word(rt, slot);
    if (next != 0u) {
        put(rt, held_at, next);
        count_up(rt, ctx, next + 4u);
    }
    release_block(rt, ctx, slot);
}

} // namespace st_08B3141C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B3141C;

// Calls platform::alloc_memory_block(0x08CB549C, 1, a0, 0) and returns its result clamped to at least 0.
GT_FUNCTION(0x08B318E4u, allocate_memory_block_2, Word, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    const u32 result = platform::alloc_memory_block(game, text_08CB549C, 1u, value, 0u);
    return signed_of(result) < 0 ? 0u : result;
}

} // namespace gt::game
