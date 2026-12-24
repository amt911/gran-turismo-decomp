// Structured rewrites of functions from 08C73B34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C73B34 {

using namespace gt::game::structured;

// Loads the table word at +0 of a1 and the offset word 12 bytes before it, then tail-calls 0x08C73A98 with a1 = table, a3 = offset.
void func_08C73B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 1));
    const u32 offset = word(rt, table - 0xCu);
    tail_call(ctx, 0x08C73A98u, {argument(ctx, 0), table, argument(ctx, 2), offset});
}

// Loads the table word at +0 of a1 and the offset word 12 bytes before it, then tail-calls 0x08C73B40 with a1 = table, a3 = offset.
void func_08C73BF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 1));
    const u32 offset = word(rt, table - 0xCu);
    tail_call(ctx, 0x08C73B40u, {argument(ctx, 0), table, argument(ctx, 2), offset});
}

// Loads the table word at +0 of a1 and the offset word 12 bytes before it, then tail-calls 0x08C73C00 with a1 = table, a3 = offset.
void func_08C73C98(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 1));
    const u32 offset = word(rt, table - 0xCu);
    tail_call(ctx, 0x08C73C00u, {argument(ctx, 0), table, argument(ctx, 2), offset});
}

// Writes to *out (a0) the table pointer of a1 moved by the offset word 12 bytes before that table; returns out in v0 and the address in v1.
void func_08C73F4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 table = word(rt, argument(ctx, 1));
    const u32 offset = word(rt, table - 0xCu);
    const u32 moved = table + offset;
    put(rt, out, moved);
    give_pair(ctx, out, moved);
}

} // namespace st_08C73B34
} // namespace gt::game

GT_DECOMP(0x08C73B34u, gt::game::st_08C73B34::func_08C73B34, gt::ReturnKind::Word);
GT_DECOMP(0x08C73BF4u, gt::game::st_08C73B34::func_08C73BF4, gt::ReturnKind::Word);
GT_DECOMP(0x08C73C98u, gt::game::st_08C73B34::func_08C73C98, gt::ReturnKind::Word);
GT_DECOMP(0x08C73F4Cu, gt::game::st_08C73B34::func_08C73F4C, gt::ReturnKind::Word);
