// shape_batch_39: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_39 {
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

// Variadic wrapper: formats into a 0x100-byte buffer and passes it on.
void func_08AEAABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 format = ctx.gpr[5];
    GuestFrame frame(ctx, 0x130u);
    for (u32 reg = 6u; reg != 12u; ++reg) put(rt, frame.at(0x118u + (reg - 6u) * 4u), ctx.gpr[reg]);
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x118u)});
    call(rt, ctx, 0x08AEAA00u, {self, frame.at(0u)});
}

// Gets a value from virtual +8 (into a local) and virtual +0x20 (a float) and combines them.
void func_08AF4C6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    call_indirect(rt, ctx, word(rt, word(rt, self) + 8u), {frame.at(0u), self});
    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x20u), {self});
    ctx.fpr[12] = ctx.fpr[0];
    const GuestResult result = call_guest(rt, ctx, 0x08AF4918u, {frame.at(0u)}, {ctx.fpr[12]});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Value of the entry `index` when its kind byte is 4; anything else is fatal.
void func_08B7296C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    u32 first = self;
    if (index < 0x133) {
        first = rt.memory().load8(0x08D72BB4u + static_cast<u32>(index));
        const u32 entry = word(rt, self + static_cast<u32>(index) * 4u);
        if (first == 4u) {
            ctx.gpr[2] = word(rt, entry);
            return;
        }
        ctx.gpr[3] = entry;
    }
    gt::throw_call(frame, ctx, 0x08B77B04u, 0x08B729BCu, {first, static_cast<u32>(index), self});
}

// Variadic wrapper with a 0x400-byte buffer.
void func_08ADF614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 format = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x430u);
    for (u32 reg = 7u; reg != 12u; ++reg) put(rt, frame.at(0x41Cu + (reg - 7u) * 4u), ctx.gpr[reg]);
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x41Cu)});
    call(rt, ctx, 0x08ADF54Cu, {self, frame.at(0u), extra});
}

} // namespace shape_batch_39
} // namespace gt::game

#define SHAPE39(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_39::name, gt::ReturnKind::kind)
SHAPE39(0x08AEAABCu, func_08AEAABC, Word);
SHAPE39(0x08AF4C6Cu, func_08AF4C6C, Word);
SHAPE39(0x08B7296Cu, func_08B7296C, Word);
SHAPE39(0x08ADF614u, func_08ADF614, Word);
