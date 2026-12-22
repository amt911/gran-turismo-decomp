// Big function 0x08C28AC0 (a0 = an Adhoc map whose word +0 is its owner, +4 the red-black header node, +8 the root, +0xC the
// leftmost node; a1 = a pointer to the key Ref): the "insert unique" of a map ordered by a script comparator. Nodes keep their
// children at +8 / +0xC and the key Ref at +0x10. The comparator is the owner's object at +0x2C, called through its vtable slot
// 0xCC with (result Ref, argc = 2, argv = two Refs) and read back with the result's slot 0x30. The descent compares (key, node
// key) and goes left (+8) on a true result and right (+0xC) otherwise; when it ends on a leaf, a true result at the leftmost
// node inserts at once, otherwise the predecessor (0x08B5F174) is compared the other way round (node key, key): false means
// the key exists and the pair {node, false} is returned, true inserts through 0x08C28918 and returns {new node, true}.
// An empty map inserts straight away. The comparator or the result being null reports an error through 0x08A5BB7C
// (0x08CB15A0) and carries on. v0 = the node, v1 = the word at sp+8, of which only the flag byte is written (as in the original).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C28AC0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kComparatorMessage = 0x08CB15A0u;

// A guest `jal`: argument registers in order, v0 / v1 / f0 afterwards are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The comparator call: argv = [*first, *second] in the frame's two Ref slots, result Ref at `result`. Returns the full word of
// the result's slot 0x30 (the caller masks it where the original does).
u32 compare(Runtime &rt, AllegrexContext &ctx, u32 owner, u32 result, u32 argv, u32 first, u32 second) {
    (void)call_set(rt, ctx, 0x08A76AA0u, {result});
    for (u32 slot = argv; slot != argv + 8u; slot += 4u) (void)call_set(rt, ctx, 0x08A76AA0u, {slot});
    if (argv != first) (void)call_set(rt, ctx, 0x08A5BAD8u, {argv, word(rt, first)});
    if (argv + 4u != second) (void)call_set(rt, ctx, 0x08A5BAD8u, {argv + 4u, word(rt, second)});
    u32 comparator = word(rt, owner + 0x2Cu);
    if (comparator == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {kComparatorMessage});
    (void)call_indirect(rt, ctx, word(rt, word(rt, comparator) + 0xCCu), {comparator, result, 2u, argv});
    comparator = word(rt, result);
    if (comparator == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {kComparatorMessage});
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, comparator) + 0x30u), {comparator});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {argv + 4u});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {argv});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {result});
    return answer;
}

void func_08C28AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const u32 result_ref = sp(0x0u);
    const u32 argv = sp(0xCu);
    const u32 flag_slot = sp(0x8u);

    put(rt, sp(0x20u), 0u);
    put(rt, sp(0x24u), 0u);
    u32 parent = map + 4u;
    u32 node = word(rt, map + 8u);
    u32 inserted = 1u;
    bool descend_done = false;
    if (node != 0u) {
        u32 answer;
        for (;;) {
            answer = compare(rt, ctx, word(rt, map), result_ref, argv, key, node + 0x10u) & 0xFFu;
            const u32 next = word(rt, node + (answer == 0u ? 0xCu : 0x8u));
            if (next == 0u) break;
            node = next;
        }
        parent = node;
        if (answer == 0u) {
            descend_done = true;  // straight to the second comparison
        }
    }
    bool need_compare = descend_done;
    if (!descend_done) {
        // Empty map, or a true result on the last step: insert at once when the parent is the leftmost node.
        if (parent == word(rt, map + 0xCu)) {
            node = call_set(rt, ctx, 0x08C28918u, {map, 0u, parent, key});
            inserted = 1u;
        } else {
            node = call_set(rt, ctx, 0x08B5F174u, {parent});
            need_compare = true;
        }
    }
    if (need_compare) {
        const u32 answer = compare(rt, ctx, word(rt, map), result_ref, argv, node + 0x10u, key);
        if (answer == 0u) {
            inserted = 0u;
        } else {
            node = call_set(rt, ctx, 0x08C28918u, {map, 0u, parent, key});
            inserted = 1u;
        }
    }
    rt.memory().store8(flag_slot, static_cast<std::uint8_t>(inserted));
    const u32 flag_word = word(rt, flag_slot);
    put(rt, sp(0x20u), node);
    put(rt, sp(0x24u), flag_word);
    ctx.gpr[2] = word(rt, sp(0x20u));
    ctx.gpr[3] = word(rt, sp(0x24u));
}

}  // namespace
}  // namespace big_08C28AC0
}  // namespace gt::game

GT_DECOMP(0x08C28AC0u, gt::game::big_08C28AC0::func_08C28AC0, gt::ReturnKind::DoubleWord);
