// Structured rewrites of functions from 08AEF9CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEF9CC {

using namespace gt::game::structured;

// (index, column of the table): asks 0x08AEF8E4 for a row/column pair; on success returns the signed halfword of the
// table at 0x08D41AD0 (rows of 32, entries of 4 columns) as a float scaled by the float at 0x08CB615C, else 0.0.
void func_08AEF9CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 found = call(rt, ctx, 0x08AEF8E4u, {index, frame.at(0u), frame.at(4u)});
    const u32 row = word(rt, frame.at(0u));
    if (found == 0u) {
        give(ctx, row);
        give_float(ctx, 0.0f);
        return;
    }
    const u32 column = word(rt, frame.at(4u));
    const u32 offset = (((row << 5) + column) * 4u + table) * 2u;
    const float converted = static_cast<float>(s16_at(rt, 0x08D41AD0u + offset + 0xA4u));
    give(ctx, 0x08CB0000u);
    give_float(ctx, converted * float_at(rt, 0x08CB615Cu));
}

// (index, kind, buffer, flags): takes a free 64-byte slot from the pool at 0x08D41AD0 under its semaphore, allocates a
// buffer with 0x08AD84B4 when none is given, initialises the slot and links it at the front of the list at 0x08D42018;
// returns the slot's id (+8) or -1 on failure (logging when the flag at 0x08CDFB3C has bit 0).
void func_08AF0508(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D41AD0u;
    constexpr u32 kHead = 0x08D42018u;
    constexpr u32 kLogFlag = 0x08CDFB3Cu;
    const u32 index = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    u32 buffer = argument(ctx, 2);
    u32 flags = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    auto log = [&](u32 line, u32 text, u32 detail) {
        if ((word(rt, kLogFlag) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, text, detail});
        }
    };
    auto fail = [&]() {
        call(rt, ctx, 0x08AD85C8u, {0u});
        call(rt, ctx, 0x08C7AA08u, {word(rt, kPool + 0x538u), 1u});
        give(ctx, 0xFFFFFFFFu);
    };
    if (kind - 1u >= 2u) {
        log(0x1094u, 0x08C92688u, kind);
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08C7AA20u, {word(rt, kPool + 0x538u), 1u, 0u});
    u32 entry;
    if (static_cast<s32>(index) < 0) {
        const u32 fallback = word(rt, kPool + 0x55Cu);
        entry = static_cast<s32>(word(rt, fallback + 8u)) < 0 ? 0u : fallback;
        if (entry == 0u) {
            log(0x10A2u, 0x08C92678u, 0u);
            fail();
            return;
        }
    } else {
        if (!(static_cast<s32>(index) < static_cast<s32>(word(rt, kPool + 0x544u)))) {
            log(0x10B8u, 0x08C92658u, index);
            fail();
            return;
        }
        entry = word(rt, kPool + 0x540u) + (index << 6);
        if ((word(rt, entry + 0xCu) & 1u) != 0u) {
            log(0x10AFu, 0x08C92638u, index);
            fail();
            return;
        }
    }
    if (buffer == 0u) {
        buffer = call(rt, ctx, 0x08AD84B4u, {flags, 1u});
        if (buffer == 0u) {
            log(0x10C2u, 0x08C92618u, flags);
            fail();
            return;
        }
    }
    const u32 first = word(rt, entry);
    flags &= ~3u;
    put(rt, entry + 0x24u, 0u);
    put(rt, entry + 0x30u, 0u);
    put(rt, entry + 0x34u, 0u);
    put(rt, entry + 0x38u, 0u);
    put(rt, entry + 0xCu, 1u);
    put8(rt, entry + 0x10u, kind);
    put16(rt, entry + 0x16u, 0x1000u);
    put(rt, entry + 0x1Cu, buffer);
    put(rt, entry + 0x20u, flags);
    put16(rt, entry + 0x14u, 0x1000u);
    put(rt, entry + 0x28u, 0u);
    put(rt, entry + 0x2Cu, 0u);
    put8(rt, entry + 0x11u, 0u);
    put(rt, entry + 0x3Cu, 0u);
    if (first != entry) {
        put(rt, first + 4u, word(rt, entry + 4u));
        const u32 previous = word(rt, entry + 4u);
        put(rt, entry + 4u, entry);
        put(rt, previous, first);
        put(rt, entry, entry);
    }
    const u32 head = word(rt, kHead);
    put(rt, entry + 4u, kHead);
    put(rt, head + 4u, entry);
    const u32 anchor = word(rt, entry + 4u);
    put(rt, entry, head);
    put(rt, anchor, entry);
    call(rt, ctx, 0x08C7AA08u, {word(rt, kHead - 0x10u), 1u});
    give(ctx, word(rt, entry + 8u));
}

// (this): stores the vtable 0x08CD7000 at +0, allocates and zeroes a 0x330-byte state block at 0x08B62344 (stored at +4),
// then stores the lazily initialised singleton 0x08D77278 (guard 0x08D77270, first use sets 0x08CD7018) at +8.
void func_08AF1FC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 0xCu}});
    put(rt, self, 0x08CD7000u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x330u});
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, 0u);
    put(rt, block + 0xCu, 0u);
    put(rt, block + 0x10u, 0u);
    put(rt, block + 0x14u, 0u);
    for (u32 index = 0u; index < 0x20u; ++index) {
        put(rt, block + 0x18u + 0x14u * index, 0u);
        put(rt, block + 0x1Cu + 0x14u * index, 0u);
        put(rt, block + 0x20u + 0x14u * index, 0u);
    }
    put(rt, block + 0x2ACu, 0xFFFFFFFFu);
    put8(rt, block + 0x313u, 1u);
    put(rt, block + 0x320u, 0x08CB4AA8u);
    put(rt, block + 0x298u, 0u);
    put(rt, block + 0x29Cu, 0u);
    put(rt, block + 0x2A0u, 0u);
    put(rt, block + 0x2A4u, 0u);
    put(rt, block + 0x2A8u, 0u);
    put(rt, block + 0x2B0u, 0u);
    put(rt, block + 0x2B4u, 0u);
    put(rt, block + 0x2B8u, 0u);
    put(rt, block + 0x2BCu, 0u);
    put8(rt, block + 0x310u, 0u);
    put8(rt, block + 0x311u, 1u);
    put8(rt, block + 0x312u, 1u);
    put(rt, block + 0x31Cu, 0u);
    put(rt, block + 0x318u, 0u);
    put(rt, block + 0x314u, 0u);
    put(rt, self + 4u, block);
    constexpr u32 kGuard = 0x08D77270u;
    constexpr u32 kObject = 0x08D77278u;
    if (s8_at(rt, kGuard) == 0 && call(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
        put(rt, kObject, 0x08CD7018u);
        give(ctx, 0x08CD7018u);
        call(rt, ctx, 0x08B64494u, {kGuard});
    } else {
        give(ctx, 0x08D70000u);
    }
    put(rt, self + 8u, kObject);
}

} // namespace st_08AEF9CC
} // namespace gt::game

GT_DECOMP(0x08AEF9CCu, gt::game::st_08AEF9CC::func_08AEF9CC, gt::ReturnKind::Float);
GT_DECOMP(0x08AF0508u, gt::game::st_08AEF9CC::func_08AF0508, gt::ReturnKind::Word);
GT_DECOMP(0x08AF1FC0u, gt::game::st_08AEF9CC::func_08AF1FC0, gt::ReturnKind::Word);
