// Functions from 088E0000 on, in address order.
#include "gt/globals/08CE9.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x088E06E8(self): does nothing unless func_088DAA84(self), the object at self+0x130 has +0x40 and +0x44 zero
// and the 16-byte span from self+0x65C to self+0x660 is not below func_088DAA8C(self); then two passes
// over the slots of self+0xC0 (stride 0x2F8), the second on the slots with 1 at +4.
GT_FUNCTION(0x088E06E8u, update_race_slot_entries, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (func_088DAA84(game, self) == 0u) {
        return;
    }
    const Ptr<Object_088DC180> table = word(game, self + 0x130u);
    if ((table->delayed_deadline_low | table->delayed_deadline_high) != 0u) {
        return;
    }
    const s32 span = (static_cast<s32>(word(game, self + 0x660u)) - static_cast<s32>(word(game, self + 0x65Cu))) >> 4;
    const s32 count = static_cast<s32>(func_088DAA8C(game, self));
    if (span < count) {
        return;
    }

    // Pass 1: while index < func_088D9F80(self), call get_known_value_pair on each slot (out words at sp+0, sp+4).
    const Ptr<Object_088DE24C_2> listener = self->race_session.channel.node.f4;
    bool run_first = true;
    if (listener != 0u) {
        run_first = is_match_confirmed(game, pointer_cast<u32>(listener)) != 0u;
    }
    u32 offset = 0u;
    s32 index = 0;
    if (run_first) {
        for (;;) {
            const s32 n = static_cast<s32>(func_088D9F80(game, self));
            if (!(index < n)) {
                break;
            }
            const Ptr<Object_088D9B9C_table> base = self->slot_table;
            const u32 flag = get_known_value_pair(game, base + offset, &local_0, &local_4);
            offset += 0x2F8u;
            const s32 slot = index;
            index += 1;
            if (flag != 0u) {
                move_entry_to_place(game, word(game, self + 0x130u), static_cast<u32>(slot), local_0, local_4);
            }
        }
    }

    // Pass 2: per slot (slot = slot index, entry = byte offset of the slot), while slot < func_088D9F80(self).
    u32 slot = 0u;
    u32 entry = 0u;
    for (;; slot += 1u, entry += 0x2F8u) {
        const s32 n = static_cast<s32>(func_088D9F80(game, self));
        if (!(static_cast<s32>(slot) < n)) {
            return;
        }
        const Ptr<Object_088E7E94> e = self->slot_table + entry;
        if (e->entry_type != 1u) {
            continue;
        }
        const Ptr<Object_088DC180> current_table = word(game, self + 0x130u);
        const u32 value58 = static_cast<u32>(current_table->f58[slot]);
        const u32 other_slot = static_cast<u32>(current_table->other_slots[slot]);
        if (is_effective_flag_set(game, e) == 0u) {
            continue;
        }
        if (set_value_pair(game, e, value58, other_slot) == 0u) {
            continue;
        }
        const Ptr<Object_088E06E8_fp> previous = get_selected_slot_object(game, word(game, self + 0x14Cu), slot);
        func_088F8A84(game, word(game, self + 0x14Cu), slot, value58);
        const Ptr<Object_088E06E8_s7> next = get_selected_slot_object(game, word(game, self + 0x14Cu), slot);

        // Virtual call on the object at self+0x148, with the entry picked by other_slot (stride 0x2F8).
        const Ptr<Object_088E7E94> other = address_of(self->slot_table->entries[other_slot]);
        const Ptr<Object_08891080_2> target = word(game, self + 0x148u);
        const Ptr<Object_0887B1F4_table_v2> target_table = target->method_table;
        const u32 method = target_table->method;
        const u32 other_flag = (other->is_player == 1u) ? 1u : 0u;
        const u32 other_f2C = other->f2C;
        call_address(game, method, {target, slot, other_flag, next, other_slot, other_f2C});

        if (next != 0u) {
            const u32 state = get_effective_mode(game, e);
            const Ptr<Object_088E06E8_vt7> next_table = next->f0;
            if (state - 4u < 2u) {
                call_address(game, next_table->f10, {next, 1u});
                call_pointer(game, next->f0->f1C, {next, 1u});
            } else {
                const u32 previous_flag = static_cast<u32>(previous->f9);
                call_address(game, next_table->f10, {next, previous_flag});
                call_pointer(game, next->f0->f1C, {next, 0u});
            }
            next->fC = static_cast<u8>(1u);
            next->fB = static_cast<u8>(0u);
        }

        const Ptr<Object_0888B208> observer = word(game, self + 0x134u);
        if (observer != 0u) {
            const Ptr<Object_088DB0AC_table> observer_table = observer->method_table;
            call_address(game, observer_table->observer_callback, {observer, slot, value58, other_slot});
        }
    }
}

// 0x088E0CB8 (race): the race's shut-down. func_088DA0BC says it is not over yet (or +0x5C1 is clear) and the clock
// get_time_milliseconds is still inside the race's window at (+0x130)+0x28 / +0x2C: the late-finish tally goes up and that
// count is the answer. Otherwise: +0x5D0 released, the clock stored at +0xB8 / +0xBC, +0x2C set to -1 and the flags
// +0x45 / +0x50 / +0x26 / +0x1F / +0x5B9 cleared, the world +0x148, camera +0x14C, warner +0x134 and sound +0x154
// shut down, the observer +0x5C8 and viewer +0x630 told (their slots), the mixer +0x5CC closed, one byte per car
// (+0x78..) from RaceParameter_delay_start_second, then the session +0x640 is fed its results (func_088E4360 with codes 0xD, 0x12, 0x14,
// 0x16, 0xC, 0x4F and the deadline minus now as 64 bits through 0x4E) and finishes; +0x24 becomes 1 and +0x27 the
// "not in state 2" flag. Last the race's counters at (+0x130)+0x30..0x34 / +0x13 / +0xF are cleared, (+0x130)+0x14 is
// bumped, and +0x5C1 / +0x23 / +0x22 are cleared; the answer is that bumped counter.
GT_FUNCTION(0x088E0CB8u, reset_and_set_up_race, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    constexpr u32 kLateFinishes = &g_late_finishes;
    const Ptr<Object_08861CB0_1> body = address_of(self->course_codes[0u]);  // s2: the object every func_088D4C.. / func_088D6.. call gets
    GT_FRAME(0x20u);

    if (func_088DA0BC(game, self) != 0u) return;  // v0 = its answer
    if (self->race_finished != 0u) {
        if (func_088DA0B4(game) == 0u) {
            return;
        }
    }

    Ptr<Object_088DC180> table = word(game, self + 0x130u);
    if ((table->f28 | table->f2C) != 0u) {
        const u64 now = get_time_milliseconds(game, self);
        table = word(game, self + 0x130u);
        const u32 due_hi = table->f2C;
        bool early = static_cast<u32>(now >> 32) < due_hi;  // sltu a1, v1
        if (!early && static_cast<u32>(now >> 32) == due_hi) early = static_cast<u32>(now) < table->f28;
        if (early) {
            const u32 late = word(game, kLateFinishes) + 1u;
            put(game, kLateFinishes, late);
            return;
        }
    }

    notify_flagged_slots(game, self);
    release_all_entries_locked(game, self);
    reset_fully_free_tables(game, self->list_table);
    put(game, kLateFinishes, 0u);
    const Ptr<Object_088D1858_2> timing = pointer_cast<Object_088D1858_2>(self->race_session.channel.head);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    reset_entries_and_buttons(game, timing);

    const u64 clock = get_time_milliseconds(game, self);
    self->frame_time_low = static_cast<u32>(clock);
    self->frame_time_high = static_cast<u32>(clock >> 32);
    self->slot_mask[0u].bitmask[0u] = 0xFFFFFFFFu;
    put8(game, self + 0x45u, 0u);
    put8(game, self + 0x50u, 0u);
    put8(game, self + 0x26u, 0u);  // the delay slot of the next call
    set_state_byte(game, self, 0u);

    put8(game, self + 0x1Fu, 0u);
    self->race_blocked = 0u;
    const u32 opened = RaceParameter_course_layout_no(game, body);
    func_088FD974(game, opened);

    const Ptr<Object_08891080_2> world = word(game, self + 0x148u);
    call_virtual(game, world, 0x34u, {world});

    if (RaceParameter_race_type(game, body) == 2u) {
        const Ptr<Object_088CEF14_4> context = word(game, self + 0x14u);
        const u32 entry = RaceParameter_course_layout_no(game, body);
        update_race_table_result(game, context, entry);
        const Ptr<Object_0888E77C_2> observer = self->observer;
        if (observer != 0u) {
            const u32 slot = observer->method_table->f34;
            const u32 a = get_inner_first_word(game, word(game, self + 0x14u));
            const u32 b = get_inner_second_word(game, word(game, self + 0x14u));
            call_address(game, slot, {observer, a, b});
        }
        const Ptr<Object_088FD9AC> progress = func_088DA4B0(game, self);
        if (static_cast<s32>(get_current_entry_byte(game, progress)) > 0) {
            if (RaceParameter_endless(game, body) == 0u) (void)RaceParameter_set_start_type(game, body, 9u);
        }
    }

    const Ptr<Object_088CEA34> session = pointer_cast<Object_088CEA34>(self->race_session.channel.owner_thread);
    if (session != 0u) {
        func_088CEF38(game, session, 0u);
        const u32 value = RaceParameter_endless(game, body);
        func_088CEF50(game, pointer_cast<Object_088CEA34>(self->race_session.channel.owner_thread), value);
        func_088CEF58(game, pointer_cast<Object_088CEA34>(self->race_session.channel.owner_thread), value);
        if (func_088CEF48(game, pointer_cast<Object_088CEA34>(self->race_session.channel.owner_thread)) != 0u) {
            const u32 stream = get_forwarded_static_instance(game);
            func_088C97A4(game, stream, 0u, 0u);
        } else {
            const u32 stream = get_forwarded_static_instance(game);
            func_088C97A4(game, stream, 0u, 1u);
        }
        reset_car_driver_parameter_state(game, pointer_cast<Object_088CEA34>(self->race_session.channel.owner_thread));
    } else {
        const u32 stream = get_forwarded_static_instance(game);
        func_088C97A4(game, stream, 0u, 0u);
    }

    const Ptr<Object_08865F04_2> camera = word(game, self + 0x14Cu);
    call_virtual(game, camera, 0x30u, {camera});
    const Ptr<Object_0888B208> warner = word(game, self + 0x134u);
    if (warner != 0u) (void)call_virtual(game, warner, 0x2Cu, {warner});

    add_items_from_list_records(game, self);
    const Ptr<Object_08891080_2> world2 = word(game, self + 0x148u);
    const u32 world2_slot = world2->method_table->f54;
    const u32 paused = RaceParameter_disable_collision(game, body);
    call_address(game, world2_slot, {world2, (paused ^ 1u) & 0xFFu});

    if (RaceParameter_start_type(game, body) == 7u) {
        const Ptr<Object_08891080_2> first = word(game, self + 0x148u);
        call_virtual(game, first, 0x54u, {first, 0u});
        const Ptr<Object_08891080_2> second = word(game, self + 0x148u);
        call_virtual(game, second, 0x5Cu, {second, 0u});
    }

    // One byte per car from RaceParameter_delay_start_second(body, i) at +0x78 + i; the count is asked again every round and the
    // pointer advances in the loop's back edge (the asm bumps it in the branch's delay slot).
    u32 byte_at = self;
    for (u32 i = 0u; static_cast<s32>(i) < static_cast<s32>(func_088D9F80(game, self)); ++i) {
        ++byte_at;
        const u32 value = RaceParameter_delay_start_second(game, body, i);
        put8(game, byte_at + 0x77u, value);
    }

    set_up_all_race_entries(game, self);
    const Ptr<Object_08865F04_2> camera2 = word(game, self + 0x14Cu);
    call_virtual(game, camera2, 0x10u, {camera2});
    const Ptr<Object_088F4A38> sound = word(game, self + 0x154u);
    if (sound != 0u) (void)func_088F4A90(game, sound);

    const Ptr<Object_088DB5CC_1> mixer = self->f5CC;
    if (mixer != 0u) {
        u32 value = 0u;
        u32 extra = 0u;
        if (RaceParameter_online_on(game, body) != 0u) {
            RaceParameter_penalty_condition(game, body);
            value = 1u;
            const u32 mode = func_088D4FF0(game, body);
            if (mode != 0u) value = mode;  // movn s0, v0, v0
            extra = mode;
        }
        call_virtual(game, mixer, 0x1Cu, {mixer, value, extra});
    }

    const Ptr<Object_0888B208> handler = word(game, self + 0x134u);
    if (handler != 0u) (void)call_virtual(game, handler, 0x30u, {handler, body});

    const u32 limit = u16_at(game, word(game, self + 0x130u) + 0xAu);
    if (static_cast<s32>(func_088D9F80(game, self)) < static_cast<s32>(limit)) {
        if (RaceParameter_race_type(game, body) == 0u) {
            const Ptr<Object_088DC180> target = word(game, self + 0x130u);
            target->state_records[0u].fA = func_088DAA8C(game, self);
        } else {
            put16(game, word(game, self + 0x130u) + 0xAu, 1u);
        }
    }

    if (RaceParameter_auto_start_with_session(game, body) != 0u) {
        schedule_race_start(game, self, 0xFFFFFFFFu);
        if (self->race_session.channel.node.f4 != 0u) {
            // a1 is still the -1 of the call above: the asm never reloads it.
            set_deadline_after_seconds(game, self, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu);
        } else {
            func_088DA14C(game, self);
        }
    } else {
        func_088DA14C(game, self);
    }
    set_second_busy_flag(game, self, 0u);

    put8(game, self + 0x24u, 1u);  // the delay slot of the call below
    const u32 state = RaceParameter_race_type(game, body);
    put8(game, self + 0x27u, state != 2u ? 1u : 0u);  // xori 2 + sltu
    const Ptr<Object_088E7790> viewer = pointer_cast<Object_088E7790>(self->race_session.channel.depth);
    if (viewer != 0u) (void)reset_and_configure_entries(game, viewer);

    if (self->race_session.channel.node.f4 != 0u) {
        const u32 a = RaceParameter_over_entry_max(game, body);
        func_088E4360(game, self->race_session.channel.node.f4);
        const u32 b = RaceParameter_race_type(game, body);
        func_088E4360(game, self->race_session.channel.node.f4);
        RaceParameter_disable_collision(game, body);
        func_088E4360(game, self->race_session.channel.node.f4);
        func_088DA160(game, self);
        func_088E4360(game, self->race_session.channel.node.f4);
        func_088DA168(game, self);
        func_088E4360(game, self->race_session.channel.node.f4);
        func_088E4360(game, self->race_session.channel.node.f4);

        const Ptr<Object_088DC180> deadline = word(game, self + 0x130u);
        const u32 due_hi = deadline->timeout_deadline_high;
        const u64 now = get_time_milliseconds(game, self);
        func_088E4360(game, self->race_session.channel.node.f4);

        if (is_race_unlimited(game, self) == 0u)
            send_state_to_channel(game, self->race_session.channel.node.f4, 2u);
        const u32 flag = u8_at(game, self + 0x27u) ^ 1u;
        func_088E4BBC(game, self->race_session.channel.node.f4, flag);
        func_088E4DD4(game, self->race_session.channel.node.f4, 0x088DCF58u, self);
        func_088E4DE8(game, self->race_session.channel.node.f4, 0x088DAFECu, self);
    }

    const Ptr<Object_088DC180> counters = word(game, self + 0x130u);
    counters->timeout_deadline_low = 0u;
    counters->timeout_deadline_high = 0u;
    put8(game, word(game, self + 0x130u) + 0x13u, 0u);
    put8(game, word(game, self + 0x130u) + 0xFu, 0u);
    const Ptr<Object_088DC180> table_end = word(game, self + 0x130u);
    const u32 bumped = table_end->counter + 1u;
    table_end->counter = bumped;
    self->race_finished = 0u;
    put8(game, self + 0x23u, 0u);
    put8(game, self + 0x22u, 0u);
}

// (race): per-frame pass over the race's cars (0x2F8 bytes each) that fills the 0x38-byte record of the first car that qualifies.
// race is the race object; a1 is carried only between calls whose declared parameters do not read it.
GT_FUNCTION(0x088E1808u, poll_race_car_entries, Void, (Game &game, Ptr<Object_08865F04_2> race)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_088E8394_1, local_0, 0u);
    if (is_query_true_and_both_flagged(game, race->race_session.channel.node.f4) == 0u) return;
    const s32 completed = signed_of(word(game, race + 0x660u) - word(game, race + 0x65Cu)) >> 4;
    if (completed < signed_of(func_088DAA8C(game, race))) return;
    if (race->ready_flag == 0u) set_low_flag_bits(game, race, 1u);
    race->ready_flag = 1u;
    RaceParameter_race_type(game, race + 4u);
    const u32 active = func_088D9E58(game, race);
    if (active != 0u) {
        const Ptr<Object_088DC180> session = word(game, race + 0x130u);
        set_course_code(game, address_of(race->course_codes[0u]), 0u, session->course_code_low, session->course_code_high, 0u);
    }
    const u64 now = get_time_milliseconds(game, race);
    const u32 now_low = static_cast<u32>(now);
    const u32 now_high = static_cast<u32>(now >> 32);
    for (s32 index = 0;; ++index) {
        if (!(index < signed_of(func_088D9F80(game, race)))) return;
        const u32 number = static_cast<u32>(index);
        const Ptr<Object_088E7E94> car = address_of(race->slot_table->entries[number]);
        if (race->race_session.channel.node.f4 != 0u) {
            if (func_088D9E58(game, race) != 0u && car->linked_object != 0u) {
                if (car->entry_type == 1u && is_effective_flag_set(game, car) != 0u) {
                    const u64 started_at = func_088E4860(game, race->race_session.channel.node.f4, number);
                    const u32 low = static_cast<u32>(started_at);
                    const u32 high = static_cast<u32>(started_at >> 32);
                    const bool started = signed_of(high) > 0 || (high == 0u && low != 0u);
                    if (started && (signed_of(high) < signed_of(now_high) || (high == now_high && low < now_low))) {
                        const u32 found = get_locked_byte(game, race->race_session.channel.node.f4, number);
                        const u32 value = found != 0xFFFFFFFFu ? found : 0u;
                        func_088F8A84(game, word(game, race + 0x14Cu), number, value);
                        const u32 produced = func_088E7F14(game, car);
                        set_up_race_entry_if_allowed(game, race, number, produced);
                        clear_locked_wide_entry(game, race->race_session.channel.node.f4, number);
                    }
                }
            }
        }
        const u32 state = car->is_player;
        if (state != 1u) continue;
        if (validate_qualifying_car_record(game, car, &local_0) == 0u) continue;
        const u32 kind = car->entry_type;
        if (kind != 0u) {
            if (kind == 1u && local_0.f0 == 0u) stamp_entry_end_time(game, race, number);
            continue;
        }
        if (local_0.f0 != state) continue;
        const Ptr<Object_088E1808_record> record = word(game, race + 0x77Cu) + number * 0x38u;
        const u32 previous = record->f20;
        if (previous != 0xFFFFFFFFu) return;
        record->f1C = car;
        const u32 field_118 = word(game, race + 0x118u);
        record->f30 = 0xFFFFFFFFu;
        record->f34 = 0xFFFFFFFFu;
        record->f24 = field_118;
        record->race = race;
        record->f2C = 0u;
        record->is_player = car->is_player;
        record->f4 = race->lock.channel.node.f8.count;
        record->linked_entry_id = car->linked_entry_id;
        record->linked_value = car->linked_value;
        const u32 field_2c = car->f2C;
        record->previous = previous;
        record->f14 = field_2c;
        record->f18 = car->f19;
        record->f20 = number;
        return;
    }
}

// get_record_status_flags(self, index) -> flag bits of the index-th 0x2F8-byte record r of self->+0xC0: 1 unless r->+0xC and the byte
// r->+0x10 are both set; 2 when r->+0xC is 0, r->+4 is not 1, or is_effective_flag_set(r) is 0 (asked only otherwise); 4 when a
// second is_effective_flag_set(r) is 0; 8 when the signed r->+0x1FC is below -1.
GT_FUNCTION(0x088E1ADCu, get_record_status_flags, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const Ptr<Object_088E7E94> record = address_of(self->slot_table->entries[index]);
    GT_FRAME(0x10u);
    const Ptr<Object_088A3710> linked = record->linked_object;
    u32 flags = linked != 0u && record->is_loaded != 0u ? 0u : 1u;
    if (linked == 0u || record->entry_type != 1u || is_effective_flag_set(game, record) == 0u) flags |= 2u;
    if (is_effective_flag_set(game, record) == 0u) flags |= 4u;
    if (signed_of(record->f1FC) < -1) flags |= 8u;
    return flags;
}

// is_entry_ready(this, i) -> whether entry i (760 bytes, +0xC0) is ready: with +0x1FC below -1, both bytes
// +0x14 / +0x15 set; otherwise get_record_status_flags(this, i) failing.
GT_FUNCTION(0x088E1B90u, is_entry_ready, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 i)) {
    const Ptr<Object_088E7E94> entry = address_of(self->slot_table->entries[i]);
    u32 result;
    if (static_cast<s32>(entry->f1FC) < -1) {
        result = entry->first_ready_flag != 0u && entry->second_ready_flag != 0u ? 1u : 0u;
    } else {
        GT_FRAME(0x10u);
        result = get_record_status_flags(game, self, i) == 0u ? 1u : 0u;
    }
    return result;
}

// One frame of a race under the lock race+0xF0: stores the clock, handles the session start, then (unless it only watches) runs the
// physics substeps and the cars, the frame and replay limits, and the race state. `step` (may be null): seconds at +0, substeps at +0xC.
GT_FUNCTION(0x088E1C04u, run_race_frame, Void, (Game &game, Ptr<Object_08865F04_2> race, Ptr<Object_088D9DD0_1> step)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    // The frame keeps what the original reads back: car record offset +0, context +4, stepped +8, substeps +0xC, lock +0x10.
    if (word(game, race + 0x154u) != 0u) reset_command_lists(game, word(game, race + 0x154u));
    const u64 clock = get_time_milliseconds(game, race);
    const u32 now_low = static_cast<u32>(clock);
    const u32 now_high = static_cast<u32>(clock >> 32);
    put(game, frame.at(0xCu), 1u);
    u32 delta = 0x32u;
    if (step != 0u) {
        delta = truncated_word(psp_mul(step->time_step, float_of(0x453B8000u)));
        put(game, frame.at(0xCu), step->fC);
    }
    if (race->race_session.channel.node.f4 != 0u) delta = (now_low - race->frame_time_low) * 3u;
    const Ptr<Object_08ACD7F4_1> lock = race + 0xF0u;
    put(game, frame.at(0x10u), lock);
    race->frame_time_low = now_low;
    race->frame_time_high = now_high;
    gt_libc_page_heap_heap_lock(game, lock);

    const auto session = [&] { return u32(race->race_session.channel.node.f4); };
    // True when a new session event was opened: the frame ends there.
    const auto open_event = [&] {
        if (session() == 0u || race->race_blocked != 0u) return false;
        copy_shared_state(game, session(), word(game, race + 0x130u), word(game, race + 0x30u));
        poll_race_car_entries(game, race);
        if (race->race_stopped != 0u || race->ready_flag == 0u) return false;
        const u32 opened = get_start_blocking_reason(game, race);
        race->opened_flag = opened;
        if (opened == 0u) return false;
        race->online_link_ready = 0u;
        race->race_stopped = post_type_two_event(game, session(), opened);
        const Ptr<Object_088DC180> deadline = word(game, race + 0x130u);
        const s64 due = static_cast<s64>(pair(deadline->timeout_deadline_low, deadline->timeout_deadline_high));
        if (due > 0) {
            const u64 soon = pair(now_low, now_high) + 1000u;
            if (static_cast<s64>(soon) < due) {
                deadline->timeout_deadline_low = static_cast<u32>(soon);
                deadline->timeout_deadline_high = static_cast<u32>(soon >> 32);
            }
        }
        return true;
    };
    // A replay-like mode only updates its viewers.
    const auto watch = [&] {
        u32 watching = 0u;
        if (race->race_session.channel.depth != 0u) watching = func_088E77B4(game, pointer_cast<Object_088E7790>(race->race_session.channel.depth));
        if (func_088D9CC4(game) != 0u) {
            forward_to_attached_object(game, race, step);
        } else if (watching != 0u && race->observer != 0u) {
            if (get_second_element_value(game, race->observer) == 7u) return;
            if (get_second_element_value(game, race->observer) == 6u) return;
            const Ptr<Object_0888E77C_2> view = race->observer;
            call_virtual(game, view, 0x30u, {view, race, step});
        }
        if (word(game, race + 0x14Cu) != 0u) call_unmasked_slot_objects(game, word(game, race + 0x14Cu));
    };
    // The physics substeps: each gives the world, the camera and the sound its time.
    const auto run_substeps = [&] {
        float seconds = float_of(0x3C888889u);
        if (step != 0u) seconds = step->time_step / static_cast<float>(s32_at(game, frame.at(0xCu)));
        for (s32 index = 0; index < s32_at(game, frame.at(0xCu)); ++index) {
            const s32 milliseconds = signed_of(truncated_word(psp_mul(psp_mul(seconds, static_cast<float>(index)), 1000.0f)));
            const u64 time = pair(now_low, now_high) + static_cast<u64>(static_cast<s64>(milliseconds));
            const u32 time_low = static_cast<u32>(time);
            const u32 time_high = static_cast<u32>(time >> 32);
            const Ptr<Object_08891080_2> world = word(game, race + 0x148u);
            const Ptr<Object_0887B1F4_table_v2> world_table = world->method_table;
            u32 second = call_pointer(game, world_table->run_race_frame, {world, world_table, time_low, time_high}).a1;
            const Ptr<Object_08865F04_2> camera = word(game, race + 0x14Cu);
            if (camera != 0u) second = call_virtual(game, camera, 0x24u, {camera, second, time_low, time_high, 0x088DC850u, race}).a1;
            const Ptr<Object_08891080_2> next_world = word(game, race + 0x148u);
            call_virtual(game, next_world, 0x18u, {next_world, second, time_low, time_high}, {seconds});
            if (race->list_table != 0u) {
                gt_libc_page_heap_heap_lock(game, race + 0x5E8u);
                func_08B046B8(game, race->list_table, seconds);
                gt_libc_page_heap_heap_unlock(game, race + 0x5E8u);
            }
        }
    };
    const auto next_record = [&] { local_0 = local_0 + 0xD0u; };
    const auto update_cars = [&] {
        local_0 = 0u;
        local_4 = func_088FE518(game, word(game, race + 0x14u));
        for (u32 index = 0u; signed_of(index) < signed_of(func_088D9F80(game, race)); ++index, next_record()) {
            const Ptr<Object_088E7E94> car = address_of(race->slot_table->entries[index]);
            update_shown_object_state(game, car, pointer_cast<Object_088D1858_2>(race->race_session.channel.head), local_4, race, index);
            if (car->linked_object == 0u || car->entry_type != 1u || is_effective_flag_set(game, car) == 0u) continue;
            if (car->is_player == 0u) {
                const Ptr<Object_088A3710> driver = car->linked_object;
                if (driver != 0u) {
                    const Ptr<u32> first = call_virtual(game, driver, 0x38u, {driver}).v0;
                    const Ptr<Object_088E7FA4_2> other = call_virtual(game, driver, 0x3Cu, {driver}).v0;
                    set_attached_vector(game, car, first, other);
                }
            }
            if (session() == 0u) continue;
            const Ptr<Object_08891080_2> world = word(game, race + 0x148u);
            const Ptr<Object_088E1C04_entry> entry = race->race_session.channel.node.f8.count + local_0;
            if (call_virtual(game, world, 0x78u, {world, index, entry}).v0 == 0u || word(game, race + 0x38u) != 0x384u) continue;
            for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, entry + 0x18u + offset, word(game, entry + offset));
            entry->elapsed_time = static_cast<u32>(get_elapsed_time_2(game, race));
        }
    };
    const auto update_race = [&] {
        update_race_state(game, race);
        add_if_enabled(game, pointer_cast<Object_088D1858_2>(race->race_session.channel.head), delta);
        bool substep = true;
        if (session() != 0u) {
            substep = func_088DA0BC(game, race) != 0u;
            local_8 = 0u;
        }
        if (substep) {
            run_substeps();
            local_8 = 1u;
        }
        update_cars();
        if (word(game, race + 0x14Cu) != 0u) {
            const Ptr<Object_08865F04_2> camera = word(game, race + 0x14Cu);
            call_virtual(game, camera, 0x28u, {camera, step});
        }
        if (race->f5CC != 0u) {
            const Ptr<Object_088DB5CC_1> object = race->f5CC;
            call_virtual(game, object, 0x24u, {object});
        }
        if (race->race_session.channel.owner_thread != 0u) update_car_track_progress_state(game, pointer_cast<Object_088CEA34>(race->race_session.channel.owner_thread), pointer_cast<u8>(race->race_session.channel.head));
        if (race->race_session.channel.depth != 0u) func_088E77AC(game);
        if (race->observer != 0u && local_8 != 0u) {
            if (is_busy(game, race) == 0u || u8_at(game, race + 0x44u) != 0u) {
                const Ptr<Object_0888E77C_2> view = race->observer;
                call_virtual(game, view, 0x30u, {view, race, step});
            }
        }
        if (race->holder != 0u) func_088E7698(game);
        if (func_088DA0BC(game, race) != 0u) {
            const Ptr<Object_08861CB0_1> state = address_of(race->course_codes[0u]);
            if (RaceParameter_race_type(game, state) != 0u && RaceParameter_race_type(game, state) != 4u &&
                word(game, race + 0x30u) == 2u) {
                send_newly_ready_entries(game, race);
            } else {
                update_race_events(game, race, 0u, now_low, now_high);
            }
        }
        if (u8_at(game, race + 0x24u) != 0u) {
            func_088D78D8(game, race, 0u);
            put8(game, race + 0x24u, 0u);
        }
    };

    if (!open_event()) {
        query_idle_entries(game, race);
        queue_pending_entry_tasks(game, race);
        update_car_slots(game, race);
        if (update_race_by_state(game, race) != 0u) {
            if (u8_at(game, race + 0x22u) != 0u || (word(game, race + 0x30u) == 2u && u8_at(game, race + 0x1Fu) != 0u))
                set_second_busy_flag(game, race, 0u);
            const Ptr<Object_088E7790> viewer = pointer_cast<Object_088E7790>(race->race_session.channel.depth);
            if (viewer != 0u && func_088D9CC4(game) == 0u) update_entry_switch_countdowns(game, viewer);
            if (is_busy(game, race) != 0u) {
                watch();
            } else {
                update_race();
            }
        }
    }

    // The frame counter and the replay length.
    Ptr<Object_0889867C_1> second = 0u;  // a1 at update_race_frame (not read by it): the frame limit, when no call came after it
    if (func_088DA0BC(game, race) != 0u && (is_busy(game, race) == 0u || u8_at(game, race + 0x44u) != 0u)) {
        const Ptr<Object_088C4D5C> frames = word(game, race + 0x38u) + 1u;
        put(game, race + 0x38u, frames);
        Ptr<Object_0889867C_1> limit = word(game, race + 0x3Cu);
        if (limit == 0u) {
            limit = word(game, race + 0x40u);
        } else if (word(game, race + 0x40u) != 0u && word(game, race + 0x40u) < limit) {
            limit = word(game, race + 0x40u);
        }
        second = limit;
        if (u8_at(game, race + 0x45u) == 0u && limit != 0u) {
            const u32 warning = limit - 0x3Cu;
            if (limit < frames) {
                if (word(game, race + 0x134u) != 0u) {
                    const Ptr<Object_0888B208> listener = word(game, race + 0x134u);
                    call_virtual(game, listener, 0xACu, {listener});
                }
                put8(game, race + 0x45u, 1u);
            } else if (frames == warning && word(game, race + 0x134u) != 0u) {
                const Ptr<Object_0888B208> listener = word(game, race + 0x134u);
                call_virtual(game, listener, 0xB0u, {listener});
            }
        }
        if (word(game, race + 0x4Cu) != 0u) {
            if (word(game, race + 0x14Cu) != 0u) put(game, race + 0x48u, get_least_slot_value(game, word(game, race + 0x14Cu)));
            if (word(game, race + 0x4Cu) < word(game, race + 0x48u) && u8_at(game, race + 0x50u) == 0u) {
                const Ptr<Object_0888B208> listener = word(game, race + 0x134u);
                call_virtual(game, listener, 0xB4u, {listener});
                put8(game, race + 0x50u, 1u);
                if (word(game, race + 0x14Cu) != 0u) call_unmasked_slot_objects(game, word(game, race + 0x14Cu));
            }
        }
    }
    update_race_frame(game, race, second, now_low, now_high, word(game, frame.at(0xCu)));
    if (race->online_link_ready == 0u && session() != 0u) shut_down_race_members(game, race);
    const u32 held = word(game, frame.at(0x10u));
    frame.close();
    gt_libc_page_heap_heap_unlock(game, held);
}

} // namespace gt::game
