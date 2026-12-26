// Container code the compiler emits once per element type, one body per shape and a table with
// each instance's constants:
//   free_list_push(node)  if (node) { node->next = head; head = node; } return head;
//                         (a pool's free list in one global; `next` at a per-type offset)
//   tree_clear()          Tree *t = get(); erase(t, t->root); reset t's header to empty;
//                         return &t->header;   (the shape of clear() on a global std::map/set)
// Listed: the ones the race path calls (the harness compared them equal); the others stay
// recompiled until a run reaches them.

#include "decomp_registry.hpp"
#include "guest_call.hpp"

#include <unordered_map>

namespace gt::core {
namespace {

struct Container {
    std::uint32_t first;   // free list: the head's global; tree: the getter
    std::uint32_t second;  // free list: offset of `next`; tree: the subtree eraser
};

std::unordered_map<std::uint32_t, Container> &container_table() {
    static std::unordered_map<std::uint32_t, Container> table;
    return table;
}

} // namespace

struct ContainerRegistrar {
    ContainerRegistrar(std::uint32_t entry, std::uint32_t first, std::uint32_t second) {
        container_table()[entry] = {first, second};
    }
};

// free_list_push(node) -> the list's head after pushing `node` (when not null).
void free_list_push(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Container &c = container_table().at(ctx.pc);
    const std::uint32_t head = c.first;
    const std::uint32_t node = ctx.gpr[4];
    if (node != 0u) {
        rt.memory().store32(node + c.second, rt.memory().load32(head));
        rt.memory().store32(head, node);
    }
    ctx.gpr[2] = rt.memory().load32(head);
}

// tree_clear() -> &tree->header, with every node erased and the header pointing at itself.
// Layout as the code uses it (it matches libstdc++ _Rb_tree): +4 header {color, root, leftmost,
// rightmost}, +0x14 node count.
void tree_clear(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Container &c = container_table().at(ctx.pc);
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t tree = call_guest(rt, ctx, c.first, {});
    call_guest(rt, ctx, c.second, {tree, rt.memory().load32(tree + 0x8u)});
    const std::uint32_t header = tree + 0x4u;
    rt.memory().store32(tree + 0x10u, header);  // rightmost
    rt.memory().store32(tree + 0x14u, 0u);      // count
    rt.memory().store32(tree + 0xCu, header);   // leftmost
    rt.memory().store32(tree + 0x8u, 0u);       // root
    ctx.gpr[2] = header;
}

} // namespace gt::core

#define GT_DECOMP_CONTAINER_(fn, entry, first, second)                                                   \
    static const ::gt::core::ContainerRegistrar GT_DECOMP_CAT(gt_container_, __LINE__){(entry), (first), (second)}; \
    GT_DECOMP(entry, gt::core::fn, gt::ReturnKind::Word)
#define GT_DECOMP_FREE_LIST_PUSH(entry, head, next_offset) GT_DECOMP_CONTAINER_(free_list_push, entry, head, next_offset)
#define GT_DECOMP_TREE_CLEAR(entry, get, erase) GT_DECOMP_CONTAINER_(tree_clear, entry, get, erase)



// Batch 58: the head is lui 0x08D7 + the lw/sw displacement (27448, 28000), the next offset the sw's 12.
