// New batch (main session 331): func_089EA1C0, written from `tools.disasm` by hand.
//
// func_089EA1C0(self = a0, owner = a1) is the visible-cell update of a scrolling grid ("canvas"): it keeps a window of
// cells (rows self[0x1C0]..self[0x1C4], columns self[0x1B8]..self[0x1BC]) over a grid of self[0x154] x self[0x158] cells,
// each cell fetched with func_089E4DE0(self, column, row). Four steps:
//   1. a flagged (self[0x1DC]) range is rebuilt cell by cell (func_089E4DE0 + func_089E75AC(self, cell, 0)), and a range
//      that ended up empty is reset to columns/rows -1..0;
//   2. the two shapes the update follows (self[0x1A8] as the state: -1 first time, 0 rebuilt, -2 done) get the size of
//      the selected cell's column (self[0x160] x self[0x138], self[0x164] x self[0x13C]) at +0x18 / +0x1C;
//   3. the two scroll axes (X at self[0x194], Y at self[0x198]) move toward func_089E5724 / func_089E55E4 by at most one
//      step per frame (func_089E56D4 / func_089E4E3C), or are interpolated by func_089E5B5C, and the resulting window
//      (columns around the X position from func_089E4EA0's count, rows around the Y position from func_089E4EC8's) is
//      remembered as the previous window (self[0x1C8]..self[0x1D4]);
//   4. the cells of the new window are updated: ones that were already visible count down through func_089E716C and go
//      through func_089E7020, new ones are marked with func_089E75AC(self, cell, 1) and their geometry set
//      (func_089E83A4 / func_089E8340, func_089E5B5C, func_089E82BC / func_089E8238, func_089E6D0C); the cells of the
//      old window the new one no longer covers are released the same way. Then the three delegates self[0x188], self[0x184]
//      and self[0x18C] (owner's object from owner + 0x14, func_0899C97C / func_0897783C) get their value (10, 20 and the
//      selected cell id).
//
// Every window range is compared with `slt` (signed), as the original does. The two range computations store the integer
// result with `sw` on one arm and the raw bits of its `trunc.w.s` conversion with `swc1` on the other; both are kept as
// the asm writes them (`ctx.fpu_float_to_word` gives the bits). The delay slot of a `jal` / `jalr` runs BEFORE the call,
// a `beql` / `bnel` / `bgezl` / `bltzl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot
// of a non-likely branch on both paths. The callee-saved registers (s0-s7, fp, f20-f30) are never written: the original
// restores them from its frame, so keeping the entry values is the same and no SavedRegs is needed; the locals that live
// in them are C++ variables, and the frame (0xA0 bytes) is the original's (`GuestFrame`, offsets as in the original).
// v0 is set as the original leaves it on every exit.
//
// Arguments (synthetic-case shapes, /tmp/claude-1000/shapes_main331.txt): a0 is the object (fields up to the byte at
// +0x1DC, so 0x1E0 bytes; the window fields +0x1B8..+0x1C4 and the counts +0x154 / +0x158 are small on purpose so the
// loops stay inside the grid); a1 is a two-level object whose word at +0x14 is handed to func_0897783C (a1 itself is
// passed to func_0899C97C).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_331 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// MIPS `slt`: all the range comparisons of this function are signed.
inline bool less(u32 a, u32 b) { return static_cast<s32>(a) < static_cast<s32>(b); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline float as_float(s32 value) { return static_cast<float>(value); }

// A guest call whose results stay in the registers like the original's (v0 / v1 / f0).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with the argument registers the original sets before the `jal` (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in $f12-$f15.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}

// The ownership dance the compiler emits around a smart-pointer member, three times below: `holder_slot` (a frame slot)
// holds the object whose +0x14 is the pointer; a zero object is built by func_08A98A70(&temp), func_08A5BAD8 and
// func_08A5B9EC first (func_08A5BB7C names the null case). func_08A85B1C(&scratch, cell) builds the value object, then it
// goes through func_08B8A03C when the two words at +4 / +8 are equal (the append case) or through func_08A76ABC and a
// +4 store otherwise; the scratch is released with func_08A5B9EC either way.
void hold_cell(Runtime &rt, AllegrexContext &ctx, u32 holder_slot, u32 temp_slot, u32 scratch_slot, u32 cell) {
    u32 holder = word(rt, holder_slot);
    if (holder == 0u) {
        (void)call_set(rt, ctx, 0x08A98A70u, {temp_slot});
        (void)call_set(rt, ctx, 0x08A5BAD8u, {holder_slot, word(rt, temp_slot)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {temp_slot});
        holder = word(rt, holder_slot);
        if (holder == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7C84u});
    }
    holder += 0x14u;
    (void)call_set(rt, ctx, 0x08A85B1Cu, {scratch_slot, cell});
    u32 target = word(rt, holder + 4u);
    const u32 limit = word(rt, holder + 8u);
    if (target == limit) {
        (void)call_set(rt, ctx, 0x08B8A03Cu, {holder, target, scratch_slot});
    } else {
        if (target != 0u) {
            (void)call_set(rt, ctx, 0x08A76ABCu, {target, scratch_slot});
            target = word(rt, holder + 4u);
        }
        put(rt, holder + 4u, target + 4u);
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {scratch_slot});
}

} // namespace
} // namespace new_batch_main_331
} // namespace gt::game

#define NEW331(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_331::name, gt::ReturnKind::kind)
