// Structured rewrites of functions from 08BC3CE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC3CE8 {

using namespace gt::game::structured;

// Allocates 12 bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC54C8, +4 = a0, +8 = the word at a1. Returns the block (0 if none).
void func_08BD2EB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AF1060u, {0xCu});
    if (block != 0u) {
        const u32 value = word(rt, source);
        put(rt, block, 0x08CC54C8u);
        put(rt, block + 8u, value);
        put(rt, block + 4u, owner);
    }
}

// Allocates 12 bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC5500, +4 = a0, halfword +8 = the halfword at a1.
// Returns the block (0 if none).
void func_08BD32A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AF1060u, {0xCu});
    if (block != 0u) {
        const u32 value = u16_at(rt, source);
        put(rt, block, 0x08CC5500u);
        put16(rt, block + 8u, value);
        put(rt, block + 4u, owner);
    }
}

// Walks the list whose sentinel is the node at a0 + 0x98. Each node's string (word at +8, length at -0xC) is compared with the key
// string at *a1 over the shorter length; an equal string of equal length ends the walk. Returns the node reached (the sentinel if none).
void func_08BD5D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key_holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sentinel = self + 0x98u;
    u32 node = word(rt, self + 0x98u);
    if (node == sentinel) {
        give(ctx, node);
        return;
    }
    const u32 key = word(rt, key_holder);
    for (;;) {
        const u32 value = word(rt, node + 8u);
        const u32 value_length = word(rt, value - 0xCu);
        const u32 key_length = word(rt, key - 0xCu);
        put(rt, frame.at(0u), value_length);
        put(rt, frame.at(4u), key_length);
        const u32 shortest = key_length < value_length ? key_length : value_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {value, key, shortest});
        const u32 next = word(rt, node);
        if (compared != 0u || value_length != key_length) {
            node = next;
            if (node != sentinel) continue;
        }
        give(ctx, node);
        return;
    }
}

} // namespace st_08BC3CE8
} // namespace gt::game

GT_DECOMP(0x08BD2EB4u, gt::game::st_08BC3CE8::func_08BD2EB4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD32A8u, gt::game::st_08BC3CE8::func_08BD32A8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD5D54u, gt::game::st_08BC3CE8::func_08BD5D54, gt::ReturnKind::Word);
