// Functions from 0888C000 on, in address order.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x0888C2B8 (a0 = object, a1 = key): copies the placement entries of the list at +0x10 to the object at +4, resets the mode at +0x1C,
// then sets up the per-slot state; v0 = the result of the last call (0x088936A4).
GT_FUNCTION(0x0888C2B8u, Class_08CC1B78_set_up_placements_and_slots, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 key)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(Vector3, local_0, 0u);
    GT_LOCAL(Object_0889349C_1, local_10, 0x10u);
    const u32 count = func_08893D14(game, self->f10);
    for (u32 index = 0; static_cast<s32>(count) > 0 && index != count;) {
        const Ptr<Object_0888C2B8_entry> entry = func_08893D38(game, pointer_cast<Object_08893D38>(self->f10), index);
        index++;
        bits(local_0.x) = 0u;
        bits(local_0.y) = 0u;
        bits(local_0.z) = 0u;
        bits(local_0.x) = entry->x;
        bits(local_0.y) = entry->y;
        bits(local_0.z) = entry->z;
        const u32 handle = get_gadget_name_by_id(game, self->f10, static_cast<u32>(entry->gadget_id));
        const u32 slot = find_element_index_by_key_2(game, self->entry_list, handle);
        if (static_cast<s32>(slot) >= 0) add_item_for_key(game, self->entry_list, slot, &local_0, entry + 0x10u, 0u, 0u);
    }
    const u32 mode = self->state;
    if (mode == 2u) {
        func_088928F4(game, pointer_cast<u32>(self->f14));
    } else if (mode == 1u) {
        start_replay_recording_2(game, self->f14);
    }
    if (func_088D4DB8(game, key) != 0u) {
        const Ptr<Object_08865F04_2> owner = self->entry_list;
        put8(game, owner->race_session.channel.head, 1u);
        RaceParameter_set_complete_type(game, address_of(self->entry_list->course_codes[0u]), 0u);
        RaceParameter_set_race_limit_laps(game, address_of(self->entry_list->course_codes[0u]), 1u);
    }
    const u32 total = func_088D9F80(game, self->entry_list);
    u32 index = 0;
    const Ptr<Object_08861538_1> extra = self->record_table;
    if (extra != 0u) {
        extra->f1C34 = 1u;
        const Ptr<Object_08861538_1> target = self->record_table;
        const u32 half = func_088DA160(game, self->entry_list);
        target->placement = static_cast<u16>(half);
        if (static_cast<s32>(total) > 0) {
            for (index = 0; index != total;) {
                const u32 result = RaceParameter_race_type(game, key);
                if (result != 0u) {
                    self->record_table->f1558[index] = 0u;
                } else {
                    const u32 value = find_position_of_id(game, self->entry_list, index);
                    self->record_table->f1558[index] = static_cast<u16>(value);
                }
                index++;
            }
        }
        index = 0;
    }
    if (static_cast<s32>(total) > 0) {
        for (index = 0; index != total; ++index) {
            u32 state = RaceParameter_start_type(game, key);
            if (state == 2u) {
                if (RaceParameter_race_type(game, key) == 1u) {
                    state = is_mask_bit_set_2(game, self->entry_list, index) != 0u ? 2u : 1u;
                } else {
                    state = 2u;
                }
            }
            const u32 locked = func_088D4DB8(game, key);
            const Ptr<Object_08865F04_2> owner = self->entry_list;
            if (locked != 0u) state = 0xCu;
            set_up_slot_from_table(game, pointer_cast<Object_088D2A74>(owner->race_session.channel.first_node), index, state);
            apply_table_event(game, pointer_cast<Object_088D2A74>(self->entry_list->race_session.channel.first_node), index, state);
        }
    }
    refresh_placement_entries_flag(game, self->race_manager);
    local_10.f0 = 4u;
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), &local_10);
}

// Class_08CC1B78_report_car_time(self, car, time (64-bit in a2/a3)): every slot get_slot_selected_object(self+4, i) the car belongs to
// (is_entry_second_word_zero((self+4)+0x620, RaceParameter_start_type(car))) gets its slot 0x20 with time - get_time_milliseconds(self+4). When
// is_entry_last_word_zero passes and RaceParameter_time_to_start(car) is at least 3000, func_0889369C(self+0x18, time/1000, now/1000) unsigned.
GT_FUNCTION(0x0888C534u, Class_08CC1B78_report_car_time, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 car, u32 time_low, u32 time_high)) {
    GT_FRAME(0xE0u);
    const u32 count = func_088D9F80(game, self->entry_list);
    for (u32 i = 0u; signed_of(count) > 0 && i != count; ++i) {
        const Ptr<Object_0888C534_slot> slot = get_slot_selected_object(game, self->entry_list, i);
        if (slot == 0u) continue;
        const Ptr<Object_088D2A74> group = pointer_cast<Object_088D2A74>(self->entry_list->race_session.channel.first_node);
        if (is_entry_second_word_zero(game, group, RaceParameter_start_type(game, car)) == 0u) continue;
        const u32 handler = slot->f0->f20;
        const GuestResult now = call_address(game, 0x088D9C70u, {self->entry_list});
        const u32 low = time_low - now.v0;
        const u32 high = time_high - now.v1 - (time_low < low ? 1u : 0u);
        call_pointer(game, handler, {slot, now.a1, low, high});
    }
    const Ptr<Object_088D2A74> group = pointer_cast<Object_088D2A74>(self->entry_list->race_session.channel.first_node);
    if (is_entry_last_word_zero(game, group, RaceParameter_start_type(game, car)) != 0u &&
        !(RaceParameter_time_to_start(game, car) < 3000u)) {
        const u64 now = get_time_milliseconds(game, self->entry_list);
        const u32 now_low = static_cast<u32>(now);
        const u32 now_high = static_cast<u32>(now >> 32);
        const Ptr<Object_08865F04_4> target = self->callback_target;
        const auto to_float = [&](u32 low, u32 high) {
            if (signed_of(compare_signed_int64(game, low, high, 0u, 0u)) > 0) {
                return convert_int64_to_float(game, low, high);
            }
            const float half = convert_int64_to_float(game, (low & 1u) | (high << 31) | (low >> 1), high >> 1);
            return half + half;
        };
        const float elapsed = to_float(time_low, time_high) / 1000.0f;
        const float current = to_float(now_low, now_high) / 1000.0f;
        func_0889369C(game, target, elapsed, current);
    }
    put(game, frame.at(8u), time_low);
    put(game, frame.at(0u), 6u);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

// For each of the `count` halfword entry ids at `ids`: sets up the entry's record and, for entries of the group of
// `query`, builds two pairs of differences and offers them to every item of self+8. `self` is the owner object.
GT_FUNCTION(0x0888CBACu, Class_08CC1B78_update_entry_time_gaps, Word, (Game &game, Ptr<Object_0888B1F8> self, Ptr<Object_08861CB0_1> query, Ptr<u16> ids, u32 count)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_0888B24C_3, local_C, 0xCu);
    const Ptr<Object_088D1858_2> table = pointer_cast<Object_088D1858_2>(self->entry_list->race_session.channel.head);
    put(game, frame.at(0x24u), table);
    const u32 enabled = table->entries[0u].f0;
    if (enabled == 0u || signed_of(count) <= 0) return enabled;
    Ptr<Object_0888CBAC_result> left = enabled;
    for (u32 done = 0u; done != count; ++done, ++ids) {
        const u32 id = *ids;
        const Ptr<Object_0888C228_1> entity = get_slot_subobject(game, self->entry_list, id);
        if (is_entry_value_below_minus_one(game, self->entry_list, id) == 0u &&
            get_entry_control_type(game, self->entry_list, id) == 0u) {
            const u32 second = entity->last_row_crossing_time;
            const u32 third = entity->current_lap;
            put(game, frame.at(0u), id);
            put(game, frame.at(4u), second);
            put(game, frame.at(8u), third);
            const u32 key = get_input_edge_state(game, word(game, frame.at(0x24u)), frame.at(0u), entity->f30);
            entity->extra_input_step = key;
            const Ptr<Object_08861538_1> records = self->record_table;
            if (records != 0u && signed_of(entity->current_lap) > 0) {
                const u32 object = get_entry_vehicle(game, self->entry_list, id);
                const float speed = call_virtual(game, object, 0x1Cu, {object}).f0;
                const Ptr<Object_08861538_1> base = self->record_table;
                const u32 level = entity->slot_index;
                const Ptr<Object_0888A878> entry = address_of(base->rows[id]);
                entry->level = level;
                entry->f11 = 1u;
                entry->flagged = 0u;
                const u32 position = entity->current_lap;
                entry->position = position;
                const u32 built = get_entry_difference(game, entity, level - 1u);
                const s32 scaled = gt::trunc_word(speed * float_of(0x40666666u));
                entry->time_gaps[level - 1u] = built;
                entry->scaled_time_gaps[level - 1u] = static_cast<u32>(static_cast<s32>(static_cast<s16>(scaled)));
                merge_record_into_slot(game, self->record_table, id, entry);
                const Ptr<u32> target = get_slot_tail_subobject(game, self->entry_list, id);
                func_088D0580(game, target, entity->f30, speed);
            }
        }
        const u32 group = get_entry_object_value(game, self->entry_list, id);
        const Ptr<Object_0888CBAC_result> query_group = func_088D4FC0(game, query);
        if (group != query_group) {
            left = query_group;
            continue;
        }
        const Ptr<Object_0888CBAC_result> skip = get_entry_control_type(game, self->entry_list, id);
        if (skip != 0u) {
            left = skip;
            continue;
        }
        for (u32 offset = 0xCu; offset != 0x1Cu; offset += 4u) put(game, frame.at(offset), 0u);
        const Ptr<Object_0888CBAC_result> other = get_slot_subobject(game, self->entry_list, id);
        if (other->f14 <= 0) {
            left = other;
            continue;
        }
        const u32 reference = entity->sample_values[entity->f30];
        put(game, frame.at(0x20u), reference);
        if (RaceParameter_race_type(game, query) == 0u) {
            if (entity->extra_input_step != 0u) {
                const u64 gap = get_entry_differences(game, self, id, 0u, 0u);
                const u32 low = static_cast<u32>(gap);
                const u32 high = static_cast<u32>(gap >> 32);
                local_C.x = low;
                local_C.y = high;
                if (signed_of(high) > 0) {
                    local_C.x = 0u;
                    local_C.y = 0u;
                }
            }
            if (find_position_of_id(game, self->entry_list, id) == 1u) {
                const u64 gap = get_entry_differences(game, self, id, 0u, 1u);
                put(game, frame.at(0x14u), static_cast<u32>(gap));
                put(game, frame.at(0x18u), static_cast<u32>(gap >> 32));
            }
        } else if (get_best_lap_time(game, self->entry_list, id, 0u) != 0x481907FFu) {
            const Ptr<Object_08865F04_2> world = self->entry_list;
            const u32 kind = entity->f30;
            const u32 row = world->race_session.channel.head + kind * 12u;
            const u32 time = entity->sample_values[kind];
            local_C.x = time - word(game, row + 0x23Cu);
        }
        u32 mode = self->state;
        bool idle = false;
        Ptr<Object_0888CBAC_result> status = 0u;
        if (mode != 2u) {
            status = func_08917898(game, self->race_manager);
            mode = self->state;
            idle = status == 0u;
        }
        if (mode == 2u) {
            const Ptr<Object_0888CBAC_result> available = func_088D4DB8(game, pointer_cast<Object_088D4DB8>(query));
            if (available == 1u) {
                local_C.x = 0u;
                put(game, frame.at(0x14u), 0u);
                local_C.y = 0u;
                put(game, frame.at(0x18u), 0u);
            } else {
                left = available;
                continue;
            }
        } else if (!idle) {
            left = status;
            continue;
        }
        for (s32 item = 0; item < signed_of(func_08917840(game, pointer_cast<Object_08917840>(self->race_manager))); ++item) {
            const u32 slot = static_cast<u32>(item);
            if (is_value_matching(game, self->race_manager, id, slot) != 0u)
                post_message_eighteen(game, self, slot, word(game, frame.at(0x20u)), &local_C);
            const u32 level = entity->slot_index;
            const Ptr<Object_08865F04_2> world = self->entry_list;
            const u32 leader = word(game, world->race_session.channel.head + level * 12u);
            if (is_value_matching(game, self->race_manager, leader, slot) != 0u &&
                word(game, frame.at(0x18u)) == 0u)
                post_message_eighteen(game, self, slot, 0u, frame.at(0x14u));
        }
        left = 0u;
    }
    return left;
}

// 0x0888D3D0 (a0 = object, a1 = a word passed on, a2 = array of halfword ids, a3 = count): for every id looks the entry up through
// 0x088DA788 (two floats at +0/+4) and, by the mode word of the 0x088DB5C4 record, probes 0x088FB0C8 / 0x088FB144 and dispatches the
// object's +0x70 (mode 1) / +0x6C (mode 2) virtual or 0x0888D088.
GT_FUNCTION(0x0888D3D0u, Class_08CC1B78_dispatch_ids_by_mode, Word, (Game &game, Ptr<Object_0888B1F8> object, u32 argument_value, Ptr<u16> ids, s32 count)) {
    GT_FRAME(0x60u);
    put(game, frame.at(0x14u), argument_value);
    // s6 = the result of 0x0889414C (its move sits in the delay slot of the next call); the 0x088DB5C4 result only goes to sp+0x10.
    const Ptr<Object_0888D3D0_record> record = func_0889414C(game, object->fC);
    const u32 probe_record = func_088DB5C4(game, object->entry_list);
    u32 result = probe_record;
    put(game, frame.at(0x10u), probe_record);
    if (count <= 0) return probe_record;
    const u32 probe = frame.at(0x10u);
    for (s32 index = 0; index != count; ++index) {
        const u32 id = ids[index];
        const Ptr<Object_0888C228_1> entry = get_slot_subobject(game, object->entry_list, id);
        const float first = entry->current_position;
        const float second = entry->previous_position;
        u32 kind = record->kind;
        if (kind == 1u) {
            if (is_mask_bit_set_2(game, object->entry_list, id) != 0u) {
                const u32 steps = get_big_endian_table_value(game, word(game, frame.at(0x14u)), 1u);
                const float step = wrap_by_period_3(game, word(game, probe), static_cast<float>(static_cast<s32>(steps)));
                const u32 hit = get_turn_orientation_2(game, word(game, probe), step, second, first);
                if (static_cast<s32>(hit) > 0) {
                    put16(game, frame.at(0u), static_cast<u16>(id));
                    put8(game, object->entry_list->race_session.channel.head, 0u);
                    call_pointer(game, object->method_table->f70, {object, word(game, frame.at(0x14u)), frame.at(0u), 1u, 0u, 0u});
                }
            }
            kind = record->kind;
        }
        result = 2u;
        if (kind == 2u) {
            const u32 steps = get_big_endian_table_value(game, word(game, frame.at(0x14u)), 0u);
            const float step = wrap_by_period_3(game, word(game, probe), static_cast<float>(static_cast<s32>(steps)));
            const u32 hit = get_turn_orientation_2(game, word(game, probe), step, second, first); result = hit;
            if (static_cast<s32>(hit) > 0) {
                put16(game, frame.at(0u), static_cast<u16>(id));
                const u32 flags = entry->crossing_slots[0u].magic;
                const u32 found = is_mask_bit_set_2(game, object->entry_list, id);
                set_value_and_update_table(game, object, entry, flags, found);
                if (found != 0u) {
                    result = check_limit_then_call_virtual(game, object, word(game, frame.at(0x14u)), id, flags, 1u);
                } else {
                    result = call_address(game, object->method_table->f6C, {object, word(game, frame.at(0x14u)), frame.at(0u), 1u, 0u, 1u}).v0;
                }
            }
        }
    }
    return result;
}

GT_FUNCTION(0x0888E7FCu, func_0888E7FC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1C48;
    return methods_08CC1C48;
}

// func_0880BEE8 with other constants:
GT_FUNCTION(0x0888E80Cu, func_0888E80C, Word, (Game &game, Ptr<Object_0888B1F8> self)) {
    self->method_table = pointer_cast<Object_0888D088_table>(methods_08CC1C48);
    return methods_08CC1C48;
}

// func_0889DD94 with other constants:
GT_FUNCTION(0x0888EB6Cu, func_0888EB6C, Word, (Game &game, Ptr<Object_0888EB6C> self)) {
    return func_0888FC14(game, address_of(self->f8));
}

GT_FUNCTION(0x0888EB74u, func_0888EB74, Word, (Game &game, Ptr<Object_0885CCDC_2> self)) {
    return self->answer->f1D0;
}

GT_FUNCTION(0x0888EB80u, func_0888EB80, Void, (Game &game, Ptr<Object_0888EB80> self)) {
    release_loaded_objects(game, self->loaded_objects);
}

GT_FUNCTION(0x0888EB88u, func_0888EB88, Word, (Game &game, Ptr<Object_0888EB88> self)) {
    return func_0888EB6C(game, self->f0);
}

GT_FUNCTION(0x0888EB90u, func_0888EB90, Word, (Game &game, Ptr<Object_0888EB90> self)) {
    return self->f0->f0;
}

GT_FUNCTION(0x0888EB9Cu, func_0888EB9C, Word, (Game &game, Ptr<Object_0888EB9C> self)) {
    return self->f0 + static_cast<std::uint32_t>(8);
}

GT_FUNCTION(0x0888EBA8u, func_0888EBA8, Word, (Game &game, Ptr<Object_0888EBA8> self, u32 index)) {
    const Ptr<Object_0888EBA8_inner> inner = self->inner;
    return inner->results + index * 32u;
}

GT_FUNCTION(0x0888EBBCu, func_0888EBBC, Word, (Game &game, Ptr<Object_0888EBBC> self)) {
    return self->f0 + static_cast<std::uint32_t>(392);
}

GT_FUNCTION(0x0888EBC8u, func_0888EBC8, Word, (Game &game, Ptr<Object_0888EBC8> self)) {
    return self->f0 + static_cast<std::uint32_t>(400);
}

GT_FUNCTION(0x0888EBD4u, func_0888EBD4, Word, (Game &game, Ptr<Object_0888EBD4> self)) {
    return self->f0 + static_cast<std::uint32_t>(408);
}

GT_FUNCTION(0x0888EBE0u, func_0888EBE0, Word, (Game &game, Ptr<Object_0885CCDC_2> self, u32 index)) {
    const Ptr<Object_0888EBE0_answer> answer = self->answer;
    return answer->f1A0[index];
}

// 0x0888EC10 (a0 = a pair of output words): allocates and initialises a 0x1D8-byte object (output word 0), and hands out
// the shared singleton at 0x08D75E90, built once behind the guard byte at 0x08D75E88 (output word 1). v0 is 0x08D70000 when the
// singleton already exists, else the guard's last call.
GT_FUNCTION(0x0888EC10u, create_object_and_get_singleton, Void, (Game &game, Ptr<Object_0888EC10> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0888EC10_object> object = static_cast<u32>(operator_new(game, 0x1D8u));
    Class_08CC36F8_construct(game, address_of(object->f188));
    Class_08CC1DD8_construct(game, address_of(object->f190));
    Class_08CC1DA8_construct_2(game, address_of(object->f198));
    object->f0 = 0u;
    gt_libc_memset(game, address_of(object->f8), 0u, 0x178u);
    object->f180 = 0u;
    object->f184 = 0u;
    for (u32 index = 0u; index != 4u; ++index) object->f1A0[index] = 0u;
    for (u32 row = 0u; row != 4u; ++row) {
        for (u32 column = 0u; column != 2u; ++column) put(game, object + 0x1B0u + row * 8u + column * 4u, 0u);
    }
    object->f1D0 = 0xFFFFFFFFu;
    object->f1D4 = 0u;
    out->f0 = object;
    constexpr u32 kGuard = &g_singleton_object_is_ready;
    constexpr u32 kSingleton = &g_singleton_object;
    const bool build = u8_at(game, kGuard) == 0u && static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u;
    if (build) {
        put(game, kSingleton, methods_08CC1D18);
        cxa_guard_release(game, kGuard);
    }
    out->singleton = kSingleton;
}

// load_replay_data_through_holder(holder) -> load_replay_records_and_car_parameters(holder->+0).
GT_FUNCTION(0x0888F374u, load_replay_data_through_holder, Word, (Game &game, Ptr<Object_0888F374> holder, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    return load_replay_records_and_car_parameters(game, holder->f0, first, second);
}

// func_0888F3CC with other constants:
GT_FUNCTION(0x0888F3C0u, func_0888F3C0, Void, (Game &game, Ptr<Object_0888F3C0> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x0888F3CCu, func_0888F3CC, Void, (Game &game, Ptr<Object_0888F3CC> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x0888F3D8u, func_0888F3D8, Void, (Game &)) {
}

GT_FUNCTION(0x0888F3E0u, func_0888F3E0, Void, (Game &)) {
}

// 0x0888F3E8: a size computed from a series of getters. In the original each result is moved into its register in the delay
// slot of the *next* call, so the names below follow the call order (`result_n` is the n-th call's result).
GT_FUNCTION(0x0888F3E8u, compute_required_buffer_size, Word, (Game &game, u32, Ptr<Object_08865F04_2> argument_1, u32 argument_2, u32 argument_3)) {
    GT_FRAME(0x40u);
    const u32 result_0 = func_088DA160(game, argument_1);
    const u32 result_1 = count_unmasked_cars(game, argument_1);
    const u32 result_2 = func_088D4800(game);
    const u32 result_3 = get_total_size(game);
    const u32 result_4 = func_08894020(game);
    const u32 result_5 = func_08893DBC(game, argument_2);
    const u32 result_6 = func_088A1978(game);
    const u32 result_7 = func_088A6C78(game);
    const u32 result_8 = get_size_aligned_to_sixteen(game);
    const u32 result_9 = func_088D06A4(game);
    const u32 result_10 = compute_aligned_total_size(game);
    const u32 result_11 = func_088975C8(game);
    const u32 result_12 = get_aligned_size(game);
    const u32 linear = (((result_0 + argument_3) << 1) + result_1) << 4;
    const u32 base = linear + (result_2 + result_3) + result_4 + result_5 + result_6;
    const u32 scaled = base + result_0 * (result_9 + (result_7 + result_8)) + result_10;
    return (scaled + result_1 * (result_11 + result_12) + 0x1A7u) & ~0xFu;
}

GT_FUNCTION(0x0888F530u, func_0888F530, Void, (Game &game, Ptr<Object_0888F530> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x0888F53Cu, func_0888F53C, Void, (Game &game, Ptr<Object_0888F53C> self, Ptr<Object_0888F53C_1> second, u32 first)) {
    self->f4 = first;
    self->header = second;
}

GT_FUNCTION(0x0888F548u, func_0888F548, Word, (Game &game, Ptr<Object_0888F53C> self)) {
    return self->header;
}

GT_FUNCTION(0x0888F550u, func_0888F550, Word, (Game &game, Ptr<Object_0888F550> self)) {
    return self->f0;
}

GT_FUNCTION(0x0888FC14u, func_0888FC14, Word, (Game &game, Ptr<Object_0888FC14> record)) {
    return (__builtin_bswap32(record->f8) ^ 0x64u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x0888FDE4u, get_entry_count, Word, (Game &game, u32 self)) {
    Ptr<Object_0888FDE4_answer> answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = func_0888F550(game, self);
    }
    return __builtin_bswap32(answer->entry_count);
}

GT_FUNCTION(0x0888FE08u, func_0888FE08, Word, (Game &game, Ptr<Object_0888FE08> self, Ptr<u32> out)) {
    const u32 aligned = (__builtin_bswap32(self->fC) + 0xFu) & ~0xFu;
    *out = __builtin_bswap32(self->f0) - aligned;
    const u32 next = self->next;
    self->f0 = __builtin_bswap32(aligned);
    return aligned + __builtin_bswap32(next);
}

GT_FUNCTION(0x0888FE40u, func_0888FE40, Word, (Game &game, Ptr<Object_0888FE40> self, Ptr<u32> out)) {
    const u32 aligned = (__builtin_bswap32(self->fC) + 0xFu) & ~0xFu;
    *out = __builtin_bswap32(self->f0) - aligned;
    const u32 next = self->next;
    self->f0 = __builtin_bswap32(aligned);
    return aligned + __builtin_bswap32(next);
}

// self = self, a1 = key: 0x0888F550 gives the header in v0 (its +0xD8 count and +0xDC table are big-endian words); the entry at
// table + key*32 is tested first when key < count, else the table is scanned in order for a big-endian word equal to key. v0 = the entry
// found (its address) or 0.
GT_FUNCTION(0x0888FEF0u, find_entry_by_id, Word, (Game &game, u32 self, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0888FEF0_answer> header = func_0888F550(game, self);
    const u32 count = __builtin_bswap32(header->entry_count);
    const Ptr<Object_0888FEF0_current> table = __builtin_bswap32(header->table);
    if (static_cast<s32>(key) < static_cast<s32>(count)) {
        const Ptr<Object_0888FEF0_current> entry = table + (key << 5);
        if (key == __builtin_bswap32(entry->entry_id)) {
            return entry;
        }
    }
    Ptr<Object_0888FEF0_current> result = 0u;
    Ptr<Object_0888FEF0_current> cursor = table;
    u32 visited = 0u;
    while (static_cast<s32>(visited) < static_cast<s32>(count)) {
        const Ptr<Object_0888FEF0_current> current = cursor;
        ++visited;
        ++cursor;
        if (key == __builtin_bswap32(current->entry_id)) {
            result = current;
            break;
        }
    }
    return result;
}

} // namespace gt::game
