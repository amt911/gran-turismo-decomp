// Structured rewrites of functions from 08B62344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B62344_r3097 {

using namespace gt::game::structured;

namespace {

// The throw of operator new with the registers the original holds at that point (s0 the size, s1 the high half of the handler's
// address, v0 / v1 the exception and its table); gt::throw_call gives the unwinder the original's ra and leaves the frame in place.
static void throw_bad_alloc_r3097(GuestFrame &frame, AllegrexContext &ctx, u32 size, u32 exception) {
    ctx.gpr[16] = size;
    ctx.gpr[17] = 0x08D70000u;
    give_pair(ctx, exception, methods_08CDBE58);
    gt::throw_call(frame, ctx, 0x08B62498u, 0x08B623D0u, {exception, data_08CDBE34, 0x08B6240Cu});
}

} // namespace

// operator new(size): allocates at least one byte; while that fails, runs the installed new-handler (0x08D721B4) and retries.
// With no handler left it builds a 4-byte exception object and throws it.
void operator_new(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0) != 0u ? argument(ctx, 0) : 1u;
    GuestFrame frame(ctx, 0x10u);
    u32 exception = 0u;
    {
        // The unwinder reads these slots when the throw crosses this frame.
        const SavedAndReloaded callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x8u}, {17u, 0x4u}});
        VisibleRegisters registers(ctx);
        registers.set(0, size);
        u32 block = call(rt, ctx, guest::malloc, {size});
        registers.set(1, 0x08D70000u);
        while (block == 0u) {
            const u32 handler = word(rt, &g_new_handler);
            if (handler == 0u) break;
            call_pointer(rt, ctx, handler);
            block = call(rt, ctx, guest::malloc, {size});
        }
        if (block != 0u) return;
        exception = call(rt, ctx, 0x08B61E98u, {4u});
        put(rt, exception, methods_08CDBE58);
    }
    throw_bad_alloc_r3097(frame, ctx, size, exception);
}

} // namespace st_08B62344_r3097
} // namespace gt::game

GT_DECOMP(0x08B62344u, gt::game::st_08B62344_r3097::operator_new, gt::ReturnKind::Word);
