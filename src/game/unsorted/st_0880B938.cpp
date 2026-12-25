// Structured rewrites of functions from 0880B938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880B938 {

using namespace gt::game::structured;

// Under the lock at self, passes the frame interval (word +0xF0 of the object at 0x08CFFAAC, times 1e-6,
// clamped to [1/60, 0.05]) to 0x08869444 for the member at self + 0x30.
void func_0880B938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = word(rt, 0x08CFFAACu);
    give(ctx, 0x08D00000u);
    {
        GuestFrame frame(ctx, 0x20u);
        const float shortest = float_of(0x3C888889u);
        const float longest = float_of(0x3D4CCCCEu);
        float interval = static_cast<float>(s32_at(rt, source + 0xF0u)) * float_of(0x358637BDu);
        if (interval < shortest) {
            interval = shortest;
        } else if (!(interval < longest)) {
            interval = longest;
        }
        call(rt, ctx, guest::heap_lock, {self});
        call(rt, ctx, 0x08869444u, {self + 0x30u}, {interval});
    }
    tail_call(ctx, guest::heap_unlock, {self});
}

} // namespace st_0880B938
} // namespace gt::game

GT_DECOMP(0x0880B938u, gt::game::st_0880B938::func_0880B938, gt::ReturnKind::Word);
