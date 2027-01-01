// Structured rewrites of functions from 08B00484 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B00484 {

using namespace gt::game::structured;

namespace {

// Copies a three-word vector; all of it is read before any of it is written.
static void copy_vector_116(Runtime &rt, u32 to, u32 from) {
    const u32 z = word(rt, from + 8u);
    const u32 x = word(rt, from);
    const u32 y = word(rt, from + 4u);
    put(rt, to + 8u, z);
    put(rt, to, x);
    put(rt, to + 4u, y);
}
// Copies one 0xF0-byte record, word by word from the start.
static void copy_record_116(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0xF0u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

} // namespace st_08B00484
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B00484;

// (owner, key, object, extra): follows the chain of 8-byte nodes (at owner +0x44) that starts at object +0xEC and calls
// 0x08B03CE4(owner, key, object, node, extra) for every node whose half +2 equals key.
GT_FUNCTION(0x08B03E1Cu, visit_nodes_matching_key, Void, (Game &game, Ptr<Object_08B03CE4> owner, u32 key, Ptr<Object_08B03CE4_2> object, u32 extra)) {
    GT_FRAME(0x60u);
    const s32 head = object->fEC;
    if (head < 0) return;
    Ptr<Object_08B03CE4_3> node = owner->links.records + static_cast<u32>(head) * 8u;
    while (node != 0u) {
        if (static_cast<u32>(node->key) == key) visit_chain_for_element(game, owner, key, object, node, extra);
        const s32 next = node->next;
        if (next < 0) {
            break;
        }
        const Ptr<Object_08B03CE4_3> nodes = pointer_cast<Object_08B03CE4_3>(owner->links.records);
        node = nodes + static_cast<u32>(next) * 8u;
    }
}

} // namespace gt::game
