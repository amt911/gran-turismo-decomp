// Structured rewrites of functions from 08991C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0899.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08991C28 {

using namespace gt::game::structured;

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

} // namespace st_08991C28
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08991C28;

// Tail call to 0x08991BD8 with a0 = 1 and a1 = 0xFFFF (a small wrapper setting two fixed arguments).
GT_FUNCTION(0x08991C28u, func_08991C28, Word, (Game &game)) {
    return func_08991BD8(game, 1u, 0xFFFFu);
}

// Tail call to 0x089921F0 with a0 loaded from the global at 0x08CF43AC (v0 is left holding 0x08CF0000).
GT_FUNCTION(0x089922D0u, func_089922D0, Word, (Game &game)) {
    return func_089921F0(game, word(game, 0x08CF43ACu));
}

// Tail call to 0x0899268C with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x089926DCu, func_089926DC, Word, (Game &game)) {
    return func_0899268C(game, 1u, 0xFFFFu);
}

// Tail call to 0x08992E7C with a0 loaded from the global at 0x08CF43C8.
GT_FUNCTION(0x08992F5Cu, func_08992F5C, Word, (Game &game)) {
    return func_08992E7C(game, word(game, 0x08CF43C8u));
}

// Tail call to 0x08993304 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08993468u, func_08993468, Word, (Game &game)) {
    return func_08993304(game, 1u, 0xFFFFu);
}

// Tail call to 0x08993304 with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08993474u, func_08993474, Word, (Game &game)) {
    return func_08993304(game, 0u, 0xFFFFu);
}

// Tail call to 0x08993FCC with a0 loaded from the global at 0x08CF43F4.
GT_FUNCTION(0x089940B0u, func_089940B0, Word, (Game &game)) {
    return func_08993FCC(game, word(game, 0x08CF43F4u));
}

// Tail call to 0x089944CC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x0899455Cu, func_0899455C, Word, (Game &game)) {
    return func_089944CC(game, 1u, 0xFFFFu);
}

// Tail call to 0x089944CC with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08994568u, func_08994568, Word, (Game &game)) {
    return func_089944CC(game, 0u, 0xFFFFu);
}

} // namespace gt::game

GT_DECOMP(0x0899261Cu, gt::game::st_08991C28::func_0899261C, gt::ReturnKind::Word);
