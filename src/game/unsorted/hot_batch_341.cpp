// Hot batch 341: the graphics library's matrix-stack helpers (a state block with a table of matrix pointers at +0xD00, the
// stack index at +0xD10, dirty-flag words at +0xD18 / +0xD1C and the words they are merged from at +0xD20 / +0xD24), written
// as structured C from `tools.disasm` and verified by synthetic cases. The VFPU is touched only through include/gt/vfpu.hpp,
// operation by operation, because the harness compares the register file.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_341 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
namespace v = gt::vfpu;

constexpr u32 kSlotTable = 0xD00u;   // pointers to the matrices of the stack (and, at +4 / +8 / +0xC, to three more)
constexpr u32 kStackIndex = 0xD10u;
constexpr u32 kPendingLow = 0xD18u;
constexpr u32 kPendingHigh = 0xD1Cu;
constexpr u32 kMergeLow = 0xD20u;
constexpr u32 kMergeHigh = 0xD24u;

// A guest call; afterwards v0 / v1 hold its results, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The matrix the stack index points at: *(block + 0xD00 + index * 4).
u32 current_matrix(Runtime &rt, u32 block) { return word(rt, block + (word(rt, block + kStackIndex) << 2) + kSlotTable); }

// lv.q C<m>00 .. C<m>30 from four consecutive quads.
void load_matrix(Runtime &rt, AllegrexContext &ctx, unsigned matrix, u32 address) {
    for (unsigned column = 0u; column < 4u; ++column) v::load_column(rt, ctx, matrix, column, address + 16u * column);
}
// sv.q C<m>00 .. C<m>30 to four consecutive quads.
void store_columns(Runtime &rt, AllegrexContext &ctx, unsigned matrix, u32 address) {
    for (unsigned column = 0u; column < 4u; ++column) v::store_quad(rt, ctx, matrix * 4u + column, address + 16u * column);
}
// sv.q R<m>00 .. R<m>30 (the rows of matrix m, i.e. its transpose) to four consecutive quads.
void store_rows(Runtime &rt, AllegrexContext &ctx, unsigned matrix, u32 address) {
    for (unsigned row = 0u; row < 4u; ++row) v::store_quad(rt, ctx, 0x20u + matrix * 4u + row, address + 16u * row);
}

// Merges the pending words (+0xD18 / +0xD1C) with the ones at +0xD20 / +0xD24 and stores the result back; v0 / v1 keep them.
void merge_pending(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 low = word(rt, block + kPendingLow) | word(rt, block + kMergeLow);
    const u32 high = word(rt, block + kPendingHigh) | word(rt, block + kMergeHigh);
    put(rt, block + kPendingLow, low);
    put(rt, block + kPendingHigh, high);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// When `bit` of the pending word +0xD1C is set: clears it, multiplies the matrices *(block + left) x *(block + right) (as
// vmmul M000, E200, M100) into block + destination. v0 is block + destination either way.
void product_when_pending(Runtime &rt, AllegrexContext &ctx, u32 bit, u32 destination, u32 left, u32 right) {
    const u32 block = ctx.gpr[4];
    const u32 flags = word(rt, block + kPendingHigh);
    ctx.gpr[2] = block + destination;
    ctx.gpr[3] = flags & bit;
    if ((flags & bit) == 0u) return;
    const u32 left_matrix = word(rt, block + left);
    const u32 right_matrix = word(rt, block + right);
    put(rt, block + kPendingHigh, flags & ~bit);
    load_matrix(rt, ctx, 2u, left_matrix);
    load_matrix(rt, ctx, 1u, right_matrix);
    v::matrix_multiply(ctx, 0u, 0x28u, 4u, 4u);
    store_columns(rt, ctx, 0u, block + destination);
}

// 0x08B5A558 (w = 1) and 0x08B5A5E0 (w = 0): the same for a point a2 and the matrix 0x08B56FAC gives for (a0 = matrix, t0 != 0), with the
// plain matrix (vtfm4 M100) when a3 is non-zero and the transpose (E100, after the plain one has run) otherwise.
void transform_point(Runtime &rt, AllegrexContext &ctx, bool homogeneous_one) {
    const u32 matrix_source = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    const u32 point = ctx.gpr[6];
    const u32 plain = ctx.gpr[7] & 0xFFu;
    const u32 flag = ctx.gpr[8] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[6] = flag != 0u ? 1u : 0u;
    const u32 matrix = call(rt, ctx, 0x08B56FACu, {kGuCommandBlock, matrix_source, flag != 0u ? 1u : 0u});
    load_matrix(rt, ctx, 1u, matrix);
    v::load_scalar(rt, ctx, 0x00u, point);
    v::load_scalar(rt, ctx, 0x20u, point + 4u);
    v::load_scalar(rt, ctx, 0x40u, point + 8u);
    v::vector_init(ctx, 0x60u, 1u, homogeneous_one);
    v::transform(ctx, 1u, 0x04u, 0u, 4u, 4u);
    if (plain == 0u) v::transform(ctx, 1u, 0x24u, 0u, 4u, 4u);
    v::store_quad_left(rt, ctx, 1u, target + 0xCu);
    v::store_quad_right(rt, ctx, 1u, target);
}
} // namespace
} // namespace hot_batch_341
} // namespace gt::game

#define HOT341(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_341::name, gt::ReturnKind::kind)
