// Structured rewrites of functions from 08B9C078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B9C078 {

using namespace gt::game::structured;

// Returns the cached word at self+0x94; when it is zero, tail-calls the virtual method at slot +0x20 of self.
void func_08BA5EEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 cached = word(rt, self + 0x94u);
    if (cached != 0u) {
        give(ctx, cached);
        return;
    }
    const u32 table = word(rt, self);
    const u32 target = word(rt, table + 0x20u);
    give(ctx, target);
    tail_call(ctx, target, {});
}

// Erases [a1, a2) from the pair vector a0 (end pointer at +4): assigns the following pairs down, destroys the leftover ones
// with 0x08BA7C74 and moves the end back. Returns a1.
void func_08BA7D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 from = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame, {{30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {17u, 0x24u}, {31u, 0x44u},
                                       {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    u32 destination = position;
    const s32 count = signed_of(word(rt, vector + 4u) - from) >> 3;
    put(rt, frame.at(0x10u), from);
    if (count > 0) {
        u32 source = from;
        for (s32 index = 0; index != count; ++index, source += 8u, destination += 8u) {
            put(rt, destination, word(rt, source));
            const u32 previous = word(rt, destination + 4u);
            const u32 block = word(rt, source + 4u);
            if (block == previous) continue;
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, destination + 4u));
            put(rt, destination + 4u, block);
        }
    }
    call(rt, ctx, 0x08BA7C74u, {destination, word(rt, vector + 4u), frame.at(0u)});
    const u32 removed = (word(rt, frame.at(0x10u)) - position) & ~7u;
    put(rt, vector + 4u, word(rt, vector + 4u) - removed);
    give(ctx, position);
}

// Tail call to the virtual method at slot 0x80 of the object at *self with argument 1.
void func_08BADF04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self);
    const u32 target = word(rt, object + 0x80u);
    give(ctx, object);
    tail_call(ctx, target, {self, 1u});
}

} // namespace st_08B9C078
} // namespace gt::game

GT_DECOMP(0x08BA5EECu, gt::game::st_08B9C078::func_08BA5EEC, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7D2Cu, gt::game::st_08B9C078::func_08BA7D2C, gt::ReturnKind::Word);
GT_DECOMP(0x08BADF04u, gt::game::st_08B9C078::func_08BADF04, gt::ReturnKind::Word);
