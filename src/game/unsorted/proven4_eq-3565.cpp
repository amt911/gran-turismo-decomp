// Main-session batch 3565: functions no route reaches, structured C from tools.disasm, to be verified by
// formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3565_p4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using s32 = std::int32_t;

// A `jal` / `jalr` through a register other than v0: v0 / v1 / f0 back as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// Four member calls, then the float counter at +0x90 goes up by one.

// Asks the object held at a1+8 (virtual +0x20, argument a2) for a child and forwards to the child's virtual
// +0x20 with a3; no child gives 0.0f.
void func_088F1110(Runtime &rt, AllegrexContext &ctx) {
    const u32 saved_s0 = ctx.gpr[16];
    const u32 extra = ctx.gpr[7];
    u32 child = 0u;
    u32 child_table = 0u;
    u32 method = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = extra;
        const u32 holder = word(rt, ctx.gpr[5] + 8u);
        const u32 table = word(rt, holder);
        const u32 query = word(rt, table + 0x20u);
        ctx.gpr[3] = table;
        child = call_indirect(rt, ctx, query, {holder, ctx.gpr[6]});
        if (child != 0u) {
            child_table = word(rt, child);
            method = word(rt, child_table + 0x20u);
        }
        ctx.gpr[16] = saved_s0;
    }
    if (child != 0u) {
        ctx.gpr[2] = child_table;
        ctx.gpr[3] = method;
        ctx.gpr[25] = method;
        tail_call(ctx, method, {child, extra});
        return;
    }
    ctx.fpr[0] = 0.0f;
}

// 64-bit product of three words filled by func_08B3433C (+8, +0xC, +4 of its record); -1 when it fails.

// Looks up func_088FE518(self+0x14) and hands record a1 (760 bytes each, table at +0xC0) to func_088E9054.

// Sum of the three floats at +0xC of the item the virtual +0x1D0 returns; with the flag at +0x8C set the index
// counts from the end (virtual +0x1C8 gives the count).

// Builds a stack buffer of (word at 0x08D4069C) words, fills it (func_08ADE2B4) and passes it on under the
// pair func_08AEB808 / func_08AEB82C.

// Constructor: base, vtable 0x08CCD190, defaults, member at +0x188; then rounds the two floats at 0x08CDE760
// toward zero into the object pointed to by 0x08CF68E8.

// Runs the static constructor list (cursor at 0x08CDC504) once, registers 0x08C7C430 with func_08B76A84 and
// sets the done flag at 0x08CE1400.

} // namespace
} // namespace new_batch_main_3565_p4
} // namespace gt::game

#define NEW3565(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3565_p4::name, gt::ReturnKind::kind)
NEW3565(0x088F1110u, func_088F1110, Float);
