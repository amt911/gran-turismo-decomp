// Structured rewrites of functions from 08B94ED0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08B94ED0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B94ED0;

// String reserve: (pointer to the text pointer, wanted capacity). Unless the body already has that capacity and is not
// shared, clones it with 0x08B94288 (capacity at least the length), releases the old body and stores the new text.
GT_FUNCTION(0x08B951FCu, func_08B951FC, Void, (Game &game, u32 string, u32 capacity)) {
    Frame frame(game, 0x20u);
    const u32 data = word(game, string);
    const u32 rep = data - 0xCu;
    if (word(game, rep + 4u) == capacity) {
        const s32 shares = s32_at(game, rep + 8u);
        if (shares <= 0) {
            return;
        }
    }
    const u32 length = word(game, data - 0xCu);
    if (capacity < length) capacity = length;
    const u32 clone = func_08B94288(game, rep, frame.at(0u), capacity - length);
    const u32 old_data = word(game, string);
    release_string_139(game.rt, game.ctx, old_data, frame.at(0u));
    put(game, string, clone);
}

// String append: (destination, source), both pointers to a text pointer. Reserves first when the text does not fit or
// the destination body is shared. Returns the destination.
GT_FUNCTION(0x08B953B4u, func_08B953B4, Void, (Game &game, u32 string, u32 source)) {
    Frame frame(game, 0x20u);
    u32 text = word(game, source);
    const u32 added = word(game, text - 0xCu);
    if (added != 0u) {
        u32 data = word(game, string);
        const u32 total = added + word(game, data - 0xCu);
        if (word(game, data - 8u) < total || s32_at(game, data - 4u) > 0) {
            func_08B951FC(game, string, total);
            text = word(game, source);
            data = word(game, string);
        }
        const u32 end = data + word(game, data - 0xCu);
        if (added == 1u) put8(game, end, u8_at(game, text));
        else gt_libc_memcpy(game, end, text, added);
        const u32 placed = word(game, string);
        put(game, placed - 4u, 0u);
        put(game, placed - 0xCu, total);
        put8(game, placed + total, u8_at(game, 0x08CBF760u));
    }
}

// Constructs a string at a0 holding the C string a1 followed by the string a2 (pointer to a text pointer). Returns a0.
GT_FUNCTION(0x08B95484u, func_08B95484, Void, (Game &game, u32 string, u32 prefix, u32 suffix)) {
    Frame frame(game, 0x20u);
    const u32 prefix_length = gt_libc_strlen(game, prefix);
    put(game, string, kEmptyStringRep_139 + 0xCu);
    const u32 suffix_length = word(game, word(game, suffix) - 0xCu);
    func_08B951FC(game, string, prefix_length + suffix_length);
    func_08B952A8(game, string, prefix, prefix_length);
    func_08B953B4(game, string, suffix);
}

// Deleting destructor of the object a1 (null is ignored): releases the member at +0x78, the strings at +0x134 and +0x130,
// then the members at +0x90 and +0x64, the base, and the memory.
GT_FUNCTION(0x08B958E8u, func_08B958E8, Void, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x20u);
    if (object == 0u) return;
    const u32 member = word(game, object + 0x78u);
    if (member != 0u) {
        call_virtual(game, member, 0x2Cu, {member});
        put(game, object + 0x78u, 0u);
    }
    release_string_139(game.rt, game.ctx, word(game, object + 0x134u), frame.at(1u));
    release_string_139(game.rt, game.ctx, word(game, object + 0x130u), frame.at(0u));
    put(game, object + 0x90u, 0x08CD71E8u);
    func_08AF484C(game, object + 0x90u);
    func_0886FCA4(game, object + 0x64u);
    func_088733F4(game, object);
    func_08B64654(game, object);
}

// Reverse character search: (pointer to a text pointer, character, start position). Returns the last index at or before
// the start where the character is, or -1.
GT_FUNCTION(0x08B99550u, func_08B99550, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 data = word(game, a0);
    const u32 length = word(game, data - 0xCu);
    const s32 wanted = static_cast<s8>(a1);
    if (length != 0u) {
        const u32 from = a2;
        u32 last = length - 1u;
        if (from < last) last = from;
        for (u32 index = last; index != 0xFFFFFFFFu; --index) {
            if (s8_at(game, data + index) == wanted) {
                return index;
            }
        }
    }
    return 0xFFFFFFFFu;
}

// Vector of words {begin, end, capacity end}: inserts *value (a2) before position (a1), doubling the storage when full.
GT_FUNCTION(0x08B9A5C4u, func_08B9A5C4, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x40u);
    const u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        u32 cursor = end;
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            cursor = word(game, vector + 4u);
        }
        const u32 last = cursor - 4u;
        put(game, vector + 4u, cursor + 4u);
        const u32 bytes = (last - position) & ~3u;
        const u32 inserted = word(game, value);
        gt_libc_memmove(game, cursor - bytes, position, bytes);
        put(game, position, inserted);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> 2);
    if (size == 0x3FFFFFFFu) func_08B5ADDC(game, 0x08CA0058u);
    u32 bytes = 4u;  // one element for an empty vector
    if (size != 0u) {
        const u32 count = size * 2u;
        bytes = count < size ? 0xFFFFFFFCu : count * 4u;
    }
    const u32 block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const u32 middle = func_08B9A594(game, word(game, vector), position, block);
    if (middle != 0u) put(game, middle, word(game, value));
    const u32 new_end = func_08B9A594(game, position, word(game, vector + 4u), middle + 4u);
    func_08B9A584(game, word(game, vector), word(game, vector + 4u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, block);
}

// One-time initialiser behind the guard byte 0x08D75680: fills in the object of 0x08B9BCB8 and hands it to 0x08B18DFC.
GT_FUNCTION(0x08B9E3B8u, func_08B9E3B8, Void, (Game &game)) {
    const u32 guard = 0x08D75680u;
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, guard) != 0) {
            return;
        }
        if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) return;
        const u32 field_30 = static_cast<u32>(func_08B9E208(game));
        const u32 object = static_cast<u32>(func_08B9BCB8(game));
        const u32 field_2C = func_08B9BDE0(game);
        put(game, object + 0x30u, field_30);
        put(game, object + 8u, 0x08CA0148u);
        put(game, object + 0x2Cu, field_2C);
        const u32 instance = static_cast<u32>(func_08B9BCB8(game));
        func_08B18DFC(game, instance);
    }
    func_08B64494(game, guard);
}

// Builds the object a0 from a new 0x20-byte block of default settings (1.0, 0.9, 1000.0, 1.0, 200.0). Returns a0.
GT_FUNCTION(0x08BA23ECu, func_08BA23EC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x20u));
    func_08BA2360(game);
    put_float(game, block, 1.0f);
    func_08BA22D4(game);
    put_float(game, block + 4u, 0.9f);
    func_08BA21E4(game);
    put_float(game, block + 8u, 1000.0f);
    func_08BA20F4(game);
    put_float(game, block + 0xCu, 1.0f);
    func_08BA2004(game);
    put(game, block + 0x10u, 0u);
    func_08BA1F14(game);
    put_float(game, block + 0x14u, 200.0f);
    func_08BA1E24(game);
    put(game, block + 0x18u, 0u);
    put(game, block + 0x1Cu, 0u);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put8(game, object + 8u, 0u);
    func_08B9DC50(game, object, block, 0u);
    put8(game, object + 8u, 1u);
    return object;
}

// Constructs the eight 0x74-byte records at a0, then the guarded static object 0x08D75DC0 (guard byte 0x08D75640).
GT_FUNCTION(0x08BA3718u, func_08BA3718, Void, (Game &game, u32 records)) {
    const u32 guard = 0x08D75640u;
    {
        Frame frame(game, 0x10u);
        for (u32 i = 0u; i < 8u; ++i) {
            func_08BA3678(game);
            func_08BA35D8(game);
            func_08BA34D4(game);
            func_08BA33D0(game);
            func_08BA32CC(game);
            func_08BA31C8(game);
            func_08BA30D8(game);
            func_08BA2FE8(game);
            func_08BA2EF8(game);
            func_08BA2E08(game);
            func_08BA2D18(game);
        }
        if (s8_at(game, guard) != 0) {
            return;
        }
        if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) return;
        const u32 object = 0x08D75DC0u;
        func_08BA1A10(game, object, 0x08CA02E4u, 0x3Cu);
        put(game, object + 0x10u, 8u);
        put(game, object, 0x08CC0B80u);
        func_08B9E328(game);
    }
    func_08B64494(game, guard);
}

// Builds the object a0 from a new 0x3F0-byte block of default settings, constructing each member of the block in turn.
// Returns a0.
GT_FUNCTION(0x08BA388Cu, func_08BA388C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x3F0u));
    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    put_float(game, block + 4u, 1.0f);
    func_08BA22D4(game);
    put_float(game, block + 8u, 0.9f);
    func_08BA21E4(game);
    put_float(game, block + 0xCu, 1000.0f);
    func_08BA20F4(game);
    put_float(game, block + 0x10u, 1.0f);
    func_08BA2004(game);
    put(game, block + 0x14u, 0u);
    func_08BA1F14(game);
    put_float(game, block + 0x18u, 200.0f);
    func_08BA1E24(game);
    put(game, block + 0x1Cu, 0u);
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    put_float(game, block + 0x30u, 100.0f);
    func_08BA1588(game);
    put_float(game, block + 0x34u, 1000.0f);
    func_08BA1498(game);
    put(game, block + 0x38u, 0u);
    func_08BA1AB8(game);
    func_08BA3718(game, block + 0x3Cu);
    func_08B9FE44(game);
    func_08BA1964(game);
    put(game, block + 0x3ECu, 0u);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put8(game, object + 8u, 0u);
    func_08B9E2D4(game, object, block, 0u);
    put8(game, object + 8u, 1u);
    return object;
}

} // namespace gt::game

GT_DECOMP(0x08B94ED0u, gt::game::st_08B94ED0::func_08B94ED0, gt::ReturnKind::Word);
