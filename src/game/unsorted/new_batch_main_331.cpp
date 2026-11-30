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

void func_089EA1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    GuestFrame frame(ctx, 0xA0u);

    // ---- 0x1DC: a flagged window is rebuilt cell by cell, then an empty one is reset.
    if (rt.memory().load8(self + 0x1DCu) != 0u) {
        rt.memory().store8(self + 0x1DCu, 0u);
        u32 row = word(rt, self + 0x1C0u);
        u32 row_end = word(rt, self + 0x1C4u);
        if (!less(row_end, row)) {
            u32 column_end = word(rt, self + 0x1BCu);
            u32 column = word(rt, self + 0x1B8u);
            for (;;) {
                if (!less(column_end, column)) {
                    for (;;) {
                        const u32 cell = call_set(rt, ctx, 0x089E4DE0u, {self, column, row});
                        (void)call_set(rt, ctx, 0x089E75ACu, {self, cell, 0u});
                        column_end = word(rt, self + 0x1BCu);
                        ++column;
                        if (less(column_end, column)) {
                            row_end = word(rt, self + 0x1C4u);
                            ++row;
                            break;
                        }
                    }
                } else {
                    ++row;
                }
                if (less(row_end, row)) break;
                column = word(rt, self + 0x1B8u);
            }
        }
        if (less(row_end, row)) {
            put(rt, self + 0x1BCu, 0xFFFFFFFFu);
            put(rt, self + 0x1C4u, 0xFFFFFFFFu);
            put(rt, self + 0x1B8u, 0u);
            put(rt, self + 0x1C0u, 0u);
        }
    }

    // ---- 0x1A8: the two shapes that follow the selected cell keep its column size at +0x18 / +0x1C.
    const u32 state_word = word(rt, self + 0x1A8u);
    const s32 state = static_cast<s32>(state_word);
    if (state >= 0 || state == -1) {
        if (state >= 0) (void)call_set(rt, ctx, 0x089E7C4Cu, {self, state_word});
        put_float(rt, self + 0x194u, call_setf(rt, ctx, 0x089E5724u, {self}, {}).f0);
        const float second = call_setf(rt, ctx, 0x089E55E4u, {self}, {}).f0;
        const u32 index = word(rt, self + 0x19Cu);
        put_float(rt, self + 0x198u, second);
        if (!less(index, 0u)) {
            const u32 first_slot = call_set(rt, ctx, 0x089E5814u, {self, index});
            put_float(rt, first_slot + 0x18u, psp_mul(float_at(rt, self + 0x160u), float_at(rt, self + 0x138u)));
            const u32 second_slot = call_set(rt, ctx, 0x089E5814u, {self, index});
            put_float(rt, second_slot + 0x1Cu, psp_mul(float_at(rt, self + 0x164u), float_at(rt, self + 0x13Cu)));
        }
        put(rt, self + 0x1A8u, 0xFFFFFFFEu);
    }

    // ---- 0x38C: the frame's time scale, then the early out when no cell is selected.
    const float scale = float_at(rt, self + 0x134u);
    const float slice = psp_mul(scale, call_setf(rt, ctx, 0x089A8E94u, {owner}, {}).f0);
    const u32 selected = word(rt, self + 0x19Cu);
    if (!less(selected, 0u)) {
        // 0x3A0: the step of one cell plus its half extent, and the four window edges func_0899A9E4 fills.
        const float x_step = float_at(rt, self + 0x160u) + as_float(signed_half(rt, self + 0x128u));
        const float y_step = float_at(rt, self + 0x164u) + as_float(signed_half(rt, self + 0x12Au));
        (void)call_set(rt, ctx,
                       0x0899A9E4u, {self, frame.at(0x20u), frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu)});

        // 0x3E0: one-frame steps for both axes (f20 / f21) and the current X.
        const float x_max = call_keep(rt, ctx, 0x089E56D4u, {self}, {}).f0;
        const float x_turned = call_keep(rt, ctx, 0x089E556Cu, {self}, {}).f0;
        const float x_now = call_setf(rt, ctx, 0x089E5724u, {self}, {}).f0;
        const float x_old = float_at(rt, self + 0x194u);
        if (x_now != x_old) {
            const float delta = x_old - x_now;
            if (x_max < delta) {
                put_float(rt, self + 0x194u, x_now + x_max);
            } else if (delta < -x_max) {
                put_float(rt, self + 0x194u, x_now - x_max);
            } else {
                put_float(rt, self + 0x194u,
                          call_setf(rt, ctx, 0x089E5B5Cu, {self},
                                    {x_now, x_old, float_at(rt, self + 0x160u), slice})
                              .f0);
            }
        }
        const u32 x_target = call_keep(rt, ctx, 0x08994810u, {self}, {}).v0;
        if (x_target != 0u) {
            (void)call_setf(rt, ctx, 0x08A0E918u, {x_target},
                            {-float_at(rt, self + 0x194u), x_max, x_turned, float_at(rt, self + 0x160u)});
        }

        // 0x488: the previous column range, then the new one from the geometry (or the whole grid on a wrap).
        put(rt, self + 0x1C8u, word(rt, self + 0x1B8u));
        put(rt, self + 0x1CCu, word(rt, self + 0x1BCu));
        if (x_turned < x_max) {
            put(rt, self + 0x1B8u, 0u);
            put(rt, self + 0x1BCu, word(rt, self + 0x154u) - 1u);
        } else {
            const u32 count = call_set(rt, ctx, 0x089E4EA0u, {self});
            const float x_position = float_at(rt, self + 0x194u);
            const float first_edge = -x_position - as_float(static_cast<s32>(word(rt, frame.at(0x20u))));
            const float second_edge =
                (x_max - x_position) + as_float(static_cast<s32>(word(rt, frame.at(0x24u))));
            const float span = psp_mul(x_step, as_float(static_cast<s32>(count))) + float_at(rt, self + 0x160u);
            if (span < first_edge) {
                put(rt, self + 0x1B8u, count + ctx.fpu_float_to_word((first_edge - span) / x_step, 1u) + 1u);
            } else {
                put(rt, self + 0x1B8u, ctx.fpu_float_to_word(first_edge / x_step, 1u));
            }
            if (span < second_edge) {
                const u32 truncated = ctx.fpu_float_to_word((second_edge - span) / x_step, 1u);
                const u32 again = call_set(rt, ctx, 0x089E4EA0u, {self});
                put(rt, self + 0x1BCu, truncated + again + 1u);
            } else {
                put(rt, self + 0x1BCu, ctx.fpu_float_to_word(second_edge / x_step, 1u));
            }
            if (static_cast<s32>(word(rt, self + 0x1B8u)) < 0) put(rt, self + 0x1B8u, 0u);
            if (!less(word(rt, self + 0x1BCu), word(rt, self + 0x154u))) {
                put(rt, self + 0x1BCu, word(rt, self + 0x154u) - 1u);
            }
        }

        // 0x590: the same for the Y axis.
        const float y_max = call_keep(rt, ctx, 0x089E4E3Cu, {self}, {}).f0;
        const float y_turned = call_keep(rt, ctx, 0x089E55A8u, {self}, {}).f0;
        const float y_now = call_setf(rt, ctx, 0x089E55E4u, {self}, {}).f0;
        const float y_old = float_at(rt, self + 0x198u);
        if (y_now != y_old) {
            const float delta = y_old - y_now;
            if (y_max < delta) {
                put_float(rt, self + 0x198u, y_now + y_max);
            } else if (delta < -y_max) {
                put_float(rt, self + 0x198u, y_now - y_max);
            } else {
                put_float(rt, self + 0x198u,
                          call_setf(rt, ctx, 0x089E5B5Cu, {self},
                                    {y_now, y_old, float_at(rt, self + 0x164u), slice})
                              .f0);
            }
        }
        const u32 y_target = call_keep(rt, ctx, 0x089948A8u, {self}, {}).v0;
        if (y_target != 0u) {
            (void)call_setf(rt, ctx, 0x08A0E918u, {y_target},
                            {-float_at(rt, self + 0x198u), y_max, y_turned, float_at(rt, self + 0x164u)});
        }

        // 0x638: the previous row range, then the new one (or the whole grid on a wrap).
        put(rt, self + 0x1D0u, word(rt, self + 0x1C0u));
        put(rt, self + 0x1D4u, word(rt, self + 0x1C4u));
        if (y_turned < y_max) {
            put(rt, self + 0x1C0u, 0u);
            put(rt, self + 0x1C4u, word(rt, self + 0x158u) - 1u);
        } else {
            const u32 count = call_set(rt, ctx, 0x089E4EC8u, {self});
            const float y_position = float_at(rt, self + 0x198u);
            const float first_edge = -y_position - as_float(static_cast<s32>(word(rt, frame.at(0x28u))));
            const float second_edge =
                (y_max - y_position) + as_float(static_cast<s32>(word(rt, frame.at(0x2Cu))));
            const float span = psp_mul(y_step, as_float(static_cast<s32>(count))) + float_at(rt, self + 0x164u);
            if (span < first_edge) {
                put(rt, self + 0x1C0u, count + ctx.fpu_float_to_word((first_edge - span) / y_step, 1u) + 1u);
            } else {
                put(rt, self + 0x1C0u, ctx.fpu_float_to_word(first_edge / y_step, 1u));
            }
            if (span < second_edge) {
                const u32 truncated = ctx.fpu_float_to_word((second_edge - span) / y_step, 1u);
                const u32 again = call_set(rt, ctx, 0x089E4EC8u, {self});
                put(rt, self + 0x1C4u, truncated + again + 1u);
            } else {
                put(rt, self + 0x1C4u, ctx.fpu_float_to_word(second_edge / y_step, 1u));
            }
            if (static_cast<s32>(word(rt, self + 0x1C0u)) < 0) put(rt, self + 0x1C0u, 0u);
            if (!less(word(rt, self + 0x1C4u), word(rt, self + 0x158u))) {
                put(rt, self + 0x1C4u, word(rt, self + 0x158u) - 1u);
            }
        }

        // 0x724: the row range clamped, then the walk over the new window (0x778).
        u32 row_first = word(rt, self + 0x1C0u);
        if (static_cast<s32>(row_first) < 0) {
            row_first = 0u;
            put(rt, self + 0x1C0u, 0u);
        }
        u32 row_last = word(rt, self + 0x1C4u);
        if (!less(row_last, word(rt, self + 0x158u))) {
            row_last = word(rt, self + 0x158u) - 1u;
            put(rt, self + 0x1C4u, row_last);
        }
        if (!less(row_last, row_first)) {
            const float half = -0.5f;
            u32 row = row_first;
            const float y_origin = float_at(rt, self + 0x198u);  // f21
            float cell_x = 0.0f;                                  // f26: the current cell's x
            float cell_y = y_origin + psp_mul(y_step, as_float(static_cast<s32>(row_first))) +
                           as_float(static_cast<s32>(word(rt, frame.at(0x28u))));  // f27
            u32 column_end = word(rt, self + 0x1BCu);
            float y_base = float_at(rt, self + 0x164u);
            for (;;) {
                u32 column = word(rt, self + 0x1B8u);
                cell_x = float_at(rt, self + 0x194u) + psp_mul(x_step, as_float(static_cast<s32>(column))) +
                         as_float(static_cast<s32>(word(rt, frame.at(0x20u))));
                if (!less(column_end, column)) {
                    for (;;) {
                        if (less(column, word(rt, self + 0x154u)) && less(row, word(rt, self + 0x158u))) {
                            // 0x7D4: a cell of the window: its own extent when it is the selected one, then the
                            // neighbour gaps func_089E83A4 / func_089E8340 answer; a non-positive gap is the base size.
                            const u32 cell = call_set(rt, ctx, 0x089E4DE0u, {self, column, row});
                            const float width = float_at(rt, self + 0x160u);
                            float own_x = width;
                            float own_y = y_base;
                            if (cell == word(rt, self + 0x19Cu)) {
                                own_x = psp_mul(width, float_at(rt, self + 0x138u));
                                own_y = psp_mul(y_base, float_at(rt, self + 0x13Cu));
                            }
                            float gap_x = call_keep(rt, ctx, 0x089E83A4u, {self, column, row}, {}).f0;
                            float gap_y = call_keep(rt, ctx, 0x089E8340u, {self, column, row}, {}).f0;
                            if (gap_x <= 0.0f) gap_x = width;
                            if (gap_y <= 0.0f) gap_y = y_base;
                            float placed_x = cell_x;
                            if (own_x != gap_x) {
                                gap_x = call_setf(rt, ctx, 0x089E5B5Cu, {self}, {own_x, gap_x, own_x - width, slice}).f0;
                                cell_x = cell_x + psp_mul(gap_x - float_at(rt, self + 0x160u), half);
                                placed_x = cell_x;
                            }
                            float placed_y = cell_y;
                            if (own_y != gap_y) {
                                gap_y = call_setf(rt, ctx, 0x089E5B5Cu, {self},
                                                  {own_y, gap_y, own_y - float_at(rt, self + 0x164u), slice})
                                            .f0;
                                cell_y = cell_y + psp_mul(gap_y - float_at(rt, self + 0x164u), half);
                                placed_y = cell_y;
                            }
                            if (cell == word(rt, self + 0x19Cu)) {
                                placed_x = cell_x + psp_mul(gap_x - float_at(rt, self + 0x160u), half);
                                placed_y = cell_y + psp_mul(gap_y - float_at(rt, self + 0x164u), half);
                            }
                            (void)call_setf(rt, ctx, 0x089E82BCu, {self, column, row}, {placed_x, placed_y});
                            (void)call_setf(rt, ctx, 0x089E8238u, {self, column, row}, {gap_x, gap_y});
                            cell_x = cell_x + (float_at(rt, self + 0x160u) + as_float(signed_half(rt, self + 0x128u)));
                            if (static_cast<s32>(word(rt, self + 0x1A4u)) < 0) {
                                (void)call_set(rt, ctx, 0x089E6D0Cu, {self, cell, 0u});
                            }
                            column_end = word(rt, self + 0x1BCu);
                            y_base = float_at(rt, self + 0x164u);
                        }
                        ++column;
                        if (!less(column_end, column)) continue;
                        break;
                    }
                }
                const u32 row_limit = word(rt, self + 0x1C4u);
                ++row;
                cell_y = cell_y + (y_base + as_float(signed_half(rt, self + 0x12Au)));
                if (less(row_limit, row)) break;
            }
        }

        // ---- 0x9A4: one last selected-cell note, then the two holders the delegates fill.
        if (static_cast<s32>(word(rt, self + 0x1A4u)) < 0) {
            (void)call_set(rt, ctx, 0x089E6D0Cu,
                           {self, word(rt, self + 0x19Cu), word(rt, self + 0x150u) & 1u});
        }
        const u32 low_holder = frame.at(0x30u);   // s7
        const u32 high_holder = frame.at(0x34u);  // fp
        (void)call_set(rt, ctx, 0x08A983D8u, {low_holder, 0x08CF6ED8u});
        (void)call_set(rt, ctx, 0x08A983D8u, {high_holder, 0x08CF6ED8u});

        // ---- 0x9E8: the cells of the new window that were already visible count down (func_089E716C, func_089E7020);
        // the ones outside the previous window are marked and placed.
        u32 row_now = word(rt, self + 0x1C0u);
        u32 row_last_seen = word(rt, self + 0x1C4u);
        if (!less(row_last_seen, row_now)) {
            u32 column_end = word(rt, self + 0x1BCu);
            u32 column = word(rt, self + 0x1B8u);
            for (;;) {
                if (less(column_end, column)) {
                    // an empty column range still costs this row
                } else {
                    if (less(column, word(rt, self + 0x154u)) && less(row_now, word(rt, self + 0x158u))) {
                        const u32 cell = call_set(rt, ctx, 0x089E4DE0u, {self, column, row_now});
                        const bool was_visible = !less(column, word(rt, self + 0x1C8u)) &&
                                                 !less(word(rt, self + 0x1CCu), column) &&
                                                 !less(row_now, word(rt, self + 0x1D0u)) &&
                                                 !less(word(rt, self + 0x1D4u), row_now);
                        if (was_visible) {
                            const u32 countdown = call_set(rt, ctx, 0x089E716Cu, {self, cell});
                            const u32 remaining = countdown - 1u;
                            if (static_cast<s32>(countdown) > 0) {
                                if (remaining == 0u) {
                                    hold_cell(rt, ctx, high_holder, frame.at(0x1Cu), frame.at(0x18u), cell);
                                }
                                (void)call_set(rt, ctx, 0x089E7020u, {self, cell, remaining});
                            }
                        } else if (call_set(rt, ctx, 0x089E7700u, {self, cell}) == 0u) {
                            (void)call_set(rt, ctx, 0x089E75ACu, {self, cell, 1u});
                            (void)call_set(rt, ctx, 0x089E7020u, {self, cell, 0u});
                            if (call_set(rt, ctx, 0x089E7520u, {self, cell}) != 0u &&
                                call_set(rt, ctx, 0x089E7340u, {self, cell}) != 0u) {
                                hold_cell(rt, ctx, low_holder, frame.at(0x14u), frame.at(0x10u), cell);
                            }
                        }
                        column_end = word(rt, self + 0x1BCu);
                    }
                    ++column;
                    if (!less(column_end, column)) continue;
                    row_last_seen = word(rt, self + 0x1C4u);
                }
                ++row_now;
                if (less(row_last_seen, row_now)) break;
                column = word(rt, self + 0x1B8u);
            }
        }

        // ---- 0xAC58: the cells of the previous window the new one no longer covers are released.
        u32 old_row = word(rt, self + 0x1D0u);
        u32 old_row_end = word(rt, self + 0x1D4u);
        if (!less(old_row_end, old_row)) {
            u32 old_column_end = word(rt, self + 0x1CCu);
            u32 old_column = word(rt, self + 0x1C8u);
            for (;;) {
                if (less(old_column_end, old_column)) {
                    // an empty column range still costs this row
                } else {
                    if (less(old_column, word(rt, self + 0x154u)) && less(old_row, word(rt, self + 0x158u))) {
                        const u32 cell = call_set(rt, ctx, 0x089E4DE0u, {self, old_column, old_row});
                        const bool still_visible = !less(old_column, word(rt, self + 0x1B8u)) &&
                                                   !less(word(rt, self + 0x1BCu), old_column) &&
                                                   !less(old_row, word(rt, self + 0x1C0u)) &&
                                                   !less(word(rt, self + 0x1C4u), old_row);
                        if (!still_visible && call_set(rt, ctx, 0x089E7700u, {self, cell}) != 0u) {
                            (void)call_set(rt, ctx, 0x089E75ACu, {self, cell, 0u});
                            (void)call_set(rt, ctx, 0x089E7020u, {self, cell, 0u});
                            if (call_set(rt, ctx, 0x089E7520u, {self, cell}) != 0u &&
                                call_set(rt, ctx, 0x089E7340u, {self, cell}) != 0u) {
                                hold_cell(rt, ctx, low_holder, frame.at(0x0Cu), frame.at(0x08u), cell);
                            }
                        }
                        if (!still_visible) old_column_end = word(rt, self + 0x1CCu);
                    }
                    ++old_column;
                    if (!less(old_column_end, old_column)) continue;
                    old_row_end = word(rt, self + 0x1D4u);
                }
                ++old_row;
                if (less(old_row_end, old_row)) break;
                old_column = word(rt, self + 0x1C8u);
            }
        }

        // ---- 0xAE00: the two delegates of the window itself, each a value object with a delay in its +0x18.
        if (word(rt, self + 0x188u) != 0u && word(rt, low_holder) != 0u) {
            const u32 box = frame.at(0x38u);  // s3
            (void)call_set(rt, ctx, 0x08A98C1Cu, {box, 1u});
            const u32 inner = word(rt, word(rt, box) + 0x14u);
            if (inner != word(rt, low_holder)) {
                (void)call_set(rt, ctx, 0x08A5BAD8u, {inner, word(rt, low_holder)});
            }
            (void)call_set(rt, ctx, 0x0899C97Cu,
                           {frame.at(0x3Cu), owner, self, self + 0x188u, box});
            const u32 value = word(rt, frame.at(0x3Cu));
            if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7C8Cu});
            put(rt, value + 0x18u, 0x0Au);
            (void)call_set(rt, ctx, 0x0897783Cu, {word(rt, owner + 0x14u), frame.at(0x3Cu)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x3Cu)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {box});
        }
        if (word(rt, self + 0x184u) != 0u && word(rt, high_holder) != 0u) {
            const u32 box = frame.at(0x3Cu);  // s3
            (void)call_set(rt, ctx, 0x08A98C1Cu, {box, 1u});
            const u32 inner = word(rt, word(rt, box) + 0x14u);
            if (inner != word(rt, high_holder)) {
                (void)call_set(rt, ctx, 0x08A5BAD8u, {inner, word(rt, high_holder)});
            }
            (void)call_set(rt, ctx, 0x0899C97Cu,
                           {frame.at(0x38u), owner, self, self + 0x184u, box});
            const u32 value = word(rt, frame.at(0x38u));
            if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7C8Cu});
            put(rt, value + 0x18u, 0x14u);
            (void)call_set(rt, ctx, 0x0897783Cu, {word(rt, owner + 0x14u), frame.at(0x38u)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x38u)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {box});
        }
        (void)call_set(rt, ctx, 0x08A5B9ECu, {high_holder});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {low_holder});
    }

    // ---- 0xAF38: the selected-cell delegate (self[0x18C]) when the selection changed.
    ctx.gpr[2] = word(rt, self + 0x18Cu);
    if (ctx.gpr[2] != 0u) {
        const u32 current = word(rt, self + 0x19Cu);
        if (!less(current, 0u)) {
            const u32 previous = word(rt, self + 0x1A0u);
            ctx.gpr[2] = previous;
            if (current != previous) {
                const u32 box = frame.at(0x38u);
                (void)call_set(rt, ctx, 0x08A98C1Cu, {box, 2u});
                const u32 first_slot = frame.at(0x04u);
                const u32 inner = word(rt, word(rt, box) + 0x14u);
                (void)call_set(rt, ctx, 0x08A85B1Cu, {first_slot, current});
                if (inner != first_slot) {
                    (void)call_set(rt, ctx, 0x08A5BAD8u, {inner, word(rt, first_slot)});
                }
                (void)call_set(rt, ctx, 0x08A5B9ECu, {first_slot});
                const u32 second_slot = word(rt, word(rt, box) + 0x14u) + 4u;
                (void)call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), previous});
                if (second_slot != frame.at(0u)) {
                    (void)call_set(rt, ctx, 0x08A5BAD8u, {second_slot, word(rt, frame.at(0u))});
                }
                (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
                put(rt, self + 0x1A0u, current);
                (void)call_set(rt, ctx, 0x0899C97Cu, {frame.at(0x3Cu), owner, self, self + 0x18Cu, box});
                (void)call_set(rt, ctx, 0x0897783Cu, {word(rt, owner + 0x14u), frame.at(0x3Cu)});
                (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x3Cu)});
                (void)call_set(rt, ctx, 0x08A5B9ECu, {box});
            }
        }
    }
}
} // namespace
} // namespace new_batch_main_331
} // namespace gt::game

#define NEW331(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_331::name, gt::ReturnKind::kind)
NEW331(0x089EA1C0u, func_089EA1C0, Word);
