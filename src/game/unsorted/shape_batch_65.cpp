// shape_batch_65: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_65 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
namespace vfpu = gt::vfpu;
using vfpu::Binary;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Sine and cosine of an angle in degrees (f12), reduced to one turn: the cosine pair's first lane in f0.
void func_08B58134(Runtime &, AllegrexContext &ctx) {
    const u32 degrees = std::bit_cast<u32>(ctx.fpr[12]);
    ctx.gpr[3] = degrees;
    vfpu::move_to(ctx, degrees, 0u);
    vfpu::move_to(ctx, 0x3C360B61u, 32u); // 1/90
    vfpu::binary(ctx, Binary::Mul, 64u, 0u, 32u, 1u);
    vfpu::load_half(ctx, 0u, 0x3400u);
    vfpu::binary(ctx, Binary::Mul, 32u, 64u, 0u, 1u);
    vfpu::float_to_int(ctx, 17u, 32u, 32u, 0u, 1u);
    vfpu::int_to_float(ctx, 32u, 32u, 0u, 1u);
    vfpu::load_half(ctx, 0u, 0x4400u);
    vfpu::binary(ctx, Binary::Mul, 32u, 32u, 0u, 1u);
    vfpu::binary(ctx, Binary::Sub, 64u, 64u, 32u, 1u);
    vfpu::rotation(ctx, 0u, 64u, 2u, 1u);
    const u32 result = ctx.vfpu_scalar_bits(0u);
    ctx.gpr[2] = result;
    ctx.fpr[0] = std::bit_cast<float>(result);
}

// Lights a2/4 groups of four packed normals at a1 in place against the two directions and colours kept at a0, growing
// the bounds there; flushes past 0x2274.
void func_08AD4890(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 data = ctx.gpr[5];
    const u32 added = ctx.gpr[6];
    u32 total = word(rt, self + 0x30u);
    const s32 groups = static_cast<s32>(added) >> 2;
    vfpu::load_quad(rt, ctx, 0u, self + 0x40u);
    total += added;
    vfpu::load_quad(rt, ctx, 1u, self + 0x50u);
    put(rt, self + 0x30u, total);
    vfpu::vector_init(ctx, 5u, 4u, false);
    vfpu::unary(ctx, 0u, 9u, 0u, 4u);
    vfpu::unary(ctx, 0u, 13u, 1u, 4u);
    vfpu::load_quad(rt, ctx, 4u, self + 0x60u);
    vfpu::load_quad(rt, ctx, 3u, self + 0x70u);
    if (groups > 0) {
        // One vector: its two light terms, added into the pair of accumulators and weighed by the colour C100.
        const auto light = [&](u32 first, u32 second, u32 weight0, u32 weight1) {
            vfpu::scale(ctx, 8u, 3u, first, 3u);
            vfpu::scale(ctx, 12u, 3u, second, 3u);
            vfpu::binary(ctx, Binary::Add, weight0, 9u, 8u, 1u);
            vfpu::binary(ctx, Binary::Add, weight1, 13u, 12u, 1u);
        };
        const auto sum = [&](u32 operation_first, u32 operation_second, u32 first, u32 second) {
            ctx.execute_vfpu_horizontal(operation_first, operation_second, 3u, false);
            ctx.execute_vfpu_horizontal(first, second, 3u, false);
        };
        s32 done = 0;
        do {
            vfpu::load_quad(rt, ctx, 2u, data);
            ++done;
            vfpu::unpack_ints(ctx, 3u, 1u, 2u, 2u);
            vfpu::unpack_ints(ctx, 3u, 2u, 66u, 2u);
            vfpu::int_to_float(ctx, 1u, 1u, 31u, 4u);
            light(1u, 33u, 0u, 32u);
            vfpu::scale(ctx, 78u, 4u, 32u, 3u);
            vfpu::scale(ctx, 74u, 4u, 0u, 3u);
            sum(13u, 45u, 9u, 41u);
            vfpu::binary(ctx, Binary::Add, 45u, 76u, 78u, 1u);
            vfpu::binary(ctx, Binary::Add, 41u, 72u, 74u, 1u);
            vfpu::scale(ctx, 12u, 3u, 97u, 3u);
            vfpu::scale(ctx, 8u, 3u, 65u, 3u);
            vfpu::binary(ctx, Binary::Add, 64u, 9u, 8u, 1u);
            vfpu::binary(ctx, Binary::Add, 96u, 13u, 12u, 1u);
            vfpu::float_to_int(ctx, 17u, 1u, 0u, 31u, 4u);
            vfpu::scale(ctx, 74u, 4u, 64u, 3u);
            vfpu::int_to_float(ctx, 2u, 2u, 31u, 4u);
            vfpu::scale(ctx, 78u, 4u, 96u, 3u);
            sum(9u, 41u, 13u, 45u);
            vfpu::binary(ctx, Binary::Add, 41u, 72u, 74u, 1u);
            vfpu::binary(ctx, Binary::Add, 45u, 76u, 78u, 1u);
            vfpu::scale(ctx, 8u, 3u, 2u, 3u);
            vfpu::scale(ctx, 12u, 3u, 34u, 3u);
            vfpu::binary(ctx, Binary::Add, 0u, 9u, 8u, 1u);
            vfpu::binary(ctx, Binary::Add, 32u, 13u, 12u, 1u);
            vfpu::scale(ctx, 78u, 4u, 32u, 3u);
            vfpu::scale(ctx, 74u, 4u, 0u, 3u);
            sum(13u, 45u, 9u, 41u);
            vfpu::binary(ctx, Binary::Add, 45u, 76u, 78u, 1u);
            vfpu::binary(ctx, Binary::Add, 41u, 72u, 74u, 1u);
            vfpu::scale(ctx, 12u, 3u, 98u, 3u);
            vfpu::scale(ctx, 8u, 3u, 66u, 3u);
            vfpu::binary(ctx, Binary::Add, 64u, 9u, 8u, 1u);
            vfpu::binary(ctx, Binary::Add, 96u, 13u, 12u, 1u);
            vfpu::float_to_int(ctx, 17u, 2u, 0u, 31u, 4u);
            vfpu::scale(ctx, 74u, 4u, 64u, 3u);
            vfpu::pack_ints(ctx, 3u, 1u, 1u, 4u);
            vfpu::scale(ctx, 78u, 4u, 96u, 3u);
            ctx.execute_vfpu_horizontal(9u, 41u, 3u, false);
            vfpu::pack_ints(ctx, 3u, 65u, 2u, 4u);
            ctx.execute_vfpu_horizontal(13u, 45u, 3u, false);
            vfpu::binary(ctx, Binary::Add, 41u, 72u, 74u, 1u);
            vfpu::store_quad(rt, ctx, 1u, data);
            vfpu::binary(ctx, Binary::Add, 45u, 76u, 78u, 1u);
            data += 0x10u;
        } while (groups != done);
        total = word(rt, self + 0x30u);
    }
    vfpu::load_quad(rt, ctx, 2u, self + 0x20u);
    vfpu::load_quad(rt, ctx, 4u, self + 0x10u);
    const u32 below = static_cast<s32>(total) < 0x2274 ? 1u : 0u;
    vfpu::unary(ctx, 0u, 3u, 2u, 4u);
    vfpu::unary(ctx, 0u, 0u, 4u, 4u);
    const u32 full = below ^ 1u;
    vfpu::binary(ctx, Binary::Add, 3u, 2u, 5u, 2u);
    vfpu::unary(ctx, 0u, 1u, 9u, 4u);
    vfpu::min_max(ctx, 0u, 4u, 5u, 2u, true);
    vfpu::unary(ctx, 0u, 2u, 13u, 4u);
    vfpu::store_quad(rt, ctx, 1u, self + 0x40u);
    vfpu::store_quad(rt, ctx, 0u, self + 0x10u);
    vfpu::store_quad(rt, ctx, 2u, self + 0x50u);
    vfpu::store_quad(rt, ctx, 3u, self + 0x20u);
    ctx.gpr[2] = full;
    ctx.gpr[3] = static_cast<u32>(groups);
    ctx.gpr[5] = data;
    if (full != 0u) gt::tail_call(ctx, 0x08AD47E4u, {});
}

} // namespace shape_batch_65
} // namespace gt::game

#define SHAPE65(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_65::name, gt::ReturnKind::kind)
SHAPE65(0x08B58134u, func_08B58134, Float);
SHAPE65(0x08AD4890u, func_08AD4890, DoubleWord);
