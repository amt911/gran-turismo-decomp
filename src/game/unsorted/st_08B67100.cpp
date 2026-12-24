// Structured rewrites of functions from 08B67100 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B67100 {

using namespace gt::game::structured;

// Looks up a word of `object` by the high bits of a selector byte: 0x20 gives +4, 0x30 gives +8, 0x00/0x10/0x50 and 0xFF give 0;
// the other kinds call 0x08B77B04(kind, object) and read +8 from the object it returns in a1.
void func_08B75EDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0) & 0xFFu;
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (selector == 0xFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = selector & 0x70u;
    if (kind == 0x20u) {
        give(ctx, word(rt, object + 4u));
        return;
    }
    if (kind < 0x21u) {
        give(ctx, 0u);
        return;
    }
    if (kind == 0x30u) {
        give(ctx, word(rt, object + 8u));
        return;
    }
    if (kind == 0x50u) {
        give(ctx, 0u);
        return;
    }
    const GuestResult first = call_full(rt, ctx, 0x08B77B04u, {kind, object});
    if (kind == 0x10u) {
        give(ctx, 0u);
        return;
    }
    const GuestResult second = call_full(rt, ctx, 0x08B77B04u, {kind, first.a1});
    give(ctx, word(rt, second.a1 + 8u));
}

// Walks the list at reent+0x148 (from 0x08B79E68): each block has a count at +4 and count handlers at +8+4i with their argument
// words at +0x88+4i and a present bitmask at +0x108; handler i is called (status, word) when its bit (from the top) is set, else
// (status) alone, with v0 = index. Then calls 0x08B77654(status).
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
        s32 bit = 1 << (static_cast<u32>(index) & 31u);
        for (s32 done = 0; done != count;) {
            const u32 handler = word(rt, slot);
            if ((word(rt, arguments + 0x80u) & static_cast<u32>(bit)) != 0u) {
                (void)call(rt, ctx, handler, {status, word(rt, argument_slot)});
            } else {
                (void)call(rt, ctx, handler);
            }
            ++done;
            bit >>= 1;
            slot -= 4u;
            argument_slot -= 4u;
        }
    }
    (void)call(rt, ctx, 0x08B77654u, {status});
}

// Advances the 64-bit LCG state at self + 0xA8 (multiplier 0x5851F42D4C957F2D, +1) and returns the new high word with bit 31
// cleared; self comes from 0x08B796C4.
void func_08B7AD4C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B796C4u);
    const u32 self = call(rt, ctx, 0x08B796C4u);
    const u32 low = word(rt, self + 0xA8u);
    const u32 high = word(rt, self + 0xACu);
    const u64 product = static_cast<u64>(low) * 0x4C957F2Du;
    const u32 product_low = static_cast<u32>(product);
    const u32 product_high = static_cast<u32>(product >> 32);
    const u32 next_low = product_low + 1u;
    const u32 carry = next_low < product_low ? 1u : 0u;
    const u32 accumulated = product_high + low * 0x5851F42Du + high * 0x4C957F2Du;
    const u32 next_high = carry + accumulated;
    put(rt, self + 0xA8u, next_low);
    put(rt, self + 0xACu, next_high);
    call(rt, ctx, 0x08B796C4u, {next_low, next_high, carry, product_high, accumulated, 0x4C957F2Du, low, high});
    const u32 high_now = word(rt, given(ctx) + 0xACu);
    give(ctx, high_now & 0x7FFFFFFFu);
}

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
                const u32 owner = call(rt, ctx, 0x08B796C4u, {fp});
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

} // namespace st_08B67100
} // namespace gt::game

GT_DECOMP(0x08B75EDCu, gt::game::st_08B67100::func_08B75EDC, gt::ReturnKind::Word);
GT_DECOMP(0x08B77D5Cu, gt::game::st_08B67100::func_08B77D5C, gt::ReturnKind::Void);
GT_DECOMP(0x08B7AD4Cu, gt::game::st_08B67100::func_08B7AD4C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B0CCu, gt::game::st_08B67100::func_08B7B0CC, gt::ReturnKind::Word);
