// Structured rewrites of functions from 088E8920 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E8920 {

using namespace gt::game::structured;

// If the mirror (+0x2E4) of a0 exists: when word +0x1C is 1, copies the signed byte +0x3C of the mirror into word
// +0x2B8 of a0 and returns that byte; otherwise (or with no mirror) returns 1.
void func_088E89A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mirror = word(rt, self + 0x2E4u);
    if (mirror == 0u) {
        give(ctx, 1u);
        return;
    }
    if (word(rt, self + 0x1Cu) != 1u) {
        give(ctx, 1u);
        return;
    }
    const s32 value = s8_at(rt, mirror + 0x3Cu);
    put(rt, self + 0x2B8u, static_cast<u32>(value));
    give(ctx, static_cast<u32>(value));
}

} // namespace st_088E8920
} // namespace gt::game

GT_DECOMP(0x088E89A4u, gt::game::st_088E8920::func_088E89A4, gt::ReturnKind::Word);
