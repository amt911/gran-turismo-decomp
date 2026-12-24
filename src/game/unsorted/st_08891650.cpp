// Structured rewrites of functions from 08891650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08891650 {

using namespace gt::game::structured;

// Moves the pending object at self+0xA4 into self+0 and its queued word into self+4 when pending is set; if the flag
// byte at self+0xAD is set, frees the new object and clears the flag; always clears self+0, self+4 and the bytes at
// self+0x10 and self+0x11. Returns the initial word at self+0 when it is null (and when the pending path is skipped).
void func_08891650(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, self);
    if (first == 0u) {
        give(ctx, first);
        return;
    }
    const u32 pending = word(rt, self + 0xA4u);
    if (pending != 0u) {
        const u32 queued = word(rt, self + 0xA8u);
        put(rt, self, pending);
        put(rt, self + 0xA4u, 0u);
        put(rt, self + 4u, queued);
        put(rt, self + 0xA8u, 0u);
    }
    const u32 flag = u8_at(rt, self + 0xADu);
    if (flag == 0u) {
        put8(rt, self + 0x10u, 0u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        put8(rt, self + 0x11u, 0u);
        give(ctx, flag);
        return;
    }
    call(rt, ctx, guest::free, {word(rt, self)});
    put8(rt, self + 0xADu, 0u);
    put8(rt, self + 0x10u, 0u);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put8(rt, self + 0x11u, 0u);
}

// Clears the words at self+0x30 and self+0x34, the byte at self+0x8448, the word at self+0x844C and the word at +0x41C
// of four slots 0x3E8 apart; returns self+0x10000 (v0 from the address computation).
void func_08893160(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = self + 0x10000u;
    put(rt, base - 0x7BB4u, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put8(rt, base - 0x7BB8u, 0u);
    u32 cursor = self;
    for (u32 count = 4u; count != 0u; --count) {
        put(rt, cursor + 0x41Cu, 0u);
        cursor += 0x3E8u;
    }
    give(ctx, base);
}

} // namespace st_08891650
} // namespace gt::game

GT_DECOMP(0x08891650u, gt::game::st_08891650::func_08891650, gt::ReturnKind::Word);
GT_DECOMP(0x08893160u, gt::game::st_08891650::func_08893160, gt::ReturnKind::Word);
