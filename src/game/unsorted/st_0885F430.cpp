// Structured rewrites of functions from 0885F430 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885F430 {

using namespace gt::game::structured;

// Passes two members of the object (argument 0) as arguments 2 and 0 to 0x0890F1C0.
void func_0885F430(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    tail_call(ctx, 0x0890F1C0u, {self + 0x4518u, argument(ctx, 1), self + 0x4508u});
}

// Sets two flag bytes on the object reached through *self and its +0x5AC member; leaves *self in v0.
void func_0885F444(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put8(rt, word(rt, self) + 0x5AAu, 1u);
    const u32 owner = word(rt, self);
    put8(rt, word(rt, owner + 0x5ACu) + 0x5C0u, 1u);
    give(ctx, owner);
}

// Calls 0x0885FAA4(*self, a1, -1); returns its result.
void func_0885FC2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0885FAA4u, {word(rt, self), argument(ctx, 1), 0xFFFFFFFFu});
}

// Calls 0x08860C80(*self, index, value, -1); returns its result.
void func_08860FD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08860C80u, {word(rt, self), argument(ctx, 1), argument(ctx, 2), 0xFFFFFFFFu});
}

// When index (a1) is not negative: looks up the car in the owner's table, deep-copies it into `source` (a2) when both
// are set, then tail-calls 0x088D7D04(table, index). Returns a2 untouched when index is negative.
void func_08861C2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    if (signed_of(index) < 0) return;
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x088DCD28u, {word(rt, word(rt, self) + 0x5ACu), index});
    if (found != 0u && source != 0u) call(rt, ctx, guest::deep_copy, {source, found + 8u});
    const u32 table = word(rt, word(rt, self) + 0x5ACu);
    tail_call(ctx, 0x088D7D04u, {table, index});
}

// Sets byte +0x5C0 of the owner's +0x5AC member to 1; returns the owner.
void func_088622B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, argument(ctx, 0));
    put8(rt, word(rt, owner + 0x5ACu) + 0x5C0u, 1u);
    give(ctx, owner);
}

// Forwards to 0x08864B60 with the object's fields +0x74 and +0x84 as arguments 2 and 3.
void func_08865D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    tail_call(ctx, 0x08864B60u, {self, argument(ctx, 1), word(rt, self + 0x74u), word(rt, self + 0x84u)});
}

// Tail-calls 0x088664B4(1, 0xFFFF).
void func_088664F8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088664B4u, {1u, 0xFFFFu});
}

// Tail-calls 0x088664B4(0, 0xFFFF).
void func_08866504(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088664B4u, {0u, 0xFFFFu});
}

// mode 1 sets f0 = 1.0 and v0 = 0xFFFF, and for which 0xFFFF clears the slot at 0x08CE2E0C and the block at 0x08CE2DF4
// (with 1.0 at +8, +0xC, +0x10); mode 0 with which 0xFFFF calls 0x08B59ADC(slot) and clears the slot. v0 = 0xFFFF else.
void func_088669F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 which = argument(ctx, 1);
    constexpr u32 kSlot = 0x08CE2E0Cu;
    constexpr u32 kBlock = 0x08CE2DF4u;
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0xFFFFu);
    if (mode == 1u) {
        const float one = 1.0f;
        give_float(ctx, one);
        if (which == 0xFFFFu) {
            put(rt, kSlot + 4u, 0u);
            put_float(rt, kBlock + 0x10u, one);
            put(rt, kBlock + 0x14u, 0u);
            put(rt, kSlot, 0u);
            put(rt, kBlock, 0u);
            put(rt, kBlock + 4u, 0u);
            put_float(rt, kBlock + 8u, one);
            put_float(rt, kBlock + 0xCu, one);
        }
    } else if (mode == 0u) {
        if (which == 0xFFFFu) {
            call(rt, ctx, 0x08B59ADCu, {word(rt, kSlot)});
            put(rt, kSlot + 4u, 0u);
            put(rt, kSlot, 0u);
            give(ctx, kSlot);
        }
    }
}

// Tail-calls 0x088669F8(1, 0xFFFF).
void func_08866A84(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088669F8u, {1u, 0xFFFFu});
}

} // namespace st_0885F430
} // namespace gt::game

GT_DECOMP(0x0885F430u, gt::game::st_0885F430::func_0885F430, gt::ReturnKind::Word);
GT_DECOMP(0x0885F444u, gt::game::st_0885F430::func_0885F444, gt::ReturnKind::Word);
GT_DECOMP(0x0885FC2Cu, gt::game::st_0885F430::func_0885FC2C, gt::ReturnKind::Word);
GT_DECOMP(0x08860FD8u, gt::game::st_0885F430::func_08860FD8, gt::ReturnKind::Word);
GT_DECOMP(0x08861C2Cu, gt::game::st_0885F430::func_08861C2C, gt::ReturnKind::Word);
GT_DECOMP(0x088622B8u, gt::game::st_0885F430::func_088622B8, gt::ReturnKind::Word);
GT_DECOMP(0x08865D10u, gt::game::st_0885F430::func_08865D10, gt::ReturnKind::Word);
GT_DECOMP(0x088664F8u, gt::game::st_0885F430::func_088664F8, gt::ReturnKind::Word);
GT_DECOMP(0x08866504u, gt::game::st_0885F430::func_08866504, gt::ReturnKind::Word);
GT_DECOMP(0x088669F8u, gt::game::st_0885F430::func_088669F8, gt::ReturnKind::Word);
GT_DECOMP(0x08866A84u, gt::game::st_0885F430::func_08866A84, gt::ReturnKind::Word);
