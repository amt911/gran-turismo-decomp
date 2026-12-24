// Structured rewrites of functions from 089F5B50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F5B50 {

using namespace gt::game::structured;

// Tail call to 0x089F5B00 with a0 = 1 and a1 = 0xFFFF (a priority of 0xFFFF for group 1).
void func_089F5B50(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089F5B00u, {1u, 0xFFFFu});
}

// Tail call to 0x089F5DFC with a0 = the word at 0x08CF59C8; v0 holds 0x08CF0000 on entry.
void func_089F5EF4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089F5DFCu, {word(rt, 0x08CF59C8u)});
}

// Tail call to 0x089F63BC with a0 = 1 and a1 = 0xFFFF.
void func_089F65E4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089F63BCu, {1u, 0xFFFFu});
}

// Tail call to 0x089F7298 with a0 = the word at 0x08CF59F4; v0 holds 0x08CF0000 on entry.
void func_089F7534(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089F7298u, {word(rt, 0x08CF59F4u)});
}

// Tail call to 0x089F7944 with a0 = 1 and a1 = 0xFFFF.
void func_089F7B08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089F7944u, {1u, 0xFFFFu});
}

// Tail call to 0x089F8F9C with a0 = the word at 0x08CF5AB0; v0 holds 0x08CF0000 on entry.
void func_089F9164(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089F8F9Cu, {word(rt, 0x08CF5AB0u)});
}

// Forwards to 0x08C0CA90(self + 0xA8, array + index * 64) for the 64-byte element `index` (a1) of the array at self +
// 0xA8; a negative index returns self in v0 without calling.
void func_089F9170(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 offset = index << 6u;
    if (signed_of(index) >= 0) {
        const u32 array = word(rt, self + 0xA8u);
        tail_call(ctx, 0x08C0CA90u, {self + 0xA8u, array + offset});
    } else {
        give(ctx, self);
    }
}

// Picks a field of the record at a0: the word at +0x10 of its first element when it holds exactly one 32-byte element,
// otherwise the word at +0xC.
void func_089FAEC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = word(rt, argument(ctx, 0));
    const u32 end = word(rt, argument(ctx, 0) + 4u);
    const s32 count = signed_of(end - first) >> 5;
    if (count == 1) give(ctx, word(rt, first + 0x10u));
    else give(ctx, word(rt, argument(ctx, 0) + 0xCu));
}

// Tail call to 0x089FC45C with a0 = 1 and a1 = 0xFFFF.
void func_089FC4AC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FC45Cu, {1u, 0xFFFFu});
}

} // namespace st_089F5B50
} // namespace gt::game

GT_DECOMP(0x089F5B50u, gt::game::st_089F5B50::func_089F5B50, gt::ReturnKind::Word);
GT_DECOMP(0x089F5EF4u, gt::game::st_089F5B50::func_089F5EF4, gt::ReturnKind::Word);
GT_DECOMP(0x089F65E4u, gt::game::st_089F5B50::func_089F65E4, gt::ReturnKind::Word);
GT_DECOMP(0x089F7534u, gt::game::st_089F5B50::func_089F7534, gt::ReturnKind::Word);
GT_DECOMP(0x089F7B08u, gt::game::st_089F5B50::func_089F7B08, gt::ReturnKind::Word);
GT_DECOMP(0x089F9164u, gt::game::st_089F5B50::func_089F9164, gt::ReturnKind::Word);
GT_DECOMP(0x089F9170u, gt::game::st_089F5B50::func_089F9170, gt::ReturnKind::Word);
GT_DECOMP(0x089FAEC0u, gt::game::st_089F5B50::func_089FAEC0, gt::ReturnKind::Word);
GT_DECOMP(0x089FC4ACu, gt::game::st_089F5B50::func_089FC4AC, gt::ReturnKind::Word);
