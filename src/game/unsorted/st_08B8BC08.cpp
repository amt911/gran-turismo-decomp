// Structured rewrites of functions from 08B8BC08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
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

namespace gt::game {

using namespace structured;
using namespace st_08B8BC08;

// Looks up the string at [argument 1] in the binary tree of the container (argument 0: header node at +4, root at +8; node
// text at +0x10, its length at text-0xC). Returns the matching node, or the header when the key is not there.
GT_FUNCTION(0x08B93D94u, func_08B93D94, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 container = a0, key_reference = a1;
    Frame frame(game, 0x30u);
    const u32 header = container + 4u;
    u32 found = header;
    u32 node = word(game, container + 8u);
    if (node != 0u) {
        const u32 key = word(game, key_reference);
        do {
            const u32 node_length = word(game, word(game, node + 0x10u) - 0xCu);
            put(game, frame.at(4u), node_length);
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(0u), key_length);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            u32 order = gt_libc_memcmp(game, word(game, node + 0x10u), key, shorter);
            if (order == 0u) order = node_length - key_length;
            if (signed_of(order) < 0) {
                node = word(game, node + 0xCu);
            } else {
                found = node;
                node = word(game, node + 8u);
            }
        } while (node != 0u);
    }
    u32 result = header;
    if (found != header) {
        const u32 key = word(game, key_reference);
        const u32 key_length = word(game, key - 0xCu);
        put(game, frame.at(0u), key_length);
        const u32 text = word(game, found + 0x10u);
        const u32 node_length = word(game, text - 0xCu);
        put(game, frame.at(4u), node_length);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        u32 order = gt_libc_memcmp(game, key, word(game, found + 0x10u), shorter);
        if (order == 0u) order = key_length - node_length;
        if (signed_of(order) >= 0) result = found;
    }
    return result;
}

} // namespace gt::game

GT_DECOMP(0x08B96B54u, gt::game::st_08B8BC08::func_08B96B54, gt::ReturnKind::Word);
