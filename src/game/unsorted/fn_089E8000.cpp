// Functions from 089E8000 on, in address order.
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// mIconBox_notify_item_and_restore_selection(this, x) -> 1: mWidget_notify_item_and_call_handler(this, x); with a pending index (+0x1A4 >= 0), leave_drag_mode(this,
// x) and mIconBox_set_focus_index(this, it); then mIconBox_set_focus_index(this, +0x19C).
GT_FUNCTION(0x089E81CCu, mIconBox_notify_item_and_restore_selection, Word, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> x, u32 owner)) {
    GT_FRAME(0x10u);
    (void)mWidget_notify_item_and_call_handler(game, pointer_cast<Object_08808D54>(self), x, owner);
    const u32 pending = word(game, self + 420u);
    if (static_cast<s32>(pending) >= 0) {
        (void)leave_drag_mode(game, self, x);
        (void)mIconBox_set_focus_index(game, pointer_cast<Object_089699D8>(self), pending);
    }
    (void)mIconBox_set_focus_index(game, pointer_cast<Object_089699D8>(self), word(game, self + 412u));
    return 1u;
}

GT_FUNCTION(0x089E8408u, resize_item_grid, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> flag, u32 width, u32 height)) {
    constexpr u32 kMutexA = &g_m_icon_box_grid_mutex;
    constexpr u32 kMutexB = &g_m_icon_box_items_mutex;
    const u32 count = width * height;
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A5BAB8_1, local_4, 4u);
    GT_LOCAL(Object_08A5BAB8_1, local_8, 8u);
    GT_LOCAL(Object_08A5BAB8, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAB8, local_14, 0x14u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(u32, local_20, 0x20u);

    const Ptr<Object_089E8408_record> record = (self + self->cursor.f0 * 12u + 0x160u);
    const Ptr<Object_089E8408_current> current = address_of(record->current);
    put(game, frame.at(0x48u), width);
    put(game, frame.at(0x4Cu), height);
    put(game, frame.at(0x44u), current);
    const u32 old_size = static_cast<u32>(static_cast<s32>(current->f0[1u] - current->f0[0u]) >> 2);
    put(game, frame.at(0x40u), old_size);
    if (count == old_size) {
        return;
    }

    gt_libc_page_heap_heap_lock(game, kMutexA);
    const Ptr<Object_089E8408_current> other = (self + (1u - self->cursor.f0) * 12u + 0x160u) + 8u;
    const u32 fresh = allocate_memory(game, 0x24u, 4u);
    Class_08CD0678_construct(game, fresh);
    local_8.f0 = fresh;
    gt_core_holder_copy_2(game, &local_C, &local_8);
    const Ptr<Object_08BF0C9C_1> other_begin = other->f0[0u];
    const Ptr<Object_08BF0C9C_1> other_end = other->f0[1u];
    const u32 other_size = static_cast<u32>(static_cast<s32>(other_end - other_begin) >> 2);
    if (count < other_size) {
        put(game, frame.at(0x50u), count << 2);
        erase_box_vector_elements(game, other, other_begin + (count << 2), address_of(other_end->elements[0u].f0));  // a2 = the end the asm loaded
    } else {
        fill_insert_holders(game, other, other_end, count - other_size, address_of(local_C));
        put(game, frame.at(0x50u), count << 2);
    }
    gt_core_holder_destroy(game, &local_C.core_holder);

    if (static_cast<s32>(count) > 0) {
        u32 offset = 0u;
        for (u32 index = 0; index != count; ++index, offset += 4u) {
            if (static_cast<s32>(index) < static_cast<s32>(word(game, frame.at(0x40u)))) {
                const u32 destination = offset + other->f0[0u];
                const Ptr<Object_089E8408_source> source = offset + word(game, word(game, frame.at(0x44u)));
                if (destination != source) gt_core_holder_reset(game, destination, source->holder);
            } else {
                const Ptr<Object_08BF0C9C_1> begin = other->f0[0u];
                const u32 element = allocate_memory(game, 0x24u, 4u);
                Class_08CD0678_construct(game, element);
                local_4.f0 = element;
                const u32 destination = offset + begin;
                gt_core_holder_copy_2(game, &local_14, &local_4);
                if (destination != address_of(local_14)) gt_core_holder_reset(game, destination, local_14.core_holder);
                gt_core_holder_destroy(game, &local_14.core_holder);
            }
        }
    }

    gt_libc_page_heap_heap_lock(game, kMutexB);
    const u32 mark = word(game, self + 0x19Cu);
    self->cursor.f0 = 1u - self->cursor.f0;
    mIconBox_set_focus_index(game, pointer_cast<Object_089699D8>(self), mark);
    put(game, self + 0x1A8u, 0xFFFFFFFFu);
    if (flag != 0u) {
        local_20 = methods_08CCFD88;
        put(game, frame.at(0x38u), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x30u), frame.at(0x28u));
        put(game, frame.at(0x34u), frame.at(0x28u));
        const u32 key = mNodeEvent_the_class(game);
        local_0 = key;
        const Ptr<Object_08B5F174> node = find_event_tree_lower_bound(game, frame.at(0x24u), address_of(local_0));
        Ptr<Object_08B5F174> entry = node;
        if (node == frame.at(0x28u) || local_0 < node->entry.f0) {
            local_18[0] = local_0;
            local_18[1] = 0u;
            entry = hint_insert_first_tree_family(game, frame.at(0x24u), node, address_of(local_18[0]));
        }
        const Ptr<Object_08C09730> block = static_cast<u32>(operator_new(game, 0xCu));
        block->method_table = methods_08CCF8F8;
        block->offset = 0x08C096B0u;
        block->tagged = 0u;
        entry->entry.key = block;
        local_20 = methods_08CCF8E8;
        put(game, frame.at(0x3Cu), self);
        func_089A9314(game, flag, address_of(local_20));
        local_20 = methods_08CCF8E8;
        destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(&local_20));
    }
    self->column_count = word(game, frame.at(0x48u));
    self->row_count = word(game, frame.at(0x4Cu));
    u32 offset = word(game, frame.at(0x50u));
    gt_libc_page_heap_heap_unlock(game, kMutexB);
    func_08B1C47C(game);

    const Ptr<Object_089E8408_current> surplus = (self + (1u - self->cursor.f0) * 12u + 0x160u) + 8u;
    for (u32 index = count;
         index < static_cast<u32>(static_cast<s32>(surplus->f0[1u] - surplus->f0[0u]) >> 2);
         ++index, offset += 4u) {
        u32 element = word(game, offset + surplus->f0[0u]);
        if (element == 0u) gt_core_null_object_check(game);
        func_08969178(game, address_of(local_20), element + 0xCu);
        element = word(game, offset + surplus->f0[0u]);
        if (element == 0u) gt_core_null_object_check(game);
        element += 0xCu;
        func_08969188(game, &local_10, &g_empty_holder);
        if (element != address_of(local_10)) gt_core_holder_reset(game, element, local_10);
        gt_core_holder_destroy(game, &local_10);
        Ptr<Object_08808D54> holder = local_20;
        if (holder != 0u) {
            if (flag != 0u) {
                handle_object_and_grandparent(game, holder, flag);
                holder = local_20;
            }
            if (holder == 0u) gt_core_null_object_check(game);
            set_reference_and_cached_word(game, holder, 0u);
        }
        gt_core_holder_destroy(game, &local_20);
    }
    gt_libc_page_heap_heap_unlock(game, kMutexA);
}

// 0x089E8848 (a0, a1, a2): 0x089BD668(a0, a1, a2) gives the second argument of a tail call to 0x089E8408.
GT_FUNCTION(0x089E8848u, set_item_count, Void, (Game &game, Ptr<mIconBox> first, u32 second, u32 third)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = get_live_target_word(game, first);
    }
    resize_item_grid(game, first, result, second, third);
}

GT_FUNCTION(0x089E8964u, mIconBox_construct_2, Void, (Game &game, Ptr<mIconBox> self)) {
    {
        GT_FRAME(0x10u);
        mScrollArea_construct(game, pointer_cast<mScrollArea>(self));
        self->method_table = methods_of_mIconBox;
        const u32 flags = (self->flags | 1u) & ~0x1Eu;
        self->secondary_method_table = methods_08CC9608;
        self->interpolate_ratio = float_of(0x3E4CCCCDu);
        self->flags = flags;
        self->step_min[1u] = 1u;
        self->v_magnify = float_of(0x3F800000u);
        self->y_scroll_point = float_of(0x3F000000u);
        self->step_min[0u] = 1u;
        self->h_magnify = float_of(0x3F800000u);
        self->x_scroll_point = float_of(0x3F000000u);
        self->x_alignment = 0u;
        self->y_alignment = 0u;
        self->column_count = 0u;
        self->row_count = 0u;
        func_08969188(game, address_of(self->holder), &g_empty_holder);
        self->f164 = 16.0f;
        self->f160 = 16.0f;
        for (u32 i = 0; i < 6u; ++i) put(game, self + 0x168u + 4u * i, 0u);
        self->cursor.f0 = 0u;
        Holder_make_empty(game, self + 0x184u);
        Holder_make_empty(game, self + 0x188u);
        Holder_make_empty(game, self + 0x18Cu);
        func_08969188(game, self + 0x190u, &g_empty_holder);
        const u32 e0 = self->fE0;
        self->f1D4 = 0xFFFFFFFFu;
        self->text = &g_empty_string_table;
        self->fE0 = e0 & ~(1u << 24);
        self->f194 = 0u;
        put(game, self + 0x198u, 0u);
        put(game, self + 0x19Cu, 0xFFFFFFFFu);
        put(game, self + 0x1A0u, 0xFFFFFFFFu);
        put(game, self + 0x1A4u, 0xFFFFFFFFu);
        put(game, self + 0x1A8u, 0xFFFFFFFFu);
        put(game, self + 0x1ACu, 0xFFFFFFFFu);
        put(game, self + 0x1B0u, 0xFFFFFFFFu);
        put(game, self + 0x1B8u, 0u);
        put(game, self + 0x1BCu, 0xFFFFFFFFu);
        self->first_row = 0u;
        self->last_row = 0xFFFFFFFFu;
        self->f1C8 = 0u;
        self->f1CC = 0xFFFFFFFFu;
        self->f1D0 = 0u;
        self->state = 0u;
        self->needs_update = 0u;
    }
    mWidget_set_pack_children(game, pointer_cast<Object_08808D54>(self), 1u);
}

GT_FUNCTION(0x089E8C54u, mIconBox_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mIconBox> object = allocate_memory(game, 0x1F0u, 0x4u);
    mIconBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_0899AE08(game, out, frame.at(0u));
}

GT_FUNCTION(0x089E9504u, mIconBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mIconBox_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089E9620u, MIconBox_moveRight, Word, (Game &game, u32 result_slot, u32 holder, s32 argc, Ptr<Object_089E9620_3> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, self_ref, 4u);
    u32 number = 1u;
    mIconBox_holder_from_2(game, address_of(self_ref), holder);  // cast of self into the Ref at sp+4
    if (argc > 0) {
        const Ptr<Object_089E9620_object> object = argv->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089E9620_table> table = object->method_table;
        const u32 method = table->method;
        number = call_pointer(game, method, {object}).v0;
    }
    const Ptr<mIconBox> self = self_ref;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 entry = move_selection_right(game, self, number);
    adhoc_new_integer_object(game, address_of(local_0), entry);
    if (result_slot != address_of(local_0)) gt_core_holder_reset(game, result_slot, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &self_ref);
}

// mIconBox_key_pressed(self, input, event): key handling of a list view; mWidget_key_pressed(self, input, event) answers first.
// The key event+0x28 (X11 keysym values) moves the cursor under the lock D_08CF575C: up move_selection_up (0xFF52,
// 0xFF97, 0xFEE4, 0xFEE5), down move_selection_down (0xFF54, 0xFF99, 0xFEE6, 0xFEE7) by the vertical step, left
// move_selection_left (0xFF51, 0xFF96) and right move_selection_right (0xFF53, 0xFF98) by the horizontal one. A step is
// self+0x12C, or self+0x130 once the key has been held (event+0x3C set) and the position compute_horizontal_cursor_position (horizontal) /
// compute_vertical_cursor_position (vertical) moved 10 or more from the one stored at self+0x1AC / +0x1B0 (stored when the key is first
// pressed). A move calls commit_selection_and_notify(self, input), sets self+0x1D8 and plays the sound named at self+0x1E0
// (get_shared_instance's object, func_08A34DA8) and answers 1; no move stores both positions again and answers 0 — 1
// anyway for a held key of either axis.
GT_FUNCTION(0x089EB580u, mIconBox_key_pressed, Word, (Game &game, Ptr<mIconBox> self, u32 input, Ptr<Object_089EB580_2> event)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 handled = mWidget_key_pressed(game, pointer_cast<mWidget>(self), input, event);
    if (handled != 0u) {
        low_word_before(game, handled); return handled;
    }
    const u32 key = event->f28;
    const bool held = event->is_held != 0u;
    const bool diagonal = key - 0xFEE4u < 4u;
    const bool up = key == 0xFF52u || key == 0xFF97u || key == 0xFEE4u || key == 0xFEE5u;
    const bool down = key == 0xFF54u || key == 0xFF99u || key == 0xFEE6u || key == 0xFEE7u;
    const bool left = key == 0xFF51u || key == 0xFF96u;
    const bool right = key == 0xFF53u || key == 0xFF98u;
    const bool horizontal = diagonal || left || right;
    const bool vertical = up || down;
    // the step of one axis: +0x12C, or +0x130 for a held key that already moved 10 or more from `stored`
    const auto step = [&](bool axis, u32 stored, u32 position) {
        if (!axis) return u32(self->step_min[0u]);
        if (!held) put(game, self + stored, call_address(game, position, {self}).v0);
        const s32 start = signed_of(word(game, self + stored));
        if (start < 0) return u32(self->step_min[0u]);
        const s32 moved = signed_of(call_address(game, position, {self}).v0) - start;
        const s32 distance = std::max(moved, static_cast<s32>(0u - static_cast<u32>(moved)));
        return word(game, self + (distance < 10 ? 0x12Cu : 0x130u));
    };
    const u32 across = step(horizontal, 0x1ACu, 0x089E4EA0u);
    const u32 along = step(vertical, 0x1B0u, 0x089E4EC8u);
    gt_libc_page_heap_heap_lock(game, &g_m_icon_box_items_mutex);
    u32 moved = 0u;
    if (up) moved = move_selection_up(game, self, along);
    else if (down) moved = move_selection_down(game, self, along);
    else if (left) moved = move_selection_left(game, self, across);
    else if (right) moved = move_selection_right(game, self, across);
    gt_libc_page_heap_heap_unlock(game, &g_m_icon_box_items_mutex);
    u32 result;
    if (moved != 0u) {
        commit_selection_and_notify(game, self, input);
        self->state = 1u;
        if (word(game, self->text - 0xCu) != 0u) {
            get_shared_instance(game, address_of(local_0));
            const Ptr<Object_08A34DA8> sound = local_0;
            if (sound == 0u) (void)gt_core_null_object_check(game);
            func_08A34DA8(game, sound, self->text);
            gt_core_holder_destroy(game, &local_0);
        }
        result = 1u;
    } else {
        if (horizontal) put(game, self + 0x1ACu, compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self)));
        if (vertical) put(game, self + 0x1B0u, compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self)));
        result = 0u;
    }
    if ((horizontal || vertical) && held) result = 1u;
    return result;
}

GT_FUNCTION(0x089EBB00u, set_first_holder, Void, (Game &game, u32 owner, Ptr<Object_089EBB00_1> object)) {
    const u32 member = owner + 0x184u;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->holder);
}

GT_FUNCTION(0x089EBC08u, set_second_holder, Void, (Game &game, u32 owner, Ptr<Object_089EBC08_1> object)) {
    const u32 member = owner + 0x188u;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->f0);
}

GT_FUNCTION(0x089EBD10u, set_third_holder, Void, (Game &game, u32 owner, Ptr<Object_089EBD10_1> object)) {
    const u32 member = owner + 0x18Cu;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->holder);
}

} // namespace gt::game
