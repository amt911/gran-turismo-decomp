// Structured rewrites of functions from 08C4D7D4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Constructor shared by 0x08C54AFC and 0x08C54B74: base constructor, vtable, cleared fields, then 0x08C54A7C(object, value).
static void construct_892(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    call(rt, ctx, 0x08B65660u, {object, value});
    put(rt, object, 0x08CDB088u);
    put(rt, object + 0x70u, 0u);
    put8(rt, object + 0x74u, 0u);
    put8(rt, object + 0x75u, 0u);
    put(rt, object + 0x78u, 0u);
    put(rt, object + 0x7Cu, 0u);
    put(rt, object + 0x80u, 0u);
    put(rt, object + 0x84u, 0u);
    give(ctx, 0x08CDB088u);
    call(rt, ctx, 0x08C54A7Cu, {object, value});
}

} // namespace

// Stores the 64-bit value (a2, a3) into a typed cell (a0 = {type id, destination}), converted to the cell's type.
// Returns 1 when something was stored, else 0.
void func_08C4D7D4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 cell = argument(ctx, 0);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    if (const u32 target = matched_data_892(rt, ctx, cell, 0x08B9DDB0u)) {
        put_float(rt, target, call_float(rt, ctx, 0x08B71EC8u, {low, high}));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08C4D18Cu)) {
        put(rt, target, low);
        put(rt, target + 4u, high);
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08BC473Cu)) {
        put8(rt, target, call(rt, ctx, 0x08B71DC8u, {low, high}));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08BC48B4u)) {
        put8(rt, target, call(rt, ctx, 0x08B6F110u, {low, high}));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08BC45C4u)) {
        put16(rt, target, call(rt, ctx, 0x08B71DC8u, {low, high}));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08BC444Cu)) {
        put16(rt, target, call(rt, ctx, 0x08B6F110u, {low, high}));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08BC42D4u)) {
        put(rt, target, call(rt, ctx, 0x08B71DC8u, {low, high}));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08B9E8D4u)) {
        put(rt, target, call(rt, ctx, 0x08B6F110u, {low, high}));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08BC415Cu)) {
        const u64 converted = call_wide(rt, ctx, 0x08B6F300u, {low, high});
        put(rt, target, static_cast<u32>(converted));
        put(rt, target + 4u, static_cast<u32>(converted >> 32));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08BC3FE4u)) {
        const u64 converted = call_wide(rt, ctx, 0x08B6F1B8u, {low, high});
        put(rt, target, static_cast<u32>(converted));
        put(rt, target + 4u, static_cast<u32>(converted >> 32));
    } else {
        // Two boolean types share the conversion.
        u32 flag = matched_data_892(rt, ctx, cell, 0x08B9CEBCu);
        if (flag == 0u) flag = matched_data_892(rt, ctx, cell, 0x08BC4A2Cu);
        if (flag == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 converted = call(rt, ctx, 0x08B71A08u, {low, high, 0u, 0u});
        put8(rt, flag, converted != 0u ? 1u : 0u);
    }
    give(ctx, 1u);
}

// Stores the integer a1 into a typed cell (a0 = {type id, destination}), widened or narrowed to the cell's type.
// Returns 1 when something was stored, else 0.
void func_08C4DA5C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 cell = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    if (const u32 target = matched_data_892(rt, ctx, cell, 0x08B9DDB0u)) {
        put_float(rt, target, static_cast<float>(signed_of(value)));
    } else if (const u32 target = matched_data_892(rt, ctx, cell, 0x08C4D18Cu)) {
        const u64 converted = call_wide(rt, ctx, 0x08B71CE0u, {value});
        put(rt, target, static_cast<u32>(converted));
        put(rt, target + 4u, static_cast<u32>(converted >> 32));
    } else {
        u32 destination = matched_data_892(rt, ctx, cell, 0x08BC473Cu);
        if (destination == 0u) destination = matched_data_892(rt, ctx, cell, 0x08BC48B4u);
        if (destination != 0u) {
            put8(rt, destination, value);
            give(ctx, 1u);
            return;
        }
        destination = matched_data_892(rt, ctx, cell, 0x08BC45C4u);
        if (destination == 0u) destination = matched_data_892(rt, ctx, cell, 0x08BC444Cu);
        if (destination != 0u) {
            put16(rt, destination, value);
            give(ctx, 1u);
            return;
        }
        destination = matched_data_892(rt, ctx, cell, 0x08BC42D4u);
        if (destination == 0u) destination = matched_data_892(rt, ctx, cell, 0x08B9E8D4u);
        if (destination != 0u) {
            put(rt, destination, value);
            give(ctx, 1u);
            return;
        }
        destination = matched_data_892(rt, ctx, cell, 0x08BC415Cu);
        if (destination == 0u) destination = matched_data_892(rt, ctx, cell, 0x08BC3FE4u);
        if (destination != 0u) {
            put(rt, destination, value);
            put(rt, destination + 4u, static_cast<u32>(signed_of(value) >> 31));
            give(ctx, 1u);
            return;
        }
        destination = matched_data_892(rt, ctx, cell, 0x08B9CEBCu);
        if (destination == 0u) destination = matched_data_892(rt, ctx, cell, 0x08BC4A2Cu);
        if (destination == 0u) {
            give(ctx, 0u);
            return;
        }
        put8(rt, destination, value != 0u ? 1u : 0u);
    }
    give(ctx, 1u);
}

// Reads a typed cell (a0 = {type id, data}) as a 32-bit integer into the word at a1.
// Returns 1 when something was stored, else 0.
void func_08C4E244(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 cell = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    if (const u32 data = matched_data_892(rt, ctx, cell, 0x08B9DDB0u)) {
        put(rt, out, static_cast<u32>(gt::trunc_word(float_at(rt, data))));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08C4D18Cu)) {
        put(rt, out, call(rt, ctx, 0x08B71DC8u, {word(rt, data), word(rt, data + 4u)}));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08BC473Cu)) {
        put(rt, out, static_cast<u32>(s8_at(rt, data)));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08BC48B4u)) {
        put(rt, out, u8_at(rt, data));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08BC45C4u)) {
        put(rt, out, static_cast<u32>(s16_at(rt, data)));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08BC444Cu)) {
        put(rt, out, u16_at(rt, data));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08BC42D4u)) {
        put(rt, out, word(rt, data));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08B9E8D4u)) {
        put(rt, out, word(rt, data));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08BC415Cu)) {
        put(rt, out, word(rt, data));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08BC3FE4u)) {
        put(rt, out, word(rt, data));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08B9CEBCu)) {
        put(rt, out, u8_at(rt, data));
    } else if (const u32 data = matched_data_892(rt, ctx, cell, 0x08BC4A2Cu)) {
        put(rt, out, static_cast<u32>(s8_at(rt, data)));
    } else {
        give(ctx, 0u);
        return;
    }
    give(ctx, 1u);
}

// Decodes a1 bytes at a0 in place with two generators (a2, a3): each byte-reversed word, then each remaining byte,
// becomes x ^ (y + old), x from 0x08B1EEF0(a2) and y from 0x08B3A37C(a3).
void func_08C4FE98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u32 data = argument(ctx, 0);
    u32 length = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    while (length >= 4u) {
        const u32 x = call(rt, ctx, 0x08B1EEF0u, {first});
        const u32 y = call(rt, ctx, 0x08B3A37Cu, {second});
        const u32 old = __builtin_bswap32(word(rt, data));
        length -= 4u;
        put(rt, data, __builtin_bswap32(x ^ (y + old)));
        data += 4u;
    }
    if (length == 0u) return;
    const u32 end = data + length;
    do {
        const u32 x = call(rt, ctx, 0x08B1EEF0u, {first});
        const u32 y = call(rt, ctx, 0x08B3A37Cu, {second});
        put8(rt, data, (y + u8_at(rt, data)) ^ x);
        ++data;
    } while (data != end);
}

// Fills a1 words starting at a0 with the word that a2 points to; returns the end of the filled range.
void func_08C503AC(Runtime &rt, AllegrexContext &ctx) {
    u32 cursor = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 value = word(rt, argument(ctx, 2));
    for (u32 i = 0u; i != count; ++i) {
        put(rt, cursor, value);
        cursor += 4u;
    }
    give(ctx, cursor);
}

// Clamps the float argument to [-1, 1] and hands it to 0x08B49D98.
void func_08C5250C(Runtime &rt, AllegrexContext &ctx) {
    float value = float_argument(ctx, 0);
    if (value < -1.0f) {
        value = -1.0f;
    } else if (1.0f < value) {
        value = 1.0f;
    }
    call(rt, ctx, 0x08B49D98u, {}, {value});
}

// Looks up three names in the registry of a1 and keeps the entries in the object a0 at +0x7C, +0x80 and +0x84
// (0 when missing). A name found by the first lookup but not by the second goes to 0x08B5A9FC.
void func_08C548C4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);

    u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D721D4u});
    if (table_entry_892(rt, owner, index) != 0u) {
        put(rt, object + 0x7Cu, call(rt, ctx, 0x08B64C80u, {owner}));
    } else {
        put(rt, object + 0x7Cu, 0u);
    }

    index = call(rt, ctx, 0x08B5C2B0u, {0x08D7747Cu});
    if (table_entry_892(rt, owner, index) != 0u) {
        index = call(rt, ctx, 0x08B5C2B0u, {0x08D7747Cu});
        const u32 entry = table_entry_892(rt, owner, index);
        if (entry == 0u) {
            give(ctx, 0u);
            call(rt, ctx, 0x08B5A9FCu, {index});
            return;
        }
        put(rt, object + 0x80u, entry);
    } else {
        put(rt, object + 0x80u, 0u);
    }

    index = call(rt, ctx, 0x08B5C2B0u, {0x08D77480u});
    if (table_entry_892(rt, owner, index) == 0u) {
        put(rt, object + 0x84u, 0u);
        give(ctx, 0u);
        return;
    }
    index = call(rt, ctx, 0x08B5C2B0u, {0x08D77480u});
    const u32 entry = table_entry_892(rt, owner, index);
    if (entry == 0u) {
        // a0 and a1 are what the lookup left; the index is in a2.
        give(ctx, 0u);
        call(rt, ctx, 0x08B5A9FCu, {argument(ctx, 0), argument(ctx, 1), index});
        return;
    }
    put(rt, object + 0x84u, entry);
    give(ctx, entry);
}

// Constructor of the object a0 (vtable 0x08CDB088, fields +0x70..+0x84 cleared), then 0x08C54A7C(a0, a1).
void func_08C54AFC(Runtime &rt, AllegrexContext &ctx) {
    construct_892(rt, ctx);
}

// Constructor of the object a0, the same code as 0x08C54AFC: then 0x08C54A7C(a0, a1).
void func_08C54B74(Runtime &rt, AllegrexContext &ctx) {
    construct_892(rt, ctx);
}

// Calls 0x08C54CFC(a0, a1 | the flags at a0+0x14).
void func_08C54D80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flags = word(rt, object + 0x14u);
    give(ctx, flags);
    tail_call(ctx, 0x08C54CFCu, {object, flags | argument(ctx, 1)});
}

// The signed byte setting a1 of the object a0, cached in the table at a0+0x7C (+0x11D); when it is 0 the table's virtual
// +0x20 is asked with the default a2 and an answer other than the default is cached.
void func_08C54DE4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 selector = static_cast<u32>(static_cast<s8>(argument(ctx, 1)));
    const u32 fallback = static_cast<u32>(static_cast<s8>(argument(ctx, 2)));
    const u32 table = word(rt, argument(ctx, 0) + 0x7Cu);
    if (table == 0u) {
        give(ctx, selector);
        call(rt, ctx, 0x08B5A9FCu, {table, argument(ctx, 1), fallback});
        return;
    }
    const u32 slot = table + (selector & 0xFFu);
    const s32 stored = s8_at(rt, slot + 0x11Du);
    if (stored != 0) {
        give(ctx, static_cast<u32>(stored));
        return;
    }
    const u32 answer = call_virtual(rt, ctx, table, 0x20u, {table, selector, fallback});
    if (answer != fallback) put8(rt, slot + 0x11Du, answer);
    give(ctx, static_cast<u32>(static_cast<s8>(answer)));
}

// Constructor of the object a0: base constructor on the part at +0xC, the vtables (two of them placed by the offsets
// stored before the tables listed at 0x08CDB0E0) and cleared fields. v0 is left as the address 0x08CDB10C.
void func_08C550E4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const u32 part = object + 0xCu;
    call(rt, ctx, 0x08B65660u, {part});
    const u32 layout = 0x08CDB0E0u;
    const u32 first_table = word(rt, layout + 4u);
    const u32 second_table = word(rt, layout + 0xCu);
    put8(rt, part + 0x74u, 0u);
    const u32 first_offset = word(rt, first_table - 0xCu);
    put(rt, object + 4u, 0u);
    const u32 first_base = object + first_offset;
    const u32 second_offset = word(rt, second_table - 0xCu);
    const u32 second_value = word(rt, layout + 0x10u);
    const u32 first_value = word(rt, layout + 8u);
    const u32 second_base = object + second_offset;
    put(rt, first_base, first_value);
    put(rt, second_base + 8u, second_value);
    put(rt, object + 8u, 0x08CDB120u);
    put(rt, part + 0x84u, 0u);
    put(rt, object, 0x08CDB10Cu);
    put(rt, object + 0xCu, 0x08CDB134u);
    put(rt, part + 0x70u, 0u);
    put8(rt, part + 0x75u, 0u);
    put(rt, part + 0x78u, 0u);
    put(rt, part + 0x7Cu, 0u);
    put(rt, part + 0x80u, 0u);
    give(ctx, 0x08CDB10Cu);
}

} // namespace st_08C4D7D4
} // namespace gt::game

GT_DECOMP(0x08C4D7D4u, gt::game::st_08C4D7D4::func_08C4D7D4, gt::ReturnKind::Word);
GT_DECOMP(0x08C4DA5Cu, gt::game::st_08C4D7D4::func_08C4DA5C, gt::ReturnKind::Word);
GT_DECOMP(0x08C4E244u, gt::game::st_08C4D7D4::func_08C4E244, gt::ReturnKind::Word);
GT_DECOMP(0x08C4FE98u, gt::game::st_08C4D7D4::func_08C4FE98, gt::ReturnKind::Void);
GT_DECOMP(0x08C503ACu, gt::game::st_08C4D7D4::func_08C503AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C5250Cu, gt::game::st_08C4D7D4::func_08C5250C, gt::ReturnKind::Word);
GT_DECOMP(0x08C548C4u, gt::game::st_08C4D7D4::func_08C548C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C54AFCu, gt::game::st_08C4D7D4::func_08C54AFC, gt::ReturnKind::Word);
GT_DECOMP(0x08C54B74u, gt::game::st_08C4D7D4::func_08C54B74, gt::ReturnKind::Word);
GT_DECOMP(0x08C54D80u, gt::game::st_08C4D7D4::func_08C54D80, gt::ReturnKind::Word);
GT_DECOMP(0x08C54DE4u, gt::game::st_08C4D7D4::func_08C54DE4, gt::ReturnKind::Word);
GT_DECOMP(0x08C550E4u, gt::game::st_08C4D7D4::func_08C550E4, gt::ReturnKind::Word);
