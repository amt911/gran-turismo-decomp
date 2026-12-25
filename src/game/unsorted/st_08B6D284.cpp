// Structured rewrites of functions from 08B6D284 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6D284 {

using namespace gt::game::structured;

// newlib __srefill(fp): ensures reent (0x08B796C4/0x08B78430), then refills the read buffer: EOF/not-readable flags give -1,
// a write stream is flushed (0x08B7807C) and switched to reading, a pending ungetc buffer is freed (0x08B354A4), the buffer is
// made (0x08B797F0) if missing, line/unbuffered streams flush the others (0x08B794F4) and the read hook (+0x20) fills it.
void func_08B7B0CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 fp = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 reent = call(rt, ctx, 0x08B796C4u);
    if (word(rt, reent + 0x38u) == 0u) {
        const u32 again = call(rt, ctx, 0x08B796C4u);
        call(rt, ctx, 0x08B78430u, {again});
    }
    const u32 flags = u16_at(rt, fp + 0xCu);
    put(rt, fp + 0x4u, 0u);
    if ((flags & 0x20u) != 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if ((flags & 0x4u) != 0u) {
        const u32 ungetc = word(rt, fp + 0x30u);
        if (ungetc != 0u) {
            if (ungetc != fp + 0x40u) {
                const u32 owner = call(rt, ctx, 0x08B796C4u);
                call(rt, ctx, 0x08B354A4u, {owner, word(rt, fp + 0x30u)});
            }
            const u32 saved_count = word(rt, fp + 0x3Cu);
            put(rt, fp + 0x30u, 0u);
            put(rt, fp + 0x4u, saved_count);
            if (saved_count != 0u) {
                put(rt, fp + 0x0u, word(rt, fp + 0x38u));
                give(ctx, 0u);
                return;
            }
        }
    } else {
        if ((flags & 0x10u) == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        if ((flags & 0x8u) != 0u) {
            if (call(rt, ctx, 0x08B7807Cu, {fp}) != 0u) {
                give(ctx, 0xFFFFFFFFu);
                return;
            }
            const u32 now = u16_at(rt, fp + 0xCu);
            put(rt, fp + 0x8u, 0u);
            const u32 cleared = now & ~0x8u;
            put16(rt, fp + 0xCu, cleared);
            put(rt, fp + 0x18u, 0u);
            put16(rt, fp + 0xCu, cleared | 0x4u);
        } else {
            put16(rt, fp + 0xCu, flags | 0x4u);
        }
    }
    if (word(rt, fp + 0x10u) == 0u) call(rt, ctx, 0x08B797F0u, {fp});
    if ((u16_at(rt, fp + 0xCu) & 0x3u) != 0u) {
        call(rt, ctx, 0x08B794F4u, {word(rt, 0x08CE0E60u), 0x08B7B0A8u});
    }
    const u32 base = word(rt, fp + 0x10u);
    put(rt, fp + 0x0u, base);
    const u32 hook = word(rt, fp + 0x20u);
    const u32 got = call_pointer(rt, ctx, hook, {word(rt, fp + 0x1Cu), base, word(rt, fp + 0x14u)});
    put(rt, fp + 0x4u, got);
    u32 bits = static_cast<u32>(s16_at(rt, fp + 0xCu)) & ~0x2000u;
    put16(rt, fp + 0xCu, bits);
    if (static_cast<s32>(got) > 0) {
        give(ctx, 0u);
        return;
    }
    if (got != 0u) {
        bits |= 0x40u;
        put16(rt, fp + 0xCu, bits);
        put(rt, fp + 0x4u, 0u);
    } else {
        bits |= 0x20u;
        put16(rt, fp + 0xCu, bits);
    }
    give(ctx, 0xFFFFFFFFu);
}

} // namespace st_08B6D284
} // namespace gt::game

GT_DECOMP(0x08B7B0CCu, gt::game::st_08B6D284::func_08B7B0CC, gt::ReturnKind::Word);
