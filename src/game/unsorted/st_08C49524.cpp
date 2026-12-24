// Structured rewrites of functions from 08C49524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C49524 {

using namespace gt::game::structured;

// lower_bound in a tree keyed by strings (length at data - 0xC): `map` has its header node at +4 and the root at +8, `key` points to the string.
// Returns the first node not less than the key, or the header.
void func_08C4EF88(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, map + 8u);
    u32 bound = map + 4u;
    if (node != 0u) {
        const u32 text = word(rt, key);
        do {
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            const u32 length = word(rt, text - 0xCu);
            put(rt, frame.at(0u), node_length);
            put(rt, frame.at(4u), length);
            const u32 shorter_at = length < node_length ? frame.at(4u) : frame.at(0u);
            s32 order = signed_of(node_length - length);
            const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), text, word(rt, shorter_at)}));
            if (compared != 0) order = compared;
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                bound = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    give(ctx, bound);
}

// A value below `limit` stays as it is; the others are moved up by `span`.
static u32 wrapped_r193(u32 value, u32 limit, u32 span) {
    return value < limit ? value : value + span;
}

// 0x08B1EF70(source)'s scale times `factor`, truncated as an unsigned integer the way the compiler does it.
static u32 scaled_to_unsigned_r193(float scale, u32 factor) {
    const float product = scale * static_cast<float>(factor);
    if (2147483648.0f <= product) return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(product));
}

} // namespace st_08C49524
} // namespace gt::game

GT_DECOMP(0x08C4EF88u, gt::game::st_08C49524::func_08C4EF88, gt::ReturnKind::Word);
