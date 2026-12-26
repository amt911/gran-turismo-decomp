// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

inline bool less(u32 a, u32 b) { return static_cast<s32>(a) < static_cast<s32>(b); }
inline float as_float(s32 value) { return static_cast<float>(value); }

void hold_cell(Game &game, u32 holder_slot, u32 temp_slot, u32 scratch_slot, u32 cell) {
    u32 holder = word(game, holder_slot);
    if (holder == 0u) {
        (void)func_08A98A70(game, temp_slot);
        (void)gt_core_holder_reset(game, holder_slot, word(game, temp_slot));
        (void)gt_core_holder_destroy(game, temp_slot);
        holder = word(game, holder_slot);
        if (holder == 0u) gt_core_null_object_check(game);
    }
    holder += 0x14u;
    adhoc_new_integer_object(game, scratch_slot, cell);
    u32 target = word(game, holder + 4u);
    const u32 limit = word(game, holder + 8u);
    if (target == limit) {
        (void)func_08B8A03C(game, holder, target, scratch_slot);
    } else {
        if (target != 0u) {
            (void)func_08A76ABC(game, target, scratch_slot);
            target = word(game, holder + 4u);
        }
        put(game, holder + 4u, target + 4u);
    }
    (void)gt_core_holder_destroy(game, scratch_slot);
}

} // namespace

// Rebuilds the visible window cell by cell from the selected cell's geometry, moving and releasing
// delegates. Arguments: the window object (self) and the owner that supplies the frame time scale.
GT_FUNCTION(0x089EA1C0u, func_089EA1C0, Void, (Game &game, u32 self, u32 owner)) {
    Frame frame(game, 0xA0u);

    // ---- 0x1DC: a flagged window is rebuilt cell by cell, then an empty one is reset.
    if (u8_at(game, self + 0x1DCu) != 0u) {
        put8(game, self + 0x1DCu, 0u);
        u32 row = word(game, self + 0x1C0u);
        u32 row_end = word(game, self + 0x1C4u);
        if (!less(row_end, row)) {
            u32 column_end = word(game, self + 0x1BCu);
            u32 column = word(game, self + 0x1B8u);
            for (;;) {
                if (!less(column_end, column)) {
                    for (;;) {
                        const u32 cell = func_089E4DE0(game, self, column, row);
                        func_089E75AC(game, self, cell, 0u);
                        column_end = word(game, self + 0x1BCu);
                        ++column;
                        if (less(column_end, column)) {
                            row_end = word(game, self + 0x1C4u);
                            ++row;
                            break;
                        }
                    }
                } else {
                    ++row;
                }
                if (less(row_end, row)) break;
                column = word(game, self + 0x1B8u);
            }
        }
        if (less(row_end, row)) {
            put(game, self + 0x1BCu, 0xFFFFFFFFu);
            put(game, self + 0x1C4u, 0xFFFFFFFFu);
            put(game, self + 0x1B8u, 0u);
            put(game, self + 0x1C0u, 0u);
        }
    }

    // ---- 0x1A8: the two shapes that follow the selected cell keep its column size at +0x18 / +0x1C.
    const u32 state_word = word(game, self + 0x1A8u);
    const s32 state = static_cast<s32>(state_word);
    if (state >= 0 || state == -1) {
        if (state >= 0) func_089E7C4C(game, self, state_word);
        put_float(game, self + 0x194u, func_089E5724(game, self));
        const float second = func_089E55E4(game, self);
        const u32 index = word(game, self + 0x19Cu);
        put_float(game, self + 0x198u, second);
        if (!less(index, 0u)) {
            const u32 first_slot = func_089E5814(game, self, index);
            put_float(game, first_slot + 0x18u, psp_mul(float_at(game, self + 0x160u), float_at(game, self + 0x138u)));
            const u32 second_slot = func_089E5814(game, self, index);
            put_float(game, second_slot + 0x1Cu, psp_mul(float_at(game, self + 0x164u), float_at(game, self + 0x13Cu)));
        }
        put(game, self + 0x1A8u, 0xFFFFFFFEu);
    }

    // ---- 0x38C: the frame's time scale, then the early out when no cell is selected.
    const float scale = float_at(game, self + 0x134u);
    const float slice = psp_mul(scale, func_089A8E94(game, owner));
    const u32 selected = word(game, self + 0x19Cu);
    if (!less(selected, 0u)) {
        // 0x3A0: the step of one cell plus its half extent, and the four window edges func_0899A9E4 fills.
        const float x_step = float_at(game, self + 0x160u) + as_float(s16_at(game, self + 0x128u));
        const float y_step = float_at(game, self + 0x164u) + as_float(s16_at(game, self + 0x12Au));
        func_0899A9E4(game, self, frame.at(0x20u), frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu));

        // 0x3E0: one-frame steps for both axes (f20 / f21) and the current X.
        const float x_max = func_089E56D4(game, self);
        const float x_turned = func_089E556C(game, self);
        const float x_now = func_089E5724(game, self);
        const float x_old = float_at(game, self + 0x194u);
        if (x_now != x_old) {
            const float delta = x_old - x_now;
            if (x_max < delta) {
                put_float(game, self + 0x194u, x_now + x_max);
            } else if (delta < -x_max) {
                put_float(game, self + 0x194u, x_now - x_max);
            } else {
                put_float(game, self + 0x194u,
                          func_089E5B5C(game, self, x_now, x_old, float_at(game, self + 0x160u), slice));
            }
        }
        const u32 x_target = func_08994810(game, self);
        if (x_target != 0u) {
            func_08A0E918(game, x_target, -float_at(game, self + 0x194u), x_max, x_turned,
                          float_at(game, self + 0x160u));
        }

        // 0x488: the previous column range, then the new one from the geometry (or the whole grid on a wrap).
        put(game, self + 0x1C8u, word(game, self + 0x1B8u));
        put(game, self + 0x1CCu, word(game, self + 0x1BCu));
        if (x_turned < x_max) {
            put(game, self + 0x1B8u, 0u);
            put(game, self + 0x1BCu, word(game, self + 0x154u) - 1u);
        } else {
            const u32 count = func_089E4EA0(game, self);
            const float x_position = float_at(game, self + 0x194u);
            const float first_edge = -x_position - as_float(static_cast<s32>(word(game, frame.at(0x20u))));
            const float second_edge =
                (x_max - x_position) + as_float(static_cast<s32>(word(game, frame.at(0x24u))));
            const float span = psp_mul(x_step, as_float(static_cast<s32>(count))) + float_at(game, self + 0x160u);
            if (span < first_edge) {
                put(game, self + 0x1B8u, count + truncated_word((first_edge - span) / x_step) + 1u);
            } else {
                put(game, self + 0x1B8u, truncated_word(first_edge / x_step));
            }
            if (span < second_edge) {
                const u32 truncated = truncated_word((second_edge - span) / x_step);
                const u32 again = func_089E4EA0(game, self);
                put(game, self + 0x1BCu, truncated + again + 1u);
            } else {
                put(game, self + 0x1BCu, truncated_word(second_edge / x_step));
            }
            if (static_cast<s32>(word(game, self + 0x1B8u)) < 0) put(game, self + 0x1B8u, 0u);
            if (!less(word(game, self + 0x1BCu), word(game, self + 0x154u))) {
                put(game, self + 0x1BCu, word(game, self + 0x154u) - 1u);
            }
        }

        // 0x590: the same for the Y axis.
        const float y_max = func_089E4E3C(game, self);
        const float y_turned = func_089E55A8(game, self);
        const float y_now = func_089E55E4(game, self);
        const float y_old = float_at(game, self + 0x198u);
        if (y_now != y_old) {
            const float delta = y_old - y_now;
            if (y_max < delta) {
                put_float(game, self + 0x198u, y_now + y_max);
            } else if (delta < -y_max) {
                put_float(game, self + 0x198u, y_now - y_max);
            } else {
                put_float(game, self + 0x198u,
                          func_089E5B5C(game, self, y_now, y_old, float_at(game, self + 0x164u), slice));
            }
        }
        const u32 y_target = func_089948A8(game, self);
        if (y_target != 0u) {
            func_08A0E918(game, y_target, -float_at(game, self + 0x198u), y_max, y_turned,
                          float_at(game, self + 0x164u));
        }

        // 0x638: the previous row range, then the new one (or the whole grid on a wrap).
        put(game, self + 0x1D0u, word(game, self + 0x1C0u));
        put(game, self + 0x1D4u, word(game, self + 0x1C4u));
        if (y_turned < y_max) {
            put(game, self + 0x1C0u, 0u);
            put(game, self + 0x1C4u, word(game, self + 0x158u) - 1u);
        } else {
            const u32 count = func_089E4EC8(game, self);
            const float y_position = float_at(game, self + 0x198u);
            const float first_edge = -y_position - as_float(static_cast<s32>(word(game, frame.at(0x28u))));
            const float second_edge =
                (y_max - y_position) + as_float(static_cast<s32>(word(game, frame.at(0x2Cu))));
            const float span = psp_mul(y_step, as_float(static_cast<s32>(count))) + float_at(game, self + 0x164u);
            if (span < first_edge) {
                put(game, self + 0x1C0u, count + truncated_word((first_edge - span) / y_step) + 1u);
            } else {
                put(game, self + 0x1C0u, truncated_word(first_edge / y_step));
            }
            if (span < second_edge) {
                const u32 truncated = truncated_word((second_edge - span) / y_step);
                const u32 again = func_089E4EC8(game, self);
                put(game, self + 0x1C4u, truncated + again + 1u);
            } else {
                put(game, self + 0x1C4u, truncated_word(second_edge / y_step));
            }
            if (static_cast<s32>(word(game, self + 0x1C0u)) < 0) put(game, self + 0x1C0u, 0u);
            if (!less(word(game, self + 0x1C4u), word(game, self + 0x158u))) {
                put(game, self + 0x1C4u, word(game, self + 0x158u) - 1u);
            }
        }

        // 0x724: the row range clamped, then the walk over the new window (0x778).
        u32 row_first = word(game, self + 0x1C0u);
        if (static_cast<s32>(row_first) < 0) {
            row_first = 0u;
            put(game, self + 0x1C0u, 0u);
        }
        u32 row_last = word(game, self + 0x1C4u);
        if (!less(row_last, word(game, self + 0x158u))) {
            row_last = word(game, self + 0x158u) - 1u;
            put(game, self + 0x1C4u, row_last);
        }
        if (!less(row_last, row_first)) {
            const float half = -0.5f;
            u32 row = row_first;
            const float y_origin = float_at(game, self + 0x198u);  // f21
            float cell_x = 0.0f;                                  // f26: the current cell's x
            float cell_y = y_origin + psp_mul(y_step, as_float(static_cast<s32>(row_first))) +
                           as_float(static_cast<s32>(word(game, frame.at(0x28u))));  // f27
            u32 column_end = word(game, self + 0x1BCu);
            float y_base = float_at(game, self + 0x164u);
            for (;;) {
                u32 column = word(game, self + 0x1B8u);
                cell_x = float_at(game, self + 0x194u) + psp_mul(x_step, as_float(static_cast<s32>(column))) +
                         as_float(static_cast<s32>(word(game, frame.at(0x20u))));
                if (!less(column_end, column)) {
                    for (;;) {
                        if (less(column, word(game, self + 0x154u)) && less(row, word(game, self + 0x158u))) {
                            // 0x7D4: a cell of the window: its own extent when it is the selected one, then the
                            // neighbour gaps func_089E83A4 / func_089E8340 answer; a non-positive gap is the base size.
                            const u32 cell = func_089E4DE0(game, self, column, row);
                            const float width = float_at(game, self + 0x160u);
                            float own_x = width;
                            float own_y = y_base;
                            if (cell == word(game, self + 0x19Cu)) {
                                own_x = psp_mul(width, float_at(game, self + 0x138u));
                                own_y = psp_mul(y_base, float_at(game, self + 0x13Cu));
                            }
                            float gap_x = func_089E83A4(game, self, column, row);
                            float gap_y = func_089E8340(game, self, column, row);
                            if (gap_x <= 0.0f) gap_x = width;
                            if (gap_y <= 0.0f) gap_y = y_base;
                            float placed_x = cell_x;
                            if (own_x != gap_x) {
                                gap_x = func_089E5B5C(game, self, own_x, gap_x, own_x - width, slice);
                                placed_x = cell_x + psp_mul(gap_x - float_at(game, self + 0x160u), half);
                            }
                            float placed_y = cell_y;
                            if (own_y != gap_y) {
                                gap_y = func_089E5B5C(game, self, own_y, gap_y,
                                                      own_y - float_at(game, self + 0x164u), slice);
                                placed_y = cell_y + psp_mul(gap_y - float_at(game, self + 0x164u), half);
                            }
                            if (cell == word(game, self + 0x19Cu)) {
                                placed_x = cell_x + psp_mul(gap_x - float_at(game, self + 0x160u), half);
                                placed_y = cell_y + psp_mul(gap_y - float_at(game, self + 0x164u), half);
                            }
                            func_089E82BC(game, self, column, row, placed_x, placed_y);
                            func_089E8238(game, self, column, row, gap_x, gap_y);
                            cell_x = cell_x + (float_at(game, self + 0x160u) + as_float(s16_at(game, self + 0x128u)));
                            if (static_cast<s32>(word(game, self + 0x1A4u)) < 0) {
                                func_089E6D0C(game, self, cell, 0u);
                            }
                            column_end = word(game, self + 0x1BCu);
                            y_base = float_at(game, self + 0x164u);
                        }
                        ++column;
                        if (!less(column_end, column)) continue;
                        break;
                    }
                }
                const u32 row_limit = word(game, self + 0x1C4u);
                ++row;
                cell_y = cell_y + (y_base + as_float(s16_at(game, self + 0x12Au)));
                if (less(row_limit, row)) break;
            }
        }

        // ---- 0x9A4: one last selected-cell note, then the two holders the delegates fill.
        if (static_cast<s32>(word(game, self + 0x1A4u)) < 0) {
            func_089E6D0C(game, self, word(game, self + 0x19Cu), word(game, self + 0x150u) & 1u);
        }
        const u32 low_holder = frame.at(0x30u);   // s7
        const u32 high_holder = frame.at(0x34u);  // fp
        func_08A983D8(game, low_holder, 0x08CF6ED8u);
        func_08A983D8(game, high_holder, 0x08CF6ED8u);

        // ---- 0x9E8: the cells of the new window that were already visible count down (func_089E716C, func_089E7020);
        // the ones outside the previous window are marked and placed.
        u32 row_now = word(game, self + 0x1C0u);
        u32 row_last_seen = word(game, self + 0x1C4u);
        if (!less(row_last_seen, row_now)) {
            u32 column_end = word(game, self + 0x1BCu);
            u32 column = word(game, self + 0x1B8u);
            for (;;) {
                if (less(column_end, column)) {
                    // an empty column range still costs this row
                } else {
                    if (less(column, word(game, self + 0x154u)) && less(row_now, word(game, self + 0x158u))) {
                        const u32 cell = func_089E4DE0(game, self, column, row_now);
                        const bool was_visible = !less(column, word(game, self + 0x1C8u)) &&
                                                 !less(word(game, self + 0x1CCu), column) &&
                                                 !less(row_now, word(game, self + 0x1D0u)) &&
                                                 !less(word(game, self + 0x1D4u), row_now);
                        if (was_visible) {
                            const u32 countdown = func_089E716C(game, self, cell);
                            const u32 remaining = countdown - 1u;
                            if (static_cast<s32>(countdown) > 0) {
                                if (remaining == 0u) {
                                    hold_cell(game, high_holder, frame.at(0x1Cu), frame.at(0x18u), cell);
                                }
                                func_089E7020(game, self, cell, remaining);
                            }
                        } else if (func_089E7700(game, self, cell) == 0u) {
                            func_089E75AC(game, self, cell, 1u);
                            func_089E7020(game, self, cell, 0u);
                            if (func_089E7520(game, self, cell) != 0u &&
                                func_089E7340(game, self, cell) != 0u) {
                                hold_cell(game, low_holder, frame.at(0x14u), frame.at(0x10u), cell);
                            }
                        }
                        column_end = word(game, self + 0x1BCu);
                    }
                    ++column;
                    if (!less(column_end, column)) continue;
                    row_last_seen = word(game, self + 0x1C4u);
                }
                ++row_now;
                if (less(row_last_seen, row_now)) break;
                column = word(game, self + 0x1B8u);
            }
        }

        // ---- 0xAC58: the cells of the previous window the new one no longer covers are released.
        u32 old_row = word(game, self + 0x1D0u);
        u32 old_row_end = word(game, self + 0x1D4u);
        if (!less(old_row_end, old_row)) {
            u32 old_column_end = word(game, self + 0x1CCu);
            u32 old_column = word(game, self + 0x1C8u);
            for (;;) {
                if (less(old_column_end, old_column)) {
                    // an empty column range still costs this row
                } else {
                    if (less(old_column, word(game, self + 0x154u)) && less(old_row, word(game, self + 0x158u))) {
                        const u32 cell = func_089E4DE0(game, self, old_column, old_row);
                        const bool still_visible = !less(old_column, word(game, self + 0x1B8u)) &&
                                                   !less(word(game, self + 0x1BCu), old_column) &&
                                                   !less(old_row, word(game, self + 0x1C0u)) &&
                                                   !less(word(game, self + 0x1C4u), old_row);
                        if (!still_visible && func_089E7700(game, self, cell) != 0u) {
                            func_089E75AC(game, self, cell, 0u);
                            func_089E7020(game, self, cell, 0u);
                            if (func_089E7520(game, self, cell) != 0u &&
                                func_089E7340(game, self, cell) != 0u) {
                                hold_cell(game, low_holder, frame.at(0x0Cu), frame.at(0x08u), cell);
                            }
                        }
                        if (!still_visible) old_column_end = word(game, self + 0x1CCu);
                    }
                    ++old_column;
                    if (!less(old_column_end, old_column)) continue;
                    old_row_end = word(game, self + 0x1D4u);
                }
                ++old_row;
                if (less(old_row_end, old_row)) break;
                old_column = word(game, self + 0x1C8u);
            }
        }

        // ---- 0xAE00: the two delegates of the window itself, each a value object with a delay in its +0x18.
        if (word(game, self + 0x188u) != 0u && word(game, low_holder) != 0u) {
            const u32 box = frame.at(0x38u);  // s3
            func_08A98C1C(game, box, 1u);
            const u32 inner = word(game, word(game, box) + 0x14u);
            if (inner != low_holder) {
                (void)gt_core_holder_reset(game, inner, word(game, low_holder));
            }
            func_0899C97C(game, frame.at(0x3Cu), owner, self, self + 0x188u, box);
            const u32 value = word(game, frame.at(0x3Cu));
            if (value == 0u) gt_core_null_object_check(game);
            put(game, value + 0x18u, 0x0Au);
            func_0897783C(game, word(game, owner + 0x14u), frame.at(0x3Cu));
            (void)gt_core_holder_destroy(game, frame.at(0x3Cu));
            (void)gt_core_holder_destroy(game, box);
        }
        if (word(game, self + 0x184u) != 0u && word(game, high_holder) != 0u) {
            const u32 box = frame.at(0x3Cu);  // s3
            func_08A98C1C(game, box, 1u);
            const u32 inner = word(game, word(game, box) + 0x14u);
            if (inner != high_holder) {
                (void)gt_core_holder_reset(game, inner, word(game, high_holder));
            }
            func_0899C97C(game, frame.at(0x38u), owner, self, self + 0x184u, box);
            const u32 value = word(game, frame.at(0x38u));
            if (value == 0u) gt_core_null_object_check(game);
            put(game, value + 0x18u, 0x14u);
            func_0897783C(game, word(game, owner + 0x14u), frame.at(0x38u));
            (void)gt_core_holder_destroy(game, frame.at(0x38u));
            (void)gt_core_holder_destroy(game, box);
        }
        (void)gt_core_holder_destroy(game, high_holder);
        (void)gt_core_holder_destroy(game, low_holder);
    }

    // ---- 0xAF38: the selected-cell delegate (self[0x18C]) when the selection changed.
    if (word(game, self + 0x18Cu) != 0u) {
        const u32 current = word(game, self + 0x19Cu);
        if (!less(current, 0u)) {
            const u32 previous = word(game, self + 0x1A0u);
            if (current != previous) {
                const u32 box = frame.at(0x38u);
                func_08A98C1C(game, box, 2u);
                const u32 first_slot = frame.at(0x04u);
                const u32 inner = word(game, word(game, box) + 0x14u);
                adhoc_new_integer_object(game, first_slot, current);
                if (inner != first_slot) {
                    (void)gt_core_holder_reset(game, inner, word(game, first_slot));
                }
                (void)gt_core_holder_destroy(game, first_slot);
                const u32 second_slot = word(game, word(game, box) + 0x14u) + 4u;
                adhoc_new_integer_object(game, frame.at(0u), previous);
                if (second_slot != frame.at(0u)) {
                    (void)gt_core_holder_reset(game, second_slot, word(game, frame.at(0u)));
                }
                (void)gt_core_holder_destroy(game, frame.at(0u));
                put(game, self + 0x1A0u, current);
                func_0899C97C(game, frame.at(0x3Cu), owner, self, self + 0x18Cu, box);
                func_0897783C(game, word(game, owner + 0x14u), frame.at(0x3Cu));
                (void)gt_core_holder_destroy(game, frame.at(0x3Cu));
                (void)gt_core_holder_destroy(game, box);
            }
        }
    }
}

} // namespace gt::game
