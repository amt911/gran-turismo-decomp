// Big function 0x08C33AE8 (a0 = the tree, a1 = a pointer to the key's std::string characters): the unique-insert of a
// red-black tree keyed by std::string (header at tree + 4, root at +8, leftmost at +0xC, a node's left / right at +8 /
// +0xC and its key's characters pointer at +0x10; a string's length is the word at chars - 0xC). The key is compared
// with each node's key (0x08B36170 on the common length, then the length difference), the search ends at a leaf, and
// when the key is not below the leaf's predecessor it is already in the tree: v0 = that node, byte 0 at sp + 0xC. Otherwise
// 0x08C339E8 inserts it (a1 = 0, a2 = the parent, a3 = the key holder) and v0 = the new node, byte 1.
// v1 = the word at sp + 0xC (the byte stored there plus the stack's other bytes).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C33AE8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kMemcmp = 0x08B36170u;
constexpr u32 kPredecessor = 0x08B5F174u;
constexpr u32 kInsertNode = 0x08C339E8u;

} // namespace

void func_08C33AE8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 tree = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    u32 node = word(rt, tree + 8u);
    u32 parent = tree + 4u;  // the leaf the search ended at (the header for an empty tree)
    bool below = true;       // the key sorted before the last node visited (an empty tree counts as such)
    if (node != 0u) {
        for (;;) {
            const u32 key = word(rt, holder);
            const u32 key_size = word(rt, key - 0xCu);
            put(rt, frame.at(4u), key_size);
            const u32 node_key = word(rt, node + 0x10u);
            const u32 node_size = word(rt, node_key - 0xCu);
            put(rt, frame.at(0u), node_size);
            const u32 shorter = node_size < key_size ? node_size : key_size;
            const u32 answer = call_guest(rt, ctx, kMemcmp, {key, node_key, shorter});
            ctx.gpr[2] = answer;
            below = ((answer != 0u ? answer : key_size - node_size) >> 31u) != 0u;
            const u32 next = below ? word(rt, node + 8u) : word(rt, node + 0xCu);
            if (next == 0u) break;
            node = next;
        }
        parent = node;
    }
    u32 inserted = 0u;
    if (below && parent == word(rt, tree + 0xCu)) {
        // Leftmost (or empty tree): the key is new.
        ctx.gpr[2] = call_guest(rt, ctx, kInsertNode, {tree, 0u, parent, holder});
        node = ctx.gpr[2];
        inserted = 1u;
    } else {
        if (below) {
            node = call_guest(rt, ctx, kPredecessor, {parent});
            ctx.gpr[2] = node;
        }
        // The candidate against the key, the other way round: a node key below the key means the key is new.
        const u32 key = word(rt, holder);
        const u32 node_key = word(rt, node + 0x10u);
        const u32 node_size = word(rt, node_key - 0xCu);
        put(rt, frame.at(0u), node_size);
        const u32 key_size = word(rt, key - 0xCu);
        put(rt, frame.at(4u), key_size);
        const u32 shorter = key_size < node_size ? key_size : node_size;
        const u32 answer = call_guest(rt, ctx, kMemcmp, {node_key, key, shorter});
        ctx.gpr[2] = answer;
        const u32 order = answer != 0u ? answer : node_size - key_size;
        if (static_cast<s32>(order) < 0) {
            ctx.gpr[2] = call_guest(rt, ctx, kInsertNode, {tree, 0u, parent, holder});
            node = ctx.gpr[2];
            inserted = 1u;
        }
    }
    rt.memory().store8(frame.at(0xCu), static_cast<std::uint8_t>(inserted));
    ctx.gpr[2] = node;
    ctx.gpr[3] = word(rt, frame.at(0xCu));
}

} // namespace big_08C33AE8
} // namespace gt::game
GT_DECOMP(0x08C33AE8u, gt::game::big_08C33AE8::func_08C33AE8, gt::ReturnKind::Word);

