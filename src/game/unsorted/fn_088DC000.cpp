// Functions from 088DC000 on, in address order.
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Stores the 8-byte record a1, with its first byte set to 1, in slot slot_index and clears that byte again.
GT_FUNCTION(0x088DC128u, write_slot_record, Word, (Game &game, u32 slot_index, Ptr<u8> record, Ptr<Object_088DC128_2> owner)) {
    const u32 offset = slot_index * 8u;
    u32 bytes[8];
    for (u32 i = 0u; i < 8u; ++i) bytes[i] = record[i];
    bytes[0] = 1u;
    GT_FRAME(0x10u);
    const Ptr<u8> slot = address_of(owner->slot_buffer[offset]);
    for (u32 i = 0u; i < 8u; ++i) slot[i] = static_cast<u8>(bytes[i]);
    const Ptr<u8> table = owner->slot_buffer;
    table[offset] = 0u;
    return table;
}

// 0x088DC1B8 (a0 = this, a1 = a byte value): stores the value at this + 0x30 (unchanged when it is the same) and its low
// byte at this->0x130 + 1; when this->0x640 holds something, 0x088E649C(that, the byte at this + 0x30) finishes. v0 = the
// pointer at this + 0x130 on both paths.
GT_FUNCTION(0x088DC1B8u, set_state_byte, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08898FF8> value)) {
    const Ptr<Object_08898FF8> current = word(game, self + 0x30u);
    if (current != value) put(game, self + 0x30u, value);
    const Ptr<Object_088DC180> status = word(game, self + 0x130u);
    status->state_records[0u].f1 = value;
    const Ptr<Object_088DE24C_2> pending = self->race_session.channel.node.f4;
    if (pending != 0u) set_record_byte_on_both(game, pending, u8_at(game, self + 0x30u));
}

// 0x088DC48C (a0 = a scene/race object): refreshes the object and its two entities, then notifies the
// members at +0x148 (slot 0x68 with the entity, a0[0x18] and the second entity), +0x14C (slot 0x14) and
// +0x5CC (slot 0xC), the effect at +0x154 (func_088F4A84), runs set_state_byte(self), clear_time_entries /
// reset_button_states on a0[0x618], and lets +0x5C8 (slot 0x34) and +0x594 (func_088E7688) see the entities.
// With a0[0x640] set, clear_state_records opens it and every func_088D9F80(self) record i (get_table_record(writer, i))
// is filled: index at +0, 0xFFFF at +2, zero at +4, the block value 0x481907FF (or 0) at +8, +0x10..+0x4C
// and 0x00 at +0x50..+0x6E (16 halfwords), and a0[0x80] / a0[0x84] at +0x78 / +0x7C; without it, the
// halfword at +4 of a0[0x130] is copied to its +0xA. Then the object's flags are cleared (+0x1E = 1,
// +0xB0 = 0, +0x38..+0x44 of a0[0x130] = 0, +0xF of it = 0) and func_088D78D8(self, 1) runs, followed by
// a0[0x5BE] = 0. v0 is that last call's result.
GT_FUNCTION(0x088DC48Cu, reset_race_and_state_records, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    const u32 entity = func_088FE518(game, word(game, self + 0x14u));
    const u32 second = get_course_condition_2(game, self + 4u);
    if (self->member_table != 0u) {
        if (self->list_table != 0u) {
            release_all_entries(game, self->member_table);
            clear_all_lists(game, self->list_table);
            self->f5DC = entity;  // both stores sit before the first 0x08B03A1C call (one in its delay slot)
            self->f5E4 = entity;
            func_08B03A1C(game, self->list_table, self + 0x5D8u);
            func_08B03A1C(game, self->list_table, self + 0x5E0u);
            func_08B03A2C(game, self->list_table, 1u);
        }
    }
    {
        const Ptr<Object_08891080_2> member = word(game, self + 0x148u);
        call_pointer(game, member->method_table->f68, {member, entity, second});
    }
    if (word(game, self + 0x14Cu) != 0u) {
        const Ptr<Object_08865F04_2> member = word(game, self + 0x14Cu);
        call_pointer(game, member->replay->replay_stream.head, {member, entity, word(game, self + 0x18u), second});
    }
    if (self->f5CC != 0u) {
        const Ptr<Object_088DB5CC_1> member = self->f5CC;
        call_pointer(game, member->method_table->fC, {member, entity, word(game, self + 0x18u), second});
    }
    if (word(game, self + 0x154u) != 0u) {
        func_088F4A84(game, word(game, self + 0x154u), second);
    }
    // a1 = 3 on both paths of the +0x154 test (the delay slot sets it), and stays until the 0x5C8 block.
    set_state_byte(game, self, 3u);
    clear_time_entries(game, pointer_cast<Object_088D1858_2>(self->race_session.channel.head));
    reset_button_states(game, pointer_cast<Object_088D1858_2>(self->race_session.channel.head));
    if (self->observer != 0u) {
        const Ptr<Object_0888E77C_2> holder = self->observer;
        const u32 target = holder->method_table->f34;
        const u32 first_answer = get_inner_first_word(game, word(game, self + 0x14u));
        const u32 argument_value = get_inner_second_word(game, word(game, self + 0x14u));
        // jalr s1 with a0 = s3 (holder), a1 = s0 (the 0x088FE6A0 answer) and a2 = the 0x088FE3A4 answer.
        call_pointer(game, target, {holder, first_answer, argument_value});
    }
    if (self->holder != 0u) {
        const Ptr<Object_088DC48C_holder> holder = self->holder;
        const u32 argument_value = get_inner_first_word(game, word(game, self + 0x14u));
        func_088E7688(game);
    }
    if (self->race_session.channel.node.f4 != 0u) {
        clear_state_records(game, self->race_session.channel.node.f4, self->f5BE);
        for (u32 i = 0u; signed_of(i) < signed_of(func_088D9F80(game, self)); ++i) {
            const Ptr<Object_088E5C88_entry> record = get_table_record(game, self->race_session.channel.node.f4, i);
            const u32 value = u8_at(game, self + 0x27u) != 0u ? 0u : 0x48190000u | 0x7FFu;  // a2
            put(game, record + 8u, 0u);
            record->key = i;
            put16(game, record + 2u, 0xFFFFFFFFu);
            put8(game, record + 4u, 0u);
            put16(game, record + 0xCu, 0u);
            put16(game, record + 0xEu, 0u);
            put(game, record + 8u, value);
            put(game, record + 0x78u, self->f80);
            put(game, record + 0x7Cu, self->f84);
            for (u32 k = 0u; k < 16u; ++k) {
                // the byte at +0x27 is read again for every word
                put(game, record + 0x10u + 4u * k, u8_at(game, self + 0x27u) != 0u ? 0u : 0x48190000u | 0x7FFu);
                put16(game, record + 0x50u + 2u * k, 0u);
            }
        }
    } else {
        const Ptr<Object_088DC180> target = word(game, self + 0x130u);
        target->state_records[0u].fA = target->state_records[0u].f4;
    }
    const Ptr<Object_088DC180> target = word(game, self + 0x130u);
    put8(game, target + 0xFu, 0u);
    target->start_deadline_low = 0u;
    target->start_deadline_high = 0u;
    target->delayed_deadline_low = 0u;
    target->delayed_deadline_high = 0u;
    put8(game, self + 0x1Eu, 1u);
    self->fB0 = 0u;
    func_088D78D8(game, self, 1u);
    self->f5BE = 0u;
}

// clear_flag_bits_from(this, n): for n < 2: the bits 1, 0, ... of the byte +0xE of the object +0x130 cleared while the bit
// index stays at or above n.
GT_FUNCTION(0x088DC7C0u, clear_flag_bits_from, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 lowest_bit)) {
    const auto limit = static_cast<s32>(lowest_bit);
    if (limit >= 2) return;
    s32 bit = 1;
    do {
        const Ptr<Object_088DC180> object = word(game, self + 304u);
        const u32 value = u8_at(game, object + 14u);
        put8(game, object + 14u, value & ~(1u << (static_cast<u32>(bit) & 31u)));
        --bit;
    } while (!(bit < limit));
}

GT_FUNCTION(0x088DC850u, func_088DC850, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 kind, u32 sixth, u32 first, u32 second, Ptr<u32> pointer)) {
    return dispatch_message_by_kind(game, self, kind, sixth, first, second, pointer);
}

// get_entry_control_type(this, i) -> slot i's word at +0x1C, or 0 out of range.
GT_FUNCTION(0x088DC858u, get_entry_control_type, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    const auto i = static_cast<s32>(slot_index);
    u32 value = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        if (i < static_cast<s32>(func_088D9F80(game, self)))
            value = self->slot_table->entries[i].is_player;
    }
    return value;
}

GT_FUNCTION(0x088DC8C0u, check_entry_id_active, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 id)) {
    const Ptr<Object_088E7E94> record = address_of(self->slot_table->entries[id]);
    u32 result = 1u;
    if (record->is_player != 0u && (record->attached_vector == 0u || self->online_link_ready == 0u)) result = 0u;
    return result;
}

// get_entry_type(this, i) -> slot i's type (+4), or 3 when i is out of range.
GT_FUNCTION(0x088DC90Cu, get_entry_type, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    u32 type = 3u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        if (i < static_cast<s32>(func_088D9F80(game, self)))
            type = self->slot_table->entries[i].entry_type;
    }
    return type;
}

// get_entry_vehicle / get_entry_vehicle_2(this, i) -> slot[i]'s word at +0xC, 0 when i is out of range (two copies).
GT_FUNCTION(0x088DCD28u, get_entry_vehicle, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    const auto i = static_cast<s32>(slot_index);
    u32 value = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) value = self->slot_table->entries[i].linked_object;
    }
    return value;
}

GT_FUNCTION(0x088DCD90u, get_entry_vehicle_2, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    const auto i = static_cast<s32>(slot_index);
    u32 value = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) value = self->slot_table->entries[i].linked_object;
    }
    return value;
}

// count_entries_by_object_value(this, x) -> how many live slots (760 bytes at +0xC0, state 1) hold an object whose virtual
// +0x4C returns x.
GT_FUNCTION(0x088DCDF8u, count_entries_by_object_value, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 x)) {
    GT_FRAME(0x20u);
    u32 count = 0u;
    u32 offset = 0u;
    for (s32 i = 0; i < static_cast<s32>(func_088D9F80(game, self)); ++i, offset += 760u) {
        const Ptr<Object_088DCDF8_slot> slot = self->slot_table + offset;
        if (slot->f4 != 1u) continue;
        const Ptr<Object_088DCDF8_object> object = slot->fC;
        if (object == 0u) continue;
        if (call_pointer(game, object->vtable->f4C, {object}).v0 == x) ++count;
    }
    return count;
}

// get_entry_object_value(this, i) -> virtual +0x4C of slot i's object (760-byte slots at +0xC0), 0 without one.
GT_FUNCTION(0x088DCEACu, get_entry_object_value, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 id)) {
    const Ptr<Object_088DCEAC_object> object = pointer_cast<Object_088DCEAC_object>(self->slot_table->entries[id].linked_object);
    if (object != 0u) return call_pointer(game, object->vtable->f4C, {object}).v0;
    return 0u;
}

// is_entry_value_below_minus_one(this, i) -> whether slot i's word at +0x1FC is below -1 (when there is any slot;
// i isn't range-checked).
GT_FUNCTION(0x088DD0E4u, is_entry_value_below_minus_one, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 i)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (func_088D9F80(game, self) != 0u)
        result = static_cast<s32>(self->slot_table->entries[i].f1FC) < -1 ? 1u : 0u;
    return result;
}

// set_up_race_entry_if_allowed(self, index, value): nothing when self->+0x5B0 is set, get_entry_type(self, index, value) is not 1, or the
// byte self->+0x22 is set. Otherwise, when is_effective_flag_set accepts the index-th 0x2F8-byte record of self->+0xC0,
// self->+0x148's virtual slot 0x38 runs with index; then a tail jump to set_up_race_entry(self, index, value, 1, 1).
GT_FUNCTION(0x088DD714u, set_up_race_entry_if_allowed, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index, u32 value)) {
    const u32 answer = self->opened_flag;
    if (answer != 0u) return;
    GT_FRAME(0x10u);
    if (get_entry_type(game, self, index) != 1u) return;
    const u32 answer_2 = u8_at(game, self + 0x22u);
    if (answer_2 != 0u) return;
    if (is_effective_flag_set(game, address_of(self->slot_table->entries[index])) != 0u) {
        const Ptr<Object_08891080_2> object = word(game, self + 0x148u);
        call_virtual(game, object, 0x38u, {object, index});
    }
    frame.close();
    set_up_race_entry(game, self, index, value, 1u, 1u);
}

// Scans the 0x2F8-byte entries of the table *(self + 0xC0), reading each entry's slot +0x2E4, for the one whose byte +2 equals
// the byte at *(self + 0x130), counting down a1 matches before taking one: v0 is that entry's index, or -1 when the handle at
// self + 0x640 is absent or nothing matched.
GT_FUNCTION(0x088DD984u, find_nth_matching_entry, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 remaining)) {
    u32 index = 0xFFFFFFFFu;
    {
        GT_FRAME(0x10u);
        if (self->race_session.channel.node.f4 != 0u) {
            const u32 count = func_088D9F80(game, self);
            u32 offset = 0u;
            index = 0u;
            bool found = false;
            while (static_cast<s32>(index) < static_cast<s32>(count)) {
                const Ptr<Object_088DD984_entry> entry = word(game, self->slot_table + offset + 0x2E4u);
                offset += 0x2F8u;
                if (entry != 0u && u32(entry->f2) == u8_at(game, word(game, self + 0x130u))) {
                    const bool last = remaining == 0u;
                    remaining -= 1u;
                    if (last) {
                        found = true;
                        break;
                    }
                }
                index += 1u;
            }
            if (!found) index = 0xFFFFFFFFu;
        }
        return index;
    }
}

// Ends a race: clears the race counters and car flags, notifies the world and listeners, records results into the
// session at race+0x640 and clears a 0x400-byte frame block. race is the race object.
GT_FUNCTION(0x088DDB6Cu, finish_race, Void, (Game &game, Ptr<Object_08865F04_2> race)) {
    GT_FRAME(0x440u);
    GT_LOCAL(u8, local_0, 0u);
    const auto session = [&]() { return u32(race->race_session.channel.node.f4); };
    const auto record_session = [&](Ptr<Object_088DE24C_2> session_value, u32 key, u32 value) {
        (void)key;
        (void)value;
        func_088E4360(game, session_value);
    };
    const auto record = [&](u32 key, u32 value) { record_session(session(), key, value); };
    const Ptr<Object_088DC180> counters = word(game, race + 0x130u);
    counters->start_deadline_low = 0u;
    counters->start_deadline_high = 0u;
    put(game, word(game, race + 0x130u) + 0x40u, 0u);
    put(game, word(game, race + 0x130u) + 0x44u, 0u);
    func_088D1F60(game);
    if (race->race_session.channel.owner_thread != 0u) func_088CF0E0(game, pointer_cast<Object_088CEA34>(race->race_session.channel.owner_thread));
    if (race->race_session.channel.depth != 0u) func_088E77C0(game);
    for (u32 index = 0u; signed_of(index) < signed_of(func_088D9F80(game, race)); ++index) {
        race->entry_flags[index].f0 = 1u;
        const Ptr<Object_088E7E94> car = address_of(race->slot_table->entries[index]);
        if (car->entry_type != 1u) continue;
        const Ptr<Object_08891080_2> world = word(game, race + 0x148u);
        const u32 player = car->is_player == 1u ? 1u : 0u;
        const u32 method = world->method_table->f40;
        const u32 view = get_selected_slot_object(game, word(game, race + 0x14Cu), index);
        (void)call_pointer(game, method, {world, index, player, view});
    }
    if (session() != 0u) {
        const Ptr<Object_08861CB0_1> rules = address_of(race->course_codes[0u]);
        func_088E4360(game, session());
        record(7u, u8_at(game, word(game, race + 0x130u) + 0xFu));
        const Ptr<Object_088DE24C_2> over_entry_session = session();
        record_session(over_entry_session, 0xDu, RaceParameter_over_entry_max(game, rules));
        const Ptr<Object_088DE24C_2> race_type_session = session();
        record_session(race_type_session, 0x12u, RaceParameter_race_type(game, rules));
        const Ptr<Object_088DE24C_2> collision_session = session();
        record_session(collision_session, 0x14u, RaceParameter_disable_collision(game, rules));
        const Ptr<Object_088DE24C_2> time_session = session();
        record_session(time_session, 0x16u, func_088DA160(game, race));
        const Ptr<Object_088DE24C_2> lap_session = session();
        record_session(lap_session, 0xCu, func_088DA168(game, race));
        const Ptr<Object_088DE24C_2> best_session = session();
        record_session(best_session, 0x13u, get_id_at_position(game, race, 0u));
        const u64 total = func_088E43A8(game, session(), 0u);
        const u64 used = get_record_double_word(game, session(), 0xFFFFFFFFu);
        const u32 low = static_cast<u32>(total) - static_cast<u32>(used);
        record(0x19u, low);
        const u32 cars = func_088D9F80(game, race);
        for (u32 index = 0u; signed_of(index) < signed_of(cars); ++index) {
            if (get_entry_control_type(game, race, index) != 0u) continue;
            const Ptr<Object_088E7E94> car = address_of(race->slot_table->entries[index]);
            const Ptr<Object_088DE24C_2> car_session = session();
            record_session(car_session, 0xEu, find_position_of_id(game, race, index));
            const Ptr<Object_088DE24C_2> position_session = session();
            record_session(position_session, 0xFu, get_race_entry_kind(game, rules, index));
            record(0x10u, index);
            const Ptr<Object_088DE24C_2> slot0_session = session();
            record_session(slot0_session, 0x27u, get_entry_or_total(game, car, 0xFFFFFFFFu));
            const Ptr<Object_088DE24C_2> slot1_session = session();
            record_session(slot1_session, 0x28u, get_entry_or_total(game, car, 0u));
            const Ptr<Object_088DE24C_2> slot2_session = session();
            record_session(slot2_session, 0x29u, get_entry_or_total(game, car, 1u));
            const Ptr<Object_088DE24C_2> slot3_session = session();
            record_session(slot3_session, 0x2Au, get_entry_or_total(game, car, 2u));
            break;
        }
        const u32 chosen = find_nth_matching_entry(game, race, 0u);
        if (signed_of(chosen) >= 0) {
            const Ptr<Object_088DDA18_entry> entry = race->race_session.channel.node.f8.count + chosen * 0xD0u;
            static constexpr u32 kKeys[] = {0x1Au, 0x1Bu, 0x1Cu, 0x1Du, 0x1Eu, 0x1Fu, 0x21u, 0x22u, 0x23u, 0x24u, 0x25u, 0x26u};
            for (u32 index = 0u; index < 12u; ++index) record(kKeys[index], entry->f0[index]);
            record(0x20u, chosen);
            const Ptr<Object_08891080_2> world = word(game, race + 0x148u);
            if (call_virtual(game, world, 0x7Cu, {world, chosen, entry}).v0 != 0u) {
                record(0x2Fu, truncated_word(psp_mul(entry->time_seconds, float_of(0x447A0000u))));
                const u32 entries = func_088E444C(game, session());
                if (signed_of(entries) > 0) {
                    const s32 laps = quotient(signed_of(entry->lap_progress), signed_of(entries + 0xCu));
                    float first = 0.0f;
                    float second = 0.0f;
                    if (laps != 0) {
                        const float count = static_cast<float>(laps);
                        const s32 extra = signed_of(entry->extra_distance);
                        const float scale = float_of(0x461C4000u);
                        const s32 covered = signed_of(entry->covered_distance);
                        const s32 difference =
                            static_cast<s32>(static_cast<u32>(laps) - static_cast<u32>(covered) + static_cast<u32>(extra));
                        first = psp_mul(static_cast<float>(difference) / count, scale);
                        second = psp_mul(static_cast<float>(extra) / count, scale);
                    }
                    record(0x30u, truncated_word(first));
                    record(0x31u, truncated_word(second));
                }
                func_088E436C(game, session());
            }
        }
        if (race->opened_flag != 0u) record(0x39u, race->opened_flag);
        (void)gt_libc_memset(game, &local_0, 0u, 0x400u);
        format_session_result_strings(game, session(), address_of(local_0), 0x400u);
        if (is_race_unlimited(game, race) == 0u) send_state_to_channel(game, session(), 6u);
    }
    set_second_busy_flag(game, race, 1u);
    set_state_byte(game, race, 3u);
    put8(game, race + 0x1Fu, 0u);
    put8(game, race + 0x23u, 0u);
    race->race_finished = 1u;
    const Ptr<Object_0888B208> listener = word(game, race + 0x134u);
    if (listener != 0u) (void)call_virtual(game, listener, 0x34u, {listener});
    set_low_flag_bits(game, race, 1u);
    if (race->f5BA != 0u) put8(game, race + 0x22u, 1u);
}

// acquire_lock_and_set_object(self, wait, value) -> 1 with the lock self + 0xC8 held, or 0. While self->+0x640 is set the caller must
// pass lock_global_mutex_2(wait) (0 otherwise), and func_088E4160() runs when it cleared meanwhile. The lock is taken
// (gt_libc_page_heap_heap_lock) when wait, else tried (try_lock_mutex; on failure func_088E4160 runs again when needed and the result
// is 0). Taken with +0x640 set again after a clear: released, and retried when wait (0 otherwise). On success the byte
// +0x5B4 records whether +0x640 was set, and +0x640 = value when value is nonzero.
GT_FUNCTION(0x088DE24Cu, acquire_lock_and_set_object, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 wait_word, Ptr<Object_088DE24C_2> value)) {
    u32 result = 0u;
    const u32 wait = wait_word & 0xFFu;
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->lock);
    GT_FRAME(0x20u);
    for (;;) {
        bool busy = false;
        if (self->race_session.channel.node.f4 != 0u) {
            if (lock_global_mutex_2(game, wait) == 0u) {
                return 0u;
            }
            if (self->race_session.channel.node.f4 != 0u) busy = true;
            else func_088E4160(game);
        }
        if (wait != 0u) {
            gt_libc_page_heap_heap_lock(game, lock);
        } else if ((result = try_lock_mutex(game, lock)) == 0u) {
            if (busy) {
                func_088E4160(game);
                return 0u;
            }
            return result;
        }
        if (!busy && self->race_session.channel.node.f4 != 0u) {
            gt_libc_page_heap_heap_unlock(game, lock);
            if (wait != 0u) continue;
            return 0u;
        }
        self->lock_busy = busy ? 1u : 0u;
        if (value != 0u) self->race_session.channel.node.f4 = value;
        return 1u;
    }
}

// 0x088DE348 (a0 = object): 0x088E4AA8(*+0x640) gates a 0x088E59A0; 0x088DA168(object) > 0 returns it. Otherwise the
// vtable slot 0x70 of the object at +0x148 is asked for a value, 0x088E49D0(*+0x640, value), 0x088DE24C(object, 1, 0) and
// 0x088E57CC(*+0x640) run, and the epilogue's sp pop feeds a tail call to 0x088D9BBC(object, 1, 0).
GT_FUNCTION(0x088DE348u, shut_down_race_members, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    {
        GT_FRAME(0x10u);
        if (is_query_true_and_both_flagged(game, self->race_session.channel.node.f4) != 0u)
            stop_both_members(game, self->race_session.channel.node.f4);
        const s32 status = static_cast<s32>(func_088DA168(game, self));
        if (status > 0) {
            return;
        }
        const Ptr<Object_08891080_2> owner = word(game, self + 0x148u);
        const Ptr<Object_0887B1F4_table_v2> vtable = owner->method_table;
        const u32 slot = vtable->slot;
        const Ptr<Object_088DE24C_2> object = self->race_session.channel.node.f4;  // read in the jalr's delay slot, before the virtual call
        const u32 value = call_pointer(game, slot, {owner}).v0;
        func_088E49D0(game, object, value);
        const Ptr<Object_088DE24C_2> released = self->race_session.channel.node.f4;
        acquire_lock_and_set_object(game, self, 1u, 0u);
        shut_down_active_children(game, pointer_cast<u32>(released));
    }
    stop_race_session_and_unlock(game, self, 1u, 0u);
}

GT_FUNCTION(0x088DE6F8u, func_088DE6F8, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return claim_next_free_car(game, self);
}

// lock_and_get_entry_vehicle(self, second): acquire_lock_and_set_object(self, 1, 0), then a tail jump to get_entry_vehicle(self, second).
GT_FUNCTION(0x088DE700u, lock_and_get_entry_vehicle, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 second)) {
    GT_FRAME(0x10u);
    acquire_lock_and_set_object(game, self, 1u, 0u);
    frame.close();
    return get_entry_vehicle(game, self, second);
}

// is_online_link_ready(this) -> race_parameter::online_on(this + 4) and the byte at +0x5BC and the word at +0x640.
GT_FUNCTION(0x088DE9CCu, is_online_link_ready, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    u32 found;
    {
        GT_FRAME(0x10u);
        found = RaceParameter_online_on(game, self + 0x4u);
    }
    u32 result = 0u;
    if (found != 0u) {
        const u32 answer = self->online_link_ready;
        if (answer != 0u) {
            const Ptr<Object_088DE24C_2> answer_2 = self->race_session.channel.node.f4;
            if (answer_2 != 0u) result = 1u;
        }
    }
    return result;
}

// 0x088DEA1C (self = a manager, word1/word2/word3 = an event's words): with a callback at +0x118, the event is first tried on the
// manager's pending slot (0x088E5E60 on the object at +0x640, when 0x088DE9CC says so) or placed in a free 760-byte slot of the
// table at +0xC0 (found by 0x088DE5F4, with the previous slot -1/-2/-3 marked and the callback called with the slot and event);
// otherwise the callback is called with -1 and the event block. Returns 1 when handled, else 0.
GT_FUNCTION(0x088DEA1Cu, queue_race_event, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<u8> word1, u32 word2, Ptr<Object_088DEA1C_3> word3)) {
    GT_FRAME(0x50u);
    const u32 callback = word(game, self + 0x118u);
    auto fill_event = [&](Ptr<Object_08862C90> saved_word, u32 slot) {
        put(game, frame.at(0x4), saved_word);
        put(game, frame.at(0x0), 0u);
        put(game, frame.at(0x8), word1);
        put(game, frame.at(0xC), word2);
        put(game, frame.at(0x14), 0u);
        put(game, frame.at(0x10), slot);
        put8(game, frame.at(0x18), 0u);
    };
    auto fallback = [&](u32 target) -> u32 {
        put(game, frame.at(0x8), word1);
        put(game, frame.at(0x4), self->lock.channel.node.f8.count);
        put(game, frame.at(0xC), word2);
        put(game, frame.at(0x10), 0xFFFFFFFFu);
        put(game, frame.at(0x0), 0u);
        put(game, frame.at(0x14), 0u);
        put8(game, frame.at(0x18), 0u);
        call_pointer(game, target, {0xFFFFFFFFu, frame.at(0x0)});
        return 0u;
    };
    if (callback == 0u) return 0u;
    if (func_088DA4C8(game, self, 0u) == 0u) return fallback(callback);
    const u32 limit = func_088D9F80(game, self);
    const u32 current = func_088DA168(game, self);
    if (!(static_cast<s32>(current) < static_cast<s32>(limit))) return fallback(callback);
    const Ptr<Object_08861CB0_1> inner = address_of(self->course_codes[0u]);
    if (is_online_link_ready(game, self) != 0u) {
        if (queue_data_record(game, self->race_session.channel.node.f4, word1, word2, word3) != 0u) return 1u;
        return fallback(word(game, self + 0x118u));
    }
    if (RaceParameter_online_on(game, inner) != 0u) return fallback(word(game, self + 0x118u));
    const u32 slot = claim_next_free_car(game, self);
    if (slot == 0xFFFFFFFFu) return fallback(word(game, self + 0x118u));
    u32 previous = 0xFFFFFFFFu;
    if (RaceParameter_with_ghost(game, inner) != 0u && slot == 0u) previous = claim_next_free_car(game, self);
    const u32 offset = slot * 760u;
    const Ptr<Object_088D9B9C_table> table = self->slot_table;
    fill_event(self->lock.channel.node.f8.count, previous);
    func_088E7E94(game, table + offset, word1, word2);
    const Ptr<Object_088DEA1C_entry> entry = self->slot_table + offset;
    entry->f13 = 0u;
    entry->previous = previous;
    if (word3 != 0u) set_mirrored_word(game, self->slot_table + offset, word3->f10);
    if (previous != 0xFFFFFFFFu) {
        const Ptr<Object_088E7E94> other = address_of(self->slot_table->entries[previous]);
        other->f1FC = 0xFFFFFFFEu;
        other->f13 = 0u;
    }
    u32 target;
    if (RaceParameter_with_ghost(game, inner) == 0u) {
        target = word(game, self + 0x118u);
    } else if (slot != 2u) {
        target = word(game, self + 0x118u);
    } else {
        const Ptr<Object_088DEA1C_mark> mark = self->slot_table + offset;
        mark->f1FC = 0xFFFFFFFDu;
        mark->f13 = 0u;
        target = word(game, self + 0x118u);
    }
    call_pointer(game, target, {slot, frame.at(0x0)});
    return 1u;
}

// 0x088DECFC (a0 = self, a1 = a, a2 = count (signed), a3 = mode, f12 = scale): 0x088DA588(self, a1, a2, a3) makes an
// object; if one comes back its +0x10 takes the count and its handler (self+0x134), when non-zero, runs its virtual
// +0x90 with (handler, a1, a2, count, mode) and the scale * 100 truncated as the third word. With a positive count the
// table at word(self+0xC0) + 760 * a1 gets 0x088E8A0C(entry, 0 below mode 3, 1 below 5, 2 at 5).
GT_FUNCTION(0x088DECFCu, set_slot_object_count, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 count_bits, u32 mode, float scale)) {
    GT_FRAME(0x30u);
    const Ptr<Object_088DECFC_object> object = get_slot_selected_object(game, self, first);
    if (object != 0u) {
        const u32 scaled = truncated_word(hot::psp_mul(scale, 1000.0f));
        object->f10 = count_bits;
        const Ptr<Object_0888B208> handler = word(game, self + 0x134u);
        if (handler != 0u) {
            call_pointer(game, handler->method_table->f90, {handler, first, count_bits, scaled, mode});
        }
    }
    if (static_cast<s32>(count_bits) > 0) {
        u32 selection = 0u;
        if (static_cast<s32>(mode) >= 3) selection = static_cast<s32>(mode) < 5 ? 1u : (mode == 5u ? 2u : 0u);
        const Ptr<Object_088E7E94> entry = address_of(self->slot_table->entries[first]);
        func_088E8A0C(game, entry, selection);
    }
    return 1u;
}

// Steps every 0x2F8-byte slot of the object: accepted slots advance by their state (+0x2C8: 1 starts, 3 and others step),
// rejected ones may get an answer recorded while the object is online. Ends in 0x088DD8E0(object).
// The a1 given to 0x088E88C4 and 0x088D9C24 is never set here: it is what the register holds at that call.
GT_FUNCTION(0x088DEF1Cu, update_car_slots, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x30u);
    const bool waiting = RaceParameter_online_on(game, object + 4u) != 0u && object->online_link_ready == 0u;
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index) {
        const u32 number = static_cast<u32>(index);
        const Ptr<Object_088E7E94> slot = address_of(object->slot_table->entries[number]);
        const u32 field_90 = object->timestamp_low;
        const u32 field_94 = object->timestamp_high;
        const bool unused = slot->is_player < 1u;
        if (is_stamp_older_than(game, slot, later_argument(game, 1u), field_90, field_94) != 0u) {
            const u32 state = slot->f2C8;
            if (state == 1u) {
                if (acquire_lock_and_set_object(game, object, 0u, 0u) == 0u) continue;
                const Ptr<Object_088DB5CC_1> listener = object->f5CC;
                if (listener != 0u) call_virtual(game, listener, 0x18u, {listener, number});
                const bool accepted = is_effective_flag_set(game, slot) != 0u;
                Ptr<Object_08891080_2> handler = word(game, object + 0x148u);
                if (accepted) {
                    call_virtual(game, handler, 0x38u, {handler, number});
                    handler = word(game, object + 0x148u);
                }
                call_virtual(game, handler, 0x28u, {handler, number});
                const Ptr<Object_08865F04_2> observer = word(game, object + 0x14Cu);
                call_virtual(game, observer, 0xCu, {observer, number});
                reset_to_mode_nine(game, slot);
                stop_race_session_and_unlock(game, object, 0u, 0u);
            } else if (state == 3u) {
                if (release_car_slot(game, object, number, unused ? 1u : 0u) == 0u) continue;
            } else {
                if (remove_running_entry(game, object, number) == 0u) continue;
            }
            slot->timestamp_low = 0u;
            slot->timestamp_high = 0u;
            slot->pending_flag = 1u;
        } else if (waiting && func_088D9E58(game, object) == 0u && slot->entry_type != 3u) {
            gt_libc_page_heap_heap_lock(game, object + 0xC8u);
            if (slot->pending_flag != 0u) {
                slot->f2C8 = 3u;
                const u64 answer =
                    func_088D9C24(game, object, later_argument(game, 1u), object->timestamp_low, object->timestamp_high);
                slot->timestamp_low = static_cast<u32>(answer);
                slot->timestamp_high = static_cast<u32>(answer >> 32);
                slot->pending_flag = 0u;
            }
            gt_libc_page_heap_heap_unlock(game, object + 0xC8u);
        }
    }
    frame.close();
    low_word_before(game, 0u);  // the failed `index < count` test
    tally_entries_by_type(game, object);
}

GT_FUNCTION(0x088DF13Cu, get_entry_data, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    return (self->slot_table + slot_index * 0x2F8u) + 0x30u;
}

// get_entry_data_word(owner, i) -> the word at +0x78 of slot i's body.
GT_FUNCTION(0x088DF160u, get_entry_data_word, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    GT_FRAME(0x10u);
    return Ptr<Object_088DF160_given_v2>(get_entry_data(game, self, slot_index))->f78;
}

// 0x088DF180: index = 0; loop: count = 0x088D9F80(this); if !(index < count) return 0x481907FF; if 0x088DB2C8(this) == 0 then
// index++ and repeat; else e = 0x088DF13C(this, index); return word(e + 0x7C).
GT_FUNCTION(0x088DF180u, get_first_masked_entry_value, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 index = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, self);
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) {
            return 0x481907FFu;
        }
        if (is_mask_bit_set_2(game, self, index) == 0u) {
            index += 1u;
            continue;
        }
        const Ptr<Object_088DF180_entry> entry = get_entry_data(game, self, index);
        return entry->masked_value;
    }
}

// get_best_lap_time(this, a, flag) -> the word at +0x230 of +0x618 when race_parameter::race_type(this + 4) is 1 and flag
// isn't 1, else the word at +0x7C of get_entry_data(this, a).
GT_FUNCTION(0x088DF324u, get_best_lap_time, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 a, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const u32 state = RaceParameter_race_type(game, self + 0x4u);
    if (state == 1u && flag != 1u) return word(game, self->race_session.channel.head + 0x230u);
    else return Ptr<Object_088DF324_given_v2>(get_entry_data(game, self, a))->f7C;
}

// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
// 0x08B30284 (a0 = object, a1 = a 0x48-byte configuration block): under the object's +0x8FC lock, brings the object's stream
// up to date and loads one 0x44-described resource. The two byte counters at +0x4 / +0xC gate an early return; the type at
// config+0 selects one of three per-type tables (1 -> 0x08B315F4, 2 -> 0x08B30DA0, 0 -> 0x08B30F78), 08C7AEA8 opens it with
// the config's words, the 0x64 field sizes a 1000-byte-per-unit buffer past a 64-bit base from 08B2E05C, and 08C7AE98 writes
// config's +0x28 / +0x30 / +0x38 / +0x3C block. Returns 1 when 08B2F550 accepted config+0x8, else 0. The a0 that the two Sony
// import thunks (+0x08B2E05C, +0x08B2E0B0) see is whatever 08C7AEA8 leaves behind, as in the original.
// 0x088DF790 (a0 = object): resets the object's state — clears the byte and word flags, calls 088D5DF8(self+4) and stores its
// result at +0x59C, fills the 4-entry table at +0x77C (+0x20 each) and +0x780 (+0 each) with -1, calls 088DC1B8(self, 3), then
// per entry of 088D9F80(self): 088E8184 and 088E8CC0 on *(self+0xC0)+0x2F8*i, clears +0x2D0/+0x2D4 and stamps the index. Finally
// 088F89AC(*(self+0x14C)) when set, 088D9BBC(self, 0, 0), and a memset of *(self+0x644) with 0x340 zeros as a tail call.
GT_FUNCTION(0x088DF790u, reset_race_state_and_entries, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_08861CB0_1> sub = address_of(self->course_codes[0u]);
    GT_FRAME(0x30u);

    self->f5BD = 0u;
    self->slot_cursor = 0u;
    self->f5BE = 0u;
    self->network_finish_enabled = 0u;
    self->network_finish_state = 0u;  // the call's delay slot: stored before 088D5DF8 runs
    const u32 created = RaceParameter_over_entry_max(game, sub);
    self->f59C = created;
    self->deadline_low = 0u;
    self->deadline_high = 0u;
    self->deadline_extra = 0u;
    self->time_scale = 0x1Eu;
    put8(game, self + 0x27u, 1u);
    self->not_three_count = 0u;
    self->f5C0 = 0u;
    self->kind_one_count = 0u;
    self->not_three_zero = 0u;
    self->kind_one_zero = 0u;
    put8(game, self + 0x1Cu, 0u);
    put8(game, self + 0x1Du, 0u);
    put8(game, self + 0x22u, 0u);
    put8(game, self + 0x23u, 0u);
    self->elapsed_ticks = 0u;
    self->race_finished = 0u;
    self->f5BA = 0u;
    put(game, self + 0x144u, 0u);
    put8(game, self + 0x1Fu, 0u);
    self->race_blocked = 0u;
    self->first_busy_flag = 0u;
    self->race_stopped = 0u;
    self->opened_flag = 0u;
    put8(game, self + 0x24u, 1u);
    put8(game, self + 0x25u, 1u);
    put8(game, self + 0x28u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put(game, word(game, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(game, word(game, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }
    set_state_byte(game, self, 3u);

    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put8(game, self + 0x44u, 0u);
    put8(game, self + 0x45u, 0u);
    put8(game, self + 0x50u, 0u);
    reset_times_and_buttons(game, pointer_cast<Object_088D1858_2>(self->race_session.channel.head));

    Ptr<Object_088DC180> table = word(game, self + 0x130u);
    table->f2C = 0u;
    table->f28 = 0u;
    table = word(game, self + 0x130u);
    table->start_deadline_high = 0u;
    table->start_deadline_low = 0u;
    table = word(game, self + 0x130u);
    table->delayed_deadline_high = 0u;
    table->delayed_deadline_low = 0u;
    put16(game, word(game, self + 0x130u) + 0x8u, 1u);
    put16(game, word(game, self + 0x130u) + 0xAu, 5u);
    table = word(game, self + 0x130u);
    table->done_time_low = 0u;
    table->done_time_high = 0u;
    put(game, word(game, self + 0x130u) + 0x14u, 0u);
    put8(game, word(game, self + 0x130u) + 0xFu, 0u);
    put8(game, word(game, self + 0x130u) + 0x18u, 0u);
    put8(game, word(game, self + 0x130u) + 0x19u, 0u);

    const Ptr<Object_088DC180> holder = word(game, self + 0x130u);  // loaded in the call's delay slot: before 088D5E80 runs
    const u64 made = get_course_code(game, sub);
    holder->course_code_low = static_cast<u32>(made);
    holder->course_code_high = static_cast<u32>(made >> 32);
    put8(game, self + 0x624u, 0u);
    acquire_lock_and_set_object(game, self, 1u, 0u);

    u32 index = 0u;
    u32 slot = self + 8u;  // s3: the first count test's bnez delay slot already advanced it by 8
    u32 offset = 0u;
    for (;;) {
        const s32 count = signed_of(func_088D9F80(game, self));
        if (!(signed_of(index) < count)) break;
        const Ptr<Object_088E7E94> entry = self->slot_table + offset;
        reset_and_release_owner(game, pointer_cast<Object_088E8184>(entry));
        entry->timestamp_low = 0u;
        entry->timestamp_high = 0u;
        entry->pending_flag = 1u;
        reset_car_entry_state(game, entry);
        put(game, slot + 0x50u, 0u);
        put(game, slot + 0x54u, 0u);
        put8(game, word(game, self + 0x130u) + index + 0x50u, 0xFFFFFFFFu);
        put8(game, word(game, self + 0x130u) + index + 0x54u, index);
        put8(game, word(game, self + 0x130u) + index + 0x58u, 0u);
        put(game, word(game, self + 0x12Cu) + index * 4u, 0xFFFFFFFFu);
        offset += 0x2F8u;
        index += 1u;
        slot += 8u;
    }

    if (word(game, self + 0x14Cu) != 0u) clear_slots_2(game, word(game, self + 0x14Cu));
    stop_race_session_and_unlock(game, self, 0u, 0u);
    const Ptr<Object_088DDA18_entry> buffer = self->race_session.channel.node.f8.count;
    put(game, self + 0x638u, 0u);
    frame.close();
    gt_libc_memset(game, pointer_cast<u8>(buffer), 0u, 0x340u);
}

// Per-frame race update (self = race, now_low/now_high = 64-bit "now", duration = frame time): recounts the entries into the
// state halfwords, normalises the marks, then runs the running update or starts/advances the run; every path ends in
// the callback slot-0x54 release and 0x088D9CCC(self).
GT_FUNCTION(0x088DFF0Cu, update_race_frame, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1> second, u32 now_low, u32 now_high, u32 duration)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_0 = now_low;
    local_4 = now_high;
    // The frame time lives in the frame and is read again at every use.
    const auto now_lo = [&]() { return static_cast<u32>(local_0); };
    const auto now_hi = [&]() { return static_cast<u32>(local_4); };

    u32 alive = 0u;
    u32 other_type = 0u;
    u32 flagged = 0u;
    u32 offset = 0u;
    for (s32 index = 0; index < static_cast<s32>(func_088D9F80(game, self)); ++index) {
        const Ptr<Object_088E7E94> entry = self->slot_table + offset;
        alive += is_effective_flag_set(game, entry) != 0u ? 1u : 0u;
        other_type += entry->entry_type != 3u ? 1u : 0u;
        flagged += entry->track_progress.f25 != 0u ? 1u : 0u;
        offset += 0x2F8u;
    }
    put16(game, word(game, self + 0x130u) + 4u, alive);
    put16(game, word(game, self + 0x130u) + 2u, other_type);
    put16(game, word(game, self + 0x130u) + 6u, flagged);

    if (self->race_session.channel.node.f4 == 0u) {
        put8(game, word(game, self + 0x130u) + 0x12u, 0u);
    } else if (is_query_true_and_both_flagged(game, self->race_session.channel.node.f4) == 0u) {
        put8(game, word(game, self + 0x130u) + 0x12u, 0u);
    } else {
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        const u32 value = get_record_halfword(game, self->race_session.channel.node.f4, 0xFFFFFFFFu);
        state->f12 = value;
    }

    {
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        const u32 stored_hi = state->start_deadline_high;
        const u32 next_hi = state->delayed_deadline_high;
        if (next_hi < stored_hi || (next_hi == stored_hi && state->delayed_deadline_low < state->start_deadline_low)) {
            state->delayed_deadline_low = 0u;
            state->delayed_deadline_high = 0u;
        }
    }

    // What the second argument register holds when the slot-0x54 method is called: after the start-time comparisons below
    // it is the high word they used, which the method is handed if +0x640 has been cleared by then.
    u32 compared_high = 0u;

    // The last steps: release the pending callback and, unless 0x088D9CCC says otherwise, add the frame to +0x98.
    // `with_now`: the frame time is still in the third and fourth argument registers (after the entry loop).
    const auto finish_tail = [&](bool with_now) {
        if (u8_at(game, self + 0x28u) != 0u) {
            const Ptr<Object_0888B208> callback = word(game, self + 0x134u);
            if (callback != 0u) {
                if (with_now) {
                    call_virtual(game, callback, 0x54u, {callback, second, now_lo(), now_hi()});
                } else {
                    call_virtual(game, callback, 0x54u, {callback, compared_high});
                }
            }
            put8(game, self + 0x28u, 0u);
        }
        if (is_busy(game, self) == 0u) self->elapsed_ticks += duration;
    };
    const auto finish = [&](bool with_now) {
        if (self->race_session.channel.node.f4 == 0u) {
            finish_tail(with_now);
            return;
        }
        if (static_cast<s32>(flagged) > 0) {
            const u32 busy = func_088DA0BC(game, self);
            refresh_session_screen(game, self, busy != 0u ? 1u : 0u);
        } else {
            refresh_session_screen(game, self, 0u);
        }
        finish_tail(false);
    };
    const auto after_reset = [&]() {
        if (u8_at(game, self + 0x1Fu) != 0u) {
            finish_race(game, self);
        } else if (func_088DA0BC(game, self) != 0u && RaceParameter_auto_end_session_with_finish(game, address_of(self->course_codes[0u])) != 0u) {
            finish_race(game, self);
        } else if (func_088DA0BC(game, self) != 0u) {
            set_state_byte(game, self, 2u);
        }
        finish(false);
    };
    const auto invoke_callback = [&](u32 mode) {
        const Ptr<Object_0888B208> callback = word(game, self + 0x134u);
        call_virtual(game, callback, 0x4Cu, {callback, mode, self->slot_mask[0u].bitmask[0u]});
        after_reset();
    };
    const auto resume = [&]() {
        put(game, self + 0x144u, func_088DA160(game, self));
        for (u32 slot = 0u; slot != 4u; ++slot) {
            const u32 value = static_cast<s32>(slot) < s32_at(game, self + 0x144u)
                                  ? u16_at(game, word(game, self + 0x138u) + slot * 2u)
                                  : 0xFFFFu;
            put16(game, word(game, self + 0x140u) + slot * 2u, value);
        }
        clear_delay_start_seconds(game, address_of(self->course_codes[0u]));
        u32 mode = word(game, self + 0x144u) != 0u ? 1u : 0u;
        if (RaceParameter_online_on(game, self + 4u) != 0u && self->online_link_ready == 0u) mode = 0u;
        invoke_callback(mode);
    };
    const auto reset = [&]() {
        send_newly_ready_entries(game, self);
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        put8(game, self + 0x1Cu, 0u);
        put8(game, self + 0x1Du, 0u);
        state->start_deadline_low = 0u;
        state->start_deadline_high = 0u;
        const Ptr<Object_088DC180> state_next = word(game, self + 0x130u);
        state_next->delayed_deadline_low = 0u;
        state_next->delayed_deadline_high = 0u;
        const Ptr<Object_088DC180> state_last = word(game, self + 0x130u);
        put8(game, state_last + 0xFu, state_last->finish_flag == 0u ? 1u : 0u);
        if (word(game, self + 0x134u) == 0u || u8_at(game, word(game, self + 0x130u) + 0x13u) != 0u) {
            after_reset();
            return;
        }
        if (self->race_session.channel.node.f4 != 0u && self->race_stopped == 0u) {
            resume();
            return;
        }
        if (u8_at(game, self + 0x26u) == 0u) {
            invoke_callback(0u);
            return;
        }
        resume();
    };

    if (func_088DAA84(game, self) != 0u) {
        const Ptr<Object_088D2A74> watcher = pointer_cast<Object_088D2A74>(self->race_session.channel.first_node);
        const u32 stamp = RaceParameter_start_type(game, self + 4u);
        if (is_kind_outside_set(game, watcher, stamp) != 0u) expire_slot_timers(game, self, second, now_lo(), now_hi());
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        const u32 done_lo = state->delayed_deadline_low;
        const u32 done_hi = state->delayed_deadline_high;
        const bool has_mark = (done_lo | done_hi) != 0u;
        const bool mark_ahead = now_hi() < done_hi || (now_hi() == done_hi && now_lo() < done_lo);
        if ((has_mark && !mark_ahead) || self->race_blocked != 0u) {
            reset();
            return;
        }
        if (static_cast<s32>(func_088DA168(game, self)) < static_cast<s32>(state->state_records[0u].f8)) {
            reset();
            return;
        }
        u32 current_lo = state->state_records[0u].f4;
        u32 current_hi = 0u;
        if (current_lo != 0u) {
            current_hi = state->state_records[0u].f6;
        } else {
            if (RaceParameter_race_type(game, self + 4u) == 0u) {
                reset();
                return;
            }
            const Ptr<Object_088DC180> reloaded = word(game, self + 0x130u);
            current_lo = reloaded->state_records[0u].f4;
            current_hi = reloaded->state_records[0u].f6;
        }
        if (current_hi < current_lo || current_hi == 0u) {
            finish(false);
            return;
        }
        if (!has_mark) {
            reset();
            return;
        }
        if (self->race_session.channel.node.f4 == 0u) {
            finish_tail(false);
            return;
        }
        if (is_match_id_confirmed_2(game, self->race_session.channel.node.f4) != 0u) {
            schedule_delayed_deadline(game, self, self->race_session.channel.node.f8.interrupt_state, 1u, 0xFFFFFFFFu);
        }
        finish(false);
        return;
    }

    if (func_088DA0BC(game, self) == 0u) {
        finish(false);
        return;
    }
    const Ptr<Object_088DC180> start_state = word(game, self + 0x130u);
    const u32 mark_lo = start_state->start_deadline_low;
    const u32 mark_hi = start_state->start_deadline_high;

    const auto start_run = [&]() {
        if (mark_lo == 0u && mark_hi == 0u) {
            finish(false);
            return;
        }
        set_state_byte(game, self, 1u);
        const Ptr<Object_0888B208> callback = word(game, self + 0x134u);
        if (callback != 0u && u8_at(game, self + 0x1Du) == 0u) {
            put8(game, self + 0x1Du, 1u);
            call_virtual(game, callback, 0x40u, {callback, self + 4u, mark_lo, mark_hi});
        }
        if (now_hi() < mark_hi || (now_hi() == mark_hi && now_lo() < mark_lo)) {
            finish(false);
            return;
        }
        const Ptr<Object_088DC180> state = word(game, self + 0x130u);
        put8(game, self + 0x1Cu, 1u);
        self->start_time_low = mark_lo;
        self->start_time_high = mark_hi;
        state->timeout_deadline_low = 0u;
        state->timeout_deadline_high = 0u;
        const Ptr<Object_0888B208> listener = word(game, self + 0x134u);
        if (listener != 0u) call_slot(game, listener, 0x48u, {listener, self + 4u, mark_lo, mark_hi});
        const Ptr<Object_088D2A74> watcher = pointer_cast<Object_088D2A74>(self->race_session.channel.first_node);
        const u32 stamp = RaceParameter_start_type(game, self + 4u);
        if (is_kind_outside_set(game, watcher, stamp) != 0u) expire_slot_timers(game, self, second, now_lo(), now_hi());
        if (func_088D5D34(game, address_of(self->course_codes[0u])) == 0xFFFFFFFFu) {
            finish(false);
            return;
        }
        u32 step_offset = 0u;
        for (s32 index = 0; index < static_cast<s32>(func_088D9F80(game, self)); ++index) {
            set_timestamp(game, self->slot_table + step_offset, second, now_lo(), now_hi());
            step_offset += 0x2F8u;
        }
        finish(true);
    };

    if (self->race_session.channel.node.f4 == 0u) {
        start_run();
        return;
    }
    if (word(game, self + 0x30u) == 2u) {
        finish(false);
        return;
    }
    if (start_state->state_records[0u].fA < 2u) {
        start_run();
        return;
    }
    if (is_match_confirmed(game, self->race_session.channel.node.f4) == 0u) {
        finish(false);
        return;
    }
    const u32 step = RaceParameter_time_to_start(game, self + 4u);
    const u32 advance = do_entries_match_first(game, self->race_session.channel.node.f4, 1u);
    const u32 delta = mark_lo - step;
    const u32 target_hi = mark_hi - (mark_lo < delta ? 1u : 0u);
    compared_high = advance != 0u ? target_hi : mark_hi;
    if (advance != 0u) {
        if (now_hi() < target_hi || (now_hi() == target_hi && now_lo() < delta)) {
            const Ptr<Object_088DC180> state = word(game, self + 0x130u);
            const u32 new_lo = now_lo() + step;
            const u32 new_hi = now_hi() + (new_lo < now_lo() ? 1u : 0u);
            state->start_deadline_low = new_lo;
            state->start_deadline_high = new_hi;
            if (RaceParameter_start_type(game, self + 4u) != 2u) clear_flag_bits_from(game, self, 1u);
        }
        put16(game, word(game, self + 0x130u) + 0xAu, 1u);
    } else if (target_hi < now_hi() || (target_hi == now_hi() && delta < now_lo())) {
        put16(game, word(game, self + 0x130u) + 0xAu, 1u);
    }
    finish(false);
}

} // namespace gt::game
