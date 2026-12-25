// Structured rewrites of functions from 08AC4B78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC4B78 {

using namespace gt::game::structured;

// Tail-calls the virtual slot +0x2C of the object at a0 with (object, a1, low byte of a2, 0) and f14 = 0.0; v0 keeps the table.
void func_08AC6C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x2Cu);
    give(ctx, table);
    tail_call(ctx, target, {object, argument(ctx, 1), argument(ctx, 2) & 0xFFu, 0u}, {float_argument(ctx, 0), float_argument(ctx, 1), 0.0f});
}

// Walks from the node at self+4 while its +8 word is non-negative, calling 0x08AE6DCC on it; v0 = 1 when the loop ends.
void func_08AE6E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    for (;;) {
        const u32 node = word(rt, self + 0x4u);
        if (static_cast<s32>(word(rt, node + 0x8u)) < 0) break;
        call(rt, ctx, 0x08AE6DCCu, {node});
    }
    give(ctx, 1u);
}

// (object): tail-jumps to the virtual method at slot +8 of the object's vtable, with the same argument; v0 keeps the table.
void func_08AF26B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 8u);
    give(ctx, table);
    tail_call(ctx, target, {object});
}

} // namespace st_08AC4B78
} // namespace gt::game

GT_DECOMP(0x08AC6C48u, gt::game::st_08AC4B78::func_08AC6C48, gt::ReturnKind::Word);
GT_DECOMP(0x08AE6E4Cu, gt::game::st_08AC4B78::func_08AE6E4C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF26B0u, gt::game::st_08AC4B78::func_08AF26B0, gt::ReturnKind::Word);
