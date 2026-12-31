// Structured rewrites of functions from 088B1550 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Hands the two words at record+0 and record+4 to object's virtual 0x30, each with a 4-byte descriptor built from the flag bytes
// at record+0x14 (bit 0x10 added when record+0xC is 0) and record+0x15. A null object does nothing.
GT_FUNCTION(0x088B1550u, send_two_flag_messages, Word, (Game &game, Ptr<Object_088B1550> object, Ptr<Object_088B1550_1> record)) {
    GT_FRAME(0x40u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(0xCu);
    if (object == 0u) {
        return 0x08CC0000u;
    }
    u32 flags = record->flags;
    if (record->fC == 0u) flags |= 0x10u;
    const u32 table = object->table;
    put8(game, first + 8u, flags);
    put(game, first + 4u, 4u);
    put(game, first, methods_08CC3060);
    call_virtual(game, object, 0x30u, {object, record->f0, first, table});
    const u32 second_flags = record->second_flags;
    put(game, second + 4u, 4u);
    put(game, second, methods_08CC3060);
    put8(game, second + 8u, second_flags);
    const u32 result = call_virtual(game, object, 0x30u, {object, record->f4, second}).v0;
    put(game, first, methods_08CC3030);
    put(game, second, methods_08CC3030);
    return result;
}

// Maps a kind to a class: 2 gives 2, 1 and 3 give 1, anything else 0.
GT_FUNCTION(0x088B16A4u, get_class_of_kind, Word, (Game &, u32 kind)) {
    u32 result = 0u;
    switch (kind) {
    case 2u:
        result = 2u;
        break;
    case 1u:
    case 3u:
        result = 1u;
        break;
    default:
        result = 0u;
        break;
    }
    return result;
}

// Entry `index` of the four words at object+0x2CC; an index of 4 or more reads entry 0.
GT_FUNCTION(0x088B18C0u, func_088B18C0, Word, (Game &game, Ptr<Object_088B16E0> object, u32 index)) {
    if (index >= 4u) index = 0u;
    return object->entry_indices[index];
}

// Asks other (virtual 0x24) for a record and passes its word +0x20, object+4 and 0x4000 on to 0x08AF1DE0.
GT_FUNCTION(0x088B18D8u, forward_record_word, Void, (Game &game, u32 object, u32 other)) {
    if (other == 0u) return;
    u32 record;
    {
        GT_FRAME(0x10u);
        record = call_virtual(game, other, 0x24u, {other}).v0;
    }
    if (record == 0u) return;
    func_08AF1DE0(game, Ptr<Object_088B18D8_record>(record)->f20, object + 4u, 0x4000u);
}

// 1 when one of the first (at most two) points of other (virtual 0x10) passes a distance test against the segment that object's
// shape sweeps for that point, else 0.
GT_FUNCTION(0x088B1C94u, test_points_against_swept_shape, Word, (Game &game, Ptr<Object_088B1C94> object, u32 other)) {
    GT_FRAME(0xB0u);
    if (object == 0u || call_virtual(game, object, 8u, {object}).v0 == 0u || other == 0u) {
        return 0u;
    }
    const u32 owner = call_virtual(game, object, 0x20u, {object}).v0;
    s32 count = signed_of(call_virtual(game, other, 8u, {other}).v0);
    if (owner == 0u || count <= 0 || call_virtual(game, object, 0x18u, {object, 9u}).v0 == 0u ||
        call_virtual(game, object, 0x18u, {object, 8u}).v0 == 0u) {
        return 0u;
    }
    if (count >= 3) count = 2;

    const u32 point = frame.at(0u);
    const u32 position = frame.at(0x10u);
    const u32 query = frame.at(0x28u);
    s32 index = 0;
    do {
        const u32 found = call_virtual(game, other, 0x10u, {other, static_cast<u32>(index), point}).v0;
        ++index;
        if (found == 0u) continue;

        put(game, position + 8u, word(game, point));
        put(game, position + 0x10u, word(game, point + 8u));
        put(game, position, 0u);
        put(game, position + 4u, 0u);
        put(game, position + 0xCu, word(game, point + 4u));
        const float height = call_slot(game, owner, 8u, {owner, position}).f0;

        const float negated_z = -float_at(game, point + 8u);
        const Ptr<Object_088B1C94_table> table = object->method_table;
        const float y = float_at(game, point + 4u);
        put_float(game, query + 0x10u, height);
        const float x = float_at(game, point);
        put_float(game, query + 0x2Cu, negated_z);
        put_float(game, query + 0x28u, x);
        put_float(game, query + 0x30u, y);
        put_float(game, point + 8u, y);
        put_float(game, point + 4u, negated_z);
        put(game, query + 8u, 9u);
        put(game, query, 1u);
        put(game, query + 4u, 0u);
        put(game, query + 0xCu, 0u);
        put(game, query + 0x14u, 0u);
        const u32 first_shape = call_virtual(game, object, 0x1Cu, {object, table}).v0;
        call_virtual(game, first_shape, 8u, {first_shape, object, query});

        put(game, query + 8u, 8u);
        const float start_x = float_at(game, query + 0x28u);
        const float start_y = float_at(game, query + 0x2Cu);
        const u32 second_shape = call_virtual(game, object, 0x1Cu, {object}).v0;
        call_virtual(game, second_shape, 8u, {second_shape, object, query});

        const float end_y = float_at(game, query + 0x2Cu);
        const float end_x = float_at(game, query + 0x28u);
        const float point_x = float_at(game, point);
        const float point_y = float_at(game, point + 4u);
        const float along_x = end_x - start_x;
        const float along_y = end_y - start_y;
        const float from_start = along_x * (point_x - start_x) + along_y * (point_y - start_y);
        const float length_squared = along_x * along_x + along_y * along_y;
        const float from_end = along_x * (point_x - end_x) + along_y * (point_y - end_y);
        if (from_start < 0.0f) {
            if (length_squared < from_start * from_start) {
                return 1u;
            }
        } else if (0.0f < from_end) {
            if (along_x * along_x + along_y * along_y < from_end * from_end) {
                return 1u;
            }
        }
    } while (index != count);
    return 0u;
}

// When the byte at object+0x328 is set: builds the 48-bit random state from the seed at +0x2FC (srand48 layout, times the 64-bit
// factor at +0x300 when it is not 0) into +0x308, then resets +0x310 and runs 0x08BB0C98 over the range at +0x2E4..+0x2EC.
GT_FUNCTION(0x088B2238u, reseed_and_reset_items, Word, (Game &game, Ptr<Object_088B16E0> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB0C98_2, local_0, 0u);
    const u32 armed = u8_at(game, object + 0x328u);
    if (armed == 0u) {
        return 0u;
    }
    const u32 seed = object->seed;
    const u32 factor_low = object->factor_low;
    const u32 factor_high = object->factor_high;
    const u32 upper = seed >> 16u;
    u32 low = (seed << 16u) | 0x330Eu;
    u32 high = upper;
    put8(game, object + 0x329u, 2u);
    if ((factor_low | factor_high) != 0u) {
        const u64 product = modulo_unsigned_int64(game, low, upper, factor_low, factor_high);
        low = static_cast<u32>(product);
        high = static_cast<u32>(product >> 32);
    }
    object->seed_low = low;
    object->seed_high = high;
    reset_buffer_if_dirty(game, address_of(object->settings_buffer), 1u);
    const Ptr<Object_08BB0C98_1> end = object->list_head;
    const Ptr<Object_08BB0C98_1> begin = object->pointer_list.f0;
    local_0.function = 0x088B4938u;
    local_0.adjust = 0u;
    return static_cast<u32>(call_method_on_each_2(game, address_of(begin->pointers[0u]), end, &local_0));
}

// 0x088B3C40 with (1, 0xFFFF).
GT_FUNCTION(0x088B3D14u, func_088B3D14, Word, (Game &game)) {
    return init_global_list_once(game, 1u, 0xFFFFu);
}

// Forwards to virtual 0x20 of the member object at +0x38, with (member, object+4, value, object).
GT_FUNCTION(0x088B43A8u, Class_08CC31B8_forward_value_to_member, Word, (Game &game, Ptr<Object_088B4398> object, u32 value)) {
    const Ptr<Object_088B43A8_member> member = object->member;
    const Ptr<Object_088B43A8_table> table = member->method_table;
    const u32 target = table->target;
    return call_pointer(game, target, {member, object + 4u, value, object}).v0;
}

// Forwards to virtual 0x1C of the member object at +0x38, with (member, object+4, value, object).
GT_FUNCTION(0x088B43C8u, Class_08CC31B8_forward_value_to_member_alternate, Word, (Game &game, Ptr<Object_088B4398> object, u32 value)) {
    const Ptr<Object_088B43A8_member> member = object->member;
    const Ptr<Object_088B43A8_table> table = member->method_table;
    const u32 target = table->alternate_target;
    return call_pointer(game, target, {member, object + 4u, value, object}).v0;
}

// 0x088B5414 with (0, 0xFFFF).
GT_FUNCTION(0x088B551Cu, func_088B551C, Word, (Game &game)) {
    return construct_static_object_and_register_destructor(game, 0u, 0xFFFFu);
}

// 0x088B5414 with (1, 0xFFFF).
GT_FUNCTION(0x088B5528u, func_088B5528, Word, (Game &game)) {
    return construct_static_object_and_register_destructor(game, 1u, 0xFFFFu);
}

// Entry for a record {row, count}: rows of 72 bytes start at table+0xA4 and entry count-1 (8 bytes each) is returned; a count
// of 0 takes the row's word +0x40. Row 0xFF gives table+0x88, or table+0x90 when the record's halfword is 0x1FF.
GT_FUNCTION(0x088B66E8u, get_preceding_row_entry, Word, (Game &game, Ptr<Object_088B5DA4> table, Ptr<Object_088B66E8_1> record)) {
    const u32 row_index = u8_at(game, record);
    if (row_index == 0xFFu) {
        return record->key != 0x1FFu ? table + 0x88u : table + 0x90u;
    }
    u32 count = u8_at(game, record + 1u);
    const Ptr<Object_088B67DC_2> row = address_of(table->polygon_records[row_index]);
    if (count == 0u) count = row->count;
    return row + (count - 1u) * 8u;
}

} // namespace gt::game
