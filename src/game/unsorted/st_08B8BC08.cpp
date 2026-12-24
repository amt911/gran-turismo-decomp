// Structured rewrites of functions from 08B8BC08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8BC08 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 16-bit vector {begin, end, capacity end} at `vector` from `source`; returns its capacity end.
static u32 copy_vector_r188(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 pad) {
    const u32 first_end = word(rt, source + 4u);
    const u32 bytes = (first_end - word(rt, source)) & ~1u;
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 capacity_end = storage + bytes;
    put(rt, vector, storage);
    put(rt, vector + 4u, storage);
    const u32 begin = word(rt, source);
    const u32 end = word(rt, source + 4u);
    put(rt, vector + 8u, capacity_end);
    const u32 filled_end = call(rt, ctx, 0x08B8A654u, {begin, end, storage, pad});
    put(rt, vector + 4u, filled_end);
    return capacity_end;
}

// Destroys the elements of the 16-bit vector at `vector` and frees its storage.
static void drop_vector_r188(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 pad) {
    call(rt, ctx, 0x08B8A644u, {word(rt, vector), word(rt, vector + 4u), pad});
    const u32 storage = word(rt, vector);
    const u32 bytes = static_cast<u32>(signed_of(word(rt, vector + 8u) - storage) >> 1) * 2u;
    give(ctx, storage);
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, bytes, 4u});
}

} // namespace

// Partial sort of 24-byte records: makes a heap of [first, middle), swaps into it every record of [middle, last) that
// sorts before its top, and heap-sorts it.
void func_08B8BC08(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    // Exact division by 24 (shift, then the inverse of 3): a span that is no multiple wraps, it does not round.
    const s32 count = signed_of(static_cast<u32>(signed_of(middle - first) >> 3) * 0xAAAAAAABu);
    // The third argument of the final call: the capacity end of the last temporary made. With no temporary it is still
    // the caller's s0, read back from the slot where the prologue saves it.
    const Saved saved(rt, ctx, frame, {{16u, 0x60u}});
    u32 last_capacity = word(rt, frame.at(0x60u));
    put(rt, frame.at(0x50u), middle);
    put(rt, frame.at(0x54u), last);
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        for (s32 index = parent;; --index) {
            const u32 record = first + static_cast<u32>(index) * 24u;
            const u32 high = word(rt, record + 4u), low = word(rt, record);
            put(rt, frame.at(0x24u), high);
            put(rt, frame.at(0x20u), low);
            last_capacity = copy_vector_r188(rt, ctx, frame.at(0x28u), record + 8u, frame.at(5u));
            call(rt, ctx, 0x08B8B7B4u,
                 {first, static_cast<u32>(index), static_cast<u32>(count), frame.at(0x20u), last_capacity});
            drop_vector_r188(rt, ctx, frame.at(0x28u), frame.at(4u));
            if (index == 0) break;
        }
    }
    for (u32 record = middle; record < last; record += 0x18u) {
        if (call(rt, ctx, 0x08B8A72Cu,
                 {word(rt, record + 8u), word(rt, record + 0xCu), word(rt, first + 8u), word(rt, first + 0xCu)}) == 0u) {
            continue;
        }
        // Keep the record, move the top of the heap into its place and sift the kept one in from the top.
        const u32 high = word(rt, record + 4u), low = word(rt, record);
        put(rt, frame.at(0x3Cu), high);
        put(rt, frame.at(0x38u), low);
        copy_vector_r188(rt, ctx, frame.at(0x40u), record + 8u, frame.at(3u));
        const u32 top_low = word(rt, first), top_high = word(rt, first + 4u);
        put(rt, record, top_low);
        put(rt, record + 4u, top_high);
        if (record != first) call(rt, ctx, 0x08B8AD88u, {record + 8u, first + 8u, top_low, top_high});
        const u32 kept_high = word(rt, frame.at(0x3Cu)), kept_low = word(rt, frame.at(0x38u));
        put(rt, frame.at(0xCu), kept_high);
        put(rt, frame.at(8u), kept_low);
        last_capacity = copy_vector_r188(rt, ctx, frame.at(0x10u), frame.at(0x40u), frame.at(2u));
        call(rt, ctx, 0x08B8B7B4u, {first, 0u, static_cast<u32>(count), frame.at(8u), last_capacity});
        drop_vector_r188(rt, ctx, frame.at(0x10u), frame.at(1u));
        drop_vector_r188(rt, ctx, frame.at(0x40u), frame.at(0u));
    }
    give(ctx, 0u);  // the failed `record < last` test
    call(rt, ctx, 0x08B8B9E8u, {first, middle, last_capacity});
}

// reserve(vector, count) for 16-byte elements (begin, end, capacity end): moves the elements to a new block of `count` if the
// capacity is smaller. More than 0x0FFFFFFF elements raises the length error.
void func_08B904D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 holder = self;
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < count) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F59Cu});  // throws
        // Should it return, the original goes on with whatever it left in the argument registers.
        holder = argument(ctx, 0);
        count = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, holder + 8u);
    const u32 begin = word(rt, holder);
    if (static_cast<u32>(signed_of(capacity_end - begin) >> 4) >= count) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, holder + 4u);
    const u32 used = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 16u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08B9045Cu, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, self);
    const u32 old_end = word(rt, self + 4u);
    call(rt, ctx, 0x08B8FE44u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, self);
    if (old_block != 0u) call(rt, ctx, guest::free, {old_block});
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, block + used * 16u);
    put(rt, self, block);
    give(ctx, block + used * 16u);
}

// Allocates a string representation for `length` characters (argument 0), given the old capacity (argument 1): the capacity
// at least doubles when it grows, and large blocks are rounded up to whole pages. Returns the block.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    u32 length = argument(ctx, 0);
    u32 wanted = length;
    u32 old_capacity = argument(ctx, 1);
    u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (max_length < length) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, old_capacity, max_length});  // throws
        // Should it return, the original goes on with whatever it left in the argument registers.
        wanted = argument(ctx, 0);
        old_capacity = argument(ctx, 1);
        max_length = argument(ctx, 2);
    }
    if (old_capacity < wanted && wanted < old_capacity * 2u) length = old_capacity * 2u;
    const u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    if (size >= 0x1001u && old_capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        request = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            request = 0x40000009u;
        }
    }
    u32 block = 0u;
    give(ctx, 0u);
    if (request != 0u) block = call(rt, ctx, guest::malloc, {request});
    put(rt, block + 4u, length);
}

// Looks up the string at [argument 1] in the binary tree of the container (argument 0: header node at +4, root at +8; node
// text at +0x10, its length at text-0xC). Returns the matching node, or the header when the key is not there.
void func_08B93D94(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0), key_reference = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = container + 4u;
    u32 found = header;
    u32 node = word(rt, container + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_reference);
        do {
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            put(rt, frame.at(4u), node_length);
            const u32 key_length = word(rt, key - 0xCu);
            put(rt, frame.at(0u), key_length);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            u32 order = call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), key, shorter});
            if (order == 0u) order = node_length - key_length;
            if (signed_of(order) < 0) {
                node = word(rt, node + 0xCu);
            } else {
                found = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    u32 result = header;
    if (found != header) {
        const u32 key = word(rt, key_reference);
        const u32 key_length = word(rt, key - 0xCu);
        put(rt, frame.at(0u), key_length);
        const u32 text = word(rt, found + 0x10u);
        const u32 node_length = word(rt, text - 0xCu);
        put(rt, frame.at(4u), node_length);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        u32 order = call(rt, ctx, guest::memcmp, {key, word(rt, found + 0x10u), shorter});
        if (order == 0u) order = key_length - node_length;
        if (signed_of(order) >= 0) result = found;
    }
    give(ctx, result);
}

// Appends `count` characters at `chars` to the string (argument 0; length at text-0xC, capacity -8, shares -4), making room
// first when it is too small or shared. `chars` may point into the string itself. Returns the string.
void func_08B952A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    u32 chars = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count != 0u) {
        u32 text = word(rt, string);
        u32 length = word(rt, text - 0xCu);
        u32 added = count;
        u32 capacity;
        if (0x3FFFFFFCu - length < count) {
            capacity = call(rt, ctx, 0x08B5ADDCu, {0x08C9F710u, length, count});  // throws
            // Should it return, the original goes on with whatever it left in v1, a1 and a2.
            text = given_high(ctx);
            length = argument(ctx, 1);
            added = argument(ctx, 2);
        } else {
            capacity = word(rt, text - 8u);
        }
        const u32 total = added + length;
        if (capacity < total || s32_at(rt, text - 4u) > 0) {
            if (chars < text || text + length < chars) {
                call(rt, ctx, 0x08B951FCu, {string, total});
                text = word(rt, string);
            } else {
                const u32 offset = chars - text;
                call(rt, ctx, 0x08B951FCu, {string, total});
                text = word(rt, string);
                chars = text + offset;
            }
        }
        const u32 end = text + word(rt, text - 0xCu);
        if (count == 1u) {
            put8(rt, end, u8_at(rt, chars));
        } else {
            call(rt, ctx, guest::memcpy, {end, chars, count});
        }
        text = word(rt, string);
        put(rt, text - 4u, 0u);
        put(rt, text - 0xCu, total);
        put8(rt, text + total, u8_at(rt, 0x08CBF760u));
    }
    give(ctx, string);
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
    put(rt, frame.at(8u), variadic);  // the va_list
    call(rt, ctx, guest::vsprintf, {text, format, variadic});
    call(rt, ctx, 0x08B93CD8u, {string, text, frame.at(1u)});
    u32 cursor = word(rt, list + 4u);
    if (cursor != word(rt, list + 8u)) {
        if (cursor != 0u) {
            call(rt, ctx, 0x08B9432Cu, {cursor, string, string});
            cursor = word(rt, list + 4u);
        }
        put(rt, list + 4u, cursor + 4u);
    } else {
        call(rt, ctx, 0x08B96974u, {list, cursor, string});
    }
    // Drop one use of the temporary string; the shared empty body (0x08D75298) is never counted.
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    give(ctx, 0x08D75298u);
    if (rep != 0x08D75298u && signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {rep, frame.at(0u)});
    }
}

} // namespace st_08B8BC08
} // namespace gt::game

GT_DECOMP(0x08B8BC08u, gt::game::st_08B8BC08::func_08B8BC08, gt::ReturnKind::Word);
GT_DECOMP(0x08B904D8u, gt::game::st_08B8BC08::func_08B904D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08B8BC08::func_08B93B20, gt::ReturnKind::Word);
GT_DECOMP(0x08B93D94u, gt::game::st_08B8BC08::func_08B93D94, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B8BC08::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B96B54u, gt::game::st_08B8BC08::func_08B96B54, gt::ReturnKind::Word);
