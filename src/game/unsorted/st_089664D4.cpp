// Structured rewrites of functions from 089664D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089664D4 {

using namespace gt::game::structured;

// Applies preset 0-4 (a1) to the object (a0): 0 switches it off through 0x08966480, 1-3 switch it on and hand 0.5, 0.0 or 1.0 to
// 0x089661B8, 4 goes to 0x089662F8. Any other preset does nothing.
void func_089664D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 preset = argument(ctx, 1);
    if (preset >= 5u) {
        give(ctx, 0u);
        return;
    }
    // v0 is left at the address of the jump table entry.
    give(ctx, 0x08C8B604u + preset * 4u);
    if (preset == 0u) {
        tail_call(ctx, 0x08966480u, {object, 0u});
        return;
    }
    if (preset == 4u) {
        tail_call(ctx, 0x089662F8u, {object, 1u});
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08966480u, {object, 1u});
    }
    const float level = preset == 1u ? 0.5f : preset == 2u ? 0.0f : 1.0f;
    tail_call(ctx, 0x089661B8u, {object}, {level});
}

} // namespace st_089664D4
} // namespace gt::game

GT_DECOMP(0x089664D4u, gt::game::st_089664D4::func_089664D4, gt::ReturnKind::Word);
