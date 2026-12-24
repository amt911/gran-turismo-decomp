// Structured rewrites of functions from 08C7359C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C7359C {

using namespace gt::game::structured;

// a0 = string object (characters pointer at +0), a1 = position: returns the address of the character at the position,
// or throws std::out_of_range (0x08B5AEDC) with the text at 0x08CB581C when the position is not below the length.
void func_08C7359C(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    if (position < word(rt, data - 0xCu)) {
        give(ctx, data + position);
        return;
    }
    give(ctx, 0x08CB581Cu);
    call(rt, ctx, 0x08B5AEDCu, {0x08CB581Cu});
}

// Searches the string a0 points to (length at -0xC) for the range [offset, offset + size) via
// 0x08B8D5D8(base + offset, end, value, size + value); returns the found address minus base, or -1 when the length is too
// small or the result is the end with size non-zero.
void func_08C735D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 base = word(rt, slot);
    const u32 length = word(rt, base - 0xCu);
    const u32 end = base + length;
    const u32 wanted = offset + size;
    if (length < wanted) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 found = call(rt, ctx, 0x08B8D5D8u, {base + offset, end, value, size + value});
    if (found == end && size != 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    give(ctx, found - base);
}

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

GT_DECOMP(0x08C7359Cu, gt::game::st_08C7359C::func_08C7359C, gt::ReturnKind::Word);
GT_DECOMP(0x08C735D0u, gt::game::st_08C7359C::func_08C735D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C7452Cu, gt::game::st_08C7359C::func_08C7452C, gt::ReturnKind::Word);
