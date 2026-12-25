// Structured rewrites of functions from 08B69EBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B69EBC {

using namespace gt::game::structured;

// If object->+8 holds a function pointer, tail-calls it with (1, object); otherwise returns leaving v0 untouched.
void func_08B733F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = word(rt, object + 8u);
    if (target == 0u) return;
    tail_call(ctx, target, {1u, object});
}

} // namespace st_08B69EBC
} // namespace gt::game

GT_DECOMP(0x08B733F0u, gt::game::st_08B69EBC::func_08B733F0, gt::ReturnKind::Word);
