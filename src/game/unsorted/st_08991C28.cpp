// Structured rewrites of functions from 08991C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08991C28 {

using namespace gt::game::structured;

// Tail call to 0x08991BD8 with a0 = 1 and a1 = 0xFFFF (a small wrapper setting two fixed arguments).
void func_08991C28(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08991BD8u, {1u, 0xFFFFu});
}

// Tail call to 0x089921F0 with a0 loaded from the global at 0x08CF43AC (v0 is left holding 0x08CF0000).
void func_089922D0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089921F0u, {word(rt, 0x08CF43ACu)});
}

// Calls 0x08A005C0(self, value); if value equals self->+0x120 it calls 0x0896A824(value, 1), 0x089663BC(self->+0x120, 1)
// and tail-calls 0x089662F8(self->+0x120, 1). self is a0, value is a1.
void func_0899261C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A005C0u, {});
    const u32 current = word(rt, self + 0x120u);
    if (value == current) {
        call(rt, ctx, 0x0896A824u, {value, 1u});
        call(rt, ctx, 0x089663BCu, {word(rt, self + 0x120u), 1u});
        tail_call(ctx, 0x089662F8u, {word(rt, self + 0x120u), 1u});
    }
    give(ctx, current);
}

// Tail call to 0x0899268C with a0 = 1 and a1 = 0xFFFF.
void func_089926DC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0899268Cu, {1u, 0xFFFFu});
}

// Tail call to 0x08992E7C with a0 loaded from the global at 0x08CF43C8.
void func_08992F5C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08992E7Cu, {word(rt, 0x08CF43C8u)});
}

// Tail call to 0x08993304 with a0 = 1 and a1 = 0xFFFF.
void func_08993468(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08993304u, {1u, 0xFFFFu});
}

// Tail call to 0x08993304 with a0 = 0 and a1 = 0xFFFF.
void func_08993474(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08993304u, {0u, 0xFFFFu});
}

// Tail call to 0x08993FCC with a0 loaded from the global at 0x08CF43F4.
void func_089940B0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08993FCCu, {word(rt, 0x08CF43F4u)});
}

// Tail call to 0x089944CC with a0 = 1 and a1 = 0xFFFF.
void func_0899455C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089944CCu, {1u, 0xFFFFu});
}

// Tail call to 0x089944CC with a0 = 0 and a1 = 0xFFFF.
void func_08994568(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089944CCu, {0u, 0xFFFFu});
}

} // namespace st_08991C28
} // namespace gt::game

GT_DECOMP(0x08991C28u, gt::game::st_08991C28::func_08991C28, gt::ReturnKind::Word);
GT_DECOMP(0x089922D0u, gt::game::st_08991C28::func_089922D0, gt::ReturnKind::Word);
GT_DECOMP(0x0899261Cu, gt::game::st_08991C28::func_0899261C, gt::ReturnKind::Word);
GT_DECOMP(0x089926DCu, gt::game::st_08991C28::func_089926DC, gt::ReturnKind::Word);
GT_DECOMP(0x08992F5Cu, gt::game::st_08991C28::func_08992F5C, gt::ReturnKind::Word);
GT_DECOMP(0x08993468u, gt::game::st_08991C28::func_08993468, gt::ReturnKind::Word);
GT_DECOMP(0x08993474u, gt::game::st_08991C28::func_08993474, gt::ReturnKind::Word);
GT_DECOMP(0x089940B0u, gt::game::st_08991C28::func_089940B0, gt::ReturnKind::Word);
GT_DECOMP(0x0899455Cu, gt::game::st_08991C28::func_0899455C, gt::ReturnKind::Word);
GT_DECOMP(0x08994568u, gt::game::st_08991C28::func_08994568, gt::ReturnKind::Word);
