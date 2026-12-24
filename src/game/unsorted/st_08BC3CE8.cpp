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

} // namespace st_08BC3CE8
} // namespace gt::game

GT_DECOMP(0x08BD2EB4u, gt::game::st_08BC3CE8::func_08BD2EB4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD32A8u, gt::game::st_08BC3CE8::func_08BD32A8, gt::ReturnKind::Word);
