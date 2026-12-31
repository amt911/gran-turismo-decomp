// Structured rewrites of functions from 08C49524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C49524 {

using namespace gt::game::structured;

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

namespace gt::game {

using namespace structured;
using namespace st_08C49524;

// lower_bound in a tree keyed by strings (length at data - 0xC): `map` has its header node at +4 and the root at +8, `key` points to the string.
// Returns the first node not less than the key, or the header.
GT_FUNCTION(0x08C4EF88u, lower_bound_string_tree, Word, (Game &game, Ptr<Object_08C4EF88> map, Ptr<Object_08C4EF88_1> key)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(map->tree_header.parent.root);
    Ptr<Object_08B5F174> bound = address_of(map->tree_header);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> text = key->f0;
        do {
            const u32 node_length = word(game, node->entry.f0 - 0xCu);
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(0u), node_length);
            put(game, frame.at(4u), length);
            const Ptr<Object_08C4EF88_shorter_at_> shorter_at = length < node_length ? frame.at(4u) : frame.at(0u);
            s32 order = signed_of(node_length - length);
            const s32 compared = signed_of(gt_libc_memcmp(game, node->entry.f0, text, shorter_at->shorter_length));
            if (compared != 0) order = compared;
            if (order < 0) {
                node = node->rightmost.f0;
            } else {
                bound = node;
                node = node->leftmost.leftmost;
            }
        } while (node != 0u);
    }
    return bound;
}

} // namespace gt::game
