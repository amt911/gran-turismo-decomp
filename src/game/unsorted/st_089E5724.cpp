// Structured rewrites of functions from 089E5724 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E5724 {

using namespace gt::game::structured;

namespace {

// The object inside the holder at `holder`; an empty holder is reported (with a class name) before the null is used.
static u32 held_object_076(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA7A08});
    return object;
}

} // namespace

} // namespace st_089E5724
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089E5724;

// The offset in f0 for `self`, built from the two bounds of 089E56D4 / 089E556C and clamped unless bit 2 of +0x150 is
// set. Returns 0 when 089E4EA0 gives a negative value.
GT_FUNCTION(0x089E5724u, get_horizontal_scroll_offset, Float, (Game &game, Ptr<Object_089699D8> self)) {
    GT_FRAME(0x20u);
    if (signed_of(compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self))) < 0) {
        return 0.0f;
    }
    const s32 extra = s16_at(game, self + 0x128u);
    const float cell = self->source.f8[0u].f8 + static_cast<float>(extra);
    const float outer = get_width_minus_margins(game, self);
    const float inner = get_total_width(game, self);
    const float count = static_cast<float>(signed_of(compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self))));
    const float scale = self->horizontal_scale;
    const u32 flags = self->source.f0;
    const float margin = psp_mul(scale, self->source.f8[0u].f8);
    const float start = psp_mul(cell, count) + margin;
    float offset = psp_mul(outer, scale) - start;
    if ((flags & 4u) == 0u) {
        if (!(outer <= inner)) {
            offset = psp_mul(outer - inner, self->offset_y);
        } else {
            if (0.0f < offset) offset = 0.0f;
            if (offset + inner < outer) offset = outer - inner;
        }
    }
    return offset;
}

// Under the lock, visits the cells in columns +0x1B8..+0x1BC and rows +0x1C0..+0x1C4 of `self` (a1 goes on to
// 08A01B7C) and hands on the object of every cell but the one in +0x19C, which is done last unless it is that of +0x190.
GT_FUNCTION(0x089E5BF4u, mIconBox_draw_visible_cells, Word, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> target)) {
    u32 result = 0u;
    constexpr u32 lock = &g_m_icon_box_items_mutex;
    {
        GT_FRAME(0x20u);
        mComposite_apply_to_each_child(game, pointer_cast<Object_08A01C30>(self), target);
        if ((result = mWidget_get_visible(game, pointer_cast<mWidget>(self))) == 0u) return result;
        const s32 current = s32_at(game, self + 0x19Cu);
        if (current < 0) {
            return static_cast<u32>(current);
        }
        gt_libc_page_heap_heap_lock(game, lock);
        s32 row = signed_of(self->first_row);
        s32 last_row = signed_of(self->last_row);
        if (!(last_row < row)) {
            s32 last_column = s32_at(game, self + 0x1BCu);
            s32 found = -1;
            s32 column = s32_at(game, self + 0x1B8u);
            for (;;) {
                if (!(last_column < column)) {
                    do {
                        if (column < signed_of(self->column_count) && row < signed_of(self->row_count)) {
                            const u32 cell = get_cell_index(game, self, static_cast<u32>(column), static_cast<u32>(row));
                            if (cell == word(game, self + 0x19Cu)) {
                                found = signed_of(cell);
                            } else {
                                const Ptr<Object_08965BE0> object = place_item_widget(game, pointer_cast<Object_089699D8>(self), cell);
                                if (object != 0u) apply_layout_to_child(game, pointer_cast<Object_08965BE0>(self), target, object);
                                last_column = s32_at(game, self + 0x1BCu);
                            }
                        }
                        ++column;
                    } while (!(last_column < column));
                    last_row = signed_of(self->last_row);
                }
                ++row;
                if (last_row < row) break;
                column = s32_at(game, self + 0x1B8u);
            }
            if (found >= 0) {
                const Ptr<Object_08965BE0> object = place_item_widget(game, pointer_cast<Object_089699D8>(self), static_cast<u32>(found));
                if (object != 0u) {
                    const Ptr<Object_08808D54> known = self->preferred_object;
                    if (known == 0u || object != known) apply_layout_to_child(game, pointer_cast<Object_08965BE0>(self), target, object);
                }
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Under the lock, hands the global holder's object over to `self` (a1 = a value bound to it, a2 = the holder of the new
// object): the old one is detached, the new one set up, and +0x15C takes it. +0x19C is -1 meanwhile.
GT_FUNCTION(0x089E5E90u, replace_attached_object_3, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> value, Ptr<u32> source)) {
    constexpr u32 lock = &g_m_icon_box_items_mutex;
    constexpr u32 global_holder = &g_empty_holder;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, scratch, 0u);
    GT_LOCAL(Object_08A5BAD8, previous, 4u);
    GT_LOCAL(u32, incoming, 8u);
    const Ptr<u32> own_holder = address_of(self->holder);

    func_08969188(game, &previous.core, global_holder);
    const u32 selected = word(game, self + 0x19Cu);
    gt_libc_page_heap_heap_lock(game, lock);
    if (address_of(previous) != own_holder) gt_core_holder_reset(game, &previous, *own_holder);
    put(game, self + 0x19Cu, 0xFFFFFFFFu);
    func_08969188(game, &scratch, global_holder);
    if (own_holder != address_of(scratch)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(own_holder), scratch);
    gt_core_holder_destroy(game, &scratch);
    gt_libc_page_heap_heap_unlock(game, lock);

    Ptr<Object_08808D54> object = previous.core;
    if (object != 0u) {
        if (value != 0u) {
            handle_object_and_grandparent(game, object, value);
            object = previous.core;
        }
        if (object == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, object, 0u);
    }
    if (*source != 0u) {
        func_08969178(game, address_of(incoming), source);
        const Ptr<Object_08808D54> added = held_object_076(game.rt, game.ctx, address_of(incoming));
        set_reference_and_cached_word(game, added, address_of(self->attached_object));
        if (value != 0u) {
            const u32 bound = held_object_076(game.rt, game.ctx, address_of(incoming));
            notify_attached_listener(game, bound, value);
        }
        gt_core_holder_destroy(game, &incoming);
    }

    gt_libc_page_heap_heap_lock(game, lock);
    if (own_holder != source) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(own_holder), *source);
    self->needs_update = 1u;
    put(game, self + 0x19Cu, selected);
    gt_libc_page_heap_heap_unlock(game, lock);
    gt_core_holder_destroy(game, &previous.core);
}

// Calls 089E5E90(self, a1, holder) with a holder made from a2 (and then runs 0896A35C on the object 089E5D98 gives for
// self), or, when a2 is 0, with a copy of the global holder.
GT_FUNCTION(0x089E6050u, set_attached_object_from_key, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08809BB0_1> value, Ptr<Object_089BB55C_1> key)) {
    GT_FRAME(0x30u);
    if (key != 0u) {
        GT_LOCAL(Object_0880B184_2, record, 8u);
        GT_LOCAL(u32, holder, 0xCu);
        GT_LOCAL(u32, current, 4u);
        copy_node_3(game, pointer_cast<Object_089BB6C0>(&record), key, 0u, 0u);
        mWidget_holder_from(game, address_of(holder), &record);
        gt_core_holder_destroy(game, &record.f0);
        replace_attached_object_3(game, self, value, &holder);
        copy_member_under_lock_3(game, address_of(current), pointer_cast<Object_089E5D98_1>(self));
        const u32 object = held_object_076(game.rt, game.ctx, address_of(current));
        get_rectangle_by_mode(game, object, 0u, 0u, self + 0x160u, self + 0x164u);
        gt_core_holder_destroy(game, &current);
        gt_core_holder_destroy(game, &holder);
    } else {
        GT_LOCAL(u32, holder, 0u);
        func_08969188(game, &holder, &g_empty_holder);
        replace_attached_object_3(game, self, value, &holder);
        gt_core_holder_destroy(game, &holder);
    }
}

// Like 089E5E90 for the holder at +0x190 of `owner` (a1 = a value bound to the object, a2 = the holder of the new one):
// it also clears bit 14 of the new object's +0xE0 and gives the value the owner's holder (089AB114).
GT_FUNCTION(0x089E6218u, replace_selection_object, Void, (Game &game, Ptr<mIconBox> owner, Ptr<Object_08809BB0_1> value, Ptr<u32> source)) {
    constexpr u32 lock = &g_m_icon_box_items_mutex;
    constexpr u32 global_holder = &g_empty_holder;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, scratch, 0u);
    GT_LOCAL(Object_08A5BAD8, previous, 4u);
    GT_LOCAL(u32, incoming, 8u);
    const Ptr<u32> own_holder = owner + 0x190u;

    func_08969188(game, &previous.core, global_holder);
    gt_libc_page_heap_heap_lock(game, lock);
    if (address_of(previous) != own_holder) gt_core_holder_reset(game, &previous, *own_holder);
    func_08969188(game, &scratch, global_holder);
    if (own_holder != address_of(scratch)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(own_holder), scratch);
    gt_core_holder_destroy(game, &scratch);
    gt_libc_page_heap_heap_unlock(game, lock);

    Ptr<Object_08808D54> object = previous.core;
    if (object != 0u) {
        if (value != 0u) {
            handle_object_and_grandparent(game, object, value);
            object = previous.core;
        }
        if (object == 0u) gt_core_null_object_check(game);
        set_reference_and_cached_word(game, object, 0u);
    }
    if (*source != 0u) {
        func_08969178(game, address_of(incoming), source);
        const Ptr<Object_08808D54> added = held_object_076(game.rt, game.ctx, address_of(incoming));
        set_reference_and_cached_word(game, added, address_of(owner->attached_object));
        const Ptr<Object_089E6218_flagged> flagged = held_object_076(game.rt, game.ctx, address_of(incoming));
        flagged->flags = with_bit_field(flagged->flags, 0u, 14u, 1u);
        if (value != 0u) {
            const u32 bound = held_object_076(game.rt, game.ctx, address_of(incoming));
            notify_attached_listener(game, bound, value);
        }
        gt_core_holder_destroy(game, &incoming);
    }

    gt_libc_page_heap_heap_lock(game, lock);
    if (own_holder != source) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(own_holder), *source);
    if (value != 0u) set_selected_object(game, value, *own_holder);
    gt_libc_page_heap_heap_unlock(game, lock);
    gt_core_holder_destroy(game, &previous.core);
}

// Under the lock, stores the halfword a2 at +0x20 of entry a1 of `self`, when a1 is inside the count of 089E6B00.
GT_FUNCTION(0x089E7020u, set_item_short_value, Void, (Game &game, Ptr<Object_089699D8> self, u32 index, u32 value)) {
    constexpr u32 lock = &g_m_icon_box_items_mutex;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (signed_of(index) >= 0 && signed_of(index) < signed_of(get_item_count(game, self))) {
            const Ptr<Object_089E7020_entry> entry = get_current_array_element(game, self, index);
            entry->short_value = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Builds in `self` (returned) the holder of entry a2 of the object a1. When the entry has none and a3 is not 0, one is
// made from 089E5D98(a1) and given to the entry with 089E778C(a1, a2, a3, self).
GT_FUNCTION(0x089E7AF4u, get_or_create_item_widget, Word, (Game &game, Ptr<u32> self, Ptr<Object_089699D8> owner, u32 index, Ptr<Object_08809BB0_1> maker)) {
    constexpr u32 lock = &g_m_icon_box_items_mutex;
    GT_FRAME(0x30u);
    func_08969188(game, self, &g_empty_holder);
    gt_libc_page_heap_heap_lock(game, lock);
    const s32 count = signed_of(get_item_count(game, owner));
    const bool inside = signed_of(index) >= 0 && signed_of(index) < count;
    if (inside) {
        const Ptr<Object_089E7AF4_entry> entry = get_current_array_element(game, owner, index);
        if (self != entry + 0xCu) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), entry->holder);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    if (inside && maker != 0u && *self == 0u) {
        GT_LOCAL(u32, base, 0u);
        GT_LOCAL(Object_0880B184_2, name, 4u);
        GT_LOCAL(u32, made, 8u);
        copy_member_under_lock_3(game, address_of(base), pointer_cast<Object_089E5D98_1>(owner));
        const u32 object = held_object_076(game.rt, game.ctx, address_of(base));
        clone_object(game, pointer_cast<Object_08A77444>(&name), object);
        mWidget_holder_from(game, address_of(made), &name);
        if (self != address_of(made)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self), made);
        gt_core_holder_destroy(game, &made);
        gt_core_holder_destroy(game, &name.f0);
        gt_core_holder_destroy(game, &base);
        set_item_widget(game, owner, index, maker, self);
    }
    return self;
}

// Moves forward from the current entry of `self` over a1 accepted entries (089E6C80 rejects, 089E7520 accepts), wrapping
// when bit 1 of +0x150 is set, and selects the last one with 089E7C4C. Returns 1 when it did, else 0.
GT_FUNCTION(0x089E7D1Cu, move_selection_down, Word, (Game &game, Ptr<mIconBox> self, s32 remaining)) {
    GT_FRAME(0x20u);
    const u32 group = compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self));
    u32 index = compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self));
    while (remaining > 0 && signed_of(index) >= 0) {
        ++index;
        if (index == self->row_count) {
            if ((self->flags & 2u) == 0u) {
                index = 0xFFFFFFFFu;
                continue;
            }
            index = 0u;
        } else if (signed_of(index) < 0) {
            continue;
        }
        const u32 entry = get_cell_index(game, self, group, index);
        if (has_item_flag_bit20(game, pointer_cast<Object_089699D8>(self), entry) != 0u) continue;
        if (has_item_flag_bit17(game, pointer_cast<Object_089699D8>(self), entry) == 0u) continue;
        --remaining;
        if (compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self)) == index) index = 0xFFFFFFFFu;  // back at the start
    }
    if (signed_of(index) < 0) {
        return 0u;
    }
    const u32 entry = get_cell_index(game, self, group, index);
    mIconBox_set_focus_index(game, pointer_cast<Object_089699D8>(self), entry);
    return 1u;
}

// Moves backward from the current entry of `self` over a1 accepted entries (089E6C80 rejects, 089E7520 accepts), wrapping
// when bit 1 of +0x150 is set, and selects the last one with 089E7C4C. Returns 1 when it did, else 0.
GT_FUNCTION(0x089E7E4Cu, move_selection_up, Word, (Game &game, Ptr<mIconBox> self, s32 remaining)) {
    GT_FRAME(0x20u);
    const u32 group = compute_horizontal_cursor_position(game, pointer_cast<Object_089E4EA0>(self));
    u32 index = compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self));
    while (remaining > 0 && signed_of(index) >= 0) {
        --index;
        if (signed_of(index) < 0) {
            if ((self->flags & 2u) == 0u) {
                index = 0xFFFFFFFFu;
                continue;
            }
            index = self->row_count - 1u;
            if (signed_of(index) < 0) continue;
        }
        const u32 entry = get_cell_index(game, self, group, index);
        if (has_item_flag_bit20(game, pointer_cast<Object_089699D8>(self), entry) != 0u) continue;
        if (has_item_flag_bit17(game, pointer_cast<Object_089699D8>(self), entry) == 0u) continue;
        --remaining;
        if (compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self)) == index) index = 0xFFFFFFFFu;  // back at the start
    }
    if (signed_of(index) < 0) {
        return 0u;
    }
    const u32 entry = get_cell_index(game, self, group, index);
    mIconBox_set_focus_index(game, pointer_cast<Object_089699D8>(self), entry);
    return 1u;
}

} // namespace gt::game
