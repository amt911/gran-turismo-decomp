// shape_batch_21: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Writes the path's name (mode 0) or passes it to the owner object (mode 1).
void func_08A09274(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 args = ctx.gpr[7];
    gt::GuestFrame frame(ctx, 0x40u);
    const auto release = [&](u32 data, u32 scratch) {
        if (data - 0xCu != 0x08D74FD0u) {
            if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, scratch});
        }
    };
    if (mode == 0u) {
        call(rt, ctx, 0x08A08228u, {frame.at(0xCu)});
        const u32 source = word(rt, frame.at(0xCu));
        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA90C0u});
        call(rt, ctx, 0x08A08384u, {frame.at(0x10u), source});
        call(rt, ctx, 0x08A6D2D4u, {frame.at(0x14u), frame.at(0x10u)});
        if (out != frame.at(0x14u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x14u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
        release(word(rt, frame.at(0x10u)), frame.at(1u));
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    } else if (mode == 1u) {
        call(rt, ctx, 0x08A08228u, {frame.at(8u)});
        const u32 owner = word(rt, frame.at(8u));
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA90C0u});
        const u32 object = word(rt, args);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA90B8u});
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(4u), object});
        call(rt, ctx, 0x08A07468u, {owner, frame.at(4u)});
        release(word(rt, frame.at(4u)), frame.at(0u));
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    } else {
        ctx.gpr[2] = 1u;
    }
}

} // namespace shape_batch_21
} // namespace gt::game

#define SHAPE21(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_21::name, gt::ReturnKind::kind)
SHAPE21(0x08A09274u, func_08A09274, Word);
