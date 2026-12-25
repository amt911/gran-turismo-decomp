// Structured rewrites of functions from 08AEC1A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEC1A4 {

using namespace gt::game::structured;

// Returns 1 when memcmp(a0, 0x08C924B4, 6) is 0 (equal), else 0 (sltiu v0, v0, 1 of the memcmp result).
void func_08AEE5A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 compared = call(rt, ctx, guest::memcmp, {argument(ctx, 0), 0x08C924B4u, 6u});
    give(ctx, compared < 1u ? 1u : 0u);
}

// Returns 1 when memcmp(a0, 0x08C924BC, 4) is 0 (equal), else 0 (sltiu v0, v0, 1 of the memcmp result).
void func_08AEE5C8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 compared = call(rt, ctx, guest::memcmp, {argument(ctx, 0), 0x08C924BCu, 4u});
    give(ctx, compared < 1u ? 1u : 0u);
}

} // namespace st_08AEC1A4
} // namespace gt::game

GT_DECOMP(0x08AEE5A0u, gt::game::st_08AEC1A4::func_08AEE5A0, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE5C8u, gt::game::st_08AEC1A4::func_08AEE5C8, gt::ReturnKind::Word);
