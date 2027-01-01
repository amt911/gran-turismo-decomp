// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/shared.hpp"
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
        (void)hArray_new_object(game, temp_slot);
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
        (void)insert_into_holder_vector(game, holder, target, scratch_slot);
    } else {
        if (target != 0u) {
            (void)Holder_copy_3(game, target, scratch_slot);
            target = word(game, holder + 4u);
        }
        put(game, holder + 4u, target + 4u);
    }
    (void)gt_core_holder_destroy(game, scratch_slot);
}

} // namespace

// Rebuilds the visible window cell by cell from the selected cell's geometry, moving and releasing
// delegates. Arguments: the window object (self) and the owner that supplies the frame time scale.
GT_FUNCTION(0x089EA1C0u, update_visible_cells, Void, (Game &game, Ptr<Object_089699D8> self, Ptr<Object_08809BB0_1> owner)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);

    // ---- 0x1DC: a flagged window is rebuilt cell by cell, then an empty one is reset.
    if (self->f1DC != 0u) {
        self->f1DC = 0u;
        u32 row = self->row_start;
        u32 row_end = self->row_end;
        if (!less(row_end, row)) {
            u32 column_end = self->column_end;
            u32 column = self->column_start;
            for (;;) {
                if (!less(column_end, column)) {
                    for (;;) {
                        const u32 cell = get_cell_index(game, pointer_cast<mIconBox>(self), column, row);
                        set_item_visible(game, self, cell, 0u);
                        column_end = self->column_end;
                        ++column;
                        if (less(column_end, column)) {
                            row_end = self->row_end;
                            ++row;
                            break;
                        }
                    }
                } else {
                    ++row;
                }
                if (less(row_end, row)) break;
                column = self->column_start;
            }
        }
        if (less(row_end, row)) {
            self->column_end = 0xFFFFFFFFu;
            self->row_end = 0xFFFFFFFFu;
            self->column_start = 0u;
            self->row_start = 0u;
        }
    }

    // ---- 0x1A8: the two shapes that follow the selected cell keep its column size at +0x18 / +0x1C.
    const u32 state_word = self->state_word;
    const s32 state = static_cast<s32>(state_word);
    if (state >= 0 || state == -1) {
        if (state >= 0) mIconBox_set_focus_index(game, self, state_word);
        put_float(game, self + 0x194u, get_horizontal_scroll_offset(game, self));
        const float second = get_vertical_scroll_offset(game, self);
        const u32 index = self->focus_index;
        put_float(game, self + 0x198u, second);
        if (!less(index, 0u)) {
            const u32 first_slot = get_current_array_element(game, self, index);
            put_float(game, first_slot + 0x18u, psp_mul(self->source.f8[0u].f8, self->horizontal_scroll));
            const Ptr<Object_089EA1C0_second_slot> second_slot = get_current_array_element(game, self, index);
            second_slot->vertical_offset = psp_mul(self->source.f14, self->vertical_scroll);
        }
        self->state_word = 0xFFFFFFFEu;
    }

    // ---- 0x38C: the frame's time scale, then the early out when no cell is selected.
    const float scale = self->scale;
    const float slice = psp_mul(scale, func_089A8E94(game, owner));
    const u32 selected = self->focus_index;
    if (!less(selected, 0u)) {
        // 0x3A0: the step of one cell plus its half extent, and the four window edges get_four_halfwords fills.
        const float x_step = self->source.f8[0u].f8 + as_float(s16_at(game, self + 0x128u));
        const float y_step = self->source.f14 + as_float(s16_at(game, self + 0x12Au));
        get_four_halfwords(game, self, address_of(local_20), address_of(local_24), address_of(local_28), address_of(local_2C));

        // 0x3E0: one-frame steps for both axes (f20 / f21) and the current X.
        const float x_max = get_width_minus_margins(game, self);
        const float x_turned = get_total_width(game, self);
        const float x_now = get_horizontal_scroll_offset(game, self);
        const float x_old = float_at(game, self + 0x194u);
        if (x_now != x_old) {
            const float delta = x_old - x_now;
            if (x_max < delta) {
                put_float(game, self + 0x194u, x_now + x_max);
            } else if (delta < -x_max) {
                put_float(game, self + 0x194u, x_now - x_max);
            } else {
                put_float(game, self + 0x194u, step_value_toward_target_2(game, self, x_now, x_old, self->source.f8[0u].f8, slice));
            }
        }
        const Ptr<Object_08A0E918> x_target = get_horizontal_scrollbar(game, self);
        if (x_target != 0u) {
            set_fade_window(game, x_target, -float_at(game, self + 0x194u), x_max, x_turned, self->source.f8[0u].f8);
        }

        // 0x488: the previous column range, then the new one from the geometry (or the whole grid on a wrap).
        self->f1C8 = self->column_start;
        self->f1CC = self->column_end;
        if (x_turned < x_max) {
            self->column_start = 0u;
            self->column_end = self->source.f4 - 1u;
        } else {
            const u32 count = compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self));
            const float x_position = float_at(game, self + 0x194u);
            const float first_edge = -x_position - as_float(static_cast<s32>(local_20));
            const float second_edge =
                (x_max - x_position) + as_float(static_cast<s32>(local_24));
            const float span = psp_mul(x_step, as_float(static_cast<s32>(count))) + self->source.f8[0u].f8;
            if (span < first_edge) {
                self->column_start = count + truncated_word((first_edge - span) / x_step) + 1u;
            } else {
                self->column_start = truncated_word(first_edge / x_step);
            }
            if (span < second_edge) {
                const u32 truncated = truncated_word((second_edge - span) / x_step);
                const u32 again = compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self));
                self->column_end = truncated + again + 1u;
            } else {
                self->column_end = truncated_word(second_edge / x_step);
            }
            if (static_cast<s32>(self->column_start) < 0) self->column_start = 0u;
            if (!less(self->column_end, self->source.f4)) {
                self->column_end = self->source.f4 - 1u;
            }
        }

        // 0x590: the same for the Y axis.
        const float y_max = get_height_minus_margins(game, pointer_cast<Object_089E4E3C>(self));
        const float y_turned = get_total_height(game, self);
        const float y_now = get_vertical_scroll_offset(game, self);
        const float y_old = float_at(game, self + 0x198u);
        if (y_now != y_old) {
            const float delta = y_old - y_now;
            if (y_max < delta) {
                put_float(game, self + 0x198u, y_now + y_max);
            } else if (delta < -y_max) {
                put_float(game, self + 0x198u, y_now - y_max);
            } else {
                put_float(game, self + 0x198u, step_value_toward_target_2(game, self, y_now, y_old, self->source.f14, slice));
            }
        }
        const Ptr<Object_08A0E918> y_target = get_vertical_scrollbar(game, self);
        if (y_target != 0u) {
            set_fade_window(game, y_target, -float_at(game, self + 0x198u), y_max, y_turned, self->source.f14);
        }

        // 0x638: the previous row range, then the new one (or the whole grid on a wrap).
        self->f1D0 = self->row_start;
        self->f1D4 = self->row_end;
        if (y_turned < y_max) {
            self->row_start = 0u;
            self->row_end = bits(self->source.f8[0u].f0) - 1u;
        } else {
            const u32 count = compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self));
            const float y_position = float_at(game, self + 0x198u);
            const float first_edge = -y_position - as_float(static_cast<s32>(local_28));
            const float second_edge =
                (y_max - y_position) + as_float(static_cast<s32>(local_2C));
            const float span = psp_mul(y_step, as_float(static_cast<s32>(count))) + self->source.f14;
            if (span < first_edge) {
                self->row_start = count + truncated_word((first_edge - span) / y_step) + 1u;
            } else {
                self->row_start = truncated_word(first_edge / y_step);
            }
            if (span < second_edge) {
                const u32 truncated = truncated_word((second_edge - span) / y_step);
                const u32 again = compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self));
                self->row_end = truncated + again + 1u;
            } else {
                self->row_end = truncated_word(second_edge / y_step);
            }
            if (static_cast<s32>(self->row_start) < 0) self->row_start = 0u;
            if (!less(self->row_end, bits(self->source.f8[0u].f0))) {
                self->row_end = bits(self->source.f8[0u].f0) - 1u;
            }
        }

        // 0x724: the row range clamped, then the walk over the new window (0x778).
        u32 row_first = self->row_start;
        if (static_cast<s32>(row_first) < 0) {
            row_first = 0u;
            self->row_start = 0u;
        }
        u32 row_last = self->row_end;
        if (!less(row_last, bits(self->source.f8[0u].f0))) {
            row_last = bits(self->source.f8[0u].f0) - 1u;
            self->row_end = row_last;
        }
        if (!less(row_last, row_first)) {
            const float half = -0.5f;
            u32 row = row_first;
            const float y_origin = float_at(game, self + 0x198u);  // f21
            float cell_x = 0.0f;                                  // f26: the current cell's x
            float cell_y = y_origin + psp_mul(y_step, as_float(static_cast<s32>(row_first))) +
                           as_float(static_cast<s32>(local_28));  // f27
            u32 column_end = self->column_end;
            float y_base = self->source.f14;
            for (;;) {
                u32 column = self->column_start;
                cell_x = float_at(game, self + 0x194u) + psp_mul(x_step, as_float(static_cast<s32>(column))) +
                         as_float(static_cast<s32>(local_20));
                if (!less(column_end, column)) {
                    for (;;) {
                        if (less(column, self->source.f4) && less(row, bits(self->source.f8[0u].f0))) {
                            // 0x7D4: a cell of the window: its own extent when it is the selected one, then the
                            // neighbour gaps get_cell_gap_x / get_cell_gap_y answer; a non-positive gap is the base size.
                            const u32 cell = get_cell_index(game, pointer_cast<mIconBox>(self), column, row);
                            const float width = self->source.f8[0u].f8;
                            float own_x = width;
                            float own_y = y_base;
                            if (cell == self->focus_index) {
                                own_x = psp_mul(width, self->horizontal_scroll);
                                own_y = psp_mul(y_base, self->vertical_scroll);
                            }
                            float gap_x = get_cell_gap_x(game, self, column, row);
                            float gap_y = get_cell_gap_y(game, self, column, row);
                            if (gap_x <= 0.0f) gap_x = width;
                            if (gap_y <= 0.0f) gap_y = y_base;
                            float placed_x = cell_x;
                            if (own_x != gap_x) {
                                gap_x = step_value_toward_target_2(game, self, own_x, gap_x, own_x - width, slice);
                                placed_x = cell_x + psp_mul(gap_x - self->source.f8[0u].f8, half);
                            }
                            float placed_y = cell_y;
                            if (own_y != gap_y) {
                                gap_y = step_value_toward_target_2(game, self, own_y, gap_y, own_y - self->source.f14, slice);
                                placed_y = cell_y + psp_mul(gap_y - self->source.f14, half);
                            }
                            if (cell == self->focus_index) {
                                placed_x = cell_x + psp_mul(gap_x - self->source.f8[0u].f8, half);
                                placed_y = cell_y + psp_mul(gap_y - self->source.f14, half);
                            }
                            set_cell_position(game, self, column, row, placed_x, placed_y);
                            set_cell_gap(game, self, column, row, gap_x, gap_y);
                            cell_x = cell_x + (self->source.f8[0u].f8 + as_float(s16_at(game, self + 0x128u)));
                            if (static_cast<s32>(self->f1A4) < 0) {
                                set_item_flag_bit19(game, self, cell, 0u);
                            }
                            column_end = self->column_end;
                            y_base = self->source.f14;
                        }
                        ++column;
                        if (!less(column_end, column)) continue;
                        break;
                    }
                }
                const u32 row_limit = self->row_end;
                ++row;
                cell_y = cell_y + (y_base + as_float(s16_at(game, self + 0x12Au)));
                if (less(row_limit, row)) break;
            }
        }

        // ---- 0x9A4: one last selected-cell note, then the two holders the delegates fill.
        if (static_cast<s32>(self->f1A4) < 0) {
            set_item_flag_bit19(game, self, self->focus_index, self->source.f0 & 1u);
        }
        GT_LOCAL(u32, low_holder, 0x30u);   // s7
        GT_LOCAL(u32, high_holder, 0x34u);  // fp
        func_08A983D8(game, &low_holder, &g_empty_holder);
        func_08A983D8(game, &high_holder, &g_empty_holder);

        // ---- 0x9E8: the cells of the new window that were already visible count down (get_item_short_value, set_item_short_value);
        // the ones outside the previous window are marked and placed.
        u32 row_now = self->row_start;
        u32 row_last_seen = self->row_end;
        if (!less(row_last_seen, row_now)) {
            u32 column_end = self->column_end;
            u32 column = self->column_start;
            for (;;) {
                if (less(column_end, column)) {
                    // an empty column range still costs this row
                } else {
                    if (less(column, self->source.f4) && less(row_now, bits(self->source.f8[0u].f0))) {
                        const u32 cell = get_cell_index(game, pointer_cast<mIconBox>(self), column, row_now);
                        const bool was_visible = !less(column, self->f1C8) &&
                                                 !less(self->f1CC, column) &&
                                                 !less(row_now, self->f1D0) &&
                                                 !less(self->f1D4, row_now);
                        if (was_visible) {
                            const u32 countdown = get_item_short_value(game, self, cell);
                            const u32 remaining = countdown - 1u;
                            if (static_cast<s32>(countdown) > 0) {
                                if (remaining == 0u) {
                                    hold_cell(game, address_of(high_holder), address_of(local_1C), frame.at(0x18u), cell);
                                }
                                set_item_short_value(game, self, cell, remaining);
                            }
                        } else if (is_item_visible(game, self, cell) == 0u) {
                            set_item_visible(game, self, cell, 1u);
                            set_item_short_value(game, self, cell, 0u);
                            if (has_item_flag_bit17(game, self, cell) != 0u &&
                                has_item_flag_bit18(game, self, cell) != 0u) {
                                hold_cell(game, address_of(low_holder), address_of(local_14), frame.at(0x10u), cell);
                            }
                        }
                        column_end = self->column_end;
                    }
                    ++column;
                    if (!less(column_end, column)) continue;
                    row_last_seen = self->row_end;
                }
                ++row_now;
                if (less(row_last_seen, row_now)) break;
                column = self->column_start;
            }
        }

        // ---- 0xAC58: the cells of the previous window the new one no longer covers are released.
        u32 old_row = self->f1D0;
        u32 old_row_end = self->f1D4;
        if (!less(old_row_end, old_row)) {
            u32 old_column_end = self->f1CC;
            u32 old_column = self->f1C8;
            for (;;) {
                if (less(old_column_end, old_column)) {
                    // an empty column range still costs this row
                } else {
                    if (less(old_column, self->source.f4) && less(old_row, bits(self->source.f8[0u].f0))) {
                        const u32 cell = get_cell_index(game, pointer_cast<mIconBox>(self), old_column, old_row);
                        const bool still_visible = !less(old_column, self->column_start) &&
                                                   !less(self->column_end, old_column) &&
                                                   !less(old_row, self->row_start) &&
                                                   !less(self->row_end, old_row);
                        if (!still_visible && is_item_visible(game, self, cell) != 0u) {
                            set_item_visible(game, self, cell, 0u);
                            set_item_short_value(game, self, cell, 0u);
                            if (has_item_flag_bit17(game, self, cell) != 0u &&
                                has_item_flag_bit18(game, self, cell) != 0u) {
                                hold_cell(game, address_of(low_holder), address_of(local_C), frame.at(0x08u), cell);
                            }
                        }
                        if (!still_visible) old_column_end = self->f1CC;
                    }
                    ++old_column;
                    if (!less(old_column_end, old_column)) continue;
                    old_row_end = self->f1D4;
                }
                ++old_row;
                if (less(old_row_end, old_row)) break;
                old_column = self->f1C8;
            }
        }

        // ---- 0xAE00: the two delegates of the window itself, each a value object with a delay in its +0x18.
        if (bits(self->f188) != 0u && low_holder != 0u) {
            GT_LOCAL(u32, box, 0x38u);  // s3
            ArrayObject_make(game, &box, 1u);
            const u32 inner = word(game, box + 0x14u);
            if (inner != address_of(low_holder)) {
                (void)gt_core_holder_reset(game, inner, low_holder);
            }
            add_new_script_event_2(game, address_of(local_3C), owner, self, self + 0x188u, address_of(box));
            const Ptr<Object_089EA1C0_value> value = local_3C;
            if (value == 0u) gt_core_null_object_check(game);
            value->f18 = 0x0Au;
            push_event(game, owner->event_listener, &local_3C);
            (void)gt_core_holder_destroy(game, &local_3C);
            (void)gt_core_holder_destroy(game, &box);
        }
        if (self->animation != 0u && high_holder != 0u) {
            GT_LOCAL(u32, box, 0x3Cu);  // s3
            ArrayObject_make(game, &box, 1u);
            const u32 inner = word(game, box + 0x14u);
            if (inner != address_of(high_holder)) {
                (void)gt_core_holder_reset(game, inner, high_holder);
            }
            add_new_script_event_2(game, address_of(local_38), owner, self, self + 0x184u, address_of(box));
            const Ptr<Object_089EA1C0_value_v2> value = local_38;
            if (value == 0u) gt_core_null_object_check(game);
            value->f18 = 0x14u;
            push_event(game, owner->event_listener, &local_38);
            (void)gt_core_holder_destroy(game, &local_38);
            (void)gt_core_holder_destroy(game, &box);
        }
        (void)gt_core_holder_destroy(game, &high_holder);
        (void)gt_core_holder_destroy(game, &low_holder);
    }

    // ---- 0xAF38: the selected-cell delegate (self[0x18C]) when the selection changed.
    if (word(game, self + 0x18Cu) != 0u) {
        const u32 current = self->focus_index;
        if (!less(current, 0u)) {
            const u32 previous = self->previous_index;
            if (current != previous) {
                GT_LOCAL(u32, box, 0x38u);
                ArrayObject_make(game, &box, 2u);
                GT_LOCAL(u32, first_slot, 4u);
                const u32 inner = word(game, box + 0x14u);
                adhoc_new_integer_object(game, address_of(first_slot), current);
                if (inner != address_of(first_slot)) {
                    (void)gt_core_holder_reset(game, inner, first_slot);
                }
                (void)gt_core_holder_destroy(game, &first_slot);
                const u32 second_slot = word(game, box + 0x14u) + 4u;
                adhoc_new_integer_object(game, address_of(local_0), previous);
                if (second_slot != address_of(local_0)) {
                    (void)gt_core_holder_reset(game, second_slot, local_0);
                }
                (void)gt_core_holder_destroy(game, &local_0);
                self->previous_index = current;
                add_new_script_event_2(game, address_of(local_3C), owner, self, self + 0x18Cu, address_of(box));
                push_event(game, owner->event_listener, &local_3C);
                (void)gt_core_holder_destroy(game, &local_3C);
                (void)gt_core_holder_destroy(game, &box);
            }
        }
    }
}

} // namespace gt::game
