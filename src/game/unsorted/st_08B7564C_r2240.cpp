// Structured rewrites of functions from 08B7564C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7564C_r2240 {

using namespace gt::game::structured;

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8; otherwise 0x08B77B04(target).
void func_08B7564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x9F0u);
    u32 mode;
    for (;;) {
        const u32 failed = call(rt, ctx, 0x08B7394Cu, {target, frame.at(0u)});
        mode = word(rt, target + 0x4D0u) != word(rt, source + 0x10u) ? 0u : 4u;
        if (failed != 0u) {
            give(ctx, 2u);
            return;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(rt, ctx, callback,
                                            {1u, mode | 2u, word(rt, source), word(rt, source + 4u), source, target});
            if (answer != 7u) {
                give(ctx, 2u);
                return;
            }
            if (answer != 8u) {
                give(ctx, 2u);
                return;
            }
        }
        if (mode != 0u) break;
        call(rt, ctx, 0x08B75204u, {target, frame.at(0u)});
    }
    call(rt, ctx, 0x08B77B04u, {target});
}

// Walks the list at reent+0x148 (reent from 0x08B79E68): each block has a count at +4, handlers at +8+4i, their argument
// words at +0x88+4i and a bitmask at +0x108. Handlers run from last to first, with (status, word) when their bit is set,
// else with no argument of their own. Then 0x08B77654(status), and on into 0x08B77E28 should that return.
void func_08B77D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 status = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 reent = call(rt, ctx, 0x08B79E68u);
    for (u32 block = word(rt, reent + 0x148u); block != 0u; block = word(rt, block)) {
        const s32 count = signed_of(word(rt, block + 4u));
        const s32 last = count - 1;
        if (last < 0) continue;
        const u32 arguments = block + 0x88u;
        u32 slot = block + 8u + static_cast<u32>(last) * 4u;
        u32 argument_slot = arguments + static_cast<u32>(last) * 4u;
        u32 bit = 1u << (static_cast<u32>(last) & 31u);
        for (s32 done = 0; done != count; ++done) {
            const u32 handler = word(rt, slot);
            if ((word(rt, arguments + 0x80u) & bit) != 0u) {
                call_pointer(rt, ctx, handler, {status, word(rt, argument_slot)});
            } else {
                call_pointer(rt, ctx, handler);
            }
            bit >>= 1;
            slot -= 4u;
            argument_slot -= 4u;
        }
    }
    call(rt, ctx, 0x08B77654u, {status});
    call(rt, ctx, 0x08B77E28u);
}

} // namespace st_08B7564C_r2240
} // namespace gt::game

GT_DECOMP(0x08B7564Cu, gt::game::st_08B7564C_r2240::func_08B7564C, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B7564C_r2240::func_08B77D5C, gt::ReturnKind::Void);
