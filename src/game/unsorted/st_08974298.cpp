// Structured rewrites of functions from 08974298 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08974298 {

using namespace gt::game::structured;

// Hands the object held in the global at 0x08CF3F7C to 0x08974180.
void func_08974298(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08974180u, {word(rt, 0x08CF3F7Cu)});
}

// Calls 0x08974388 with 1 and 0xFFFF.
void func_0897454C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08974388u, {1u, 0xFFFFu});
}

// Copies the two floats at `source` to +0x20/+0x24 of every 0x30-byte row (table at object+0xA8); the row count is virtual +0x1C8. Returns 0.
void func_08974618(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    for (s32 index = 0; index < signed_of(call_virtual(rt, ctx, object, 0x1C8u, {object})); ++index) {
        const u32 row = word(rt, object + 0xA8u) + static_cast<u32>(index) * 0x30u;
        put_float(rt, row + 0x20u, float_at(rt, source));
        put_float(rt, row + 0x24u, float_at(rt, source + 4u));
    }
    give(ctx, 0u);
}

// Copies the two floats at `source` to +0x28/+0x2C of every 0x30-byte row (table at object+0xA8); the row count is virtual +0x1C8. Returns 0.
void func_08974698(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    for (s32 index = 0; index < signed_of(call_virtual(rt, ctx, object, 0x1C8u, {object})); ++index) {
        const u32 row = word(rt, object + 0xA8u) + static_cast<u32>(index) * 0x30u;
        put_float(rt, row + 0x28u, float_at(rt, source));
        put_float(rt, row + 0x2Cu, float_at(rt, source + 4u));
    }
    give(ctx, 0u);
}

// Passes the object to 0x089D7D14 unless the word at +0x14 of what 0x08BECDA4 returns is set.
void func_089751CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08BECDA4u, {object});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089D7D14u, {object});
}

// Hands the object held in the global at 0x08CF3FB8 to 0x089757A4.
void func_0897596C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089757A4u, {word(rt, 0x08CF3FB8u)});
}

// Calls 0x08976870 with 1 and 0xFFFF.
void func_089768C0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08976870u, {1u, 0xFFFFu});
}

// Hands the object held in the global at 0x08CF4028 to 0x08976BE4.
void func_08976CC4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08976BE4u, {word(rt, 0x08CF4028u)});
}

// Calls 0x08976D94 with 1 and 0xFFFF.
void func_08976DE4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08976D94u, {1u, 0xFFFFu});
}

// Hands the object held in the global at 0x08CF4044 to 0x08977108.
void func_089771E8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08977108u, {word(rt, 0x08CF4044u)});
}

// Returns float `column` of row `row` (0x58 bytes per row) of the table at object+0x94.
void func_089771F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 row = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    give_float(ctx, float_at(rt, object + row * 0x58u + column * 4u + 0x94u));
}

// Returns float `column` of row `row` (0x58 bytes per row) of the table at object+0xEC.
void func_08977290(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 row = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    give_float(ctx, float_at(rt, object + row * 0x58u + column * 4u + 0xECu));
}

} // namespace st_08974298
} // namespace gt::game

GT_DECOMP(0x08974298u, gt::game::st_08974298::func_08974298, gt::ReturnKind::Word);
GT_DECOMP(0x0897454Cu, gt::game::st_08974298::func_0897454C, gt::ReturnKind::Word);
GT_DECOMP(0x08974618u, gt::game::st_08974298::func_08974618, gt::ReturnKind::Word);
GT_DECOMP(0x08974698u, gt::game::st_08974298::func_08974698, gt::ReturnKind::Word);
GT_DECOMP(0x089751CCu, gt::game::st_08974298::func_089751CC, gt::ReturnKind::Word);
GT_DECOMP(0x0897596Cu, gt::game::st_08974298::func_0897596C, gt::ReturnKind::Word);
GT_DECOMP(0x089768C0u, gt::game::st_08974298::func_089768C0, gt::ReturnKind::Word);
GT_DECOMP(0x08976CC4u, gt::game::st_08974298::func_08976CC4, gt::ReturnKind::Word);
GT_DECOMP(0x08976DE4u, gt::game::st_08974298::func_08976DE4, gt::ReturnKind::Word);
GT_DECOMP(0x089771E8u, gt::game::st_08974298::func_089771E8, gt::ReturnKind::Word);
GT_DECOMP(0x089771F4u, gt::game::st_08974298::func_089771F4, gt::ReturnKind::Float);
GT_DECOMP(0x08977290u, gt::game::st_08974298::func_08977290, gt::ReturnKind::Float);
