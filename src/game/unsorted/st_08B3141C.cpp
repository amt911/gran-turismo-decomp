// Structured rewrites of functions from 08B3141C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3141C {

using namespace gt::game::structured;

// Calls 0x08C7A930(0x08CB549C, 1, a0, 0) and returns its result clamped to at least 0.
void func_08B318E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08C7A930u, {0x08CB549Cu, 1u, value, 0u});
    give(ctx, signed_of(result) < 0 ? 0u : result);
}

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

GT_DECOMP(0x08B318E4u, gt::game::st_08B3141C::func_08B318E4, gt::ReturnKind::Word);
