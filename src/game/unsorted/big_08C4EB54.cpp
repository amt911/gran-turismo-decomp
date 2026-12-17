// Big function 0x08C4EB54 (a0 = a std::map<std::string, ...> header: root at +8, end node at +4, leftmost at +0xC;
// a1 = a pointer to the key's std::string text, whose length sits at text - 0xC): the "insert unique" lookup. It
// descends from the root comparing the key with each node's key text (node + 0x10) through the string compare 0x08B36170
// over the shorter length, goes left when the key sorts before the node and right otherwise, then decides between
// handing back the existing node (v1 = 0) and linking a new node through 0x08C4EA54 (v1 = 1). Twin of 0x08C01800
// (same instructions, other link helper at 0x08C4EA54 and the descent's loop at 0x08C4EB98). v1 is the word at sp+0xC
// of the original's frame, of which only the low byte is stored.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C4EB54 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCompare = 0x08B36170u;   // (a, b, length): memcmp-style compare of two texts
constexpr u32 kPredecessor = 0x08B5F174u; // the tree's in-order predecessor of a node
constexpr u32 kLink = 0x08C4EA54u;      // (tree, 0, parent, key holder): links a new node

void func_08C4EB54(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = ctx.gpr[4];
    const u32 key_holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);

    u32 node = word(rt, tree + 8u);
    u32 parent = tree + 4u;  // the end node an empty tree links against
    bool below = false;      // the key sorts before the node the descent stopped on
    u32 key = 0u;
    if (node != 0u) {
        key = word(rt, key_holder);
        for (;;) {
            const u32 key_size = word(rt, key - 0xCu);
            put(rt, frame.at(4u), key_size);
            const u32 node_key = word(rt, node + 0x10u);
            const u32 node_size = word(rt, node_key - 0xCu);
            put(rt, frame.at(0u), node_size);
            // The shorter length is read back from the two size slots just stored (movn picks sp+0 or sp+4).
            const u32 limit = word(rt, frame.at(node_size < key_size ? 0u : 4u));
            // a1 is the delay slot's own load, after both stores.
            const u32 compare = call_guest(rt, ctx, kCompare, {key, word(rt, node + 0x10u), limit});
            const u32 difference = compare != 0u ? compare : key_size - node_size;
            below = (difference >> 31u) != 0u;
            const u32 next = below ? word(rt, node + 8u) : word(rt, node + 0xCu);
            if (next == 0u) break;
            node = next;
        }
        parent = node;  // the descent's anchor is the node it stopped on
    }
    u32 candidate = node;
    bool link_now = false;
    if (node == 0u || below) {
        if (parent == word(rt, tree + 0xCu)) {
            link_now = true;
        } else {
            candidate = call_guest(rt, ctx, kPredecessor, {parent});
        }
    }
    if (!link_now) {
        const u32 candidate_key = word(rt, candidate + 0x10u);
        key = word(rt, key_holder);
        const u32 candidate_size = word(rt, candidate_key - 0xCu);
        put(rt, frame.at(0u), candidate_size);
        const u32 key_size = word(rt, key - 0xCu);
        put(rt, frame.at(4u), key_size);
        const u32 limit = word(rt, frame.at(key_size < candidate_size ? 4u : 0u));
        // a0 is the delay slot's own load, after both stores.
        const u32 compare = call_guest(rt, ctx, kCompare, {word(rt, candidate + 0x10u), key, limit});
        const u32 difference = compare != 0u ? compare : candidate_size - key_size;
        link_now = static_cast<s32>(difference) < 0;
        if (!link_now) {
            rt.memory().store8(frame.at(0xCu), 0u);
            ctx.gpr[2] = candidate;
            ctx.gpr[3] = word(rt, frame.at(0xCu));
            return;
        }
    }
    const u32 linked = call_guest(rt, ctx, kLink, {tree, 0u, parent, key_holder});
    rt.memory().store8(frame.at(0xCu), 1u);
    ctx.gpr[2] = linked;
    ctx.gpr[3] = word(rt, frame.at(0xCu));
}

} // namespace
} // namespace big_08C4EB54
} // namespace gt::game

GT_DECOMP(0x08C4EB54u, gt::game::big_08C4EB54::func_08C4EB54, gt::ReturnKind::DoubleWord);
