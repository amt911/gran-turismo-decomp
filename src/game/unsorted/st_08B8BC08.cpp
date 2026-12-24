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

GT_DECOMP(0x08B904D8u, gt::game::st_08B8BC08::func_08B904D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B93D94u, gt::game::st_08B8BC08::func_08B93D94, gt::ReturnKind::Word);
GT_DECOMP(0x08B96B54u, gt::game::st_08B8BC08::func_08B96B54, gt::ReturnKind::Word);
