// Functions from 0885C000 on, in address order.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x0885C0D4: j 0x08864A74; lw member, 0x4(member)
GT_FUNCTION(0x0885C0D4u, func_0885C0D4, Void, (Game &game, Ptr<Object_0885C0D4> member)) {
    tear_down_state(game, member->state);
}

GT_FUNCTION(0x0885C0DCu, RaceOperator_representative_slot_id, Word, (Game &game, Ptr<Object_0885C0DC> self)) {
    return self->f0->f10;
}

// A tail call with the table's element at `element` (0x188 table units each).
GT_FUNCTION(0x0885C1D0u, set_driver_parameter, Void, (Game &game, Ptr<Object_0885C1D0> self, u32 element, u32 row, Ptr<Object_0885C1D0_3> source)) {
    const Ptr<Object_0885C1D0_holder> holder = self->holder;
    const Ptr<Object_0885D868> table = holder->driver_parameter_table;
    set_row_cell(game, table + element * 56u * 7u, row, source);
}

// 0x0885C1FC (operator_object, driver_index = index, a2 = base): v0 = the byte at a2 + word(word(operator_object)) + driver_index * 392 + 0x40. The index arithmetic is
// the original's (`sll` by 6 and 3, `subu` -> 56, `sll` by 3, `subu` -> 392), all unsigned.
GT_FUNCTION(0x0885C1FCu, RaceOperator_check_valid_driver, Word, (Game &game, Ptr<Object_0885C1FC> operator_object, u32 driver_index, u32 base)) {
    const Ptr<Object_0885C1FC_table> table = operator_object->driver_table;
    const u32 times56 = (driver_index << 6) - (driver_index << 3);
    const u32 first = table->f0;
    const u32 offset = (times56 << 3) - times56 + first;
    return u8_at(game, base + offset + 0x40u);
}

GT_FUNCTION(0x0885C2B4u, func_0885C2B4, Word, (Game &game, Ptr<Object_0885C2B4> self)) {
    return self->f0->f4;
}

GT_FUNCTION(0x0885C2C0u, func_0885C2C0, Word, (Game &game, Ptr<Object_0885C2C0> self, u32 index)) {
    return get_record_link_index(game, self->f4, index);
}

GT_FUNCTION(0x0885C368u, RaceOperator_set_expand_memory, Void, (Game &game, Ptr<Object_0885C368> self, u32 value)) {
    const Ptr<Object_0885C368_answer> answer = self->answer;
    answer->expand_memory = static_cast<u8>(value);
}

// Batch 152 rows (tools.family_rows).
GT_FUNCTION(0x0885C374u, RaceOperator_expand_memory, Word, (Game &game, Ptr<Object_0885C374> self)) {
    const Ptr<Object_0885C374_kept_v1> inner = self->inner;
    return inner->expand_memory;
}

GT_FUNCTION(0x0885C398u, RaceOperator_get_memory_assign_many_players, Word, (Game &game, Ptr<Object_0885C398> self)) {
    return self->memory_assign_base + static_cast<std::uint32_t>(284);
}

GT_FUNCTION(0x0885C3A4u, RaceOperator_get_memory_assign_expand_memory, Word, (Game &game, Ptr<Object_0885C3A4> self)) {
    return self->memory_assign_base + static_cast<std::uint32_t>(172);
}

GT_FUNCTION(0x0885C3B0u, RaceOperator_get_memory_assign_without_replay, Word, (Game &game, Ptr<Object_0885C3B0> self)) {
    return self->memory_assign_base + static_cast<std::uint32_t>(200);
}

GT_FUNCTION(0x0885C3BCu, RaceOperator_get_memory_assign_for_replay, Word, (Game &game, Ptr<Object_0885C3BC> self)) {
    return self->memory_assign_base + static_cast<std::uint32_t>(228);
}

// reset_race(self): under the lock at self+8, reset_race_services(self->+4), then RaceOperator_clear(self); self->+0->+0x30 and
// +0x34 are cleared and eight 8-byte entries at +0x38 store -1 in both words. v0 is the last entry's address.
GT_FUNCTION(0x0885C538u, reset_race, Word, (Game &game, Ptr<Object_0885C3C8> self)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self + 8u);
    reset_race_services(game, self->f4);
    gt_libc_page_heap_heap_unlock(game, self + 8u);
    RaceOperator_clear(game, self);
    self->first_owner->f30 = 0u;
    self->first_owner->f34 = 0u;
    u32 address = 0u;
    for (u32 i = 0u; i != 8u; ++i) {
        address = self->first_owner + i * 8u;
        put(game, address + 0x38u, 0xFFFFFFFFu);
        put(game, address + 0x3Cu, 0xFFFFFFFFu);
    }
    return address;
}

// Constructs the object by allocating its top block, four 0x188-byte slots and the four handlers, then tail-calls
// RaceOperator_clear on it.
GT_FUNCTION(0x0885C704u, construct_race_operator_with_handlers, Word, (Game &game, Ptr<Object_0885C3C8> self)) {
    GT_FRAME(0x20u);
    self->f4 = 0u;
    LightMutex_create(game, address_of(self->light_mutex));
    const Ptr<Object_0885C3C8_first_owner> block = static_cast<u32>(operator_new(game, 0x138u));
    self->first_owner = block;
    gt_libc_memset(game, pointer_cast<u8>(block), 0u, 0x138u);
    const Ptr<Object_0885C3C8_first_owner> owner = self->first_owner;  // read after the memset and before the allocation
    const Ptr<Object_0885C704_table> table = static_cast<u32>(operator_new_array(game, 0x628u));
    table->count = 4u;
    const Ptr<Object_0885D720> slots = address_of(table->slots);
    for (u32 i = 0u; i != 4u; ++i) {
        reset_record_pair_entries(game, slots + i * 0x188u);
    }
    owner->entries = slots;
    self->first_owner->helper = 0u;
    const Ptr<Object_0885C3C8_first_owner> result_holder = self->first_owner;
    const Ptr<Object_08B0980C> source = func_08B0979C(game);
    const u32 result = func_08B0980C(game, source);
    result_holder->f8C = result;
    {
        const Ptr<Object_0885C3C8_first_owner> holder = self->first_owner;
        const Ptr<Object_08861CB0_1> handler = static_cast<u32>(operator_new(game, 8u));
        Class_08CC36F8_construct(game, handler);
        holder->handler = handler;
    }
    {
        const Ptr<Object_0885C3C8_first_owner> holder = self->first_owner;
        const u32 handler = static_cast<u32>(operator_new(game, 8u));
        Class_08CC1DD8_construct(game, handler);
        holder->f80 = handler;
    }
    {
        const Ptr<Object_0885C3C8_first_owner> holder = self->first_owner;
        const Ptr<Object_08893D08> handler = static_cast<u32>(operator_new(game, 8u));
        Class_08CC1DA8_construct_2(game, pointer_cast<Object_08890418_1>(handler));
        holder->f84 = handler;
    }
    {
        const Ptr<Object_0885C3C8_first_owner> holder = self->first_owner;
        const Ptr<Object_088D43A8> handler = static_cast<u32>(operator_new(game, 0x88u));
        reset_records_and_fields(game, handler);
        holder->f88 = handler;
    }
    const Ptr<Object_0885C3C8_first_owner> inner = self->first_owner;
    inner->f28 = 0xFFFFFFFFu;
    inner->f2C = 0u;
    frame.close();
    return RaceOperator_clear(game, self);
}

GT_FUNCTION(0x0885C848u, push_series_course_code, Word, (Game &game, Ptr<Object_0885C848> holder, u32, u32 value, u32 code_high)) {
    const Ptr<Object_0885C848_again> table = holder->series_course_code_table;
    const s32 count = static_cast<s32>(table->count);
    u32 stored = 0u;
    if (count < 8) {
        table->course_codes[count].f0 = value;
        stored = 1u;
        table->course_codes[count].f4 = code_high;
        const Ptr<Object_0885C848_again> again = holder->series_course_code_table;
        again->count += 1u;
    }
    return stored;
}

// 0x0885C8A8 (a0 = this): under the lock at this+8 (0x08B344E0 / 0x08B3457C), for each record of 0x188 bytes in the list at *this whose
// id (+0x1C) is not -1, a frame object is built (0x088A79AC(frame, 0)), 0x08861C2C(this->+4, id, frame) runs and the frame object is
// released with 0x088A7548; then 0x0885C3C8(this).
GT_FUNCTION(0x0885C8A8u, withdraw_all_entries, Word, (Game &game, Ptr<Object_0885C3C8> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0881AFA0_1, local_0, 0u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->light_mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    Ptr<Object_0885C3C8_first_owner> list = self->first_owner;
    if (static_cast<s32>(list->entry_count) > 0) {
        s32 index = 0;
        u32 offset = 0u;
        do {
            const u32 id = word(game, list->entries + offset + 0x1Cu);
            ++index;
            offset += 0x188u;
            if (id != 0xFFFFFFFFu) {
                create_car_parameter(game, &local_0, 0u);
                withdraw_entry_and_copy_car(game, self->f4, id, &local_0);
                release_info_and_object(game, &local_0);
                list = self->first_owner;
            }
        } while (index < static_cast<s32>(list->entry_count));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return RaceOperator_clear(game, self);
}

GT_FUNCTION(0x0885CB60u, get_account_slot_id, Word, (Game &game, Ptr<Object_0885CB60> self, s32 index)) {
    if (index < 0) return 0xFFFFFFFFu;
    const Ptr<Object_0885CB60_list> list = self->account_slot_list;
    if (index < static_cast<s32>(list->count))
        return list->entries[index].f1C;
    return 0xFFFFFFFFu;
}

// 0x0885D07C (a0 = the owner): walks the parameter records of 0x0885EA04 (0x188 bytes each, the byte at +0x16 enabling
// one, the identifier at +0x1C minus one meaning "none", the value at +0x20 minus one meaning "the identifier") and
// passes each to 0x0885EA04(owner's word at +4, identifier, value). The offset advances before the identifier is
// tested, and a "none" identifier leaves the container register as it was.
GT_FUNCTION(0x0885D07Cu, set_unset_entries_from_records, Word, (Game &game, Ptr<Object_0885D07C> owner)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    Ptr<Object_0885D07C_container> container = owner->container;
    const s32 count = static_cast<s32>(container->count);
    if (count <= 0) return static_cast<u32>(count);
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const Ptr<Object_0885D07C_record> record = container->records + offset;
        ++index;
        const bool enabled = record->is_enabled != 0u;
        offset += 0x188u;
        if (enabled) {
            const u32 identifier = record->identifier;
            if (identifier != 0xFFFFFFFFu) {
                const u32 parameter = record->f20;
                const u32 value = parameter == 0xFFFFFFFFu ? identifier : parameter;
                set_entry_if_unset(game, owner->f4, identifier, value);
                container = owner->container;
            }
        }
        const u32 answer = static_cast<s32>(index) < static_cast<s32>(container->count) ? 1u : 0u;
        result = answer;
        if (answer == 0u) break;
    }
    return result;
}

// Counts the entries of the table at *self (count at +4, entries of 0x188 bytes) whose byte at +0x15 is zero; 0 when the count is not positive.
GT_FUNCTION(0x0885D210u, RaceOperator_checked_in_car_num, Word, (Game &game, Ptr<Object_0885D210> self)) {
    const Ptr<Object_0885D210_table> table = self->checked_in_car_table;
    const s32 count = static_cast<s32>(table->count);
    u32 zeros = 0u;
    if (count > 0) {
        Ptr<Object_0885D210_entry> entry = table->entries;
        for (s32 i = 0; i < count; ++i) {
            if (entry->f15 < 1u) zeros += 1u;
            ++entry;
        }
    }
    return zeros;
}

GT_FUNCTION(0x0885D248u, RaceOperator_exist_spectator, Word, (Game &game, Ptr<Object_0885D248> handle)) {
    const Ptr<Object_0885D248_list> list = handle->spectator_list;
    const s32 count = static_cast<s32>(list->count);
    if (count <= 0) {
        return 0u;
    }
    const Ptr<Object_0885D248_base> base = list->base;
    u32 found = base->has_spectator != 0u ? 1u : 0u;
    Ptr<Object_0885D248_cursor> cursor = base + 0x19Du;
    for (s32 index = 1; found == 0u && index != count; ++index, ++cursor)
        if (cursor->has_spectator != 0u) found = 1u;
    return found;
}

// 0x0885D2C8 (a0 = self): destroys the elements at +0x158/+0x128, +0xE8/+0xB8 and +0x88/+0x58 under the conditions of the
// original, and tail-calls release_info_and_object on the +0x50 member.
GT_FUNCTION(0x0885D2C8u, func_0885D2C8, Word, (Game &game, Ptr<Object_0885D2C8> self)) {
    u32 element_cursor = self + 0x128u;
    {
        GT_FRAME(0x20u);
        if (element_cursor != 0u && element_cursor != self + 0x188u) {
            Ptr<Object_08866510_4> address = address_of(self->f158);
            release_held_object_2(game, address);
            release_held_object_2(game, address - 0x30u);
        }
        element_cursor = release_info_and_object(game, address_of(self->second_car_parameter));
        const u32 middle_elements = self + 0xB8u;
        if (middle_elements != 0u) {
            element_cursor = self + 0x58u;
            if (middle_elements != self + 0x118u) {
                Ptr<Object_08866510_4> address = address_of(self->fE8);
                release_held_object_2(game, address);
                release_held_object_2(game, address - 0x30u);
            }
        }
        if (element_cursor != 0u && element_cursor != middle_elements) {
            Ptr<Object_08866510_4> address = address_of(self->f88);
            release_held_object_2(game, address);
            release_held_object_2(game, address - 0x30u);
        }
    }
    return release_info_and_object(game, address_of(self->first_car_parameter));
}

// 0x0885D3A0 (a0 = object): destroys the two-element arrays at +0x158/+0x128, runs 0x088A7548 on +0x120, the
// two-element arrays at +0xE8/+0xB8 (when present and not empty) and +0x88/+0x58, and goes on in 0x088A7548 with
// +0x50.
GT_FUNCTION(0x0885D3A0u, func_0885D3A0, Void, (Game &game, Ptr<Object_0885D3A0> self)) {
    GT_FRAME(0x20u);
    if (self + 0x128u != 0u && self + 0x128u != self + 0x188u) {
        release_held_object_2(game, self + 0x188u - 0x30u);
        release_held_object_2(game, address_of(self->held_object));
    }
    const Ptr<Object_08866510_4> middle_end = address_of(self->middle_end);
    release_info_and_object(game, address_of(self->second_car_parameter));
    if (middle_end != 0u && middle_end != self + 0x118u) {
        release_held_object_2(game, self + 0x118u - 0x30u);
        release_held_object_2(game, middle_end);
    }
    if (self + 0x58u != 0u && self + 0x58u != middle_end) {
        release_held_object_2(game, middle_end - 0x30u);
        release_held_object_2(game, middle_end - 0x30u - 0x30u);
    }
    frame.close();
    release_info_and_object(game, address_of(self->first_car_parameter));
}

GT_FUNCTION(0x0885D478u, func_0885D478, Void, (Game &game, Ptr<Object_0885D478> self, u32 value)) {
    self->entry_value = value;
}

GT_FUNCTION(0x0885D508u, set_slot, Void, (Game &game, Ptr<Object_0885D508> self, u32 slot)) {
    self->slot = slot;
    self->f4C = (slot == 0xFFFFFFFFu ? 3u : 1u);
}

GT_FUNCTION(0x0885D54Cu, func_0885D54C, Word, (Game &game, Ptr<Object_0885D4CC> self)) {
    const u32 flag = self->is_enabled;
    return flag != 0u ? self + 0x120u : 0u;
}

GT_FUNCTION(0x0885D55Cu, func_0885D55C, Word, (Game &game, Ptr<Object_0885D55C> self)) {
    const u32 flag = self->f16;
    return flag != 0u ? self + 0x50u : 0u;
}

GT_FUNCTION(0x0885D56Cu, get_account_driver_parameter_2, Word, (Game &game, Ptr<Object_0885D4CC> self, s32 index)) {
    Ptr<Object_088661B8_5> entry = 0u;
    if (self->is_enabled != 0u && index >= 0 && index < 2) {
        if (self->flags[index] != 0u) entry = address_of(self->row_parameters[index]);
    }
    return entry;
}

// 0x0885D5E0: sets up the object at a0: its first four bytes are the constant at 0x08C9F588; CarParameter_clear runs on +0x50 and +0x120;
// the flags and -1 words at +0x15..+0x30 are set and gt_libc_memset clears +0x4..+0x14; then CarDriverParameter_set_default runs on the two entries at
// +0x58 and +0x128 (stride 0x30), with the flag bytes at +0x40 and the words at +0x44, and on two entries from +0xB8 with words at +0x118.
GT_FUNCTION(0x0885D5E0u, initialize_record, Word, (Game &game, Ptr<Object_0885D5E0> object)) {
    GT_FRAME(0x30u);
    for (u32 i = 0; i < 4u; ++i) object->f0[i] = table_record_initial_data[i];
    CarParameter_clear(game, address_of(object->first_car_parameter));
    CarParameter_clear(game, address_of(object->second_car_parameter));
    object->f15 = 1u;
    object->f30 = 0xFFFFFFFFu;
    object->f16 = 0u;
    object->f17 = 0u;
    object->f1C = 0xFFFFFFFFu;
    object->f20 = 0xFFFFFFFFu;
    object->f24 = 0xFFFFFFFFu;
    object->f28 = 0u;
    object->f4C = 0u;
    object->f2C = 0xFFFFFFFFu;
    object->f18 = 0u;
    u32 result = gt_libc_memset(game, address_of(object->f4), 0u, 0x11u);
    Ptr<Object_0889793C> entryA = address_of(object->entry_a);
    Ptr<Object_0889793C> entryB = address_of(object->entry_b);
    u32 flag = object;
    u32 flagWord = object;
    for (u32 i = 0; i < 2u; ++i) {
        CarDriverParameter_set_default(game, entryA);
        result = CarDriverParameter_set_default(game, entryB);
        ++entryA;
        put8(game, flag + 0x40u, 0u);
        ++entryB;
        flag += 1u;
        put(game, flagWord + 0x44u, 0xFFFFFFFFu);
        flagWord += 4u;
    }
    Ptr<Object_0889793C> entryC = address_of(object->entry_c);
    u32 cell = object;
    for (u32 i = 0; i < 2u; ++i) {
        result = CarDriverParameter_set_default(game, entryC);
        ++entryC;
        put(game, cell + 0x118u, 0xFFFFFFFFu);
        cell += 4u;
    }
    return result;
}

// 0x0885D7C4 (a0 = self): clears self+0x4C, runs 0x088A79AC on +0x50 and 0x08897B8C on two 0x30-byte slots from +0x58
// and from +0xB8, 0x088A79AC on +0x120, 0x08897B8C on two slots from +0x128, then tail-calls 0x0885D5E0(self).
GT_FUNCTION(0x0885D7C4u, construct_record_pair_entries, Word, (Game &game, Ptr<Object_0885D7C4> self)) {
    GT_FRAME(0x10u);
    self->f4C = 0u;
    create_car_parameter(game, address_of(self->first_car_parameter), 0u);
    for (u32 i = 0; i < 2u; ++i) Class_08CC1FF0_construct(game, address_of(self->f58[i]));
    for (u32 i = 0; i < 2u; ++i) Class_08CC1FF0_construct(game, address_of(self->f58[i + 2u]));
    create_car_parameter(game, address_of(self->second_car_parameter), 0u);
    for (u32 i = 0; i < 2u; ++i) Class_08CC1FF0_construct(game, address_of(self->f128[i]));
    frame.close();
    return initialize_record(game, pointer_cast<Object_0885D5E0>(self));
}

GT_FUNCTION(0x0885D9C8u, clear_entry, Void, (Game &game, Ptr<Object_0885D478> record, u32 which)) {
    const u32 answer = (which << 2) + record;
    const Ptr<Object_0885D9C8_next_a1> indexed_record = which + record;
    const u32 value = 0xFFFFFFFFu;
    put(game, answer + 0x44u, value);
    indexed_record->f40 = 0u;
}

GT_FUNCTION(0x0885DAB0u, copy_three_char_string, Void, (Game &game, Ptr<u8> self, Ptr<u8> source)) {
    u32 length = 0u;
    {
        GT_FRAME(0x10u);
        length = gt_libc_strlen(game, source);
        for (u32 offset = 0u; offset < 4u; ++offset) self[offset] = 0u;
    }
    libc_strncpy(game, self, source, static_cast<s32>(length) < 3 ? length : 3u);
}

GT_FUNCTION(0x0885DB04u, reset_entries_and_set_flags, Void, (Game &game, Ptr<Object_0885D480> self)) {
    self->f17 = 1u;
    self->f24 = 0xFFFFFFFFu;
    self->f16 = 1u;
    self->f15 = 0u;
    self->pending = 0xFFFFFFFFu;
    self->f20 = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 2u; ++index) {
        self->f40[index] = 0u;
        self->f44[index] = 0xFFFFFFFFu;
    }
}

GT_FUNCTION(0x0885DD1Cu, set_car_parameter, Void, (Game &game, Ptr<Object_0885DD1C> self, Ptr<Object_0881AFA0_1> source_parameter)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0881AFA0_1> first = address_of(self->source_car_parameter);
    CarParameter_deep_copy(game, first, source_parameter);
    const u32 answer = self->answer;
    if (answer == 0u) {
        CarParameter_deep_copy(game, address_of(self->car_parameter), first);
        self->answer = 1u;
    }
}

// clear_record_table(this): 192 bytes from +0x3E90 cleared (gt_libc_memset), then 8 records of 24 bytes there get the bytes +8 and
// +9 = -1 and the half +0xA = 1.
GT_FUNCTION(0x0885DD70u, clear_record_table, Void, (Game &game, Ptr<Object_0885DD70> self)) {
    const Ptr<Object_0885DD70_base> base = address_of(self->record_table);
    {
        GT_FRAME(0x10u);
        (void)gt_libc_memset(game, address_of(base->f0), 0u, 192u);
    }
    for (u32 k = 0u; k < 8u; ++k) {
        base[k].f8 = 0xFFu;
        base[k].f9 = 0xFFu;
        base[k].fA = 1u;
    }
}

// Tail calls with a constant argument.
GT_FUNCTION(0x0885DDC8u, func_0885DDC8, Word, (Game &game)) {
    return find_value_or_default(game, 0u);
}

GT_FUNCTION(0x0885DDD0u, func_0885DDD0, Word, (Game &game)) {
    return func_0885DDC8(game);
}

GT_FUNCTION(0x0885DE94u, construct_class_08, Word, (Game &game, Ptr<Object_0885DE94> owner, u32, u32 argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088947F8> block = static_cast<u32>(operator_new(game, 0x60u));
    Class_08CC1EA0_construct_2(game, block, owner->f5F4, argument_value);
    return block;
}

GT_FUNCTION(0x0885DEE8u, func_0885DEE8, Word, (Game &game, Ptr<Object_0885DE94> owner, u32 first, u32 argument_value)) {
    return construct_class_08(game, owner, first, argument_value);
}

// create_object with other constants:
GT_FUNCTION(0x0885DEF0u, construct_class_08_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0889464C> object = static_cast<u32>(operator_new(game, 88u));
    (void)Class_08CC1E08_construct_2(game, object);
    return object;
}

GT_FUNCTION(0x0885DFDCu, func_0885DFDC, Void, (Game &)) {
}

// 0x0885DFF4
GT_FUNCTION(0x0885DFF4u, rebuild_entry_car_parameter, Void, (Game &game, Ptr<Object_0885DFF4> self, u32 index, Ptr<Object_0881AFA0_1> argument_a, u32 argument_b_word)) {
    GT_FRAME(0xD0u);
    const u32 argument_b = argument_b_word & 0xFFu;
    const u32 entry_offset = index * 0x50u + 0x4120u;
    const Ptr<Object_0885DFF4_entry> entry = self + entry_offset;
    if (entry->f18 == 0u) {
        GT_LOCAL(Object_0881AFA0_1, workspace, 0u);
        const u32 pair_value = frame.at(0x8u);
        const u32 first = frame.at(0x40u);
        const u32 end = frame.at(0xA0u);
        create_car_parameter(game, &workspace, 0u);
        for (Ptr<Object_08866510_4> part = first; part != end; ++part) Class_08CC1FF0_construct(game, part);
        load_parameters_from_record_2(game, entry->record_data, entry->f48, pair_value, pointer_cast<Object_08866510_3>(&workspace), first);
        const Ptr<Object_0881AFA0_1> resolved = set_up_indexed_car_record(game, self->f5B0, index, argument_a, argument_b);
        CarParameter_deep_copy(game, &workspace, resolved);
        const u32 flag = static_cast<u32>(static_cast<s8>(u8_at(game, frame.at(0x12u))));
        build_driver_parameters_from_record(game, address_of(entry->record_data->driver_parameters), entry->f48, pair_value, pointer_cast<Object_088661B8_3>(&workspace), flag, first);
        const u32 record = static_cast<u32>(entry->record_index);
        set_car_parameter(game, self->car_parameter_records->f0 + record * 0x188u, &workspace);
        for (Ptr<Object_08866510_4> part = end - 0x30u;; --part) {
            release_held_object_2(game, part);
            if (part == first) break;
        }
        release_info_and_object(game, &workspace);
    }
}

GT_FUNCTION(0x0885E170u, is_busy_3, Word, (Game &game, Ptr<Object_0885E170> self)) {
    const Ptr<Object_08865F04_2> object = self->f5AC;
    GT_FRAME(0x10u);
    return is_busy(game, object);
}

GT_FUNCTION(0x0885E18Cu, func_0885E18C, Void, (Game &game, u32, u32 value)) {
    func_0890AE5C(game, value);
}

// Builds a temporary from a2, hands its text to a1's object, and destroys it.
GT_FUNCTION(0x0885E194u, read_header_from_source, Void, (Game &game, u32, u32 target, Ptr<Object_0885E194_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B088AC, temporary, 0u);
    func_08B08B1C(game, pointer_cast<Object_08B08AE0>(&temporary));
    func_08B08D30(game, pointer_cast<Object_08B08D30>(&temporary), source);
    const u32 text = func_08B08AC0(game, pointer_cast<Object_08B089DC>(&temporary));
    read_header_from_buffer(game, target, text);
    delete_held_object(game, &temporary);
}

// set_driving_line_disp_flag(this, a, flag): set_entry_flag(get_driving_line_disp_flags(...), a, flag as a byte) (tail call).
GT_FUNCTION(0x0885E1F0u, set_driving_line_disp_flag, Void, (Game &game, u32, u32 a, u32 display_flag)) {
    const u32 flag = display_flag & 255u;
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_driving_line_disp_flags(game);
    }
    set_entry_flag(game, value, a, flag);
}

// 0x0885E298 (a1 = the second argument, kept in s0): v0 = func_088C97B4(get_forwarded_static_instance(a0, a1), s0).
GT_FUNCTION(0x0885E298u, call_on_static_instance, Word, (Game &game, u32, u32 saved)) {
    GT_FRAME(0x10u);
    get_forwarded_static_instance(game);
    return func_088C97B4(game);
}

// func_088852C4 with other constants:
GT_FUNCTION(0x0885E2C8u, func_0885E2C8, Void, (Game &game, Ptr<Object_0885E2C8> first, u32 second)) {
    (void)first;
    (void)second;
    func_088DB7F8(game, first->f5AC, second & 0xFFu);
}

// replace_own_font_entry with other constants:
GT_FUNCTION(0x0885E2D4u, func_0885E2D4, Word, (Game &game, Ptr<Object_0885E2D4> self)) {
    GT_FRAME(0x10u);
    return func_088DB800(game, self->f5AC);
}

GT_FUNCTION(0x0885E2F0u, func_0885E2F0, Word, (Game &game, Ptr<Object_0885E2F0> self)) {
    return func_088DB808(game, self->f5AC);
}

// Templates of their families (pending members; the other members are the batch 165 rows below).
GT_FUNCTION(0x0885E2F8u, func_0885E2F8, Word, (Game &)) {
    return &g_script_binding_record;
}

GT_FUNCTION(0x0885E304u, func_0885E304, Void, (Game &)) {
}

GT_FUNCTION(0x0885E30Cu, func_0885E30C, Void, (Game &)) {
}

GT_FUNCTION(0x0885E314u, func_0885E314, Void, (Game &game, u32 self, float first, float second, float third, float fourth, float fifth)) {
    set_five_floats(game, first, second, third, fourth, fifth);
}

GT_FUNCTION(0x0885E3FCu, func_0885E3FC, Word, (Game &game, Ptr<Object_0885E3FC> self)) {
    return self->f0->f90;
}

GT_FUNCTION(0x0885E408u, func_0885E408, Word, (Game &game, Ptr<Object_0885E408> self)) {
    return self->f0->f94;
}

GT_FUNCTION(0x0885E414u, func_0885E414, Void, (Game &game, Ptr<Object_0885E414> self)) {
    clear_record_table(game, self->record_table);
}

GT_FUNCTION(0x0885E41Cu, func_0885E41C, Word, (Game &game, Ptr<Object_0885E41C> self, u32 first, u32 key_low, u32 key_high)) {
    return find_or_reuse_entry(game, self->owner, first, key_low, key_high);
}

GT_FUNCTION(0x0885E4ACu, func_0885E4AC, Void, (Game &game, Ptr<Object_0885E4AC> self)) {
    func_088916C0(game, address_of(self->state->f3F80));
}

GT_FUNCTION(0x0885E4B8u, func_0885E4B8, Word, (Game &game, Ptr<Object_0885E41C> self)) {
    const Ptr<Object_0885DDD8> answer = self->owner;
    return func_088DA160(game, answer->race_parameters);
}

GT_FUNCTION(0x0885E4C4u, func_0885E4C4, Word, (Game &game, Ptr<Object_0885E430> self, u32 value)) {
    const Ptr<Object_088618E8> answer = self->owner;
    return get_entry_type(game, answer->session, value);
}

GT_FUNCTION(0x0885E4D0u, func_0885E4D0, Word, (Game &game, Ptr<Object_0885E4D0> self, u32 key)) {
    const Ptr<Object_0885DFF4> answer = self->entry_table;
    return get_slot_mode(game, answer->slot_mode_table, key);
}

GT_FUNCTION(0x0885E4DCu, check_replay_entry_fields, Word, (Game &game, Ptr<Object_0885E430> self, u32 index)) {
    const Ptr<Object_0885E4DC_entry> entry = address_of(self->owner->f4120[index]);
    return (entry->f17 != 0u && entry->f18 == 0u && entry->f1C != 0u) ? 1u : 0u;
}

// Forwards to 088D74DC with the object's field 0x5AC.
GT_FUNCTION(0x0885E64Cu, func_0885E64C, Word, (Game &game, Ptr<Object_0885E64C> holder, u32 forwarded, u32 value, u32 flag)) {
    const Ptr<Object_0885E64C_inner> object = holder->inner;
    return forward_slot_event_to_listener(game, object->listener, forwarded, value, flag & 0xFFu);
}

GT_FUNCTION(0x0885E65Cu, func_0885E65C, Word, (Game &game, Ptr<Object_0885E65C> owner, u32 offset)) {
    const Ptr<Object_0885E65C_answer> answer = owner->answer;
    return get_entry_time_left(game, answer->entry, offset);
}

// func_088E4360 with other constants:
GT_FUNCTION(0x0885E668u, func_0885E668, Word, (Game &game, Ptr<Object_0885E668> holder, u32 forwarded, Ptr<Object_0885E668_2> target)) {
    const Ptr<Object_0885E668_answer> object = holder->answer;
    return get_entry(game, object->f5AC, forwarded, target);
}

GT_FUNCTION(0x0885E674u, func_0885E674, Word, (Game &game, Ptr<Object_0885E674> self, u32 value)) {
    const Ptr<Object_0885E674_result> inner = self->f0;
    inner->f3FD0 = value;
    return self->f0;
}

GT_FUNCTION(0x0885E680u, func_0885E680, Word, (Game &game, Ptr<Object_0885E680> self)) {
    return self->f0->f3FD0;
}

GT_FUNCTION(0x0885E68Cu, load_replay_from_buffer, Void, (Game &game, Ptr<Object_0885E430> self, u32, u32 count, u32 flag)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08891644(game, address_of(self->owner->f3F80));
    }
    load_replay_entry_into_buffer(game, object, count, flag);
}

GT_FUNCTION(0x0885E710u, func_0885E710, Word, (Game &game, Ptr<Object_0885E710> self)) {
    return self->f0 + static_cast<std::uint32_t>(1484);
}

GT_FUNCTION(0x0885E71Cu, func_0885E71C, Word, (Game &game, Ptr<Object_0885E71C> self)) {
    return self->f0 + static_cast<std::uint32_t>(1484);
}

GT_FUNCTION(0x0885E728u, Organizer_window_max, Word, (Game &game, Ptr<Object_0885E728> self)) {
    return func_08917840(game, address_of(self->f0->f5CC));
}

GT_FUNCTION(0x0885E740u, func_0885E740, Void, (Game &game, Ptr<Object_0885E740> holder, u32 index, u32 value)) {
    func_08917E5C(game, address_of(holder->f0->f5CC), index, value);
}

GT_FUNCTION(0x0885E74Cu, func_0885E74C, Word, (Game &game, Ptr<Object_0885E74C> self)) {
    return self->f0 + static_cast<std::uint32_t>(832);
}

GT_FUNCTION(0x0885E764u, func_0885E764, Word, (Game &game, Ptr<Object_0885E764> self)) {
    const Ptr<Object_0885E764_object> object = self->f0;
    low_word_before(game, object->answer);
    const Ptr<Object_0885E764_answer> answer = object->answer;
    const u32 callback = answer->callback;
    low_word_before(game, answer);
    return call_address(game, callback, {object}).v0;
}

// Organizer_enable_rendering_race(object = self): the same with 1: block[0x9C] = 1. v0 = 1, v1 = object[0].
GT_FUNCTION(0x0885E778u, Organizer_enable_rendering_race, Void, (Game &game, Ptr<Object_0885E778> self)) {
    const Ptr<Object_0885E778_block> block = self->block;
    block->rendering_enabled = 1u;
}

// 0x0885E788 (self = holder): v0 = *self; clears the byte at *(v0 + 0x9C).
GT_FUNCTION(0x0885E788u, Organizer_disable_rendering_race, Void, (Game &game, Ptr<Object_0885E788> self)) {
    const Ptr<Object_0885E788_object> object = self->f0;
    object->rendering_enabled = 0u;
}

GT_FUNCTION(0x0885E7DCu, wait_until_ready, Word, (Game &game, Ptr<Object_0885E7DC> value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0885E7DC> self = value;
        while ((result = func_088D9FAC(game, self->organizer->f5AC)) == 0u) sleep_microseconds(game, 0x3E8u);
    }
    return result;
}

// 0x0885E81C (self = object, word(self) = inner object): 0x088DB810(word(inner + 0x5AC)); the delay slot reads the inner object from v0.
GT_FUNCTION(0x0885E81Cu, wait_for_count_or_timeout_2, Word, (Game &game, Ptr<Object_0885E81C> self, u32 index)) {
    const Ptr<Object_0885E81C_object> object = self->f0;
    GT_FRAME(0x10u);
    return wait_for_count_or_timeout(game, object->f5AC, index);
}

// Forwards to 088D80D4 with the object's field 0x5AC.
GT_FUNCTION(0x0885E83Cu, func_0885E83C, Void, (Game &game, Ptr<Object_0885E83C> holder, u32 first, u32 second, u32 third)) {
    const Ptr<Object_0885E83C_object> object = holder->f0;
    set_course_and_signal(game, object->f5AC, first, second, third);
}

GT_FUNCTION(0x0885E878u, wait_until_course_enterable, Word, (Game &game, Ptr<Object_0885E878> value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0885E878> self = value;
        while ((result = can_enter_course_2(game, self->f0->f5AC)) == 0u) sleep_microseconds(game, 0x3E8u);
    }
    return result;
}

GT_FUNCTION(0x0885E8DCu, wait_until_slots_loaded, Word, (Game &game, Ptr<Object_0885E8DC> value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0885E8DC> self = value;
        while ((result = are_all_slots_loaded(game, self->f0->f5AC)) == 0u) sleep_microseconds(game, 0x3E8u);
    }
    return result;
}

// Organizer_has_loading_car_done(object = core): v0 = (are_all_slots_loaded(object[0][0x5AC]) != 0).
// Branches the routes do not take (checked against the asm by hand): the callee answering zero (v0 = 0).
GT_FUNCTION(0x0885E91Cu, Organizer_has_loading_car_done, Word, (Game &game, Ptr<Object_0885E91C> core)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885E91C_block> block = core->block;
    const u32 answer = are_all_slots_loaded(game, block->f5AC);
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0885E9B8u, func_0885E9B8, Word, (Game &game, Ptr<Object_0885E9B8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885E9B8_answer> answer = self->owner;
    return func_088D9E58(game, answer->handle);
}

// Organizer_set_application_end_session_second(object = core) / Organizer_set_no_input_limit_second(object = core): v0 = object[0]; the tail jump set_end_session_frames / set_no_input_limit_frames(v0[0x5AC]).
GT_FUNCTION(0x0885E9ECu, Organizer_set_application_end_session_second, Void, (Game &game, Ptr<Object_0885E9EC> core, u32 end_session_seconds)) {
    const Ptr<Object_0885E9EC_block> block = core->block;
    set_end_session_frames(game, block->f5AC, end_session_seconds);
}

GT_FUNCTION(0x0885E9F8u, Organizer_set_no_input_limit_second, Void, (Game &game, Ptr<Object_0885E9F8> core, u32 end_session_seconds)) {
    const Ptr<Object_0885E9F8_block> block = core->block;
    set_no_input_limit_frames(game, block->no_input_limit, end_session_seconds);
}

GT_FUNCTION(0x0885EA28u, wait_until_count_reaches_2, Word, (Game &game, Ptr<Object_0885EA28> self, u32 limit)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885EA28_answer> answer = self->answer;
    return wait_until_count_reaches(game, answer->counter, limit);
}

// 0x0885EA5C(object): the +0x5AC object's two probes decide the flag: 1 for a non-positive 64-bit value or an exact
// zero below 0x3A99, 0 for a large value (after 0x2710 ticks) or a non-zero small one (after 0x3E8 ticks); v0 = the
// flag, as the listing leaves it in v1.
GT_FUNCTION(0x0885EA5Cu, poll_ready_or_timeout, Word, (Game &game, Ptr<Object_0885EA5C> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> handle = object->f0->f5AC;
    if (has_enough_ready_slots(game, handle) != 0u) {
        return 1u;
    }
    const u64 value = get_timeout_time_left(game, handle);
    const s32 low = signed_of(static_cast<u32>(value));
    const s32 high = signed_of(static_cast<u32>(value >> 32));
    if (high > 0 || (high == 0 && static_cast<u32>(static_cast<u32>(value)) >= 0x3A99u)) {
        sleep_microseconds(game, 0x2710u);
        return 0u;
    }
    if (high < 0 || (high == 0 && low == 0)) {
        update_ready_count_target(game, handle);
        return 1u;
    }
    sleep_microseconds(game, 0x3E8u);
    return 0u;
}

GT_FUNCTION(0x0885EBC4u, func_0885EBC4, Void, (Game &game, Ptr<Object_0885EBC4> holder, u32 count, u32 first_word, u32 second_word)) {
    const Ptr<Object_0885EBC4_answer> object = holder->answer;
    forward_mark_slots(game, object->slot_set, count, first_word, second_word);
}

GT_FUNCTION(0x0885EBD0u, func_0885EBD0, DoubleWord, (Game &game, Ptr<Object_0885EBD0> self)) {
    const Ptr<Object_0885EBD0_answer> answer = self->answer;
    return func_088DA4B8(game, answer->f5AC);
}

GT_FUNCTION(0x0885EBDCu, func_0885EBDC, Word, (Game &game, Ptr<Object_0885E9B8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885E9B8_answer> answer = self->owner;
    return func_088DA0BC(game, answer->handle);
}

GT_FUNCTION(0x0885EBFCu, is_race_unlimited_2, Word, (Game &game, Ptr<Object_0885EBFC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885EBFC_answer> answer = self->answer;
    return is_race_unlimited(game, answer->race_unlimited);
}

// get_entry_car_parameter(self, second) -> lock_and_get_entry_vehicle(o, a1) + 8, or 0 when that is 0, with o = self->+0->+0x5AC; then
// func_088DA57C(o, second).
GT_FUNCTION(0x0885EC28u, get_entry_car_parameter, Word, (Game &game, Ptr<Object_0885EC28> self, u32 second)) {
    const Ptr<Object_08865F04_2> object = self->f0->f5AC;
    GT_FRAME(0x10u);
    const u32 found = lock_and_get_entry_vehicle(game, object, second);
    const u32 result = found != 0u ? found + 8u : 0u;
    func_088DA57C(game, object);
    return result;
}

// 0x0885EC98 (a0 = a holder, a1 = an argument): 0x088DA0BC(object at *a0's +0x5AC), 0x088DE700(that, a1) and, when it
// answers non-zero, 0x088A40B0(answer); the function ends in a tail call 0x088DA57C(object, a1).
GT_FUNCTION(0x0885EC98u, gather_entry_allowed_actions, Void, (Game &game, Ptr<Object_0885EC98> holder, u32 argument_value)) {
    Ptr<Object_08865F04_2> object = 0u;
    {
        GT_FRAME(0x10u);
        object = holder->f0->f5AC;
        func_088DA0BC(game, object);
        const Ptr<Object_088A40B0> answer = lock_and_get_entry_vehicle(game, object, argument_value);
        if (answer != 0u) gather_allowed_action_values(game, answer);
    }
    func_088DA57C(game, object);
}

GT_FUNCTION(0x0885EDBCu, func_0885EDBC, Word, (Game &game, Ptr<Object_0885E41C> self)) {
    return self->owner->f5F0;
}

GT_FUNCTION(0x0885EDC8u, func_0885EDC8, Word, (Game &game, Ptr<Object_0885EDC8> self)) {
    return self->f0->f5F4;
}

GT_FUNCTION(0x0885EDD4u, func_0885EDD4, Word, (Game &game, Ptr<Object_0885E41C> self)) {
    return self->owner->f5F4;
}

GT_FUNCTION(0x0885EDE0u, func_0885EDE0, Word, (Game &game, Ptr<Object_0885EDE0> self)) {
    return self->f0->f5F8;
}

GT_FUNCTION(0x0885EDECu, func_0885EDEC, Word, (Game &game, Ptr<Object_0885EDEC> self)) {
    return self->f0->f5AC;
}

GT_FUNCTION(0x0885EDF8u, func_0885EDF8, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return word(game, self->interface_objects[0u].begin + 1452u);
}

GT_FUNCTION(0x0885EE04u, Organizer_get_game_condition, Word, (Game &game, Ptr<Object_0885EE04> self)) {
    return self->game + 16264u;
}

GT_FUNCTION(0x0885EE10u, func_0885EE10, Word, (Game &game, Ptr<Object_0885EE10> self)) {
    return self->f0 + static_cast<std::uint32_t>(16264);
}

// func_0885EE1C / func_0885F838 / func_088915D4(this, ...): continue in the target with (*this) + k in place of this.
GT_FUNCTION(0x0885EE1Cu, func_0885EE1C, Void, (Game &game, Ptr<Object_0885EE1C> found, u32 object)) {
    copy_block_contents(game, address_of(found->f0->f3F88), object);
}

GT_FUNCTION(0x0885EE28u, func_0885EE28, Word, (Game &game, Ptr<Object_0885EE28> self)) {
    return self->f0 + static_cast<std::uint32_t>(16272);
}

GT_FUNCTION(0x0885EE34u, func_0885EE34, Word, (Game &game, Ptr<Object_0885EE34> self)) {
    return self->f0 + static_cast<std::uint32_t>(16272);
}

// func_0887F7BC with other constants:
GT_FUNCTION(0x0885EE40u, func_0885EE40, Word, (Game &game, Ptr<Object_0885EE40> self, u32 object)) {
    return copy_array_contents(game, address_of(self->f0->f3F90), object);
}

GT_FUNCTION(0x0885EE4Cu, func_0885EE4C, Word, (Game &game, Ptr<Object_0885EE4C> self)) {
    return self->f0 + static_cast<std::uint32_t>(1536);
}

GT_FUNCTION(0x0885EE64u, func_0885EE64, Word, (Game &game, Ptr<Object_0885EE64> self)) {
    return self->f0 + static_cast<std::uint32_t>(16256);
}

GT_FUNCTION(0x0885EE7Cu, get_prepared_replay_buffer, Word, (Game &game, Ptr<Object_0885EE7C> self, Ptr<Object_0885EE7C_1> out)) {
    {
        GT_FRAME(0x10u);
        out->prepared_replay_buffer = func_08892138(game, address_of(self->f0->f3F80));
    }
    return func_088915E0(game, address_of(self->f0->f3F80));
}

GT_FUNCTION(0x0885EEC0u, swap_replay_buffer_2, Word, (Game &game, Ptr<Object_0885EEC0> holder, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    return swap_held_replay_buffer(game, address_of(holder->f0->f3F80), first, second);
}

GT_FUNCTION(0x0885EEE0u, func_0885EEE0, Void, (Game &game, Ptr<Object_0885EEE0> self)) {
    func_088915E8(game, address_of(self->f0->f3F80));
}

GT_FUNCTION(0x0885EEECu, get_pause_handle_available, Word, (Game &game, Ptr<Object_0885EEEC> context)) {
    GT_FRAME(0x10u);
    return func_08865F44(game, address_of(context->owner->f3F58));
}

// func_0885EF0C(this): continue in func_08865F4C with (*this) + 0x3F58.
GT_FUNCTION(0x0885EF0Cu, func_0885EF0C, Void, (Game &game, Ptr<Object_0885EEEC> context)) {
    func_08865F4C(game, address_of(context->owner->f3F58));
}

GT_FUNCTION(0x0885EF24u, forward_to_held_member, Word, (Game &game, Ptr<Object_0885EF24> self)) {
    GT_FRAME(0x10u);
    return func_08865F60(game, address_of(self->f0->f3F58));
}

GT_FUNCTION(0x0885EFE0u, func_0885EFE0, Void, (Game &game, Ptr<Object_0885EFE0> self, u32 value)) {
    const Ptr<Object_0885EFE0_inner> inner = self->inner;
    inner->f3F98 = value;
}

GT_FUNCTION(0x0885EFECu, func_0885EFEC, Void, (Game &game, Ptr<Object_0885EFEC> self, u32 value)) {
    const Ptr<Object_0885EFEC_inner> inner = self->inner;
    inner->f3F9C = value;
}

GT_FUNCTION(0x0885EFF8u, func_0885EFF8, Word, (Game &game, Ptr<Object_0885EFF8> self)) {
    return self->f0->f3F9C;
}

GT_FUNCTION(0x0885F068u, func_0885F068, Void, (Game &game, Ptr<Object_0885F068> holder, u32 mode, float time)) {
    const Ptr<Object_0885F068_answer> object = holder->answer;
    object->mode = mode;
    // read again: the store above may have changed it
    const Ptr<Object_0885F068_answer> current = holder->answer;
    current->time_bits = bits_of(time);
}

GT_FUNCTION(0x0885F07Cu, func_0885F07C, Float, (Game &game, Ptr<Object_0885F068> self)) {
    return self->answer->f3FC0;
}

// func_0885F3AC with other constants:
GT_FUNCTION(0x0885F088u, func_0885F088, Void, (Game &game, Ptr<Object_0885F088> self, u32 a1)) {
    func_0885E2C8(game, self->f0, a1 & 255u);
}

// ensure_member_thread_started with other constants:
GT_FUNCTION(0x0885F094u, func_0885F094, Word, (Game &game, Ptr<Object_0885F094> self)) {
    GT_FRAME(0x10u);
    return func_0885E2D4(game, self->f0);
}

GT_FUNCTION(0x0885F0B0u, func_0885F0B0, Word, (Game &game, Ptr<Object_0885F0B0> self)) {
    return func_0885E2F0(game, self->f0);
}

GT_FUNCTION(0x0885F0B8u, func_0885F0B8, Word, (Game &game, u32 self)) {
    return func_0885E2F8(game);
}

GT_FUNCTION(0x0885F0C0u, func_0885F0C0, Word, (Game &game, Ptr<Object_0885F0C0> self)) {
    const Ptr<Object_0885F0C0_inner> inner = self->inner;
    return inner->f45F8;
}

// func_088A5D30 with other constants:
GT_FUNCTION(0x0885F0CCu, func_0885F0CC, Word, (Game &game, Ptr<Object_0885F0CC> self, u32 value)) {
    const Ptr<Object_0885F0CC_result> result = self->f0;
    result->f45F8 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F0D8u, func_0885F0D8, Word, (Game &game, Ptr<Object_0885F0D8> self)) {
    return self->f0 + static_cast<std::uint32_t>(17915);
}

GT_FUNCTION(0x0885F0F4u, func_0885F0F4, Word, (Game &game, Ptr<Object_0885F0F4> self)) {
    const Ptr<Object_0885F0F4_inner> inner = self->inner;
    return inner->f45FA;
}

GT_FUNCTION(0x0885F100u, func_0885F100, Word, (Game &game, Ptr<Object_0885F100> self, u32 value)) {
    const Ptr<Object_0885F100_result> result = self->f0;
    result->f45FA = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F10Cu, func_0885F10C, Word, (Game &game, Ptr<Object_0885F10C> self)) {
    return self->f0->f460C;
}

GT_FUNCTION(0x0885F118u, func_0885F118, Word, (Game &game, Ptr<Object_0885F118> self, u32 value)) {
    const Ptr<Object_0885F118_result> inner = self->f0;
    inner->f460C = value;
    return self->f0;
}

GT_FUNCTION(0x0885F124u, func_0885F124, Word, (Game &game, Ptr<Object_0885F124> self)) {
    return self->f0->f4610;
}

GT_FUNCTION(0x0885F130u, func_0885F130, Word, (Game &game, Ptr<Object_0885F130> self, u32 value)) {
    const Ptr<Object_0885F130_result> inner = self->f0;
    inner->f4610 = value;
    return self->f0;
}

GT_FUNCTION(0x0885F13Cu, func_0885F13C, Word, (Game &game, Ptr<Object_0885F13C> self)) {
    return self->f0->f4614;
}

GT_FUNCTION(0x0885F148u, func_0885F148, Word, (Game &game, Ptr<Object_0885F148> self, u32 value)) {
    const Ptr<Object_0885F148_result> inner = self->f0;
    inner->f4614 = value;
    return self->f0;
}

GT_FUNCTION(0x0885F154u, func_0885F154, Word, (Game &game, Ptr<Object_0885F154> self)) {
    const Ptr<Object_0885F154_inner> inner = self->inner;
    return inner->f4618;
}

GT_FUNCTION(0x0885F160u, func_0885F160, Word, (Game &game, Ptr<Object_0885F160> self, u32 value)) {
    const Ptr<Object_0885F160_result> result = self->f0;
    result->f4618 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F16Cu, func_0885F16C, Float, (Game &game, Ptr<Object_0885F16C> self)) {
    return self->f0->f461C;
}

GT_FUNCTION(0x0885F178u, func_0885F178, Word, (Game &game, Ptr<Object_0885F178> self, float value)) {
    const Ptr<Object_0885F178_result> inner = self->f0;
    inner->f461C = value;
    return self->f0;
}

GT_FUNCTION(0x0885F184u, func_0885F184, Word, (Game &game, Ptr<Object_0885F184> self)) {
    const Ptr<Object_0885F184_inner> inner = self->inner;
    return inner->f4620;
}

GT_FUNCTION(0x0885F190u, func_0885F190, Word, (Game &game, Ptr<Object_0885F190> self, u32 value)) {
    const Ptr<Object_0885F190_result> result = self->f0;
    result->f4620 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F19Cu, func_0885F19C, Float, (Game &game, Ptr<Object_0885F19C> self)) {
    return self->f0->f4624;
}

GT_FUNCTION(0x0885F1A8u, func_0885F1A8, Word, (Game &game, Ptr<Object_0885F1A8> self, float value)) {
    const Ptr<Object_0885F1A8_result> inner = self->f0;
    inner->f4624 = value;
    return self->f0;
}

GT_FUNCTION(0x0885F1B4u, func_0885F1B4, Word, (Game &game, Ptr<Object_0885F1B4> self)) {
    const Ptr<Object_0885F1B4_inner> inner = self->inner;
    return inner->f4628;
}

GT_FUNCTION(0x0885F1C0u, func_0885F1C0, Word, (Game &game, Ptr<Object_0885F1C0> self, u32 value)) {
    const Ptr<Object_0885F1C0_result> result = self->f0;
    result->f4628 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F1CCu, func_0885F1CC, Float, (Game &game, Ptr<Object_0885F1CC> self)) {
    return self->f0->f462C;
}

GT_FUNCTION(0x0885F1D8u, func_0885F1D8, Word, (Game &game, Ptr<Object_0885F1D8> self, float value)) {
    const Ptr<Object_0885F1D8_result> inner = self->f0;
    inner->f462C = value;
    return self->f0;
}

GT_FUNCTION(0x0885F1E4u, func_0885F1E4, Float, (Game &game, Ptr<Object_0885F1E4> self)) {
    return self->f0->f4630;
}

// 0x0885F1F0 (self = outer object, f12 = value): the value goes to +0x4630 of the word at +0 before the call (swc1 in the
// jal delay slot) and to +8 of the callee's answer after it; f20 only holds it across the call and is restored.
GT_FUNCTION(0x0885F1F0u, set_value_in_both, Word, (Game &game, Ptr<Object_0885F1F0> self, float value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885F1F0_object> object = self->f0;
    object->f4630 = value;
    const Ptr<Object_0885F1F0_result> found = func_0885F0B8(game, self);
    found->f8 = value;
    return found;
}

GT_FUNCTION(0x0885F220u, func_0885F220, Float, (Game &game, Ptr<Object_0885F220> self)) {
    return self->f0->f4634;
}

// 0x0885F22C (a0 = holder, f12 = a value): the word at +0 of a0 is the object; f12 is stored at its +0x4634 (in the
// `bc1t` delay slot, so always) and f20 is 0 when f12 is negative, 4.0 (0x4080) when it is above 1.0, and f12 * 4.0
// otherwise (`bc1fl` is a branch-if-false *likely*: its delay slot runs only when it branches, i.e. when
// !(1.0 < f12)). 0x0885F0B8(holder) then gets f20 + 1.0 at +0x18. v0 = that call's result; f20 is the caller's again.
GT_FUNCTION(0x0885F22Cu, set_value_and_scale, Word, (Game &game, Ptr<Object_0885F22C> holder, float value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885F22C_object> object = holder->f0;
    object->f4634 = value;
    float scaled = 0.0f;
    if (!(value < 0.0f)) {
        if (1.0f < value) {
            scaled = 4.0f;
        } else {
            scaled = hot::psp_mul(value, 4.0f);
        }
    }
    const Ptr<Object_0885F22C_result> result = func_0885F0B8(game, holder);
    const float offset_scale = scaled + 1.0f;
    result->offset_scale = offset_scale;
    return result;
}

GT_FUNCTION(0x0885F294u, func_0885F294, Float, (Game &game, Ptr<Object_0885F294> self)) {
    return self->f0->f4638;
}

GT_FUNCTION(0x0885F2A0u, func_0885F2A0, Word, (Game &game, Ptr<Object_0885F2A0> self, float value)) {
    const Ptr<Object_0885F2A0_result> inner = self->f0;
    inner->f4638 = value;
    return self->f0;
}

GT_FUNCTION(0x0885F2ACu, func_0885F2AC, Word, (Game &game, Ptr<Object_0885F2AC> self)) {
    const Ptr<Object_0885F2AC_inner> inner = self->inner;
    return inner->f463C;
}

GT_FUNCTION(0x0885F2B8u, func_0885F2B8, Word, (Game &game, Ptr<Object_0885F2B8> self, u32 value)) {
    const Ptr<Object_0885F2B8_result> result = self->f0;
    result->f463C = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F2C4u, func_0885F2C4, Float, (Game &game, Ptr<Object_0885F2C4> self)) {
    return self->f0->f4640;
}

GT_FUNCTION(0x0885F2D0u, func_0885F2D0, Float, (Game &game, Ptr<Object_0885F2D0> self)) {
    return self->f0->f4644;
}

// Stores two floats in the inner object, reloading its pointer between.
GT_FUNCTION(0x0885F2DCu, func_0885F2DC, Void, (Game &game, Ptr<Object_0885F2DC> object, float other_value, float value)) {
    const Ptr<Object_0885F2DC_first> first = object->f0;
    first->f4640 = other_value;
    const Ptr<Object_0885F2DC_first> second = object->f0;
    second->f4644 = value;
}

// func_08955380 with other constants:
GT_FUNCTION(0x0885F2F0u, func_0885F2F0, Word, (Game &game, Ptr<Object_0885F2F0> self)) {
    return self->f0->f4650 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0885F300u, func_0885F300, Word, (Game &game, Ptr<Object_0885F300> self, u32 value)) {
    const Ptr<Object_0885F300_result> result = self->f0;
    result->f4650 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F30Cu, func_0885F30C, Word, (Game &game, Ptr<Object_0885F30C> self)) {
    return self->f0->f4651 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0885F31Cu, func_0885F31C, Word, (Game &game, Ptr<Object_0885F31C> self, u32 value)) {
    const Ptr<Object_0885F31C_result> result = self->f0;
    result->f4651 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F328u, func_0885F328, Word, (Game &game, Ptr<Object_0885F328> self)) {
    const Ptr<Object_0885F328_inner> inner = self->inner;
    return inner->f4652;
}

GT_FUNCTION(0x0885F334u, func_0885F334, Word, (Game &game, Ptr<Object_0885F334> self, u32 value)) {
    const Ptr<Object_0885F334_result> result = self->f0;
    result->f4652 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F340u, func_0885F340, Word, (Game &game, Ptr<Object_0885F340> self)) {
    const Ptr<Object_0885F340_inner> inner = self->inner;
    return inner->f4653;
}

GT_FUNCTION(0x0885F34Cu, func_0885F34C, Word, (Game &game, Ptr<Object_0885F34C> self, u32 value)) {
    const Ptr<Object_0885F34C_result> result = self->f0;
    result->f4653 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F358u, func_0885F358, Word, (Game &game, Ptr<Object_0885F358> self)) {
    const Ptr<Object_0885F358_inner> inner = self->inner;
    return inner->f4654;
}

GT_FUNCTION(0x0885F364u, func_0885F364, Word, (Game &game, Ptr<Object_0885F364> self, u32 value)) {
    const Ptr<Object_0885F364_result> result = self->f0;
    result->f4654 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0885F370u, func_0885F370, Void, (Game &game, u32 self)) {
    func_08866FA8(game);
}

GT_FUNCTION(0x0885F378u, func_0885F378, Word, (Game &game, Ptr<Object_0885F378> self)) {
    return self->f0 + static_cast<std::uint32_t>(16348);
}

GT_FUNCTION(0x0885F384u, func_0885F384, Word, (Game &game, Ptr<Object_0885F384> self)) {
    return self->f0 + static_cast<std::uint32_t>(16356);
}

// 0x0885F390 (self = outer object): v0 = func_08866970(the word at +0).
GT_FUNCTION(0x0885F390u, forward_held_object, Word, (Game &game, Ptr<Object_0885F390> self)) {
    GT_FRAME(0x10u);
    return func_08866970(game, self->held_object);
}

// func_0885F3AC(this, v): func_08866978(the object +0x0, the byte v) (tail call).
GT_FUNCTION(0x0885F3ACu, func_0885F3AC, Void, (Game &game, Ptr<Object_0885F3AC> self, u32 a1)) {
    func_08866978(game, self->f0, a1 & 255u);
}

GT_FUNCTION(0x0885F3B8u, func_0885F3B8, Void, (Game &game, Ptr<Object_0885F3B8> self, Ptr<float> first, Ptr<float> second, Ptr<float> third, Ptr<float> fourth, Ptr<float> fifth)) {
    get_five_floats(game, self->f0, first, second, third, fourth, fifth);
}

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_FUNCTION(0x0885F3C0u, func_0885F3C0, Void, (Game &game, Ptr<Object_0885F3C0> self)) {
    destroy_two_shared_pointer_members(game, address_of(self->four_fields));
}

GT_FUNCTION(0x0885F3C8u, update_and_copy_four_fields, Void, (Game &game, Ptr<Object_0885E4AC> self)) {
    {
        GT_FRAME(0x10u);
        func_0885F3C0(game, self->state);
    }
    const Ptr<Object_0885F3C0> child = self->state;
    copy_four_fields(game, child->f5AC, address_of(child->four_fields));
}

// prepare_held_objects with other constants:
GT_FUNCTION(0x0885F3FCu, func_0885F3FC, Void, (Game &game, Ptr<Object_0885F3C0> self)) {
    {
        GT_FRAME(0x10u);
        (void)destroy_two_shared_pointer_members(game, self + 17672u);
    }
    release_held_shared_block(game, address_of(self->f4518));
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw self, 0x4(self)
// 0x0885F428: j 0x0885F3FC; lw self, 0x0(self)
GT_FUNCTION(0x0885F428u, func_0885F428, Void, (Game &game, Ptr<Object_0885E4AC> self)) {
    func_0885F3FC(game, self->state);
}

// 0x0885F43C (self = a holder): re-enters 0x0885F430 with self = *self (an 8-byte entry, see the header).
GT_FUNCTION(0x0885F43Cu, func_0885F43C, Void, (Game &game, Ptr<Object_0885F43C> self, u32 owner)) {
    func_0885F430(game, self->f0, owner);
}

// Stores.
GT_FUNCTION(0x0885F460u, func_0885F460, Word, (Game &game, Ptr<Object_0885F460> self)) {
    const Ptr<Object_08829F60_result> result = self->f0;
    result->f5AA = 0u;
    return result;
}

// 0x0885F46C (a0 = a holder of an object): when the byte +0x5AA of the object is set 0x08893664(object + 0x600) runs and v0 = 1. Otherwise
// the object at +0x5AC is asked 0x088D7158(that, 1) (its answer is the result) and, after 0x08893664(object + 0x600), 0x08B1C47C and
// 0x08889CF0(object + 0x4584), 0x088DA0BC(that) is polled up to 50 times with 0x08B2E2B8(10000) between; then 0x08917AB0(object + 0x5CC) and
// 0x088DA0BC is polled with 0x08B2E2B8(100000) between until it answers zero.
GT_FUNCTION(0x0885F46Cu, finish_race_and_wait, Word, (Game &game, Ptr<Object_0885F46C> holder)) {
    GT_FRAME(0x20u);
    Ptr<Object_0885F46C_object> object = holder->owner;
    if (object->f5AA != 0u) {
        func_08893664(game, address_of(object->f600));
        return 1u;
    }
    const Ptr<Object_08865F04_2> worker = object->worker;
    const u32 answer = request_race_finish(game, worker, 1u);
    func_08893664(game, address_of(holder->owner->f600));
    func_08B1C47C(game);
    call_method_on_all_nodes(game, address_of(holder->owner->f4584));
    for (u32 left = 0x32u; left != 0u;) {
        const u32 busy = func_088DA0BC(game, worker);
        --left;
        if (busy == 0u) break;
        sleep_microseconds(game, 0x2710u);
    }
    func_08917AB0(game, address_of(holder->owner->f5CC));
    while (func_088DA0BC(game, worker) != 0u) sleep_microseconds(game, 0x10000u | 0x86A0u);
    return answer;
}

// 0x0885F550 (a0 = a holder): clears two fields of the object at *a0 (running 0x0885F46C first when the byte at +0x3FDB is
// set); when the byte at +0x26 of the object at +0x5AC is zero the function ends (v0 = 0). Otherwise each of the eight 0x18-byte
// slots at +0x3E90 counts into one of three halfword counters, depending on its signed byte at +8 and the answer of 0x088DB118;
// the tail call is 0x088D4D24 with the word at +0x7C of the object at +0x3F50.
GT_FUNCTION(0x0885F550u, tally_race_results, Word, (Game &game, Ptr<Object_0885F46C> self)) {
    Ptr<Object_08861CB0_1> next_a0 = 0u;
    {
        GT_FRAME(0x20u);
        if (self->owner->f3FDB != 0u) finish_race_and_wait(game, self);
        self->owner->f5B8->f34 = 0u;
        self->owner->f3FD4 = 0u;
        const Ptr<Object_08865F04_2> scope = self->owner->worker;
        const u32 enabled = u8_at(game, scope + 0x26u);
        if (enabled == 0u) {
            return 0u;
        }
        for (u32 index = 0u; index != 8u; ++index) {
            const Ptr<Object_0885F550_slot> slot = address_of(self->owner->f3E90[index]);
            const u32 kind = static_cast<u32>(static_cast<s8>(slot->kind));
            slot->f9 = 0xFFu;
            if (kind == 0xFFFFFFFFu) {
                slot->fA = static_cast<u32>(static_cast<s16>(slot->fA)) + 1u;
            } else {
                slot->f12 += 1u;
                const u32 answer = static_cast<u32>(static_cast<s8>(find_index_of_key(game, scope, kind)));
                slot->f9 = answer;
                if (answer == 0u) slot->f10 += 1u;
            }
        }
        next_a0 = self->owner->f3F50->f7C;
    }
    return clear_delay_start_seconds(game, next_a0);
}

// 0x0885F77C (a0 = table, a1 = index): 1 when the entry at table + index*0x50 + 0x4120 is unused (its +0x18 byte clear),
// otherwise up to two signed child indices are followed through the +0x4138 byte of each child entry and an unused child
// again answers 1; 0 when both children are in use.
GT_FUNCTION(0x0885F77Cu, is_entry_or_child_unused, Word, (Game &game, u32 base, u32 index)) {
    const Ptr<Object_0885F77C_cursor> entry = base + (index << 4) + (index << 6) + 0x4120u;  // index * 0x50, as the original's two shifts
    if (entry->f18 == 0u) {
        return 1u;
    }
    u32 cursor = entry;
    u32 child = static_cast<u32>(static_cast<s32>(static_cast<s8>(entry->children[0u])));
    for (u32 i = 0u; i < 2u; ++i) {
        ++cursor;
        const Ptr<Object_0885F77C_node> node = base + (child << 4) + (child << 6);
        if (static_cast<s32>(child) != -1 && node->f4138 == 0u) {
            return 1u;
        }
        child = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (cursor + 4u)))));
    }
    return 0u;
}

// 0x0885F7F0: v0 = is_entry_or_child_unused(the word at +0), the same load in the jal delay slot.
GT_FUNCTION(0x0885F7F0u, is_entry_or_child_unused_2, Word, (Game &game, Ptr<Object_0885F7F0> self, u32 index)) {
    GT_FRAME(0x10u);
    return is_entry_or_child_unused(game, self->f0, index);
}

GT_FUNCTION(0x0885F80Cu, change_slot_mode_five_to_three_2, Word, (Game &game, Ptr<Object_0885F80C> self, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0885F80C_answer> answer = self->answer;
    return change_slot_mode_five_to_three(game, answer->handle, index);
}

GT_FUNCTION(0x0885F82Cu, func_0885F82C, Void, (Game &game, Ptr<Object_0885F82C> holder, u32 value, u32 index)) {
    func_08917E70(game, address_of(holder->f0->f5CC), value, index);
}

GT_FUNCTION(0x0885F838u, func_0885F838, Word, (Game &game, Ptr<Object_0885F838> holder, u32 first, u32 second, u32 third)) {
    return func_08917E80(game, address_of(holder->f0->f5CC), first, second, third);
}

// 0x0885FC4C (a0 = a holder): runs three calls on the object it holds -- 0x08866918 on the object, then 0x088D6E58 and
// 0x088D5EAC on the word at the object's +0x5AC (the second with +4) -- and ends in a tail call 0x088F27F8(object + 0x45A4,
// result of the third call).
GT_FUNCTION(0x0885FC4Cu, Organizer_enter_course, Void, (Game &game, Ptr<Object_0885FC4C> holder)) {
    Ptr<Object_088F27F8> member = 0u;
    u32 argument_value = 0u;
    {
        GT_FRAME(0x10u);
        func_08866918(game);
        const Ptr<Object_0885FC4C_again> object = holder->f0;
        mark_course_entry_pending(game, object->handle);
        const Ptr<Object_0885FC4C_again> again = holder->f0;
        member = address_of(again->member);
        argument_value = get_course_condition_2(game, again->handle + 4u);
    }
    set_mode_flags(game, member, argument_value);
}

// 0x0885FCA4 (a0 = a holder): the object at the holder's word + 0x5AC is set up by send_confirmation_code, then at most 0x1C2
// rounds wait for it: query_child_or_true answers 1 (return 1), query_exit_game_flag answers non-zero (return 0), the poll
// RaceParameter_online_on on its block at +4 non-zero with its byte at +0x5BC zero returns 0, and sleep_microseconds(0x186A0)
// ends each round. A loop that runs out answers 0.
GT_FUNCTION(0x0885FCA4u, send_confirmation_and_wait, Word, (Game &game, Ptr<Object_0885FCA4> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088D6AD0> object = holder->f0->f5AC;
    send_confirmation_code(game, object);
    u32 rounds = 0u;
    for (;;) {
        ++rounds;  // the delay slot of the call below
        if (query_child_or_true(game, object) != 0u) {
            return 1u;
        }
        if (query_exit_game_flag(game) != 0u) {
            return 0u;
        }
        const Ptr<Object_088D6AD0> owner = holder->f0->f5AC;
        if (RaceParameter_online_on(game, owner + 4u) != 0u) {
            const Ptr<Object_088D6AD0> field = holder->f0->f5AC;
            if (field->f5BC == 0u) {
                return 0u;
            }
        }
        sleep_microseconds(game, 0x186A0u);
        if (rounds == 0x1C2u) {
            return 0u;
        }
    }
}

// 0x0885FD54 (a0 = self, a2 = third, a3 = fourth): sets the flag byte at +0x3FDB of the object at word(a0), takes the handle
// at that object's +0x5AC, waits the two conditions out (0x0885EBDC, then 0x088D6E9C and 0x0885E9B8, sleeping 0x3E80 with
// 0x08B2E2B8), then hands the handle+4 with a2/a3 and t0 = 0 to 0x088D5ED0 and finishes it with 0x088DE9CC/0x088D9FB4/0x088D8154.
// v0 = 1.
GT_FUNCTION(0x0885FD54u, reload_course, Word, (Game &game, Ptr<Object_0885E9B8> self, u32, u32 third, u32 fourth)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885E9B8_answer> owner = self->owner;
    const Ptr<Object_08865F04_2> handle = owner->handle;
    owner->f3FDB = 1u;
    request_race_finish(game, handle, 0u);
    while (func_0885EBDC(game, self) != 0u) sleep_microseconds(game, 0x3E80u);
    set_flag_if_state_holds(game, handle);
    while (func_0885E9B8(game, self) != 0u) sleep_microseconds(game, 0x3E80u);
    func_08B1C47C(game);
    set_course_code(game, address_of(handle->course_codes[0u]), 0u, third, fourth, 0u);
    if (is_online_link_ready(game, handle) != 0u) forward_to_child_with_default(game, handle, address_of(handle->course_codes[0u]));
    store_course_code_and_signal(game, handle);
    return 1u;
}

// 0x0885FE4C (a0 = object, flag_word = a byte): with the byte clear, drains the queue at word(word(a0) + 0x5AC):
// 0x088D6E58(queue), then per round 0x088D9E58(queue); a non-zero answer goes to 0x088D78EC(queue, queue+4, 0),
// and while 0x0885EBDC(a0) stays 0 the round is deferred with 0x08B2E2B8(0x3E80) (answer 1). A zero answer
// retries the round after 0x08B1A844(queue) / 0x08B2E2B8(queue). A set byte answers 0. Always 0x088DB974(queue),
// a zero byte at word(a0) + 0x3FDB, and v0 = the answer.
GT_FUNCTION(0x0885FE4Cu, wait_and_start_race, Word, (Game &game, Ptr<Object_0885E9B8> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> control = self->owner->handle;
    const Ptr<Object_08861CB0_1> queue = address_of(control->course_codes[0u]);
    u32 result = 0u;
    if (flag == 0u) {
        mark_course_entry_pending(game, control);
        for (;;) {
            if (func_088D9E58(game, control) != 0u) {
                if (start_race_once(game, control, queue, 0u) != 0u) {
                    for (;;) {
                        if (func_0885EBDC(game, self) != 0u) {
                            result = 1u;
                            break;
                        }
                        sleep_microseconds(game, 0x3E80u);
                    }
                }
                break;
            }
            if (query_exit_game_flag(game) != 0u) break;
            sleep_microseconds(game, 0x2710u); // 10 ms, set in the branch's delay slot
        }
    }
    clear_slot_present_flags_2(game, control);
    self->owner->f3FDB = 0;
    return result;
}

} // namespace gt::game
