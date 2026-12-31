// Structured rewrites of functions from 0888A9B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888A9B8 {

using namespace gt::game::structured;

namespace {

// A big-endian word read into host order, or the reverse (`wsbw`).
static u32 swapped_028(u32 value) { return __builtin_bswap32(value); }

} // namespace

} // namespace st_0888A9B8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888A9B8;

// Sets up entry `index` of the object from 16 bytes at `source`, two words and 16 colour-like values (chosen by the byte at
// +0x1C35). With a non-zero flag byte it also hands the entry to two lists and refills the 100 values of the index's block.
GT_FUNCTION(0x0888A9B8u, initialize_entry, Word, (Game &game, Ptr<Object_0888A9B8> object, u32 index, Ptr<u8> source, u32, u32 field_18, u32 field_1C, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<Object_0888A878> entry = address_of(object->nodes[index]);
    libc_strncpy(game, address_of(entry->name[0u]), source, 0x10u);
    entry->link = field_18;
    entry->link2 = field_1C;
    entry->position = 0xFFFFu;
    entry->f11 = 0u;
    entry->flagged = 0u;
    entry->level = 0u;
    const auto current_colour = [&] { return object->colour_mode == 0u ? 0x481907FFu : 0xFFFFFFFFu; };
    const u32 head_colour = current_colour();
    entry->key_high = 0u;
    entry->key_low = head_colour;
    u32 colour = 0u;
    for (u32 i = 0u; i < 16u; ++i) {
        colour = current_colour();
        entry->time_gaps[i] = colour;
        entry->scaled_time_gaps[i] = 0u;
    }
    if (flag != 0u) {
        copy_record_2(game, address_of(object->nodes[index + 4u]), entry);
        copy_record_2(game, address_of(object->nodes[index + 8u]), entry);
        const Ptr<Object_08867DE8_extra> block = address_of(object->extras[index]);
        block->f0 = 0u;
        block->f2 = 0u;
        block->f4 = 0u;
        for (u32 i = 0u; i < 100u; ++i) {
            colour = current_colour();
            block->colours[i] = colour;
        }
    }
    return colour;
}

// For each of the `count` halfword ids in `table`: passes the start type of `handle` to the id's slot and refreshes the id's
// entry. Then sends one message of type 9 per id to the object at +0x18.
GT_FUNCTION(0x0888B4E0u, Class_08CC1B78_apply_start_type_to_cars, Void, (Game &game, Ptr<Object_0888B1F8> object, u32 handle, Ptr<u16> table, s32 count)) {
    GT_FRAME(0xD0u);
    if (count <= 0) return;
    Ptr<u16> cursor = table;
    s32 done = 0;
    do {
        const Ptr<Object_08865F04_2> pool = object->entry_list;
        const u32 id = *cursor;
        const Ptr<Object_088D2A74> slot_object = pointer_cast<Object_088D2A74>(pool->race_session.channel.first_node);
        const u32 type = RaceParameter_start_type(game, handle);
        apply_table_entry_to_slot(game, slot_object, id, type);
        const Ptr<Object_088D089C> found = get_slot_subobject(game, object->entry_list, id);
        ++done;
        ++cursor;
        func_088D089C(game, found);
    } while (count != done);

    cursor = table;
    done = 0;
    do {
        const u32 id = *cursor;
        const Ptr<Object_08865F04_4> target = object->callback_target;
        put(game, frame.at(8u), id);
        put(game, frame.at(0u), 9u);
        ++done;
        ++cursor;
        invoke_object_callback(game, pointer_cast<Object_088936A4>(target), frame.at(0u));
    } while (count != done);
}

// Runs the optional callback at +0x2C with (first, second, the word at +0x30), then sends message 0x1D carrying the three
// arguments to the object at +0x18.
GT_FUNCTION(0x0888C03Cu, Class_08CC1B78_call_hook_and_post_message, Word, (Game &game, Ptr<Object_0888B1F8> object, u32 first, u32 second, u32 third)) {
    GT_FRAME(0xC0u);
    const u32 callback = object->hook_callback;
    if (callback != 0u) call_pointer(game, callback, {first, second, object->callback_context, third});
    const Ptr<Object_08865F04_4> target = object->callback_target;
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0x10u), third);
    put(game, frame.at(0u), 0x1Du);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(target), frame.at(0u));
}

// Collects those of the two ids whose entries qualify (flags clear, and for record flag 8 far enough from the other id's
// position and longer than it) and passes the list to the object's +0x70 virtual. The result is 0 without record flags 0x18.
GT_FUNCTION(0x0888E81Cu, Class_08CC1B78_dispatch_qualifying_pair, Word, (Game &game, Ptr<Object_0888B1F8> object, u32 first, u32 second)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_20, 0x20u);
    const Ptr<Object_0888E81C_record> record = func_0889417C(game, object->fC);
    const u32 flags = record->flags;
    const Ptr<Object_088D1858_2> enabled_byte = pointer_cast<Object_088D1858_2>(object->entry_list->race_session.channel.head);
    if ((flags & 0x18u) == 0u) {
        return 0u;
    }
    const u32 ids = frame.at(4u);
    put(game, ids + 4u, 0xFFFFFFFFu);
    put(game, ids, 0xFFFFFFFFu);
    const u32 first_valid = is_mask_bit_set_2(game, object->entry_list, first);
    put(game, ids, first_valid != 0u ? first : word(game, ids));
    const u32 second_valid = is_mask_bit_set_2(game, object->entry_list, second);
    put(game, ids + 4u, second_valid != 0u ? second : word(game, ids + 4u));

    s32 collected = 0;
    for (u32 which = 0u; which != 2u; ++which) {
        const u32 id = word(game, ids + which * 4u);
        if (signed_of(id) < 0) continue;
        const Ptr<Object_0888E81C_entry> entry = get_slot_subobject(game, object->entry_list, id);
        if (entry->f25 != 0u) continue;
        if (entry->f27 != 0u) continue;
        if (entry->f26 != 0u) continue;
        if (enabled_byte->entries[0u].f0 == 0u) continue;
        if ((record->flags & 8u) == 0u) {
            ++collected;  // counted without storing the id
            continue;
        }
        const u32 position = entry + 0x1BCu;
        local_20 = position;
        const Ptr<Object_0888E81C_other> other = get_slot_subobject(game, object->entry_list, which != 0u ? first : second);
        const u32 difference = frame.at(0xCu);
        const Ptr<Object_0888E81C_other_position> other_position = address_of(other->position);
        const u32 x = other_position->x;
        put(game, frame.at(0x24u), other_position);
        put(game, difference, x);
        const u32 y = other_position->y;
        const Ptr<float> own_position = word(game, frame.at(0x20u));
        put(game, difference + 4u, y);
        put(game, difference + 8u, other_position->f8);
        put(game, difference + 0xCu, other_position->fC);
        subtract_vector4(game, difference, difference, own_position);
        const float distance = std::sqrt(get_squared_length_vector4(game, difference)) * 216.0f;
        if (distance <= 30.0f) continue;
        const float own_length = std::sqrt(get_squared_length_vector4(game, word(game, frame.at(0x20u))));
        const float other_length = std::sqrt(get_squared_length_vector4(game, word(game, frame.at(0x24u))));
        if (own_length <= other_length) continue;
        put16(game, frame.at(0u) + static_cast<u32>(collected) * 2u, id);
        ++collected;
    }
    if (collected <= 0) return 2u;
    put8(game, object->entry_list->race_session.channel.head, 0u);
    return call_slot(game, object, 0x70u, {object, object->entry_list + 4u, frame.at(0u), static_cast<u32>(collected), 0u, 0u}).v0;
}

// Teardown, only when the byte at +0x1D4 is set: destroys and frees the 4 objects at +0x1A0 and the 4 x 2 objects at
// +0x1B0, releases the block at +0x184 and clears the byte.
GT_FUNCTION(0x0888EA68u, release_loaded_objects, Void, (Game &game, Ptr<Object_0888EA68> object)) {
    GT_FRAME(0x30u);
    const u32 active = object->is_active;
    if (active == 0u) return;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0888EA68_slot> slot = address_of(object->slots[i]);
        const Ptr<Object_0881AFA0_1> held = slot->f0;
        if (held == 0u) continue;
        release_info_and_object(game, held);
        operator_delete(game, held);
        slot->f0 = 0u;
    }
    for (u32 row = 0u; row < 4u; ++row) {
        for (u32 column = 0u; column < 2u; ++column) {
            const Ptr<Object_0888EA68_slot_v2> slot = object + 0x1B0u + row * 8u + column * 4u;
            const Ptr<Object_08866510_4> held = slot->f0;
            if (held == 0u) continue;
            release_held_object_2(game, held);
            operator_delete(game, held);
            slot->f0 = 0u;
        }
    }
    const Ptr<Object_0888EA68_block> block = object->loaded_block;
    if (block != 0u) {
        operator_delete_array(game, block);
        object->loaded_block = 0u;
    }
    object->is_active = 0u;
}

// Looks up item `item` of the record found for (object, key) and hands its id and car code to `target`; returns 1 on
// success and 0 otherwise.
GT_FUNCTION(0x08890330u, assign_record_item, Void, (Game &game, u32 value, u32 record_key, s32 item, Ptr<Object_08866510_4> target)) {
    const u32 object = value;
    const u32 key = record_key;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0881AFA0_1, selection, 0u);
    create_car_parameter(game, &selection, 0u);
    const auto apply = [&] {
        if (send_entry_value_by_id(game, object, key, &selection) == 0u) return false;
        const Ptr<Object_08890330_record> record = find_entry_by_id(game, object, key);
        if (record == 0u) return false;
        if (item >= signed_of(get_entry_item_count(game, object, key))) return false;
        const Ptr<Object_08890330_items> items = swapped_028(record->items);
        const u32 id = items[item].f0;
        CarParameter_car_code(game, address_of(selection));
        assign_record(game, target, swapped_028(id));
        return true;
    };
    const u32 success = apply() ? 1u : 0u;
    release_info_and_object(game, &selection);
}

// Compacts the data of the two record tables (+0xE8 and +0xF0) of the object's big-endian header so that each block
// follows the previous one, and takes the consumed bytes off the size at +0xC. A header with +4 zero is set up and
// finished around it.
GT_FUNCTION(0x08890788u, compact_record_table_data, Void, (Game &game, Ptr<Object_0888F53C> object)) {
    GT_FRAME(0x40u);
    const Ptr<Object_0888F53C_1> header = object->header;
    const bool fresh = header->base_address == 0u;
    if (fresh) relocate_file_pointers(game, object);

    u32 total = 0u;
    Ptr<u8> end = 0u;  // where the previous record's routine stopped
    const auto compact = [&](Ptr<Object_08890788_table_compact> table, u32 stride, u32 routine) {
        const s32 first_count = signed_of(swapped_028(table->f0));
        u32 record = swapped_028(table->f4);
        if (first_count <= 0) return;
        s32 index = 0;
        do {
            if (index > 0 || end != 0u) {
                const Ptr<u8> source = swapped_028(word(game, record + 8u));
                const u32 size = swapped_028(word(game, record + 0xCu));
                gt_libc_memmove(game, end, source, size);
                put(game, record + 8u, swapped_028(end));
            }
            end = call_address(game, routine, {record, frame.at(0u)}).v0;
            total += word(game, frame.at(0u));
            record += stride;
            ++index;
        } while (index < signed_of(swapped_028(table->f0)));
    };
    compact(address_of(header->word_table), 0x20u, 0x0888FE08u);
    compact(address_of(header->halfword_table), 0x10u, 0x0888FE40u);

    const u32 size = swapped_028(swapped_028(header->size) - total);
    header->size = size;
    if (fresh) unrelocate_file_pointers(game, object);
}

// Fills the big-endian structure of the object: `value` at +0xE0, the byte `option` at +0x64, a 64-bit value at +0x18,
// and copies 17 words of the record chosen by (group, item). Returns that record's +0x7C word byte-reversed.
GT_FUNCTION(0x08890D80u, update_replay_header_for_entry, Void, (Game &game, Ptr<u32> object, u32 value, Ptr<Object_08865F04_2> group, u32 item, u32 option)) {
    GT_FRAME(0x20u);
    load_secondary_entry_fields(game, object);
    const Ptr<Object_08890D80_structure> structure = func_0888F548(game, pointer_cast<Object_0888F53C>(object));
    structure->option_flag = swapped_028(option & 0xFFu);
    structure->fE0 = swapped_028(value);
    const u64 stamp = get_local_time_seconds(game);
    structure->stamp_high = swapped_028(static_cast<u32>(stamp >> 32));
    structure->stamp_low = swapped_028(static_cast<u32>(stamp));
    relocate_file_pointers(game, pointer_cast<Object_0888F53C>(object));
    const Ptr<Object_08890D80_header> header = get_entry_address_for_stream_record(game, object, 0u);
    const u32 stored_destination = header->stored_destination;
    const Ptr<Object_08890D80_record> record = get_entry_data(game, group, item);
    const u32 record_word_7C = record->f7C;
    const Ptr<Object_08890D80_destination> destination = swapped_028(stored_destination);
    destination->f7C = record_word_7C;
    for (u32 i = 0u; i < 16u; ++i) destination->f80[i] = record->f80[i];
    // +0x7C is read again after the store to +0x78: the two may overlap.
    const u32 first_reversed = swapped_028(record->f7C);
    structure->first_reversed[0u] = first_reversed;
    const u32 second_reversed = swapped_028(record->f7C);
    structure->f70[0u] = 0xFFFFu;
    structure->second_reversed[0u] = second_reversed;
}

} // namespace gt::game
