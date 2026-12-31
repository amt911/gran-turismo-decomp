// Functions from 08A14000 on, in address order.
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A141ACu, mMenuGameObjectManager_the_class, Word, (Game &game)) {
    return g_m_menu_game_object_manager_class;
}

GT_FUNCTION(0x08A141B8u, mMenuGameObjectManager_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_menu_game_object_manager_class = result;
    return result;
}

GT_FUNCTION(0x08A141DCu, mMenuGameObjectManager_forget_class, Word, (Game &game)) {
    g_m_menu_game_object_manager_class = 0u;
    return ((data_08CFE230) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A141E8u, mMenuGameObjectManager_holder_class, Word, (Game &game)) {
    return mMenuGameObjectManager_the_class(game);
}

// Stops the member at +0xAC around releasing the attached resource.
GT_FUNCTION(0x08A141F0u, reset_resource_event_locked, Void, (Game &game, Ptr<Object_08A141F0> self)) {
    const Ptr<Object_08ACD404_1> lock = self + 0xACu;
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, lock);
        if (word(game, self + 0x108u) != 0u) {
            const Ptr<Object_089771F4> resource = get_value_locked(game, address_of(self->resource));
            if (resource != 0u) reset_event_state(game, resource);
        }
    }
    RecursiveLock_release(game, lock);
}

GT_FUNCTION(0x08A1424Cu, MMenuGameObjectManager_sync, Void, (Game &)) {
}

GT_FUNCTION(0x08A14254u, MMenuGameObjectManager_syncRealized, Void, (Game &)) {
}

GT_FUNCTION(0x08A1425Cu, mMenuGameObjectManager_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_menu_game_object_manager_class_record, text_08CA99F0, 0x1B0u, 0x08A141B8u, 0x08A14B08u, 0x08A141DCu);
    }
    return 0xFFFFu;
}

// 0x08A142C8 (a0 = object, a1 = a string cell): lock 0x08B34888(object + 0xAC); the word at +0x108 is compared and
// set to 1 with an ll/sc pair, and a non-zero word yields the lock back through 0x08B34B2C first. 0x08B7C830
// copies 0x1F bytes of the cell (the word at +(a1)) into +0x18D, 0x08B34B24 unlocks, 0x08B28C74 runs on +0xD8, and the
// work continues in the tail call 0x08B28C44(object + 0xAC).
GT_FUNCTION(0x08A142C8u, submit_name_and_wait, Void, (Game &game, Ptr<Object_08A142C8> self, Ptr<Object_08A142C8_1> cell)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08ACD404_1> lock = address_of(self->fAC);
        const Ptr<Object_08A142C8_counter> counter = self + 0x108u;
        RecursiveLock_acquire(game, lock);
        // The original's ll/sc compare-and-set of the word at +0x108 to 1: a non-zero word yields the lock back
        // (0x08B34B2C) once and re-reads it, then the store-conditional runs while the word still matches. One guest
        // thread runs, so the round succeeds at once and a zero word is set without the yield.
        u32 expected = counter->expected_value;
        for (;;) {
            if (expected != 0u) {
                wait_releasing_lock(game, lock);
                expected = counter->expected_value;
            }
            const u32 observed = counter->expected_value;  // ll
            if (observed == expected) break;         // sc succeeds
            expected = observed;
        }
        counter->expected_value = 1u;
        libc_strncpy(game, self + 0x18Du, cell->name, 0x1Fu);
        RecursiveLock_release(game, lock);
        signal_waiter_locked(game, self + 0xD8u);
    }
    wait_for_signal_locked(game, address_of(self->fAC));
}

GT_FUNCTION(0x08A143F8u, func_08A143F8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A2A218(game, target, source);
}

GT_FUNCTION(0x08A14400u, func_08A14400, Word, (Game &game, u32 target, u32 source)) {
    return func_08A2A218(game, target, source);
}

GT_FUNCTION(0x08A14408u, func_08A14408, Word, (Game &game, u32 target, u32 source)) {
    return func_08A2A228(game, target, source);
}

GT_FUNCTION(0x08A14410u, func_08A14410, Word, (Game &game, u32 target, u32 source)) {
    return func_08A2A228(game, target, source);
}

// 0x08A14418 (a0 = object): marks +0x10C, initialises the block at +0xD8 (0x08B28C74) with +0x108 cleared, feeds
// +0x104 to 0x08B2E224 / 0x08B2E28C, gets a temporary at sp from 0x089C9C34 and its +0x1B4 through 0x089C4FD4,
// sets 0x08B1C47C up (no arguments), runs 0x08A1AA24 / 0x08AC0090 / 0x08AC00D8 on +0x18, the temporary object's
// virtual +0x128, 0x089C5E4C on it again and releases the temporary. v0 = the release.
GT_FUNCTION(0x08A14418u, shut_down_worker_thread, Void, (Game &game, Ptr<Object_08A14418> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    put8(game, self + 0x10Cu, 1u);
    put(game, self + 0x108u, 0u);
    signal_waiter_locked(game, self + 0xD8u);
    func_08B2E224(game, word(game, self + 0x104u));
    destroy_and_delete_thread(game, word(game, self + 0x104u));
    get_shared_manager_singleton(game, address_of(local_0));
    const Ptr<Object_089C4FD4> first = local_0;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A14418_manager> manager = func_089C4FD4(game, first);
    manager->shutdown_flag = 1u;
    func_08B1C47C(game);
    set_value_locked(game, address_of(self->f18), 0u);
    set_flag_under_lock(game, address_of(self->f18));
    wait_if_flag_set(game, address_of(self->f18));
    call_pointer(game, manager->method_table->f128, {manager});
    const u32 second = local_0;
    if (second == 0u) gt_core_null_object_check(game);
    rebuild_name_members_2(game, second);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A14564u, mMenuGameObjectManager_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A14564_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mMenuGameObjectManager_holder_class(game);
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

GT_FUNCTION(0x08A14610u, mMenuGameObjectManager_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A2A218(game, out, &g_empty_holder);  // a holder that holds nothing
    mMenuGameObjectManager_take_or_empty(game, out, source);
}

// --- 0x08A146EC: MMenuGameObjectManager::finalize (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A146ECu, MMenuGameObjectManager_finalize, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMenuGameObjectManager_holder_from(game, address_of(holder), source);
                                    const Ptr<Object_08A14418> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    shut_down_worker_thread(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

GT_FUNCTION(0x08A14738u, mMenuGameObjectManager_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A2A218(game, self, &g_empty_holder);
    }
    return mMenuGameObjectManager_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A14940u, create_menu_object_manager_holder, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    create_menu_object_manager(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Task loop: while a request is pending, formats its name, opens it through the factory object and lets the
// object register and run the result; loops until the done flag at +0x10C is set.
GT_FUNCTION(0x08A14B14u, run_project_load_loop, Word, (Game &game, Ptr<Object_08A14B14> self)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_089C9F24_1, local_10, 0x10u);
    GT_LOCAL(u8, local_14, 0x14u);
    get_shared_manager_singleton(game, address_of(local_C));
    Ptr<Object_089C4FD4> context = local_C;
    if (context == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089771F4> factory = func_089C4FD4(game, context);
    put8(game, self + 0x10Cu, 0u);
    do {
        wait_for_signal_locked(game, self + 0xD8u);
        if (word(game, self + 0x108u) != 0u) {
            call_slot(game, factory, 0x12Cu, {factory});
            mProject_new_object(game, &local_10.object_handle);
            gt_libc_snprintf(game, address_of(local_14), 0x80u, text_08CA9B18, self + 0x10Du, self + 0x18Du, self + 0x18Du);
            context = local_C;
            if (context == 0u) gt_core_null_object_check(game);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), &local_14, frame.at(0x1u));
            const u32 opened = load_project_from_file(game, context, &local_10, address_of(local_8), 1u);
            const u32 text = local_8;
            if (text - 0xCu != &g_empty_string_sentinel) {
                const u32 left = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(left) <= 0) String_free_block(game, text - 0xCu);
            }
            if (opened != 0u) {
                Ptr<Object_08A14B14_object> object = local_10.object_handle;
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, object->method_table->f158, {object, factory});
                run_nested_event_loop(game, factory);
                object = local_10.object_handle;
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, object->method_table->f15C, {object, factory});
                context = local_C;
                if (context == 0u) gt_core_null_object_check(game);
                unload_and_remove_entry(game, context, pointer_cast<Object_089C5A28_1>(&local_10), 1u);
                func_089B395C(game, address_of(local_4), &g_empty_holder);
                gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(&local_10), local_4);
                gt_core_holder_destroy(game, &local_4);
            }
            call_pointer(game, factory->method_table->f130, {factory});
            gt_core_holder_destroy(game, &local_10.object_handle);
        }
        RecursiveLock_acquire(game, address_of(self->lock));
        put(game, self + 0x108u, 0u);
        move_pending_nodes_to_list(game, address_of(self->lock));
        RecursiveLock_release(game, address_of(self->lock));
    } while (u8_at(game, self + 0x10Cu) == 0u);
    return gt_core_holder_destroy(game, &local_C);
}

// --- 0x08A14FF0: MMenuGameObjectManager::initialize (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A14FF0u, MMenuGameObjectManager_initialize, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMenuGameObjectManager_holder_from(game, address_of(holder), source);
                                    const Ptr<Object_08A14D94> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    load_project_and_start_thread(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// 0x08A1511C
GT_FUNCTION(0x08A1511Cu, MMenuGameObjectManager_start, Void, (Game &game, u32, u32 manager, u32 count, Ptr<Object_08A1511C_3> source_pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 8u);
    const u32 element = frame.at(0x4u);
    if (static_cast<s32>(count) > 0) {
        mMenuGameObjectManager_holder_from(game, address_of(holder), manager);
        const Ptr<Object_08A142C8> owner = holder;
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A1511C_source> source = source_pointer->source;
        if (source == 0u) gt_core_null_object_check(game);
        call_pointer(game, source->method_table->fC, {element, source});
        submit_name_and_wait(game, owner, element);
        const u32 text = word(game, element);
        const u32 header = text - 0xCu;
        if (header != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
        gt_core_holder_destroy(game, &holder);
    }
}

GT_FUNCTION(0x08A155A4u, func_08A155A4, Void, (Game &game, Ptr<Object_08A15534> state)) {
    const Ptr<Object_08C16984> container = address_of(state->entry_list);
    const Ptr<Object_08C15F9C> answer = container->end - 0x10u;
    container->end = answer;
}

// Orders two 2-row blocks (first, second) in self's space; returns 1 when first comes first. mode (low byte) flips the
// key comparison and enables the midpoint offset.
GT_FUNCTION(0x08A15800u, is_ordered_before, Word, (Game &game, Ptr<Object_08A15534> self, Ptr<Object_08A15800_1> first, Ptr<Object_08A15800_1> second, u32 mode)) {
    GT_FRAME(0x70u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(Vector4, local_20, 0x20u);
    GT_LOCAL(Vector4, local_40, 0x40u);
    mode &= 0xFFu;
    float block[16];
    for (unsigned index = 0u; index < 4u; ++index) block[index] = first->f8[index];
    for (unsigned index = 0u; index < 4u; ++index) block[4u + index] = first->f18[index];
    for (unsigned index = 0u; index < 4u; ++index) block[8u + index] = second->f8[index];
    for (unsigned index = 0u; index < 4u; ++index) block[12u + index] = second->f18[index];
    const float expand = mode != 0u ? std::bit_cast<float>(0x461C4000u) : 0.0f;
    for (unsigned index = 0u; index < 16u; ++index) {
        put_float(game, frame.at(0x10u + 4u * index), index % 2u == 0u ? expand + block[index] : block[index] + 0.0f);
    }
    u32 first_tested = 0u;
    if (first->owner != self->focused_node) {
        const u32 tested = measure_distance_and_angle(game, self, frame.at(0x10u), &local_20, &local_0, &local_4);
        first_tested = tested != 0u ? 1u : 0u;
    }
    u32 second_tested = 0u;
    if (second->owner != self->focused_node) {
        const u32 tested = measure_distance_and_angle(game, self, frame.at(0x30u), &local_40, &local_8, &local_C);
        second_tested = tested != 0u ? 1u : 0u;
    }
    if (first_tested == 0u) {
        if (second_tested != 0u) return 0u;
        if (self->f11 == 0u || mode != 0u) {
            const Ptr<Object_08808D54> self_key = self->focused_node;
            const Ptr<Object_08808D54> first_word = first->owner;
            if (first_word == self_key) return 1u;
            if (self_key != second->owner) return first_word < second->owner ? 1u : 0u;
            return 0u;
        }
        return is_ordered_before(game, self, first, second, 1u);
    }
    if (second_tested == 0u) return 1u;
    const u32 first_key = first->first_key;
    const u32 second_key = second->first_key;
    if (mode == 0u) {
        if (signed_of(second_key) < signed_of(first_key)) return 1u;
        if (signed_of(first_key) < signed_of(second_key)) return 0u;
    } else {
        if (signed_of(first_key) < signed_of(second_key)) return 1u;
        if (signed_of(second_key) < signed_of(first_key)) return 0u;
    }
    float left = local_4;
    float right = local_C;
    if (left < right) return 1u;
    if (right < left) return 0u;
    left = local_0;
    right = local_8;
    if (left < right) return 1u;
    if (right < left) return 0u;
    const float first_low = float_at(game, frame.at(0x14u));
    const float self_high = self->upper_limit;
    const float self_low = self->limit;
    const float first_high = float_at(game, frame.at(0x1Cu));
    const float second_low = float_at(game, frame.at(0x34u));
    const float second_high = float_at(game, frame.at(0x3Cu));
    const float middle = (self_low + self_high) * 0.5f;
    float first_span = (first_low + first_high) * 0.5f - middle;
    if (first_span < 0.0f) first_span = -first_span;
    float second_span = (second_low + second_high) * 0.5f - middle;
    if (second_span < 0.0f) second_span = -second_span;
    if (first_span < second_span) return 1u;
    if (second_span < first_span) return 0u;
    return first->owner < second->owner ? 1u : 0u;
}

// collect_focus_entries(state, entries, node, index, x, y): collects the focus entries of a node tree for move_focus.
// Nothing (0) unless is_owner_flagged_or_unset(node). A node mWidget_get_can_focus accepts is a leaf: its offset (get_rectangle_by_mode) and two
// rectangles (get_size_by_first_factors / get_size_by_second_factors, moved by (x, y)) are clipped to the clip rectangle get_last_nonempty_box(state, &clip)
// answers (none: kept as they are); an empty clipped area falls through to the children, otherwise rotate_two_box_bounds(state, &a, &b)
// runs and the entry {node, state+0x48, a, b, index} is pushed onto `entries` (insert_record_into_vector when full); the focused node
// (state+0x34) also stores a / b at state+0x14 / +0x24. Answers 1. Other nodes (slot 0x19C and mWidget_get_visible true, a child
// count +0xF0 > 0): in mode 0 the node state+0x38 pushes its rectangle onto the vector state+0x3C (count state+0x48), and a
// clipping node (slot 0x198) pushes its rectangle with push_intersected_rectangle; each child (+0xF4, then func_08968A38) is collected at
// its offset, and the pushes are undone after (func_08A155A4, the vector's end and count). Answers whether a child answered 1.
GT_FUNCTION(0x08A15F08u, collect_focus_entries, Word, (Game &game, Ptr<Object_08A15534> state, Ptr<Object_08A15F08_1> entries, Ptr<Object_08808D54> node, u32 index, float x, float y)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const auto add_first = [](float first, float second) {
        if (std::isnan(first)) return std::bit_cast<float>(std::bit_cast<u32>(first) | 0x00400000u);
        if (std::isnan(second)) return std::bit_cast<float>(std::bit_cast<u32>(second) | 0x00400000u);
        return first + second;
    };
    if (is_owner_flagged_or_unset(game, node) == 0u) return 0u;
    bool leaf_fallthrough = false;
    if (mWidget_get_can_focus(game, node) != 0u) {
        leaf_fallthrough = true;
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(node), 0u, 0u, &local_0, &local_4);
        float right = add_first(x, local_0);
        float bottom = add_first(local_4, y);
        const u32 rect_a = frame.at(0x28u);
        const u32 rect_b = frame.at(0x38u);
        const u32 clip_area = frame.at(0x48u);
        const auto offset = [&](Ptr<Vector4> rect) {
            rect->x = add_first(rect->x, x);
            rect->y = add_first(rect->y, y);
            rect->z = add_first(x, rect->z);
            rect->w = add_first(rect->w, y);
        };
        get_size_by_first_factors(game, rect_a, node);
        offset(rect_a);
        get_size_by_second_factors(game, rect_b, node);
        offset(rect_b);
        for (u32 k = 0u; k != 0x10u; k += 4u) put_float(game, clip_area + k, 0.0f);
        bool add = true;
        if (get_last_nonempty_box(game, state, clip_area) != 0u) {
            const float cx0 = float_at(game, clip_area), cy0 = float_at(game, clip_area + 4u);
            const float cx1 = float_at(game, clip_area + 8u), cy1 = float_at(game, clip_area + 0xCu);
            float left = cx0 < x ? x : cx0;
            float top = cy0 < y ? y : cy0;
            if (cx1 < right) right = cx1;
            if (cy1 < bottom) bottom = cy1;
            if (right <= left || bottom <= top) {
                right = left;
                bottom = top;
            }
            // a rectangle clipped the same way, collapsing to its corner when empty
            const auto clip_rect = [&](Ptr<Vector4> rect) {
                float x0 = cx0 < rect->x ? float(rect->x) : cx0;
                float y0 = cy0 < rect->y ? float(rect->y) : cy0;
                float x1 = cx1 < rect->z ? cx1 : float(rect->z);
                float y1 = cy1 < rect->w ? cy1 : float(rect->w);
                if (x1 <= x0 || y1 <= y0) {
                    x1 = x0;
                    y1 = y0;
                }
                rect->x = x0;
                rect->y = y0;
                rect->z = x1;
                rect->w = y1;
            };
            clip_rect(rect_a);
            clip_rect(rect_b);
            add = 0.0f < right - left && 0.0f < bottom - top;
        }
        if (add) {
            rotate_two_box_bounds(game, address_of(state->rotation), rect_a, rect_b);
            const u32 entry = frame.at(0x58u);
            put(game, entry, node);
            put(game, entry + 4u, state->f48);
            for (u32 k = 0u; k != 0x10u; k += 4u) put(game, entry + 8u + k, word(game, rect_a + k));
            for (u32 k = 0u; k != 0x10u; k += 4u) put(game, entry + 0x18u + k, word(game, rect_b + k));
            put(game, entry + 0x28u, index);
            const Ptr<Object_08A15800_1> end = entries->end;
            if (end != entries->capacity) {
                if (end != 0u) {
                    for (u32 k = 0u; k != 0x2Cu; k += 4u) put(game, end + k, word(game, entry + k));
                }
                entries->end = entries->end + 0x2Cu;
            } else {
                insert_record_into_vector(game, entries, end, entry);
            }
            if (node == state->focused_node) {
                for (u32 k = 0u; k != 0x10u; k += 4u) put(game, state + 0x14u + k, word(game, rect_a + k));
                for (u32 k = 0u; k != 0x10u; k += 4u) put(game, state + 0x24u + k, word(game, rect_b + k));
            }
            return 1u;
        }
    }
    const auto clips = [&] { return call_virtual(game, node, 0x198u, {node}).v0 != 0u; };
    if (leaf_fallthrough) {
        if (call_virtual(game, node, 0x19Cu, {node, frame.at(0x28u)}).v0 == 0u) return 0u;
    } else if (call_virtual(game, node, 0x19Cu, {node}).v0 == 0u) {
        return 0u;
    }
    if (mWidget_get_visible(game, pointer_cast<mWidget>(node)) == 0u) return 0u;
    if (static_cast<s32>(node->child_list.f8) <= 0) return 0u;
    if (bits(state->rotation.x) == 0u) {
        if (node == state->node) {
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(node), 0u, 0u, &local_4, &local_0);
            const float right = add_first(x, local_4);
            const float bottom = add_first(local_0, y);
            GT_LOCAL(Vector4, rect, 0x18u);
            rect.x = x;
            rect.y = y;
            rect.z = right;
            rect.w = bottom;
            const Ptr<Object_08C16984> list = address_of(state->entry_list);
            const Ptr<Object_08C15F9C> end = list->end;
            if (end != list->f8) {
                if (end != 0u) {
                    end->fC = bottom;
                    end->z = right;
                    end->x[0u] = std::bit_cast<u32>(x);
                    end->y = y;
                }
                list->end = list->end + 0x10u;
            } else {
                insert_element_into_vector(game, list, end, &rect);
            }
            state->f48 += 1u;
        }
        if (clips()) {
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(node), 0u, 0u, &local_0, &local_4);
            GT_LOCAL(Vector4, rect, 8u);
            rect.x = x;
            rect.y = y;
            rect.z = add_first(x, local_0);
            rect.w = add_first(local_4, y);
            push_intersected_rectangle(game, state, &rect);
        }
    }
    u32 found = 0u;
    u32 position = 0u;
    for (Ptr<Object_08808D54> child = node->child_list.fC; child != 0u; ++position) {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(child), &local_4, 0u, 0u, 0u);
        const float child_x = add_first(local_4, x);
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(child), 0u, &local_4, 0u, 0u);
        const float child_y = add_first(local_4, y);
        if (collect_focus_entries(game, state, entries, child, position, child_x, child_y) != 0u) found = 1u;
        child = func_08968A38(game, child);
    }
    if (bits(state->rotation.x) != 0u) return found;
    if (call_virtual(game, node, 0x198u, {node, found}).v0 != 0u) func_08A155A4(game, state);
    if (node == state->node) {
        state->entry_list.end = state->entry_list.end - 0x10u;
        state->f48 -= 1u;
    }
    return found;
}

// construct_layout_cursor with other constants:
GT_FUNCTION(0x08A165A0u, construct_normalized_layout_cursor, Void, (Game &game, Ptr<Object_08A165A0> self, u32 owner, float direction_x, float direction_y)) {
    self->direction_x = direction_x;
    self->f8 = direction_y;
    self->owner = owner;
    self->f11 = 1u;
    self->fC = 0u;
    self->f10 = 0u;
    for (const u32 at : {20u, 32u, 24u, 28u, 48u, 40u, 44u, 36u, 52u, 56u, 68u, 64u}) put(game, self + at, 0u);
    const float x = self->direction_x, y = self->f8;
    self->f3C = 0u;
    const float length = std::sqrt(hot::psp_mul(x, x) + hot::psp_mul(y, y));
    self->f48 = 0u;
    if (0.0f < length) {
        self->f8 = y / length;
        self->direction_x = x / length;
    } else {
        self->f8 = 0.0f;
        self->direction_x = 1.0f;
    }
}

// A layout cursor: the owner, the direction (x, y) normalised ((1, 0) when its length is not above zero), the rest cleared, +0x11 = 1.
GT_FUNCTION(0x08A16654u, construct_layout_cursor, Void, (Game &game, Ptr<Object_08A16654> self, u32 owner, float direction_x, float direction_y)) {
    self->direction_x = direction_x;
    self->direction_y = direction_y;
    self->owner = owner;
    self->f11 = 1u;
    self->fC = 0u;
    self->f10 = 0u;
    for (const u32 at : {20u, 32u, 24u, 28u, 48u, 40u, 44u, 36u, 52u, 56u, 68u, 64u}) put(game, self + at, 0u);
    const float x = self->direction_x, y = self->direction_y;
    self->f3C = 0u;
    const float length = std::sqrt(hot::psp_mul(x, x) + hot::psp_mul(y, y));
    self->f48 = 0u;
    if (0.0f < length) {
        self->direction_y = y / length;
        self->direction_x = x / length;
    } else {
        self->direction_y = 0.0f;
        self->direction_x = 1.0f;
    }
}

GT_FUNCTION(0x08A16CF0u, func_08A16CF0, Void, (Game &game, Ptr<Object_08A16CF0> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08A16CFCu, func_08A16CFC, Void, (Game &game, Ptr<Object_08A16CFC> self)) {
    self->height = 0u;
    self->width = 0u;
}

// grow_extent_to_fit(float extent[2], x): extent grows to cover x's far corner (its position get_size_2 plus
// the size and margins get_padding gives).
GT_FUNCTION(0x08A16D08u, grow_extent_to_fit, Void, (Game &game, Ptr<Object_08A16D08> extent, Ptr<Object_08808D54> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    (void)get_size_2(game, pointer_cast<Object_08965BE0>(x), &local_0, &local_4);
    (void)get_padding(game, x, &local_8, &local_C, &local_10, &local_14);
    const auto across = static_cast<s32>(local_8 + local_C);
    const auto down = static_cast<s32>(local_10 + local_14);
    const float right = static_cast<float>(across) + local_0;
    const float bottom = static_cast<float>(down) + local_4;
    bits(local_0) = std::bit_cast<u32>(right);
    bits(local_4) = std::bit_cast<u32>(bottom);
    if (extent->right < right) extent->right = right;
    if (extent->bottom < bottom) extent->bottom = bottom;
}

// add_margins_to_size(float size[2], x): a positive size grows by x's margins (get_rectangle: left + right, top +
// bottom), floored at 0.
GT_FUNCTION(0x08A16DC0u, add_margins_to_size, Void, (Game &game, Ptr<Object_08A16DC0> size, u32 x)) {
    if (!(0.0f < size->f0) && !(0.0f < size->f4)) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)get_rectangle(game, x, address_of(local_0), address_of(local_4), address_of(local_8), frame.at(12u));
    const auto across = static_cast<s32>(local_0 + local_4);
    const auto down = static_cast<s32>(local_8 + word(game, frame.at(12u)));
    const float width = size->f0 + static_cast<float>(across);
    const float height = size->f4 + static_cast<float>(down);
    size->f0 = width;
    size->f4 = height;
    if (width < 0.0f) size->f0 = 0.0f;
    if (height < 0.0f) size->f4 = 0.0f;
}

GT_FUNCTION(0x08A16E88u, func_08A16E88, Void, (Game &game, u32, Ptr<mSBox> self, float x, float y)) {
    set_second_float_pair(game, pointer_cast<Object_08965BE0>(self), x, y);
}

// func_08865F30 with other constants:
GT_FUNCTION(0x08A16E90u, func_08A16E90, Void, (Game &game, Ptr<Object_08A16E90> self)) {
    self->fC = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
}

// func_08A16EA4 / func_08A16CFC(this): clear four / two words.
GT_FUNCTION(0x08A16EA4u, func_08A16EA4, Void, (Game &game, u32 self)) {
    for (const u32 offset : {0xCu, 0x0u, 0x4u, 0x8u}) put(game, self + offset, 0u);
}

// Lays out the rectangle of `obj` inside `self`, whose x, y, z, w are the left, right, top and bottom edges. The object gives a
// position (get_rectangle_by_mode), a size (get_size_2), four integer margins (get_padding), two fractions (get_two_optional_values) and four
// flag bytes (get_start_flags, get_end_flags). On each axis: with both flags the size fills the edges less the margins; with the
// first flag alone the free space times the fraction moves the start; without it, if there is free space, the object's own
// position is kept between the margins; otherwise it goes at the first margin. apply_allowed_bounds then gets x, y, width and height.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch
// targets and delay slots included): `if (end_flag_x != 0u) {`; `if (position < lowest_x) {`; `if (highest_x < position) position = highest_x;`;
// `if (end_flag_y != 0u) {`; `if (position < lowest_y) {`; `if (highest_y < position) position = highest_y;`
GT_FUNCTION(0x08A17104u, layout_in_rectangle, Void, (Game &game, Ptr<Vector4> self, Ptr<Object_08808D54> obj)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u8, start_flag_y_out, 1u);
    GT_LOCAL(u8, end_flag_x_out, 2u);
    GT_LOCAL(u8, end_flag_y_out, 3u);
    GT_LOCAL(float, own_x, 4u);
    GT_LOCAL(float, own_y, 8u);
    GT_LOCAL(float, own_width, 0xCu);
    GT_LOCAL(float, own_height, 0x10u);
    GT_LOCAL(u32, left_margin, 0x14u);
    GT_LOCAL(u32, right_margin, 0x18u);
    GT_LOCAL(u32, top_margin, 0x1Cu);
    GT_LOCAL(u32, bottom_margin, 0x20u);
    GT_LOCAL(float, fraction_x, 0x24u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(obj), &own_x, &own_y, 0u, 0u);
    get_size_2(game, pointer_cast<Object_08965BE0>(obj), &own_width, &own_height);
    get_padding(game, obj, &left_margin, &right_margin, &top_margin, &bottom_margin);
    const auto integer = [&](u32 offset) { return signed_of(word(game, frame.at(offset))); };
    const auto as_float = [](s32 value) { return static_cast<float>(value); };
    const s32 left = integer(0x14u), right = integer(0x18u), top = integer(0x1Cu), bottom = integer(0x20u);
    const float left_edge = self->x, right_edge = self->y, top_edge = self->z, bottom_edge = self->w;
    const float free_x = (right_edge - left_edge) - ((as_float(left) + own_width) + as_float(right));
    const float free_y = (bottom_edge - top_edge) - ((as_float(top) + own_height) + as_float(bottom));
    get_two_optional_values(game, obj, address_of(fraction_x), frame.at(0x28u));
    get_start_flags(game, obj, frame.at(0u), address_of(start_flag_y_out));
    get_end_flags(game, obj, address_of(end_flag_x_out), address_of(end_flag_y_out));
    mWidget_get_pack_side(game, obj);
    const u32 start_flag_x = u8_at(game, frame.at(0u));
    const u32 start_flag_y = start_flag_y_out;
    const u32 end_flag_x = end_flag_x_out;
    const u32 end_flag_y = end_flag_y_out;
    float x, y, width, height;
    if (start_flag_x != 0u) {
        if (end_flag_x != 0u) {
            const float start = self->x, end = self->y;
            const s32 margins = signed_of(left_margin + right_margin);
            width = (end - start) - as_float(margins);
            x = start + as_float(integer(0x14u));
        } else {
            const float shift = hot::psp_mul(free_x, fraction_x);
            x = (self->x + shift) + as_float(integer(0x14u));
            width = own_width;
        }
    } else if (0.0f < free_x) {
        float position = own_x;
        const float lowest_x = self->x + as_float(integer(0x14u));
        width = own_width;
        if (position < lowest_x) {
            position = lowest_x;
        } else {
            const float highest_x = (self->y - as_float(integer(0x18u))) - width;
            if (highest_x < position) position = highest_x;
        }
        x = position;
    } else {
        x = self->x + as_float(integer(0x14u));
        width = own_width;
    }
    if (start_flag_y != 0u) {
        if (end_flag_y != 0u) {
            const float start = self->z, end = self->w;
            const s32 margins = signed_of(top_margin + bottom_margin);
            height = (end - start) - as_float(margins);
            y = start + as_float(integer(0x1Cu));
        } else {
            const float shift = hot::psp_mul(free_y, float_at(game, frame.at(0x28u)));
            y = (self->z + shift) + as_float(integer(0x1Cu));
            height = own_height;
        }
    } else if (0.0f < free_y) {
        float position = own_y;
        const float lowest_y = self->z + as_float(integer(0x1Cu));
        height = own_height;
        if (position < lowest_y) {
            position = lowest_y;
        } else {
            const float highest_y = (self->w - as_float(integer(0x20u))) - height;
            if (highest_y < position) position = highest_y;
        }
        y = position;
    } else {
        y = self->z + as_float(integer(0x1Cu));
        height = own_height;
    }
    apply_allowed_bounds(game, self, obj, x, y, width, height);
}

// func_08A17414(self, obj, x, y, z, w): stores the four floats, then layout_in_rectangle with self and obj.
GT_FUNCTION(0x08A17414u, func_08A17414, Void, (Game &game, Ptr<Vector4> self, Ptr<Object_08808D54> obj, float x, float y, float z, float w)) {
    self->w = w;
    self->x = x;
    self->y = y;
    self->z = z;
    layout_in_rectangle(game, self, obj);
}

GT_FUNCTION(0x08A17704u, func_08A17704, Void, (Game &game)) {
    free_list_nodes_2(game, pointer_cast<Object_08C18D28>(&g_static_ring));
}

// recreate_static_singleton(...): tear_down_static_objects(...), then create_pending_singleton (tail call); forward_static_map_name_registration(...): register_static_map_entry_names(get_static_map_2(...)) (tail call).
// Neither target reads a register the first call clobbers (checked on the generated code).
GT_FUNCTION(0x08A17A0Cu, recreate_static_singleton, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        (void)tear_down_static_objects(game);
    }
    create_pending_singleton(game);
}

// func_08A17B10 with other constants:
GT_FUNCTION(0x08A17AF8u, func_08A17AF8, Void, (Game &game, Ptr<Object_08A17AF8> self, u32 value)) {
    self->f0 = value;
    self->f10 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

// Initialisers: func_08A17B10(this, x) (x, then +0x10, the byte at +0x4, +0x8, +0xC cleared),
// func_08B1FD24(this, x) (x, +0x8, +0x4 cleared), func_08926384(this, v) (+0xC cleared, v at +0x10,
// +0x4, +0x8), func_08B24D84(this, a, n) (+0xC = a + n, +0x8 = a), func_08AD5EBC(this) (two cleared words).
GT_FUNCTION(0x08A17B10u, func_08A17B10, Void, (Game &game, Ptr<Object_08A17B10> self, u32 value)) {
    self->f0 = value;
    self->f10 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x08A17B28u, func_08A17B28, Void, (Game &game, Ptr<Object_08A17B28> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08A17B30u, func_08A17B30, Void, (Game &game, Ptr<Object_08A17B30> self, u32 value)) {
    self->f0 = value;
}

// construct_bound_accumulator with other constants:
GT_FUNCTION(0x08A17B90u, func_08A17B90, Word, (Game &game, Ptr<Object_08A17B90> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        (void)func_08A17B28(game, pointer_cast<Object_08A17B28>(self), value);
    }
    const Ptr<Object_08A17B90_result> first = self->f0;
    for (const u32 offset : {0x4u, 0x8u, 0xCu}) put(game, self + offset, 0u);
    first->f10 = 0u;
    const Ptr<Object_08A17B90_result> second = self->f0;
    second->fC = 0u;
    return second;
}

// construct_bound_accumulator(this): func_08A17B28(this), clears +0x4..+0xC, then the words at +0x10 and +0xC of *this.
GT_FUNCTION(0x08A17BD0u, construct_bound_accumulator, Void, (Game &game, Ptr<Object_08A17BD0> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        (void)func_08A17B28(game, pointer_cast<Object_08A17B28>(self), value);
    }
    const Ptr<Object_08A17BD0_first> first = self->f0;
    for (const u32 offset : {0x4u, 0x8u, 0xCu}) put(game, self + offset, 0u);
    first->f10 = 0u;
    const Ptr<Object_08A17BD0_first> second = self->f0;
    second->fC = 0u;
}

GT_FUNCTION(0x08A17C80u, get_second_float_pair_oriented, Void, (Game &game, Ptr<Object_08A17C80> self, Ptr<Object_08966DA4> a, u32 b, u32 c)) {
    const Ptr<Object_08A17C80_answer> answer = self->answer;
    const u32 value = answer->second_float_pair;
    if (value != 0u) get_second_float_pair(game, a, c, b);
    else get_second_float_pair(game, a, b, c);
}

GT_FUNCTION(0x08A17CACu, get_size_oriented, Void, (Game &game, Ptr<Object_08A17CAC> self, Ptr<Object_08808D54> a, Ptr<float> b, Ptr<float> c)) {
    const Ptr<Object_08A17CAC_answer> answer = self->answer;
    const u32 value = answer->size;
    if (value != 0u) get_size_2(game, pointer_cast<Object_08965BE0>(a), c, b);
    else get_size_2(game, pointer_cast<Object_08965BE0>(a), b, c);
}

GT_FUNCTION(0x08A17D24u, get_optional_values_in_order, Void, (Game &game, Ptr<Object_08A17B38> self, Ptr<Object_08808D54> a, u32 b, u32 c)) {
    const Ptr<Object_08A17D24_answer> answer = self->answer;
    const u32 value = answer->f0;
    if (value != 0u) get_two_optional_values(game, a, c, b);
    else get_two_optional_values(game, a, b, c);
}

GT_FUNCTION(0x08A17D50u, get_start_flags_in_order, Void, (Game &game, Ptr<Object_08A17D50> self, Ptr<Object_08808D54> a, u32 b, u32 c)) {
    const Ptr<Object_08A17D50_answer> answer = self->answer;
    const u32 value = answer->start_flags;
    if (value != 0u) get_start_flags(game, a, c, b);
    else get_start_flags(game, a, b, c);
}

// add_item_to_line(layout, item): the item's size (get_size_oriented), margins (get_padding_oriented) and flags
// (get_start_flags_in_order): the width grows the line (+0x4) and the page's widest (+0x0 +0x10), the height the
// line's tallest (+0x8); a break flag counts a page line (+0x0 +0xC); the item count +0xC grows.
GT_FUNCTION(0x08A17D7Cu, add_item_to_line, Void, (Game &game, Ptr<Object_08A17D7C> self, Ptr<Object_08808D54> item)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    (void)get_size_oriented(game, pointer_cast<Object_08A17CAC>(self), item, &local_4, &local_8);
    (void)get_padding_oriented(game, pointer_cast<Object_08A17CD8>(self), item, &local_C, &local_10, &local_14, &local_18);
    (void)get_start_flags_in_order(game, pointer_cast<Object_08A17D50>(self), item, address_of(local_0), frame.at(1u));
    const float across = static_cast<float>(static_cast<s32>(local_C + local_10));
    const float down = static_cast<float>(static_cast<s32>(local_14 + local_18));
    float width = across + local_4;
    float height = down + local_8;
    local_4 = width;
    local_8 = height;
    const Ptr<Object_08A17D7C_page> page = self->page;
    if (page->current_width < width) {
        page->current_width = width;
        height = local_8;
        width = local_4;
    }
    self->width += width;
    if (self->height < height) self->height = height;
    if (local_0 != 0u) page->item_count += 1u;
    const u32 answer = self->item_count + 1u;
    self->item_count = answer;
}

// 0x08A17E90 (a0 = object, a1 / a2 / a3 = arguments): with word(word(a0)) zero the arguments go on as (a1, a2, a3), else as
// (a1, a3, a2) with a3 unchanged; both paths tail-call get_end_flags with a0 = the first argument.
GT_FUNCTION(0x08A17E90u, get_end_flags_in_order, Void, (Game &game, Ptr<Object_08A17B38> self, Ptr<Object_08808D54> second, u32 third, u32 fourth)) {
    const Ptr<Object_08A17D24_answer> table = self->answer;
    const u32 flag = table->f0;
    if (flag == 0u) {
        get_end_flags(game, second, third, fourth);
    } else {
        get_end_flags(game, second, fourth, third);
    }
}

// add_spacing_and_margins(layout): a line with content (+0x4 or +0x8 > 0) gets the spacing — (count - 1) x the
// page's gap (+0x8), plus count x its item width (+0x10) when fixed (+0x4) — and its margins
// (get_rectangle_in_order).
GT_FUNCTION(0x08A17F08u, add_spacing_and_margins, Void, (Game &game, Ptr<Object_08A17F08> self, Ptr<Object_08966DA4> owner)) {
    if (!(0.0f < self->total_length) && !(0.0f < self->f8)) return;
    const Ptr<Object_08A17F08_page> page = self->page;
    const u32 count = self->fC;
    const float gaps = static_cast<float>(static_cast<s32>((count - 1u) * page->gap_size));
    if (page->f4 != 0u)
        self->total_length = hot::psp_mul(static_cast<float>(static_cast<s32>(count)), page->item_size) + gaps;
    else
        self->total_length += gaps;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)get_rectangle_in_order(game, pointer_cast<Object_08A17EBC>(self), owner, address_of(local_0), address_of(local_4), address_of(local_8), frame.at(12u));
    const float across = static_cast<float>(static_cast<s32>(local_0 + local_4));
    const float down = static_cast<float>(static_cast<s32>(local_8 + word(game, frame.at(12u))));
    self->total_length += across;
    self->f8 += down;
}

} // namespace gt::game
