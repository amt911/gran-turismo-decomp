// Structured rewrites of functions from 088DB3CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets entry a1's two row words (at a0 + a1 * 8) and lets 0x088E7F14 claim something for its car; if the claim is not -1 and the
// second count of a0 is below the first, the claim's flag byte is set to -1, then 0x088E7EBC runs on the car with -1.
GT_FUNCTION(0x088DB3CCu, release_slot_entry, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    Ptr<Object_088E7E94> car = 0u;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_088D9B9C_table> cars = self->slot_table;
        self->entry_slots[index].f4 = 0u;
        car = address_of(cars->entries[index]);
        self->entry_slots[index].f0 = 0u;
        const u32 claim = func_088E7F14(game, car);
        if (claim == 0xFFFFFFFFu) return;
        const s32 first = signed_of(func_088D9F80(game, self));
        const s32 second = signed_of(func_088DAA8C(game, self));
        if (second < first) {
            const Ptr<Object_088DB3CC_flags> flags = claim + word(game, self + 0x130u);
            flags->f50 = 0xFFFFFFFFu;
        }
    }
    set_mirrored_index(game, car, 0xFFFFFFFFu);
}

// Hands driver a0 (its first byte is the car index) over to owner a2: sets the car up from the parameters at a1 and records them in
// the driver's slot under the owner's lock. With no driver or index -1 it goes to the owner's callback at +0x118 instead.
GT_FUNCTION(0x088DB990u, assign_car_to_driver, Word, (Game &game, Ptr<Object_088DB990> driver, Ptr<Object_088DB990_1> params, Ptr<Object_088DB990_2> owner)) {
    if (driver == 0u) {
        return call_address(game, owner->f118, {0xFFFFFFFFu, params, owner}).v0;
    }
    const s32 index = driver->driver_index;
    const u32 car_offset = static_cast<u32>(index) * 760u;
    if (index == -1) {
        return call_address(game, owner->f118, {0xFFFFFFFFu, params, static_cast<u32>(index)}).v0;
    }
    Ptr<Object_088E7E94> car = 0u;
    {
        GT_FRAME(0x20u);
        const u32 lock = owner + 0xC8u;
        const s32 index = driver->driver_index;
        const u32 car_offset = static_cast<u32>(index) * 760u;
        if (index == -1) {
            frame.close();
            return call_address(game, owner->f118, {0xFFFFFFFFu, params, static_cast<u32>(index)}).v0;
        }
        const u32 cars = owner->car_array;
        const u32 field_C = params->fC;
        const u32 field_8 = params->f8;
        car = cars + car_offset;
        func_088E7E94(game, car, field_8, field_C);
        func_088E7F94(game, car, params->f0, driver, params->f14);
        const s32 slot_index = driver->driver_index;
        const Ptr<Object_088DB990_slot> slot = owner->f77C + static_cast<u32>(slot_index) * 56u;
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 car_index = static_cast<u32>(driver->driver_index);
        slot->f20 = car_index;
        slot->car_record = owner->car_array + car_index * 760u;
        slot->f24 = owner->f118;
        const u32 value_0 = params->f0;
        const u32 value_4 = params->f4;
        const u32 value_8 = params->f8;
        const u32 value_18 = params->f18;
        const u32 value_C = params->fC;
        const u32 value_10 = params->f10;
        const u32 value_14 = params->f14;
        slot->f0 = value_0;
        slot->f4 = value_4;
        slot->f8 = value_8;
        slot->owner = owner;
        slot->fC = value_C;
        slot->f10 = value_10;
        slot->f14 = value_14;
        slot->f18 = value_18;
        slot->f30 = 0xFFFFFFFFu;
        slot->f34 = 0xFFFFFFFFu;
        slot->f2C = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    return set_owner(game, car, 0u);
}

// Moves entry a1 of the byte table at a0 to place a2: unless it is there already, entry a3 (-1: a1 itself) takes over its
// occupant byte at +0x54, swapping with the previous occupant, and a2 is stored at +0x58.
GT_FUNCTION(0x088DC180u, move_entry_to_place, Void, (Game &game, Ptr<Object_088DC180> table, u32 index, u32 place, u32 entry)) {
    const Ptr<Object_088DC180_row> row = index + table;
    const s32 current = row->current;
    if (entry == 0xFFFFFFFFu) entry = index;
    if (static_cast<u32>(current) == place) return;
    const s32 occupant = row->occupant;
    if (entry != static_cast<u32>(occupant)) {
        const Ptr<Object_088DC180_other> other = static_cast<u32>(occupant) + table;
        other->occupant = static_cast<u32>(occupant);
        other->f58 = 0u;
        row->occupant = entry;
    }
    row->current = place;
}

// Asks 0x088DC858 about entry a0 of object a1; when it answers nonzero, 0x088E4DFC fills stack buffers from the object's +0x640
// and 0x088D2594 passes them to its +0x618. Marks byte +0x28 of the object.
GT_FUNCTION(0x088DCF58u, init_entries_from_best_record, Word, (Game &game, u32 index, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_088E4DFC_2, local_8, 8u);
    GT_LOCAL(Object_088D2594_2, local_10, 0x10u);
    const u32 wanted = get_entry_control_type(game, self, index);
    if (wanted != 0u) {
        const Ptr<Object_088DE24C_2> source = self->race_session.channel.node.f4;
        const Ptr<Object_088D1858_2> target = pointer_cast<Object_088D1858_2>(self->race_session.channel.head);
        copy_best_record(game, source, &local_0, &local_8, &local_4, &local_10.f0[0]);
        init_entry_table_2(game, target, local_8.low, &local_10);
    }
    put8(game, self + 0x28u, 1u);
    return 1u;
}

// Runs 0x088DD144 on every entry of race a0 (kind from 0x088D636C, visible unless its car says otherwise), then goes to
// 0x088E96F4.
GT_FUNCTION(0x088DD7D8u, set_up_all_race_entries, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    u32 index = 0u;
    {
        GT_FRAME(0x20u);
        for (; signed_of(index) < signed_of(func_088D9F80(game, self)); ++index) {
            const u32 kind = get_race_entry_kind(game, address_of(self->course_codes[0u]), index);
            const u32 hidden = is_effective_flag_set(game, address_of(self->slot_table->entries[index]));
            set_up_race_entry(game, self, index, kind, hidden, 0u);
        }
          // the failed `index < count` test
    }
    reset_entry_order(game, self);
}

// Takes the next free car of race a0, searching round from the slot at +0xC4: returns its index, or -1 when every one is refused.
GT_FUNCTION(0x088DE5F4u, claim_next_free_car, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    acquire_lock_and_set_object(game, self, 1u, 0u);
    const s32 count = signed_of(func_088D9F80(game, self));
    u32 found = 0xFFFFFFFFu;
    if (count > 0) {
        for (s32 step = 0; step != count;) {
            const u32 cursor = self->slot_cursor;
            const Ptr<Object_088D9B9C_table> cars = self->slot_table;
            const s32 slot = signed_of(static_cast<u32>(step) + cursor) % count;
            ++step;
            const Ptr<Object_088E7E94> car = address_of(cars->entries[slot]);
            if (has_state_other_than_three(game, car) != 0u) continue;
            const Ptr<Object_088DE24C_2> source = self->race_session.channel.node.f4;
            if (source != 0u && has_entry_at_index(game, source, static_cast<u32>(slot)) != 0u) continue;
            set_owner(game, car, 0u);
            enter_state_three(game, car);
            self->slot_cursor = static_cast<u32>((slot + 1) % count);
            found = static_cast<u32>(slot);
            break;
        }
    }
    stop_race_session_and_unlock(game, self, 0u, 0u);
    return found;
}

// Restarts race a0: every car with byte +0x2B4 set that 0x088E85E8 accepts gets the race's 64-bit value at +0x90 converted into
// +0x2D0, then the attached objects are told and bytes +0x21 and +0x1E cleared.
GT_FUNCTION(0x088DE740u, stop_race_and_stamp_times, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    schedule_delayed_deadline(game, self, 0u, 0u, 0xFFFFFFFFu);
    u32 offset = 0u;
    for (s32 index = 0; index < signed_of(func_088D9F80(game, self)); ++index) {
        const Ptr<Object_088E7E94> car = offset + self->slot_table;
        acquire_lock_and_set_object(game, self, 1u, 0u);
        const u32 pending = car->pending_flag;
        offset += 0x2F8u;
        if (pending != 0u && is_effective_flag_set(game, car) != 0u) {
            car->f2C8 = 1u;
            const u32 low = self->timestamp_low;
            const u32 high = self->timestamp_high;
            const u64 time = func_088D9C24(game, self, 0u, low, high);
            car->timestamp_low = static_cast<u32>(time);
            car->timestamp_high = static_cast<u32>(time >> 32);
            car->pending_flag = 0u;
        }
        stop_race_session_and_unlock(game, self, 0u, 0u);
    }
      // the failed `index < count` test
    const Ptr<Object_088DC48C_holder> held = self->holder;
    if (held != 0u) func_088E7690(game);
    set_state_byte(game, self, 3u);
    const Ptr<Object_08891080_2> view = word(game, self + 0x148u);
    call_virtual(game, view, 0x6Cu, {view});
    const Ptr<Object_08865F04_2> board = word(game, self + 0x14Cu);
    if (board != 0u) call_virtual(game, board, 0x18u, {board});
    put8(game, self + 0x21u, 0u);
    put8(game, self + 0x1Eu, 0u);
}

} // namespace gt::game
