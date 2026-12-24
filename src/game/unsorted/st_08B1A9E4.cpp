// Structured rewrites of functions from 08B1A9E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1A9E4 {

using namespace gt::game::structured;

// Shutdown walk: under the heap lock sets the shutdown flag 0x08D689E0, reads and sets the walked flag 0x08D68A2F,
// then unless the walk was already done calls the +8 hook of every entry in the list at 0x08D773DC with its +0xC
// argument, and finally tail-calls the finalizer at 0x08D68A28 when there is one. v0 ends as the finalizer address.
void func_08B1A9E4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kShutdownLock = 0x08D689E4u;
    constexpr u32 kShutdownFlag = 0x08D689E0u;
    constexpr u32 kWalkedFlag = 0x08D68A2Fu;
    constexpr u32 kShutdownList = 0x08D773DCu;
    constexpr u32 kFinalizer = 0x08D68A28u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {kShutdownLock});
    put8(rt, kShutdownFlag, 1u);
    const u32 walked = u8_at(rt, kWalkedFlag);
    call(rt, ctx, guest::heap_unlock, {kShutdownLock});
    put8(rt, kWalkedFlag, 1u);
    if (walked != 0u) {
        give(ctx, 0x08D70000u);
        return;
    }
    for (u32 node = word(rt, kShutdownList); node != 0u; node = word(rt, node)) {
        const u32 entry = word(rt, node + 4u);
        const u32 callback = word(rt, entry + 8u);
        if (callback != 0u) call_pointer(rt, ctx, callback, {word(rt, entry + 0xCu)});
    }
    const u32 finalizer = word(rt, kFinalizer);
    if (finalizer != 0u) {
        tail_call(ctx, finalizer, {});
        give(ctx, 0x08D70000u);
        return;
    }
    give(ctx, 0x08D70000u);
}

// Initialises the 16-byte node at `node`: the rank at +4 is set to `rank`, the links/fields to -1 or 0.
void func_08B26C84(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = argument(ctx, 0);
    const u32 rank = argument(ctx, 1);
    put16(rt, node + 4u, rank);
    put16(rt, node + 0xAu, 0xFFFFu);
    put16(rt, node + 0xEu, 0u);
    put(rt, node, 0u);
    put16(rt, node + 6u, 0xFFFFu);
    put16(rt, node + 8u, 0xFFFFu);
    put16(rt, node + 0xCu, 0u);
    give(ctx, 0xFFFFFFFFu);
}

// Clears the object: words +0x4, +0x8, +0xC and the 16 words from +0x10 to +0x4C, then +0x54 = -1 and +0x50 = 0.
// Returns -1.
void func_08B2C2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    for (u32 i = 0u; i < 16u; ++i) put(rt, self + 0x10u + 4u * i, 0u);
    put(rt, self + 0x54u, 0xFFFFFFFFu);
    put(rt, self + 0x50u, 0u);
    give(ctx, 0xFFFFFFFFu);
}

} // namespace st_08B1A9E4
} // namespace gt::game

GT_DECOMP(0x08B1A9E4u, gt::game::st_08B1A9E4::func_08B1A9E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B26C84u, gt::game::st_08B1A9E4::func_08B26C84, gt::ReturnKind::Word);
GT_DECOMP(0x08B2C2E0u, gt::game::st_08B1A9E4::func_08B2C2E0, gt::ReturnKind::Word);
