// Structured rewrites of functions from 0897F6A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = object, a1 = holder: under the heap lock, appends a node holding a copy of the string in the holder to the list at
// object + 0x1E4, compares it with the list head's entry (0x08B36170), releases the temporary and unlocks; a non-zero
// comparison calls 0x0897E2E0(object).
GT_FUNCTION(0x0897F6A4u, append_queued_text, Word, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_0897F6A4_1> holder)) {
    constexpr u32 kLock = &g_tooltip_text_mutex;
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    const Ptr<Object_089613A8> list = self + 0x1E4u;

    gt_libc_page_heap_heap_lock(game, kLock);
    const Ptr<Object_0897F6A4_first> first = list->next;
    if (first != list) {
        String_copy(game, frame.at(0xCu), address_of(first->list_node.f8));
    } else {
        put(game, frame.at(0xCu), kEmptyRep + 0xCu);
    }

    // Release the string at `slot` (its node is the pointer - 0xC); a positive count answer keeps it.
    auto release = [&](u32 slot, u32 allocator) {
        const u32 data = word(game, frame.at(slot));
        const u32 rep = data - 0xCu;
        if (rep == kEmptyRep) return;
        if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
        String_free_block(game, rep);
    };
    // Append a node holding a copy of the string at `slot` to the list.
    auto append = [&](u32 slot) {
        const Ptr<Object_0897F6A4_first> position = list->next;
        const u32 node = allocate_memory(game, 0xCu, 4u);
        if (node + 8u != 0u) String_copy(game, node + 8u, frame.at(slot));
        ListNode_hook(game, node, address_of(position->list_node));
    };
    const u32 text = holder->text;
    if (word(game, text - 0xCu) == 0u) {
        put(game, frame.at(8u), kEmptyRep + 0xCu);
        append(8u);
        release(8u, frame.at(2u));
    } else {
        String_from_text(game, frame.at(4u), text, frame.at(3u));
        append(4u);
        release(4u, frame.at(1u));
    }

    const Ptr<Object_0897F6A4_first> head = list->next;
    const Ptr<Object_08838DA8_1> other = word(game, frame.at(0xCu));
    const Ptr<Object_08838DA8_1> entry = head->list_node.f8;
    const u32 other_rep = other - 0xCu;
    const u32 length = word(game, entry - 0xCu);
    const u32 other_length = word(game, other - 0xCu);
    put(game, frame.at(0x10u), length);
    put(game, frame.at(0x14u), other_length);
    const Ptr<Object_0897F6A4_shorter> shorter = other_length < length ? frame.at(0x14u) : frame.at(0x10u);
    u32 result = length - other_length;
    const u32 order = gt_libc_memcmp(game, entry, other, shorter->length);
    if (order != 0u) result = order;
    if (other_rep != kEmptyRep) {
        if (signed_of(exchange_and_add(game, other - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, other_rep);
    }
    const u32 returned = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kLock));
    if (result != 0u) return reset_timer(game, self);
    return returned;
}

// When mode (a2) is 1: if the object referenced by a3 is an instance of the class from 0x089B92A4, its list of children
// is sorted into two containers of a new object; that object (or a default one) is then given to 0x089C7F40.
GT_FUNCTION(0x089C80DCu, MManager_registerPrototypes, Word, (Game &game, u32, u32 manager_holder, u32 mode, Ptr<Object_089C80DC_3> value_ref)) {
    GT_FRAME(0x30u);
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, target_holder, 4u);
    GT_LOCAL(Object_08A5BAD8, result_holder, 8u);
    mManager_holder_from(game, &target_holder, manager_holder);
    mComposite_new_object(game, address_of(result_holder));
    const u32 source = value_ref->source;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 wanted_class = mNodeGroup_the_class(game);
    if (gt_game_isInstanceOf(game, source, wanted_class) != 0u) {
        GT_LOCAL(u32, tree_holder, 0xCu);
        mNodeGroup_holder_from(game, address_of(tree_holder), value_ref);
        const Ptr<Object_089C80DC_tree> tree = tree_holder;
        if (tree == 0u) gt_core_null_object_check(game);
        Ptr<Object_089C80DC_next> next = 0u;
        for (Ptr<Object_089C80DC_next> node = tree->root; node != 0u; node = next) {
            next = node->next;
            const Ptr<Object_08808D54> first_kind = call_virtual(game, node, 0x178u, {node}).v0;
            const Ptr<Object_08808D54> second_kind = call_virtual(game, node, 0x16Cu, {node}).v0;
            if (first_kind != 0u) {
                const Ptr<Object_089C80DC_result_v2> result = result_holder.core;
                if (result == 0u) gt_core_null_object_check(game);
                func_089B8F30(game, address_of(result->f84), first_kind);
            } else if (second_kind != 0u) {
                const Ptr<Object_089C80DC_result_v3> result = result_holder.core;
                if (result == 0u) gt_core_null_object_check(game);
                func_089B8F30(game, address_of(result->fE8), second_kind);
            }
        }
        gt_core_holder_destroy(game, &tree_holder);
    } else {
        GT_LOCAL(u32, default_holder, 0u);
        mComposite_holder_from(game, address_of(default_holder), value_ref);
        gt_core_holder_reset(game, &result_holder, default_holder);
        gt_core_holder_destroy(game, &default_holder);
    }
    const Ptr<mManager> target = target_holder;
    if (target == 0u) gt_core_null_object_check(game);
    define_and_register_prototypes(game, target, pointer_cast<Object_089C7F40_1>(&result_holder));
    gt_core_holder_destroy(game, &result_holder.core);
    return gt_core_holder_destroy(game, &target_holder);
}

// Reads a float from the stream a1 (tag 0x08CCD9F0) and stores it at self+0x138 and +0x13C.
GT_FUNCTION(0x089D4968u, mListBox_load_magnify_ratio, Void, (Game &game, Ptr<mListBox> self, Ptr<Object_089D4968_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_4, 4u);
    put(game, frame.at(0xCu), &g_empty_string_table);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), address_of(local_4));
    put(game, frame.at(8u), methods_08CCD9F0);
    const u32 reader = source->f0->f8;
    call_pointer(game, reader, {source, frame.at(8u)});
    const u32 cell = word(game, frame.at(0xCu));
    put(game, frame.at(8u), methods_08CCD990);
    const u32 text = cell - 0xCu;
    if (text != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, cell - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, text);
        }
    }
    const float value = local_4;
    self->h_magnify = value;
    self->v_magnify = value;
}

// Advances the position self+0xA0 toward the wanted position (a1): getter 0x089A8DFC or float(self+0x90) + 0x089A8E8C when byte
// self+0x8D is clear; returns 1 when the position was clamped to float(self+0x9C), else 0, and stores it through 0x089D9B88.
GT_FUNCTION(0x089D9B90u, advance_position, Word, (Game &game, Ptr<Object_089D83F4> self, Ptr<Object_08809BB0_1> arg)) {
    GT_FRAME(0x20u);
    float wanted;
    if (self->f8D != 0u) {
        wanted = mRenderContext_getCurrentTime(game, arg);
    } else {
        const float base = self->current_time;
        wanted = base + func_089A8E8C(game, arg);
    }
    const float current = mInterpolator_get_end_delay(game, self);
    const float limit = self->total_time;
    u32 clamped = 0u;
    if (!(limit - current < wanted)) {
        // nothing to move
    } else {
        const float minimum = mInterpolator_get_start_delay(game, self);
        const s32 steps = signed_of(self->step_count);
        const float span = wanted - minimum;
        const float room = limit - (current + minimum);
        if (steps <= 0) {
            wanted = minimum;
            if (0.0f < room) wanted = minimum + compute_float_remainder_checked(game, span, room);
        } else {
            u32 step;
            if (self->f8D == 0u) {
                step = self->step_index + 1u;
                self->step_index = step;
            } else if (0.0f < room) {
                step = static_cast<u32>(gt::trunc_word(span / room));
                self->step_index = step;
            } else {
                step = static_cast<u32>(steps);
                self->step_index = step;
            }
            if (static_cast<s32>(step) < steps) {
                if (0.0f < room) {
                    const float extra = compute_float_remainder_checked(game, span, room);
                    wanted = extra + mInterpolator_get_start_delay(game, self);
                } else {
                    wanted = mInterpolator_get_start_delay(game, self);
                }
            } else {
                self->step_index = static_cast<u32>(steps);
                if (limit < wanted) {
                    wanted = limit;
                    clamped = 1u;
                }
            }
        }
    }
    mInterpolator_set_time(game, self, wanted);
    return clamped;
}

} // namespace gt::game
