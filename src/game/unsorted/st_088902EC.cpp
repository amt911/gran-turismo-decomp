// Structured rewrites of functions from 088902EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088902EC {

using namespace gt::game::structured;

// Looks up a0, a1, a2 with 0x0888FEF0; when found, notifies 0x088A6DE4(a2, byte-reversed word at found+4). Returns 1 if found, else 0.
void func_088902EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x0888FEF0u, {argument(ctx, 0), argument(ctx, 1), third});
    if (found == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x088A6DE4u, {third, __builtin_bswap32(word(rt, found + 4u))});
    give(ctx, 1u);
}

// For the three pointers at a0+0x44, +0x48 and +0x4C: each non-null one is passed to 0x0888F3E0 and then 0x08B64654.
void func_08891014(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = word(rt, self + 0x44u + index * 4u);
        if (entry != 0u) {
            call(rt, ctx, 0x0888F3E0u, {entry});
            call(rt, ctx, 0x08B64654u, {entry});
        }
    }
}

// Tail-calls 0x08890288(a0+8, word at a0, word at a0+4).
void func_088910C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low = word(rt, self);
    const u32 high = word(rt, self + 4u);
    tail_call(ctx, 0x08890288u, {self + 8u, low, high});
}

// Returns 1 when the type byte at self+0x6C is not 1 or the word at self+0x50+4*self->[0x74] differs from 0x481907FF, else 0.
void func_08891290(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    if (u8_at(rt, self + 0x6Cu) != 1u) {
        give(ctx, 0u);
        return;
    }
    const u32 cell = word(rt, self + word(rt, self + 0x74u) * 4u + 0x50u);
    give(ctx, cell != 0x481907FFu ? 1u : 0u);
}

// Resets the fields of the object at a0 to their defaults.
void func_08891424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x54u, 0x481907FFu);
    put8(rt, self + 0x6Cu, 0u);
    put(rt, self + 0x50u, 0x481907FFu);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0x60u, 0u);
    put8(rt, self + 0x68u, 0u);
    put8(rt, self + 0x69u, 0u);
    give(ctx, 0x481907FFu);
}

// Tail-calls 0x08891BF8 with the object pointed to by a0.
void func_08891C54(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08891BF8u, {word(rt, argument(ctx, 0))});
}

// When 0x08891568 accepts the object, configures its sub-object at (*a0)+0x14 and tail-calls 0x08891984 on it.
void func_08891E08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 ok = call(rt, ctx, 0x08891568u, {self, argument(ctx, 1)});
    if (ok == 0u) return;
    const u32 object = word(rt, self);
    call(rt, ctx, 0x08891D60u, {object + 0x14u, 1u});
    call(rt, ctx, 0x08891D28u, {word(rt, self) + 0x14u, flag});
    tail_call(ctx, 0x08891984u, {word(rt, self) + 0x14u});
}

// Tail-calls 0x08892140 with the object pointed to by a0.
void func_088921D8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08892140u, {word(rt, argument(ctx, 0))});
}

} // namespace st_088902EC
} // namespace gt::game

GT_DECOMP(0x088902ECu, gt::game::st_088902EC::func_088902EC, gt::ReturnKind::Word);
GT_DECOMP(0x08891014u, gt::game::st_088902EC::func_08891014, gt::ReturnKind::Word);
GT_DECOMP(0x088910C0u, gt::game::st_088902EC::func_088910C0, gt::ReturnKind::Word);
GT_DECOMP(0x08891290u, gt::game::st_088902EC::func_08891290, gt::ReturnKind::Word);
GT_DECOMP(0x08891424u, gt::game::st_088902EC::func_08891424, gt::ReturnKind::Word);
GT_DECOMP(0x08891C54u, gt::game::st_088902EC::func_08891C54, gt::ReturnKind::Word);
GT_DECOMP(0x08891E08u, gt::game::st_088902EC::func_08891E08, gt::ReturnKind::Word);
GT_DECOMP(0x088921D8u, gt::game::st_088902EC::func_088921D8, gt::ReturnKind::Word);
