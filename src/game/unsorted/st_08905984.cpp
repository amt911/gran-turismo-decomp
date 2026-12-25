// Structured rewrites of functions from 08905984 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08905984 {

using namespace gt::game::structured;

// If a0 is null returns with a2 = 0 and v0 unchanged; otherwise tail-calls 08AF8174(a0, word(a0 + 0x68), 0).
void func_08905984(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    if (object == 0u) return;
    tail_call(ctx, 0x08AF8174u, {object, word(rt, object + 0x68u), 0u});
}

} // namespace st_08905984
} // namespace gt::game

GT_DECOMP(0x08905984u, gt::game::st_08905984::func_08905984, gt::ReturnKind::Word);
