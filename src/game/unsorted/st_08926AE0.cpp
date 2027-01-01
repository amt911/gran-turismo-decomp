// Structured rewrites of functions from 08926AE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08926AE0 {

using namespace gt::game::structured;

namespace {

// ORs `bits` into the byte or word at `address` and answers the new value.
static u32 set_byte_bits_048(Game &game, u32 address, u32 bits) {
    const u32 value = u8_at(game, address) | bits;
    put8(game, address, value);
    return value;
}
static u32 set_word_bits_048(Game &game, u32 address, u32 bits) {
    const u32 value = word(game, address) | bits;
    put(game, address, value);
    return value;
}

} // namespace

} // namespace st_08926AE0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08926AE0;

// Updates the object (a1-a3 go on to its virtual +0x48): copies the vector at +0x50 to +0xB0 and counts the update at +0x1F4.
// The vector at +0x70 is then cleared (flag +0xC0 set) or rebuilt from +0x50 through 0x08B4A8D4 and 0x08B4A6D4.
GT_FUNCTION(0x08926AE0u, update_position_and_velocity, Void, (Game &game, Ptr<Object_08926AE0> object, Ptr<Object_08865F04_2> second, Ptr<u32> third, u32 fourth)) {
    GT_FRAME(0x40u);
    const u32 source = object + 0x50u;
    const Ptr<float> previous = object + 0xB0u;
    const Ptr<Object_08926AE0_result> result = object + 0x70u;
    reset_state_and_entries(game, address_of(object->state_and_entries));
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, previous + offset, word(game, source + offset));
    object->update_count += 1u;
    call_virtual(game, object, 0x48u, {object, second, third, fourth});
    const u32 cleared = object->state_and_entries.fB0;
    if (cleared != 0u) {
        result->f0 = 0u;
        result->fC = 0u;
        result->f4 = 0u;
        result->f8 = 0u;
        return;
    }
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame.at(offset), word(game, source + offset));
    subtract_vector4(game, frame.at(0u), frame.at(0u), previous);
    const float scale = g_frame_step;
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame.at(0x10u + offset), word(game, frame.at(offset)));
      // the address half of the scale, which the callee may leave in place
    divide_vector4_by_scalar(game, frame.at(0x10u), scale);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, result + offset, word(game, frame.at(0x10u + offset)));
}

// When the list's current 8-byte entry is empty, steps the index (backwards_flag: backwards, rewind_mode == 1: back to 0) until 0x08927BC8 accepts an entry.
// a0 = owner, a1 = list (entries, count, index). Answers 1 if the index stayed, else tells 0x089274C8 and answers 0.
GT_FUNCTION(0x08927BE4u, skip_to_usable_entry, Word, (Game &game, Ptr<Object_0891FC34_3> owner, Ptr<Object_08927148_1> list, u32 rewind_mode, u32 backwards_flag)) {
    const bool rewind = (rewind_mode & 0xFFu) == 1u;
    const bool backwards = (backwards_flag & 0xFFu) != 0u;
    GT_FRAME(0x20u);
    const u32 start = list->current_index;
    u32 index = start;
    if (list->records[start].entry_index == 0u) {
        s32 count = signed_of(list->count);
        for (s32 step = 0; step < count; ++step) {
            const Ptr<Object_089274C8_record> entry = list->records + index * 8u;
            const u32 accepted = is_slot_usable_2(game, owner, entry->f4);
            index = list->current_index;
            if (accepted != 0u) break;
            index = backwards ? index - 1u : index + 1u;
            list->current_index = index;
            if (rewind) {
                list->current_index = 0u;
                index = 0u;
            }
            count = signed_of(list->count);
            if (signed_of(index) >= count) {
                index = 0u;
                list->current_index = index;
            } else if (signed_of(index) < 0) {
                index = static_cast<u32>(count) - 1u;
                list->current_index = index;
            }
        }
    }
    if (start == index) {
        return 1u;
    }
    select_entry_from_record(game, owner, list);
    return 0u;
}

// Acts on the object (a0) while its state word +0x1FB8 is 3 and nothing holds it back: either activates the holder +0x1F70
// or, when 0x08927120 and 0x0892778C agree, goes on to 0x089281E4(object, 3).
GT_FUNCTION(0x089282E0u, update_mode_three, Void, (Game &game, Ptr<Object_0891FC34_3> object)) {
    {
        GT_FRAME(0x10u);
        if (object->mode != 3u) return;
        if (is_neither_flag_set(game, object) != 0u) return;
        const u32 pending = object->mode_counter;
        if (pending != 0u) return;
        const u32 blocked = object->step;
        if (blocked == 1u) return;
        const Ptr<Object_089282E0_record> record = func_0892778C(game, object, 3u);
        if (record->mode == 0u) {
            const Ptr<Object_0891FC34_3> holder = object->entries[0u];
            object->current_entry = holder;
            call_virtual(game, holder, 0x18u, {holder, 0u});
            object->pending_flag = 1u;
            return;
        }
        const u32 first = func_08927120(game, object);
        const u32 second = func_0892778C(game, object, 0u);
        if (first != second) return;
    }
    set_mode_and_apply(game, object, 3u);
}

// A float of the object (a0): for kind 3 (0x089277BC) the larger of 1.0 and sqrt(0x08B4A720 of the offset between two points) - 2.0,
// otherwise the float at +0xA8 of its record (0x089277B4).
GT_FUNCTION(0x08928794u, get_object_reach_distance, Float, (Game &game, Ptr<Object_0891FC34_3> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08926AB8_1, local_14, 0x14u);
    GT_LOCAL(Object_08917F78, offset_vector, 8u);
    if (forward_to_object_method(game, object) != 3u) {
        const Ptr<Object_08928794_record> record = func_089277B4(game, object);
        return record->fA8;
    }
    for (u32 offset = 0x14u; offset <= 0x20u; offset += 4u) put(game, frame.at(offset), 0u);
    const Ptr<Object_08926AB8> record = func_089277B4(game, object);
    get_vector(game, record, &local_14);
    get_three_floats(game, &offset_vector, pointer_cast<Object_08928194_1>(object));
    const float x = float_of(offset_vector.x) - float_of(local_14.x);
    const float y = float_of(offset_vector.y) - float_of(local_14.y);
    const float z = float_of(offset_vector.z) - float_of(local_14.z);
    offset_vector.x = bits_of(x);
    offset_vector.y = bits_of(y);
    offset_vector.z = bits_of(z);
    put_float(game, frame.at(4u), 1.0f);
    const float square = get_squared_length_vector3(game, pointer_cast<Vector3>(&offset_vector));
    const float reach = std::sqrt(square) - 2.0f;
    const float floor = float_at(game, frame.at(4u));
    return floor < reach ? reach : floor;
}

// Setter switch of the object (a0): when enable is non-zero, selector a1 (0..44, jump table at 0x08C8A8E0) picks which counter to
// change or which flag bits to set or clear.
GT_FUNCTION(0x0892AB78u, apply_selected_change, Void, (Game &game, Ptr<Object_0892A7F0_3> object, u32 selector, u32 enable)) {
    if (enable == 0u) return;
    if (selector >= 45u) {
        return;
    }
      // the table entry: what the selectors without a setter answer
    switch (selector) {
    case 1u:
    case 2u: {
        const u32 delta = selector == 1u ? 2u : 0xFFFFFFFEu;
        const u32 flags = object->flags;
        const u32 count = delta + object->handle;
        object->kind = 0u;
        object->handle = count;
        object->flags = flags & ~1u;
        break;
    }
    case 3u: {
        const u32 flags = object->flags;
        object->first_capped_handle = 1u;
        object->flags = flags & 0x9Du;
        break;
    }
    case 5u: {
        const u32 flags = object->flags;
        object->second_capped_half = 1u;
        object->flags = flags & ~4u;
        break;
    }
    case 6u: {
        const u32 flags = object->flags;
        object->fourth_capped_half = 1u;
        object->flags = flags & ~0x10u;
        break;
    }
    case 7u: {
        const u32 flags = object->flags;
        const u32 value = object->third_capped_half | 1u;
        object->third_capped_half = value;
        object->flags = flags & ~8u;
        break;
    }
    case 8u:
    case 9u: {
        const u32 delta = selector == 8u ? 1u : 0xFFFFFFFFu;
        const u32 count = delta + object->count;
        object->count = count;
        break;
    }
    case 4u: (void)(set_byte_bits_048(game, object + 7u, 1u)); break;
    case 11u: (void)(set_byte_bits_048(game, object + 7u, 2u)); break;
    case 12u: (void)(set_byte_bits_048(game, object + 7u, 4u)); break;
    case 13u: (void)(set_byte_bits_048(game, object + 7u, 8u)); break;
    case 14u: (void)(set_word_bits_048(game, object + 0x28u, 2u)); break;
    case 28u: (void)(set_word_bits_048(game, object + 0x28u, 1u)); break;
    case 29u: (void)(set_word_bits_048(game, object + 0x28u, 0x10u)); break;
    case 30u: (void)(set_word_bits_048(game, object + 0x28u, 0x20u)); break;
    case 31u: (void)(set_word_bits_048(game, object + 0x28u, 4u)); break;
    case 32u: (void)(set_word_bits_048(game, object + 0x28u, 8u)); break;
    case 23u: (void)(set_word_bits_048(game, object + 0x24u, 0x40u)); break;
    case 24u: (void)(set_word_bits_048(game, object + 0x24u, 0x10u)); break;
    case 25u: (void)(set_word_bits_048(game, object + 0x24u, 0x20u)); break;
    case 26u: (void)(set_word_bits_048(game, object + 0x24u, 0x80u)); break;
    case 27u: (void)(set_word_bits_048(game, object + 0x24u, 0x100u)); break;
    case 33u: (void)(set_word_bits_048(game, object + 0x24u, 2u)); break;
    case 34u: (void)(set_word_bits_048(game, object + 0x24u, 1u)); break;
    case 36u: (void)(set_word_bits_048(game, object + 0x20u, 0x80u)); break;
    case 37u:
    case 38u:
    case 39u:
    case 40u:
    case 41u:
    case 42u:
    case 43u:
    case 44u: (void)(set_word_bits_048(game, object + 0x38u, 1u << (selector - 37u))); break;
    default: break;
    }
}

// Builds a resource from a2 into +0x2C of the object (a0), asks a1's virtual +0x14 (with a2) for another and stores it in the
// state block at +0x260, which also keeps a2 at +0x98.
GT_FUNCTION(0x0892BA30u, set_up_resources_from_value, Void, (Game &game, Ptr<Object_08865F04_1> object, u32 factory, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<u8> source = func_0892B714(game, value);
    object->f2C = find_value_in_chain(game, source);
    const Ptr<Object_0892BA30_current> state = object->state;
    state->resource = call_virtual(game, factory, 0x14u, {factory, value}).v0;
    const Ptr<Object_0892BA30_current> current = object->state;
    current->f98 = value;
}

// Constructor of the object (a0): base construction, vtable, a new 0x9C-byte state block at +0x260 with its members, and at
// +0x264 the address of a shared static that is set up on first use.
GT_FUNCTION(0x0892BE4Cu, construct_input_object_with_shared_table, Void, (Game &game, Ptr<Object_0892B974> object)) {
    const Ptr<s8> guard = pointer_cast<s8>(&g_input_object_is_ready);
    const Ptr<u32> shared = table_input_object_instance;
    GT_FRAME(0x20u);
    Class_08CD9560_construct_3(game, pointer_cast<Object_08B21A98>(object));
    object->method_table = methods_08CC6740;
    const Ptr<Object_0892BB9C_record> state = static_cast<u32>(operator_new(game, 0x9Cu));
    reset_input_and_fields(game, address_of(state->input));
    func_0892B758(game, address_of(state->f78));
    state->f90.f0 = 0u;
    state->f90.f4 = 0u;
    object->member.f0 = state;
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        *shared = methods_08CC6768;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    const Ptr<Object_0892BB9C_record> block = object->member.f0;
    object->member.held = shared;
    block->f0 = 0u;
    clear_input_record(game, object->member.f0 + 4u);
    initialize_halfword_header(game, object->member.f0 + 0x40u);
    initialize_halfword_header(game, object->member.f0 + 0x5Cu);
    put(game, object->member.f0 + 0x98u, 0xFFFFFFFFu);
}

// Looks up the name in (a0, a1): when 0x0893656C finds nothing and 0x08938CB4 can build the record from the global at
// 0x08CF297C, copies it rearranged into a2 and answers 1; otherwise 0.
GT_FUNCTION(0x08930338u, load_record_by_ids, Word, (Game &game, u32 name_low, u32 name_high, Ptr<Object_08930338_2> out)) {
    GT_FRAME(0x70u);
    u32 list = SpecDB_instance(game);
    const u32 found = func_0893656C(game, list, 0u, name_low, name_high);
    list = SpecDB_instance(game);
    const u32 key = func_08936578(game, list, 0u, name_low, name_high);
    if (found != 0u || load_resource_by_key(game, g_ring_slot_table, key, frame.at(0u)) == 0u) {
        return 0u;
    }
    out->f40 = word(game, frame.at(0x38u));
    out->f0 = word(game, frame.at(0u));
    out->f4 = word(game, frame.at(4u));
    out->f44 = word(game, frame.at(0x3Cu));
    for (u32 offset = 8u; offset < 0x30u; offset += 4u) put(game, out + offset, word(game, frame.at(offset)));
    out->f30 = u8_at(game, frame.at(0x40u));
    out->f38 = word(game, frame.at(0x30u));
    out->f3C = word(game, frame.at(0x34u));
    return 1u;
}

// Finds the 64-bit id of the object (a0) with 0x089364AC (mode 0, then mode 0x26, which is then translated through
// 0x08936584) and answers what 0x089365F8 says about it; 0 when there is no id.
GT_FUNCTION(0x08930918u, find_string_for_object, Word, (Game &game, Ptr<Object_08838DA8_1> object)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_0880D054_2, local_18, 0x18u);
    Ptr<Object_089364AC> list = SpecDB_instance(game);
    u64 id = find_value_in_slot(game, list, object, 0u);
    u32 low = static_cast<u32>(id);
    u32 high = static_cast<u32>(id >> 32);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        list = SpecDB_instance(game);
        id = find_value_in_slot(game, list, object, 0x26u);
        low = static_cast<u32>(id);
        high = static_cast<u32>(id >> 32);
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            return 0u;
        }
        list = SpecDB_instance(game);
        if (has_key_for_ids(game, list, 0u, low, high) == 0u) {
            return 0u;
        }
        list = SpecDB_instance(game);
        load_record_by_key(game, list, 0u, low, high, frame.at(0u));
        low = word(game, frame.at(0u));
        high = word(game, frame.at(4u));
    }
    list = SpecDB_instance(game);
    load_record_by_key(game, list, 0u, low, high, &local_18);
    list = SpecDB_instance(game);
    return find_string_by_ids(game, list, 0u, low, high);
}

// Copies the string of entry a1 of the object's (a0) table into the buffer a2 of a3 bytes, terminates it and answers its
// length; -1 when a1 is not below the entry count.
GT_FUNCTION(0x089310A0u, copy_table_string, Word, (Game &game, u32 object, u32 index, Ptr<u8> buffer, u32 size)) {
    {
        GT_FRAME(0x20u);
        const s32 count = signed_of(get_table_entry_count(game, object));
        if (count < 0 || signed_of(index) >= count) {
            return 0xFFFFFFFFu;
        }
        const Ptr<Object_089366EC> list = SpecDB_instance(game);
        const Ptr<Object_089310A0_record> record = func_089366EC(game, list, object);
        const Ptr<Object_089310A0_table> table = record->table;
        const Ptr<Object_089310A0_strings> strings = address_of(table->f10[table->string_index]);
        const u32 offset = word(game, table + index * 8u + 0x10u);
        libc_strncpy(game, buffer, address_of(strings->string_data[offset]), size);
        put8(game, buffer + size - 1u, 0u);
    }
    return gt_libc_strlen(game, buffer);
}

// Gets the 64-bit id of a1 (0x089364AC, mode 0x23) and answers what 0x08931D70(a0, -1, id) says; 0 when there is no id.
GT_FUNCTION(0x08931E54u, apply_id_found_by_name, Word, (Game &game, Ptr<Object_08838DA8> object, Ptr<Object_08838DA8_1> name)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> list = SpecDB_instance(game);
    const u64 id = find_value_in_slot(game, list, name, 0x23u);
    const u32 low = static_cast<u32>(id);
    const u32 high = static_cast<u32>(id >> 32);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        return 0u;
    }
    return update_pair_state_for_key(game, object, 0xFFFFFFFFu, low, high);
}

// Unpacks the record of the id at +0xD8 of the object (a0) and stores what 0x089324EC makes of four of its byte pairs at
// +0x14F..+0x152. Answers 1, or 0 when 0x089368DC does not know the id.
GT_FUNCTION(0x08933FB8u, load_four_converted_bytes, Word, (Game &game, Ptr<Object_0892C9F0> object)) {
    GT_FRAME(0x30u);
    const u32 low = word(game, object + 0xD8u);
    const u32 high = word(game, object + 0xDCu);
    Ptr<Object_089364AC> list = SpecDB_instance(game);
    if (has_key_for_ids(game, list, 0u, low, high) == 0u) {
        return 0u;
    }
    list = SpecDB_instance(game);
    load_record_by_key(game, list, 0u, low, high, frame.at(0u));
    const u32 first_bytes[4] = {7u, 0xDu, 0x12u, 0x18u};
    const u32 second_bytes[4] = {4u, 0xAu, 0xFu, 0x15u};
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 first = u8_at(game, frame.at(first_bytes[i]));
        const u32 second = u8_at(game, frame.at(second_bytes[i]));
        put8(game, object + 0x14Fu + i, func_089324EC(game, object, 1u, first, second));
    }
    return 1u;
}

} // namespace gt::game
