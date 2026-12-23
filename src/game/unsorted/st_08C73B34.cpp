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

// a0 = string data pointer, a1 = position, a2 = count, a3 = helper argument: returns 0 when 0x3FFFFFFC - (length - position)
// is not below count, else calls the length-error helper 0x08B5ADDC(a3).
void func_08C73EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    const u32 remaining = length - argument(ctx, 1);
    const bool too_long = 0x3FFFFFFCu - remaining < argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (too_long) {
        call(rt, ctx, 0x08B5ADDCu, {argument(ctx, 3)});
        return;
    }
    give(ctx, 0u);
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

// a0 = object: constructor — sets the vtable words at +0 and +0xAC, runs 0x08C786B4 on +8, installs the base table and its
// offset slot, zeroes +4, sets +0xAC to 0x08CDB088 and tail-calls 0x08B6543C on +0xAC.
void func_08C79828(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDC314u);
        put(rt, self + 0xACu, 0x08CDC328u);
        call(rt, ctx, 0x08C786B4u, {self + 8u});
        const u32 word_table = 0x08CDC2F8u;
        const u32 base = word(rt, word_table + 4u);
        const u32 second = word(rt, word_table + 8u);
        const u32 offset = word(rt, base - 0xCu);
        put(rt, self, base);
        const u32 second_slot = self + offset;
        put(rt, second_slot, second);
        put(rt, self + 4u, 0u);
        put(rt, self + 0xACu, 0x08CDB088u);
    }
    tail_call(ctx, 0x08B6543Cu, {self + 0xACu});
}

} // namespace st_08C73B34
} // namespace gt::game

GT_DECOMP(0x08C73B34u, gt::game::st_08C73B34::func_08C73B34, gt::ReturnKind::Word);
GT_DECOMP(0x08C73BF4u, gt::game::st_08C73B34::func_08C73BF4, gt::ReturnKind::Word);
GT_DECOMP(0x08C73C98u, gt::game::st_08C73B34::func_08C73C98, gt::ReturnKind::Word);
GT_DECOMP(0x08C73EFCu, gt::game::st_08C73B34::func_08C73EFC, gt::ReturnKind::Word);
GT_DECOMP(0x08C73F4Cu, gt::game::st_08C73B34::func_08C73F4C, gt::ReturnKind::Word);
GT_DECOMP(0x08C79828u, gt::game::st_08C73B34::func_08C79828, gt::ReturnKind::Word);
