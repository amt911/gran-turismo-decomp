// Structured rewrites of functions from 08B6D284 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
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
GT_FUNCTION(0x08B7B0CCu, refill_read_buffer, Word, (Game &game, Ptr<Object_08B6197C_1> fp)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const Ptr<Object_08B7B0CC_reent> reent = libc_reent(game);
    if (reent->f38 == 0u) {
        const Ptr<Object_08B35E30> again = libc_reent(game);
        initialize_standard_streams(game, again);
    }
    const u32 flags = fp->flags;
    fp->unread_count = 0u;
    if ((flags & 0x20u) != 0u) {
        return 0xFFFFFFFFu;
    }
    if ((flags & 0x4u) != 0u) {
        const Ptr<Object_08B789A4_base_release_ungetc> ungetc = fp->ungetc_pointer;
        if (ungetc != 0u) {
            if (ungetc != fp + 0x40u) {
                const u32 owner = libc_reent(game);
                func_08B354A4(game, owner, fp->ungetc_pointer);
            }
            const u32 saved_count = fp->saved_count;
            fp->ungetc_pointer = 0u;
            fp->unread_count = saved_count;
            if (saved_count != 0u) {
                fp->cursor = fp->saved_position;
                return 0u;
            }
        }
    } else {
        if ((flags & 0x10u) == 0u) {
            return 0xFFFFFFFFu;
        }
        if ((flags & 0x8u) != 0u) {
            if (flush_stream_2(game, fp) != 0u) {
                return 0xFFFFFFFFu;
            }
            const u32 now = fp->flags;
            fp->free_space = 0u;
            const u32 cleared = now & ~0x8u;
            fp->flags = cleared;
            fp->f18 = 0u;
            fp->flags = cleared | 0x4u;
        } else {
            fp->flags = flags | 0x4u;
        }
    }
    if (fp->buffer_start == 0u) allocate_stream_buffer(game, fp);
    if ((fp->flags & 0x3u) != 0u) {
        for_each_live_record(game, g_default_thread_data, 0x08B7B0A8u);
    }
    const Ptr<Object_08B7B3C0_1> base = fp->buffer_start;
    fp->cursor = base;
    const u32 hook = fp->hook;
    const u32 got = call_pointer(game, hook, {fp->handle, base, fp->capacity}).v0;
    fp->unread_count = got;
    u32 bits = static_cast<u32>(s16(fp->flags)) & ~0x2000u;
    fp->flags = bits;
    if (static_cast<s32>(got) > 0) {
        return 0u;
    }
    if (got != 0u) {
        bits |= 0x40u;
        fp->flags = bits;
        fp->unread_count = 0u;
    } else {
        bits |= 0x20u;
        fp->flags = bits;
    }
    return 0xFFFFFFFFu;
}

} // namespace gt::game
