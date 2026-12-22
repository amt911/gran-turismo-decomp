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

// Jumps to the function at 0x08B4E4FC.
void func_08B4E628(Runtime &, AllegrexContext &ctx) { gt::tail_call(ctx, 0x08B4E4FCu, {}); }

// Jumps to the function at 0x08B4EF9C.
void func_08B4F0B4(Runtime &, AllegrexContext &ctx) { gt::tail_call(ctx, 0x08B4EF9Cu, {}); }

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

// Rotates the current matrix of the stack at a0 by f12 degrees and marks it dirty.
void func_08B55FD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 stack = ctx.gpr[4];
    const u32 angle = std::bit_cast<u32>(ctx.fpr[12]);
    const u32 index = word(rt, stack + 0xD10u);
    const u32 flags = word(rt, stack + 0xD18u);
    const u32 mask = word(rt, stack + 0xD20u);
    const u32 matrix = word(rt, stack + (index << 2) + 0xD00u);
    const u32 dirty = flags | mask;
    vfpu::move_to(ctx, angle, 8u);
    vfpu::load_quad(rt, ctx, 12u, matrix);
    vfpu::load_quad(rt, ctx, 13u, matrix + 0x10u);
    vfpu::load_quad(rt, ctx, 14u, matrix + 0x20u);
    vfpu::load_quad(rt, ctx, 15u, matrix + 0x30u);
    vfpu::unit(ctx, 1u, 4u);
    put(rt, stack + 0xD18u, dirty);
    vfpu::unit(ctx, 3u, 4u);
    vfpu::move_to(ctx, 0x3C360B61u, 40u);
    vfpu::binary(ctx, Binary::Mul, 72u, 8u, 40u, 1u);
    vfpu::load_half(ctx, 8u, 0x3400u);
    vfpu::binary(ctx, Binary::Mul, 40u, 72u, 8u, 1u);
    vfpu::float_to_int(ctx, 17u, 40u, 40u, 0u, 1u);
    vfpu::int_to_float(ctx, 40u, 40u, 0u, 1u);
    vfpu::load_half(ctx, 8u, 0x4400u);
    vfpu::binary(ctx, Binary::Mul, 40u, 40u, 8u, 1u);
    vfpu::binary(ctx, Binary::Sub, 72u, 72u, 40u, 1u);
    vfpu::rotation(ctx, 0u, 72u, 4u, 24u);
    vfpu::rotation(ctx, 2u, 72u, 4u, 2u);
    vfpu::matrix_multiply(ctx, 4u, 44u, 0u, 4u);
    const u32 other_flags = word(rt, stack + 0xD1Cu);
    const u32 other_mask = word(rt, stack + 0xD24u);
    const u32 other_dirty = other_flags | other_mask;
    put(rt, stack + 0xD1Cu, other_dirty);
    vfpu::store_quad(rt, ctx, 4u, matrix);
    vfpu::store_quad(rt, ctx, 5u, matrix + 0x10u);
    vfpu::store_quad(rt, ctx, 6u, matrix + 0x20u);
    vfpu::store_quad(rt, ctx, 7u, matrix + 0x30u);
    ctx.gpr[2] = 0x3C360B61u;
    ctx.gpr[3] = other_dirty;
}

// Grows the bounds and the sum at a0 with the packed pairs at a1 (a2 halfwords); flushes past 0x2274.
void func_08AD4DF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 data = ctx.gpr[5];
    const u32 added = ctx.gpr[6];
    const u32 previous = word(rt, self + 0x30u);
    vfpu::vector_init(ctx, 6u, 4u, false);
    const u32 total = previous + added;
    put(rt, self + 0x30u, total);
    vfpu::unary(ctx, 0u, 0u, 6u, 4u);
    const s32 count = (static_cast<s32>(added) >> 1) - 1;
    vfpu::load_scalar(rt, ctx, 0u, data);
    vfpu::load_scalar(rt, ctx, 32u, data + 4u);
    vfpu::unpack_ints(ctx, 3u, 0u, 0u, 2u);
    vfpu::unary(ctx, 0u, 5u, 6u, 4u);
    vfpu::unary(ctx, 0u, 4u, 6u, 4u);
    vfpu::int_to_float(ctx, 2u, 0u, 31u, 4u);
    if (count > 0) {
        u32 cursor = data;
        for (s32 i = 0; i != count;) {
            vfpu::load_scalar(rt, ctx, 0u, cursor + 8u);
            vfpu::load_scalar(rt, ctx, 32u, cursor + 0xCu);
            cursor += 8u;
            vfpu::binary(ctx, Binary::Mul, 1u, 2u, 2u, 4u);
            vfpu::unpack_ints(ctx, 3u, 0u, 0u, 2u);
            vfpu::prefix(ctx, 0u, 0xFE4u);
            vfpu::min_max(ctx, 4u, 2u, 4u, 4u, true);
            vfpu::int_to_float(ctx, 2u, 0u, 31u, 4u);
            ++i;
            vfpu::binary(ctx, Binary::Add, 5u, 5u, 1u, 4u);
        }
    }
    vfpu::binary(ctx, Binary::Mul, 0u, 2u, 2u, 4u);
    vfpu::load_quad(rt, ctx, 3u, self + 0x20u);
    vfpu::prefix(ctx, 0u, 0xFE4u);
    vfpu::min_max(ctx, 1u, 2u, 4u, 4u, true);
    vfpu::load_quad(rt, ctx, 2u, self + 0x10u);
    const u32 below = static_cast<s32>(total) < 0x2274 ? 1u : 0u;
    vfpu::binary(ctx, Binary::Add, 0u, 5u, 0u, 4u);
    const u32 full = below ^ 1u;
    vfpu::min_max(ctx, 1u, 1u, 2u, 4u, true);
    vfpu::binary(ctx, Binary::Add, 0u, 0u, 3u, 4u);
    vfpu::store_quad(rt, ctx, 1u, self + 0x10u);
    vfpu::store_quad(rt, ctx, 0u, self + 0x20u);
    ctx.gpr[2] = full;
    if (count > 0) ctx.gpr[3] = static_cast<u32>(count);
    ctx.gpr[6] = static_cast<u32>(count);
    ctx.gpr[7] = total;
    if (full != 0u) {
        vfpu::store_quad(rt, ctx, 6u, self);
        gt::tail_call(ctx, 0x08AD47E4u, {});
    }
}

// Builds at a0 a matrix from the sine and cosine of the angle f12, approximated with the polynomial at 0x08CB69E0.
void func_08B4F0BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 angle = std::bit_cast<u32>(ctx.fpr[12]);
    vfpu::constant(ctx, 0u, 1u, 8u);
    vfpu::load_half(ctx, 68u, 0x3800u);
    vfpu::constant(ctx, 32u, 1u, 9u);
    vfpu::move_to(ctx, angle, 36u);
    vfpu::constant(ctx, 64u, 1u, 6u);
    vfpu::constant(ctx, 96u, 1u, 15u);
    vfpu::binary(ctx, Binary::Sub, 4u, 36u, 0u, 1u);
    vfpu::binary(ctx, Binary::Mul, 64u, 64u, 68u, 1u);
    vfpu::load_quad(rt, ctx, 1u, 0x08CB69E0u);
    vfpu::unary(ctx, 1u, 4u, 4u, 2u);
    vfpu::scale(ctx, 68u, 4u, 64u, 2u);
    vfpu::float_to_int(ctx, 17u, 68u, 68u, 0u, 2u);
    vfpu::int_to_float(ctx, 68u, 68u, 0u, 2u);
    vfpu::scale(ctx, 68u, 68u, 96u, 2u);
    vfpu::prefix(ctx, 1u, 0xE5u);
    vfpu::binary(ctx, Binary::Sub, 4u, 4u, 0u, 2u);
    vfpu::binary(ctx, Binary::Sub, 4u, 4u, 68u, 2u);
    vfpu::unary(ctx, 1u, 4u, 4u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Sub, 4u, 4u, 0u, 2u);
    vfpu::binary(ctx, Binary::Mul, 0u, 4u, 4u, 2u);
    vfpu::scale(ctx, 68u, 0u, 97u, 2u);
    vfpu::binary(ctx, Binary::Mul, 64u, 0u, 4u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Add, 68u, 68u, 65u, 2u);
    vfpu::binary(ctx, Binary::Mul, 68u, 68u, 0u, 2u);
    vfpu::prefix(ctx, 1u, 0xE5u);
    vfpu::binary(ctx, Binary::Add, 68u, 68u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 68u, 68u, 0u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Add, 68u, 68u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 68u, 68u, 64u, 2u);
    vfpu::binary(ctx, Binary::Add, 4u, 68u, 4u, 2u);
    vfpu::prefix(ctx, 0u, 0xC001u);
    vfpu::unary(ctx, 0u, 0u, 4u, 4u);
    vfpu::prefix(ctx, 0u, 0x1C004u);
    vfpu::unary(ctx, 0u, 1u, 4u, 4u);
    vfpu::unit(ctx, 2u, 4u);
    vfpu::unit(ctx, 3u, 4u);
    vfpu::store_quad(rt, ctx, 3u, matrix + 0x30u);
    vfpu::store_quad(rt, ctx, 0u, matrix);
    vfpu::store_quad(rt, ctx, 1u, matrix + 0x10u);
    vfpu::store_quad(rt, ctx, 2u, matrix + 0x20u);
    ctx.gpr[2] = 0x08CB0000u; // the lui of the coefficients' address
}

// Builds at a0 a matrix from the sine and cosine of the angle f12, approximated with the polynomial at 0x08CB6A00.
void func_08B4F22C(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 angle = std::bit_cast<u32>(ctx.fpr[12]);
    vfpu::constant(ctx, 0u, 1u, 8u);
    vfpu::load_half(ctx, 68u, 0x3800u);
    vfpu::constant(ctx, 32u, 1u, 9u);
    vfpu::move_to(ctx, angle, 36u);
    vfpu::constant(ctx, 64u, 1u, 6u);
    vfpu::constant(ctx, 96u, 1u, 15u);
    vfpu::binary(ctx, Binary::Sub, 4u, 36u, 0u, 1u);
    vfpu::binary(ctx, Binary::Mul, 64u, 64u, 68u, 1u);
    vfpu::load_quad(rt, ctx, 1u, 0x08CB6A00u);
    vfpu::unary(ctx, 1u, 4u, 4u, 2u);
    vfpu::scale(ctx, 68u, 4u, 64u, 2u);
    vfpu::float_to_int(ctx, 17u, 68u, 68u, 0u, 2u);
    vfpu::int_to_float(ctx, 68u, 68u, 0u, 2u);
    vfpu::scale(ctx, 68u, 68u, 96u, 2u);
    vfpu::prefix(ctx, 1u, 0xE5u);
    vfpu::binary(ctx, Binary::Sub, 4u, 4u, 0u, 2u);
    vfpu::binary(ctx, Binary::Sub, 4u, 4u, 68u, 2u);
    vfpu::unary(ctx, 1u, 4u, 4u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Sub, 4u, 4u, 0u, 2u);
    vfpu::binary(ctx, Binary::Mul, 0u, 4u, 4u, 2u);
    vfpu::scale(ctx, 68u, 0u, 97u, 2u);
    vfpu::binary(ctx, Binary::Mul, 64u, 0u, 4u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Add, 68u, 68u, 65u, 2u);
    vfpu::binary(ctx, Binary::Mul, 68u, 68u, 0u, 2u);
    vfpu::prefix(ctx, 1u, 0xE5u);
    vfpu::binary(ctx, Binary::Add, 68u, 68u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 68u, 68u, 0u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Add, 68u, 68u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 68u, 68u, 64u, 2u);
    vfpu::unit(ctx, 0u, 4u);
    vfpu::binary(ctx, Binary::Add, 4u, 68u, 4u, 2u);
    vfpu::prefix(ctx, 0u, 0x9004u);
    vfpu::unary(ctx, 0u, 1u, 4u, 4u);
    vfpu::prefix(ctx, 0u, 0x29010u);
    vfpu::unary(ctx, 0u, 2u, 4u, 4u);
    vfpu::unit(ctx, 3u, 4u);
    vfpu::store_quad(rt, ctx, 3u, matrix + 0x30u);
    vfpu::store_quad(rt, ctx, 0u, matrix);
    vfpu::store_quad(rt, ctx, 1u, matrix + 0x10u);
    vfpu::store_quad(rt, ctx, 2u, matrix + 0x20u);
    ctx.gpr[2] = 0x08CB0000u; // the lui of the coefficients' address
}

// Rotates the current matrix of the stack at a0 by f12 degrees around the axis (f13, f14, f15) and marks it dirty.
void func_08B56148(Runtime &rt, AllegrexContext &ctx) {
    const u32 stack = ctx.gpr[4];
    const u32 index = word(rt, stack + 0xD10u);
    const u32 flags = word(rt, stack + 0xD18u);
    const u32 other_flags = word(rt, stack + 0xD1Cu);
    const u32 mask = word(rt, stack + 0xD20u);
    const u32 other_mask = word(rt, stack + 0xD24u);
    const u32 matrix = word(rt, stack + (index << 2) + 0xD00u);
    const u32 dirty = flags | mask;
    const u32 other_dirty = other_flags | other_mask;
    vfpu::load_quad(rt, ctx, 12u, matrix);
    vfpu::load_quad(rt, ctx, 13u, matrix + 0x10u);
    vfpu::load_quad(rt, ctx, 14u, matrix + 0x20u);
    vfpu::load_quad(rt, ctx, 15u, matrix + 0x30u);
    const u32 axis_x = std::bit_cast<u32>(ctx.fpr[13]);
    put(rt, stack + 0xD18u, dirty);
    vfpu::move_to(ctx, axis_x, 9u);
    const u32 axis_y = std::bit_cast<u32>(ctx.fpr[14]);
    put(rt, stack + 0xD1Cu, other_dirty);
    vfpu::move_to(ctx, axis_y, 41u);
    const u32 angle = std::bit_cast<u32>(ctx.fpr[12]);
    const u32 axis_z = std::bit_cast<u32>(ctx.fpr[15]);
    vfpu::move_to(ctx, angle, 8u);
    vfpu::move_to(ctx, axis_z, 73u);
    vfpu::dot(ctx, 105u, 9u, 9u, 3u);
    vfpu::move_to(ctx, 0x3C360B61u, 40u);
    vfpu::unary(ctx, 17u, 105u, 105u, 1u);
    vfpu::binary(ctx, Binary::Mul, 72u, 8u, 40u, 1u);
    vfpu::scale(ctx, 9u, 9u, 105u, 3u);
    vfpu::load_half(ctx, 8u, 0x3400u);
    vfpu::vector_init(ctx, 105u, 1u, false);
    vfpu::binary(ctx, Binary::Mul, 40u, 72u, 8u, 1u);
    vfpu::float_to_int(ctx, 17u, 40u, 40u, 0u, 1u);
    vfpu::int_to_float(ctx, 40u, 40u, 0u, 1u);
    vfpu::load_half(ctx, 8u, 0x4400u);
    vfpu::binary(ctx, Binary::Mul, 40u, 40u, 8u, 1u);
    vfpu::binary(ctx, Binary::Sub, 72u, 72u, 40u, 1u);
    vfpu::vector_init(ctx, 104u, 1u, true);
    vfpu::rotation(ctx, 8u, 72u, 2u, 1u);
    vfpu::unary(ctx, 2u, 72u, 8u, 1u);
    vfpu::binary(ctx, Binary::Sub, 104u, 104u, 40u, 1u);
    vfpu::scale(ctx, 10u, 9u, 104u, 3u);
    vfpu::unary(ctx, 0u, 4u, 40u, 1u);
    vfpu::scale(ctx, 32u, 9u, 10u, 4u);
    vfpu::binary(ctx, Binary::Mul, 5u, 72u, 73u, 1u);
    vfpu::scale(ctx, 33u, 9u, 42u, 4u);
    vfpu::binary(ctx, Binary::Mul, 6u, 8u, 41u, 1u);
    vfpu::scale(ctx, 34u, 9u, 74u, 4u);
    vfpu::binary(ctx, Binary::Mul, 36u, 8u, 73u, 1u);
    vfpu::unit(ctx, 35u, 4u);
    vfpu::unary(ctx, 0u, 37u, 40u, 1u);
    vfpu::binary(ctx, Binary::Mul, 38u, 72u, 9u, 1u);
    vfpu::binary(ctx, Binary::Mul, 68u, 72u, 41u, 1u);
    vfpu::binary(ctx, Binary::Mul, 69u, 8u, 9u, 1u);
    vfpu::unary(ctx, 0u, 70u, 40u, 1u);
    vfpu::binary(ctx, Binary::Add, 32u, 32u, 36u, 3u);
    vfpu::binary(ctx, Binary::Add, 33u, 33u, 37u, 3u);
    vfpu::binary(ctx, Binary::Add, 34u, 34u, 38u, 3u);
    vfpu::matrix_multiply(ctx, 8u, 44u, 0u, 4u);
    vfpu::store_quad(rt, ctx, 8u, matrix);
    vfpu::store_quad(rt, ctx, 9u, matrix + 0x10u);
    vfpu::store_quad(rt, ctx, 10u, matrix + 0x20u);
    vfpu::store_quad(rt, ctx, 11u, matrix + 0x30u);
    ctx.gpr[2] = 0x3C360B61u;
    ctx.gpr[3] = axis_z;
}

// Builds at a0 the rotation by the angle f15 around the axis (f12, f13, f14), sine and cosine from the polynomial at 0x08CB69D0.
void func_08B4EF9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 angle = std::bit_cast<u32>(ctx.fpr[15]);
    vfpu::constant(ctx, 0u, 1u, 8u);
    vfpu::load_half(ctx, 72u, 0x3800u);
    vfpu::constant(ctx, 32u, 1u, 9u);
    vfpu::move_to(ctx, angle, 40u);
    vfpu::constant(ctx, 64u, 1u, 6u);
    vfpu::constant(ctx, 96u, 1u, 15u);
    vfpu::binary(ctx, Binary::Sub, 8u, 40u, 0u, 1u);
    vfpu::binary(ctx, Binary::Mul, 64u, 64u, 72u, 1u);
    vfpu::load_quad(rt, ctx, 1u, 0x08CB69D0u);
    vfpu::unary(ctx, 1u, 8u, 8u, 2u);
    const u32 axis_x = std::bit_cast<u32>(ctx.fpr[12]);
    vfpu::scale(ctx, 72u, 8u, 64u, 2u);
    const u32 axis_y = std::bit_cast<u32>(ctx.fpr[13]);
    vfpu::float_to_int(ctx, 17u, 72u, 72u, 0u, 2u);
    const u32 axis_z = std::bit_cast<u32>(ctx.fpr[14]);
    vfpu::int_to_float(ctx, 72u, 72u, 0u, 2u);
    vfpu::move_to(ctx, axis_x, 9u);
    vfpu::scale(ctx, 72u, 72u, 96u, 2u);
    vfpu::move_to(ctx, axis_y, 41u);
    vfpu::prefix(ctx, 1u, 0xE5u);
    vfpu::binary(ctx, Binary::Sub, 8u, 8u, 0u, 2u);
    vfpu::move_to(ctx, axis_z, 73u);
    vfpu::binary(ctx, Binary::Sub, 8u, 8u, 72u, 2u);
    vfpu::dot(ctx, 105u, 9u, 9u, 3u);
    vfpu::unary(ctx, 1u, 8u, 8u, 2u);
    vfpu::unary(ctx, 17u, 105u, 105u, 1u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Sub, 8u, 8u, 0u, 2u);
    vfpu::scale(ctx, 9u, 9u, 105u, 3u);
    vfpu::binary(ctx, Binary::Mul, 0u, 8u, 8u, 2u);
    vfpu::vector_init(ctx, 105u, 1u, false);
    vfpu::scale(ctx, 72u, 0u, 97u, 2u);
    vfpu::binary(ctx, Binary::Mul, 64u, 0u, 8u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Add, 72u, 72u, 65u, 2u);
    vfpu::binary(ctx, Binary::Mul, 72u, 72u, 0u, 2u);
    vfpu::prefix(ctx, 1u, 0xE5u);
    vfpu::binary(ctx, Binary::Add, 72u, 72u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 72u, 72u, 0u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Add, 72u, 72u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 72u, 72u, 64u, 2u);
    vfpu::binary(ctx, Binary::Add, 8u, 72u, 8u, 2u);
    vfpu::vector_init(ctx, 104u, 1u, true);
    vfpu::unary(ctx, 2u, 72u, 8u, 1u);
    vfpu::binary(ctx, Binary::Sub, 104u, 104u, 40u, 1u);
    vfpu::scale(ctx, 10u, 9u, 104u, 3u);
    vfpu::unary(ctx, 0u, 4u, 40u, 1u);
    vfpu::scale(ctx, 32u, 9u, 10u, 4u);
    vfpu::binary(ctx, Binary::Mul, 5u, 72u, 73u, 1u);
    vfpu::scale(ctx, 33u, 9u, 42u, 4u);
    vfpu::binary(ctx, Binary::Mul, 6u, 8u, 41u, 1u);
    vfpu::scale(ctx, 34u, 9u, 74u, 4u);
    vfpu::binary(ctx, Binary::Mul, 36u, 8u, 73u, 1u);
    vfpu::unit(ctx, 35u, 4u);
    vfpu::unary(ctx, 0u, 37u, 40u, 1u);
    vfpu::binary(ctx, Binary::Mul, 38u, 72u, 9u, 1u);
    vfpu::binary(ctx, Binary::Mul, 68u, 72u, 41u, 1u);
    vfpu::binary(ctx, Binary::Mul, 69u, 8u, 9u, 1u);
    vfpu::unary(ctx, 0u, 70u, 40u, 1u);
    vfpu::binary(ctx, Binary::Add, 32u, 32u, 36u, 3u);
    vfpu::binary(ctx, Binary::Add, 33u, 33u, 37u, 3u);
    vfpu::binary(ctx, Binary::Add, 34u, 34u, 38u, 3u);
    vfpu::store_quad(rt, ctx, 3u, matrix + 0x30u);
    vfpu::store_quad(rt, ctx, 0u, matrix);
    vfpu::store_quad(rt, ctx, 1u, matrix + 0x10u);
    vfpu::store_quad(rt, ctx, 2u, matrix + 0x20u);
    ctx.gpr[2] = axis_z;
    ctx.gpr[3] = axis_y;
    ctx.gpr[5] = axis_x;
}

// Rotates the matrix at a0 by the angle f15 around the axis (f12, f13, f14), sine and cosine from the polynomial at 0x08CB69C0.
void func_08B4E4FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 angle = std::bit_cast<u32>(ctx.fpr[15]);
    vfpu::constant(ctx, 0u, 1u, 8u);
    vfpu::load_half(ctx, 72u, 0x3800u);
    vfpu::constant(ctx, 32u, 1u, 9u);
    vfpu::move_to(ctx, angle, 40u);
    vfpu::constant(ctx, 64u, 1u, 6u);
    vfpu::constant(ctx, 96u, 1u, 15u);
    vfpu::binary(ctx, Binary::Sub, 8u, 40u, 0u, 1u);
    vfpu::binary(ctx, Binary::Mul, 64u, 64u, 72u, 1u);
    vfpu::load_quad(rt, ctx, 12u, matrix);
    vfpu::load_quad(rt, ctx, 13u, matrix + 0x10u);
    vfpu::load_quad(rt, ctx, 14u, matrix + 0x20u);
    vfpu::load_quad(rt, ctx, 15u, matrix + 0x30u);
    vfpu::load_quad(rt, ctx, 1u, 0x08CB69C0u);
    vfpu::unary(ctx, 1u, 8u, 8u, 2u);
    const u32 axis_x = std::bit_cast<u32>(ctx.fpr[12]);
    vfpu::scale(ctx, 72u, 8u, 64u, 2u);
    const u32 axis_y = std::bit_cast<u32>(ctx.fpr[13]);
    vfpu::float_to_int(ctx, 17u, 72u, 72u, 0u, 2u);
    const u32 axis_z = std::bit_cast<u32>(ctx.fpr[14]);
    vfpu::int_to_float(ctx, 72u, 72u, 0u, 2u);
    vfpu::move_to(ctx, axis_x, 9u);
    vfpu::scale(ctx, 72u, 72u, 96u, 2u);
    vfpu::move_to(ctx, axis_y, 41u);
    vfpu::prefix(ctx, 1u, 0xE5u);
    vfpu::binary(ctx, Binary::Sub, 8u, 8u, 0u, 2u);
    vfpu::move_to(ctx, axis_z, 73u);
    vfpu::binary(ctx, Binary::Sub, 8u, 8u, 72u, 2u);
    vfpu::dot(ctx, 105u, 9u, 9u, 3u);
    vfpu::unary(ctx, 1u, 8u, 8u, 2u);
    vfpu::unary(ctx, 17u, 105u, 105u, 1u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Sub, 8u, 8u, 0u, 2u);
    vfpu::scale(ctx, 9u, 9u, 105u, 3u);
    vfpu::binary(ctx, Binary::Mul, 0u, 8u, 8u, 2u);
    vfpu::vector_init(ctx, 105u, 1u, false);
    vfpu::scale(ctx, 72u, 0u, 97u, 2u);
    vfpu::binary(ctx, Binary::Mul, 64u, 0u, 8u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Add, 72u, 72u, 65u, 2u);
    vfpu::binary(ctx, Binary::Mul, 72u, 72u, 0u, 2u);
    vfpu::prefix(ctx, 1u, 0xE5u);
    vfpu::binary(ctx, Binary::Add, 72u, 72u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 72u, 72u, 0u, 2u);
    vfpu::prefix(ctx, 1u, 0xE0u);
    vfpu::binary(ctx, Binary::Add, 72u, 72u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 72u, 72u, 64u, 2u);
    vfpu::binary(ctx, Binary::Add, 8u, 72u, 8u, 2u);
    vfpu::vector_init(ctx, 104u, 1u, true);
    vfpu::unary(ctx, 2u, 72u, 8u, 1u);
    vfpu::binary(ctx, Binary::Sub, 104u, 104u, 40u, 1u);
    vfpu::scale(ctx, 10u, 9u, 104u, 3u);
    vfpu::unary(ctx, 0u, 4u, 40u, 1u);
    vfpu::scale(ctx, 32u, 9u, 10u, 4u);
    vfpu::binary(ctx, Binary::Mul, 5u, 72u, 73u, 1u);
    vfpu::scale(ctx, 33u, 9u, 42u, 4u);
    vfpu::binary(ctx, Binary::Mul, 6u, 8u, 41u, 1u);
    vfpu::scale(ctx, 34u, 9u, 74u, 4u);
    vfpu::binary(ctx, Binary::Mul, 36u, 8u, 73u, 1u);
    vfpu::unit(ctx, 35u, 4u);
    vfpu::unary(ctx, 0u, 37u, 40u, 1u);
    vfpu::binary(ctx, Binary::Mul, 38u, 72u, 9u, 1u);
    vfpu::binary(ctx, Binary::Mul, 68u, 72u, 41u, 1u);
    vfpu::binary(ctx, Binary::Mul, 69u, 8u, 9u, 1u);
    vfpu::unary(ctx, 0u, 70u, 40u, 1u);
    vfpu::binary(ctx, Binary::Add, 32u, 32u, 36u, 3u);
    vfpu::binary(ctx, Binary::Add, 33u, 33u, 37u, 3u);
    vfpu::binary(ctx, Binary::Add, 34u, 34u, 38u, 3u);
    vfpu::matrix_multiply(ctx, 8u, 44u, 0u, 4u);
    vfpu::store_quad(rt, ctx, 11u, matrix + 0x30u);
    vfpu::store_quad(rt, ctx, 8u, matrix);
    vfpu::store_quad(rt, ctx, 9u, matrix + 0x10u);
    vfpu::store_quad(rt, ctx, 10u, matrix + 0x20u);
    ctx.gpr[2] = axis_z;
    ctx.gpr[3] = axis_y;
    ctx.gpr[5] = axis_x;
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

// Moves the packed points at a1 (a2 halfwords) by the offset and scales at a0, in place, growing its bounds and sum;
// flushes past 0x2274.
void func_08AD49E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 data = ctx.gpr[5];
    const u32 added = ctx.gpr[6];
    const u32 previous = word(rt, self + 0x30u);
    vfpu::vector_init(ctx, 9u, 4u, false);
    vfpu::load_quad(rt, ctx, 3u, self);
    const u32 new_total = previous + added;
    put(rt, self + 0x30u, new_total);
    vfpu::unary(ctx, 0u, 0u, 9u, 4u);
    vfpu::unary(ctx, 0u, 1u, 9u, 4u);
    vfpu::load_scalar(rt, ctx, 0u, data);
    vfpu::load_scalar(rt, ctx, 32u, data + 4u);
    vfpu::load_scalar(rt, ctx, 1u, self + 0x34u);
    vfpu::unary(ctx, 0u, 2u, 9u, 4u);
    vfpu::unpack_ints(ctx, 3u, 0u, 0u, 2u);
    vfpu::unary(ctx, 0u, 7u, 1u, 4u);
    vfpu::load_scalar(rt, ctx, 2u, self + 0x38u);
    vfpu::int_to_float(ctx, 1u, 0u, 31u, 4u);
    vfpu::load_scalar(rt, ctx, 0u, data + 8u);
    vfpu::unary(ctx, 0u, 10u, 2u, 4u);
    vfpu::load_scalar(rt, ctx, 32u, data + 0xCu);
    const s32 count = (static_cast<s32>(added) >> 1) - 2;
    vfpu::unary(ctx, 0u, 2u, 1u, 4u);
    vfpu::unpack_ints(ctx, 3u, 0u, 0u, 2u);
    vfpu::binary(ctx, Binary::Add, 2u, 1u, 3u, 2u);
    vfpu::unary(ctx, 0u, 8u, 9u, 4u);
    // Where the two points still in flight are written back.
    u32 first_x = data;
    u32 first_y = data + 4u;
    u32 second_x = data + 8u;
    u32 second_y = data + 0xCu;
    vfpu::scale(ctx, 3u, 2u, 7u, 2u);
    vfpu::unary(ctx, 0u, 1u, 2u, 4u);
    vfpu::int_to_float(ctx, 4u, 0u, 31u, 4u);
    vfpu::binary(ctx, Binary::Add, 65u, 66u, 3u, 2u);
    vfpu::scale(ctx, 6u, 1u, 10u, 4u);
    vfpu::scale(ctx, 1u, 65u, 7u, 2u);
    if (count > 0) {
        u32 cursor = data + 0x10u;
        for (s32 i = 0; i != count;) {
            vfpu::load_scalar(rt, ctx, 3u, cursor);
            vfpu::load_scalar(rt, ctx, 35u, cursor + 4u);
            vfpu::unary(ctx, 0u, 0u, 4u, 4u);
            vfpu::float_to_int(ctx, 17u, 2u, 6u, 31u, 4u);
            ++i;
            vfpu::binary(ctx, Binary::Add, 0u, 4u, 1u, 2u);
            vfpu::binary(ctx, Binary::Mul, 5u, 6u, 6u, 4u);
            vfpu::pack_ints(ctx, 3u, 2u, 2u, 4u);
            vfpu::scale(ctx, 4u, 0u, 7u, 2u);
            vfpu::unary(ctx, 0u, 1u, 0u, 4u);
            vfpu::unpack_ints(ctx, 3u, 3u, 3u, 2u);
            vfpu::store_scalar(rt, ctx, 34u, cursor - 0xCu);
            vfpu::prefix(ctx, 0u, 0xFE4u);
            vfpu::min_max(ctx, 8u, 6u, 8u, 4u, true);
            vfpu::binary(ctx, Binary::Add, 65u, 64u, 4u, 2u);
            vfpu::store_scalar(rt, ctx, 2u, cursor - 0x10u);
            vfpu::binary(ctx, Binary::Add, 9u, 9u, 5u, 4u);
            cursor += 8u;
            vfpu::int_to_float(ctx, 4u, 3u, 31u, 4u);
            vfpu::scale(ctx, 6u, 1u, 10u, 4u);
            vfpu::scale(ctx, 1u, 65u, 7u, 2u);
        }
        second_y = cursor - 4u;
        first_x = cursor - 0x10u;
        first_y = cursor - 0xCu;
        second_x = cursor - 8u;
    }
    vfpu::unary(ctx, 0u, 0u, 4u, 4u);
    vfpu::float_to_int(ctx, 17u, 2u, 6u, 31u, 4u);
    vfpu::binary(ctx, Binary::Add, 0u, 4u, 1u, 2u);
    vfpu::binary(ctx, Binary::Mul, 3u, 6u, 6u, 4u);
    vfpu::pack_ints(ctx, 3u, 2u, 2u, 4u);
    vfpu::scale(ctx, 1u, 0u, 7u, 2u);
    vfpu::unary(ctx, 0u, 4u, 0u, 4u);
    vfpu::store_scalar(rt, ctx, 2u, first_x);
    vfpu::binary(ctx, Binary::Add, 3u, 9u, 3u, 4u);
    vfpu::binary(ctx, Binary::Add, 68u, 64u, 1u, 2u);
    vfpu::store_scalar(rt, ctx, 34u, first_y);
    vfpu::prefix(ctx, 0u, 0xFE4u);
    vfpu::min_max(ctx, 5u, 6u, 8u, 4u, true);
    vfpu::scale(ctx, 1u, 4u, 10u, 4u);
    vfpu::scale(ctx, 4u, 68u, 7u, 2u);
    vfpu::float_to_int(ctx, 17u, 0u, 1u, 31u, 4u);
    vfpu::binary(ctx, Binary::Mul, 2u, 1u, 1u, 4u);
    vfpu::prefix(ctx, 0u, 0xFE4u);
    vfpu::min_max(ctx, 1u, 1u, 5u, 4u, true);
    vfpu::pack_ints(ctx, 3u, 0u, 0u, 4u);
    vfpu::binary(ctx, Binary::Add, 3u, 3u, 2u, 4u);
    vfpu::store_scalar(rt, ctx, 0u, second_x);
    vfpu::store_scalar(rt, ctx, 32u, second_y);
    vfpu::load_quad(rt, ctx, 2u, self + 0x20u);
    vfpu::load_quad(rt, ctx, 0u, self + 0x10u);
    const u32 total = word(rt, self + 0x30u);
    vfpu::binary(ctx, Binary::Add, 3u, 3u, 2u, 4u);
    vfpu::store_quad(rt, ctx, 4u, self);
    vfpu::min_max(ctx, 1u, 1u, 0u, 4u, true);
    const u32 full = (static_cast<s32>(total) < 0x2274 ? 1u : 0u) ^ 1u;
    vfpu::store_quad(rt, ctx, 1u, self + 0x10u);
    vfpu::store_quad(rt, ctx, 3u, self + 0x20u);
    ctx.gpr[2] = full;
    ctx.gpr[3] = first_y;
    ctx.gpr[5] = first_x;
    ctx.gpr[6] = static_cast<u32>(count);
    ctx.gpr[7] = second_y;
    if (full != 0u) gt::tail_call(ctx, 0x08AD47E4u, {});
}

// Writes a3's two coordinates per vertex and a colour into a new block of a1 vertices of the display list and appends
// its draw commands: a0 the primitive, a1 the matrix, a2 the vertex count, t0 optional source colours.
void func_08B53EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6];
    const u32 matrix = ctx.gpr[5];
    u32 coordinates = ctx.gpr[7];
    u32 colours = ctx.gpr[8];
    ctx.gpr[9] = count;
    const u32 primitive = ctx.gpr[4];
    ctx.gpr[6] = primitive;
    if (count == 0u) return;
    const u32 state = 0x08D6CE00u;
    u32 vertices;
    if (colours != 0u) {
        const u32 top = word(rt, state + 0x60u);
        vertices = top - (count << 4);
        const u32 depth = std::bit_cast<u32>(ctx.fpr[12]);
        put(rt, state + 0x60u, vertices);
        vfpu::unary(ctx, 0u, 1u, 0u, 4u);
        vfpu::unary(ctx, 0u, 2u, 0u, 4u);
        vfpu::load_scalar(rt, ctx, 1u, matrix);
        vfpu::move_to(ctx, depth, 96u);
        vfpu::load_scalar(rt, ctx, 33u, matrix + 0xCu);
        vfpu::load_scalar(rt, ctx, 65u, matrix + 0x18u);
        vfpu::unary(ctx, 0u, 4u, 0u, 4u);
        vfpu::vector_init(ctx, 69u, 1u, true);
        vfpu::load_half(ctx, 4u, 0x5BF8u);
        vfpu::load_scalar(rt, ctx, 2u, matrix + 4u);
        vfpu::load_half(ctx, 36u, 0x5BF8u);
        vfpu::load_scalar(rt, ctx, 34u, matrix + 0x10u);
        vfpu::load_half(ctx, 68u, 0x5BF8u);
        vfpu::load_scalar(rt, ctx, 66u, matrix + 0x1Cu);
        vfpu::binary(ctx, Binary::Mul, 100u, 100u, 4u, 1u);
        vfpu::unary(ctx, 0u, 6u, 1u, 4u);
        vfpu::vector_init(ctx, 99u, 1u, false);
        if (static_cast<s32>(count) > 0) {
            u32 out = vertices;
            u32 done = 0u;
            do {
                vfpu::load_quad(rt, ctx, 0u, colours);
                vfpu::unary(ctx, 0u, 1u, 5u, 4u);
                vfpu::load_scalar(rt, ctx, 1u, coordinates);
                vfpu::unary(ctx, 4u, 0u, 0u, 4u);
                vfpu::load_scalar(rt, ctx, 33u, coordinates + 4u);
                ++done;
                vfpu::binary(ctx, Binary::Mul, 0u, 0u, 4u, 4u);
                vfpu::unary(ctx, 0u, 5u, 1u, 4u);
                colours += 0x10u;
                coordinates += 8u;
                vfpu::float_to_int(ctx, 16u, 0u, 0u, 23u, 4u);
                vfpu::pack_ints(ctx, 0u, 3u, 0u, 4u);
                vfpu::dot(ctx, 35u, 6u, 5u, 3u);
                vfpu::dot(ctx, 67u, 2u, 5u, 3u);
                vfpu::store_quad_left(rt, ctx, 3u, out + 0xCu);
                vfpu::store_quad_right(rt, ctx, 3u, out);
                out += 0x10u;
            } while (count != done);
        }
    } else {
        const u32 top = word(rt, state + 0x60u);
        vertices = top - (count << 4);
        put(rt, state + 0x60u, vertices);
        vfpu::unary(ctx, 0u, 1u, 0u, 4u);
        vfpu::load_scalar(rt, ctx, 2u, state + 0x2C4u);
        vfpu::load_scalar(rt, ctx, 0u, matrix);
        vfpu::load_scalar(rt, ctx, 32u, matrix + 0xCu);
        vfpu::load_scalar(rt, ctx, 64u, matrix + 0x18u);
        vfpu::vector_init(ctx, 98u, 1u, false);
        vfpu::load_scalar(rt, ctx, 1u, matrix + 4u);
        vfpu::vector_init(ctx, 67u, 1u, true);
        vfpu::load_scalar(rt, ctx, 33u, matrix + 0x10u);
        vfpu::load_scalar(rt, ctx, 65u, matrix + 0x1Cu);
        vfpu::unary(ctx, 0u, 4u, 0u, 4u);
        if (static_cast<s32>(count) > 0) {
            u32 out = vertices;
            u32 done = 0u;
            do {
                vfpu::unary(ctx, 0u, 0u, 3u, 4u);
                vfpu::load_scalar(rt, ctx, 0u, coordinates);
                vfpu::load_scalar(rt, ctx, 32u, coordinates + 4u);
                ++done;
                coordinates += 8u;
                vfpu::unary(ctx, 0u, 3u, 0u, 4u);
                vfpu::dot(ctx, 34u, 4u, 3u, 3u);
                vfpu::dot(ctx, 66u, 1u, 3u, 3u);
                vfpu::store_quad_left(rt, ctx, 2u, out + 0xCu);
                vfpu::store_quad_right(rt, ctx, 2u, out);
                out += 0x10u;
            } while (count != done);
        }
    }
    const u32 list = word(rt, state + 0x5Cu);
    const u32 base = 0x10000000u | ((vertices >> 24) << 16);
    const u32 draw = 0x04000000u | ((primitive & 7u) << 16) | (count & 0xFFFFu);
    const u32 address = 0x01000000u | (vertices & 0x00FFFFFFu);
    const u32 format = 0x1200019Cu;
    put(rt, list, base);
    put(rt, list + 4u, address);
    put(rt, list + 8u, format);
    put(rt, list + 0xCu, draw);
    put(rt, state + 0x5Cu, list + 0x10u);
    ctx.gpr[2] = list + 0x10u;
    ctx.gpr[3] = draw;
    ctx.gpr[4] = base;
    ctx.gpr[5] = address;
    ctx.gpr[6] = format;
    ctx.gpr[7] = list;
}

// Moves a2/4 packed points at a1 (four at a time, at least one block of five kept in flight) by the offset and scales at
// a0, in place; flushes past 0x2274.
void func_08AD4B78(Runtime &rt, AllegrexContext &ctx) {
    bool flush = false;
    {
        const u32 self = ctx.gpr[4];
        u32 data = ctx.gpr[5];
        const u32 added = ctx.gpr[6];
        const u32 previous = word(rt, self + 0x30u);
        vfpu::vector_init(ctx, 3u, 4u, false);
        vfpu::load_quad(rt, ctx, 1u, self);
        put(rt, self + 0x30u, previous + added);
        vfpu::load_quad(rt, ctx, 4u, data);
        vfpu::unpack_ints(ctx, 3u, 2u, 4u, 2u);
        vfpu::unary(ctx, 0u, 0u, 3u, 4u);
        vfpu::load_scalar(rt, ctx, 0u, self + 0x34u);
        vfpu::int_to_float(ctx, 2u, 2u, 31u, 4u);
        vfpu::load_scalar(rt, ctx, 3u, self + 0x38u);
        vfpu::unary(ctx, 0u, 11u, 0u, 4u);
        vfpu::unpack_ints(ctx, 3u, 4u, 68u, 2u);
        vfpu::unary(ctx, 0u, 13u, 3u, 4u);
        vfpu::binary(ctx, Binary::Add, 1u, 2u, 1u, 2u);
        vfpu::load_quad(rt, ctx, 6u, data + 0x10u);
        vfpu::int_to_float(ctx, 4u, 4u, 31u, 4u);
        vfpu::load_quad(rt, ctx, 7u, data + 0x20u);
        vfpu::unpack_ints(ctx, 3u, 8u, 6u, 2u);
        vfpu::scale(ctx, 0u, 1u, 11u, 2u);
        const gt::GuestFrame frame(ctx, 0x20u);
        vfpu::int_to_float(ctx, 8u, 8u, 31u, 4u);
        vfpu::store_quad(rt, ctx, 17u, frame.at(0x10u));
        vfpu::unpack_ints(ctx, 3u, 6u, 70u, 2u);
        vfpu::binary(ctx, Binary::Add, 65u, 66u, 0u, 2u);
        vfpu::store_quad(rt, ctx, 16u, frame.at(0u));
        vfpu::int_to_float(ctx, 6u, 6u, 31u, 4u);
        vfpu::load_quad(rt, ctx, 5u, data + 0x30u);
        vfpu::unpack_ints(ctx, 3u, 9u, 7u, 2u);
        vfpu::scale(ctx, 2u, 65u, 11u, 2u);
        const s32 points = static_cast<s32>(added) >> 2;
        vfpu::scale(ctx, 1u, 1u, 13u, 4u);
        const s32 rest = points - 5;
        vfpu::int_to_float(ctx, 9u, 9u, 31u, 4u);
        vfpu::load_quad(rt, ctx, 15u, data + 0x40u);
        vfpu::binary(ctx, Binary::Add, 2u, 4u, 2u, 2u);
        vfpu::float_to_int(ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 10u, 1u, 4u);
        vfpu::unpack_ints(ctx, 3u, 7u, 71u, 2u);
        vfpu::unary(ctx, 0u, 0u, 2u, 4u);
        vfpu::scale(ctx, 2u, 2u, 11u, 2u);
        vfpu::int_to_float(ctx, 7u, 7u, 31u, 4u);
        vfpu::unpack_ints(ctx, 3u, 3u, 69u, 2u);
        vfpu::binary(ctx, Binary::Add, 64u, 68u, 2u, 2u);
        vfpu::unpack_ints(ctx, 3u, 5u, 5u, 2u);
        vfpu::int_to_float(ctx, 14u, 3u, 31u, 4u);
        vfpu::scale(ctx, 1u, 64u, 11u, 2u);
        vfpu::scale(ctx, 0u, 0u, 13u, 4u);
        vfpu::int_to_float(ctx, 12u, 5u, 31u, 4u);
        vfpu::binary(ctx, Binary::Add, 1u, 8u, 1u, 2u);
        vfpu::float_to_int(ctx, 17u, 0u, 0u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 74u, 0u, 4u);
        vfpu::scale(ctx, 2u, 1u, 11u, 2u);
        vfpu::binary(ctx, Binary::Add, 65u, 72u, 2u, 2u);
        vfpu::scale(ctx, 0u, 65u, 11u, 2u);
        vfpu::scale(ctx, 17u, 1u, 13u, 4u);
        vfpu::binary(ctx, Binary::Add, 0u, 6u, 0u, 2u);
        vfpu::scale(ctx, 2u, 0u, 11u, 2u);
        vfpu::binary(ctx, Binary::Add, 64u, 70u, 2u, 2u);
        vfpu::scale(ctx, 1u, 64u, 11u, 2u);
        vfpu::scale(ctx, 16u, 0u, 13u, 4u);
        vfpu::binary(ctx, Binary::Add, 1u, 9u, 1u, 2u);
        vfpu::scale(ctx, 2u, 1u, 11u, 2u);
        vfpu::unary(ctx, 0u, 8u, 1u, 4u);
        vfpu::binary(ctx, Binary::Add, 72u, 73u, 2u, 2u);
        vfpu::scale(ctx, 0u, 72u, 11u, 2u);
        vfpu::binary(ctx, Binary::Add, 0u, 7u, 0u, 2u);
        vfpu::scale(ctx, 1u, 0u, 11u, 2u);
        vfpu::unary(ctx, 0u, 5u, 0u, 4u);
        vfpu::binary(ctx, Binary::Add, 69u, 71u, 1u, 2u);
        vfpu::scale(ctx, 0u, 69u, 11u, 2u);
        if (rest > 0) {
            const s32 limit = points - 4;
            ctx.gpr[3] = 1u;
            s32 done = 1;
            do {
                vfpu::float_to_int(ctx, 17u, 4u, 17u, 31u, 4u);
                vfpu::store_quad(rt, ctx, 10u, data);
                vfpu::scale(ctx, 17u, 8u, 13u, 4u);
                ++done;
                vfpu::binary(ctx, Binary::Add, 8u, 12u, 0u, 2u);
                vfpu::float_to_int(ctx, 17u, 2u, 16u, 31u, 4u);
                vfpu::scale(ctx, 16u, 5u, 13u, 4u);
                vfpu::scale(ctx, 0u, 8u, 11u, 2u);
                vfpu::binary(ctx, Binary::Add, 72u, 76u, 0u, 2u);
                vfpu::scale(ctx, 1u, 72u, 11u, 2u);
                vfpu::unpack_ints(ctx, 3u, 0u, 15u, 2u);
                vfpu::unpack_ints(ctx, 3u, 3u, 79u, 2u);
                vfpu::pack_ints(ctx, 3u, 10u, 4u, 4u);
                vfpu::binary(ctx, Binary::Add, 5u, 14u, 1u, 2u);
                vfpu::load_quad(rt, ctx, 15u, data + 0x50u);
                vfpu::int_to_float(ctx, 12u, 0u, 31u, 4u);
                data += 0x10u;
                vfpu::pack_ints(ctx, 3u, 74u, 2u, 4u);
                vfpu::scale(ctx, 0u, 5u, 11u, 2u);
                vfpu::binary(ctx, Binary::Add, 69u, 78u, 0u, 2u);
                vfpu::int_to_float(ctx, 14u, 3u, 31u, 4u);
                vfpu::scale(ctx, 0u, 69u, 11u, 2u);
            } while (limit != done);
            ctx.gpr[3] = static_cast<u32>(done);
        }
        vfpu::binary(ctx, Binary::Add, 0u, 12u, 0u, 2u);
        vfpu::store_quad(rt, ctx, 10u, data);
        vfpu::float_to_int(ctx, 17u, 1u, 16u, 31u, 4u);
        vfpu::unpack_ints(ctx, 3u, 6u, 15u, 2u);
        vfpu::unary(ctx, 0u, 2u, 0u, 4u);
        vfpu::scale(ctx, 0u, 0u, 11u, 2u);
        vfpu::int_to_float(ctx, 6u, 6u, 31u, 4u);
        vfpu::unpack_ints(ctx, 3u, 7u, 79u, 2u);
        vfpu::binary(ctx, Binary::Add, 66u, 76u, 0u, 2u);
        vfpu::float_to_int(ctx, 17u, 0u, 17u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 0u, 0u, 4u);
        vfpu::pack_ints(ctx, 3u, 64u, 1u, 4u);
        vfpu::scale(ctx, 4u, 66u, 11u, 2u);
        vfpu::store_quad(rt, ctx, 0u, data + 0x10u);
        vfpu::scale(ctx, 2u, 2u, 13u, 4u);
        vfpu::int_to_float(ctx, 7u, 7u, 31u, 4u);
        vfpu::binary(ctx, Binary::Add, 4u, 14u, 4u, 2u);
        vfpu::float_to_int(ctx, 17u, 2u, 2u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 2u, 2u, 4u);
        vfpu::scale(ctx, 3u, 8u, 13u, 4u);
        vfpu::unary(ctx, 0u, 1u, 4u, 4u);
        vfpu::scale(ctx, 4u, 4u, 11u, 2u);
        vfpu::scale(ctx, 5u, 5u, 13u, 4u);
        vfpu::float_to_int(ctx, 17u, 3u, 3u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 3u, 3u, 4u);
        vfpu::binary(ctx, Binary::Add, 65u, 78u, 4u, 2u);
        vfpu::float_to_int(ctx, 17u, 5u, 5u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 67u, 5u, 4u);
        vfpu::store_quad(rt, ctx, 3u, data + 0x20u);
        vfpu::scale(ctx, 0u, 65u, 11u, 2u);
        vfpu::scale(ctx, 1u, 1u, 13u, 4u);
        vfpu::binary(ctx, Binary::Add, 0u, 6u, 0u, 2u);
        vfpu::float_to_int(ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 66u, 1u, 4u);
        vfpu::store_quad(rt, ctx, 2u, data + 0x30u);
        vfpu::scale(ctx, 1u, 0u, 11u, 2u);
        vfpu::binary(ctx, Binary::Add, 64u, 70u, 1u, 2u);
        vfpu::scale(ctx, 2u, 64u, 11u, 2u);
        vfpu::scale(ctx, 0u, 0u, 13u, 4u);
        vfpu::binary(ctx, Binary::Add, 2u, 7u, 2u, 2u);
        vfpu::float_to_int(ctx, 17u, 0u, 0u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 0u, 0u, 4u);
        vfpu::scale(ctx, 3u, 2u, 11u, 2u);
        vfpu::binary(ctx, Binary::Add, 66u, 71u, 3u, 2u);
        vfpu::scale(ctx, 1u, 2u, 13u, 4u);
        vfpu::scale(ctx, 2u, 66u, 11u, 2u);
        vfpu::float_to_int(ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(ctx, 3u, 64u, 1u, 4u);
        vfpu::store_quad(rt, ctx, 0u, data + 0x40u);
        const u32 total = word(rt, self + 0x30u);
        const u32 full = (static_cast<s32>(total) < 0x2274 ? 1u : 0u) ^ 1u;
        vfpu::store_quad(rt, ctx, 2u, self);
        vfpu::load_quad(rt, ctx, 17u, frame.at(0x10u));
        vfpu::load_quad(rt, ctx, 16u, frame.at(0u));
        ctx.gpr[2] = full;
        ctx.gpr[5] = data;
        ctx.gpr[6] = static_cast<u32>(points);
        flush = full != 0u;
    }
    if (flush) gt::tail_call(ctx, 0x08AD47E4u, {});
}

} // namespace shape_batch_65
} // namespace gt::game

#define SHAPE65(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_65::name, gt::ReturnKind::kind)
SHAPE65(0x08B4E628u, func_08B4E628, Word);
SHAPE65(0x08B4F0B4u, func_08B4F0B4, Word);
SHAPE65(0x08B58134u, func_08B58134, Float);
SHAPE65(0x08B55FD0u, func_08B55FD0, DoubleWord);
SHAPE65(0x08AD4DF4u, func_08AD4DF4, Word);
SHAPE65(0x08B4F0BCu, func_08B4F0BC, Word);
SHAPE65(0x08B4F22Cu, func_08B4F22C, Word);
SHAPE65(0x08B56148u, func_08B56148, DoubleWord);
SHAPE65(0x08B4EF9Cu, func_08B4EF9C, DoubleWord);
SHAPE65(0x08B4E4FCu, func_08B4E4FC, DoubleWord);
SHAPE65(0x08AD4890u, func_08AD4890, DoubleWord);
SHAPE65(0x08AD49E8u, func_08AD49E8, DoubleWord);
SHAPE65(0x08B53EFCu, func_08B53EFC, DoubleWord);
SHAPE65(0x08AD4B78u, func_08AD4B78, Word);
