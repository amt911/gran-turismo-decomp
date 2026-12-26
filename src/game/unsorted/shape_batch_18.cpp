// shape_batch_18: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_18 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Takes four elements of a 3x3 float matrix (the cofactor of one cell) and returns their determinant.
void func_08B507FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 row = ctx.gpr[5];
    const u32 column = ctx.gpr[6];
    const s32 nextColumn = static_cast<s32>(column + 1u) % 3;
    const s32 lastColumn = static_cast<s32>(column + 2u) % 3;
    const s32 nextRow = static_cast<s32>(row + 1u) % 3;
    const s32 lastRow = static_cast<s32>(row + 2u) % 3;
    const auto element = [matrix](s32 r, s32 c) { return matrix + static_cast<u32>(r * 3 + c) * 4u; };
    GuestFrame frame(ctx, 0x20u);
    const u32 a = word(rt, element(nextColumn, nextRow));
    const u32 b = word(rt, element(lastColumn, nextRow));
    const u32 c = word(rt, element(nextColumn, lastRow));
    const u32 d = word(rt, element(lastColumn, lastRow));
    put(rt, frame.at(8u), b);
    put(rt, frame.at(0u), a);
    put(rt, frame.at(4u), c);
    put(rt, frame.at(0xCu), d);
    ctx.gpr[2] = element(lastColumn, nextRow);
    ctx.gpr[3] = element(nextColumn, lastRow);
    const GuestResult result = call_guest(rt, ctx, 0x08B507E8u,
        {frame.at(0u), element(lastColumn, lastRow), element(nextColumn, nextRow), static_cast<u32>(static_cast<s32>(row + 1u) / 3 * 3)}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

} // namespace shape_batch_18
} // namespace gt::game

#define SHAPE18(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_18::name, gt::ReturnKind::kind)

SHAPE18(0x08B507FCu, func_08B507FC, Float);
