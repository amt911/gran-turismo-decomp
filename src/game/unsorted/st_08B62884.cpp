// Structured rewrites of functions from 08B62884 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B62884 {

using namespace gt::game::structured;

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

} // namespace st_08B62884
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B62884;

// Compares the words at +4 of a0 and a1: when they differ returns 0; when equal writes 6 at a3+4, 8 at a3+0xC and a2 at a3, and returns 1.
GT_FUNCTION(0x08B62884u, func_08B62884, Word, (Game &game, u32 first, u32 second, u32 base, u32 out)) {
    if (word(game, first + 4u) != word(game, second + 4u)) {
        return 0u;
    }
    put(game, out + 4u, 6u);
    put(game, out + 0xCu, 8u);
    put(game, out, base);
    return 1u;
}

// object = a0. The item [0x08B5C2B0(0x08D721D4) * 4 + object[0][1]] of the array (object[0] is a descriptor whose word 1 points
// to the table). v0 = that item.
GT_FUNCTION(0x08B64C80u, func_08B64C80, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 index = func_08B5C2B0(game, 0x08D721D4u);
    const u32 descriptor = word(game, object);
    const u32 table = word(game, descriptor + 4u);
    return word(game, table + index * 4u);
}

// object = a0. Installs the vtable at 0x08CDC170, initialises the member at object + 8 through 0x08B61BC8, releases the pointer
// at object + 0x18 through 0x08B61FC0 when the byte at object + 0xC is set and the pointer is there, calls 0x08B5C280 on the
// object and tail-calls 0x08B64654 with a0 = the object.
GT_FUNCTION(0x08B64F08u, func_08B64F08, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CDC170u);
        func_08B61BC8(game, object + 8u);
        if (u8_at(game, object + 0xCu) != 0u) {
            const u32 pointer = word(game, object + 0x18u);
            if (pointer != 0u) func_08B61FC0(game, pointer);
        }
        func_08B5C280(game, object);
    }
    func_08B64654(game, object);
}

// Calls 0x08B60804(0x08D72B98, 1) and returns its result plus 4.
GT_FUNCTION(0x08B655C4u, func_08B655C4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B60804(game, 0x08D72B98u, 1u) + 4u;
}

// (a0, a1): returns the pair v0 = a0, v1 = a3 = a1 & 0x7FFFFFFF.
GT_FUNCTION(0x08B6E268u, func_08B6E268, DoubleWord, (Game &, u32 low, u32 a1)) {
    const u32 high = a1 & 0x7FFFFFFFu;
    return pair(low, high);
}

// Returns ((a1 & 0x7FFFFFFF) + 0x80100000) >> 31 (the new a1 is the masked value plus 0x80100000).
GT_FUNCTION(0x08B6E27Cu, func_08B6E27C, Word, (Game &, u32, u32 a1)) {
    const u32 value = (a1 & 0x7FFFFFFFu) + 0x80100000u;
    return value >> 31;
}

} // namespace gt::game

GT_DECOMP(0x08B64344u, gt::game::st_08B62884::func_08B64344, gt::ReturnKind::Word);
GT_DECOMP(0x08B6441Cu, gt::game::st_08B62884::func_08B6441C, gt::ReturnKind::Word);
