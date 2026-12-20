// 0x08A7A0D8 (a0 = an Adhoc dictionary object whose +0x10 is its tree, a1 = the key std::string *, a2 = a Ref * to
// the value): `dictionary[key] = value`, the tree being a std::map<std::string, Ref> (header 0x240 bytes: end node
// at +4, root +8, ends +0xC / +0x10, node count +0x14; nodes 0x18 bytes: Ref at +0x14, key at +0x10):
//   * no tree yet: a null value does nothing; otherwise the tree is allocated (0x08A5BC20), the key's place found
//     (0x08C25AF4) and, when the key is not there, a node inserted (0x08C25E64) holding a copy of the key;
//   * a tree without the key (0x08C25C78): the same, again only for a non-null value;
//   * a tree with the key: a non-null value is handed to the held object's vtable slot 0x64 when that object's slot 0x28
//     says so, else assigned into the node's Ref (0x08A5BAD8); a null value removes the node (0x08B5F444, frees it)
//     and drops the count;
//   * the paths that touched an existing node end by freeing a tree left empty (0x08C25BFC, 0x08A5BC54).
// The return is v0 as the original leaves it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A7A0D8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kFind = 0x08C25C78u;
constexpr u32 kLowerBound = 0x08C25AF4u;
constexpr u32 kInsert = 0x08C25E64u;
constexpr u32 kErase = 0x08B5F444u;
constexpr u32 kTreeDestroy = 0x08C25BFCu;
constexpr u32 kAlloc = 0x08A5BC20u;
constexpr u32 kFree = 0x08A5BC54u;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kClearRef = 0x08A76AA0u;
constexpr u32 kCopyRef = 0x08A76ABCu;
constexpr u32 kStringCopy = 0x08A6972Cu;
constexpr u32 kStringDestroy = 0x08A69D68u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kHolderText = 0x08CB0E38u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

void func_08A7A0D8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    // The node's Ref takes *value unless it is that very Ref.
    const auto assign_value = [&](u32 node) {
        const u32 holder = node + 0x14u;
        if (value != holder) (void)call(rt, ctx, kAssign, {holder, word(rt, value)});
    };
    // A node built beside the tree: an empty Ref, a copy of the key, the Ref copy, then the insert with the hint, which
    // answers the node.
    const auto insert_node = [&](u32 tree, u32 hint, u32 empty, u32 symbol, u32 copy) {
        (void)call(rt, ctx, kClearRef, {empty});
        (void)call(rt, ctx, kStringCopy, {symbol, key});
        (void)call(rt, ctx, kCopyRef, {copy, empty});
        const u32 node = call(rt, ctx, kInsert, {tree, hint, symbol});
        (void)call(rt, ctx, kDestroy, {copy});
        (void)call(rt, ctx, kStringDestroy, {symbol});
        (void)call(rt, ctx, kDestroy, {empty});
        return node;
    };
    // `sltu v0, key word, node word`: v0 keeps the answer.
    const auto key_below = [&](u32 hint) {
        ctx.gpr[2] = word(rt, key) < word(rt, hint + 0x10u) ? 1u : 0u;
        return ctx.gpr[2] != 0u;
    };
    // The tail of the paths that changed an existing node: a tree that still counts nodes answers its count; an empty
    // one is cleared from the dictionary and freed.
    const auto finish = [&] {
        const u32 current = word(rt, self + 0x10u);
        const u32 count = word(rt, current + 0x14u);
        ctx.gpr[2] = count;
        if (count != 0u) return;
        put(rt, self + 0x10u, 0u);
        if (current == 0u) return;
        (void)call(rt, ctx, kTreeDestroy, {current, word(rt, current + 0x08u)});
        (void)call(rt, ctx, kFree, {current, 0x240u, 4u});
    };
    if (word(rt, self + 0x10u) == 0u) {
        ctx.gpr[2] = word(rt, value);
        if (ctx.gpr[2] == 0u) return;
        const u32 header = call(rt, ctx, kAlloc, {0x240u, 4u});
        const u32 end = header + 4u;
        put(rt, header + 0x14u, 0u);
        put(rt, header + 0x04u, 0u);
        put(rt, header + 0x08u, 0u);
        put(rt, header + 0x0Cu, end);
        put(rt, header + 0x10u, end);
        put(rt, self + 0x10u, header);
        const u32 hint = call(rt, ctx, kLowerBound, {header, key});
        u32 node = hint;
        if (hint == end || key_below(hint)) node = insert_node(header, hint, frame.at(0x00u), frame.at(0x08u), frame.at(0x0Cu));
        assign_value(node);
        return;
    }
    const u32 found = call(rt, ctx, kFind, {word(rt, self + 0x10u), key});
    const u32 tree = word(rt, self + 0x10u);
    const u32 end = tree + 4u;
    if (found == end) {
        ctx.gpr[2] = word(rt, value);
        if (ctx.gpr[2] == 0u) return;
        const u32 hint = call(rt, ctx, kLowerBound, {tree, key});
        u32 node = hint;
        if (hint == end || key_below(hint)) node = insert_node(tree, hint, frame.at(0x04u), frame.at(0x10u), frame.at(0x14u));
        assign_value(node);
        return;
    }
    const u32 holder = found + 0x14u;
    ctx.gpr[2] = word(rt, value);
    if (ctx.gpr[2] != 0u) {
        bool dispatched = false;
        ctx.gpr[2] = word(rt, holder);
        if (ctx.gpr[2] != 0u) {
            const u32 object = word(rt, holder);
            if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x28u), {object}) != 0u) {
                const u32 target = word(rt, holder);
                if (target == 0u) (void)call(rt, ctx, kNullCheck, {kHolderText});
                (void)call_indirect(rt, ctx, word(rt, word(rt, target) + 0x64u), {target, value});
                dispatched = true;
            }
        }
        if (!dispatched && value != holder) (void)call(rt, ctx, kAssign, {holder, word(rt, value)});
    } else {
        // The value is gone: the node leaves the tree, is freed, and the count drops.
        const u32 removed = call(rt, ctx, kErase, {found, end});
        (void)call(rt, ctx, kDestroy, {removed + 0x14u});
        (void)call(rt, ctx, kStringDestroy, {removed + 0x10u});
        (void)call(rt, ctx, kFree, {removed, 0x18u, 4u});
        ctx.gpr[2] = word(rt, tree + 0x14u) - 1u;
        put(rt, tree + 0x14u, ctx.gpr[2]);
    }
    finish();
}

} // namespace
} // namespace big_08A7A0D8
} // namespace gt::game

GT_DECOMP(0x08A7A0D8u, gt::game::big_08A7A0D8::func_08A7A0D8, gt::ReturnKind::Word);
