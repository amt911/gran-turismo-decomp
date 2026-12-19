// Big function 0x08A09648 (written by hand from the asm; allocation is reachable in the synthetic scene).
//
// a0 = a grid object that keeps two std::vector<int> of cell sizes (begin/end/capacity at +0xE8/+0xEC/+0xF0 and
// +0xF4/+0xF8/+0xFC; the grid has size + 1 points on each axis) and a std::vector of 16-byte cells (each one a vector of
// 32-byte items plus a word, built by 0x089FA09C, copied by 0x089FB570) at +0x100, a1 = the index of the size entry
// to remove. It removes the row after the size entry in the first vector.
// The new cell array is built in a temporary vector on the frame (sp+4 begin, sp+8 end, sp+0xC capacity; sp+0x10 a
// default cell, sp+0x20 the old row length (inner)) from 0x08B35840 (align 0x10), every cell is filled with the default, the
// kept cells are copied over it, then the temporary is assigned to +0x100 (0x08C12E58), its cells destroyed (0x08C12060)
// and its buffer freed (0x08B35254).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A09648 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kErase = 0x08C12584u;          // std::vector<int>::erase(vector *, int *position)
constexpr u32 kMalloc = 0x08B35840u;         // (alignment, size)
constexpr u32 kFree = 0x08B35254u;
constexpr u32 kCellInit = 0x089FA09Cu;       // default cell (this)
constexpr u32 kCellDestroy = 0x089F9B74u;    // (this)
constexpr u32 kCellAssign = 0x089FB570u;     // (dst, src): copy assignment, returns dst
constexpr u32 kFillCells = 0x08C1251Cu;      // (first, count, const cell *): construct `count` copies
constexpr u32 kVectorAssign = 0x08C12E58u;   // std::vector<cell>::operator=(this, other)
constexpr u32 kDestroyRange = 0x08C12060u;   // (first, last, allocator): destroy the cells

// A guest `jal` with its argument registers set as the original sets them before the `jal`; what the call does not
// pass keeps the value the context holds. Afterwards v0 / v1 are the callee's.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void remove_row(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x60u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    // The grid has `outer` points along the first vector and `inner` along the second (one more than each size).
    const s32 outer = static_cast<s32>((word(rt, self + 0xECu) - word(rt, self + 0xE8u))) / 4 + 1;
    const s32 inner = static_cast<s32>(word(rt, self + 0xF8u) - word(rt, self + 0xF4u)) / 4 + 1;
    put(rt, sp(0x20u), static_cast<u32>(outer));
    (void)call_set(rt, ctx, kErase, {self + 0xE8u, word(rt, self + 0xE8u) + static_cast<u32>(index) * 4u});
    // After the erase the first vector has one point fewer: `rows` points along it, `inner` rows of them.
    const s32 rows = static_cast<s32>(word(rt, self + 0xECu) - word(rt, self + 0xE8u)) / 4 + 1;
    put(rt, sp(4u), 0u);
    put(rt, sp(8u), 0u);
    put(rt, sp(0xCu), 0u);
    const u32 count = static_cast<u32>(inner) * static_cast<u32>(rows);
    const u32 bytes = count * 16u;
    const u32 cells = call_set(rt, ctx, kMalloc, {0x10u, bytes}).v0;
    put(rt, sp(0xCu), cells + bytes);
    put(rt, sp(4u), cells);
    put(rt, sp(8u), cells);
    (void)call_set(rt, ctx, kCellInit, {sp(0x10u)});
    (void)call_set(rt, ctx, kFillCells, {cells, count, sp(0x10u), sp(1u)});
    (void)call_set(rt, ctx, kCellDestroy, {sp(0x10u)});
    put(rt, sp(8u), bytes + word(rt, sp(4u)));

    // Cell (i, j) lives at i * width + j (16 bytes each); the old rows are one cell longer and the new row skips the
    // old cell after `index`.
    for (s32 i = 0; i != inner; ++i) {
        if (rows <= 0) continue;
        u32 destination = static_cast<u32>(i) * static_cast<u32>(rows) * 16u;
        const u32 base = static_cast<u32>(i) * word(rt, sp(0x20u));
        u32 column = 0u;
        for (s32 j = 0; j != rows; ++j) {
            (void)call_set(rt, ctx, kCellAssign,
                           {word(rt, sp(4u)) + destination, word(rt, self + 0x100u) + ((column + base) << 4)});
            column += (j == index ? 1u : 0u) + 1u;
            destination += 16u;
        }
    }

    // The temporary vector goes into +0x100 (never the same object), then its cells and its buffer are released.
    if (self + 0x100u != sp(4u)) (void)call_set(rt, ctx, kVectorAssign, {self + 0x100u, sp(4u)});
    (void)call_set(rt, ctx, kDestroyRange, {word(rt, sp(4u)), word(rt, sp(8u)), sp(0u)});
    if (word(rt, sp(4u)) != 0u) (void)call_set(rt, ctx, kFree, {word(rt, sp(4u))});
}

} // namespace

void func_08A09648(Runtime &rt, AllegrexContext &ctx) { remove_row(rt, ctx); }

} // namespace big_08A09648
} // namespace gt::game

GT_DECOMP(0x08A09648u, gt::game::big_08A09648::func_08A09648, gt::ReturnKind::Void);
