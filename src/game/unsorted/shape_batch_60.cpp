// shape_batch_60: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_60 {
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

// a0 = the object, a1 = a slot index (40-byte records at +0x190): stores the vector C000 at +0xC, its transform by
// the matrix at [a0 + 0xFE0] at +0x18, and at +0x30 whether its fourth lane is not zero.
void func_08B57860(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 fourth = ctx.vfpu_scalar_bits(0x60u);
    const u32 slot = self + ctx.gpr[5] * 40u + 0x190u;
    const bool isZero = std::bit_cast<float>(fourth) == 0.0f;
    gt::vfpu::store_scalar(rt, ctx, 0x00u, slot + 0xCu);
    gt::vfpu::store_scalar(rt, ctx, 0x20u, slot + 0x10u);
    gt::vfpu::store_scalar(rt, ctx, 0x40u, slot + 0x14u);
    const u32 matrix = word(rt, self + 0xFE0u);
    const u32 entry = slot + 0xCu;
    for (u32 column = 0u; column < 4u; ++column)
        gt::vfpu::load_quad(rt, ctx, 4u + column, matrix + 0x10u * column);
    gt::vfpu::transform(ctx, 0x01u, 0x24u, 0x00u, 4u, 4u);
    gt::vfpu::store_scalar(rt, ctx, 0x01u, slot + 0x18u);
    gt::vfpu::store_scalar(rt, ctx, 0x21u, slot + 0x1Cu);
    gt::vfpu::store_scalar(rt, ctx, 0x41u, slot + 0x20u);
    rt.memory().store8(entry + 0x26u, 1u);
    rt.memory().store8(entry + 0x24u, isZero ? 0u : 1u);
    rt.memory().store8(entry + 0x27u, 1u);
    const u32 flags = word(rt, self + 0x6Cu) | 0x400u;
    ctx.gpr[3] = entry;
    ctx.gpr[5] = slot;
    ctx.gpr[2] = flags;
    put(rt, self + 0x6Cu, flags);
}

// a0 = an accumulator: from the largest of the two sums at +0x10 and the two sums at +0x20 makes two flags (+0x98,
// +0x99), and from the sum of squares and the count at +0x30 two RMS values (+0x90, +0x94); clears all three.
void func_08AD47E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float limit = std::bit_cast<float>(0x3F7FFC00u);
    gt::vfpu::load_quad(rt, ctx, 0x00u, self + 0x10u);
    gt::vfpu::vector_init(ctx, 0x01u, 4u, false);
    gt::vfpu::min_max(ctx, 0x00u, 0x00u, 0x40u, 2u, true);
    gt::vfpu::store_scalar(rt, ctx, 0x00u, self + 0x88u);
    const bool firstOver = limit < float_at(rt, self + 0x88u);
    gt::vfpu::store_scalar(rt, ctx, 0x20u, self + 0x8Cu);
    const u32 firstFlag = firstOver ? 1u : 0u;
    const bool secondOver = limit < float_at(rt, self + 0x8Cu);
    rt.memory().store8(self + 0x98u, static_cast<std::uint8_t>(firstFlag));
    const u32 secondFlag = secondOver ? 1u : 0u;
    const s32 count = static_cast<s32>(word(rt, self + 0x30u));
    gt::vfpu::load_quad(rt, ctx, 0x00u, self + 0x20u);
    rt.memory().store8(self + 0x99u, static_cast<std::uint8_t>(secondFlag));
    gt::vfpu::binary(ctx, gt::vfpu::Binary::Add, 0x00u, 0x00u, 0x40u, 2u);
    gt::vfpu::store_quad(rt, ctx, 0x01u, self + 0x10u);
    const float inverse = 1.0f / static_cast<float>(count);
    gt::vfpu::store_quad(rt, ctx, 0x01u, self + 0x20u);
    const float secondSum = std::bit_cast<float>(ctx.vfpu_scalar_bits(0x20u));
    put(rt, self + 0x30u, 0u);
    const u32 firstSum = ctx.vfpu_scalar_bits(0x00u);
    const float second = std::sqrt(psp_mul(inverse, secondSum));
    const float first = std::sqrt(psp_mul(inverse, std::bit_cast<float>(firstSum)));
    put_float(rt, self + 0x94u, second);
    put_float(rt, self + 0x90u, first);
    ctx.fpr[0] = first;
    ctx.fpr[1] = second;
    ctx.gpr[2] = firstSum;
    ctx.gpr[3] = secondFlag;
}

} // namespace shape_batch_60
} // namespace gt::game

#define SHAPE60(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_60::name, gt::ReturnKind::kind)

SHAPE60(0x08B57860u, func_08B57860, Word);
SHAPE60(0x08AD47E4u, func_08AD47E4, Void);
