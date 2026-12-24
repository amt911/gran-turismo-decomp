// Structured rewrites of functions from 08B9C078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B9C078 {

using namespace gt::game::structured;

// Allocates a 0x400-byte object (0x08B62344) with vtable 0x08CBFF58 and copies the 0x3FC bytes at `source` (a2) to
// its +4; stores it at *slot (a1) and, when an old object was there, tail-calls its vtable +4 with it.
void func_08B9C078(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x400u});
    put(rt, block, 0x08CBFF58u);
    const u32 copy = block + 4u;
    for (u32 offset = 0u; offset < 0x3F0u; offset += 16u) {
        put(rt, copy + offset, word(rt, source + offset));
        put(rt, copy + offset + 4u, word(rt, source + offset + 4u));
        put(rt, copy + offset + 8u, word(rt, source + offset + 8u));
        put(rt, copy + offset + 0xCu, word(rt, source + offset + 0xCu));
    }
    const u32 tail = word(rt, source + 0x3F4u);
    const u32 end = word(rt, source + 0x3F8u);
    const u32 head = word(rt, source + 0x3F0u);
    put(rt, copy + 0x3F4u, tail);
    put(rt, copy + 0x3F8u, end);
    put(rt, copy + 0x3F0u, head);
    give(ctx, end);  // the last load of v0 before the slot is tested
    const u32 old = word(rt, slot);
    put(rt, slot, block);
    if (old != 0u) {
        const u32 table = word(rt, old);
        tail_call(ctx, word(rt, table + 4u), {old});
    }
}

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

GT_DECOMP(0x08B9C078u, gt::game::st_08B9C078::func_08B9C078, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5EECu, gt::game::st_08B9C078::func_08BA5EEC, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7D2Cu, gt::game::st_08B9C078::func_08BA7D2C, gt::ReturnKind::Word);
GT_DECOMP(0x08BADF04u, gt::game::st_08B9C078::func_08BADF04, gt::ReturnKind::Word);
