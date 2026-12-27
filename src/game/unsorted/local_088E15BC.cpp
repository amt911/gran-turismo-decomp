// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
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
GT_FUNCTION(0x088E15BCu, func_088E15BC, Word, (Game &game, u32 index, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 lock = object + 0xC8u;
    const u32 task = word(game, object + 0x780u) + index * 8u;
    put(game, task, index);
    put(game, task + 4u, object);
    const u32 slot = word(game, object + 0xC0u) + index * 760u;
    gt_libc_page_heap_heap_lock(game, lock);
    func_088E7F94(game, slot, word(game, slot + 0x1Cu), 0u, 0u);
    gt_libc_page_heap_heap_unlock(game, lock);
    put(game, frame.at(8u), 0x088DF4F8u);
    put(game, frame.at(0xCu), task);
    const u32 left = func_08B1A338(game, frame.at(0u), object + 0x718u, frame.at(8u));
    const u32 block = word(game, frame.at(4u));
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

// Destructor-like: sets the table of `self`, runs its two base steps and ends with that of the member at +0xA0.
GT_FUNCTION(0x08939008u, func_08939008, Word, (Game &game, Ptr<Object_08938E50> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CC67F8u;
    func_08938F18(game, self);
    func_08938F50(game, self);
    frame.close();
    return func_0893A068(game, address_of(self->fA0));
}

// Destructor-like: sets the table of `self`, runs its base step and ends with that of the member at +0x14.
GT_FUNCTION(0x0893A09Cu, func_0893A09C, Word, (Game &game, Ptr<Object_08939F4C> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CC6808u;
    func_08939FEC(game, self);
    frame.close();
    return func_08B28DC4(game, self + 0x14u);
}

// Resets `self`: releases the entries listed at +0x38 and the owner at +0x34, then moves its node to the ring at 0x08D409A4.
GT_FUNCTION(0x08AE740Cu, func_08AE740C, Word, (Game &game, u32 self)) {
    constexpr u32 ring_head = 0x08D409A4u;
    Frame frame(game, 0x10u);
    func_08AE6E4C(game, self + 0x14u);
    for (s32 index = 0; index < s8_at(game, self + 0x36u); ++index) {
        const u32 slot_address = self + 0x38u + 2u * static_cast<u32>(index);
        const s32 slot = s16_at(game, slot_address);
        if (slot >= 0) {
            func_08AEF874(game, static_cast<u32>(slot), 3u, 0u, 0u);
            func_08AEF1A8(game, static_cast<u32>(s16_at(game, slot_address)));
        }
    }
    const s32 owner = s16_at(game, self + 0x34u);
    if (owner >= 0) func_08ADC230(game, static_cast<u32>(owner));

    put(game, self + 0xCu, 0u);
    const u32 next = word(game, self);
    if (next != self) {
        put(game, next + 4u, word(game, self + 4u));
        const u32 previous = word(game, self + 4u);
        put(game, self + 4u, self);
        put(game, previous, next);
        put(game, self, self);
    }
    const u32 head = word(game, ring_head);
    put(game, self + 4u, ring_head);
    put(game, head + 4u, self);
    const u32 tail = word(game, self + 4u);
    put(game, self, head);
    put(game, tail, self);
    return tail;
}

} // namespace gt::game
