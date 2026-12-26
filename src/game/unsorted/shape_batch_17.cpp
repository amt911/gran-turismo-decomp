// shape_batch_17: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_17 {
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

[[maybe_unused]] u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
[[maybe_unused]] s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
[[maybe_unused]] s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// Spreads a 16-word block into registers and stack slots for the sixteen-element constructor.
void func_08B50C8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    gt::GuestFrame frame(ctx, 0x50u);
    const u32 sp = frame.at(0u);
    float values[16];
    for (u32 i = 0u; i < 16u; ++i) values[i] = float_at(rt, source + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put(rt, sp + i * 4u, self + 0x20u + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put_float(rt, sp + 0x20u + i * 4u, values[8u + i]);
    for (u32 i = 0u; i < 8u; ++i) ctx.fpr[i] = values[8u + i];
    ctx.gpr[2] = self + 0x20u;  // v0 and v1 go into the call as the address registers they were
    ctx.gpr[3] = self + 0x24u;
    const GuestResult result = call_guest(
        rt, ctx, 0x08B50EFCu,
        {self, self + 4u, self + 8u, self + 0xCu, self + 0x10u, self + 0x14u, self + 0x18u, self + 0x1Cu},
        {values[0], values[1], values[2], values[3], values[4], values[5], values[6], values[7]});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Updates the fade of an effect and answers whether it has finished.
void func_08835218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x20u);
    if ((word(rt, self + 0x60u) & 0x40000u) == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 source = word(rt, self + 0x7Cu);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9B580u});
    const u32 channel = call(rt, ctx, 0x088294D0u, {source});
    const u32 mode = byte_at(rt, self + 0x81u);
    const float time = float_at(rt, self + 0x84u);
    const GuestResult set = call_guest(rt, ctx, 0x0885F068u, {channel, mode}, {time});
    ctx.gpr[2] = set.v0;
    ctx.gpr[3] = set.v1;
    const GuestResult progress = call_guest(rt, ctx, 0x0885F07Cu, {channel}, {});
    ctx.gpr[2] = progress.v0;
    ctx.gpr[3] = progress.v1;
    const u32 target = word(rt, self + 0x78u);
    const float remaining = 1.0f - progress.f0;
    if (target != 0u) {
        const GuestResult applied = call_guest(rt, ctx, 0x08967538u, {target}, {remaining});
        ctx.gpr[2] = applied.v0;
        ctx.gpr[3] = applied.v1;
    }
    u32 done = 0u;
    if (byte_at(rt, self + 0x80u) == 0u) {
        if (byte_at(rt, self + 0x81u) != 0u)
            done = remaining <= 0.0f ? 1u : 0u;
        else
            done = 1.0f <= remaining ? 1u : 0u;
    }
    ctx.gpr[2] = done;
}

} // namespace shape_batch_17
} // namespace gt::game

#define SHAPE17(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_17::name, gt::ReturnKind::kind)

SHAPE17(0x08B50C8Cu, func_08B50C8C, Word);
SHAPE17(0x08835218u, func_08835218, Word);
