// Structured rewrites of functions from 089264E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs 0x08926488 on the object (argument 1 passed on, third argument 1) and then clears its field +0x2C.
GT_FUNCTION(0x089264E8u, Class_08CC6150_set_values_and_clear_field, Word, (Game &game, Ptr<Object_089264E8> object, Ptr<Object_08926488_1> src)) {
    GT_FRAME(0x10u);
    const u32 result = set_values_and_notify(game, pointer_cast<Object_08926488>(object), src, 1u);
    object->counter = 0u;
    return result;
}

// Makes entry `index` of the table at +0x1F70 current while the flag byte +0x1FCF is clear: the old one is kept at +0x1FB4, the
// objects of 0x08927120 get their +0x14 method and, for index 0, their +0x18 method run. Returns 1 when it did so.
GT_FUNCTION(0x08927148u, set_current_entry, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08927148_1> index)) {
    GT_FRAME(0x10u);
    if (self->locked_flag != 0u) {
        return self + index * 4u;
    }
    const Ptr<Object_0891FC34_3> previous = self->current_entry;
    const Ptr<Object_0891FC34_3> next = self->entries[index];
    self->previous_entry = previous;
    self->current_entry = next;
    const u32 object = func_08927120(game, self);
    call_virtual(game, object, 0x14u, {object});
    self->f1FAC = 0u;
    self->f1FA8 = index;
    if (index == 0u) {
        const u32 second = func_08927120(game, self);
        call_virtual(game, second, 0x18u, {second, 0u});
    }
    self->mode = index;
    self->counter = 0u;
    self->pending_flag = 1u;
    return 1u;
}

// Runs the +0x10 method of the 13 objects in the table at +0x1F70, then makes the first one current and sets +0x1FB0 to -1.
GT_FUNCTION(0x08927278u, reset_entries_select_first, Void, (Game &game, Ptr<Object_08927278> self)) {
    GT_FRAME(0x20u);
    for (u32 index = 0u; index != 13u; ++index) {
        const u32 object = self->entries[index];
        call_virtual(game, object, 0x10u, {object});
    }
    const u32 first = self->entries[0u];
    self->f1FB0 = 0xFFFFFFFFu;
    self->f1FA4 = first;
}

// Forwards `value` to the +0x20 method of the object 0x08927120 answers for `self`.
GT_FUNCTION(0x08927758u, forward_value_to_current_object, Word, (Game &game, Ptr<Object_0891FC34_3> self, u32 value)) {
    Ptr<Object_08927758_object> object = 0u;
    u32 method = 0u;
    {
        GT_FRAME(0x10u);
        object = func_08927120(game, self);
        method = object->method_table->f20;
    }
    return call_address(game, method, {object, value}).v0;
}

// Revalidates the selection at +0x1FB0 (argument 1 is what it indexes into) unless 0x089273B4 answers nonzero: an accepted, changed
// value goes to 0x08927440; otherwise it is clamped to the count and, outside modes 4, 12, 10 and states 2, 8, 9, entry 4 is chosen.
GT_FUNCTION(0x089277E8u, revalidate_selection, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> source)) {
    u32 next_function = 0x08927148u;
    u32 next_argument = 4u;
    {
        GT_FRAME(0x10u);
        const s32 index = signed_of(self->f1FB0);
        if (is_neither_flag_set(game, self) != 0u) return;
        if (index >= 0 && get_record_status_flags(game, source, static_cast<u32>(index)) == 0u) {
            const u32 current = self->f1FB0;
            if (static_cast<u32>(index) == current) return;
            next_function = 0x08927440u;
            next_argument = current;
        } else {
            if (index >= signed_of(func_088DA168(game, source))) {
                const u32 count = func_088DA168(game, source);
                self->f1FB0 = count - 1u;
            }
            const Ptr<Object_08927148_1> mode = self->mode;
            if (mode == 4u) {
                return;
            }
            if (mode == 0xCu || mode == 0xAu) {
                return;
            }
            if (forward_to_object_method(game, self) == 2u) return;
            if (forward_to_object_method(game, self) == 8u) return;
            if (forward_to_object_method(game, self) == 9u) return;
        }
    }
    call_address(game, next_function, {self, next_argument});
}

// When 0x089277BC answers 5 for the object, goes on to 0x08920018; otherwise to the +0x30 method of the object from 0x089277B4.
GT_FUNCTION(0x08927904u, query_forwarded_object_value, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    u32 next_function = 0x08920018u;
    Ptr<Object_0891FC34_3> receiver = self;
    {
        GT_FRAME(0x10u);
        if (forward_to_object_method(game, self) != 5u) {
            receiver = func_089277B4(game, self);
            next_function = receiver->method_table->f30;
            low_word_before(game, next_function);
        }
    }
    return call_pointer(game, next_function, {receiver}).v0;
}

// Forwards `value` to 0x08926AB8 on the object 0x089277B4 answers for `self`.
GT_FUNCTION(0x089279B4u, get_current_vector, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08926AB8_1> value)) {
    Ptr<Object_08926AB8> object = 0u;
    {
        GT_FRAME(0x10u);
        object = func_089277B4(game, self);
    }
    get_vector(game, object, value);
}

// If the screen's +0x2C query allows, walks `list` and toggles byte +0x1FCE when an entry qualifies (or the start type is 7 and
// 0x089273B4 agrees). Then, when the +0xC query for 0x80 answers, advances the 0..2 counter at +0x1FC0 and returns it.
GT_FUNCTION(0x08927F9Cu, update_toggle_and_counter, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> list)) {
    GT_FRAME(0x20u);
    const u32 screen = func_089273D8(game, self);
    if (call_virtual(game, screen, 0x2Cu, {screen, 2u}).v0 != 0u) {
        bool found = false;
        u32 index = 0u;
        u32 count = func_088D9F80(game, list);
        while (signed_of(index) < signed_of(count)) {
            const u32 entry = index++;
            if (is_entry_value_below_minus_one(game, list, entry) != 0u) {
                if (is_entry_ready(game, list, entry) != 0u) found = true;
                count = func_088D9F80(game, list);
            } else {
                count = func_088D9F80(game, list);
            }
        }
        const bool start_agrees =
            RaceParameter_start_type(game, list + 4u) == 7u && is_neither_flag_set(game, self) != 0u;
        if (start_agrees || found) self->enabled = self->enabled ^ 1u;
    }
    const u32 object = func_089273D8(game, self);
    if (call_virtual(game, object, 0xCu, {object, 0x80u}).v0 == 0u) return;
    const u32 counter = self->mask_index + 1u;
    self->mask_index = counter;
    if (signed_of(counter) >= 3) self->mask_index = 0u;
}

// Sets the mode (+0x1FB8) to argument 1 and applies it. Modes 0 and 3 depend on 0x089273B4; other modes go to 0x08927148,
// except mode 5 with a zero answer, which selects entry 3 and records mode 3.
GT_FUNCTION(0x089281E4u, set_mode_and_apply, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08927148_1> mode)) {
    u32 next_function = 0x08927148u;
    Ptr<Object_08927148_1> next_argument = mode;
    {
        GT_FRAME(0x10u);
        self->mode = mode;
        if (mode == 0u || mode == 3u) {
            if (is_neither_flag_set(game, self) != 0u) {
                const Ptr<Object_08927148_1> pair = address_of(self->modes[0u]);
                select_entry_from_record(game, self, pair);
                next_function = 0x08927BE4u;
                next_argument = pair;
            } else if (mode != 0u) {
                next_argument = 3u;
            } else {
                next_function = 0x089274C8u;
                next_argument = address_of(self->modes[1u]);
            }
        } else {
            const u32 answer = is_neither_flag_set(game, self);
            if (answer == 0u && mode == 5u) {
                const u32 result = set_current_entry(game, self, 3u);
                self->mode = 3u;
                return result;
            }
        }
    }
    if (next_function == 0x08927BE4u) {
        return call_address(game, next_function, {self, next_argument, 1u, 0u}).v0;
    } else {
        return call_address(game, next_function, {self, next_argument}).v0;
    }
}

// Returns the value at +4 of the entry when the name at +0 equals argument 1, else 0.
GT_FUNCTION(0x08929D98u, get_value_if_name_matches, Word, (Game &game, Ptr<Object_08929D98> entry, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    u32 value = 0u;
    if (gt_libc_strcmp(game, entry->name, name) == 0u) value = entry->f4;
    return value;
}

// Static set-up / tear-down of the globals at 0x08CF2900..0x08CF2910: argument 1 must be 0xFFFF; argument 0 is 1 to construct,
// 0 to destroy (which also frees the block held at 0x08CF2900).
GT_FUNCTION(0x08929F14u, init_or_destroy_static_globals, Void, (Game &game, u32 mode, u32 priority)) {
    GT_FRAME(0x20u);
    if (mode != 1u && mode != 0u) {
        return;
    }
    if (priority != 0xFFFFu) return;
    if (mode == 1u) {
        func_08929C64(game, &g_static_class_instance);
        func_08929D88(game, table_class_methods);
        func_0892A7D0(game, &g_static_global_object);
    } else {
        destroy_vector_range(game, g_static_global_object->f0, g_static_global_vector_end);
        const u32 block = g_static_global_object->f0;
        if (block != 0u) gt_libc_free(game, block);
        Class_08CC6318_destroy(game, table_class_methods);
        Class_08CC62F8_destroy(game, &g_static_class_instance);
    }
}

// Looks the name (argument 0, or the default at 0x08CA1AB4) up in the list at 0x08D76A14 (next +0, entry +4). Without a match, a
// list of exactly one node answers its entry's value; otherwise 0.
GT_FUNCTION(0x08929FD8u, find_value_by_name_or_single, Word, (Game &game, Ptr<u8> name)) {
    GT_FRAME(0x20u);
    if (name == 0u) name = text_08CA1AB4;
    Ptr<Object_08929FD8_first> first = 0u;
    u32 visited = 0u;
    for (Ptr<Object_08929FD8_first> node = g_shared_object_list; node != 0u; node = node->f0) {
        ++visited;
        const u32 value = get_value_if_name_matches(game, node->entry, name);
        if (visited == 1u) first = node;
        if (value != 0u) {
            return value;
        }
    }
    return visited == 1u ? u32(first->entry->f4) : 0u;
}

} // namespace gt::game
