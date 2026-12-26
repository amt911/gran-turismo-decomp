// shape_batch_16: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_16 {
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

// Releases the child object and resets the three queues and the bit set of the object.
void func_088B1A90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 child = word(rt, self + 0x330u);
    if (child != 0u) {
        const u32 table = word(rt, child);
        const u32 method = word(rt, table + 0x2Cu);
        ctx.gpr[2] = table;
        ctx.gpr[3] = method;
        call(rt, ctx, method, {child});
        put(rt, self + 0x330u, 0u);
    }
    call(rt, ctx, 0x088B40F8u, {self + 0x310u});
    const u32 count = word(rt, self + 0x2E0u);
    const u32 items = word(rt, self + 0x2DCu);
    put(rt, frame.at(0x4u), 0x088B4638u);
    put(rt, frame.at(0x8u), 0u);
    ctx.gpr[2] = 0x088B4638u;
    call(rt, ctx, 0x08BB0D40u, {items, items + (count << 10u), frame.at(0x4u)});
    const u32 low = ctx.gpr[2];
    const u32 high = ctx.gpr[3];
    const u32 pointerCount = word(rt, self + 0x2E8u);
    const u32 pointers = word(rt, self + 0x2E4u);
    put(rt, frame.at(0xCu), low);
    put(rt, frame.at(0x10u), high);
    put(rt, frame.at(0x20u), low);
    put(rt, frame.at(0x24u), high);
    put(rt, frame.at(0x0u), 0u);
    call(rt, ctx, 0x08BB0C78u, {pointers, pointers + (pointerCount << 2u), frame.at(0x0u)});
    const u32 bits = word(rt, self + 0x2F4u);
    const u32 first = word(rt, self + 0x2E4u);
    const u32 map = word(rt, self + 0x2F0u);
    put(rt, self + 0x2ECu, first);
    ctx.gpr[2] = first;
    call(rt, ctx, 0x08B36018u, {map, 0u, ((bits + 0x1Fu) >> 5u) << 2u});
    rt.memory().store8(self + 0x328u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
}

} // namespace shape_batch_16
} // namespace gt::game

#define SHAPE16(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_16::name, gt::ReturnKind::kind)

SHAPE16(0x088B1A90u, func_088B1A90, Word);
