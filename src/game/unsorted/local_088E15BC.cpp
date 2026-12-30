// Functions that share the helpers of this file.
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Starts slot `index` of `object`: fills its 8-byte task record, starts it under the lock at +0xC8, launches
// 0x088DF4F8 on that record through 0x08B1A338 and drops the returned shared pointer.
GT_FUNCTION(0x088E15BCu, start_slot_task, Word, (Game &game, u32 index, Ptr<Object_088E15BC_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B1A338_2, local_8, 8u);
    const u32 lock = object + 0xC8u;
    const Ptr<Object_088E15BC_task> task = word(game, object + 0x780u) + index * 8u;
    task->f0 = index;
    task->f4 = object;
    const Ptr<Object_088E7E94> slot = object->fC0 + index * 760u;
    gt_libc_page_heap_heap_lock(game, lock);
    func_088E7F94(game, slot, slot->is_player, 0u, 0u);
    gt_libc_page_heap_heap_unlock(game, lock);
    local_8.callback = 0x088DF4F8u;
    local_8.f4 = task;
    const Ptr<Object_08B1A0B4> left = enqueue_shared_value_with_pair(game, frame.at(0u), address_of(object->f718), &local_8);
    const u32 block = word(game, frame.at(4u));
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

// Destructor-like: sets the table of `self`, runs its two base steps and ends with that of the member at +0xA0.
GT_FUNCTION(0x08939008u, func_08939008, Word, (Game &game, Ptr<Object_08938E50> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC67F8;
    free_member_buffer_2(game, self);
    free_secondary_buffer(game, self);
    frame.close();
    return Class_08CC6808_destroy(game, address_of(self->base));
}

// Destructor-like: sets the table of `self`, runs its base step and ends with that of the member at +0x14.
GT_FUNCTION(0x0893A09Cu, func_0893A09C, Word, (Game &game, Ptr<Object_08939F4C> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC6808;
    free_owned_member_then_base_destroy(game, self);
    frame.close();
    return LightMutex_delete_mutex(game, self + 0x14u);
}

// Resets `self`: releases the entries listed at +0x38 and the owner at +0x34, then moves its node to the ring at 0x08D409A4.
GT_FUNCTION(0x08AE740Cu, release_voice_group, Word, (Game &game, Ptr<Object_08AE740C> self)) {
    constexpr Ptr<Object_08AE740C> ring_head = pointer_cast<Object_08AE740C>(&g_voice_group_ring);
    GT_FRAME(0x10u);
    release_all_fade_nodes(game, address_of(self->fade_node));
    for (s32 index = 0; index < s8_at(game, self + 0x36u); ++index) {
        const Ptr<s16> slot_address = self + 0x38u + 2u * static_cast<u32>(index);
        const s32 slot = *slot_address;
        if (slot >= 0) {
            dispatch_channel_event(game, static_cast<u32>(slot), 3u, 0u, 0u);
            clear_entry_flag(game, static_cast<u32>(*slot_address));
        }
    }
    const s32 owner = s16_at(game, self + 0x34u);
    if (owner >= 0) release_record_reference(game, static_cast<u32>(owner));

    self->fC = 0u;
    const Ptr<Object_08AE740C> next = self->next;
    if (next != self) {
        next->previous = self->previous;
        const Ptr<Object_08AE740C> previous = self->previous;
        self->previous = self;
        previous->next = next;
        self->next = self;
    }
    const Ptr<Object_08AE740C> head = ring_head->next;
    self->previous = ring_head;
    head->previous = self;
    const Ptr<Object_08AE740C> tail = self->previous;
    self->next = head;
    tail->next = self;
    return tail;
}

} // namespace gt::game
