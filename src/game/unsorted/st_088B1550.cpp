// Structured rewrites of functions from 088B1550 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x088B1550u, func_088B1550, Word, (Game &game, u32 object, u32 record)) {
    u32 result = 0u;
    Frame frame(game, 0x40u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(0xCu);
    if (object == 0u) {
        return 0x08CC0000u;
    }
    u32 flags = u8_at(game, record + 0x14u);
    if (word(game, record + 0xCu) == 0u) flags |= 0x10u;
    const u32 table = word(game, object);
    put8(game, first + 8u, flags);
    put(game, first + 4u, 4u);
    put(game, first, 0x08CC3060u);
    call_virtual(game, object, 0x30u, {object, word(game, record), first, table});
    const u32 second_flags = u8_at(game, record + 0x15u);
    put(game, second + 4u, 4u);
    put(game, second, 0x08CC3060u);
    put8(game, second + 8u, second_flags);
    result = call_virtual(game, object, 0x30u, {object, word(game, record + 4u), second}).v0;
    put(game, first, 0x08CC3030u);
    put(game, second, 0x08CC3030u);
    return result;
}

// Maps a kind to a class: 2 gives 2, 1 and 3 give 1, anything else 0.
GT_FUNCTION(0x088B16A4u, func_088B16A4, Word, (Game &, u32 a0)) {
    u32 result = 0u;
    switch (a0) {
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
GT_FUNCTION(0x088B18C0u, func_088B18C0, Word, (Game &game, u32 object, u32 index)) {
    if (index >= 4u) index = 0u;
    return word(game, object + 0x2CCu + index * 4u);
}

// Asks other (virtual 0x24) for a record and passes its word +0x20, object+4 and 0x4000 on to 0x08AF1DE0.
GT_FUNCTION(0x088B18D8u, func_088B18D8, Void, (Game &game, u32 object, u32 other)) {
    if (other == 0u) return;
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = call_virtual(game, other, 0x24u, {other}).v0;
    }
    if (record == 0u) return;
    func_08AF1DE0(game, word(game, record + 0x20u), object + 4u, 0x4000u);
}

// 1 when one of the first (at most two) points of other (virtual 0x10) passes a distance test against the segment that object's
// shape sweeps for that point, else 0.
GT_FUNCTION(0x088B1C94u, func_088B1C94, Word, (Game &game, u32 object, u32 other)) {
    Frame frame(game, 0xB0u);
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
        const float height = call_address(game, word(game, word(game, owner) + 8u), {owner, position}).f0;

        const float negated_z = -float_at(game, point + 8u);
        const u32 table = word(game, object);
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
GT_FUNCTION(0x088B2238u, func_088B2238, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 armed = u8_at(game, object + 0x328u);
    if (armed == 0u) {
        return 0u;
    }
    const u32 seed = word(game, object + 0x2FCu);
    const u32 factor_low = word(game, object + 0x300u);
    const u32 factor_high = word(game, object + 0x304u);
    const u32 upper = seed >> 16u;
    u32 low = (seed << 16u) | 0x330Eu;
    u32 high = upper;
    put8(game, object + 0x329u, 2u);
    if ((factor_low | factor_high) != 0u) {
        const u64 product = func_08B708C4(game, low, upper, factor_low, factor_high);
        low = static_cast<u32>(product);
        high = static_cast<u32>(product >> 32);
    }
    put(game, object + 0x308u, low);
    put(game, object + 0x30Cu, high);
    func_088B4080(game, object + 0x310u, 1u);
    const u32 end = word(game, object + 0x2ECu);
    const u32 begin = word(game, object + 0x2E4u);
    put(game, frame.at(0u), 0x088B4938u);
    put(game, frame.at(4u), 0u);
    return static_cast<u32>(func_08BB0C98(game, begin, end, frame.at(0u)));
}

// 0x088B3C40 with (1, 0xFFFF).
GT_FUNCTION(0x088B3D14u, func_088B3D14, Word, (Game &game)) {
    return func_088B3C40(game, 1u, 0xFFFFu);
}

// Forwards to virtual 0x20 of the member object at +0x38, with (member, object+4, value, object).
GT_FUNCTION(0x088B43A8u, func_088B43A8, Word, (Game &game, u32 object, u32 value)) {
    const u32 member = word(game, object + 0x38u);
    const u32 table = word(game, member);
    const u32 target = word(game, table + 0x20u);
    return call_pointer(game, target, {member, object + 4u, value, object}).v0;
}

// Forwards to virtual 0x1C of the member object at +0x38, with (member, object+4, value, object).
GT_FUNCTION(0x088B43C8u, func_088B43C8, Word, (Game &game, u32 object, u32 value)) {
    const u32 member = word(game, object + 0x38u);
    const u32 table = word(game, member);
    const u32 target = word(game, table + 0x1Cu);
    return call_pointer(game, target, {member, object + 4u, value, object}).v0;
}

// 0x088B5414 with (0, 0xFFFF).
GT_FUNCTION(0x088B551Cu, func_088B551C, Word, (Game &game)) {
    return func_088B5414(game, 0u, 0xFFFFu);
}

// 0x088B5414 with (1, 0xFFFF).
GT_FUNCTION(0x088B5528u, func_088B5528, Word, (Game &game)) {
    return func_088B5414(game, 1u, 0xFFFFu);
}

// Entry for a record {row, count}: rows of 72 bytes start at table+0xA4 and entry count-1 (8 bytes each) is returned; a count
// of 0 takes the row's word +0x40. Row 0xFF gives table+0x88, or table+0x90 when the record's halfword is 0x1FF.
GT_FUNCTION(0x088B66E8u, func_088B66E8, Word, (Game &game, u32 table, u32 record)) {
    const u32 row_index = u8_at(game, record);
    if (row_index == 0xFFu) {
        return u16_at(game, record) != 0x1FFu ? table + 0x88u : table + 0x90u;
    }
    u32 count = u8_at(game, record + 1u);
    const u32 row = table + 0xA4u + row_index * 72u;
    if (count == 0u) count = word(game, row + 0x40u);
    return row + (count - 1u) * 8u;
}

} // namespace gt::game
