// Structured rewrites of functions from 089D1908 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B8.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D1908 {

using namespace gt::game::structured;

namespace {

// Appends the integer `row` to the array of the list held at `list`, creating the list first when the holder is empty.
static void append_row_zr920(Game &game, u32 list, u32 row, u32 value, u32 temporary) {
    u32 object = word(game, list);
    if (object == 0u) {
        hArray_new_object(game, temporary);
        call_address(game, guest::holder_reset, {list, word(game, temporary)});
        call_address(game, guest::holder_destroy, {temporary});
        object = word(game, list);
        if (object == 0u) call_address(game, guest::null_object_check, {text_08CA6A44});
    }
    const u32 vector = object + 0x14u;
    call_address(game, guest::new_integer_object, {value, row});
    u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    if (end != capacity) {
        if (end != 0u) {
            Holder_copy_3(game, end, value);
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 4u);
    } else {
        insert_into_holder_vector(game, vector, end, value);
    }
    call_address(game, guest::holder_destroy, {value});
}

} // namespace

} // namespace st_089D1908
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089D1908;

// Per-frame update of a scrolling list (self, event target): lays out the rows, eases the scroll offset, moves the visible
// row window and sends events for the rows that entered or left it and for a moved cursor.
GT_FUNCTION(0x089D1908u, update_list_scroll, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08809BB0_1> target)) {
    GT_FRAME(0xA0u);

    const u32 mark_cursor = mWidget_get_focus(game, pointer_cast<mWidget>(self));
    const u32 pending = self->style.fB4;
    if (signed_of(pending) >= 0) {
        set_current_item_index(game, self, pending);
        self->style.fB4 = 0xFFFFFFFFu;
    }
    if (signed_of(normalize_entry_index(game, self, self->style.fA8)) < 0) return;

    // A requested reset releases every row of the window and empties it.
    if (self->style.fD4 != 0u) {
        u32 row = self->style.fC0;
        const s32 last = signed_of(self->style.fC4);
        self->style.fD4 = 0u;
        if (last >= signed_of(row)) {
            do {
                set_item_flag_bit16(game, self, row, 0u);
                ++row;
            } while (signed_of(self->style.fC4) >= signed_of(row));
        }
        self->style.fC4 = 0xFFFFFFFFu;
        self->style.fC0 = 0u;
    }

    const float item_height = get_list_item_height(game, self);
    const float row_pitch = item_height + self->style.f38;
    const float page = get_inner_main_axis_size(game, self);
    const float ease_factor = self->style.f44;
    const float ease_step = psp_mul(ease_factor, func_089A8E94(game, target));

    u32 cursor;
    u32 base_row;
    u32 flags;
    u32 fixed_count;
    u32 first_fixed;
    float above_cursor;    // height in front of the first visible object
    float objects_height;  // sum of the heights of the row objects
    float cursor_top;
    float cursor_height;
    if (self->style.f98 != 0u) {
        const float position = static_cast<float>(signed_of(self->style.fA8));
        above_cursor = psp_mul(row_pitch, position);
        objects_height = get_main_axis_size(game, self);
        base_row = self->style.fA8;
        cursor_height = get_main_axis_size(game, self);
        cursor_top = above_cursor;
        cursor = self->style.fA8;
        flags = self->style.f5C;
        first_fixed = base_row;
        fixed_count = 1u;
    } else {
        constexpr Ptr<Object_089D1908_coefficient_table> coefficient_table = &g_list_scroll_coefficient_table;
        flags = self->style.f5C;
        const u32 third = coefficient_table->third_coefficient;
        const u32 first = coefficient_table->first_coefficient;
        const u32 second = coefficient_table->second_coefficient;
        put(game, frame.at(0x2Cu), first);
        put(game, frame.at(0x30u), second);
        put(game, frame.at(0x34u), third);
        Ptr<float> coefficient = bit_field(flags, 6u, 1u) == 1u ? data_default_scroll_coefficient.address : frame.at(0x2Cu);
        cursor = self->style.fA8;
        u32 index = cursor - 1u;
        fixed_count = 0u;
        first_fixed = 0u;
        above_cursor = 0.0f;
        objects_height = 0.0f;
        cursor_top = 0.0f;
        cursor_height = 0.0f;
        if (signed_of(cursor + 1u) >= signed_of(index)) {
            do {
                if (is_item_index_valid(game, self, index) != 0u) {
                    const Ptr<Object_089D1908_node> node = get_active_array_element(game, self, index);
                    u32 bits = node->bits;
                    float width = self->style.f68;
                    float height = self->style.f6C;
                    bits = with_bit_field(bits, 0u, 19u, 1u);
                    node->bits = bits;
                    if (signed_of(self->style.fB0) < 0 && (self->style.f5C & 1u) != 0u) {
                        if (mark_cursor != 0u && index == self->style.fA8) node->bits = bits | 0x80000u;
                        const float grow_width = self->style.f48 - 1.0f;
                        const float grow_height = self->style.f4C - 1.0f;
                        const float weight = *coefficient;
                        width = psp_mul(width, psp_mul(grow_width, weight) + 1.0f);
                        height = psp_mul(height, psp_mul(weight, grow_height) + 1.0f);
                    }
                    float node_width = node->width;
                    float node_height = node->height;
                    if (node_width <= 0.0f) node_width = self->style.f68;
                    if (node_height <= 0.0f) node_height = self->style.f6C;
                    if (!(width == node_width)) {
                        node_width = ease_toward_target(game, self, width, node_width, width - self->style.f68, ease_step);
                    }
                    if (!(height == node_height)) {
                        node_height = ease_toward_target(game, self, height, node_height, height - self->style.f6C, ease_step);
                    }
                    ++fixed_count;
                    node->height = node_height;
                    node->width = node_width;
                    if (fixed_count == 1u) {
                        first_fixed = index;
                        above_cursor = psp_mul(row_pitch, static_cast<float>(signed_of(index)));
                    }
                    const float extent = get_item_second_oriented_value(game, self, index);
                    cursor = self->style.fA8;
                    if (index == cursor) {
                        cursor_top = above_cursor + objects_height;
                        cursor_height = extent;
                    }
                    objects_height = objects_height + (extent + self->style.f38);
                }
                ++index;
                ++coefficient;
            } while (signed_of(cursor + 1u) >= signed_of(index));
            if (signed_of(fixed_count) > 0) objects_height -= self->style.f38;
            flags = self->style.f5C;
        }
        base_row = fixed_count + first_fixed - 1u;
    }

    // Where the scroll offset has to go, and the height of the whole list.
    const float position_top = psp_mul(row_pitch, static_cast<float>(signed_of(cursor)));
    const float anchor = self->style.f50;
    const float anchored_top = position_top + psp_mul(item_height, anchor);
    const float anchored_cursor = cursor_top + psp_mul(cursor_height, anchor);
    const float anchored_page = psp_mul(page, anchor);
    float goal = anchored_page - anchored_top;
    float residual = anchored_cursor - anchored_top;
    const u32 row_count = count_entries_with_extra(game, self);
    const float total = objects_height + psp_mul(row_pitch, static_cast<float>(signed_of(row_count - fixed_count)));
    if ((flags & 0xCu) == 0u) {
        if (page <= total) {
            goal = anchored_page - anchored_cursor;
            if (0.0f < goal) goal = 0.0f;
            residual = 0.0f;
            if (goal + total < page) goal = page - total;
        } else {
            goal = page - total;
            const float scale = func_089CD1F0(game, self);
            residual = 0.0f;
            goal = psp_mul(goal, scale);
        }
    }

    // +0x190 is the offset aimed at, +0x18C the one drawn, +0x194 the residual.
    if (self->style.fB4 == 0xFFFFFFFFu) {
        self->style.fB4 = 0xFFFFFFFEu;
        self->style.nextline_offset = goal;
        self->style.f9C = goal;
        self->style.type_spacing = residual;
    }
    const float previous_goal = self->style.nextline_offset;
    float offset = self->style.f9C;
    if (!(goal == previous_goal)) {
        const float previous_residual = self->style.type_spacing;
        self->style.nextline_offset = goal;
        offset = offset - (previous_residual - residual);
        self->style.f9C = offset;
    }
    self->style.type_spacing = residual;
    if (!(goal == offset)) {
        const float distance = offset - goal;
        if (page < distance) {
            offset = goal + page;
        } else if (distance < -page) {
            offset = goal - page;
        } else {
            offset = ease_toward_target(game, self, goal, offset, self->style.f68, ease_step);
            flags = self->style.f5C;
        }
        self->style.f9C = offset;
    }
    const float scroll = offset - residual;
    if ((flags & 4u) == 0u) {
        const float drawn_height = get_list_item_height(game, self);
        set_adjustment_fade_window(game, pointer_cast<Object_0898D9C0>(self), -scroll, page, total, drawn_height);
    }

    // The row window +0x1B0..+0x1B4; the one it replaces goes to +0x1B8..+0x1BC.
    const u32 old_first = self->style.fC0;
    const u32 old_last = self->style.fC4;
    self->style.fC8 = old_first;
    self->style.fCC.begin = old_last;
    u32 row;
    u32 last_row;
    float margin;
    if (total < page) {
        self->style.fC0 = 0u;
        const u32 rows = count_entries_with_extra(game, self);
        margin = self->style.f34;
        last_row = rows - 1u;
        row = 0u;
        self->style.fC4 = last_row;
    } else {
        margin = self->style.f34;
        const float span = page - scroll;
        const float walked = above_cursor + objects_height;
        const float top_limit = -scroll - margin;
        const float bottom_limit = margin + span;
        if (above_cursor < top_limit) {
            if (walked < top_limit) {
                const u32 low = base_row + static_cast<u32>(gt::trunc_word((top_limit - walked) / row_pitch)) + 1u;
                const u32 high = base_row + static_cast<u32>(gt::trunc_word((bottom_limit - walked) / row_pitch)) + 1u;
                self->style.fC0 = low;
                self->style.fC4 = high;
            } else {
                self->style.fC0 = first_fixed;
                self->style.fC4 = base_row + static_cast<u32>(gt::trunc_word((bottom_limit - walked) / row_pitch)) + 1u;
            }
        } else if (walked < bottom_limit) {
            self->style.fC0 = first_fixed - static_cast<u32>(gt::trunc_word((above_cursor - top_limit) / row_pitch)) - 1u;
            self->style.fC4 = base_row + static_cast<u32>(gt::trunc_word((bottom_limit - walked) / row_pitch)) + 1u;
        } else if (bottom_limit < above_cursor) {
            const u32 high = first_fixed - static_cast<u32>(gt::trunc_word((above_cursor - bottom_limit) / row_pitch)) - 1u;
            const u32 low = first_fixed - static_cast<u32>(gt::trunc_word((above_cursor - top_limit) / row_pitch)) - 1u;
            self->style.fC0 = low;
            self->style.fC4 = high;
        } else {
            self->style.fC4 = base_row;
            self->style.fC0 = first_fixed - static_cast<u32>(gt::trunc_word((above_cursor - top_limit) / row_pitch)) - 1u;
        }
        const u32 window_flags = self->style.f5C;
        row = self->style.fC0;
        if ((window_flags & 4u) == 0u) {
            if (signed_of(row) < 0) {
                self->style.fC0 = 0u;
                row = 0u;
            }
            const u32 rows = count_entries_with_extra(game, self);
            last_row = self->style.fC4;
            if (signed_of(last_row) >= signed_of(rows)) {
                last_row = rows - 1u;
                self->style.fC4 = last_row;
            }
        } else {
            last_row = self->style.fC4;
        }
    }

    // Places and draws every row of the window.
    float draw_top = scroll + psp_mul(row_pitch, static_cast<float>(signed_of(row))) + margin;
    while (signed_of(last_row) >= signed_of(row)) {
        if (is_item_index_valid(game, self, row) == 0u) {
            if (self->style.f98 != 0u && row == self->style.fA8) {
                const float base = get_rectangle_float_by_mode(game, self);
                const float gap = base - get_cross_axis_size(game, self);
                const float factor = func_089CD20C(game, self);
                set_position_with_axis_swap(game, self, draw_top, psp_mul(gap, factor));
                last_row = self->style.fC4;
            }
        } else {
            const u32 selected = self->style.fA8;
            if (signed_of(row) < signed_of(selected - 1u) || signed_of(selected + 1u) < signed_of(row)) {
                const Ptr<Object_089D1908_node> node = get_active_array_element(game, self, row);
                float node_width = node->width;
                const float width = self->style.f68;
                const float height = self->style.f6C;
                float node_height = node->height;
                if (node_width <= 0.0f) node_width = width;
                if (node_height <= 0.0f) node_height = height;
                if (!(node_width == width)) {
                    node_width =
                        ease_toward_target(game, self, width, node_width, width - width, ease_step);
                }
                if (!(node_height == height)) {
                    node_height = ease_toward_target(game, self, height, node_height, height - self->style.f6C, ease_step);
                }
                const u32 bits = node->bits;
                node->width = node_width;
                node->bits = with_bit_field(bits, 0u, 19u, 1u);
                node->height = node_height;
            }
            if (self->style.f98 != 0u && row == self->style.fA8) {
                const float base = get_rectangle_float_by_mode(game, self);
                const float gap = base - get_cross_axis_size(game, self);
                const float factor = func_089CD20C(game, self);
                set_position_with_axis_swap(game, self, draw_top, psp_mul(gap, factor));
                draw_top = draw_top + get_main_axis_size(game, self);
            }
            const float base = get_rectangle_float_by_mode(game, self);
            const float gap = base - get_item_first_oriented_value(game, self, row);
            const float factor = func_089CD20C(game, self);
            set_item_floats_by_orientation(game, self, row, draw_top, psp_mul(gap, factor));
            const float extent = get_item_second_oriented_value(game, self, row);
            const float spacing = self->style.f38;
            last_row = self->style.fC4;
            draw_top = draw_top + (extent + spacing);
        }
        ++row;
    }

    // The rows that entered the window and the rows that left it, as two lists of row numbers.
    GT_LOCAL(u32, changed_list, 0x20u);
    GT_LOCAL(u32, count_list, 0x24u);
    func_08A983D8(game, &changed_list, &g_empty_holder);
    func_08A983D8(game, &count_list, &g_empty_holder);
    row = self->style.fC0;
    last_row = self->style.fC4;
    u32 previous = self->style.fC8;
    while (signed_of(last_row) >= signed_of(row)) {
        if (signed_of(row) >= signed_of(previous) && s32_at(game, self + 0x1BCu) >= signed_of(row)) {
            const u32 count = get_item_flags(game, self, row);
            if (signed_of(count) > 0) {
                const u32 top_index = count - 1u;
                if (top_index == 0u) append_row_zr920(game, address_of(count_list), row, frame.at(0x18u), frame.at(0x1Cu));
                set_item_flags(game, self, row, top_index);
                last_row = self->style.fC4;
                previous = self->style.fC8;
            }
        } else if (get_record_flag_bit0(game, self, row) == 0u) {
            set_item_flag_bit16(game, self, row, 1u);
            set_item_flags(game, self, row, 0u);
            if (get_record_flag_bit17(game, self, row) != 0u && get_record_flag_bit18(game, self, row) != 0u) {
                append_row_zr920(game, address_of(changed_list), row, frame.at(0x10u), frame.at(0x14u));
            }
            last_row = self->style.fC4;
            previous = self->style.fC8;
        }
        ++row;
    }
    u32 previous_last = self->style.fCC.begin;
    row = previous;
    while (signed_of(previous_last) >= signed_of(row)) {
        if (signed_of(row) < signed_of(self->style.fC0) || signed_of(self->style.fC4) < signed_of(row)) {
            if (get_record_flag_bit0(game, self, row) != 0u) {
                set_item_flag_bit16(game, self, row, 0u);
                set_item_flags(game, self, row, 0u);
                if (get_record_flag_bit17(game, self, row) != 0u && get_record_flag_bit18(game, self, row) != 0u) {
                    append_row_zr920(game, address_of(changed_list), row, frame.at(8u), frame.at(0xCu));
                }
                previous_last = self->style.fCC.begin;
            }
        }
        ++row;
    }

    // One event per list that got entries, gated by +0x180 and +0x17C.
    if (self->style.f90 != 0u && changed_list != 0u) {
        GT_LOCAL(u32, array, 0x28u);
        ArrayObject_make(game, &array, 1u);
        const u32 element = word(game, array + 0x14u);
        GT_LOCAL(u32, event, 0x2Cu);
        if (element != address_of(changed_list)) gt_core_holder_reset(game, element, changed_list);
        add_new_script_event_2(game, address_of(event), target, self, self + 0x180u, address_of(array));
        const Ptr<Object_089D1908_object> object = event;
        if (object == 0u) gt_core_null_object_check(game);
        object->f18 = 0xAu;
        push_event(game, target->event_listener, &event);
        gt_core_holder_destroy(game, &event);
        gt_core_holder_destroy(game, &array);
    }
    if (self->style.f8C != 0u && count_list != 0u) {
        GT_LOCAL(u32, array, 0x2Cu);
        ArrayObject_make(game, &array, 1u);
        const u32 element = word(game, array + 0x14u);
        GT_LOCAL(u32, event, 0x28u);
        if (element != address_of(count_list)) gt_core_holder_reset(game, element, count_list);
        add_new_script_event_2(game, address_of(event), target, self, self + 0x17Cu, address_of(array));
        const Ptr<Object_089D1908_object_v2> object = event;
        if (object == 0u) gt_core_null_object_check(game);
        object->f18 = 0x14u;
        push_event(game, target->event_listener, &event);
        gt_core_holder_destroy(game, &event);
        gt_core_holder_destroy(game, &array);
    }
    // The cursor event (+0x184), with the new and the old position.
    if (self->style.f94 != 0u && self->style.fA8 != self->style.fAC) {
        GT_LOCAL(u32, array, 0x28u);
        ArrayObject_make(game, &array, 2u);
        const u32 new_element = word(game, array + 0x14u);
        GT_LOCAL(u32, new_value, 4u);
        adhoc_new_integer_object(game, address_of(new_value), self->style.fA8);
        if (new_element != address_of(new_value)) gt_core_holder_reset(game, new_element, new_value);
        gt_core_holder_destroy(game, &new_value);
        const u32 old_element = word(game, array + 0x14u) + 4u;
        GT_LOCAL(u32, old_value, 0u);
        adhoc_new_integer_object(game, address_of(old_value), self->style.fAC);
        if (old_element != address_of(old_value)) gt_core_holder_reset(game, old_element, old_value);
        gt_core_holder_destroy(game, &old_value);
        self->style.fAC = self->style.fA8;
        GT_LOCAL(u32, event, 0x2Cu);
        add_new_script_event_2(game, address_of(event), target, self, self + 0x184u, address_of(array));
        push_event(game, target->event_listener, &event);
        gt_core_holder_destroy(game, &event);
        gt_core_holder_destroy(game, &array);
    }
    gt_core_holder_destroy(game, &count_list);
    gt_core_holder_destroy(game, &changed_list);
}

} // namespace gt::game
