// Structured rewrites of functions from 08B7564C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7564C {

using namespace gt::game::structured;

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8.
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x9F0u);
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        const u32 current = word(rt, target + 0x4D0u);
        const u32 mode = current != word(rt, source + 0x10u) ? 4u : 0u;
        if (failed != 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer == 7u) {
                give(ctx, answer);
                return;
            }
            if (answer != 8u) {
                give(ctx, 2u);
                return;
            }
        }
        if (mode != 0u) {
            call(rt, ctx, 0x08B77B04u, {target});
            return;
        }
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
}

} // namespace st_08B7564C
} // namespace gt::game

GT_DECOMP(0x08B7564Cu, gt::game::st_08B7564C::func_08B7564C, gt::ReturnKind::Word);
