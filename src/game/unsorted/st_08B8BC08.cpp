// Structured rewrites of functions from 08B8BC08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8BC08 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08B8BC08
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B8BC08;

// Looks up the string at [argument 1] in the binary tree of the container (argument 0: header node at +4, root at +8; node
// text at +0x10, its length at text-0xC). Returns the matching node, or the header when the key is not there.
GT_FUNCTION(0x08B93D94u, find_node_by_string, Word, (Game &game, Ptr<Object_08B93D94> value, Ptr<Object_08B93D94_1> key_string)) {
    const Ptr<Object_08B93D94> container = value;
    const Ptr<Object_08B93D94_1> key_reference = key_string;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B93D94_result> header = address_of(container->header);
    Ptr<Object_08B93D94_result> found = header;
    Ptr<Object_08B93D94_result> node = container->header.f4;
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = key_reference->key;
        do {
            const u32 node_length = word(game, node->string - 0xCu);
            local_4 = node_length;
            const u32 key_length = word(game, key - 0xCu);
            local_0 = key_length;
            const u32 shorter = key_length < node_length ? key_length : node_length;
            u32 order = gt_libc_memcmp(game, node->string, key, shorter);
            if (order == 0u) order = node_length - key_length;
            if (signed_of(order) < 0) {
                node = node->second_child;
            } else {
                found = node;
                node = node->first_child;
            }
        } while (node != 0u);
    }
    Ptr<Object_08B93D94_result> result = header;
    if (found != header) {
        const Ptr<Object_08838DA8_1> key = key_reference->key;
        const u32 key_length = word(game, key - 0xCu);
        local_0 = key_length;
        const Ptr<Object_08838DA8_1> text = found->string;
        const u32 node_length = word(game, text - 0xCu);
        local_4 = node_length;
        const u32 shorter = node_length < key_length ? node_length : key_length;
        u32 order = gt_libc_memcmp(game, key, found->string, shorter);
        if (order == 0u) order = key_length - node_length;
        if (signed_of(order) >= 0) result = found;
    }
    return result;
}

} // namespace gt::game

