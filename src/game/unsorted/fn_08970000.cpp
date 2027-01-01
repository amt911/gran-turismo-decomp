// Functions from 08970000 on, in address order.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFB.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Notifies a matching item through the owner, then optionally builds and attaches the flagged object.
// Arguments: self is the gate object, item is the candidate, owner is the object holding the callback slot.
GT_FUNCTION(0x089702C8u, mWidget_notify_item_and_call_handler, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08809BB0_1> item, u32 owner)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08A69B3C, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAD8, local_20, 0x20u);
    const GuestResult answer = call_virtual(game, owner, 0x118u, {owner});
    if (answer.v0 == self && item != 0u) {
        visit_tree_attachments_second(game, item, self);
    }
    if ((self->flags & 4u) == 0u || (self->state_flags & 0x20000000u) == 0u) {
        return 0u;
    }
    GT_LOCAL(u32, first, 0x14u);
    GT_LOCAL(u32, second, 0x18u);
    GT_LOCAL(Object_08A5BAD8, array, 0x1Cu);
    const u32 array_end = frame.at(0x24u);
    Holder_make_empty(game, address_of(first));
    Symbol_from_text(game, &local_10, text_08CA2B64);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), address_of(first), address_of(local_10));
    Symbol_release(game, &local_10.symbol);
    const u32 made = first;
    if (made == 0u) {
        self->state_flags &= ~0x20000000u;
        gt_core_holder_destroy(game, &first);
        return 0u;
    }
    Holder_make_empty(game, address_of(second));
    Holder_make_empty(game, address_of(array));
    Holder_make_empty(game, address_of(local_20));
    local_8 = item;
    Holder_copy_2(game, address_of(local_C), address_of(local_8));
    if (address_of(array) != address_of(local_C)) {
        gt_core_holder_reset(game, &array, local_C);
    }
    gt_core_holder_destroy(game, &local_C);
    local_0 = owner;
    Holder_copy_2(game, address_of(local_4), address_of(local_0));
    if (address_of(local_20) != address_of(local_4)) {
        gt_core_holder_reset(game, &local_20, local_4);
    }
    gt_core_holder_destroy(game, &local_4);
    const u32 object = first;
    if (object == 0u) {
        gt_core_null_object_check(game);
    }
    call_virtual(game, object, 0xCCu, {object, address_of(second), 2u, address_of(array)});
    const u32 child = second;
    if (child == 0u) {
        for (u32 cursor = array_end - 4u;; cursor -= 4u) {
            gt_core_holder_destroy(game, cursor);
            if (cursor == address_of(array)) break;
        }
        gt_core_holder_destroy(game, &second);
        gt_core_holder_destroy(game, &first);
        return 0u;
    }
    const u32 result = call_virtual(game, child, 0x3Cu, {child}).v0;
    for (u32 cursor = array_end - 4u;; cursor -= 4u) {
        gt_core_holder_destroy(game, cursor);
        if (cursor == address_of(array)) break;
    }
    gt_core_holder_destroy(game, &second);
    gt_core_holder_destroy(game, &first);
    return result;
}

GT_FUNCTION(0x08973B48u, mWatcher_the_class, Word, (Game &game)) {
    return g_watcher_class;
}

GT_FUNCTION(0x08973B54u, mWatcher_holder_class, Word, (Game &game)) {
    return mWatcher_the_class(game);
}

GT_FUNCTION(0x08973B5Cu, mWatcher_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_watcher_class = result;
    return result;
}

GT_FUNCTION(0x08973B80u, mWatcher_forget_class, Word, (Game &game)) {
    g_watcher_class = 0u;
    return ((data_watcher_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08973B8Cu, func_08973B8C, Void, (Game &game, Ptr<Object_08973B8C> self, u32 value)) {
    self->f18 = value;
}

// mWatcher_construct(this): constructor — base SlotObject_construct, vtable 0x08CBA718, the stamp +0x20 cleared, +0x14 = 1.
GT_FUNCTION(0x08973B94u, mWatcher_construct, Void, (Game &game, Ptr<mWatcher> self)) {
    {
        GT_FRAME(0x10u);
        (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mWatcher;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f14 = 1u;
    self->f18 = 0u;
}

// is_period_elapsed(this) -> 1 (and the stamp +0x20 = now) once more than the period +0x18 (in 60 Hz frames of
// 16666 us) has passed since the stamp; 1 when there is no period; else 0.
GT_FUNCTION(0x08973C2Cu, is_period_elapsed, Word, (Game &game, Ptr<Object_08973C2C> self)) {
    const u32 period = self->period;
    if (static_cast<s32>(period) <= 0) return 1u;
    GuestResult now;
    {
        GT_FRAME(0x10u);
        now = call_address(game, 0x08B2E05Cu, {});
    }
    const auto limit = static_cast<s64>(static_cast<s32>(self->period * 16666u));
    const u64 then = (static_cast<u64>(self->then_high) << 32) | self->f20;
    const auto elapsed = static_cast<s64>(((static_cast<u64>(now.v1) << 32) | now.v0) - then);
    const auto limit_high = static_cast<s32>(static_cast<u64>(limit) >> 32);
    const auto elapsed_high = static_cast<s32>(static_cast<u64>(elapsed) >> 32);
    const bool passed = limit_high < elapsed_high ||
                        (limit_high == elapsed_high && static_cast<u32>(limit) < static_cast<u32>(elapsed));
    if (!passed) return 0u;
    self->f20 = now.v0;
    self->then_high = now.v1;
    return 1u;
}

GT_FUNCTION(0x08973CC4u, func_08973CC4, Word, (Game &game, Ptr<mWatcher> self)) {
    self->f14 = 1u;
    return 1u;
}

GT_FUNCTION(0x08973CD0u, mWatcher_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_watcher_class_record, text_08CA2BAC, 0x28u, 0x08973B5Cu, 0x08974298u, 0x08973B80u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08973D2Cu, mWatcher_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08973D2C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mWatcher_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08973D98u, func_08973D98, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08973DA0u, func_08973DA0, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08973DA8u, func_08973DA8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08973DB0u, func_08973DB0, Void, (Game &game, u32 target, Ptr<u32> source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08973DB8u, func_08973DB8, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08973DC4u, func_08973DC4, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

// stamp_and_queue_pending(this): marks this pending (+0x14 = 0), stamps it (+0x20 = func_08B2E05C()) and queues it
// (queue_value) on the shared object's func_089C4FD4.
GT_FUNCTION(0x08973DD0u, stamp_and_queue_pending, Void, (Game &game, Ptr<Object_08973DD0> self)) {
    self->f14 = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)get_shared_manager_singleton(game, address_of(local_0));
    const Ptr<Object_089C4FD4> shared = local_0;
    if (shared == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_089788CC> queue = func_089C4FD4(game, shared);
    (void)gt_core_holder_destroy(game, &local_0);
    const u64 now = func_08B2E05C(game);
    self->f20 = static_cast<u32>(now);
    self->timestamp_high = static_cast<u32>(now >> 32);
    queue_value(game, queue, self);
}

GT_FUNCTION(0x08973E4Cu, mWatcher_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08973E4C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mWatcher_holder_class(game);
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

GT_FUNCTION(0x08973EF8u, mWatcher_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mWatcher_take_or_empty(game, out, source);
}

// set_watcher_holder_virtual_value(_, _, n, holder): for positive n, func_08973B8C(the object mWatcher_holder_from gives, the held
// object's virtual +0x3C).
GT_FUNCTION(0x08973F38u, set_watcher_holder_virtual_value, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08973F38_3> holder)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mWatcher_holder_from(game, &local_0, source);
    const Ptr<Object_08973B8C> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08973F38_object> object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f3C, {object}).v0;
    (void)func_08973B8C(game, target, value);
    gt_core_holder_destroy(game, &local_0);
}

// 0x08973FC4: the same shape, another assign tail.
GT_FUNCTION(0x08973FC4u, mWatcher_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mWatcher_take_or_empty(game, self, handle);
}

} // namespace gt::game
