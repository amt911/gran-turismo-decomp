// Pilots of the scripted-import tier (docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md): functions whose
// original reaches an import that blocks, so the synthetic gate can compare them only when the harness answers that import
// itself. Hand-written from `tools.disasm`, line by line.
//
// 0x08B10EF0 (no arguments): a one-shot table walk. When the flag byte at 0x08D47494 is already set the body is a tail jump to
// 0x08B2E064 (v0 = the flag). Otherwise the flag is set, 0x08B17924 runs, the list at the word 0x08D77350 (next at +0, value at +4)
// goes through 0x08B10E58(value), then the list at the word 0x08D47460 (next at +8, value at +0) through 0x08B10598(value). v0 is
// the last `lw` of the second walk (0 when it ran) or the `lui` constant 0x08D40000 when that list was empty.
//
// 0x08AEED10 (a0, a1, a2, a3, t0, t1, t2): under the semaphores at global +0x4F4 and +0x4F8 (each WaitSema(uid, 1, 0)) the seven
// arguments are stored at entry `ring + (index << 5)` of the 32-byte record ring (ring = word at +0x500, index = word at +0x508)
// with a zero closing word at +0x1C; the index becomes (index + 1) % length (length = word at +0x504; zero makes the original
// break 0, 7: a divide by zero), the counter at +0x510 is bumped, and SignalSema(+0x4F8, 1) then SignalSema(+0x4F0, 1) end it. v0 =
// the last call's result.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace scripted_pilots {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kOneShotFlag = 0x08D47494u;
constexpr u32 kFirstList = 0x08D77350u;
constexpr u32 kSecondList = 0x08D47460u;
constexpr u32 kHigh = 0x08D40000u;  // the `lui $v0, 0x7` constant

void func_08B10EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = rt.memory().load8(kOneShotFlag);
    if (flag != 0u) {
        ctx.gpr[2] = flag;
        ctx.gpr[3] = kHigh;
        tail_call(ctx, 0x08B2E064u, {});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    rt.memory().store8(kOneShotFlag, 1u);
    (void)call_full(rt, ctx, 0x08B17924u, {});
    ctx.gpr[2] = kHigh;
    for (u32 node = word(rt, kFirstList); node != 0u; node = word(rt, node)) {
        (void)call_full(rt, ctx, 0x08B10E58u, {word(rt, node + 4u)});
        ctx.gpr[2] = kHigh;
    }
    for (u32 node = word(rt, kSecondList); node != 0u;) {
        (void)call_full(rt, ctx, 0x08B10598u, {word(rt, node)});
        const u32 next = word(rt, node + 8u);
        ctx.gpr[2] = next;
        node = next;
    }
}

constexpr u32 kGlobal = 0x08D41AD0u;
constexpr u32 kDivideByZeroBreak = 0x08AEEDC0u;
constexpr u32 kBreakInstruction = 0x000001CDu;  // break 0, 7
constexpr u32 kWaitSema = 0x08C7AA20u;    // import stub: sceKernelWaitSema(uid, count, timeout)
constexpr u32 kSignalSema = 0x08C7AA08u;  // import stub: sceKernelSignalSema(uid, count)

void func_08AEED10(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument[7] = {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10]};
    GuestFrame frame(ctx, 0x30u);
    (void)call_full(rt, ctx, kWaitSema, {word(rt, kGlobal + 0x4F4u), 1u, 0u});
    (void)call_full(rt, ctx, kWaitSema, {word(rt, kGlobal + 0x4F8u), 1u, 0u});
    const u32 entry = word(rt, kGlobal + 0x500u) + (word(rt, kGlobal + 0x508u) << 5);
    for (unsigned i = 0u; i < 7u; ++i) put(rt, entry + 4u * i, argument[i]);
    put(rt, entry + 0x1Cu, 0u);
    const s32 next_index = static_cast<s32>(word(rt, kGlobal + 0x508u) + 1u);
    const s32 length = static_cast<s32>(word(rt, kGlobal + 0x504u));
    if (length == 0) {
        rt.unsupported(kDivideByZeroBreak, kBreakInstruction, "break 0, 7: divide by zero");
        return;
    }
    const u32 counter = word(rt, kGlobal + 0x510u) + 1u;
    const u32 sema = word(rt, kGlobal + 0x4F8u);
    put(rt, kGlobal + 0x510u, counter);
    const u32 wrapped = (next_index == INT32_MIN && length == -1) ? 0u : static_cast<u32>(next_index % length);
    put(rt, kGlobal + 0x508u, wrapped);
    (void)call_full(rt, ctx, kSignalSema, {sema, 1u});
    (void)call_full(rt, ctx, kSignalSema, {word(rt, kGlobal + 0x4F0u), 1u});
}

}  // namespace
}  // namespace scripted_pilots
}  // namespace gt::game

GT_DECOMP(0x08B10EF0u, gt::game::scripted_pilots::func_08B10EF0, gt::ReturnKind::Word);
GT_DECOMP(0x08AEED10u, gt::game::scripted_pilots::func_08AEED10, gt::ReturnKind::Word);
