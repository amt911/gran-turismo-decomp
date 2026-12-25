// Structured rewrites of functions from 08966610 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08966610 {

using namespace gt::game::structured;

// Applies preset `selector` (0-4) to `object`: 0 tail-calls 0x089665BC with 0; 1-3 call it with 1 and then go to 0x08966204 with
// 0.5, 0.0 or 1.0; 4 goes to 0x089663BC. Any other selector does nothing.
void func_08966610(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), selector = argument(ctx, 1);
    float amount = 0.0f;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (selector >= 5u) {
            give(ctx, 0u);
            return;
        }
        give(ctx, 0x08C8B618u + selector * 4u);  // the jump table entry, which the callees can hand back
        if (selector >= 1u && selector <= 3u) {
            call(rt, ctx, 0x089665BCu, {object, 1u});
            if (selector == 1u) amount = 0.5f;
            if (selector == 3u) amount = 1.0f;
        }
    }
    switch (selector) {
    case 0u:
        tail_call(ctx, 0x089665BCu, {object, 0u});
        break;
    case 4u:
        tail_call(ctx, 0x089663BCu, {object, 1u});
        break;
    default:
        tail_call(ctx, 0x08966204u, {object}, {amount});
        break;
    }
}

} // namespace st_08966610
} // namespace gt::game

GT_DECOMP(0x08966610u, gt::game::st_08966610::func_08966610, gt::ReturnKind::Word);
