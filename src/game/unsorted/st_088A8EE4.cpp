// Structured rewrites of functions from 088A8EE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A8EE4 {

using namespace gt::game::structured;

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A8EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x089558C8u, {object, 0u});
}

// Forwards to the object at +0xC when there is one; otherwise answers 1.
void func_088A9180(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 1u);
        return;
    }
    tail_call(ctx, 0x0895534Cu, {object});
}

// Forwards to the object at +0xC when there is one; otherwise answers 1.
void func_088A91D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 1u);
        return;
    }
    tail_call(ctx, 0x08955540u, {object});
}

} // namespace st_088A8EE4
} // namespace gt::game

GT_DECOMP(0x088A8EE4u, gt::game::st_088A8EE4::func_088A8EE4, gt::ReturnKind::Float);
GT_DECOMP(0x088A9180u, gt::game::st_088A8EE4::func_088A9180, gt::ReturnKind::Word);
GT_DECOMP(0x088A91D4u, gt::game::st_088A8EE4::func_088A91D4, gt::ReturnKind::Word);
