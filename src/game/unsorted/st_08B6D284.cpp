// Structured rewrites of functions from 08B6D284 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// newlib __srefill(fp): ensures reent (0x08B796C4/0x08B78430), then refills the read buffer: EOF/not-readable flags give -1,
// a write stream is flushed (0x08B7807C) and switched to reading, a pending ungetc buffer is freed (0x08B354A4), the buffer is
// made (0x08B797F0) if missing, line/unbuffered streams flush the others (0x08B794F4) and the read hook (+0x20) fills it.
GT_FUNCTION(0x08B7B0CCu, func_08B7B0CC, Word, (Game &game, u32 fp)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 reent = func_08B796C4(game);
    if (word(game, reent + 0x38u) == 0u) {
        const u32 again = func_08B796C4(game);
        func_08B78430(game, again);
    }
    const u32 flags = u16_at(game, fp + 0xCu);
    put(game, fp + 0x4u, 0u);
    if ((flags & 0x20u) != 0u) {
        return 0xFFFFFFFFu;
    }
    if ((flags & 0x4u) != 0u) {
        const u32 ungetc = word(game, fp + 0x30u);
        if (ungetc != 0u) {
            if (ungetc != fp + 0x40u) {
                const u32 owner = func_08B796C4(game);
                func_08B354A4(game, owner, word(game, fp + 0x30u));
            }
            const u32 saved_count = word(game, fp + 0x3Cu);
            put(game, fp + 0x30u, 0u);
            put(game, fp + 0x4u, saved_count);
            if (saved_count != 0u) {
                put(game, fp + 0x0u, word(game, fp + 0x38u));
                return 0u;
            }
        }
    } else {
        if ((flags & 0x10u) == 0u) {
            return 0xFFFFFFFFu;
        }
        if ((flags & 0x8u) != 0u) {
            if (func_08B7807C(game, fp) != 0u) {
                return 0xFFFFFFFFu;
            }
            const u32 now = u16_at(game, fp + 0xCu);
            put(game, fp + 0x8u, 0u);
            const u32 cleared = now & ~0x8u;
            put16(game, fp + 0xCu, cleared);
            put(game, fp + 0x18u, 0u);
            put16(game, fp + 0xCu, cleared | 0x4u);
        } else {
            put16(game, fp + 0xCu, flags | 0x4u);
        }
    }
    if (word(game, fp + 0x10u) == 0u) func_08B797F0(game, fp);
    if ((u16_at(game, fp + 0xCu) & 0x3u) != 0u) {
        func_08B794F4(game, word(game, 0x08CE0E60u), 0x08B7B0A8u);
    }
    const u32 base = word(game, fp + 0x10u);
    put(game, fp + 0x0u, base);
    const u32 hook = word(game, fp + 0x20u);
    const u32 got = call_pointer(game, hook, {word(game, fp + 0x1Cu), base, word(game, fp + 0x14u)}).v0;
    put(game, fp + 0x4u, got);
    u32 bits = static_cast<u32>(s16_at(game, fp + 0xCu)) & ~0x2000u;
    put16(game, fp + 0xCu, bits);
    if (static_cast<s32>(got) > 0) {
        return 0u;
    }
    if (got != 0u) {
        bits |= 0x40u;
        put16(game, fp + 0xCu, bits);
        put(game, fp + 0x4u, 0u);
    } else {
        bits |= 0x20u;
        put16(game, fp + 0xCu, bits);
    }
    return 0xFFFFFFFFu;
}

} // namespace gt::game
