// Structured rewrites of functions from 08C7359C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C7359C {

using namespace gt::game::structured;

// Locks the guard at self + 8 when its flag word is non-negative: tail-calls 0x08C74458(self, a1, 0) when the flag is
// negative; otherwise increments the guard (unless self is the sentinel 0x08D77498) and returns self + 0xC.
void func_08C7452C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = word(rt, self + 8u);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (static_cast<s32>(flag) < 0) {
        tail_call(ctx, 0x08C74458u, {self, argument(ctx, 1), 0u});
        return;
    }
    if (self != 0x08D77498u) call(rt, ctx, 0x08B6085Cu, {self + 8u, 1u});
    give(ctx, self + 0xCu);
}

} // namespace st_08C7359C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C7359C;

// Searches the string a0 points to (length at -0xC) for the range [offset, offset + size) via
// 0x08B8D5D8(base + offset, end, value, size + value); returns the found address minus base, or -1 when the length is too
// small or the result is the end with size non-zero.
GT_FUNCTION(0x08C735D0u, func_08C735D0, Word, (Game &game, u32 slot, u32 value, u32 offset, u32 size)) {
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 base = word(game, slot);
    const u32 length = word(game, base - 0xCu);
    const u32 end = base + length;
    const u32 wanted = offset + size;
    if (length < wanted) {
        return 0xFFFFFFFFu;
    }
    const u32 found = func_08B8D5D8(game, base + offset, end, value, size + value, 0x08B8D5C4u);
    if (found == end && size != 0u) {
        return 0xFFFFFFFFu;
    }
    return found - base;
}

} // namespace gt::game

GT_DECOMP(0x08C7452Cu, gt::game::st_08C7359C::func_08C7452C, gt::ReturnKind::Word);
