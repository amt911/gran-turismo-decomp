// Structured rewrites of functions from 088528A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088528A4 {

using namespace gt::game::structured;

// For the object at *self (a0): when neither +0x17 nor +0x16 is set, sets the byte +0x15 to 1. Returns 1.
void func_0885CBA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = word(rt, argument(ctx, 0));
    const u32 first = u8_at(rt, self + 0x17u);
    if (first != 0u) {
        give(ctx, first);
        return;
    }
    if (u8_at(rt, self + 0x16u) != 0u) {
        give(ctx, 1u);
        return;
    }
    put8(rt, self + 0x15u, 1u);
    give(ctx, 1u);
}

} // namespace st_088528A4
} // namespace gt::game

GT_DECOMP(0x0885CBA4u, gt::game::st_088528A4::func_0885CBA4, gt::ReturnKind::Word);
