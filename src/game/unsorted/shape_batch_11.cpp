// shape_batch_11: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_11 {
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

// Virtual 64-bit result of the object at +0xB0, plus the 64-bit value at +0x920.
void func_08B400F0(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0xB0u);
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;  // a callee that leaves v1 alone returns it
    const u32 low = call(rt, ctx, word(rt, table + 0x1Cu), {object});
    const u32 high = ctx.gpr[3];
    const u32 add_low = word(rt, self + 0x920u);
    const u32 add_high = word(rt, self + 0x924u);
    const u32 sum = low + add_low;
    ctx.gpr[2] = sum;
    ctx.gpr[3] = high + add_high + (sum < low ? 1u : 0u);
}

// A float polynomial of f12..f19 and the float on the stack.
void func_08B513B0(Runtime &rt, AllegrexContext &ctx) {
    const float a = ctx.fpr[12];
    const float b = ctx.fpr[13];
    const float c = ctx.fpr[14];
    const float d = ctx.fpr[15];
    const float e = ctx.fpr[16];
    const float f = ctx.fpr[17];
    const float g = ctx.fpr[18];
    const float h = ctx.fpr[19];
    const float stacked = float_at(rt, ctx.gpr[29]);
    float sum = psp_mul(psp_mul(-c, e), g);
    sum = sum + psp_mul(g, psp_mul(b, f));
    sum = sum + psp_mul(psp_mul(c, d), h);
    sum = sum - psp_mul(h, psp_mul(f, a));
    sum = sum - psp_mul(psp_mul(b, d), stacked);
    ctx.fpr[0] = sum + psp_mul(stacked, psp_mul(e, a));
}

// Builds, once, the table of 14 pairs from the (index, a, b) triples.
void func_08B4956C(Runtime &rt, AllegrexContext &ctx) {
    if (rt.memory().load8(0x08D69598u) != 0u) return;
    u32 triple = 0x08C9550Cu;
    for (u32 i = 0u; i != 14u; ++i, triple += 0xCu) {
        const u32 index = word(rt, triple);
        const u32 first = word(rt, triple + 4u);
        const u32 second = word(rt, triple + 8u);
        const u32 pair = index * 8u + 0x08D69528u;
        put(rt, pair + 4u, second);
        put(rt, pair, first);
    }
    rt.memory().store8(0x08D69598u, 1u);
}

} // namespace shape_batch_11
} // namespace gt::game

#define SHAPE11(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_11::name, gt::ReturnKind::kind)

SHAPE11(0x08B400F0u, func_08B400F0, DoubleWord);
SHAPE11(0x08B513B0u, func_08B513B0, Float);
SHAPE11(0x08B4956Cu, func_08B4956C, Void);
