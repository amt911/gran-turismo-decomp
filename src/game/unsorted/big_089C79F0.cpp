// New batch 56 (big functions): 0x089C79F0, a recursive walk that registers every node of an Adhoc object tree
// under its path (a0 = the registry, a1 = flags, a2 = a tree node, a3 = a pointer to the parent path string).
// Drafted by the equivalence fuzzer, checked against the asm; reachable in the synthetic gate through hand-built
// registries and nodes (config/synth_corpus/089C79F0.txt).
//
// The path is the parent path plus the node's first item (the string behind +0x18 / +4) plus a separator. A path the
// registry does not know yet (0x089C72A0) puts the node in a counted holder, clears bit 4 of its +0x60 word and
// inserts (path, flags, holder) into the map at self + 0x2C (flags & 0x24 == 4) or self + 0x14 (0x08C011A0); the
// children (each +0xC of the nodes at tree + 0x44, then the +0x54 siblings, nodes chained by +0x18) are visited
// with flags | 8. Every temporary is released on every path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089C79F0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}

// The string control block release: the block at -0xC of the data pointer is freed through 0x08B60804 (a0 = pointer - 4,
// a1 = -1) unless it is the shared empty block 0x08D74FD0, and when that call answers <= 0 through 0x08B8542C
// (a0 = pointer - 0xC, a1 = second). v0 ends as the last call result, or the empty-block constant.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 second) {
    const u32 control = pointer - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (control == 0x08D74FD0u) return;
    const u32 code = call_set(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(code) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {control, second});
}

} // namespace
} // namespace big_089C79F0
} // namespace gt::game

