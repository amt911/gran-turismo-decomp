// Structured rewrites of functions from 089396F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089396F8 {

using namespace gt::game::structured;

// (object, index): float at the record (word(object+0xC)) for half-index index>>1: -f(+0x10) - (f(+0x318) - f(+0x330)) + f(+0xC).
void func_0893C91C(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(argument(ctx, 1)) >> 1;
    const u32 base = word(rt, argument(ctx, 0) + 0xCu);
    const u32 scaled = static_cast<u32>(index) * 4u;
    const u32 row = base + scaled;
    const u32 offset = static_cast<u32>(index) * 0x74u + 0x360u;
    const u32 record = base + offset;
    give(ctx, offset);
    const float first = -float_at(rt, record + 0x10u);
    const float second = float_at(rt, row + 0x318u) - float_at(rt, row + 0x330u);
    give_float(ctx, (first - second) + float_at(rt, record + 0xCu));
}

} // namespace st_089396F8
} // namespace gt::game

GT_DECOMP(0x0893C91Cu, gt::game::st_089396F8::func_0893C91C, gt::ReturnKind::Float);
