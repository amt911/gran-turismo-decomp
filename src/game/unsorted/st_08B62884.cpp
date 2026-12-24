// Structured rewrites of functions from 08B62884 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B62884 {

using namespace gt::game::structured;

// Compares the words at +4 of a0 and a1: when they differ returns 0; when equal writes 6 at a3+4, 8 at a3+0xC and a2 at a3, and returns 1.
void func_08B62884(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    const u32 out = argument(ctx, 3);
    if (word(rt, first + 4u) != word(rt, second + 4u)) {
        give(ctx, 0u);
        return;
    }
    put(rt, out + 4u, 6u);
    put(rt, out + 0xCu, 8u);
    put(rt, out, base);
    give(ctx, 1u);
}

// Tail-calls 0x08C7AAC0(word at 0x08D721B8, 1).
void func_08B64344(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    give(ctx, 0x08D70000u);
    tail_call(ctx, 0x08C7AAC0u, {word(rt, 0x08D721B8u), 1u});
}

// this = a0. When byte this[0] is 0: 0x08B64260(), 0x08B643A8(this) and, when that answers 0, 0x08B64344(); v0 = v1 = 1 when
// 0x08B643A8 answered non-zero, else 0. A non-zero byte leaves with v0 = v1 = 0 at once.
void func_08B6441C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, self) != 0) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B64260u);
    if (call(rt, ctx, 0x08B643A8u, {self}) != 0u) {
        give_pair(ctx, 1u, 1u);
        return;
    }
    call(rt, ctx, 0x08B64344u);
    give_pair(ctx, 0u, 0u);
}

// object = a0. The item [0x08B5C2B0(0x08D721D4) * 4 + object[0][1]] of the array (object[0] is a descriptor whose word 1 points
// to the table). v0 = that item.
void func_08B64C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D721D4u});
    const u32 descriptor = word(rt, object);
    const u32 table = word(rt, descriptor + 4u);
    give(ctx, word(rt, table + index * 4u));
}

// object = a0. Installs the vtable at 0x08CDC170, initialises the member at object + 8 through 0x08B61BC8, releases the pointer
// at object + 0x18 through 0x08B61FC0 when the byte at object + 0xC is set and the pointer is there, calls 0x08B5C280 on the
// object and tail-calls 0x08B64654 with a0 = the object.
void func_08B64F08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CDC170u);
        call(rt, ctx, 0x08B61BC8u, {object + 8u});
        if (u8_at(rt, object + 0xCu) != 0u) {
            const u32 pointer = word(rt, object + 0x18u);
            if (pointer != 0u) call(rt, ctx, 0x08B61FC0u, {pointer});
        }
        call(rt, ctx, 0x08B5C280u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Calls 0x08B60804(0x08D72B98, 1) and returns its result plus 4.
void func_08B655C4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    give(ctx, call(rt, ctx, 0x08B60804u, {0x08D72B98u, 1u}) + 4u);
}

// (a0, a1): returns the pair v0 = a0, v1 = a3 = a1 & 0x7FFFFFFF.
void func_08B6E268(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1) & 0x7FFFFFFFu;
    give_pair(ctx, low, high);
}

// Returns ((a1 & 0x7FFFFFFF) + 0x80100000) >> 31 (the new a1 is the masked value plus 0x80100000).
void func_08B6E27C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 value = (argument(ctx, 1) & 0x7FFFFFFFu) + 0x80100000u;
    give(ctx, value >> 31);
}

} // namespace st_08B62884
} // namespace gt::game

GT_DECOMP(0x08B62884u, gt::game::st_08B62884::func_08B62884, gt::ReturnKind::Word);
GT_DECOMP(0x08B64344u, gt::game::st_08B62884::func_08B64344, gt::ReturnKind::Word);
GT_DECOMP(0x08B6441Cu, gt::game::st_08B62884::func_08B6441C, gt::ReturnKind::Word);
GT_DECOMP(0x08B64C80u, gt::game::st_08B62884::func_08B64C80, gt::ReturnKind::Word);
GT_DECOMP(0x08B64F08u, gt::game::st_08B62884::func_08B64F08, gt::ReturnKind::Word);
GT_DECOMP(0x08B655C4u, gt::game::st_08B62884::func_08B655C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B6E268u, gt::game::st_08B62884::func_08B6E268, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B6E27Cu, gt::game::st_08B62884::func_08B6E27C, gt::ReturnKind::Word);
