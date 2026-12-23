// Structured rewrites of functions from 08B11988 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B11988 {

using namespace gt::game::structured;

// Resets the object at `self`: 0x08CD7CA8 vtable, then the sub-objects at +0x64, +0x58, +0x4C, +0x40 and (tail call) +0x14.
void func_08B11988(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kVtable = 0x08CD7CA8u;
    constexpr u32 kMemberVtable = 0x08CD7C98u;
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, kVtable);
        give(ctx, kVtable);
        call(rt, ctx, 0x08B10F7Cu, {self});
        call(rt, ctx, 0x08B28BE0u, {self + 0x64u});
        for (const u32 offset : {0x58u, 0x4Cu, 0x40u}) {
            put(rt, self + offset, kMemberVtable);
            call(rt, ctx, 0x08B1FD74u, {self + offset});
        }
    }
    tail_call(ctx, 0x08B28BE0u, {self + 0x14u});
}

// With phase (a0) 1 and priority (a1) 0xFFFF tail-calls 0x08B28DCC on 0x08D47840; with phase 0 and the same priority
// tail-calls 0x08B28DC4 on it. Otherwise returns 0xFFFF.
void func_08B154D4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B28DCCu, {0x08D47840u});
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08D47840u});
}

// Walks the chain of nodes from the first word of a0 (next link at +0x30), storing the running sum of each node's word at
// +0x14 into a0+4. A zero sum clears a0+8; else a0+8 takes the last node and a0+0xC..+0x18 the two words of its +0xC block.
void func_08B18D64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 node = word(rt, self);
    put(rt, self + 4u, 0u);
    u32 total = 0u;
    u32 block = 0u;
    for (;;) {
        block = node + 0xCu;
        total = total + word(rt, block + 8u);
        put(rt, self + 4u, total);
        const u32 next = word(rt, node + 0x30u);
        if (next == 0u) break;
        node = next;
    }
    if (total == 0u) {
        put(rt, self + 8u, 0u);
        give(ctx, 0u);
    } else {
        put(rt, self + 8u, node);
        const u32 first = word(rt, block);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0xCu, first);
        const u32 second = word(rt, block + 4u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, second);
        give(ctx, first);
    }
}

// Constructor: calls 0x08B22C04(self, arg), sets vtable 0x08CD94F8 at +0, 0x08C9376C at +8 and stores arg at +0xC.
void func_08B20D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B22C04u, {self, arg});
    put(rt, self + 8u, 0x08C9376Cu);
    put(rt, self, 0x08CD94F8u);
    put(rt, self + 0xCu, arg);
    give(ctx, 0x08C9376Cu);
}

// Constructor: calls 0x08B22C04(self, arg), sets vtable 0x08CD94F8 at +0, 0x08C9376C at +8 and stores arg at +0xC.
void func_08B213AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B22C04u, {self, arg});
    put(rt, self + 8u, 0x08C9376Cu);
    put(rt, self, 0x08CD94F8u);
    put(rt, self + 0xCu, arg);
    give(ctx, 0x08C9376Cu);
}

// strcmp(word(self), name (a1)); returns word(self + 4) on a match, else 0.
void func_08B218F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 compared = call(rt, ctx, guest::strcmp, {word(rt, self), name});
    give(ctx, compared == 0u ? word(rt, self + 4u) : 0u);
}

} // namespace st_08B11988
} // namespace gt::game

GT_DECOMP(0x08B11988u, gt::game::st_08B11988::func_08B11988, gt::ReturnKind::Word);
GT_DECOMP(0x08B154D4u, gt::game::st_08B11988::func_08B154D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B18D64u, gt::game::st_08B11988::func_08B18D64, gt::ReturnKind::Word);
GT_DECOMP(0x08B20D10u, gt::game::st_08B11988::func_08B20D10, gt::ReturnKind::Word);
GT_DECOMP(0x08B213ACu, gt::game::st_08B11988::func_08B213AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B218F0u, gt::game::st_08B11988::func_08B218F0, gt::ReturnKind::Word);
