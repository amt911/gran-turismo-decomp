// Structured rewrites of functions from 088CD62C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CD62C {

using namespace gt::game::structured;

namespace {

// Stores the result of a flag getter into the bit field [position, position + size) of the word at +0x34.
static void set_setting_bits_037(Runtime &rt, u32 settings, u32 value, unsigned position, unsigned size) {
    put(rt, settings + 0x34u, with_bit_field(word(rt, settings + 0x34u), value, position, size));
}

} // namespace

} // namespace st_088CD62C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088CD62C;

// Refreshes an object (argument 0) whose +0x2C is not negative: handles the pending flag at +0x635, latches three values
// into +0xB50..+0xB58 under the lock and runs 0x088CB9B0 for the indices 0..0x23.
GT_FUNCTION(0x088CD62Cu, refresh_segment_edges_and_weights, Void, (Game &game, Ptr<Object_088CB9B0> object)) {
    GT_FRAME(0x10u);
    const s32 state = object->state;
    if (state < 0) return;
    const u32 pending = object->pending;
    if (pending != 0u) {
        gt_libc_page_heap_heap_lock(game, object);
        compute_all_segment_edge_points(game, object);
        object->pending = 0u;
        gt_libc_page_heap_heap_unlock(game, object);
    }
    gt_libc_page_heap_heap_lock(game, object);
    const float first = object->f610;
    const u32 latched = object->latched_value;
    object->window.high = first;
    const float second = object->f614;
    object->window.start_index = latched;
    object->window.low = second;
    gt_libc_page_heap_heap_unlock(game, object);
    for (u32 index = 0u; index != 0x24u; ++index) {
        update_ring_record_weights(game, object, index);
    }
}

// Updates the current entry (+0x70 / +0x74) of a record (argument 0) from a source (argument 1) and its race data
// (argument 2), then copies the words at +0xC0 into +0x80 for indices 0..limit (argument 4).
GT_FUNCTION(0x088D10E4u, update_current_timing_entry, Void, (Game &game, Ptr<Object_0888C228_1> record, Ptr<u8> source, Ptr<Object_08865F04_2> race, u32 key, s32 limit)) {
    GT_FRAME(0x20u);
    const u32 position = get_time_in_minute_thousandths(game, pointer_cast<Object_088D201C>(source));
    if (RaceParameter_race_type(game, race + 4u) == 1u && signed_of(record->current_lap) <= 0) {
        record->position = position;
    }
    const u32 entry = func_088D0974(game, record, position, record->position);
    record->accumulated_value = entry;
    const s32 interval = signed_of(get_big_endian_table_value(game, address_of(race->course_codes[0u]), 0u));
    const u32 mode = record->f24;
    if (mode != 1u) {
        return;
    }
    const s32 field_10 = signed_of(record->f10);
    if (field_10 <= 0 || !(static_cast<float>(interval) < 0.0f)) return;
    const u32 next = add_ticks_to_time(game, record, source, record->tick_offset);
    if (*source != 0u) {
        const u32 found = func_088D0974(game, record, next, record->position);
        const u32 previous_total = record->total_time;
        record->time = found;
        record->total_time = found + previous_total;
    }
    if (record->mode == mode && record->slot_index == 0u) {
        record_sample_and_best_delta(game, record, static_cast<u32>(limit), next);
        record->last_row_crossing_time = get_time_in_minute_thousandths(game, pointer_cast<Object_088D201C>(source));
    }
    record->position = next;
    if (is_mask_bit_set(game, pointer_cast<Object_088D1F88>(source), key) == 0u) return;
    if (is_entry_value_below_minus_one(game, race, key) != 0u) return;
    const u32 count = record->time;
    if (!(count < record->lowest_value)) {
        return;
    }
    const u32 blocked = record->f198;
    if (blocked != 0u) return;
    record->lowest_value = count;
    if (limit < 0) return;
    s32 index = 0;
    do {
        const u32 value = record->sample_values[index];
        record->previous_samples[index] = value;
        ++index;
    } while (!(limit < index));
}

// For the object 0x088DA588 finds (owner argument 0, argument 1), applies the 24-byte table entry of kind argument 2:
// runs its virtual slots for modes 0 and 2, raises the owner's byte flag when the entry asks, and clears object+0x10.
GT_FUNCTION(0x088D2E78u, apply_table_entry_to_slot, Void, (Game &game, Ptr<Object_088D2A74> self, u32 id, u32 kind)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088D2E78_object> object = get_slot_selected_object(game, self->header, id);
    const Ptr<Object_08861CB0_1> race = address_of(self->header->course_codes[0u]);
    const Ptr<Object_088D2E78_entry> entry = data_event_table + kind * 24u;
    if (object == 0u) return;
    const u32 mode = entry->mode;
    if (mode == 0u || mode == 2u) {
        call_virtual(game, object, 0x10u, {object, 0u});
        if (RaceParameter_race_type(game, race) != 3u) {
            call_virtual(game, object, 0x1Cu, {object, 0u});
        }
    }
    if (entry->f10 == 0u) {
        const Ptr<Object_08865F04_2> owner = self->header;
        put8(game, owner->race_session.channel.head, 1u);
    }
    object->f10 = 0u;
}

// Constructor-like setup of argument 0 (owner pointer argument 1, flag argument 2, argument 3): sets the byte at +0x20 and,
// when it is set, moves the float at +4 on by 3 and calls 0x088D2D10 with a stack record. Returns the object.
GT_FUNCTION(0x088D3424u, construct_floor_snapped_pose, Void, (Game &game, Ptr<Object_088D2FC8> self, Ptr<Object_088D2A74> owner, u32 flag, u32 value)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_088D2D10_1, local_0, 0u);
    clear_contact_record(game, pointer_cast<Object_088D2F9C>(self));
    const Ptr<Object_08865F04_2> head = owner->header;
    const Ptr<Object_088CEF14_4> manager = word(game, head + 0x14u);
    const Ptr<Object_088C9544_1> listener = pointer_cast<Object_088C9544_1>(head->race_session.channel.tail);
    if (flag != 0u) {
        self->pose_kind = get_second_table_pose(game, manager, value, pointer_cast<Object_088FE470_2>(self), address_of(self->second_table_pose));
    } else {
        const s32 first = signed_of(func_088FE388(game, manager));
        const s32 limit = signed_of(func_088DA160(game, owner->header));
        if (!(first < limit)) {
            self->pose_kind = get_point_pose(game, manager, value, self, address_of(self->second_table_pose));
        }
    }
    if (self->pose_kind != 0u) {
        const float moved = self->position.y + 3.0f;
        local_0.f34 = 0xFFFFFFFFu;
        local_0.f30 = 0u;
        self->position.y = moved;
        cast_down_to_course_floor(game, pointer_cast<Object_088D2D10>(listener), &local_0, address_of(self->position));
    }
}

// Sets up argument 0 from the record in argument 1: when 0x088DA4B0 finds its item, stores the item's float at +0x18, its
// value at +0x1C and the byte 1 at +0x20. Returns the object.
GT_FUNCTION(0x088D3D10u, set_pose_from_current_entry, Void, (Game &game, Ptr<Object_088D2F9C> object, Ptr<Object_088D2A74> record)) {
    GT_FRAME(0x10u);
    clear_contact_record(game, object);
    const Ptr<Object_088FD9AC> item = func_088DA4B0(game, record->header);
    if (item != 0u) {
        const float value = get_current_entry_third_float(game, item);
        object->distance = value;
        const Ptr<Object_08865F04_2> head = record->header;
        compute_view_from_track(game, pointer_cast<Object_088C9544_1>(head->race_session.channel.tail), object, address_of(object->fC), 6u, value, 0.0f);
        const u32 result = get_current_entry_byte(game, item);
        object->f20 = 1u;
        object->f1C = result;
    }
}

// Stores the 64-bit value (arguments 2 and 3) byte-swapped into the block of argument 0. With the flag (argument 4) it only
// stores; otherwise, when the value changes, it also updates the halfword at +0x1A (course max entry, or 8 for -1).
GT_FUNCTION(0x088D5ED0u, set_course_code, Void, (Game &game, Ptr<Object_08861CB0_1> object, Ptr<Object_08838DA8_1>, u32 low, u32 high, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    if (flag != 0u) {
        const Ptr<Object_088D5AA8_result> block = object->inner;
        block->course_code_low = __builtin_bswap32(low);
        block->course_code_high = __builtin_bswap32(high);
        return;
    }
    const Ptr<Object_088D5AA8_result> block = object->inner;
    const u32 old_high = __builtin_bswap32(block->course_code_high);
    const u32 old_low = __builtin_bswap32(block->course_code_low);
    if (old_low == low && old_high == high) {
        return;
    }
    block->course_code_high = __builtin_bswap32(high);
    block->course_code_low = __builtin_bswap32(low);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const Ptr<Object_088D5AA8_result> current = object->inner;
        current->course_code_flag = 0x0800u;
        return;
    }
    const u64 course = get_course_code(game, object);
    const Ptr<Object_088D5AA8_result> current = object->inner;
    const u32 entries = SpecDB_get_course_max_entry(game, static_cast<u32>(course), static_cast<u32>(course >> 32)) &
                        0xFFu;
    const u32 swapped = entries << 8;
    current->course_code_flag = swapped;
}

// When the object of argument 0 (from 0x088D9B9C) is idle (+0x1C is 0) and in state 5, moves it to state 3 under the lock
// at +0xC8. Returns 1 when it did, else 0.
GT_FUNCTION(0x088D75E0u, change_slot_mode_five_to_three, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088E7E94> object = get_slot(game, self, index);
    if (object->is_player == 0u && get_effective_mode(game, object) == 5u) {
        gt_libc_page_heap_heap_lock(game, self + 0xC8u);
        set_mode(game, object, 3u);
        gt_libc_page_heap_heap_unlock(game, self + 0xC8u);
        return 1u;
    }
    return 0u;
}

// Sets the deadline of argument 0 to now plus the time in argument 1 (negative: the course's time_to_start), and restarts
// it. Returns 0 when blocked or not ready, 1 otherwise.
GT_FUNCTION(0x088D7794u, schedule_race_start, Word, (Game &game, Ptr<Object_08865F04_2> self, s32 delay)) {
    GT_FRAME(0x20u);
    if (delay < 0) delay = signed_of(RaceParameter_time_to_start(game, self + 4u));
    if (func_088DAA84(game, self) != 0u) {
        return 0u;
    }
    if (func_088DAAC4(game, self) != 0u) {
        return 1u;
    }
    const Ptr<Object_088DE24C_2> network = self->race_session.channel.node.f4;
    if (network != 0u && is_match_confirmed_and_ready(game, network) == 0u) {
        return 0u;
    }
    const Ptr<Object_088D2A74> manager = pointer_cast<Object_088D2A74>(self->race_session.channel.first_node);
    const Ptr<Object_08861CB0_1> race = address_of(self->course_codes[0u]);
    const u32 type = RaceParameter_start_type(game, race);
    const u32 known = is_kind_in_set(game, manager, type);
    const Ptr<Object_088DE24C_2> online = self->race_session.channel.node.f4;
    if (known != 0u) delay = 0;
    if (online != 0u && !(u16_at(game, word(game, self + 0x130u) + 0xAu) < 2u)) {
        delay = signed_of(static_cast<u32>(delay) + 60000u);
    } else if (RaceParameter_start_type(game, race) != 2u) {
        clear_flag_bits_from(game, self, 1u);
    }
    const Ptr<Object_088DC180> timer = word(game, self + 0x130u);
    const u64 now = get_time_milliseconds(game, self);
    const u64 deadline = now + static_cast<u64>(static_cast<s64>(delay));
    timer->start_deadline_low = static_cast<u32>(deadline);
    timer->start_deadline_high = static_cast<u32>(deadline >> 32);
    const Ptr<Object_088DC180> current = word(game, self + 0x130u);
    current->delayed_deadline_low = 0u;
    current->delayed_deadline_high = 0u;
    put8(game, self + 0x1Du, 0u);
    set_second_busy_flag(game, self, 0u);
    return 1u;
}

// Attaches the device in argument 1 to argument 0 (+0x148): registers two callbacks on it, starts it (slot 0x84) and, when
// +0x154 is set, ends in its virtual slot 0x88 with the value 0x088F4AA0 gives for it.
GT_FUNCTION(0x088DAEB0u, attach_device, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08891080_2> device)) {
    u32 method = 0u;
    Ptr<Object_08891080_2> target = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        put(game, self + 0x148u, device);
        if (device == 0u) return;
        call_virtual(game, device, 0x1Cu, {device, 0x088E97B0u, self});
        const Ptr<Object_08891080_2> second = word(game, self + 0x148u);
        call_virtual(game, second, 0x20u, {second, 0x088E9804u, self});
        const Ptr<Object_08891080_2> third = word(game, self + 0x148u);
        call_virtual(game, third, 0x84u, {third});
        const Ptr<Object_088F4A38> pending = word(game, self + 0x154u);
        if (pending == 0u) return;
        target = word(game, self + 0x148u);
        method = target->method_table->f88;
        value = func_088F4AA0(game, pending);
    }
    call_address(game, method, {target, value});
}

} // namespace gt::game
