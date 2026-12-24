// Structured rewrites of functions from 088A3EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A3EF0 {

using namespace gt::game::structured;

// Forwards to 0x08955AD0(object at this+0x18, 0.0f) when it exists, otherwise returns the null object value (v0 = 0).
void func_088A3EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x18u);
    if (object != 0u) {
        give(ctx, object);
        tail_call(ctx, 0x08955AD0u, {object});
    }
    give(ctx, 0u);
}

} // namespace st_088A3EF0
} // namespace gt::game

GT_DECOMP(0x088A3EF0u, gt::game::st_088A3EF0::func_088A3EF0, gt::ReturnKind::Word);
