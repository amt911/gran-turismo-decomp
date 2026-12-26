// Structured rewrites of functions from 08C4D7D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4D7D4 {

using namespace gt::game::structured;

namespace {

// The test of one type of a typed cell {type id, data pointer}: the id is read, then asked of `type_getter`; on a match the
// data pointer is returned, else 0.
static u32 matched_data_892(Runtime &rt, AllegrexContext &ctx, u32 cell, u32 type_getter) {
    const u32 type = word(rt, cell);
    if (type != call(rt, ctx, type_getter)) return 0u;
    return word(rt, cell + 4u);
}

// Entry `index` of the table that `owner` points to (entries at +4, count at +8); 0 when out of range.
static u32 table_entry_892(Runtime &rt, u32 owner, u32 index) {
    const u32 table = word(rt, owner);
    if (index >= word(rt, table + 8u)) return 0u;
    return word(rt, word(rt, table + 4u) + index * 4u);
}

} // namespace

} // namespace st_08C4D7D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C4D7D4;

// Constructor shared by 0x08C54AFC and 0x08C54B74: base constructor, vtable, cleared fields, then 0x08C54A7C(object, value).
static u32 construct_892(Game &game, u32 object, u32 value) {
    Frame frame(game, 0x10u);
    func_08B65660(game, object);
    put(game, object, 0x08CDB088u);
    put(game, object + 0x70u, 0u);
    put8(game, object + 0x74u, 0u);
    put8(game, object + 0x75u, 0u);
    put(game, object + 0x78u, 0u);
    put(game, object + 0x7Cu, 0u);
    put(game, object + 0x80u, 0u);
    put(game, object + 0x84u, 0u);
    return func_08C54A7C(game, object, value);
}

// Stores the 64-bit value (a2, a3) into a typed cell (a0 = {type id, destination}), converted to the cell's type.
// Returns 1 when something was stored, else 0.
GT_FUNCTION(0x08C4D7D4u, func_08C4D7D4, Word, (Game &game, u32 cell, u32, u32 low, u32 high)) {
    Frame frame(game, 0x20u);
    if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08B9DDB0u)) {
        put_float(game, target, func_08B71EC8(game, low, high));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08C4D18Cu)) {
        put(game, target, low);
        put(game, target + 4u, high);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC473Cu)) {
        put8(game, target, func_08B71DC8(game, low, high));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC48B4u)) {
        put8(game, target, func_08B6F110(game, low, high));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC45C4u)) {
        put16(game, target, func_08B71DC8(game, low, high));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC444Cu)) {
        put16(game, target, func_08B6F110(game, low, high));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC42D4u)) {
        put(game, target, func_08B71DC8(game, low, high));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08B9E8D4u)) {
        put(game, target, func_08B6F110(game, low, high));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC415Cu)) {
        const u64 converted = func_08B6F300(game, low, high);
        put(game, target, static_cast<u32>(converted));
        put(game, target + 4u, static_cast<u32>(converted >> 32));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC3FE4u)) {
        const u64 converted = func_08B6F1B8(game, low, high);
        put(game, target, static_cast<u32>(converted));
        put(game, target + 4u, static_cast<u32>(converted >> 32));
    } else {
        // Two boolean types share the conversion.
        u32 flag = matched_data_892(game.rt, game.ctx, cell, 0x08B9CEBCu);
        if (flag == 0u) flag = matched_data_892(game.rt, game.ctx, cell, 0x08BC4A2Cu);
        if (flag == 0u) {
            return 0u;
        }
        const u32 converted = func_08B71A08(game, low, high, 0u, 0u);
        put8(game, flag, converted != 0u ? 1u : 0u);
    }
    return 1u;
}

// Stores the integer a1 into a typed cell (a0 = {type id, destination}), widened or narrowed to the cell's type.
// Returns 1 when something was stored, else 0.
GT_FUNCTION(0x08C4DA5Cu, func_08C4DA5C, Void, (Game &game, u32 cell, u32 value)) {
    Frame frame(game, 0x10u);
    if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08B9DDB0u)) {
        put_float(game, target, static_cast<float>(signed_of(value)));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08C4D18Cu)) {
        const u64 converted = func_08B71CE0(game, value);
        put(game, target, static_cast<u32>(converted));
        put(game, target + 4u, static_cast<u32>(converted >> 32));
    } else {
        u32 destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC473Cu);
        if (destination == 0u) destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC48B4u);
        if (destination != 0u) {
            put8(game, destination, value);
            return;
        }
        destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC45C4u);
        if (destination == 0u) destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC444Cu);
        if (destination != 0u) {
            put16(game, destination, value);
            return;
        }
        destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC42D4u);
        if (destination == 0u) destination = matched_data_892(game.rt, game.ctx, cell, 0x08B9E8D4u);
        if (destination != 0u) {
            put(game, destination, value);
            return;
        }
        destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC415Cu);
        if (destination == 0u) destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC3FE4u);
        if (destination != 0u) {
            put(game, destination, value);
            put(game, destination + 4u, static_cast<u32>(signed_of(value) >> 31));
            return;
        }
        destination = matched_data_892(game.rt, game.ctx, cell, 0x08B9CEBCu);
        if (destination == 0u) destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC4A2Cu);
        if (destination == 0u) {
            return;
        }
        put8(game, destination, value != 0u ? 1u : 0u);
    }
}

// Reads a typed cell (a0 = {type id, data}) as a 32-bit integer into the word at a1.
// Returns 1 when something was stored, else 0.
GT_FUNCTION(0x08C4E244u, func_08C4E244, Word, (Game &game, u32 cell, u32 out)) {
    Frame frame(game, 0x10u);
    if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08B9DDB0u)) {
        put(game, out, static_cast<u32>(gt::trunc_word(float_at(game, data))));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08C4D18Cu)) {
        put(game, out, func_08B71DC8(game, word(game, data), word(game, data + 4u)));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC473Cu)) {
        put(game, out, static_cast<u32>(s8_at(game, data)));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC48B4u)) {
        put(game, out, u8_at(game, data));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC45C4u)) {
        put(game, out, static_cast<u32>(s16_at(game, data)));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC444Cu)) {
        put(game, out, u16_at(game, data));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC42D4u)) {
        put(game, out, word(game, data));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08B9E8D4u)) {
        put(game, out, word(game, data));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC415Cu)) {
        put(game, out, word(game, data));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC3FE4u)) {
        put(game, out, word(game, data));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08B9CEBCu)) {
        put(game, out, u8_at(game, data));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC4A2Cu)) {
        put(game, out, static_cast<u32>(s8_at(game, data)));
    } else {
        return 0u;
    }
    return 1u;
}

// Decodes a1 bytes at a0 in place with two generators (a2, a3): each byte-reversed word, then each remaining byte,
// becomes x ^ (y + old), x from 0x08B1EEF0(a2) and y from 0x08B3A37C(a3).
GT_FUNCTION(0x08C4FE98u, func_08C4FE98, Void, (Game &game, u32 data, u32 length, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    while (length >= 4u) {
        const u32 x = func_08B1EEF0(game, first);
        const u32 y = func_08B3A37C(game, second);
        const u32 old = __builtin_bswap32(word(game, data));
        length -= 4u;
        put(game, data, __builtin_bswap32(x ^ (y + old)));
        data += 4u;
    }
    if (length == 0u) return;
    const u32 end = data + length;
    do {
        const u32 x = func_08B1EEF0(game, first);
        const u32 y = func_08B3A37C(game, second);
        put8(game, data, (y + u8_at(game, data)) ^ x);
        ++data;
    } while (data != end);
}

// Fills a1 words starting at a0 with the word that a2 points to; returns the end of the filled range.
GT_FUNCTION(0x08C503ACu, func_08C503AC, Void, (Game &game, u32 cursor, u32 count, u32 a2)) {
    const u32 value = word(game, a2);
    for (u32 i = 0u; i != count; ++i) {
        put(game, cursor, value);
        cursor += 4u;
    }
}

// Clamps the float argument to [-1, 1] and hands it to 0x08B49D98.
GT_FUNCTION(0x08C5250Cu, func_08C5250C, Float, (Game &game, float value)) {
    if (value < -1.0f) {
        value = -1.0f;
    } else if (1.0f < value) {
        value = 1.0f;
    }
    return func_08B49D98(game, value);
}

// Constructor of the object a0 (vtable 0x08CDB088, fields +0x70..+0x84 cleared), then 0x08C54A7C(a0, a1).
GT_FUNCTION(0x08C54AFCu, func_08C54AFC, Word, (Game &game, u32 object, u32 value)) {
    return construct_892(game, object, value);
}

// Constructor of the object a0, the same code as 0x08C54AFC: then 0x08C54A7C(a0, a1).
GT_FUNCTION(0x08C54B74u, func_08C54B74, Word, (Game &game, u32 object, u32 value)) {
    return construct_892(game, object, value);
}

// Calls 0x08C54CFC(a0, a1 | the flags at a0+0x14).
GT_FUNCTION(0x08C54D80u, func_08C54D80, Word, (Game &game, u32 object, u32 a1)) {
    const u32 flags = word(game, object + 0x14u);
    return func_08C54CFC(game, object, flags | a1);
}

// Constructor of the object a0: base constructor on the part at +0xC, the vtables (two of them placed by the offsets
// stored before the tables listed at 0x08CDB0E0) and cleared fields. v0 is left as the address 0x08CDB10C.
GT_FUNCTION(0x08C550E4u, func_08C550E4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 part = object + 0xCu;
    func_08B65660(game, part);
    const u32 layout = 0x08CDB0E0u;
    const u32 first_table = word(game, layout + 4u);
    const u32 second_table = word(game, layout + 0xCu);
    put8(game, part + 0x74u, 0u);
    const u32 first_offset = word(game, first_table - 0xCu);
    put(game, object + 4u, 0u);
    const u32 first_base = object + first_offset;
    const u32 second_offset = word(game, second_table - 0xCu);
    const u32 second_value = word(game, layout + 0x10u);
    const u32 first_value = word(game, layout + 8u);
    const u32 second_base = object + second_offset;
    put(game, first_base, first_value);
    put(game, second_base + 8u, second_value);
    put(game, object + 8u, 0x08CDB120u);
    put(game, part + 0x84u, 0u);
    put(game, object, 0x08CDB10Cu);
    put(game, object + 0xCu, 0x08CDB134u);
    put(game, part + 0x70u, 0u);
    put8(game, part + 0x75u, 0u);
    put(game, part + 0x78u, 0u);
    put(game, part + 0x7Cu, 0u);
    put(game, part + 0x80u, 0u);
    return 0x08CDB10Cu;
}

} // namespace gt::game
