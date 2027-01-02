// Structured rewrites of functions from 08B62344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// The throw of operator new with the visible registers the original holds at that point (the size and the high half of the
// handler's address); leave_through gives the unwinder the original's ra and leaves the frame in place.
static void throw_bad_alloc_r3097(Game &game, Frame &frame, u32 size, u32 exception) {
    VisibleRegisters registers(game);
    registers.set(0, size);
    registers.set(1, 0x08D70000u);
    registers.leave_to_throw();
    leave_through(game, frame, throw_exception_address, 0x08B623D0u, {exception, data_08CDBE34, 0x08B6240Cu});
}

} // namespace

// operator new(size): allocates at least one byte; while that fails, runs the installed new-handler (0x08D721B4) and retries.
// With no handler left it builds a 4-byte exception object and throws it.
GT_FUNCTION(0x08B62344u, operator_new, Word, (Game &game, u32 a0)) {
    const u32 size = a0 != 0u ? a0 : 1u;
    Frame frame(game, 0x10u);
    u32 exception = 0u;
    {
        // The unwinder reads these slots when the throw crosses this frame.
        const SavedAndReloaded callers(game, frame, {{16u, 0x0u}, {31u, 0x8u}, {17u, 0x4u}});
        VisibleRegisters registers(game);
        registers.set(0, size);
        u32 block = call_address(game, guest::malloc, {size}).v0;
        registers.set(1, 0x08D70000u);
        while (block == 0u) {
            const u32 handler = word(game, &g_new_handler);
            if (handler == 0u) break;
            call_pointer(game, handler, {});
            block = call_address(game, guest::malloc, {size}).v0;
        }
        if (block != 0u) return block;
        exception = allocate_exception(game, 4u);
        put(game, exception, methods_08CDBE58);
    }
    throw_bad_alloc_r3097(game, frame, size, exception);
    return exception;
}

} // namespace gt::game
