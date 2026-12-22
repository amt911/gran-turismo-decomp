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

// Zeroes the 4x4 matrix at a0 (vmzero.q M000, stored column by column, the fourth first).
void func_08B4E630(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    gt::vfpu::matrix_init(ctx, 0x00u, 4u, 6u);
    gt::vfpu::store_quad(rt, ctx, 0x03u, out + 0x30u);
    gt::vfpu::store_quad(rt, ctx, 0x00u, out);
    gt::vfpu::store_quad(rt, ctx, 0x01u, out + 0x10u);
    gt::vfpu::store_quad(rt, ctx, 0x02u, out + 0x20u);
}

// Five floats (f12..f16): f16 scales the colour (f12, f13, f14, f15) in the VFPU, then 0x08B57DF4 packs it.
void func_08B57E10(Runtime &, AllegrexContext &ctx) {
    const u32 first = std::bit_cast<u32>(ctx.fpr[12]);
    const u32 second = std::bit_cast<u32>(ctx.fpr[13]);
    const u32 third = std::bit_cast<u32>(ctx.fpr[14]);
    const u32 fourth = std::bit_cast<u32>(ctx.fpr[15]);
    const u32 factor = std::bit_cast<u32>(ctx.fpr[16]);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    gt::vfpu::move_to(ctx, factor, 0x00u);
    gt::vfpu::move_to(ctx, first, 0x01u);
    gt::vfpu::move_to(ctx, second, 0x21u);
    gt::vfpu::move_to(ctx, third, 0x41u);
    gt::vfpu::move_to(ctx, fourth, 0x61u);
    gt::vfpu::scale(ctx, 0x00u, 0x01u, 0x00u, 4u);
    tail_call(ctx, 0x08B57DF4u, {third, fourth, factor});
}

// Loads the vector at 0x08CB6A40 and tail calls 0x08B54104 with the state block's words +0xFE0 / +0xFE4 and the
// state's signed halfword +0x136 times the float at 0x08CB6194.
void func_08B54180(Runtime &rt, AllegrexContext &ctx) {
    const u32 half = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(0x08D6CF36u))));
    ctx.gpr[3] = 0x08D6CE00u;
    ctx.gpr[6] = word(rt, 0x08D6DDE4u);
    ctx.gpr[5] = word(rt, 0x08D6DDE0u);
    ctx.gpr[2] = 0x08CB0000u;
    gt::vfpu::load_quad(rt, ctx, 0x00u, 0x08CB6A40u);
    const float count = static_cast<float>(static_cast<s32>(half));
    ctx.fpr[0] = std::bit_cast<float>(half);
    ctx.fpr[1] = count;
    ctx.fpr[12] = psp_mul(count, float_at(rt, 0x08CB6194u));
    tail_call(ctx, 0x08B54104u, {});
}

// a0 = the object, a1 = a slot index (40-byte records at +0x19C): the slot's position is the point in C000 through
// the 3x3 part of the matrix at [a0 + 0xFE0]; marks the slot set (+0x26, +0x27) and the object dirty (0x400).
void func_08B578E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = self + ctx.gpr[5] * 40u + 0x19Cu;
    const u32 matrix = word(rt, self + 0xFE0u);
    gt::vfpu::load_quad(rt, ctx, 0x04u, matrix);
    gt::vfpu::load_quad(rt, ctx, 0x05u, matrix + 0x10u);
    gt::vfpu::load_quad(rt, ctx, 0x06u, matrix + 0x20u);
    gt::vfpu::transform(ctx, 0x01u, 0x24u, 0x00u, 3u, 3u);
    rt.memory().store8(slot + 0x26u, 1u);
    gt::vfpu::store_scalar(rt, ctx, 0x01u, slot + 0x18u);
    gt::vfpu::store_scalar(rt, ctx, 0x21u, slot + 0x1Cu);
    rt.memory().store8(slot + 0x27u, 1u);
    gt::vfpu::store_scalar(rt, ctx, 0x41u, slot + 0x20u);
    const u32 flags = word(rt, self + 0x6Cu) | 0x400u;
    ctx.gpr[5] = slot;
    ctx.gpr[2] = flags;
    put(rt, self + 0x6Cu, flags);
}

// a0 = the object, a1 = a matrix: copies it to the current entry ([a0 + 0xD00 + 4 * [a0 + 0xD10]]) and merges the
// dirty bits of +0xD20 / +0xD24 into +0xD18 / +0xD1C.
void func_08B56804(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 depth = word(rt, self + 0xD10u);
    u32 low = word(rt, self + 0xD18u);
    u32 high = word(rt, self + 0xD1Cu);
    const u32 extraLow = word(rt, self + 0xD20u);
    const u32 extraHigh = word(rt, self + 0xD24u);
    low |= extraLow;
    high |= extraHigh;
    for (u32 column = 0u; column < 4u; ++column) gt::vfpu::load_quad(rt, ctx, column, source + 0x10u * column);
    put(rt, self + 0xD18u, low);
    put(rt, self + 0xD1Cu, high);
    const u32 target = word(rt, depth * 4u + self + 0xD00u);
    for (u32 column = 0u; column < 4u; ++column) gt::vfpu::store_quad(rt, ctx, column, target + 0x10u * column);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// a0 = the object: copies the matrix at [a0 + 0xD00] to +0x700 and sets the dirty bits 0x01C001C0 / 0x01C00180.
void func_08B56A30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 high = word(rt, self + 0xD1Cu);
    u32 low = word(rt, self + 0xD18u);
    const u32 source = word(rt, self + 0xD00u);
    for (u32 column = 0u; column < 4u; ++column) gt::vfpu::load_quad(rt, ctx, column, source + 0x10u * column);
    low |= 0x01C001C0u;
    high |= 0x01C00180u;
    gt::vfpu::store_quad(rt, ctx, 0x00u, self + 0x700u);
    put(rt, self + 0xD18u, low);
    gt::vfpu::store_quad(rt, ctx, 0x01u, self + 0x710u);
    gt::vfpu::store_quad(rt, ctx, 0x02u, self + 0x720u);
    put(rt, self + 0xD1Cu, high);
    gt::vfpu::store_quad(rt, ctx, 0x03u, self + 0x730u);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// func_08B56804 for a source that need not be 16-byte aligned: sixteen lv.s.
void func_08B56858(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 depth = word(rt, self + 0xD10u);
    u32 low = word(rt, self + 0xD18u);
    u32 high = word(rt, self + 0xD1Cu);
    const u32 extraLow = word(rt, self + 0xD20u);
    const u32 extraHigh = word(rt, self + 0xD24u);
    const u32 target = word(rt, depth * 4u + self + 0xD00u);
    low |= extraLow;
    high |= extraHigh;
    for (u32 column = 0u; column < 4u; ++column)
        for (u32 row = 0u; row < 4u; ++row)
            gt::vfpu::load_scalar(rt, ctx, column + row * 0x20u, source + 0x10u * column + 4u * row);
    put(rt, self + 0xD18u, low);
    put(rt, self + 0xD1Cu, high);
    for (u32 column = 0u; column < 4u; ++column) gt::vfpu::store_quad(rt, ctx, column, target + 0x10u * column);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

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

// (a0, out, a2, a3, t0): the matrix 0x08B56FAC(a0, t0, a3 & 0xFF) returns, written to the unaligned `out`, as it is
// when the low byte of a2 is 0, else transposed.
void func_08B566F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 transpose = ctx.gpr[6] & 0xFFu;
    const u32 source = ctx.gpr[8];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[5] = source;
    ctx.gpr[6] = flag;
    const u32 matrix = call(rt, ctx, 0x08B56FACu, {self, source, flag});
    for (u32 column = 0u; column < 4u; ++column) gt::vfpu::load_quad(rt, ctx, column, matrix + 0x10u * column);
    // C000.. are registers 0..3, the rows R000.. are 0x20..0x23.
    const u32 first = transpose != 0u ? 0x20u : 0x00u;
    for (u32 line = 0u; line < 4u; ++line) {
        gt::vfpu::store_quad_left(rt, ctx, first + line, out + 0x10u * line + 0xCu);
        gt::vfpu::store_quad_right(rt, ctx, first + line, out + 0x10u * line);
    }
}

// a1 = an unaligned matrix: loads it into the VFPU (lwl / lwr, mtv) and tail calls func_08B5661C.
void func_08B56530(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[5];
    for (u32 column = 0u; column < 4u; ++column) {
        for (u32 row = 0u; row < 4u; ++row) {
            const u32 address = source + 0x10u * column + 4u * row;
            u32 value = rt.memory().load_word_left(address + 3u, ctx.gpr[1]);
            value = rt.memory().load_word_right(address, value);
            ctx.gpr[1] = value;
            gt::vfpu::move_to(ctx, value, column + row * 0x20u);
        }
    }
    tail_call(ctx, 0x08B5661Cu, {});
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

SHAPE60(0x08B4E630u, func_08B4E630, Void);
SHAPE60(0x08B57E10u, func_08B57E10, Word);
SHAPE60(0x08B54180u, func_08B54180, Word);
SHAPE60(0x08B578E8u, func_08B578E8, Word);
SHAPE60(0x08B56804u, func_08B56804, DoubleWord);
SHAPE60(0x08B56A30u, func_08B56A30, DoubleWord);
SHAPE60(0x08B56858u, func_08B56858, DoubleWord);
SHAPE60(0x08B57860u, func_08B57860, Word);
SHAPE60(0x08B566F8u, func_08B566F8, Word);
SHAPE60(0x08B56530u, func_08B56530, Word);
SHAPE60(0x08AD47E4u, func_08AD47E4, Void);
