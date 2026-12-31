// Structured rewrites of functions from 08C4D7D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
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
    GT_FRAME(0x10u);
    IosBase_construct(game, object);
    put(game, object, methods_08CDB088);
    put(game, object + 0x70u, 0u);
    put8(game, object + 0x74u, 0u);
    put8(game, object + 0x75u, 0u);
    put(game, object + 0x78u, 0u);
    put(game, object + 0x7Cu, 0u);
    put(game, object + 0x80u, 0u);
    put(game, object + 0x84u, 0u);
    return Ios_init(game, object, value);
}

// Stores the 64-bit value (a2, a3) into a typed cell (a0 = {type id, destination}), converted to the cell's type.
// Returns 1 when something was stored, else 0.
GT_FUNCTION(0x08C4D7D4u, store_double_by_type, Word, (Game &game, u32 cell, u32, u32 low, u32 high)) {
    GT_FRAME(0x20u);
    if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08B9DDB0u)) {
        *Ptr<float>{target} = double_to_float(game, low, high);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08C4D18Cu)) {
        Ptr<Object_08C4D7D4_target_v2>(target)->f0 = low;
        Ptr<Object_08C4D7D4_target_v2>(target)->f4 = high;
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC473Cu)) {
        *Ptr<u8>{target} = convert_double_to_int(game, low, high);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC48B4u)) {
        *Ptr<u8>{target} = convert_double_to_uint32(game, low, high);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC45C4u)) {
        *Ptr<u16>{target} = convert_double_to_int(game, low, high);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC444Cu)) {
        *Ptr<u16>{target} = convert_double_to_uint32(game, low, high);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC42D4u)) {
        Ptr<Object_08C4D7D4_target_v7>(target)->f0 = convert_double_to_int(game, low, high);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08B9E8D4u)) {
        Ptr<Object_08C4D7D4_target_v8>(target)->f0 = convert_double_to_uint32(game, low, high);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC415Cu)) {
        const u64 converted = convert_double_to_int64(game, low, high);
        Ptr<Object_08C4D7D4_target_v9>(target)->f0 = static_cast<u32>(converted);
        Ptr<Object_08C4D7D4_target_v9>(target)->f4 = static_cast<u32>(converted >> 32);
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08BC3FE4u)) {
        const u64 converted = convert_double_to_uint64(game, low, high);
        Ptr<Object_08C4D7D4_target_v10>(target)->f0 = static_cast<u32>(converted);
        Ptr<Object_08C4D7D4_target_v10>(target)->f4 = static_cast<u32>(converted >> 32);
    } else {
        // Two boolean types share the conversion.
        Ptr<u8> flag = matched_data_892(game.rt, game.ctx, cell, 0x08B9CEBCu);
        if (flag == 0u) flag = matched_data_892(game.rt, game.ctx, cell, 0x08BC4A2Cu);
        if (flag == 0u) {
            return 0u;
        }
        const u32 converted = compare_double_zero_for_bool(game, low, high, 0u, 0u);
        *flag = converted != 0u ? 1u : 0u;
    }
    return 1u;
}

// Stores the integer a1 into a typed cell (a0 = {type id, destination}), widened or narrowed to the cell's type.
// Returns 1 when something was stored, else 0.
GT_FUNCTION(0x08C4DA5Cu, set_value_from_int, Void, (Game &game, u32 cell, u32 value)) {
    GT_FRAME(0x10u);
    if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08B9DDB0u)) {
        *Ptr<float>{target} = static_cast<float>(signed_of(value));
    } else if (const u32 target = matched_data_892(game.rt, game.ctx, cell, 0x08C4D18Cu)) {
        const u64 converted = convert_int_to_double(game, value);
        Ptr<Object_08C4DA5C_target_v2>(target)->f0 = static_cast<u32>(converted);
        Ptr<Object_08C4DA5C_target_v2>(target)->f4 = static_cast<u32>(converted >> 32);
    } else {
        Ptr<Object_08C4DA5C_destination> destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC473Cu);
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
            destination->low_word = value;
            return;
        }
        destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC415Cu);
        if (destination == 0u) destination = matched_data_892(game.rt, game.ctx, cell, 0x08BC3FE4u);
        if (destination != 0u) {
            destination->low_word = value;
            destination->high_word = static_cast<u32>(signed_of(value) >> 31);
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
GT_FUNCTION(0x08C4E244u, get_value_as_int, Word, (Game &game, u32 cell, Ptr<Object_08B19ED8_1> out)) {
    GT_FRAME(0x10u);
    if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08B9DDB0u)) {
        out->truncated_value = static_cast<u32>(gt::trunc_word(*Ptr<float>{data}));
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08C4D18Cu)) {
        out->truncated_value = convert_double_to_int(game, Ptr<Object_08C4E244_data_v2>(data)->f0, Ptr<Object_08C4E244_data_v2>(data)->f4);
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC473Cu)) {
        out->truncated_value = static_cast<u32>(*Ptr<s8>{data});
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC48B4u)) {
        out->truncated_value = *Ptr<u8>{data};
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC45C4u)) {
        out->truncated_value = static_cast<u32>(*Ptr<s16>{data});
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC444Cu)) {
        out->truncated_value = *Ptr<u16>{data};
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC42D4u)) {
        out->truncated_value = Ptr<Object_08C4E244_data_v9>(data)->f0;
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08B9E8D4u)) {
        out->truncated_value = Ptr<Object_08C4E244_data_v10>(data)->f0;
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC415Cu)) {
        out->truncated_value = Ptr<Object_08C4E244_data_v11>(data)->f0;
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC3FE4u)) {
        out->truncated_value = Ptr<Object_08C4E244_data_v12>(data)->f0;
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08B9CEBCu)) {
        out->truncated_value = *Ptr<u8>{data};
    } else if (const u32 data = matched_data_892(game.rt, game.ctx, cell, 0x08BC4A2Cu)) {
        out->truncated_value = static_cast<u32>(*Ptr<s8>{data});
    } else {
        return 0u;
    }
    return 1u;
}

// Decodes a1 bytes at a0 in place with two generators (a2, a3): each byte-reversed word, then each remaining byte,
// becomes x ^ (y + old), x from 0x08B1EEF0(a2) and y from 0x08B3A37C(a3).
GT_FUNCTION(0x08C4FE98u, decode_bytes_add_then_xor, Void, (Game &game, Ptr<u8> data, u32 length, Ptr<Object_08B1EDE8> first, u32 second)) {
    GT_FRAME(0x20u);
    while (length >= 4u) {
        const u32 x = get_next_twister_value(game, first);
        const u32 y = generate_random_word(game, second);
        const u32 old = __builtin_bswap32(word(game, data));
        length -= 4u;
        put(game, data, __builtin_bswap32(x ^ (y + old)));
        data += 4u;
    }
    if (length == 0u) return;
    const u32 end = data + length;
    do {
        const u32 x = get_next_twister_value(game, first);
        const u32 y = generate_random_word(game, second);
        *data = (y + *data) ^ x;
        ++data;
    } while (data != end);
}

// Fills a1 words starting at a0 with the word that object points to; returns the end of the filled range.
GT_FUNCTION(0x08C503ACu, fill_words_from_object, Void, (Game &game, Ptr<u32> cursor, u32 count, Ptr<Object_08C503AC_2> object)) {
    const u32 value = object->f0;
    for (u32 i = 0u; i != count; ++i) {
        *cursor = value;
        ++cursor;
    }
}

// Clamps the float argument to [-1, 1] and hands it to 0x08B49D98.
GT_FUNCTION(0x08C5250Cu, compute_clamped_arcsine, Float, (Game &game, float value)) {
    if (value < -1.0f) {
        value = -1.0f;
    } else if (1.0f < value) {
        value = 1.0f;
    }
    return compute_arcsine(game, value);
}

// Constructor of the object a0 (vtable 0x08CDB088, fields +0x70..+0x84 cleared), then 0x08C54A7C(a0, a1).
GT_FUNCTION(0x08C54AFCu, func_08C54AFC, Word, (Game &game, Ptr<Object_08C54674> object, u32 value)) {
    return construct_892(game, object, value);
}

// Constructor of the object a0, the same code as 0x08C54AFC: then 0x08C54A7C(a0, a1).
GT_FUNCTION(0x08C54B74u, func_08C54B74, Word, (Game &game, Ptr<Object_08C54674> object, u32 value)) {
    return construct_892(game, object, value);
}

// Calls 0x08C54CFC(a0, added_flags | the flags at a0+0x14).
GT_FUNCTION(0x08C54D80u, func_08C54D80, Word, (Game &game, Ptr<Object_08C54D80> object, u32 added_flags)) {
    const u32 flags = object->flags;
    return Ios_clear(game, pointer_cast<Object_08C54CFC>(object), flags | added_flags);
}

// Constructor of the object a0: base constructor on the part at +0xC, the vtables (two of them placed by the offsets
// stored before the tables listed at 0x08CDB0E0) and cleared fields. v0 is left as the address 0x08CDB10C.
GT_FUNCTION(0x08C550E4u, construct_default_stream_object, Word, (Game &game, Ptr<Object_08C550E4> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B6534C> part = address_of(object->part);
    IosBase_construct(game, part);
    const Ptr<Object_08C550E4_layout> layout = &g_stream_object_layout;
    const u32 first_table = layout->first_table;
    const u32 second_table = layout->fC;
    part->f74 = 0u;
    const u32 first_offset = word(game, first_table - 0xCu);
    object->f4 = 0u;
    const Ptr<Object_08C550E4_first_base> first_base = object + first_offset;
    const u32 second_offset = word(game, second_table - 0xCu);
    const u32 second_value = layout->f10;
    const u32 first_value = layout->f8;
    const Ptr<Object_08C550E4_second_base> second_base = object + second_offset;
    first_base->f0 = first_value;
    second_base->f8 = second_value;
    object->member_method_table = methods_08CDB120;
    part->f84 = 0u;
    object->main_method_table = methods_08CDB10C;
    object->part.method_table = methods_08CDB134;
    part->f70 = 0u;
    part->f75 = 0u;
    part->child = 0u;
    part->f7C = 0u;
    part->f80 = 0u;
    return methods_08CDB10C;
}

} // namespace gt::game
