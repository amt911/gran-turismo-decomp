// Structured rewrites of functions from 08890E8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08890E8C {

using namespace gt::game::structured;

namespace {

// The optional fields of a record: which header bit announces each, which reader decodes it and where it lands.
struct OptionalField_029 {
    u32 mask;
    u32 reader;
    u32 offset;
};

static constexpr OptionalField_029 optional_fields_029[] = {
    {0x800u, 0x08BABCBCu, 0x0u},  {0x1000u, 0x08BABCBCu, 0x1u},  {0x8u, 0x08BABCF4u, 0x2u},    {0x2u, 0x08BABD2Cu, 0x4u},
    {0x10u, 0x08BABCF4u, 0x6u},   {0x20u, 0x08BABCBCu, 0x7u},    {0x1u, 0x08BABD2Cu, 0x8u},    {0x4u, 0x08BABD2Cu, 0xAu},
    {0x80u, 0x08BABD2Cu, 0xCu},   {0x40u, 0x08BABD2Cu, 0xEu},    {0x2000u, 0x08BABCBCu, 0x14u}, {0x100u, 0x08BABD2Cu, 0x10u},
    {0x200u, 0x08BABCF4u, 0x12u}, {0x400u, 0x08BABCF4u, 0x13u},
};

} // namespace

} // namespace st_08890E8C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08890E8C;

// Fills the big-endian block of `object` from the car `source`: the flag byte, a pair of words, four entries and, when
// the flag is set, the value of the handle at source+0x628. Returns that last (swapped) value.
GT_FUNCTION(0x08890E8Cu, update_replay_header_for_entries, Void, (Game &game, Ptr<u32> object, Ptr<Object_08865F04_2> source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    load_secondary_entry_fields(game, object);
    const Ptr<Object_08890D80_structure> block = func_0888F548(game, pointer_cast<Object_0888F53C>(object));
    block->option_flag = __builtin_bswap32(flag);
    block->fE0 = __builtin_bswap32(word(game, source + 0x38u));
    const u64 pair = get_local_time_seconds(game);
    block->stamp_high = __builtin_bswap32(static_cast<u32>(pair >> 32));
    block->stamp_low = __builtin_bswap32(static_cast<u32>(pair));
    for (u32 entry = 0u; entry != 4u; ++entry) {
        const Ptr<Object_08890E8C_record> record = get_entry_data(game, source, entry);
        block->first_reversed[entry] = __builtin_bswap32(record->f70);
        block->second_reversed[entry] = __builtin_bswap32(record->f7C);
        const u32 half = find_position_of_id(game, source, entry);
        block->f70[entry] = __builtin_bswap16(static_cast<u16>(half));
    }
    const Ptr<Object_088CEA34> handle = pointer_cast<Object_088CEA34>(source->race_session.channel.owner_thread);
    u32 value = 0u;
    if (flag != 0u && handle != 0u) value = __builtin_bswap32(func_088CEF68(game, handle));
    block->f6C = value;
}

// When the byte at object+0xAC is set, moves the pending pair at +0xA4 / +0xA8 into the first two words and hands it to
// 0x0888F53C on object+8.
GT_FUNCTION(0x08891140u, apply_pending_data, Void, (Game &game, Ptr<Object_08891140> object)) {
    const u32 pending = object->pending_flag;
    if (pending == 0u) {
        return;
    }
    const u32 first = object->pending_first;
    const u32 second = object->pending_second;
    object->pending_first = 0u;
    object->f0 = first;
    object->f4 = second;
    object->pending_second = 0u;
    func_0888F53C(game, address_of(object->f8), first, second);
}

// When 0x08891124 accepts the new pair (a1, a2), keeps the object's old pair at +0xA4 / +0xA8, installs the new one, calls
// 0x0888F53C on object+8 and sets the byte at +0xAC. Returns whether it did.
GT_FUNCTION(0x088917B4u, swap_replay_buffer, Word, (Game &game, Ptr<Object_088917B4> object, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    if (is_replay_data_valid(game, first) == 0u) {
        return 0u;
    }
    const u32 old_first = object->f0;
    const u32 old_second = object->f4;
    object->f0 = first;
    object->pending_first = old_first;
    object->pending_second = old_second;
    object->f4 = second;
    func_0888F53C(game, address_of(object->f8), first, second);
    object->pending_flag = 1u;
    return 1u;
}

// When 0x08891488 accepts the object, rebuilds what hangs from it (fields +0xC, +0x20, +0x34, +0x40 and +0x4C) and
// returns 1; returns 0 otherwise.
GT_FUNCTION(0x08892474u, rebuild_replay_objects, Word, (Game &game, Ptr<Object_08891014> object)) {
    GT_FRAME(0x10u);
    if (signed_of(func_08891488(game, object)) < 0) {
        return 0u;
    }
    func_088F8A84(game, object->fC, object->f20, 0u);
    const Ptr<Object_0889605C> parts = func_088984D4(game, object->fC, object->f20);
    const u32 field_40 = object->sizes[2u];
    attach_replay_buffer(game, object->entries[2u], object->buffers[2u], field_40);
    const Ptr<Object_08894B60> second = get_secondary_entry_data(game, object->entries[2u], 0u);
    const u32 third = get_secondary_entry_word(game, object->entries[2u], 0u);
    attach_source_and_reset(game, parts, second, third);
    const Ptr<Object_0888F53C> source = object->entries[2u];
    const Ptr<Object_08892468> head = object->head;
    const Ptr<Object_088921E0_1> block = func_0888F548(game, source);
    const Ptr<Object_08865F04_2> field_c = object->fC;
    const Ptr<Object_08865F04_2> field_4 = object->f4;
    func_08892468(game, head, block, 0u, 2u, field_4, field_c);
    flag_and_dispatch_by_state(game, parts);
    return 1u;
}

// When 0x08892474 did nothing but 0x08891290 applies to the object, rebuilds the entry selected by the slot at +0x74
// (0x481907FF at +0x50 + 4 * slot means none) and ends in 0x088963C4 on the parts kept at +0x28.
GT_FUNCTION(0x08892544u, rebuild_current_replay_entry, Void, (Game &game, Ptr<Object_08891014> object)) {
    Ptr<Object_0889605C> parts = 0u;
    {
        GT_FRAME(0x10u);
        if (rebuild_replay_objects(game, object) != 0u) return;
        if (is_current_slot_value_set(game, object) == 0u) return;
        const u32 slot_address = object + object->current_index * 4u;
        const u32 selected = word(game, slot_address + 0x50u);
        if (selected == 0x481907FFu) {
            return;
        }
        func_0889144C(game, object);
        const Ptr<Object_0889605C> built = func_088984D4(game, object->fC, object->f1C);
        const u32 entry = object + object->current_index * 4u;
        object->second_stream = built;
        const u32 field_38 = word(game, entry + 0x38u);
        attach_replay_buffer(game, word(game, entry + 0x44u), word(game, entry + 0x2Cu), field_38);
        const u32 first_slot = object->current_index;
        const Ptr<Object_0889605C> kept = object->second_stream;
        const Ptr<Object_08894B60> second = get_secondary_entry_data(game, object->entries[first_slot], 0u);
        const u32 third = get_secondary_entry_word(game, object->entries[object->current_index], 0u);
        attach_source_and_reset(game, kept, second, third);
        const u32 last_slot = object->current_index;
        const Ptr<Object_08892468> head = object->head;
        const Ptr<Object_088921E0_1> block = func_0888F548(game, object->entries[last_slot]);
        const u32 field_1c = object->f1C;
        const Ptr<Object_08865F04_2> field_4 = object->f4;
        const Ptr<Object_08865F04_2> field_c = object->fC;
        func_08892468(game, head, block, 0u, field_1c, field_4, field_c);
        parts = object->second_stream;
    }
    flag_and_dispatch_by_state(game, parts);
}

// Clears the three counters at +0x8450 of the object and initialises four rows (0x3E8 apart) of its three tables at +0x38,
// +0x184 and +0x2D0.
GT_FUNCTION(0x088931A0u, reset_row_records, Void, (Game &game, Ptr<Object_088931A0> object)) {
    GT_FRAME(0x20u);
    object->f8458 = 0u;
    object->f8450 = 0u;
    object->f8454 = 0u;
    for (u32 row = 0u; row != 4u; ++row) {
        const u32 offset = row * 0x3E8u;
        clear_table_record_fields(game, object + 0x38u + offset);
        clear_table_record_fields(game, object + 0x184u + offset);
        clear_table_record_fields(game, object + 0x2D0u + offset);
    }
}

// Under the mutex at object+4 swaps the signed bytes at +1 and +2; then, if the flag at +0x2C is 1, clears it and sends
// message 0x1A to the object through 0x0889349C.
GT_FUNCTION(0x088937E0u, swap_buffers_and_notify, Void, (Game &game, Ptr<Object_088932A0> object)) {
    GT_FRAME(0xB0u);
    const u32 lock = object + 4u;
    gt_libc_page_heap_heap_lock(game, lock);
    const s32 first = object->first_index;
    const s32 second = object->second_index;
    object->second_index = static_cast<u32>(first);
    object->first_index = static_cast<u32>(second);
    gt_libc_page_heap_heap_unlock(game, lock);
    const u32 flag = object->f2C;
    if (flag != 1u) return;
    object->f2C = 0u;
    const u32 message = frame.at(0x0u);
    put(game, message, 0x1Au);
    put(game, message + 0x8u, 0u);
    put(game, message + 0xCu, 0u);
    put(game, message + 0x10u, 0u);
    put8(game, message + 0x14u, 0u);
    invoke_stored_callback(game, object, message);
}

// Reads an array from the stream at a1 (a count, then 32-byte elements) into the record a0 points to, and returns the
// stream position after it.
GT_FUNCTION(0x08893E30u, read_array_from_buffer, Void, (Game &game, Ptr<Object_08890418_1> holder, Ptr<Object_08893E30_1> stream)) {
    GT_FRAME(0x10u);
    const Ptr<u8> elements = address_of(stream->elements);
    const u32 count = stream->count;
    holder->record->count = count;
    const Ptr<Object_08893E30_record> record = holder->record;
    const u32 bytes = record->count * 32u;
    gt_libc_memcpy(game, record->f8, elements, bytes);
}

// Splits item a1 - 1 of the object's series of doubling groups (1, 2, 4, ...) into group and position, and passes them to
// 0x08B1CA60 on object+0x28: the group as a run of ones, one more bit, then the position in `group` bits.
GT_FUNCTION(0x08894B70u, write_gamma_coded_number, Void, (Game &game, Ptr<Object_08894B70> object, u32 number)) {
    const Ptr<Object_08B1C920> writer = address_of(object->bit_stream);
    u64 position = 0u;
    u32 group = 0u;
    {
        GT_FRAME(0x20u);
        if (number > 1u) {
            position = number - 1u;
            u64 size = 1u;
            do {
                position -= size;
                ++group;
                size = u64{1} << (group & 63u);
            } while (position >= size);
        }
        write_bits(game, writer, number != 0u ? 1u : 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, group);
        write_bits(game, writer, 0u, 0u, 0u, 1u);
    }
    write_bits(game, writer, 0u, static_cast<u32>(position), static_cast<u32>(position >> 32), group);
}

// Produces the next record of the stream reader a0 into a1: decodes the optional fields it announces (or repeats the
// previous ones), advances the counters and returns 1; returns 0 when there is nothing to decode.
GT_FUNCTION(0x088951FCu, read_next_input_record, Word, (Game &game, Ptr<Object_08894B70> reader, u32 destination)) {
    GT_FRAME(0x40u);
    clear_input_state(game, destination);
    if (reader->is_done != 0u) {
        return 0u;
    }
    const Ptr<Object_088951FC_header> header = func_08894B60(game, reader->header);

    bool available = false;
    if (signed_of(reader->record_count) < signed_of(__builtin_bswap32(header->record_count))) {
        const u32 room = __builtin_bswap32(header->room);
        const u32 used = reader->bit_stream.cursor - reader->bit_stream.f0;
        available = used < room;
    }

    u32 produced = 0u;
    if (available) {
        const Ptr<Object_08894E24_sub> current = reader->f1C;
        const u32 decoded = frame.at(0x0u);
        copy_input_state(game, decoded, current);
        const s32 value = current->input;
        current->f40 = static_cast<u32>(value);
        const s32 magnitude = value > -value ? value : -value;
        if (magnitude >= 0x10) {
            const s32 predicted = value * 2 - current->input_state.f4;
            const s32 limited = predicted >= 0x1001 ? 0x1000 : (predicted > -0x1000 ? predicted : -0x1000);
            current->f40 = static_cast<u32>(limited);
        }
        const u32 result = current->f40;
        const s32 repeats = signed_of(reader->repeat_count);
        put16(game, frame.at(0x4u), result);
        if (repeats <= 0) {
            const u32 flags = read_gamma_coded_number(game, reader) - 1u;
            for (const OptionalField_029 &field : optional_fields_029) {
                if ((flags & field.mask) != 0u) call_address(game, field.reader, {reader, frame.at(field.offset)});
            }
            if ((flags & 0x4000u) != 0u) {
                const s32 extra = signed_of(read_gamma_coded_number(game, reader) - 1u);
                s32 index = 0;
                for (; index < extra; ++index) {
                    add_packed_value_to_byte_2(game, reader, frame.at(0x16u) + static_cast<u32>(index));
                }
                if (extra < 10) {
                    do {
                        put8(game, frame.at(0x16u) + static_cast<u32>(index), 0u);
                        ++index;
                    } while (index != 10);
                }
                put8(game, frame.at(0x3u), static_cast<u32>(extra));
            }
            reader->repeat_count = read_gamma_coded_number(game, reader);
        }
        copy_input_state(game, destination, decoded);
        produced = 1u;
    } else {
        func_08894E10(game, reader);
    }

    const u32 next_position = reader->record_count + 1u;
    const u32 remaining = reader->repeat_count - 1u;
    const Ptr<Object_08894E24_sub> current = reader->f1C;
    reader->repeat_count = remaining;
    reader->record_count = next_position;
    copy_input_state(game, current + 0x20u, current);
    copy_input_state(game, current, destination);
    const s32 limit = signed_of(__builtin_bswap32(header->record_count));
    if (signed_of(reader->record_count) >= limit) func_08894E10(game, reader);
    return produced;
}

} // namespace gt::game
