// Functions from 0897C000 on, in address order.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <array>
#include <bit>

namespace gt::game {

using namespace structured;

// remove_matching_events(this, x) -> remove_matching_nodes(this + 0x18, x) under the mutex at +0x20.
GT_FUNCTION(0x0897C0E4u, remove_matching_events, Void, (Game &game, Ptr<Object_089771F4> self, u32 key)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x20u);
        remove_matching_nodes(game, address_of(self->event_list), key);
    }
    gt_libc_page_heap_heap_unlock(game, self + 0x20u);
}

// 0x0897C698 (a0 = the handler, a1 = the index, a2 = the held-button object, a3 = the record whose word +0x138
// holds the option bits): spawns one holder per button that went down or up, from the four 8-byte entries at
// 0x08CDE83C / 0x08CDE85C and the two effect tables at 0x08CDE7C8 (each ending on the sentinel
// 0x00FFFFFF in the word at the cursor). A holder is a 0x40-byte object with vtable 0x08CC9758 or a 0x3C-byte one
// with vtable 0x08CC9888, built by 0x089D6378(holder, a2, a3, id, a1 | 0x10, 0, f12, f13), wrapped by 0x089D5E8C
// into a stack slot and handed to 0x0897783C before 0x08A5B9EC releases the wrapper. v0 is the state (1 once a holder
// was spawned, or the 0x0897C134 answer on the inactive path).
GT_FUNCTION(0x0897C698u, dispatch_button_events, Word, (Game &game, Ptr<Object_089771F4> self, u32 index, Ptr<Object_08809BB0_1> object, Ptr<Object_08968668> context)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(float, local_40, 0x40u);
    GT_LOCAL(float, local_44, 0x44u);
    const u32 pair_value = frame.at(0x38u);  // two floats, the holder position

    const u32 held = func_08977270(game, self, index);
    const u32 previous = func_08977280(game, self, index);
    const u32 changed = held ^ previous;
    const u32 active = mRenderContext_get_cursor_visible(game, object);
    u32 result = 0u;
    if (active == 0u || (word(game, context + 0x138u) & 0x80u) == 0u) {
        // 0x0897C76C / 0x0897C770: no active holder, or option bit 0x80 clear: the 0x0897C134 answer is the state.
        result = push_cell_key_events(game, self, index, 0u, object);
    } else {
        compute_steering_vector(game, self, index, &local_40, &local_44);
        move_position(game, pointer_cast<Object_089773D0_2>(object), local_40, local_44);
        if (changed != 0u && (held & 0x900u) != 0u) {
            const u32 count = self->f178 + 1u;
            self->f178 = count;
            if (count == 4u) self->f178 = 0u;
        }
        result = 0u;
    }
    get_locked_float_pair(game, object, pair_value, pair_value + 4u);

    // A 0x40-byte holder (vtable 0x08CC9758): `wrapper` is the stack slot, the holder word sits at
    // wrapper - 0x1C and the marker byte (0, or 1 from the axis table) at +0x3C.
    const auto spawn_40 = [&](u32 id, u32 wrapper, u32 marker) {
        const Ptr<mKeyPressEvent> holder = allocate_memory(game, 0x40u, 4u);
        construct_key_event(game, pointer_cast<mKeyEvent>(holder), object, context, id, index | 0x10u, 0u, float_at(game, pair_value), float_at(game, pair_value + 4u));
        holder->method_table = methods_of_mKeyPressEvent;
        holder->f3C = marker;
        put(game, frame.at(wrapper - 0x1Cu), holder);
        func_089D5E8C(game, frame.at(wrapper), frame.at(wrapper - 0x1Cu));
        push_event(game, self, frame.at(wrapper));
        gt_core_holder_destroy(game, frame.at(wrapper));
        result = 1u;
    };
    // A 0x3C-byte holder (vtable 0x08CC9888, no marker byte).
    const auto spawn_3c = [&](u32 id, u32 wrapper) {
        const Ptr<mKeyReleaseEvent> holder = allocate_memory(game, 0x3Cu, 4u);
        construct_key_event(game, pointer_cast<mKeyEvent>(holder), object, context, id, index | 0x10u, 0u, float_at(game, pair_value), float_at(game, pair_value + 4u));
        holder->method_table = methods_of_mKeyReleaseEvent;
        put(game, frame.at(wrapper - 0x1Cu), holder);
        func_089D5E8C(game, frame.at(wrapper), frame.at(wrapper - 0x1Cu));
        push_event(game, self, frame.at(wrapper));
        gt_core_holder_destroy(game, frame.at(wrapper));
        result = 1u;
    };

    u32 held_state = held;
    if (changed != 0u) {
        // 0x0897C7A0: the masks of the buttons that went down (pressed) and up (released).
        if (get_grabbed_widget_locked(game, object) == 0u) get_prelight_widget_locked(game, object);
        const u32 pressed = changed & ~held;
        const u32 released = held & changed;
        const u32 table_mask = func_089775B8(game, self, index);
        if (table_mask == 0u) func_08977390(game, self, index);
        func_089775C8(game, self, index, 0u);

        if ((released & 0xFu) != 0u) {
            const u32 key = table_mask | (released & 0xFu);
            if ((held & 0x800000u) != 0u) {
                // 0x0897C818: the four released-mask entries of 0x08CDE83C.
                for (Ptr<Object_0897C698_entry> entry = &g_button_event_entries_1; entry != &g_button_event_entries_2; ++entry) {
                    if ((released & entry->f0) != 0u) {
                        spawn_40(entry->f4, 0x34u, 0u);
                        func_08977558(game, self, index);
                    }
                }
            } else {
                bool found = false;
                if ((word(game, context + 0x138u) & 0x20u) != 0u) {
                    // 0x0897C8F4: the held-button entries at 0x08CDE85C, matched on the key itself.
                    for (Ptr<Object_0897C698_entry_v2> entry = &g_button_event_entries_2; entry != data_corner_signs; ++entry) {
                        if (entry->f0 == key) {
                            spawn_40(entry->f4, 0x30u, 0u);
                            func_08977558(game, self, index);
                            found = true;
                        }
                    }
                }
                if (!found) {
                    // 0x0897C9A4: the per-index counter; below three it only syncs the table.
                    const Ptr<u16> counter = address_of(self->repeat_counters[index]);
                    const u32 count = (*counter + 1u) & 0xFFFFu;
                    *counter = static_cast<u16>(count);
                    if (count < 3u) {
                        func_089775C8(game, self, index, key);
                        held_state &= ~key;
                    } else {
                        for (Ptr<Object_0897C698_entry_v3> entry = pointer_cast<Object_0897C698_entry_v3>(&g_button_event_entries_1); entry != &g_button_event_entries_2; ++entry) {
                            if ((key & entry->f0) != 0u) {
                                spawn_40(entry->f4, 0x2Cu, 0u);
                                func_08977558(game, self, index);
                            }
                        }
                    }
                }
            }
        }

        // 0x0897CA98: the four button entries tested against the pressed mask; the small holder.
        if ((pressed & 0xFu) != 0u) {
            for (Ptr<Object_0897C698_entry_v4> entry = pointer_cast<Object_0897C698_entry_v4>(&g_button_event_entries_1); entry != &g_button_event_entries_2; ++entry) {
                if ((pressed & entry->f0) != 0u) spawn_3c(entry->f4, 0x28u);
            }
        }

        // 0x0897CB44: the released effect table at 0x08CDE7C8 (guarded by the word at 0x08CDE7C0).
        if (released != 0u && g_button_event_id != 0x00FFFFFFu) {
            Ptr<Object_0897C698_cursor> cursor = &g_button_event_cursor;
            for (;;) {
                const u32 entry_mask = word(game, cursor - 0xCu);
                bool fire;
                if (self->f203 == 0u || self->f202 == 0u)
                    fire = (released & entry_mask) != 0u;
                else if (entry_mask != 0x800u)
                    fire = (released & entry_mask) != 0u;
                else
                    fire = false;
                if (fire) {
                    spawn_40(word(game, cursor - 8u), 0x24u, 0u);
                    invoke_stored_callback_with_value(game, self, word(game, cursor - 8u));
                }
                if (cursor->f0 == 0x00FFFFFFu) break;
                ++cursor;
            }
        }

        // 0x0897CC24: the pressed pass over the same effect table at 0x08CDE7C8 (the disassembler pairs this lui/addiu with 0x08CC62C8, a mismatch: the guard word below uses the same low half); its first id is the guard word at 0x08CDE7C0.
        if (pressed != 0u && g_button_event_id != 0x00FFFFFFu) {
            Ptr<Object_0897C698_cursor_v2> cursor = pointer_cast<Object_0897C698_cursor_v2>(&g_button_event_cursor);
            u32 id = g_button_event_id;
            for (;;) {
                const u32 entry_mask = word(game, cursor - 0xCu);
                bool fire;
                if (self->f203 == 0u || self->f202 == 0u)
                    fire = (pressed & entry_mask) != 0u;
                else if (entry_mask != 0x800u)
                    fire = (pressed & entry_mask) != 0u;
                else
                    fire = false;
                if (fire) spawn_3c(id, 0x20u);
                id = cursor->f0;
                if (id == 0x00FFFFFFu) break;
                ++cursor;
            }
        }
    } else if (advance_repeat_counter(game, self, index) != 0u) {
        // 0x0897CCF4: a hit in the axis table at 0x08CDE83C spawns the marker holder.
        const u32 want = held & 0xFu;
        const u32 count = (word(game, context + 0x138u) & 0x20u) != 0u ? 8u : 4u;
        u32 found_index = 0u;
        bool found = false;
        if (g_button_event_entries_1->f0 == want) {
            found = true;
        } else {
            for (u32 i = 1u; i < count; ++i) {
                if (word(game, &g_button_event_entries_1 + 8u * i) == want) {
                    found_index = i;
                    found = true;
                    break;
                }
            }
        }
        if (found) spawn_40(word(game, &g_button_event_entries_1 + 8u * found_index + 4u), 0x1Cu, 1u);
    }

    func_08977358(game, self, index, held_state);
    return result;
}

// 0x0897CE9C (a0 = object, a1 = a value, a2 = an owner, a3 = a flags object): builds two temporaries from the type
// objects at 0x08CCE018 / 0x08CCE048 (0x08B1FEB8, 0x08B200F0, 0x08B1F028 and their vtable slot 0x18 with a1/a2), turns
// the flags word at +8 of the first temporary into 0x20/0x40/0x80/0x100, then 0x089AA544 / 0x089AA5A0 / 0x089AA910 and
// either 0x0897C460 or (with 0x80 in a3+0x138) 0. For a present first answer 0x089AA95C fills the rest; when the count at
// +0x28 is set it waits on it, and every one of the +0x12C entries gets 0x08B20078's value, an 0x08A5BC20 allocation
// (0x3C, 4) vetted through 0x089D6378 (vtable 0x08CC9888) and handed to 0x089D5E8C / 0x0897783C / 0x08A5B9EC; then
// 0x00FFFFFF lands at a0+0x17C and v0 = 1. Other exits answer the 0x0897C460 flag.
GT_FUNCTION(0x0897CE9Cu, push_device_key_events, Word, (Game &game, Ptr<Object_089771F4> self, u32 value, Ptr<Object_08809BB0_1> owner, Ptr<Object_08968668> extra)) {
    GT_FRAME(0x280u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_089AA95C_1, local_8, 8u);
    GT_LOCAL(Object_089AA95C_2, local_C, 0xCu);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(Object_08B1FEB8, temporary, 0x18u);
    u32 flags = 0;

    Class_08CCE030_construct(game, &temporary);
    temporary.method_table = methods_08CCE018;
    const Ptr<Object_0897CE9C_object> object = get_instance_with_methods_08_2(game);
    const u32 present = call_pointer(game, object->method_table->f18, {object, value, address_of(temporary)}).v0 & 0xFFu;
    if (present != 0u) {
        const u32 bits = temporary.bits;
        flags = (bits & 0x22u) != 0u ? 0x20u : 0u;
        if ((bits & 0x11u) != 0u) flags |= 0x40u;
        if ((bits & 0x44u) != 0u) flags |= 0x80u;
        if ((bits & 0x88u) != 0u) flags |= 0x100u;
    }

    local_10[1] = 0xFFFFFFFFu;
    local_10[0] = methods_08CCE048;
    const Ptr<Object_0897CE9C_other> other = get_instance_with_methods_08(game);
    const u32 found = call_pointer(game, other->method_table->f18, {other, value, address_of(local_10[0])}).v0;
    if (found != 0u && get_grabbed_widget_locked(game, owner) == 0u) {
        get_prelight_widget_locked(game, owner);
    }

    u32 kept;
    if (mRenderContext_get_cursor_visible(game, owner) != 0u && (word(game, extra + 0x138u) & 0x80u) != 0u) {
        kept = 0u;
    } else {
        kept = push_held_direction_key_event(game, self, value, owner, 0u, 0u) != 0u ? 1u : 0u;
    }
    if (present == 0u) {
        return kept;
    }

    get_locked_float_pair(game, owner, &local_8, &local_C);
    const u32 wait = temporary.wait;
    if (wait != 0u) {
        u32 reached = 1u;
        while (reached != wait) ++reached;
    }
    if (temporary.f114 == 0u) {
        return kept;
    }
    u32 index = 0;
    while (index < temporary.f114) {
        const u32 allocated = func_08B20078(game, pointer_cast<Object_08B20008>(&temporary), index);
        const float first = float_of(local_8.x);
        const float second = float_of(local_C.y);
        const Ptr<mKeyReleaseEvent> memory = allocate_memory(game, 0x3Cu, 4u);
        construct_key_event(game, pointer_cast<mKeyEvent>(memory), owner, extra, allocated, flags, 0u, first, second);
        memory->method_table = methods_of_mKeyReleaseEvent;
        local_0 = memory;
        func_089D5E8C(game, address_of(local_4), address_of(local_0));
        push_event(game, self, &local_4);
        gt_core_holder_destroy(game, &local_4);
        index += 1;
    }
    self->f17C = 0x00FFFFFFu;
    return 1u;
}

// Per-frame handler for a held button: updates self's counters and state, spawns effects, and notifies the entity.
// self is the handler object; returns nothing and leaves the entity notification call's result out of scope.
GT_FUNCTION(0x0897D118u, process_held_input_events, Void, (Game &game, Ptr<Object_089771F4> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_089AA95C_1, local_14, 0x14u);
    GT_LOCAL(Object_089AA95C_2, local_18, 0x18u);
    GT_LOCAL(Object_089AA95C_1, local_1C, 0x1Cu);
    GT_LOCAL(Object_089AA95C_2, local_20, 0x20u);
    const u32 pressed_byte = self->f1B4;
    if (pressed_byte != 0u) return;
    self->input_counter += 1u;
    const Ptr<Object_08809BB0_1> entity = func_08977260(game, pointer_cast<Object_08977260>(self));
    const Ptr<Object_08968668> handle = mRenderContext_getRootWindow(game, entity);
    const u32 active = u8_at(game, entity + 0x6Eu);
    if (active == 0u) return;
    if (handle == 0u) return;
    const u32 flags = entity->flags;
    get_locked_float_pair(game, entity, &local_14, &local_18);
    u32 pressed = 0u;
    if ((flags & 4u) != 0u) {
        pressed = push_device_key_events(game, self, 0u, entity, handle) != 0u ? 1u : 0u;
    }
    const u32 has_bit0 = flags & 1u;
    if (has_bit0 != 0u) {
        if (func_089A8FF4(game) == 0u) {
            const u32 buttons = func_08977270(game, self, 0u);
            if ((buttons & 0x30000u) != 0u) self->input_counter = 0u;
            if (dispatch_button_events(game, self, 0u, entity, handle) != 0u) pressed = 1u;
        } else if (func_089A8FFC(game) != 0u) {
            pressed = 1u;
        }
    }
    get_locked_float_pair(game, entity, &local_1C, &local_20);
    if ((flags & 0x10u) != 0u) {
        const u32 before = truncated_word(float_of(local_14.x));
        const u32 after = truncated_word(float_of(local_1C.x));
        if (before != after) {
            u32 attachment = get_grabbed_widget_locked(game, entity);
            if (attachment == 0u) attachment = get_prelight_widget_locked(game, entity);
            if (attachment != 0u) {
                GT_LOCAL(u32, holder, 0x10u);
                spawn_motion_event(game, address_of(holder), entity, attachment, float_at(game, frame.at(0x1Cu)), float_at(game, frame.at(0x20u)));
                push_event(game, self, &holder);
                gt_core_holder_destroy(game, &holder);
                pressed = 1u;
            }
        }
    }
    if (has_bit0 != 0u) {
        const u32 buttons = func_08977270(game, self, 0u);
        u32 state = self->f160;
        const bool counting = pressed == 0u && (buttons & 0x400000u) != 0u;
        bool check_first = false;
        if (counting) {
            self->hold_counter += 1u;
            check_first = state == 0u;
        } else {
            self->hold_counter = 0u;
            if (state < 2u) {
                state = 0u;
                self->f160 = 0u;
                check_first = true;
            }
        }
        if (check_first && self->first_threshold < self->hold_counter) {
            state = 1u;
            self->f160 = 1u;
        }
        if (state == 1u && self->repeat_threshold < self->hold_counter - self->first_threshold) {
            const float x = float_of(local_1C.x);
            const float y = float_of(local_20.y);
            self->f160 = 2u;
            const Ptr<mKeyPressEvent> object = allocate_memory(game, 0x40u, 4u);
            construct_key_event(game, pointer_cast<mKeyEvent>(object), entity, handle, 0xFFD6u, 0x10u, 0u, x, y);
            object->method_table = methods_of_mKeyPressEvent;
            object->f3C = 0u;
            local_4 = object;
            func_089D5E8C(game, address_of(local_C), address_of(local_4));
            push_event(game, self, &local_C);
            gt_core_holder_destroy(game, &local_C);
            state = self->f160;
        }
        if (state == 2u && self->hold_counter < self->first_threshold) {
            const float x = float_of(local_1C.x);
            const float y = float_of(local_20.y);
            self->f160 = 0u;
            const Ptr<mKeyReleaseEvent> object = allocate_memory(game, 0x3Cu, 4u);
            construct_key_event(game, pointer_cast<mKeyEvent>(object), entity, handle, 0xFFD6u, 0x10u, 0u, x, y);
            object->method_table = methods_of_mKeyReleaseEvent;
            local_0 = object;
            func_089D5E8C(game, address_of(local_8), address_of(local_0));
            push_event(game, self, &local_8);
            gt_core_holder_destroy(game, &local_8);
        }
    }
    if (pressed != 0u) self->input_counter = 0u;
    refresh_focused_widget(game, entity);
}

// push_global_list_entry(x) -> the global 0x08CF40A0 after linking x in front of it (x's +0xC = the old value) when x is set; the guard
// 0x08CF4098 is initialised once (cxa_guard_acquire / cxa_guard_release).
GT_FUNCTION(0x0897D4ACu, push_global_list_entry, Word, (Game &game, Ptr<Object_0897D4AC> x)) {
    {
        GT_FRAME(0x10u);
        if (g_global_list_guard == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_global_list_guard)) != 0u) {
            g_global_list_entry_index = 0u;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_global_list_guard));
        }
    }
    const u32 old = g_global_list_entry_index;
    if (x != 0u) {
        x->fC = old;
        g_global_list_entry_index = x;
    }
    return g_global_list_entry_index;
}

// func_0897D534 with other constants:
GT_FUNCTION(0x0897D520u, func_0897D520, Word, (Game &game, Ptr<Object_0897D520> self, u32 first, u32 second, u32 third)) {
    self->f0 = first;
    self->f4 = second;
    self->f8 = third;
    self->fC = 0u;
    return push_global_list_entry(game, pointer_cast<Object_0897D4AC>(self));
}

// func_0897D534(this, a, b, c): stores a, b, c and a cleared word, then push_global_list_entry with the same
// object.
GT_FUNCTION(0x0897D534u, func_0897D534, Word, (Game &game, Ptr<Object_0897D534> self, u32 first, u32 second, u32 third)) {
    self->f0 = first;
    self->f4 = second;
    self->f8 = third;
    self->fC = 0u;
    return push_global_list_entry(game, pointer_cast<Object_0897D4AC>(self));
}

// func_0897D548 / Class_08CCEF10_destroy(object): sets its vtable (base destructors).
GT_FUNCTION(0x0897D548u, func_0897D548, Word, (Game &game, Ptr<u32> object)) {
    constexpr u32 kVtableE0F8 = methods_08CCE0F8;
    *object = kVtableE0F8;
    return kVtableE0F8;
}

GT_FUNCTION(0x0897D558u, Class_08CCE0F8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE0F8;
    return methods_08CCE0F8;
}

GT_FUNCTION(0x0897D568u, Class_08CCE0F8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE0F8;
    operator_delete(game, self);
}

GT_FUNCTION(0x0897D578u, func_0897D578, Void, (Game &)) {
}

// Static constructor entry: for (1, 0xFFFF) tail calls 0x0897D534 with its four addresses.
GT_FUNCTION(0x0897D580u, run_static_constructor, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_0897D534(game, &g_static_constructor_registry_entry, text_08CA32D8, 0x0897D6B8u, 0x0897D674u);
    }
    return 0xFFFFu;
}

// dispatch_value_for_key(this, a, key) -> whether key is in the map the virtual +0xC returns (find_in_map); when
// it is, the virtual +0x10 (this, its value, a).
GT_FUNCTION(0x0897D5D0u, dispatch_value_for_key, Word, (Game &game, Ptr<Object_0897D5D0> self, u32 a, u32 key)) {
    GT_FRAME(0x20u);
    const u32 map = call_pointer(game, self->method_table->fC, {self, a, key}).v0;
    const Ptr<Object_08BEE8B8_result> found = find_in_map(game, map, key);
    u32 result = 0u;
    if (found != map + 4u) {
        call_pointer(game, self->method_table->f10, {self, found->key_stamp, a});
        result = 1u;
    }
    return result;
}

GT_FUNCTION(0x0897D65Cu, func_0897D65C, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76AA8;
    StringTree_erase_subtree(game, &g_empty_container, argument_value);
}

GT_FUNCTION(0x0897D66Cu, func_0897D66C, Word, (Game &game)) {
    return get_empty_container(game);
}

// func_0896BA78 with other constants:
GT_FUNCTION(0x0897D674u, func_0897D674, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_empty_container(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0897D6B8u, func_0897D6B8, Word, (Game &game)) {
    return get_empty_container(game);
}

GT_FUNCTION(0x0897D6C0u, mTransform_the_class, Word, (Game &game)) {
    return g_transform_class;
}

GT_FUNCTION(0x0897D6CCu, mTransform_holder_class, Word, (Game &game)) {
    return mTransform_the_class(game);
}

GT_FUNCTION(0x0897D6D4u, mTransform_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_transform_class = result;
    return result;
}

GT_FUNCTION(0x0897D6F8u, mTransform_forget_class, Word, (Game &game)) {
    g_transform_class = 0u;
    return ((data_transform_class_id) & 0xFFFF0000u);
}

// scale_matrix_2d(sx in $f12, sy in $f13, matrix): scales the 2D part of the matrix at +0x14
// (+0x14/+0x18 by sx, +0x20/+0x24 by sy).
GT_FUNCTION(0x0897D704u, scale_matrix_2d, Void, (Game &game, Ptr<Object_0897D704> m, float sx, float sy)) {
    const float m14 = sx * m->matrix.m00;
    const float m18 = sx * m->matrix.m01;
    const float m24 = sy * m->matrix.m11;
    const float m20 = sy * m->matrix.m10;
    m->matrix.m00 = m14;
    m->matrix.m11 = m24;
    m->matrix.m10 = m20;
    m->matrix.m01 = m18;
}

// set_identity(this): the 3x3 matrix at +0x14 (rows of 12 bytes) = identity.
GT_FUNCTION(0x0897D738u, set_identity, Void, (Game &game, Ptr<Object_0897D738> self)) {
    const Ptr<Object_0897D738_m> m = address_of(self->matrix);
    constexpr u32 kOne = 0x3F800000u;
    m->f0 = kOne;
    m->m22 = kOne;
    m->fC = 0u;
    m->f18 = 0u;
    m->f4 = 0u;
    m->m11 = kOne;
    m->m21 = 0u;
    m->m02 = 0u;
    m->m12 = 0u;
}

GT_FUNCTION(0x0897D7F4u, func_0897D7F4, Void, (Game &game, u32 matrix, float x, float y)) {
    translate_matrix(game, matrix + 0x14u, x, y);
}

// func_0897D7FC(this) -> rotate_matrix(this + 0x14).
GT_FUNCTION(0x0897D7FCu, func_0897D7FC, Void, (Game &game, Ptr<Object_0897D704> matrix, float degrees)) {
    rotate_matrix(game, address_of(matrix->matrix), degrees);
}

GT_FUNCTION(0x0897D804u, func_0897D804, Void, (Game &game, Ptr<Object_0897D704> matrix, float shear)) {
    shear_second_axis_by_angle(game, address_of(matrix->matrix), shear);
}

GT_FUNCTION(0x0897D80Cu, func_0897D80C, Void, (Game &game, Ptr<Object_0897D704> matrix, float shear)) {
    shear_first_axis_by_angle(game, address_of(matrix->matrix), shear);
}

GT_FUNCTION(0x0897D814u, mTransform_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_transform_class_record, text_08CA32F4, 0x38u, 0x0897D6D4u, 0x0897E21Cu, 0x0897D6F8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0897D8D0u, mTransform_construct_2, Void, (Game &game, Ptr<mTransform> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    const Ptr<Object_0897D76C_matrix> block = address_of(object->matrix);
    const float identity_value = 1.0f;
    object->method_table = methods_of_mTransform;
    object->matrix.f0 = identity_value;
    block->f20 = identity_value;
    block->m02 = 0u;
    block->f18 = 0u;
    block->f4 = 0u;
    block->f10 = identity_value;
    block->m12 = 0u;
    block->m01 = 0u;
    block->m10 = 0u;
}

GT_FUNCTION(0x0897D9B8u, func_0897D9B8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x0897D9C0u, func_0897D9C0, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x0897D9C8u, func_0897D9C8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0897D9D0u, func_0897D9D0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

// mTransform_construct_2 with other constants:
GT_FUNCTION(0x0897D9D8u, mTransform_construct_4, Word, (Game &game, Ptr<mTransform> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    const Ptr<Object_0897D76C_matrix> block = address_of(object->matrix);
    const float one = 1.0f;
    object->method_table = methods_of_mTransform;
    object->matrix.f0 = one;
    block->f20 = one;
    block->m02 = 0u;
    block->f18 = 0u;
    block->f4 = 0u;
    block->f10 = one;
    block->m12 = 0u;
    block->m01 = 0u;
    block->m10 = 0u;
    return methods_of_mTransform;
}

GT_FUNCTION(0x0897DAA4u, mTransform_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_0897DAA4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mTransform_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x0897DB50u, mTransform_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mTransform_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0897DB90u, MTransform_identity, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mTransform_holder_from(game, &local_0, source);
    const Ptr<Object_0897D738> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    set_identity(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x0897DBDC: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x0897DAA4(a0, a1).
GT_FUNCTION(0x0897DBDCu, mTransform_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mTransform_take_or_empty(game, self, other);
}

GT_FUNCTION(0x0897DF6Cu, mTransform_new_object, Word, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mTransform> object = allocate_memory(game, 0x38u, 4u);
    mTransform_construct_2(game, object);
    put(game, block, object);
    return Holder_copy(game, out, block);
}

GT_FUNCTION(0x0897DFBCu, mTransform_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mTransform> object = allocate_memory(game, 0x38u, 0x4u);
    mTransform_construct_2(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x0897E00Cu, mTransform_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mTransform_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0897E228u, func_0897E228, Word, (Game &game, Ptr<mTransform> self)) {
    self->method_table = methods_of_mTransform;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x0897E238u, mTransform_destroy, Word, (Game &game, Ptr<mTransform> self)) {
    self->method_table = methods_of_mTransform;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x0897E248u, mTransform_destroy_and_free, Void, (Game &game, Ptr<mTransform> self)) {
    self->method_table = methods_of_mTransform;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x0897E284u, mToolTipFace_the_class, Word, (Game &game)) {
    return g_tooltip_face_class;
}

GT_FUNCTION(0x0897E290u, mToolTipFace_holder_class, Word, (Game &game)) {
    return mToolTipFace_the_class(game);
}

GT_FUNCTION(0x0897E298u, mToolTipFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_tooltip_face_class = result;
    return result;
}

GT_FUNCTION(0x0897E2BCu, mToolTipFace_forget_class, Word, (Game &game)) {
    g_tooltip_face_class = 0u;
    return ((data_tooltip_face_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x0897E2C8u, func_0897E2C8, Word, (Game &, u32 self)) {
    return self + 480u;
}

GT_FUNCTION(0x0897E2D0u, mToolTipFace_lock, Void, (Game &)) {
}

GT_FUNCTION(0x0897E2D8u, func_0897E2D8, Void, (Game &)) {
}

// mToolTipFace_set_owner_and_reload_styles(this, owner): notify_live_target_with_self / mWidget_set_owner_value_and_mark_dirty attach the owner; then, with flag 4 of +0x60, the
// two styles +0x1F4 / +0x1F8 are reloaded from 0x08CA3398 / 0x08CA33A8.
GT_FUNCTION(0x0897E444u, mToolTipFace_set_owner_and_reload_styles, Void, (Game &game, Ptr<mToolTipFace> self, u32 owner)) {
    GT_FRAME(0x20u);
    if (owner != 0u) (void)notify_live_target_with_self(game, self);
    mWidget_set_owner_value_and_mark_dirty(game, pointer_cast<Object_08808D54>(self), owner);
    if (owner == 0u || (self->members.f28 & 4u) == 0u) return;
    for (const auto [member, slot, name] : {std::array<u32, 3>{500u, 4u, text_08CA3398}, std::array<u32, 3>{504u, 0u, text_08CA33A8}}) {
        (void)Symbol_from_text(game, frame.at(slot), name);
        (void)lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), self + member, frame.at(slot));
        Symbol_release(game, frame.at(slot));
    }
}

GT_FUNCTION(0x0897E4F0u, mToolTipFace_call_member, Word, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_0897E4F0_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_0897E4F0_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_0897E4F0_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// True when either of the two members (+0x38, +0xF0) accepts the arguments.
GT_FUNCTION(0x0897E52Cu, mToolTipFace_dispatch_value_to_members, Word, (Game &game, Ptr<mToolTipFace> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    u32 accepted = 1u;
    if (dispatch_value_for_key(game, address_of(self->members), first, second) == 0u &&
        dispatch_value_for_key(game, self + 0xF0u, first, second) == 0u) {
        accepted = 0u;
    }
    return accepted;
}

GT_FUNCTION(0x0897E6A4u, func_0897E6A4, Void, (Game &game, Ptr<Object_0897E6A4> handle, Ptr<u32> destination)) {
    String_assign(game, address_of(handle->string), destination);
}

// Copy step: base part, then the members at +0x1E0 and +0xF0 when there is a source.
GT_FUNCTION(0x0897E6ACu, mToolTipFace_copy_from, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_0896E9F4_1> source)) {
    {
        GT_FRAME(0x10u);
        mWidget_copy_from(game, pointer_cast<Object_08808D54>(self), source);
        if (source == 0u) return;
        String_assign(game, address_of(self->text), address_of(source->text));
    }
    assign_style(game, self + 0xF0u, address_of(source->style));
}

GT_FUNCTION(0x0897E70Cu, func_0897E70C, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0897E714u, func_0897E714, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0897E71Cu, func_0897E71C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0897E724u, func_0897E724, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0897E72Cu, mToolTipFace_take_if_class, Word, (Game &game, u32 out, Ptr<Object_0897E72C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mToolTipFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0897E798u, mToolTipFace_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_0897E798_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mToolTipFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x0897E844u, mToolTipFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mToolTipFace_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0897E948u, MToolTipFace_resetAction, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mToolTipFace_holder_from(game, address_of(local_0), source);
    const Ptr<mToolTipFace> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    reset_timer(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x0897E9E0u, MToolTipFace_attach, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mToolTipFace_holder_from(game, address_of(local_0), source);
    const Ptr<mToolTipFace> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    notify_live_target_with_self(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x0897EA2C: its own selection helper, its own assign tail.
GT_FUNCTION(0x0897EA2Cu, mToolTipFace_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, self, &g_empty_holder);
    }
    return mToolTipFace_take_or_empty(game, self, handle);
}

// Script-binding setup on the object a0: builds a helper object through the virtual at +0x108, swaps the object's +0x38
// holder for a retained new one (0x08965B18), then registers the script names (0x08B8850C, 0x08B87108, 0x08BEEBB4,
// 0x08B878E8) with their handlers.
GT_FUNCTION(0x0897EBCCu, mToolTipFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 helper = frame.at(4u);
    const u32 scratch = frame.at(1u);

    // The helper object: the virtual +0x108 (looked up before the helper is built) runs on it.
    const u32 method = self->method_table->registration_method;
    String_from_text(game, helper, text_08CA3400, scratch);
    call_pointer(game, method, {self, helper});

    // Tear down the object at frame + 4 (the helper's previous content), unless it is the sentinel.
    const u32 object = word(game, helper);
    const u32 node = object - 0xCu;
    if (node != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, object - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, node);
    }

    // The new holder (retained when there is one) replaces the one at +0x38, which is released when there is one.
    const Ptr<Object_08808D54> replacement = mWidget_the_class(game);
    if (replacement != 0u) gt_core_object_retain_weak(game, replacement);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, replacement);

    // Name/handler registrations, in the order of the original.
    register_method_by_symbol(game, self, &g_method_symbol, 0x0898307Cu);
    auto bind = [&](u32 name, u32 handler) { register_native_method(game, self, name, handler); };
    auto bind_ee = [&](u32 name, u32 handler) { register_fixed_function_member(game, self, name, 0u, handler); };
    auto bind2 = [&](u32 name, u32 first, u32 second) { register_attribute(game, self, name, first, second); };
    bind(text_08CA3498, 0x0897E9E0u);
    bind(text_08CA34A0, 0x0897E994u);
    bind_ee(text_08CA34A8, 0x0897F474u);
    bind2(text_08CA34AC, 0x0897FDE0u, 0x0897F54Cu);
    bind2(text_08CA34B4, 0x0897E2D0u, 0x0897E2D8u);
    bind2(text_08CA34BC, 0x0897FEBCu, 0x0897FEBCu);
    bind2(text_08CA33C8, 0x0897FFA4u, 0x0897FFA4u);
    bind(text_08CA34C8, 0x0897E948u);
    bind(text_08CA34D4, 0x0897E8DCu);
    bind2(text_08CA34E0, 0x089800E8u, 0x089800E8u);
    bind2(text_08CA34F0, 0x089801B4u, 0x089801B4u);
    bind2(text_08CA3500, 0x08980280u, 0x08980280u);
    bind2(text_08CA350C, 0x0898037Cu, 0x0898037Cu);
    bind(text_08CA3518, 0x08980470u);
    bind2(text_08CA3524, 0x089804F8u, 0x089804F8u);
    bind2(text_08CA352C, 0x0898060Cu, 0x0898060Cu);
    bind2(text_08CA3534, 0x0898071Cu, 0x0898071Cu);
    bind2(text_08CA353C, 0x08980870u, 0x08980870u);
    bind2(text_08CA354C, 0x0898097Cu, 0x0898097Cu);
    bind2(text_08CA3560, 0x08980A84u, 0x08980A84u);
    bind2(text_08CA3574, 0x08980B8Cu, 0x08980B8Cu);
    bind2(text_08CA3580, 0x08980C94u, 0x08980C94u);
    bind2(text_08CA358C, 0x08980D9Cu, 0x08980D9Cu);
    bind2(text_08CA3598, 0x08980E98u, 0x08980E98u);
    bind2(text_08CA35A0, 0x08980F94u, 0x08980F94u);
    bind2(text_08CA35A8, 0x08981120u, 0x08981120u);
    bind2(text_08CA35B0, 0x08981230u, 0x08981230u);
    bind2(text_08CA35C4, 0x08981334u, 0x08981334u);
    bind2(text_08CA35D8, 0x08981438u, 0x08981438u);
    bind2(text_08CA35E8, 0x0898152Cu, 0x0898152Cu);
    bind2(text_08CA35F8, 0x08981620u, 0x08981620u);
    bind2(text_08CA3600, 0x08981718u, 0x08981718u);
    bind2(text_08CA3608, 0x08981810u, 0x08981810u);
    bind2(text_08CA3618, 0x08981904u, 0x08981904u);
    bind2(text_08CA3628, 0x08981A28u, 0x08981A28u);
    bind2(text_08CA3638, 0x08981B28u, 0x08981B28u);
    bind2(text_08CA3648, 0x08981C1Cu, 0x08981C1Cu);
    bind2(text_08CA3658, 0x08981D40u, 0x08981D40u);
    bind2(text_08CA3668, 0x08981E40u, 0x08981E40u);
    bind2(text_08CA3674, 0x08981F34u, 0x08981F34u);
    bind2(text_08CA3684, 0x0898203Cu, 0x0898203Cu);
    return register_native_method(game, self, text_08CA3690, 0x0897E884u);
}

// Argument 0 is this, argument 1 a string-like object: when its length word (-0xC) is non-zero, builds a text on the
// frame, looks it up and hands the found text (or the argument) to 0x0897F1D8, then releases the frame strings.
GT_FUNCTION(0x0897F34Cu, set_localized_text, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_0897F1D8_1> text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0897F34C_slot_release, buffer, 8u);
    GT_LOCAL(Object_0897F1D8_1, found_slot, 4u);
    const u32 sentinel = &g_empty_string_sentinel;
    const Ptr<u8> data_of_text = text->text_data;
    if (word(game, data_of_text - 0xCu) == 0u) return;
    // Releases the string at `slot` (its node is the pointer - 0xC); a positive count answer keeps it.
    const auto release = [&](Ptr<Object_0897F34C_slot_release> slot) {
        const u32 data = slot->f0;
        const u32 node = data - 0xCu;
        if (node == sentinel) return;
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
        String_free_block(game, node);
    };
    concatenate_text_and_string(game, &buffer.f0, text_08CA369C, text);
    const Ptr<Object_08968668> key = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
    const u32 found = func_08968668(game, key, address_of(self->text), &buffer.f0);
    if (found != 0u) {
        String_from_text(game, pointer_cast<Object_08B85EB8>(&found_slot), found, frame.at(2u));
        set_text_and_restart_timer(game, self, &found_slot);
        release(pointer_cast<Object_0897F34C_slot_release>(&found_slot));
    } else {
        set_text_and_restart_timer(game, self, text);
    }
    release(&buffer);
}

// Takes the first node out of the list at self + 0x1E4, keeping a copy of its string; when the string of the new first node differs, reset_timer runs.
GT_FUNCTION(0x0897F89Cu, pop_front_text, Word, (Game &game, Ptr<mToolTipFace> self)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    constexpr u32 kHeapMutex = &g_tooltip_text_mutex;
    constexpr u32 kEmptyStringHeader = &g_empty_string_sentinel;
    constexpr u32 kEmptyStringText = &g_empty_string_table;
    const Ptr<Object_089613A8> list_end = self + 0x1E4u;
    gt_libc_page_heap_heap_lock(game, kHeapMutex);
    put(game, sp + 4u, kEmptyStringText);
    if (self->text_node != list_end) {
        String_assign(game, sp + 4u, self->text_node + 8u);
        const Ptr<Object_0897F89C_hd> removed = self->text_node;
        func_08B5C094(game, pointer_cast<Object_08B5C094>(removed));
        const u32 header = removed->f8 - 0xCu;
        if (header != kEmptyStringHeader) {
            if (static_cast<s32>(exchange_and_add(game, removed->f8 - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, header);
        }
        free_memory(game, removed);
    }
    u32 changed = 0u;
    if (self->text_node != list_end) {
        const Ptr<Object_0897F89C_hd> front = self->text_node;
        const u32 front_length = word(game, front->f8 - 0xCu);
        const Ptr<Object_08838DA8_1> copy = word(game, sp + 4u);
        const u32 copy_length = word(game, copy - 0xCu);
        put(game, sp + 8u, front_length);
        put(game, sp + 0xCu, copy_length);
        const Ptr<Object_0897F89C_a3> shorter_length = (copy_length < front_length) ? sp + 0xCu : sp + 8u;
        const u32 order = gt_libc_memcmp(game, front->f8, copy, shorter_length->length);
        if (order != 0u) {
            changed = 1u;
        } else {
            changed = (front_length == copy_length) ? 0u : 1u;
        }
        const u32 header = copy - 0xCu;
        if (kEmptyStringHeader != header) {
            if (static_cast<s32>(exchange_and_add(game, copy - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, header);
        }
    } else {
        changed = 0u;
        const u32 copy = word(game, sp + 4u);
        const u32 header = copy - 0xCu;
        if (kEmptyStringHeader != header) {
            if (static_cast<s32>(exchange_and_add(game, copy - 4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, header);
        }
    }
    const u32 result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kHeapMutex));
    if (changed != 0u) return reset_timer(game, self);
    return result;
}

GT_FUNCTION(0x0897FC38u, func_0897FC38, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76ACC;
    StringTree_erase_subtree(game, &g_empty_tooltip_face_property_map, argument_value);
}

GT_FUNCTION(0x0897FC88u, clear_name_map_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_empty_tooltip_face_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0897FCCCu, register_name_map_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_empty_tooltip_face_property_map(game);
    }
    walk_list_registering_names(game, object);
}

} // namespace gt::game
