// Big function 0x08A09AFC (written by hand from the asm; allocation is reachable in the synthetic scene).
//
// a0 = a grid object (the same one 0x08A09648 shrinks) that keeps two std::vector<float> of knot positions (begin/end at
// +0xE8/+0xEC and +0xF4/+0xF8; the grid has size + 1 points on each axis) and a std::vector of 16-byte cells (each one a
// vector of 32-byte items plus a word) at +0x100; f12 = a position, clamped to [0, 1] (a NaN stays a NaN).
// It inserts the position into the second knot vector (0x08C139E8: insert(vector, position, &value)) at the first index i
// whose previous knot (0.0 for i = 0) is <= the position and whose knot is >= it, or at the end when the position lies
// past the last knot (and is <= 1.0), and not at all when no such place exists. Then it rebuilds the cell array with one
// more column (a temporary vector on the frame: sp+4 begin, sp+8 end, sp+0xC capacity, sp+0x10 a default cell, sp+0x20 the
// clamped position, sp+0x24 the length of the first vector + 1): the column the position landed in is copied twice, every
// other column once; the temporary is then assigned to +0x100 (0x08C12E58), its cells destroyed (0x08C12060) and its
// buffer freed (0x08B35254). Returns nothing (v0 is whatever the last call left).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A09AFC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kInsert = 0x08C139E8u;         // std::vector<float>::insert(this, position, const float *)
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

void insert_knot(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 knots = self + 0xF4u;
    GuestFrame frame(ctx, 0x70u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    const s32 outer_count = (static_cast<s32>(word(rt, self + 0xECu) - word(rt, self + 0xE8u)) >> 2) + 1;
    const u32 first_knot = word(rt, knots);
    const s32 count = static_cast<s32>(word(rt, knots + 4u) - first_knot) >> 2;

    float position = ctx.fpr[12];
    if (position < 0.0f) position = 0.0f;
    put(rt, sp(0x20u), std::bit_cast<u32>(position));
    put(rt, sp(0x24u), static_cast<u32>(outer_count));
    if (1.0f < position) {
        position = 1.0f;
        put(rt, sp(0x20u), std::bit_cast<u32>(position));
    }

    // Find the place: the loop ends at the first knot that is >= the position, behind a previous knot <= it.
    float previous = 0.0f;
    s32 place = 0;
    bool inserted = false;
    bool ran_out = false;
    if (count > 0) {
        for (;;) {
            const float knot = std::bit_cast<float>(word(rt, first_knot + static_cast<u32>(place) * 4u));
            if (previous <= position && position <= knot) {
                (void)call_set(rt, ctx, kInsert, {knots, word(rt, knots) + static_cast<u32>(place) * 4u, sp(0x20u)});
                inserted = true;
                break;
            }
            ++place;
            previous = knot;
            if (place == count) { ran_out = true; break; }
        }
    }
    // (`bnel s0, s7`: a negative length skips this insertion; an empty vector or an exhausted scan does it.)
    if (!inserted && (count == 0 || ran_out)) {
        if (previous <= position && position <= 1.0f)
            (void)call_set(rt, ctx, kInsert, {knots, word(rt, knots) + static_cast<u32>(count) * 4u, sp(0x20u)});
    }

    // The new column count is the knot vector's length + 1.
    const s32 width = (static_cast<s32>(word(rt, knots + 4u) - word(rt, knots)) >> 2) + 1;
    put(rt, sp(4u), 0u);
    put(rt, sp(8u), 0u);
    put(rt, sp(0xCu), 0u);
    const s32 rows = static_cast<s32>(word(rt, sp(0x24u)));
    const u32 cell_count = static_cast<u32>(rows) * static_cast<u32>(width);
    const u32 bytes = cell_count * 16u;
    const u32 stride = static_cast<u32>(rows) << 4;
    const u32 cells = call_set(rt, ctx, kMalloc, {0x10u, bytes}).v0;
    put(rt, sp(0xCu), cells + bytes);
    put(rt, sp(4u), cells);
    put(rt, sp(8u), cells);
    (void)call_set(rt, ctx, kCellInit, {sp(0x10u)});
    (void)call_set(rt, ctx, kFillCells, {cells, cell_count, sp(0x10u), sp(1u)});
    (void)call_set(rt, ctx, kCellDestroy, {sp(0x10u)});
    put(rt, sp(8u), bytes + word(rt, sp(4u)));

    // Cell (row r, column j) of the old grid sits at r * 16 + j * stride; the new grid copies column j to the same place
    // shifted by one extra column once the inserted column is passed, and the inserted column twice.
    const s32 old_columns = count + 1;
    for (s32 r = 0; r != rows && rows > 0; ++r) {
        if (old_columns <= 0) continue;
        u32 source = static_cast<u32>(r) << 4;
        u32 destination = source;
        for (s32 j = 0; j != old_columns; ++j) {
            (void)call_set(rt, ctx, kCellAssign,
                           {word(rt, sp(4u)) + destination, word(rt, self + 0x100u) + source});
            if (j == place) {
                destination += stride;
                (void)call_set(rt, ctx, kCellAssign,
                               {word(rt, sp(4u)) + destination, word(rt, self + 0x100u) + source});
            }
            source += stride;
            destination += stride;
        }
    }

    if (self + 0x100u != sp(4u)) (void)call_set(rt, ctx, kVectorAssign, {self + 0x100u, sp(4u)});
    (void)call_set(rt, ctx, kDestroyRange, {word(rt, sp(4u)), word(rt, sp(8u)), sp(0u)});
    if (word(rt, sp(4u)) != 0u) (void)call_set(rt, ctx, kFree, {word(rt, sp(4u))});
}

} // namespace

void func_08A09AFC(Runtime &rt, AllegrexContext &ctx) { insert_knot(rt, ctx); }

} // namespace big_08A09AFC
} // namespace gt::game

GT_DECOMP(0x08A09AFCu, gt::game::big_08A09AFC::func_08A09AFC, gt::ReturnKind::Void);
