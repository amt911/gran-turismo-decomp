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

void func_089C79F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const u32 self = ctx.gpr[4];
    const u32 flags = ctx.gpr[5];
    const u32 tree = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    const u32 key = frame.at(0xCu);
    const u32 first_item = call_set(rt, ctx, 0x08A7BDB0u, {tree});
    call_set(rt, ctx, 0x08B88F44u, {key, argument});
    call_set(rt, ctx, 0x08B35F60u, {first_item});
    call_set(rt, ctx, 0x08BEED1Cu, {key, first_item, ctx.gpr[2]});
    if (call_set(rt, ctx, 0x089C72A0u, {self, key}) == 0u) {
        const u32 holder = frame.at(0x10u);
        call_set(rt, ctx, 0x089BAC14u, {holder});
        put(rt, frame.at(4u), tree);
        call_set(rt, ctx, 0x089BAC3Cu, {frame.at(8u), frame.at(4u)});
        call_set(rt, ctx, 0x08A5BAD8u, {holder, word(rt, frame.at(8u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        const u32 object = word(rt, holder);
        if (object != 0u) {
            put(rt, object + 0x60u, word(rt, object + 0x60u) & ~0x10u);
            if ((flags & 0x24u) == 4u) {
                const u32 local = frame.at(0x30u);
                put(rt, frame.at(0x2Cu), flags);
                const u32 member = word(rt, self + 0x2Cu);
                call_set(rt, ctx, 0x089BAC2Cu, {local, holder});
                call_set(rt, ctx, 0x08B88F44u, {frame.at(0x40u), key});
                put(rt, frame.at(0x44u), word(rt, frame.at(0x2Cu)));
                call_set(rt, ctx, 0x089BAC2Cu, {frame.at(0x48u), local});
                const GuestResult written = call_keep(rt, ctx, 0x08C011A0u, {member, frame.at(0x40u)});
                put(rt, frame.at(0x54u), written.v1);
                put(rt, frame.at(0x1Cu), written.v0);
                rt.memory().store8(frame.at(0x20u), rt.memory().load8(frame.at(0x54u)));
                put(rt, frame.at(0x50u), written.v0);
                call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x48u)});
                release_string(rt, ctx, word(rt, frame.at(0x40u)), frame.at(2u));
                call_set(rt, ctx, 0x08A5B9ECu, {local});
            } else {
                const u32 local = frame.at(0x28u);
                put(rt, frame.at(0x24u), flags);
                const u32 member = self + 0x14u;
                call_set(rt, ctx, 0x089BAC2Cu, {local, holder});
                call_set(rt, ctx, 0x08B88F44u, {frame.at(0x34u), key});
                put(rt, frame.at(0x38u), word(rt, frame.at(0x24u)));
                call_set(rt, ctx, 0x089BAC2Cu, {frame.at(0x3Cu), local});
                const GuestResult written = call_keep(rt, ctx, 0x08C011A0u, {member, frame.at(0x34u)});
                put(rt, frame.at(0x54u), written.v1);
                put(rt, frame.at(0x14u), written.v0);
                rt.memory().store8(frame.at(0x18u), rt.memory().load8(frame.at(0x54u)));
                put(rt, frame.at(0x50u), written.v0);
                call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x3Cu)});
                release_string(rt, ctx, word(rt, frame.at(0x34u)), frame.at(1u));
                call_set(rt, ctx, 0x08A5B9ECu, {local});
            }
        }
        call_set(rt, ctx, 0x08A5B9ECu, {holder});
    }
    call_set(rt, ctx, 0x08BEED1Cu, {key, 0x08CA65F0u, 2u});
    u32 node = word(rt, tree + 0x44u);
    while (node != 0u) {
        u32 child = word(rt, node + 0xCu);
        while (child != 0u) {
            call_set(rt, ctx, 0x089C79F0u, {self, flags | 8u, child, key});
            child = word(rt, child + 0x54u);
        }
        node = word(rt, node + 0x18u);
    }
    release_string(rt, ctx, word(rt, key), frame.at(0u));
}

} // namespace
} // namespace big_089C79F0
} // namespace gt::game

GT_DECOMP(0x089C79F0u, gt::game::big_089C79F0::func_089C79F0, gt::ReturnKind::Word);
