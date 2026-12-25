// Structured rewrites of functions from 0884D6A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0884D6A0 {

using namespace gt::game::structured;

// Tail-calls 0x0884E9D4 with the object at 0x08CE2CE0; v0 is set to 0x08CE0000 before the jump.
void func_0884ED38(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    gt::tail_call(ctx, 0x0884E9D4u, {word(rt, 0x08CE2CE0u)});
}

} // namespace st_0884D6A0
} // namespace gt::game

GT_DECOMP(0x0884ED38u, gt::game::st_0884D6A0::func_0884ED38, gt::ReturnKind::Word);
