// Functions from 08878000 on, in address order.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08878D44 (a0 = an object): 0x08AB85F0(frame); the frame's value (0x08AB856C) goes to 0x088755B4(object, value) and the next one
// (0x08AB856C again) to 0x088756F0(object, 0x08CA008C, value); a non-null result is passed through 0x0886A9A0(result, 2) and, when
// that is non-null too, 0x08885288(second, first); the frame string is released like a shared string.
GT_FUNCTION(0x08878D44u, apply_value_to_converted_named_child, Void, (Game &game, Ptr<Object_088756F0> object, u32 source_text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, local_4, 4u);
    Tokenizer_start(game, &local_4, source_text);
    const Ptr<u8> first_value = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&local_4));
    const u32 target = parse_text_or_one(game, object, first_value);
    const Ptr<u8> second_value = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&local_4));
    const u32 found = find_by_name_and_qualifier(game, object, text_08CA008C, second_value);
    if (found != 0u) {
        const Ptr<Object_0886AAA4_1> converted = get_child(game, found, 2u);
        if (converted != 0u) func_08885288(game, converted, target);
    }
    const u32 text = local_4.f0;
    const u32 header = text - 0xCu;
    // v1 / v0 hold the string and the sentinel on the exit that releases nothing.
    if (header != data_shared_empty_cell) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            free_memory_3(game, header);
    }
}

// 0x08879990 (a0 = object): a release — 0x088757EC on the node 0x08AB856C(0x08AB85F0(&temp)) fills, then the counter
// word at temp-4: when the header at temp-0xC is not 0x08D75298 and 0x08B60804(header, -1) answers > 0 nothing else runs,
// otherwise 0x08B93554(header, sp).
GT_FUNCTION(0x08879990u, shut_down_object_from_text, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, local_4, 4u);
    Tokenizer_start(game, &local_4, text);
    const Ptr<u8> node = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&local_4));
    shut_down_named_object(game, self, node);
    const u32 value = local_4.f0;
    const u32 header = value - 0xCu;
    if (header == data_shared_empty_cell) {
        return;
    }
    const u32 counted = exchange_and_add(game, value - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(counted) > 0) return;
    free_memory_3(game, header);
}

GT_FUNCTION(0x08879A10u, func_08879A10, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    shut_down_object_from_text(game, self, text);
}

// Registers the object a list entry names when its name matches one of three.
GT_FUNCTION(0x08879A18u, register_named_list_item, Void, (Game &game, Ptr<Object_088756F0> self, u32 source_text)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    Tokenizer_start(game, sp + 4u, source_text);
    const Ptr<u8> key = Tokenizer_next_word(game, sp + 4u);
    if (static_cast<s32>(word(game, sp + 0xCu)) > 0) {
        const u32 item = find_by_name_and_qualifier(game, self, 0u, key);
        if (item != 0u) {
            bool named = compare_object_tag_string(game, item, text_08CA008C) != 0u;
            if (!named) named = compare_object_tag_string(game, item, text_08CA0088) != 0u;
            if (!named) named = compare_object_tag_string(game, item, text_08CA0094) != 0u;
            if (named) func_0886B2E8(game, pointer_cast<Object_0886B2E8>(self->owner), item);
        }
    }
    const u32 text = word(game, sp + 4u);
    const u32 rep = text - 0xCu;
    if (rep != data_shared_empty_cell) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) free_memory_3(game, rep);
    }
}

// 0x08879CB8 (a0 = object whose +0 is the owner): 0x08AB85F0 fills a temporary at sp+4, 0x08AB856C's answer goes
// through 0x08B77BFC and stands unless that temporary's +0xC is positive (then 0x0886B4E8 on the owner answers);
// 0x0886B080's object (skipped when null) gets both as arguments through its virtual +8 (a0 = object, text = the answer, a2 = a3 = 0) and
// 0x08875524(sp) -> 0x0887BEF4(->, 0) -> 0x0886BFC0(owner) follow; the temporary is released.
// v0 = the last release call's, or 0x08D75298 when the temporary is the shared empty one.
GT_FUNCTION(0x08879CB8u, dispatch_text_and_reset_owner, Void, (Game &game, Ptr<Object_08875524> self, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, local_4, 4u);
    Tokenizer_start(game, &local_4, text);
    const Ptr<s8> answer_2 = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&local_4));
    u32 answer = func_08B77BFC(game, answer_2);
    if (static_cast<s32>(local_4.count) <= 0) {
        answer = func_0886B4E8(game, self->owner, 2u);
    }
    const Ptr<Object_08879CB8_object> object = func_0886B080(game, self->owner);
    if (object != 0u) call_pointer(game, object->method_table->f8, {object, answer, 0u, 0u});
    func_0887BEF4(game, func_08875524(game, self), 0u);
    remove_named_objects_and_set_state(game, self->owner);
    const u32 temporary = local_4.f0;
    const u32 head = temporary - 0xCu;
    if (head == data_shared_empty_cell) {
        // The compare leaves the shared head's address in v0 and the temporary in v1.
        return;
    }
    const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(remaining) <= 0) free_memory_3(game, head);
}

// 0x0887AA74: clamps a1 to at most 0x18 and stores it at self+0x18, stores a2 (or 0x200000) at self+0x1C and a3
// (or 0x8000) at self+0x20; v0 = 0x18 and v1 = the self+0x20 value.
GT_FUNCTION(0x0887AA74u, clamp_and_store_limits, Word, (Game &game, Ptr<Object_0887AA74> self, u32 limit, u32 a2, u32 a3)) {
    if (static_cast<s32>(limit) > 0x18) limit = 0x18u;
    const u32 field1c = a2 != 0u ? a2 : 0x200000u;
    const u32 field20 = a3 != 0u ? a3 : 0x8000u;
    self->f18.f8 = field20;
    put(game, self + 0x18u, limit);
    self->f18.f4 = field1c;
    return 0x18u;
}

GT_FUNCTION(0x0887AA9Cu, func_0887AA9C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887AAA4u, func_0887AAA4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x0887AAACu, func_0887AAAC, Word, (Game &)) {
    return 0u;
}

// Forwards `flag` to 088A5974 on the member +8 of the object of slot `index` (56 bytes each, +0x60).
GT_FUNCTION(0x0887AAB4u, set_slot_quality_flag, Word, (Game &game, Ptr<Object_0887AA74> self, u32 index, u32 flag)) {
    const u32 slot_base = index * 56u + self;
    const u32 object = self->slot_objects[index].f0;
    if (object == 0u) return slot_base;
    return CarParameter_set_quality_flag(game, object + 0x8u, flag);
}

// Forwards `value` to 088A41E8 on the object of slot `index` (56 bytes each, +0x60).
GT_FUNCTION(0x0887AAE4u, forward_value_to_slot, Word, (Game &game, Ptr<Object_0887AA74> self, u32 index, u32 value)) {
    const u32 slot_base = index * 56u + self;
    const Ptr<Object_088A41E8> object = self->slot_objects[index].f0;
    if (object == 0u) return slot_base;
    return func_088A41E8(game, object, value);
}

// Calls 088A41F4 on the object of slot a1 (56 bytes each, +0x60); 0 when empty.
GT_FUNCTION(0x0887AB14u, query_slot_object, Word, (Game &game, Ptr<Object_0887AA74> self, u32 index)) {
    const Ptr<Object_088A41F4> object = self->slot_objects[index].f0;
    if (object == 0u) return 0u;
    return func_088A41F4(game, object);
}

GT_FUNCTION(0x0887AC3Cu, func_0887AC3C, Void, (Game &game, Ptr<Object_08869D28_1> self, u32 a1, float step)) {
    update_flagged_entries(game, self->entry_store, a1, step);
}

GT_FUNCTION(0x0887ACB0u, func_0887ACB0, Word, (Game &game, Ptr<Object_08869D28_1> self, u32 limit, u32 second, u32 third)) {
    return clamp_and_store_limits(game, self->entry_store, limit, second, third);
}

GT_FUNCTION(0x0887ACB8u, func_0887ACB8, Word, (Game &game, Ptr<Object_08869D28_1> self, u32 index, u32 flag)) {
    return set_slot_quality_flag(game, self->entry_store, index, flag);
}

GT_FUNCTION(0x0887ACC0u, func_0887ACC0, Word, (Game &game, Ptr<Object_08869D28_1> self, u32 index, u32 value)) {
    return forward_value_to_slot(game, self->entry_store, index, value);
}

GT_FUNCTION(0x0887ACC8u, func_0887ACC8, Word, (Game &game, Ptr<Object_08869D28_1> self, u32 index)) {
    return query_slot_object(game, self->entry_store, index);
}

GT_FUNCTION(0x0887ACD0u, func_0887ACD0, Void, (Game &game, Ptr<Object_08869D28_1> self, Ptr<Object_0887ACD0_1> value)) {
    const Ptr<Object_0887AA74> inner = self->entry_store;
    put(game, inner + 8u, value);
}

// Address (or, for want_address zero, the word) of a field of the 56-byte entry a1.
GT_FUNCTION(0x0887ACDCu, get_entry_field, Word, (Game &game, Ptr<Object_0887AA74> table, u32 index, u32 want_address)) {
    const Ptr<Object_0887ACDC_entry> entry = table + ((index << 6u) - (index << 3u)) + 0x20u;
    u32 result = entry + 0x28u;
    if ((want_address & 0xFFu) == 0u) result = entry->f1C;
    return result;
}

// func_088852D0 with other constants:
GT_FUNCTION(0x0887AD08u, func_0887AD08, Word, (Game &game, Ptr<Object_08869D28_1> first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    return get_entry_field(game, first->entry_store, second, third & 0xFFu);
}

// Forwards the virtual result of entry a1's object, or 0 when the entry is empty.
GT_FUNCTION(0x0887ADE4u, get_entry_result_object, Word, (Game &game, Ptr<Object_0887AA74> self, u32 index)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0887ADE4_object> object = self->slot_objects[index].f0;
        if (object == 0u) {
            return 0u;
        }
        const Ptr<Object_0887ADE4_table> table = object->table;
        result = call_pointer(game, table->method, {object}).v0;
    }
    return cast_to_static_type(game, result);
}

// Forwards to the member at +4 for an index below 24, else 0.
GT_FUNCTION(0x0887AE38u, Class_08CBFDA8_get_entry_result_if_valid, Word, (Game &game, Ptr<Object_08869D28_1> self, u32 index)) {
    if (index >= 0x18u) {
        return 0u;
    }
    return get_entry_result_object(game, self->entry_store, index);
}

// 0x0887AE54 (a0 = an object, v0 = object + 0xC): clears the object's word, +4, +8 and +0x28, keeps only the top bit
// of +0x24, then clears 0x18 entries of 0x38 bytes from +0x2C (words +0, +4, +8, +0xC, a 0x08B9AB4C construct at +0x10
// and +0x2C, +0x30, +0x34) and the two 12-byte lists at +0xC and +0x18.
GT_FUNCTION(0x0887AE54u, clear_header_and_entries, Void, (Game &game, Ptr<Object_0887AA74> object)) {
    GT_FRAME(0x20u);
    const Ptr<u32> tail = address_of(object->bitmap[0u]);
    put(game, object, 0u);
    put(game, object + 0x24u, word(game, object + 0x24u) & 0x80000000u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    *tail = 0u;
    Ptr<Object_0887B060> entry = object + 0x2Cu;
    for (u32 remaining = 0x18u; remaining != 0u; --remaining) {
        entry->f0 = 0u;
        entry->first_slot.f0 = 0u;
        entry->f8 = 0u;
        entry->second_slot.f0 = 0u;
        clear_seven_words_3(game, entry + 0x10u);
        entry->source = 0u;
        entry->second_source = 0u;
        entry->f34 = 0u;
        ++entry;
    }
    const Ptr<Object_0887AE54_first> first = address_of(object->fC);
    const Ptr<Object_0887AE54_second> second = address_of(object->f18);
    first->f8 = 0u;
    first->f4 = 0u;
    put(game, object + 0x18u, 0u);
    second->f8 = 0u;
    put(game, object + 0xCu, 0u);
    second->f4 = 0u;
    *tail = 0u;
}

// construct_clear_header_holder(this = a0): this[0] = the vtable 0x08CBFDA8; this[1] = a new 0x56C-byte object (operator_new, initialised by clear_header_and_entries); this[2] = the function-local static D_08D753F0, which the first call builds under the guard D_08D753E8 (cxa_guard_acquire acquires it: when granted the static word becomes 0x08CBFE28 and cxa_guard_release releases the guard).
GT_FUNCTION(0x0887AF08u, construct_clear_header_holder, Void, (Game &game, Ptr<Object_08869D28_1> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBFDA8;
    const Ptr<Object_0887AA74> object = static_cast<u32>(operator_new(game, 0x56Cu));
    clear_header_and_entries(game, object);
    self->entry_store = object;
    constexpr Ptr<u8> guard = pointer_cast<u8>(&g_clear_header_holder_is_ready);
    constexpr Ptr<u32> instance = &g_clear_header_holder_methods;
      // the relocated lui that builds the guard's address leaves v1 = v0 = 0x08D70000
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*guard))) == 0u) {
        const u32 granted = static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard)));
        if (granted != 0u) {
            *instance = methods_08CBFE28;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    self->child = instance;
}

// 0x0887AFB4 (a0 = an object): the vtable 0x08CBFDA8, a 0x56C-byte record allocated (0x08B62344) and built
// (0x0887AE54) into +4, and the global 0x08D753F0 stored at +8. When the byte at 0x08D753E8 is zero, 0x08B6441C
// decides: non-zero stores the shared 0x08CBFE28 at 0x08D753F0 and runs 0x08B64494 on it either way.
// v0 = the last call's result, or the address pair's `lui` half (0x08D70000) when the byte was already set.
GT_FUNCTION(0x0887AFB4u, func_0887AFB4, Word, (Game &game, Ptr<Object_08869D28_1> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    self->method_table = methods_08CBFDA8;
    const Ptr<Object_0887AA74> record = static_cast<u32>(operator_new(game, 0x56Cu));
    clear_header_and_entries(game, record);
    self->entry_store = record;
    Ptr<u32> shared = &g_clear_header_holder_methods;
    if (g_clear_header_holder_is_ready != 0) {
        // The `lui` half of the address pair above stays in v0 on this path (the recompiler's `lui 0x8D7`).
        result = 0x08D70000u;
    } else {
        const u32 created = static_cast<u32>(cxa_guard_acquire(game, &g_clear_header_holder_is_ready));
        if (created != 0u) {
            g_clear_header_holder_methods = methods_08CBFE28;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_clear_header_holder_is_ready)));
            shared = &g_clear_header_holder_methods;
        } else {
            result = created;
        }
    }
    self->child = shared;
    return result;
}

GT_FUNCTION(0x0887B1ECu, func_0887B1EC, Void, (Game &game, Ptr<Object_08869D28_1> self)) {
    release_objects_and_entries(game, self->entry_store);
}

// Clears slot `index` of a 56-byte-entry table and counts the live entries down.
GT_FUNCTION(0x0887B1F4u, remove_entry_2, Word, (Game &game, Ptr<Object_0887AA74> self, s32 index)) {
    u32 counter;
    {
        GT_FRAME(0x10u);
        if (index >= 0) {
            const Ptr<Object_0887B1F4_child> child = self->slot_objects[index].f0;
            if (child != 0u) {
                const Ptr<Object_0887B1F4_table> table = child->table;
                call_pointer(game, table->fD0, {child, static_cast<u32>(index)});
            }
            const Ptr<Object_08891080_2> owner = word(game, self);
            if (owner != 0u) {
                const Ptr<Object_0887B1F4_table_v2> table = owner->method_table;
                call_pointer(game, table->f28, {owner, static_cast<u32>(index)});
                release_mapped_record(game, word(game, self), static_cast<u32>(index));
            }
            const Ptr<u32> bits = address_of(self->bitmap[index >> 5]);
            *bits &= ~(1u << (static_cast<u32>(index) & 31u));
            const u32 packed = word(game, self + 0x24u);
            const u32 live = static_cast<u32>(static_cast<s32>(packed << 2) >> 2) - 1u;
            counter = (packed & 0xC0000000u) | (live & 0x3FFFFFFFu);
            put(game, self + 0x24u, counter);
        } else {
            counter = word(game, self + 0x24u);
        }
    }
    if (static_cast<s32>(counter << 2) <= 0) return release_objects_and_entries(game, self);
    return counter << 2;
}

GT_FUNCTION(0x0887B2E4u, func_0887B2E4, Word, (Game &game, Ptr<Object_08869D28_1> self, u32 index)) {
    return remove_entry_2(game, self->entry_store, index);
}

// destroy_holder_and_records(this = a0): release_objects_and_entries(this), then the 24 records of 0x38 bytes that end at this + 0x56C are destroyed from the last to the first (the array starts at this + 0x2C): for record r, release_shared_blocks_2(r + 0x1C), destroy_shared_entry_range_2(r[4], r[5], sp), the block r[4] (when not null) freed with gt_libc_free and release_shared_blocks_2(r). v0 is the last call's.
GT_FUNCTION(0x0887B2ECu, destroy_holder_and_records, Void, (Game &game, Ptr<Object_0887AA74> self)) {
    GT_FRAME(0x20u);
    release_objects_and_entries(game, self);
    const Ptr<Object_0887B060> begin = self + 0x2Cu;
    u32 record = self + 0x56Cu;
    if (begin == record) return;
    for (u32 remaining = 0x18u; remaining != 0u; --remaining) {
        record -= 0x38u;
        release_shared_blocks_2(game, record + 0x1Cu);
        destroy_shared_entry_range_2(game, Ptr<Object_08B8ED98>(record)->f10, Ptr<Object_08B8ED98>(record)->f14, frame.at(0u));
        const u32 block = Ptr<Object_08B8ED98>(record)->f10;
        if (block != 0u) (void)gt_libc_free(game, block);
        release_shared_blocks_2(game, record);
    }
}

// Passes element `index` (56 bytes each, from +0x2C) on with `first` and `second`.
GT_FUNCTION(0x0887B740u, rebuild_element_position_entries, Void, (Game &game, Ptr<Object_0887AA74> self, u32 index, u32 first, u32 second)) {
    const Ptr<Object_0887B740_element> element = index * 56u + self;
    rebuild_two_position_entries(game, address_of(element->position_entry), first, second);
}

GT_FUNCTION(0x0887B760u, func_0887B760, Void, (Game &game, Ptr<Object_08869D28_1> self, u32 index, u32 first, u32 second)) {
    rebuild_element_position_entries(game, self->entry_store, index, first, second);
}

GT_FUNCTION(0x0887BCCCu, func_0887BCCC, Word, (Game &game, Ptr<Object_0887BCCC> self)) {
    return build_missing_child_objects(game, self->f4);
}

// clear_header_and_entries with other constants:
GT_FUNCTION(0x0887BCD4u, clear_header_and_entries_2, Word, (Game &game, Ptr<Object_0887BCD4> object)) {
    GT_FRAME(0x20u);
    const Ptr<u32> tail = address_of(object->f28);
    object->f0 = 0u;
    object->flags &= 0x80000000u;
    object->f4 = 0u;
    object->f8 = 0u;
    *tail = 0u;
    Ptr<Object_0887BCD4_entry> entry = address_of(object->entries);
    for (u32 remaining = 0x18u; remaining != 0u; --remaining) {
        entry->f0 = 0u;
        entry->f4 = 0u;
        entry->f8 = 0u;
        entry->fC = 0u;
        clear_seven_words_3(game, address_of(entry->f10));
        entry->f2C = 0u;
        entry->f30 = 0u;
        entry->f34 = 0u;
        ++entry;
    }
    const Ptr<Object_0887BCD4_result> first = address_of(object->fC);
    const Ptr<Object_0887BCD4_second> second = address_of(object->f18);
    first->f8 = 0u;
    first->f4 = 0u;
    object->f18.f0 = 0u;
    second->f8 = 0u;
    object->fC.f0 = 0u;
    second->f4 = 0u;
    *tail = 0u;
    return first;
}

// func_0887BD88(value = value): the halfword at 0x08CE2F36 becomes value & 0xFFFF; v0 = 0x08CE0000 (the lui of the address pair).
GT_FUNCTION(0x0887BD88u, func_0887BD88, Void, (Game &game, u32 value)) {
    g_offset_table_base = value;
}

// get_offset_table_value(i) -> (u16 table[i] + the u16 at 0x08CE2F36) & 0xFFFF, the table at 0x08CE2F10.
GT_FUNCTION(0x0887BD94u, get_offset_table_value, Word, (Game &game, u32 index)) {
    return (table_offset_values[index] + g_offset_table_base) & 0xFFFFu;
}

GT_FUNCTION(0x0887BDBCu, init_id_table, Word, (Game &game, u32 construct, u32 priority)) {
    // Static initialiser of a 19-entry table of 16-bit ids.
    if (construct != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const Ptr<Object_0887BDBC_table> table = pointer_cast<Object_0887BDBC_table>(table_offset_values);
    table->f10 = 5u;
    table->f18 = 6u;
    table->f16 = 7u;
    table->fC = 8u;
    table->f6 = 9u;
    table->f1A = 10u;
    table->f8 = 11u;
    table->f22 = 4u;
    table->fA = 12u;
    table->f24 = 13u;
    table->f1C = 1u;
    table->f1E = 2u;
    table->f20 = 3u;
    table->f0 = 0u;
    table->f4 = 1u;
    table->f14 = 2u;
    table->f12 = 3u;
    table->fE = 4u;
    table->f2 = 0u;
    return 0xDu;
}

GT_FUNCTION(0x0887BEA0u, func_0887BEA0, Word, (Game &game, Ptr<Object_0887BE64> self)) {
    self->method_table = methods_08CBFE58;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0887BEB0u, func_0887BEB0, Word, (Game &game, Ptr<Object_0887BE64> self)) {
    self->method_table = methods_08CBFE58;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x0887BEC0u, Class_08CBFE58_destroy_and_free, Void, (Game &game, Ptr<Object_0887BE64> self)) {
    self->method_table = methods_08CBFE58;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x0887BEF4u, func_0887BEF4, Void, (Game &game, Ptr<Object_0887BEF4> self, u32 value)) {
    self->f14 = value;
}

// Copies four floats from a1 into a0+4, one by one.
GT_FUNCTION(0x0887BEFCu, set_four_floats, Void, (Game &game, Ptr<Object_0887BEFC> target, Ptr<u32> source)) {
    for (u32 i = 0u; i < 4u; ++i) target->floats[i] = source[i];
}

GT_FUNCTION(0x0887BF24u, func_0887BF24, Void, (Game &)) {
}

GT_FUNCTION(0x0887BF2Cu, func_0887BF2C, Void, (Game &)) {
}

GT_FUNCTION(0x0887BF34u, func_0887BF34, Void, (Game &)) {
}

GT_FUNCTION(0x0887BF3Cu, func_0887BF3C, Void, (Game &)) {
}

// Clears the six slots and the words from +0x18 to +0x40.
GT_FUNCTION(0x0887BFCCu, clear_slots, Word, (Game &game, Ptr<Object_0887BFCC> self)) {
    u32 slot = self;
    for (u32 index = 0u; index != 0x6u; ++index) {
        put(game, slot, 0u);
        slot += 0x4u;
    }
    self->f40 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f30 = 0u;
    self->f34 = 0u;
    self->f38 = 0u;
    self->f3C = 0u;
    return slot;
}

} // namespace gt::game
