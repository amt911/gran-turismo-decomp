// Structured rewrites of functions from 088E8A44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E8A44 {

using namespace gt::game::structured;

// Tail call to 0x089000C4 with self+0xC, the unchanged a1 and a2 = 0.
void func_0890013C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089000C4u, {argument(ctx, 0) + 0xCu, argument(ctx, 1), 0u});
}

} // namespace st_088E8A44
} // namespace gt::game

GT_DECOMP(0x0890013Cu, gt::game::st_088E8A44::func_0890013C, gt::ReturnKind::Word);
