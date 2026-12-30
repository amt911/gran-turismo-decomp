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
GT_FUNCTION(0x088E15BCu, func_088E15BC, Word, (Game &game, u32 index, Ptr<Object_088E15BC_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B1A338_2, local_8, 8u);
    const u32 lock = object + 0xC8u;
    const Ptr<Object_088E15BC_task> task = word(game, object + 0x780u) + index * 8u;
    task->f0 = index;
    task->f4 = object;
    const Ptr<Object_088E7E94> slot = object->fC0 + index * 760u;
    gt_libc_page_heap_heap_lock(game, lock);
    func_088E7F94(game, slot, slot->f1C, 0u, 0u);
    gt_libc_page_heap_heap_unlock(game, lock);
    local_8.f0 = 0x088DF4F8u;
    local_8.f4 = task;
    const Ptr<Object_08B1A0B4> left = func_08B1A338(game, frame.at(0u), address_of(object->f718), &local_8);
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
    self->f0 = methods_08CC67F8;
    func_08938F18(game, self);
    func_08938F50(game, self);
    frame.close();
    return Class_08CC6808_destroy(game, address_of(self->fA0));
}

// Destructor-like: sets the table of `self`, runs its base step and ends with that of the member at +0x14.
GT_FUNCTION(0x0893A09Cu, func_0893A09C, Word, (Game &game, Ptr<Object_08939F4C> self)) {
    GT_FRAME(0x10u);
    self->f0 = methods_08CC6808;
    func_08939FEC(game, self);
    frame.close();
    return LightMutex_delete_mutex(game, self + 0x14u);
}

// Resets `self`: releases the entries listed at +0x38 and the owner at +0x34, then moves its node to the ring at 0x08D409A4.
GT_FUNCTION(0x08AE740Cu, func_08AE740C, Word, (Game &game, Ptr<Object_08AE740C> self)) {
    constexpr Ptr<Object_08AE740C> ring_head = pointer_cast<Object_08AE740C>(&g_08D409A4);
    GT_FRAME(0x10u);
    func_08AE6E4C(game, address_of(self->f14));
    for (s32 index = 0; index < s8_at(game, self + 0x36u); ++index) {
        const Ptr<s16> slot_address = self + 0x38u + 2u * static_cast<u32>(index);
        const s32 slot = *slot_address;
        if (slot >= 0) {
            func_08AEF874(game, static_cast<u32>(slot), 3u, 0u, 0u);
            func_08AEF1A8(game, static_cast<u32>(*slot_address));
        }
    }
    const s32 owner = s16_at(game, self + 0x34u);
    if (owner >= 0) func_08ADC230(game, static_cast<u32>(owner));

    self->fC = 0u;
    const Ptr<Object_08AE740C> next = self->f0;
    if (next != self) {
        next->f4 = self->f4;
        const Ptr<Object_08AE740C> previous = self->f4;
        self->f4 = self;
        previous->f0 = next;
        self->f0 = self;
    }
    const Ptr<Object_08AE740C> head = ring_head->f0;
    self->f4 = ring_head;
    head->f4 = self;
    const Ptr<Object_08AE740C> tail = self->f4;
    self->f0 = head;
    tail->f0 = self;
    return tail;
}

} // namespace gt::game
