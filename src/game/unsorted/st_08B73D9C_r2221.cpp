// Structured rewrites of functions from 08B73D9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B73D9C_r2221 {

using namespace gt::game::structured;

// Copies each non-null, different field of the holder's block table (306 entries, sizes in the byte table 0x08D72BB4)
// into the scene's. a0 = scene, a1 = holder. If the holder's +0x74 is null, it is set up first (unless the kind byte is
// not 4, in which case 0x08B77B04 is called and 4 returned). Returns 0 if the scene's +0x74 is set, else
// *holder+0x74 - scene+0x4CC + holder+0x4E4.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    if (word(rt, holder + 0x74u) == 0u) {
        if (u8_at(rt, sizes + 0x1Du) != 4u) {
            call(rt, ctx, 0x08B77B04u, {word(rt, holder + 0x4CCu)});
            give(ctx, 4u);
            return;
        }
        put(rt, frame.at(0u), word(rt, holder + 0x4CCu));
        put(rt, holder + 0x74u, frame.at(0u));
    }
    u32 target = scene;
    u32 source = holder;
    for (u32 size = sizes; size != sizes_end; ++size) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, target);
        if (from != 0u && to != 0u && to != from) call(rt, ctx, guest::memcpy, {to, from, u8_at(rt, size)});
        target += 4u;
        source += 4u;
    }
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 field = word(rt, holder + 0x74u);
    if (u8_at(rt, sizes + 0x1Du) != 4u) {
        call(rt, ctx, 0x08B77B04u, {field});
        give(ctx, 4u);
        return;
    }
    give(ctx, word(rt, field) - word(rt, scene + 0x4CCu) + word(rt, holder + 0x4E4u));
}

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8.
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
            if (answer != 7u && answer != 8u) {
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
        s32 index = count - 1;
        if (index < 0) continue;
        const u32 arguments = block + 0x88u;
        u32 slot = block + 8u + static_cast<u32>(index) * 4u;
        u32 argument_slot = arguments + static_cast<u32>(index) * 4u;
        s32 bit = signed_of(1u << (static_cast<u32>(index) & 31u));
        for (s32 done = 0; done != count;) {
            const bool with_argument = (word(rt, arguments + 0x80u) & static_cast<u32>(bit)) != 0u;
            const u32 handler = word(rt, slot);
            ++done;
            if (with_argument) {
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

} // namespace st_08B73D9C_r2221
} // namespace gt::game

GT_DECOMP(0x08B73D9Cu, gt::game::st_08B73D9C_r2221::func_08B73D9C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7564Cu, gt::game::st_08B73D9C_r2221::func_08B7564C, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B73D9C_r2221::func_08B77D5C, gt::ReturnKind::Void);
