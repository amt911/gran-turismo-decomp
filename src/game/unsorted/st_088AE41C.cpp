// Structured rewrites of functions from 088AE41C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks the key a2 up in the map of the container a1 (under its lock) and copies the entry's {value, counted pointer} into the
// pair a0, adding a use; a missing or dead entry gives {0, 0}. Returns a0.
GT_FUNCTION(0x088B0638u, get_shared_value_by_key, Void, (Game &game, Ptr<Object_088B0638> pair, Ptr<Object_088B0638_1> container, u32 key)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08ACD404_1> lock = container + 0x20u;
    GT_LOCAL(Object_08B93CD8, key_slot, 4u);
    RecursiveLock_acquire(game, lock);
    String_construct_characters(game, &key_slot, key, frame.at(0x1u));
    const Ptr<Object_08BAED18_result> node = find_equal_string_key(game, address_of(container->f8), pointer_cast<Object_08BAED18_1>(&key_slot));

    Ptr<Object_088B0638_counted> counted = 0u;
    bool alive = false;
    if (container + 0xCu != node) {
        counted = node->counted_value;
        alive = counted != 0u && counted->f4 != 0u;
    }
    if (alive) {
        pair->counted = counted;
        // read again: the store above may overlap the count
        if (counted->f4 != 0u) count_up(game, counted + 4u);
        pair->f0 = node->f14;
    } else {
        pair->f0 = 0u;
        pair->counted = 0u;
    }

    const u32 data = key_slot.string_data;
    const u32 holder = data - 0xCu;
    if (holder != data_shared_empty_cell) {
        const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(references) <= 0) free_memory_3(game, holder);
    }
    RecursiveLock_release(game, lock);
}

// For an active object (a0: +8 set, byte +0x328 set), runs element number 0x088B16A4(a1) of the table at +0x2CC with the count a2
// and the scale f12; returns that result times 3.6 as an integer, or 0 when there is nothing to run.
GT_FUNCTION(0x088B17A8u, compute_element_speed_kmh, Word, (Game &game, Ptr<Object_088B16E0> object, u32 source, u32 count, float scale)) {
    GT_FRAME(0x100u);
    if (object->element == 0u || u8_at(game, object + 0x328u) == 0u) {
        return 0u;
    }
    const Ptr<Object_088BA628> matrix = address_of(object->matrix);
    const u32 index = get_class_of_kind(game, source);
    const Ptr<u8> element = object->entry_indices[index];
    if (element == 0u) {
        return 0u;
    }
    const u32 request = frame.at(0x0u);
    GT_LOCAL(Object_088BB178, result, 0x10u);
    put(game, request + 0xCu, 0xFFFFFFFFu);
    put(game, request, count);
    put(game, request + 0x4u, 0u);
    put(game, request + 0x8u, 0u);
    decode_and_adjust_parameters(game, &result, element, request, matrix, index);
    const float speed = get_min_neighbor_key_value(game, object->element, address_of(result), matrix, request, scale);
    return static_cast<u32>(gt::trunc_word(psp_mul(speed, float_of(0x40666666u))));
}

// Loads two settings of the object a0 from the source a1: the bytes at +0x329 and +0x32A, the 64-bit word at +0x308 and the
// block at +0x310.
GT_FUNCTION(0x088B1A24u, load_settings_from_buffer, Word, (Game &game, Ptr<Object_088B16E0> object, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, reader, 0u);
    const u32 value = frame.at(0x8u);
    reader = source;
    read_settings_and_stream_byte_void(game, address_of(reader), object + 0x329u);
    read_eight_bytes_2(game, address_of(reader), value);
    const u32 low = word(game, value);
    const u32 high = word(game, value + 4u);
    object->seed_low = low;
    object->seed_high = high;
    read_from_stream(game, address_of(object->settings_buffer), address_of(reader));
    return read_settings_byte_returning_reader(game, address_of(reader), object + 0x32Au);
}

// Saves the settings of the object a0 into the buffer a1: clears it, then writes the byte +0x329, the 64-bit word +0x308, the
// block +0x310 and the byte +0x32A.
GT_FUNCTION(0x088B1C04u, save_settings_to_buffer, Word, (Game &game, Ptr<Object_088B16E0> object, Ptr<u8> buffer)) {
    GT_FRAME(0x20u);
    const u32 size = get_offset_lookup_result(game, object->element_pool.count);
    gt_libc_memset(game, buffer, 0u, size);
    const u32 writer = frame.at(0x0u);
    const u32 value = frame.at(0x8u);
    put(game, writer, buffer);
    write_settings_and_stream_byte_void(game, writer, object + 0x329u);
    const u32 high = object->seed_high;
    const u32 low = object->seed_low;
    put(game, value + 4u, high);
    put(game, value, low);
    write_eight_bytes(game, writer, value);
    write_to_stream(game, address_of(object->settings_buffer), writer);
    return write_settings_byte_returning_writer(game, writer, object + 0x32Au);
}

// Init of the object a0 with the parent a1 from the source record a2: its owner, table of four elements, 64-bit seed, block +0x310
// (filled through three iterators over the 0x400-byte records at +0x2DC) and the flag bytes +0x328..+0x32A.
GT_FUNCTION(0x088B1F60u, initialize_from_source_record, Word, (Game &game, Ptr<Object_088B16E0> object, Ptr<Object_088984E4> parent, Ptr<Object_088B1F60_2> source)) {
    u32 result = 0u;
    GT_FRAME(0xC0u);

    const Ptr<Object_088B1C94> entry = source->source_entry;
    object->element = entry;
    const bool accepted = entry != 0u && call_virtual(game, entry, 8u, {entry}).v0 != 0u;
    put8(game, object + 0x328u, accepted ? 1u : 0u);
    put8(game, object + 0x329u, 2u);

    object->fC = source->f4;
    const Ptr<Object_088BADB4_1> made = func_088BA61C(game);
    unpack_parameters_with_override(game, address_of(object->matrix), made, 1u);
    for (u32 i = 0u; i != 4u; ++i) object->entry_indices[i] = source->entry_indices[i];

    const u32 first_value = source->fC;
    const u32 old_low = object->factor_low;
    const u32 old_high = object->factor_high;
    object->f2F8 = first_value;
    const u32 packed = source->f10;
    u32 seed_low = (packed << 16) | 0x330Eu;
    u32 seed_high = packed >> 16;
    object->seed = packed;
    if ((old_low | old_high) != 0u) {
        const u64 joined = modulo_unsigned_int64(game, seed_low, seed_high, old_low, old_high);
        seed_low = static_cast<u32>(joined);
        seed_high = static_cast<u32>(joined >> 32);
    }
    object->seed_low = seed_low;
    object->seed_high = seed_high;

    // Each iterator is {table, 0, owner, three result words}.
    u32 count = object->element_pool.count;
    Ptr<Object_088B4740> begin = pointer_cast<Object_088B4740>(object->element_pool.elements);
    put(game, frame.at(0x30u), 0x088B448Cu);
    put(game, frame.at(0x38u), parent);
    put(game, frame.at(0x68u), parent);
    put(game, frame.at(0x60u), 0x088B448Cu);
    put(game, frame.at(0x64u), 0u);
    put(game, frame.at(0x34u), 0u);
    for_each_stride_2(game, frame.at(0x70u), begin, begin + (count << 10), frame.at(0x30u));

    count = object->element_pool.count;
    begin = pointer_cast<Object_088B4740>(object->element_pool.elements);
    const Ptr<Object_088B1C94> element = object->element;
    for (u32 i = 0u; i != 3u; ++i) put(game, frame.at(0x3Cu) + i * 4u, word(game, frame.at(0x70u) + i * 4u));
    put(game, frame.at(0x18u), 0x088B4494u);
    put(game, frame.at(0x20u), element);
    put(game, frame.at(0x5Cu), element);
    put(game, frame.at(0x54u), 0x088B4494u);
    put(game, frame.at(0x58u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    for_each_stride_3(game, frame.at(0x80u), begin, begin + (count << 10), frame.at(0x18u));

    count = object->element_pool.count;
    begin = pointer_cast<Object_088B4740>(object->element_pool.elements);
    const u32 owner = object->fC;
    for (u32 i = 0u; i != 3u; ++i) put(game, frame.at(0x24u) + i * 4u, word(game, frame.at(0x80u) + i * 4u));
    put(game, frame.at(0x0u), 0x088B449Cu);
    put(game, frame.at(0x8u), owner);
    put(game, frame.at(0x50u), owner);
    put(game, frame.at(0x48u), 0x088B449Cu);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x4u), 0u);
    for_each_stride_4(game, frame.at(0x90u), begin, begin + (count << 10), frame.at(0x0u));

    for (u32 i = 0u; i != 3u; ++i) put(game, frame.at(0xCu) + i * 4u, word(game, frame.at(0x90u) + i * 4u));
    func_088B4100(game, address_of(object->settings_buffer));
    put8(game, object + 0x32Au, 0u);
    const u32 source_value = source->f8;
    put8(game, object + 0x32Au, (result = test_points_against_swept_shape(game, object->element, source_value)));
    return result;
}

// When the object a0 is pending (byte +0x328): starts a timing with 0x08BB0C98, redraws the text with the scale its element's
// virtual +0x14 answers, and times again. Returns the last 0x08BB0C98 result, or 0.
GT_FUNCTION(0x088B260Cu, redraw_pending_text_timed, Word, (Game &game, Ptr<Object_088B16E0> object)) {
    GT_FRAME(0x40u);
    if (u8_at(game, object + 0x328u) == 0u) {
        return 0u;
    }
    const Ptr<Object_08BB0C98_1> first_x = object->pointer_list.f0;
    const Ptr<Object_08BB0C98_1> first_y = object->list_head;
    put(game, frame.at(0x10u), 0x088B46A8u);
    put(game, frame.at(0x14u), 0u);
    const u64 before = call_method_on_each_2(game, address_of(first_x->pointers[0u]), first_y, frame.at(0x10u));
    put(game, frame.at(0x18u), static_cast<u32>(before));
    put(game, frame.at(0x1Cu), static_cast<u32>(before >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(before));
    put(game, frame.at(0x24u), static_cast<u32>(before >> 32));

    const Ptr<Object_088B1C94> element = object->element;
    const u32 method = element->method_table->f14;
    call_address(game, method, {element, element});
    redraw_ascii_characters(game, object);

    const Ptr<Object_08BB0C98_1> second_y = object->list_head;
    const Ptr<Object_08BB0C98_1> second_x = object->pointer_list.f0;
    put(game, frame.at(0x0u), 0x088B4640u);
    put(game, frame.at(0x4u), 0u);
    const u64 after = call_method_on_each_2(game, address_of(second_x->pointers[0u]), second_y, frame.at(0x0u));
    put(game, frame.at(0x8u), static_cast<u32>(after));
    put(game, frame.at(0xCu), static_cast<u32>(after >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(after));
    put(game, frame.at(0x24u), static_cast<u32>(after >> 32));
    return static_cast<u32>(after);
}

// Destructor of the object a0: frees its four buffers, destroys the array of 0x400-byte elements at +0x2DC from the last to the
// first (element count in the word before it), destroys the base at +4 and leaves the base vtable.
GT_FUNCTION(0x088B32FCu, Class_08CC30A0_destroy, Word, (Game &game, Ptr<Object_088B16E0> object)) {
    GT_FRAME(0x20u);
    Ptr<Object_08BB0C98_1> buffer = object->settings_buffer.bits.f0;
    object->method_table = pointer_cast<Object_088B3DE8_table>(methods_08CC30A0);
    object->second_method_table = methods_08CC30B8;
    if (buffer != 0u) operator_delete_array(game, buffer);
    object->settings_buffer.bits.f4 = 0u;

    buffer = pointer_cast<Object_08BB0C98_1>(object->settings_buffer.f0);
    object->settings_buffer.bits.f0 = 0u;
    if (buffer != 0u) operator_delete_array(game, buffer);
    object->settings_buffer.size = 0u;

    buffer = pointer_cast<Object_08BB0C98_1>(object->bitmap.slots);
    object->settings_buffer.f0 = 0u;
    if (buffer != 0u) operator_delete_array(game, buffer);
    object->bitmap.f4 = 0u;

    buffer = object->pointer_list.f0;
    object->bitmap.slots = 0u;
    if (buffer != 0u) operator_delete_array(game, buffer);
    object->pointer_list.size = 0u;

    const Ptr<Object_088B4740> array = pointer_cast<Object_088B4740>(object->element_pool.elements);
    object->pointer_list.f0 = 0u;
    if (array != 0u) {
        u32 element = array + (word(game, array - 4u) << 10);
        if (array != element) {
            do {
                element -= 0x400u;
                call_virtual(game, element, 0u, {element});
            } while (object->element_pool.elements != element);
        }
        operator_delete_array(game, element - 4u);
    }
    object->element_pool.count = 0u;
    object->element_pool.elements = 0u;
    func_08AF20E8(game, address_of(object->second_method_table));
    object->method_table = pointer_cast<Object_088B3DE8_table>(methods_08CC31A0);
    return methods_08CC31A0;
}

} // namespace gt::game
