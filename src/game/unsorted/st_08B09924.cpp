// Structured rewrites of functions from 08B09924 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B09924 {

using namespace gt::game::structured;

// Tail-calls 0x08B7C830 with the word at *a0 plus 4, the caller's a1 and selector 9.
void func_08B09924(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    tail_call(ctx, 0x08B7C830u, {object + 4u, argument(ctx, 1), 9u});
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0xE, the caller's a1 and selector 9.
void func_08B09934(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    tail_call(ctx, 0x08B7C830u, {object + 0xEu, argument(ctx, 1), 9u});
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0x18, the caller's a1 and selector 0x17.
void func_08B09944(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    tail_call(ctx, 0x08B7C830u, {object + 0x18u, argument(ctx, 1), 0x17u});
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0x30, the caller's a1 and selector 0x7F.
void func_08B09954(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    tail_call(ctx, 0x08B7C830u, {object + 0x30u, argument(ctx, 1), 0x7Fu});
}

// Tail-calls 0x08B7C830 with the word at *a0 plus 0xB0, the caller's a1 and selector 2.
void func_08B09964(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    tail_call(ctx, 0x08B7C830u, {object + 0xB0u, argument(ctx, 1), 2u});
}

// Stores `value` (a2, 1 when zero) into slot `index` (a1) of the words at +0xC4 of the object at *a0 when index < 4.
void func_08B0997C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2) != 0u ? argument(ctx, 2) : 1u;
    if (index >= 4u) {
        give(ctx, 1u);
        return;
    }
    const u32 slot = word(rt, holder) + index * 4u;
    put(rt, slot + 0xC4u, value);
    give(ctx, slot);
}

} // namespace st_08B09924
} // namespace gt::game

GT_DECOMP(0x08B09924u, gt::game::st_08B09924::func_08B09924, gt::ReturnKind::Word);
GT_DECOMP(0x08B09934u, gt::game::st_08B09924::func_08B09934, gt::ReturnKind::Word);
GT_DECOMP(0x08B09944u, gt::game::st_08B09924::func_08B09944, gt::ReturnKind::Word);
GT_DECOMP(0x08B09954u, gt::game::st_08B09924::func_08B09954, gt::ReturnKind::Word);
GT_DECOMP(0x08B09964u, gt::game::st_08B09924::func_08B09964, gt::ReturnKind::Word);
GT_DECOMP(0x08B0997Cu, gt::game::st_08B09924::func_08B0997C, gt::ReturnKind::Word);
