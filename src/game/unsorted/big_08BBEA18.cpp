// Big function 0x08BBEA18 (a0 = the sentinel of a circular list of nodes; node: next +0, previous +4, name text pointer +8, owner
// holder +0x10, flag byte +0x14, element list header +0x18 (head, tail, count)): destroys the nodes that are idle: a node whose flag byte at +0x14 is set, or whose owner holder has a non-zero word at +4, is
// kept (the walk goes on to the next one); the others are unlinked first (0x08B5C094). For each node taken, its elements are destroyed (each
// one erased from the header with 0x08BBD1B8, which reads the element pointer and the previously destroyed one from the frame
// words at sp+4 / sp+8, then its virtual slot 4 runs), the owner holder's use count at +8 is dropped (when it was 1 the owner's own
// virtual slot 0xC runs with the owner), the name text (a counted std::string: use count at text - 4, the shared empty text at 0x08D75298 is
// left alone) is released (0x08B60804 / 0x08B93554) and the node is freed (0x08B35254).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BBEA18 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyText = 0x08D75298u;      // the shared empty counted text (its characters would start at +0xC)
constexpr u32 kExchangeAndAdd = 0x08B60804u; // (counter *, delta): the use count after the update
constexpr u32 kTextDestroy = 0x08B93554u;    // (text rep, frame): frees a counted text
constexpr u32 kFree = 0x08B35254u;
constexpr u32 kEraseElement = 0x08BBD1B8u;   // (element list header, pointer to {element, previous})
constexpr u32 kUnlinkNode = 0x08B5C094u;

void func_08BBEA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 sentinel = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);

    u32 node = word(rt, sentinel);
    if (node == sentinel) return;
    for (;;) {
        const u32 next = word(rt, node);
        const bool keep = rt.memory().load8(node + 0x14u) != 0u ||
                          (word(rt, node + 0x10u) != 0u && word(rt, word(rt, node + 0x10u) + 4u) != 0u);
        if (keep) {
            if (next == sentinel) return;
            node = next;
            continue;
        }
        (void)call_guest(rt, ctx, kUnlinkNode, {node});
        // Destroy the node's elements.
        u32 element = word(rt, node + 0x18u);
        u32 previous = 0u;
        while (element != 0u) {
            const u32 following = word(rt, element + 4u);
            put(rt, frame.at(4u), element);
            put(rt, frame.at(8u), previous);
            (void)call_guest(rt, ctx, kEraseElement, {node + 0x18u, frame.at(4u)});
            (void)call_indirect(rt, ctx, word(rt, word(rt, element) + 4u), {element});
            previous = element;
            element = following;
        }
        // Drop the owner's use count; the last user makes the owner run its virtual slot 0xC.
        const u32 owner = word(rt, node + 0x10u);
        if (owner != 0u) {
            const u32 before = word(rt, owner + 8u);
            put(rt, owner + 8u, before - 1u);
            // a1 still holds the use count the ll read (1) when the owner's virtual runs.
            if (before == 1u) (void)call_indirect(rt, ctx, word(rt, word(rt, owner) + 0xCu), {owner, before});
        }
        const u32 text = word(rt, node + 8u);
        const u32 rep = text - 0xCu;
        if (rep != kEmptyText) {
            const s32 count = static_cast<s32>(call_guest(rt, ctx, kExchangeAndAdd, {text - 4u, 0xFFFFFFFFu}));
            if (count <= 0) (void)call_guest(rt, ctx, kTextDestroy, {rep, frame.at(0u)});
        }
        (void)call_guest(rt, ctx, kFree, {node});
        if (next == sentinel) return;
        node = next;
    }
}

} // namespace
} // namespace big_08BBEA18
} // namespace gt::game

GT_DECOMP(0x08BBEA18u, gt::game::big_08BBEA18::func_08BBEA18, gt::ReturnKind::Void);
