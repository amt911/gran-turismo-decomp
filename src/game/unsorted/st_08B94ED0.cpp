// Structured rewrites of functions from 08B94ED0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B94ED0 {

using namespace gt::game::structured;

namespace {

// The shared body of every empty string (length, capacity, count; the text follows at +0xC).
static constexpr u32 kEmptyStringRep_139 = 0x08D75298u;

// Drops one use of the string whose text is at `data`; the last use frees its body. The empty body is never counted.
static void release_string_139(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 0xCu;
    if (rep == kEmptyStringRep_139) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {rep, scratch});
}

} // namespace

// Ordered-map insert with a hint: (tree, hint node, pointer to the signed key), node key at +0x10. Returns the node placed
// by 0x08B94D30 or 0x08B94DF8 (search from the top), or the hint itself when its key is equal.
void func_08B94ED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 hint = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    // The key is read again after every neighbour call.
    const auto node_key = [&](u32 node) { return s32_at(rt, node + 0x10u); };
    const auto place = [&](u32 child, u32 parent) { call(rt, ctx, 0x08B94D30u, {tree, child, parent, key}); };
    const auto insert = [&] { call(rt, ctx, 0x08B94DF8u, {tree, key}); };

    if (hint == tree + 4u) {  // the hint is the header: try to append after the rightmost node
        if (word(rt, tree + 0x14u) != 0u) {
            const u32 rightmost = word(rt, tree + 0x10u);
            if (node_key(rightmost) < s32_at(rt, key)) {
                place(0u, rightmost);
                return;
            }
        }
        insert();
        return;
    }
    const s32 new_key = s32_at(rt, key);
    const s32 hint_key = node_key(hint);
    if (new_key < hint_key) {
        if (hint == word(rt, tree + 0xCu)) {
            place(hint, hint);
            return;
        }
        const u32 previous = call(rt, ctx, 0x08B5F174u, {hint});
        if (node_key(previous) < s32_at(rt, key)) {
            if (word(rt, previous + 0xCu) != 0u) place(hint, hint);
            else place(0u, previous);
        } else {
            insert();
        }
    } else if (hint_key < new_key) {
        if (word(rt, tree + 0x10u) == hint) {
            place(0u, hint);
            return;
        }
        const u32 next = call(rt, ctx, 0x08B5F100u, {hint});
        if (s32_at(rt, key) < node_key(next)) {
            if (word(rt, hint + 0xCu) != 0u) place(next, next);
            else place(0u, hint);
        } else {
            insert();
        }
    } else {
        give(ctx, hint);
    }
}

// String reserve: (pointer to the text pointer, wanted capacity). Unless the body already has that capacity and is not
// shared, clones it with 0x08B94288 (capacity at least the length), releases the old body and stores the new text.
void func_08B951FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    u32 capacity = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    if (word(rt, rep + 4u) == capacity) {
        const s32 shares = s32_at(rt, rep + 8u);
        if (shares <= 0) {
            give(ctx, static_cast<u32>(shares));
            return;
        }
    }
    const u32 length = word(rt, data - 0xCu);
    if (capacity < length) capacity = length;
    const u32 clone = call(rt, ctx, 0x08B94288u, {rep, frame.at(0u), capacity - length, capacity});
    const u32 old_data = word(rt, string);
    give(ctx, kEmptyStringRep_139);
    release_string_139(rt, ctx, old_data, frame.at(0u));
    put(rt, string, clone);
}

// String append: (destination, source), both pointers to a text pointer. Reserves first when the text does not fit or
// the destination body is shared. Returns the destination.
void func_08B953B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 text = word(rt, source);
    const u32 added = word(rt, text - 0xCu);
    if (added != 0u) {
        u32 data = word(rt, string);
        const u32 total = added + word(rt, data - 0xCu);
        if (word(rt, data - 8u) < total || s32_at(rt, data - 4u) > 0) {
            call(rt, ctx, 0x08B951FCu, {string, total});
            text = word(rt, source);
            data = word(rt, string);
        }
        const u32 end = data + word(rt, data - 0xCu);
        if (added == 1u) put8(rt, end, u8_at(rt, text));
        else call(rt, ctx, guest::memcpy, {end, text, added});
        const u32 placed = word(rt, string);
        put(rt, placed - 4u, 0u);
        put(rt, placed - 0xCu, total);
        put8(rt, placed + total, u8_at(rt, 0x08CBF760u));
    }
    give(ctx, string);
}

// Constructs a string at a0 holding the C string a1 followed by the string a2 (pointer to a text pointer). Returns a0.
void func_08B95484(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 prefix = argument(ctx, 1);
    const u32 suffix = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 prefix_length = call(rt, ctx, guest::strlen, {prefix});
    put(rt, string, kEmptyStringRep_139 + 0xCu);
    const u32 suffix_length = word(rt, word(rt, suffix) - 0xCu);
    call(rt, ctx, 0x08B951FCu, {string, prefix_length + suffix_length});
    call(rt, ctx, 0x08B952A8u, {string, prefix, prefix_length});
    call(rt, ctx, 0x08B953B4u, {string, suffix});
    give(ctx, string);
}

// Deleting destructor of the object a1 (null is ignored): releases the member at +0x78, the strings at +0x134 and +0x130,
// then the members at +0x90 and +0x64, the base, and the memory.
void func_08B958E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (object == 0u) return;
    const u32 member = word(rt, object + 0x78u);
    if (member != 0u) {
        call_virtual(rt, ctx, member, 0x2Cu, {member});
        put(rt, object + 0x78u, 0u);
    }
    release_string_139(rt, ctx, word(rt, object + 0x134u), frame.at(1u));
    release_string_139(rt, ctx, word(rt, object + 0x130u), frame.at(0u));
    put(rt, object + 0x90u, 0x08CD71E8u);
    give(ctx, 0x08CD71E8u);
    call(rt, ctx, 0x08AF484Cu, {object + 0x90u});
    call(rt, ctx, 0x0886FCA4u, {object + 0x64u});
    call(rt, ctx, 0x088733F4u, {object});
    call(rt, ctx, 0x08B64654u, {object});
}

// Formats (list, format, up to six variadic words) into a temporary, makes a string of it and appends that string to the
// list (cursor at +4, end at +8), then releases the temporary.
void func_08B96B54(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 format = argument(ctx, 1);
    GuestFrame frame(ctx, 0x440u);
    const u32 string = frame.at(4u);
    const u32 text = frame.at(0xCu);
    const u32 variadic = frame.at(0x428u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, variadic + i * 4u, argument(ctx, 2u + i));
    call(rt, ctx, guest::vsprintf, {text, format, variadic});
    call(rt, ctx, 0x08B93CD8u, {string, text, frame.at(1u)});
    u32 cursor = word(rt, list + 4u);
    if (cursor != word(rt, list + 8u)) {
        if (cursor != 0u) {
            call(rt, ctx, 0x08B9432Cu, {cursor, string});
            cursor = word(rt, list + 4u);
        }
        put(rt, list + 4u, cursor + 4u);
    } else {
        call(rt, ctx, 0x08B96974u, {list, cursor, string});
    }
    const u32 data = word(rt, string);
    give(ctx, kEmptyStringRep_139);
    release_string_139(rt, ctx, data, frame.at(0u));
}

// Reverse character search: (pointer to a text pointer, character, start position). Returns the last index at or before
// the start where the character is, or -1.
void func_08B99550(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    const s32 wanted = static_cast<s8>(argument(ctx, 1));
    if (length != 0u) {
        const u32 from = argument(ctx, 2);
        u32 last = length - 1u;
        if (from < last) last = from;
        for (u32 index = last; index != 0xFFFFFFFFu; --index) {
            if (s8_at(rt, data + index) == wanted) {
                give(ctx, index);
                return;
            }
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Vector of words {begin, end, capacity end}: inserts *value (a2) before position (a1), doubling the storage when full.
void func_08B9A5C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        u32 cursor = end;
        if (end != 0u) {
            put(rt, end, word(rt, end - 4u));
            cursor = word(rt, vector + 4u);
        }
        const u32 last = cursor - 4u;
        put(rt, vector + 4u, cursor + 4u);
        const u32 bytes = (last - position) & ~3u;
        const u32 inserted = word(rt, value);
        call(rt, ctx, guest::memmove, {cursor - bytes, position, bytes});
        put(rt, position, inserted);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - word(rt, vector)) >> 2);
    if (size == 0x3FFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08CA0058u});
    u32 bytes = 4u;  // one element for an empty vector
    if (size != 0u) {
        const u32 count = size * 2u;
        bytes = count < size ? 0xFFFFFFFCu : count * 4u;
    }
    const u32 block = call(rt, ctx, guest::malloc, {bytes});
    const u32 middle = call(rt, ctx, 0x08B9A594u, {word(rt, vector), position, block, frame.at(2u)});
    if (middle != 0u) put(rt, middle, word(rt, value));
    const u32 new_end = call(rt, ctx, 0x08B9A594u, {position, word(rt, vector + 4u), middle + 4u, frame.at(1u)});
    call(rt, ctx, 0x08B9A584u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    if (old_begin != 0u) call(rt, ctx, guest::free, {old_begin});
    give(ctx, block + bytes);
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
}

// One-time initialiser behind the guard byte 0x08D75680: fills in the object of 0x08B9BCB8 and hands it to 0x08B18DFC.
void func_08B9E3B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 guard = 0x08D75680u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (s8_at(rt, guard) != 0) {
            give(ctx, 0x08D70000u);
            return;
        }
        if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
        const u32 field_30 = call(rt, ctx, 0x08B9E208u);
        const u32 object = call(rt, ctx, 0x08B9BCB8u);
        const u32 field_2C = call(rt, ctx, 0x08B9BDE0u);
        put(rt, object + 0x30u, field_30);
        put(rt, object + 8u, 0x08CA0148u);
        put(rt, object + 0x2Cu, field_2C);
        const u32 instance = call(rt, ctx, 0x08B9BCB8u);
        call(rt, ctx, 0x08B18DFCu, {instance});
    }
    tail_call(ctx, 0x08B64494u, {guard});
}

// Builds the object a0 from a new 0x20-byte block of default settings (1.0, 0.9, 1000.0, 1.0, 200.0). Returns a0.
void func_08BA23EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x20u});
    call(rt, ctx, 0x08BA2360u, {block});
    put_float(rt, block, 1.0f);
    call(rt, ctx, 0x08BA22D4u, {block + 4u});
    put_float(rt, block + 4u, 0.9f);
    call(rt, ctx, 0x08BA21E4u, {block + 8u});
    put_float(rt, block + 8u, 1000.0f);
    call(rt, ctx, 0x08BA20F4u, {block + 0xCu});
    put_float(rt, block + 0xCu, 1.0f);
    call(rt, ctx, 0x08BA2004u, {block + 0x10u});
    put(rt, block + 0x10u, 0u);
    call(rt, ctx, 0x08BA1F14u, {block + 0x14u});
    put_float(rt, block + 0x14u, 200.0f);
    call(rt, ctx, 0x08BA1E24u, {block + 0x18u});
    put(rt, block + 0x18u, 0u);
    put(rt, block + 0x1Cu, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    call(rt, ctx, 0x08B9DC50u, {object, block, 0u});
    put8(rt, object + 8u, 1u);
    give(ctx, object);
}

// Constructs the eight 0x74-byte records at a0, then the guarded static object 0x08D75DC0 (guard byte 0x08D75640).
void func_08BA3718(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const u32 guard = 0x08D75640u;
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 i = 0u; i < 8u; ++i) {
            const u32 record = records + i * 0x74u;
            call(rt, ctx, 0x08BA3678u, {record});
            call(rt, ctx, 0x08BA35D8u, {record + 0x10u});
            call(rt, ctx, 0x08BA34D4u, {record + 0x20u});
            call(rt, ctx, 0x08BA33D0u, {record + 0x30u});
            call(rt, ctx, 0x08BA32CCu, {record + 0x40u});
            call(rt, ctx, 0x08BA31C8u, {record + 0x50u});
            call(rt, ctx, 0x08BA30D8u, {record + 0x60u});
            call(rt, ctx, 0x08BA2FE8u, {record + 0x64u});
            call(rt, ctx, 0x08BA2EF8u, {record + 0x68u});
            call(rt, ctx, 0x08BA2E08u, {record + 0x6Cu});
            call(rt, ctx, 0x08BA2D18u, {record + 0x70u});
        }
        if (s8_at(rt, guard) != 0) {
            give(ctx, 0x08D70000u);
            return;
        }
        if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
        const u32 object = 0x08D75DC0u;
        call(rt, ctx, 0x08BA1A10u, {object, 0x08CA02E4u, 0x3Cu});
        put(rt, object + 0x10u, 8u);
        put(rt, object, 0x08CC0B80u);
        give(ctx, 0x08CC0B80u);
        call(rt, ctx, 0x08B9E328u);
    }
    tail_call(ctx, 0x08B64494u, {guard});
}

// Builds the object a0 from a new 0x3F0-byte block of default settings, constructing each member of the block in turn.
// Returns a0.
void func_08BA388C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x3F0u});
    call(rt, ctx, 0x08BA0210u, {block});
    call(rt, ctx, 0x08BA0140u, {block});
    call(rt, ctx, 0x08BA1C34u, {block});
    call(rt, ctx, 0x08BA2360u, {block + 4u});
    put_float(rt, block + 4u, 1.0f);
    call(rt, ctx, 0x08BA22D4u, {block + 8u});
    put_float(rt, block + 8u, 0.9f);
    call(rt, ctx, 0x08BA21E4u, {block + 0xCu});
    put_float(rt, block + 0xCu, 1000.0f);
    call(rt, ctx, 0x08BA20F4u, {block + 0x10u});
    put_float(rt, block + 0x10u, 1.0f);
    call(rt, ctx, 0x08BA2004u, {block + 0x14u});
    put(rt, block + 0x14u, 0u);
    call(rt, ctx, 0x08BA1F14u, {block + 0x18u});
    put_float(rt, block + 0x18u, 200.0f);
    call(rt, ctx, 0x08BA1E24u, {block + 0x1Cu});
    put(rt, block + 0x1Cu, 0u);
    call(rt, ctx, 0x08BA1BA8u, {block + 4u});
    call(rt, ctx, 0x08BA1704u, {block + 0x20u});
    call(rt, ctx, 0x08BA1678u, {block + 0x30u});
    put_float(rt, block + 0x30u, 100.0f);
    call(rt, ctx, 0x08BA1588u, {block + 0x34u});
    put_float(rt, block + 0x34u, 1000.0f);
    call(rt, ctx, 0x08BA1498u, {block + 0x38u});
    put(rt, block + 0x38u, 0u);
    call(rt, ctx, 0x08BA1AB8u, {block + 0x20u});
    call(rt, ctx, 0x08BA3718u, {block + 0x3Cu});
    call(rt, ctx, 0x08B9FE44u, {block + 0x3DCu});
    call(rt, ctx, 0x08BA1964u, {block + 0x3DCu});
    put(rt, block + 0x3ECu, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put8(rt, object + 8u, 0u);
    call(rt, ctx, 0x08B9E2D4u, {object, block, 0u});
    put8(rt, object + 8u, 1u);
    give(ctx, object);
}

} // namespace st_08B94ED0
} // namespace gt::game

GT_DECOMP(0x08B94ED0u, gt::game::st_08B94ED0::func_08B94ED0, gt::ReturnKind::Word);
GT_DECOMP(0x08B951FCu, gt::game::st_08B94ED0::func_08B951FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B953B4u, gt::game::st_08B94ED0::func_08B953B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B95484u, gt::game::st_08B94ED0::func_08B95484, gt::ReturnKind::Word);
GT_DECOMP(0x08B958E8u, gt::game::st_08B94ED0::func_08B958E8, gt::ReturnKind::Word);
GT_DECOMP(0x08B96B54u, gt::game::st_08B94ED0::func_08B96B54, gt::ReturnKind::Word);
GT_DECOMP(0x08B99550u, gt::game::st_08B94ED0::func_08B99550, gt::ReturnKind::Word);
GT_DECOMP(0x08B9A5C4u, gt::game::st_08B94ED0::func_08B9A5C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B9E3B8u, gt::game::st_08B94ED0::func_08B9E3B8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA23ECu, gt::game::st_08B94ED0::func_08BA23EC, gt::ReturnKind::Word);
GT_DECOMP(0x08BA3718u, gt::game::st_08B94ED0::func_08BA3718, gt::ReturnKind::Word);
GT_DECOMP(0x08BA388Cu, gt::game::st_08B94ED0::func_08BA388C, gt::ReturnKind::Word);
