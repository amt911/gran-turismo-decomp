// Structured rewrites of functions from 089D1908 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D1908 {

using namespace gt::game::structured;

namespace {

// Appends the integer `row` to the array of the list held at `list`, creating the list first when the holder is empty.
static void append_row_zr920(Runtime &rt, AllegrexContext &ctx, u32 list, u32 row, u32 value, u32 temporary) {
    u32 object = word(rt, list);
    if (object == 0u) {
        call(rt, ctx, 0x08A98A70u, {temporary});
        call(rt, ctx, guest::holder_reset, {list, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
        object = word(rt, list);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6A44u});
    }
    const u32 vector = object + 0x14u;
    call(rt, ctx, guest::new_integer_object, {value, row});
    u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    if (end != capacity) {
        if (end != 0u) {
            call(rt, ctx, 0x08A76ABCu, {end, value});
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 4u);
    } else {
        call(rt, ctx, 0x08B8A03Cu, {vector, end, value});
    }
    call(rt, ctx, guest::holder_destroy, {value});
}

} // namespace

// Per-frame update of a scrolling list (self, event target): lays out the rows, eases the scroll offset, moves the visible
// row window and sends events for the rows that entered or left it and for a moved cursor.
void func_089D1908(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA0u);

    const u32 mark_cursor = call(rt, ctx, 0x08969330u, {self, target});
    const u32 pending = word(rt, self + 0x1A4u);
    if (signed_of(pending) >= 0) {
        call(rt, ctx, 0x089CE820u, {self, pending});
        put(rt, self + 0x1A4u, 0xFFFFFFFFu);
    }
    if (signed_of(call(rt, ctx, 0x089CE170u, {self, word(rt, self + 0x198u)})) < 0) return;

    // A requested reset releases every row of the window and empties it.
    if (u8_at(rt, self + 0x1C4u) != 0u) {
        u32 row = word(rt, self + 0x1B0u);
        const s32 last = s32_at(rt, self + 0x1B4u);
        put8(rt, self + 0x1C4u, 0u);
        if (last >= signed_of(row)) {
            do {
                call(rt, ctx, 0x089CEE00u, {self, row, 0u});
                ++row;
            } while (s32_at(rt, self + 0x1B4u) >= signed_of(row));
        }
        put(rt, self + 0x1B4u, 0xFFFFFFFFu);
        put(rt, self + 0x1B0u, 0u);
    }

    const float item_height = call_float(rt, ctx, 0x089CD180u, {self});
    const float row_pitch = item_height + float_at(rt, self + 0x128u);
    const float page = call_float(rt, ctx, 0x089CD910u, {self});
    const float ease_factor = float_at(rt, self + 0x134u);
    const float ease_step = psp_mul(ease_factor, call_float(rt, ctx, 0x089A8E94u, {target}));

    u32 cursor;
    u32 base_row;
    u32 flags;
    u32 fixed_count;
    u32 first_fixed;
    float above_cursor;    // height in front of the first visible object
    float objects_height;  // sum of the heights of the row objects
    float cursor_top;
    float cursor_height;
    if (word(rt, self + 0x188u) != 0u) {
        const float position = static_cast<float>(s32_at(rt, self + 0x198u));
        above_cursor = psp_mul(row_pitch, position);
        objects_height = call_float(rt, ctx, 0x089CD9C0u, {self});
        base_row = word(rt, self + 0x198u);
        cursor_height = call_float(rt, ctx, 0x089CD9C0u, {self});
        cursor_top = above_cursor;
        cursor = word(rt, self + 0x198u);
        flags = word(rt, self + 0x14Cu);
        first_fixed = base_row;
        fixed_count = 1u;
    } else {
        constexpr u32 coefficient_table = 0x08C8CDECu;
        flags = word(rt, self + 0x14Cu);
        const u32 third = word(rt, coefficient_table + 8u);
        const u32 first = word(rt, coefficient_table);
        const u32 second = word(rt, coefficient_table + 4u);
        put(rt, frame.at(0x2Cu), first);
        put(rt, frame.at(0x30u), second);
        put(rt, frame.at(0x34u), third);
        u32 coefficient = bit_field(flags, 6u, 1u) == 1u ? 0x08C8CDE0u : frame.at(0x2Cu);
        cursor = word(rt, self + 0x198u);
        u32 index = cursor - 1u;
        fixed_count = 0u;
        first_fixed = 0u;
        above_cursor = 0.0f;
        objects_height = 0.0f;
        cursor_top = 0.0f;
        cursor_height = 0.0f;
        if (signed_of(cursor + 1u) >= signed_of(index)) {
            do {
                if (call(rt, ctx, 0x089CE03Cu, {self, index}) != 0u) {
                    const u32 node = call(rt, ctx, 0x089CE1F4u, {self, index});
                    u32 bits = word(rt, node + 0x20u);
                    float width = float_at(rt, self + 0x158u);
                    float height = float_at(rt, self + 0x15Cu);
                    bits = with_bit_field(bits, 0u, 19u, 1u);
                    put(rt, node + 0x20u, bits);
                    if (s32_at(rt, self + 0x1A0u) < 0 && (word(rt, self + 0x14Cu) & 1u) != 0u) {
                        if (mark_cursor != 0u && index == word(rt, self + 0x198u)) put(rt, node + 0x20u, bits | 0x80000u);
                        const float grow_width = float_at(rt, self + 0x138u) - 1.0f;
                        const float grow_height = float_at(rt, self + 0x13Cu) - 1.0f;
                        const float weight = float_at(rt, coefficient);
                        width = psp_mul(width, psp_mul(grow_width, weight) + 1.0f);
                        height = psp_mul(height, psp_mul(weight, grow_height) + 1.0f);
                    }
                    float node_width = float_at(rt, node + 0x18u);
                    float node_height = float_at(rt, node + 0x1Cu);
                    if (node_width <= 0.0f) node_width = float_at(rt, self + 0x158u);
                    if (node_height <= 0.0f) node_height = float_at(rt, self + 0x15Cu);
                    if (!(width == node_width)) {
                        node_width = call_float(rt, ctx, 0x089CD7ECu, {self},
                                                {width, node_width, width - float_at(rt, self + 0x158u), ease_step});
                    }
                    if (!(height == node_height)) {
                        node_height = call_float(rt, ctx, 0x089CD7ECu, {self},
                                                 {height, node_height, height - float_at(rt, self + 0x15Cu), ease_step});
                    }
                    ++fixed_count;
                    put_float(rt, node + 0x1Cu, node_height);
                    put_float(rt, node + 0x18u, node_width);
                    if (fixed_count == 1u) {
                        first_fixed = index;
                        above_cursor = psp_mul(row_pitch, static_cast<float>(signed_of(index)));
                    }
                    const float extent = call_float(rt, ctx, 0x089CFC94u, {self, index});
                    cursor = word(rt, self + 0x198u);
                    if (index == cursor) {
                        cursor_top = above_cursor + objects_height;
                        cursor_height = extent;
                    }
                    objects_height = objects_height + (extent + float_at(rt, self + 0x128u));
                }
                ++index;
                coefficient += 4u;
            } while (signed_of(cursor + 1u) >= signed_of(index));
            if (signed_of(fixed_count) > 0) objects_height -= float_at(rt, self + 0x128u);
            flags = word(rt, self + 0x14Cu);
        }
        base_row = fixed_count + first_fixed - 1u;
    }

    // Where the scroll offset has to go, and the height of the whole list.
    const float position_top = psp_mul(row_pitch, static_cast<float>(signed_of(cursor)));
    const float anchor = float_at(rt, self + 0x140u);
    const float anchored_top = position_top + psp_mul(item_height, anchor);
    const float anchored_cursor = cursor_top + psp_mul(cursor_height, anchor);
    const float anchored_page = psp_mul(page, anchor);
    float goal = anchored_page - anchored_top;
    float residual = anchored_cursor - anchored_top;
    const u32 row_count = call(rt, ctx, 0x089CE0F8u, {self});
    const float total = objects_height + psp_mul(row_pitch, static_cast<float>(signed_of(row_count - fixed_count)));
    if ((flags & 0xCu) == 0u) {
        if (page <= total) {
            goal = anchored_page - anchored_cursor;
            if (0.0f < goal) goal = 0.0f;
            residual = 0.0f;
            if (goal + total < page) goal = page - total;
        } else {
            goal = page - total;
            const float scale = call_float(rt, ctx, 0x089CD1F0u, {self});
            residual = 0.0f;
            goal = psp_mul(goal, scale);
        }
    }

    // +0x190 is the offset aimed at, +0x18C the one drawn, +0x194 the residual.
    if (word(rt, self + 0x1A4u) == 0xFFFFFFFFu) {
        put(rt, self + 0x1A4u, 0xFFFFFFFEu);
        put_float(rt, self + 0x190u, goal);
        put_float(rt, self + 0x18Cu, goal);
        put_float(rt, self + 0x194u, residual);
    }
    const float previous_goal = float_at(rt, self + 0x190u);
    float offset = float_at(rt, self + 0x18Cu);
    if (!(goal == previous_goal)) {
        const float previous_residual = float_at(rt, self + 0x194u);
        put_float(rt, self + 0x190u, goal);
        offset = offset - (previous_residual - residual);
        put_float(rt, self + 0x18Cu, offset);
    }
    put_float(rt, self + 0x194u, residual);
    if (!(goal == offset)) {
        const float distance = offset - goal;
        if (page < distance) {
            offset = goal + page;
        } else if (distance < -page) {
            offset = goal - page;
        } else {
            offset = call_float(rt, ctx, 0x089CD7ECu, {self}, {goal, offset, float_at(rt, self + 0x158u), ease_step});
            flags = word(rt, self + 0x14Cu);
        }
        put_float(rt, self + 0x18Cu, offset);
    }
    const float scroll = offset - residual;
    if ((flags & 4u) == 0u) {
        const float drawn_height = call_float(rt, ctx, 0x089CD180u, {self});
        call(rt, ctx, 0x08995064u, {self}, {-scroll, page, total, drawn_height});
    }

    // The row window +0x1B0..+0x1B4; the one it replaces goes to +0x1B8..+0x1BC.
    const u32 old_first = word(rt, self + 0x1B0u);
    const u32 old_last = word(rt, self + 0x1B4u);
    put(rt, self + 0x1B8u, old_first);
    put(rt, self + 0x1BCu, old_last);
    u32 row;
    u32 last_row;
    float margin;
    if (total < page) {
        put(rt, self + 0x1B0u, 0u);
        const u32 rows = call(rt, ctx, 0x089CE0F8u, {self});
        margin = float_at(rt, self + 0x124u);
        last_row = rows - 1u;
        row = 0u;
        put(rt, self + 0x1B4u, last_row);
    } else {
        margin = float_at(rt, self + 0x124u);
        const float span = page - scroll;
        const float walked = above_cursor + objects_height;
        const float top_limit = -scroll - margin;
        const float bottom_limit = margin + span;
        if (above_cursor < top_limit) {
            if (walked < top_limit) {
                const u32 low = base_row + static_cast<u32>(gt::trunc_word((top_limit - walked) / row_pitch)) + 1u;
                const u32 high = base_row + static_cast<u32>(gt::trunc_word((bottom_limit - walked) / row_pitch)) + 1u;
                put(rt, self + 0x1B0u, low);
                put(rt, self + 0x1B4u, high);
            } else {
                put(rt, self + 0x1B0u, first_fixed);
                put(rt, self + 0x1B4u,
                    base_row + static_cast<u32>(gt::trunc_word((bottom_limit - walked) / row_pitch)) + 1u);
            }
        } else if (walked < bottom_limit) {
            put(rt, self + 0x1B0u,
                first_fixed - static_cast<u32>(gt::trunc_word((above_cursor - top_limit) / row_pitch)) - 1u);
            put(rt, self + 0x1B4u, base_row + static_cast<u32>(gt::trunc_word((bottom_limit - walked) / row_pitch)) + 1u);
        } else if (bottom_limit < above_cursor) {
            const u32 high = first_fixed - static_cast<u32>(gt::trunc_word((above_cursor - bottom_limit) / row_pitch)) - 1u;
            const u32 low = first_fixed - static_cast<u32>(gt::trunc_word((above_cursor - top_limit) / row_pitch)) - 1u;
            put(rt, self + 0x1B0u, low);
            put(rt, self + 0x1B4u, high);
        } else {
            put(rt, self + 0x1B4u, base_row);
            put(rt, self + 0x1B0u,
                first_fixed - static_cast<u32>(gt::trunc_word((above_cursor - top_limit) / row_pitch)) - 1u);
        }
        const u32 window_flags = word(rt, self + 0x14Cu);
        row = word(rt, self + 0x1B0u);
        if ((window_flags & 4u) == 0u) {
            if (signed_of(row) < 0) {
                put(rt, self + 0x1B0u, 0u);
                row = 0u;
            }
            const u32 rows = call(rt, ctx, 0x089CE0F8u, {self});
            last_row = word(rt, self + 0x1B4u);
            if (signed_of(last_row) >= signed_of(rows)) {
                last_row = rows - 1u;
                put(rt, self + 0x1B4u, last_row);
            }
        } else {
            last_row = word(rt, self + 0x1B4u);
        }
    }

    // Places and draws every row of the window.
    float draw_top = scroll + psp_mul(row_pitch, static_cast<float>(signed_of(row))) + margin;
    while (signed_of(last_row) >= signed_of(row)) {
        if (call(rt, ctx, 0x089CE03Cu, {self, row}) == 0u) {
            if (word(rt, self + 0x188u) != 0u && row == word(rt, self + 0x198u)) {
                const float base = call_float(rt, ctx, 0x089CD978u, {self});
                const float gap = base - call_float(rt, ctx, 0x089CD6ACu, {self});
                const float factor = call_float(rt, ctx, 0x089CD20Cu, {self});
                call(rt, ctx, 0x089CD738u, {self}, {draw_top, psp_mul(gap, factor)});
                last_row = word(rt, self + 0x1B4u);
            }
        } else {
            const u32 selected = word(rt, self + 0x198u);
            if (signed_of(row) < signed_of(selected - 1u) || signed_of(selected + 1u) < signed_of(row)) {
                const u32 node = call(rt, ctx, 0x089CE1F4u, {self, row});
                float node_width = float_at(rt, node + 0x18u);
                const float width = float_at(rt, self + 0x158u);
                const float height = float_at(rt, self + 0x15Cu);
                float node_height = float_at(rt, node + 0x1Cu);
                if (node_width <= 0.0f) node_width = width;
                if (node_height <= 0.0f) node_height = height;
                if (!(node_width == width)) {
                    node_width =
                        call_float(rt, ctx, 0x089CD7ECu, {self}, {width, node_width, width - width, ease_step});
                }
                if (!(node_height == height)) {
                    node_height = call_float(rt, ctx, 0x089CD7ECu, {self},
                                             {height, node_height, height - float_at(rt, self + 0x15Cu), ease_step});
                }
                const u32 bits = word(rt, node + 0x20u);
                put_float(rt, node + 0x18u, node_width);
                put(rt, node + 0x20u, with_bit_field(bits, 0u, 19u, 1u));
                put_float(rt, node + 0x1Cu, node_height);
            }
            if (word(rt, self + 0x188u) != 0u && row == word(rt, self + 0x198u)) {
                const float base = call_float(rt, ctx, 0x089CD978u, {self});
                const float gap = base - call_float(rt, ctx, 0x089CD6ACu, {self});
                const float factor = call_float(rt, ctx, 0x089CD20Cu, {self});
                call(rt, ctx, 0x089CD738u, {self}, {draw_top, psp_mul(gap, factor)});
                draw_top = draw_top + call_float(rt, ctx, 0x089CD9C0u, {self});
            }
            const float base = call_float(rt, ctx, 0x089CD978u, {self});
            const float gap = base - call_float(rt, ctx, 0x089CFC5Cu, {self, row});
            const float factor = call_float(rt, ctx, 0x089CD20Cu, {self});
            call(rt, ctx, 0x089CEF8Cu, {self, row}, {draw_top, psp_mul(gap, factor)});
            const float extent = call_float(rt, ctx, 0x089CFC94u, {self, row});
            const float spacing = float_at(rt, self + 0x128u);
            last_row = word(rt, self + 0x1B4u);
            draw_top = draw_top + (extent + spacing);
        }
        ++row;
    }

    // The rows that entered the window and the rows that left it, as two lists of row numbers.
    const u32 changed_list = frame.at(0x20u);
    const u32 count_list = frame.at(0x24u);
    call(rt, ctx, 0x08A983D8u, {changed_list, 0x08CF6ED8u});
    call(rt, ctx, 0x08A983D8u, {count_list, 0x08CF6ED8u});
    row = word(rt, self + 0x1B0u);
    last_row = word(rt, self + 0x1B4u);
    u32 previous = word(rt, self + 0x1B8u);
    while (signed_of(last_row) >= signed_of(row)) {
        if (signed_of(row) >= signed_of(previous) && s32_at(rt, self + 0x1BCu) >= signed_of(row)) {
            const u32 count = call(rt, ctx, 0x089CF7C8u, {self, row});
            if (signed_of(count) > 0) {
                const u32 top_index = count - 1u;
                if (top_index == 0u) append_row_zr920(rt, ctx, count_list, row, frame.at(0x18u), frame.at(0x1Cu));
                call(rt, ctx, 0x089CE964u, {self, row, top_index});
                last_row = word(rt, self + 0x1B4u);
                previous = word(rt, self + 0x1B8u);
            }
        } else if (call(rt, ctx, 0x089CFBACu, {self, row}) == 0u) {
            call(rt, ctx, 0x089CEE00u, {self, row, 1u});
            call(rt, ctx, 0x089CE964u, {self, row, 0u});
            if (call(rt, ctx, 0x089CF924u, {self, row}) != 0u && call(rt, ctx, 0x089CF874u, {self, row}) != 0u) {
                append_row_zr920(rt, ctx, changed_list, row, frame.at(0x10u), frame.at(0x14u));
            }
            last_row = word(rt, self + 0x1B4u);
            previous = word(rt, self + 0x1B8u);
        }
        ++row;
    }
    u32 previous_last = word(rt, self + 0x1BCu);
    row = previous;
    while (signed_of(previous_last) >= signed_of(row)) {
        if (signed_of(row) < s32_at(rt, self + 0x1B0u) || s32_at(rt, self + 0x1B4u) < signed_of(row)) {
            if (call(rt, ctx, 0x089CFBACu, {self, row}) != 0u) {
                call(rt, ctx, 0x089CEE00u, {self, row, 0u});
                call(rt, ctx, 0x089CE964u, {self, row, 0u});
                if (call(rt, ctx, 0x089CF924u, {self, row}) != 0u && call(rt, ctx, 0x089CF874u, {self, row}) != 0u) {
                    append_row_zr920(rt, ctx, changed_list, row, frame.at(8u), frame.at(0xCu));
                }
                previous_last = word(rt, self + 0x1BCu);
            }
        }
        ++row;
    }

    // One event per list that got entries, gated by +0x180 and +0x17C.
    if (word(rt, self + 0x180u) != 0u && word(rt, changed_list) != 0u) {
        const u32 array = frame.at(0x28u);
        call(rt, ctx, 0x08A98C1Cu, {array, 1u});
        const u32 element = word(rt, word(rt, array) + 0x14u);
        const u32 event = frame.at(0x2Cu);
        if (element != changed_list) call(rt, ctx, guest::holder_reset, {element, word(rt, changed_list)});
        call(rt, ctx, 0x0899C97Cu, {event, target, self, self + 0x180u, array});
        const u32 object = word(rt, event);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6A4Cu});
        put(rt, object + 0x18u, 0xAu);
        call(rt, ctx, 0x0897783Cu, {word(rt, target + 0x14u), event});
        call(rt, ctx, guest::holder_destroy, {event});
        call(rt, ctx, guest::holder_destroy, {array});
    }
    if (word(rt, self + 0x17Cu) != 0u && word(rt, count_list) != 0u) {
        const u32 array = frame.at(0x2Cu);
        call(rt, ctx, 0x08A98C1Cu, {array, 1u});
        const u32 element = word(rt, word(rt, array) + 0x14u);
        const u32 event = frame.at(0x28u);
        if (element != count_list) call(rt, ctx, guest::holder_reset, {element, word(rt, count_list)});
        call(rt, ctx, 0x0899C97Cu, {event, target, self, self + 0x17Cu, array});
        const u32 object = word(rt, event);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6A4Cu});
        put(rt, object + 0x18u, 0x14u);
        call(rt, ctx, 0x0897783Cu, {word(rt, target + 0x14u), event});
        call(rt, ctx, guest::holder_destroy, {event});
        call(rt, ctx, guest::holder_destroy, {array});
    }
    // The cursor event (+0x184), with the new and the old position.
    if (word(rt, self + 0x184u) != 0u && word(rt, self + 0x198u) != word(rt, self + 0x19Cu)) {
        const u32 array = frame.at(0x28u);
        call(rt, ctx, 0x08A98C1Cu, {array, 2u});
        const u32 new_element = word(rt, word(rt, array) + 0x14u);
        const u32 new_value = frame.at(4u);
        call(rt, ctx, guest::new_integer_object, {new_value, word(rt, self + 0x198u)});
        if (new_element != new_value) call(rt, ctx, guest::holder_reset, {new_element, word(rt, new_value)});
        call(rt, ctx, guest::holder_destroy, {new_value});
        const u32 old_element = word(rt, word(rt, array) + 0x14u) + 4u;
        const u32 old_value = frame.at(0u);
        call(rt, ctx, guest::new_integer_object, {old_value, word(rt, self + 0x19Cu)});
        if (old_element != old_value) call(rt, ctx, guest::holder_reset, {old_element, word(rt, old_value)});
        call(rt, ctx, guest::holder_destroy, {old_value});
        put(rt, self + 0x19Cu, word(rt, self + 0x198u));
        const u32 event = frame.at(0x2Cu);
        call(rt, ctx, 0x0899C97Cu, {event, target, self, self + 0x184u, array});
        call(rt, ctx, 0x0897783Cu, {word(rt, target + 0x14u), event});
        call(rt, ctx, guest::holder_destroy, {event});
        call(rt, ctx, guest::holder_destroy, {array});
    }
    call(rt, ctx, guest::holder_destroy, {count_list});
    call(rt, ctx, guest::holder_destroy, {changed_list});
}

} // namespace st_089D1908
} // namespace gt::game

GT_DECOMP(0x089D1908u, gt::game::st_089D1908::func_089D1908, gt::ReturnKind::Word);
