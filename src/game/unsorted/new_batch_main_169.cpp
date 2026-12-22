// New batch, main session 169: 29 two- and three-instruction functions the recompiler emitted, written by hand as
// structured C from `tools/disasm`. They are the thin entry points of a class hierarchy: each ends in a `j` (a tail
// call) and builds its arguments in the instruction(s) before it, and the delay slot of that `j` runs *before* the
// target (it is executed by the branch, so the load or `addiu` in it is the argument the target sees).
//
// Every body here leaves v0 exactly as the original does: nothing in these functions writes v0, so the value the
// target returns (or, for a target that never writes v0, the value these functions were called with) is what the
// caller sees. No `jr $ra` body is among them, and none touches a callee-saved register or opens a frame, so neither
// appears in the C.
//
// Two addresses of the task's list are NOT written:
//   * 0x08BB1534 is `j 0x08BB1534; nop` (a jump to itself). A differential case could only hang; nothing meaningful
//     can be decompiled into it. It stays recompiled and unregistered.
//   * 0x08B35530 is `break 0; jr $ra; nop`, a trap stub with no instruction that computes anything and no trap
//     helper in the host layer to reproduce the break. Left out rather than guessed.
//
// Input shapes for the synthetic generator (host/synth_case.cpp, the functions whose own body dereferences an
// argument register) are in /tmp/claude-1000/shapes_main169.txt, one line per address, with the asm evidence for
// each field written next to it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_169 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// `j target; nop`: continue in the target with every argument register exactly as it came in.
void forward_all(Runtime &, AllegrexContext &ctx, u32 target) { tail_call(ctx, target, {}); }

// `j target; lw a0, offset(a0)`: the member at `offset` of the object replaces a0 (the load is the delay slot, so it
// happens before the target runs); a1-a3 and t0-t3 are untouched.
void forward_member(Runtime &rt, AllegrexContext &ctx, u32 target, u32 offset) {
    tail_call(ctx, target, {word(rt, ctx.gpr[4] + offset)});
}

// `j target; addiu a0, a0, addend`: a0 becomes the sub-object at `this + addend`, no load.
void forward_this_plus(Runtime &, AllegrexContext &ctx, u32 target, u32 addend) {
    tail_call(ctx, target, {ctx.gpr[4] + addend});
}

// `j target; addiu a0, zero, value`.
void forward_first_constant(Runtime &, AllegrexContext &ctx, u32 target, u32 value) {
    tail_call(ctx, target, {value});
}

// `j target; addiu a2, zero, value` (a0-a1 as they came in).
void forward_third_constant(Runtime &, AllegrexContext &ctx, u32 target, u32 value) {
    tail_call(ctx, target, {ctx.gpr[4], ctx.gpr[5], value});
}

// --- the two-instruction forwarders ---

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw a0, 0x4(a0)
// 0x0885F428: j 0x0885F3FC; lw a0, 0x0(a0)
// 0x08891560: j 0x088910E4; lw a0, 0x0(a0)
// 0x088A3710: j 0x088A5E5C; addiu a0, a0, 0x8
// 0x089F0AF4: j 0x08B0B8CC; addiu a0, a0, 0xC
// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 0x5
// 0x08ACC0EC: j 0x08ACBC10; lw a0, 0x0(a0)
// 0x08ACC6B4: j 0x08ACC640; lw a0, 0x0(a0)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw a0, 0x0(a0)
// 0x08B2E2B8: j 0x08C7A988; nop  (0x08C7A988 is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's a0 unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu a0, zero, 0x1
// 0x08B3027C: j 0x08B301C4; nop
// 0x08B35444: j 0x08C7A928; nop  (0x08C7A928 is a `.sceStub.text` entry: SysMemUserForUser import 0xF919F628;
// a0-a3 go to the host HLE implementation unchanged)
// 0x08BBFF7C: j 0x08BBFE68; addiu a0, a0, 0x98
// 0x08C501D8: j 0x08C50034; nop

// --- the three-instruction forwarders ---

// 0x0885E83C (a0 = holder): v0 = *a0 — at the `j` v0 is the outer object, which is also what the original leaves in
// v0 for a target that never writes it — and *(v0 + 0x5AC) becomes a0 of 0x088D80D4 (the load is the delay slot).

// 0x0886A020: a0 = *(a0 + 4) + 0x4238; j 0x0886B9A4 (the add is the delay slot, applied to the loaded member).
void func_0886A020(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B9A4u, {word(rt, ctx.gpr[4] + 4u) + 0x4238u});
}

// 0x08892468: a0 = *a0, t2 = 1; j 0x088921E0 — a0-a3 and t0-t1 pass through, t2 is the only other change.

// 0x089B17AC: a2 = a0 + 0x18, a1 = a0 + 0x30; j 0x089B14F0 (a2 first, a1 in the delay slot; a0 unchanged).

// 0x08ABFA0C: a1 = a0, a0 = *(a0 + 0xC); j 0x08B1FA64 (a1 is the original object, a0 the member at +0xC).
void func_08ABFA0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    tail_call(ctx, 0x08B1FA64u, {word(rt, self + 0xCu), self});
}
// func_08ABFA0C with other constants:
void func_08ACE6D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    tail_call(ctx, 0x08ACE5CCu, {word(rt, self + 0xACu), self});
}
// func_08ABFA0C with other constants:
void func_08ACD7E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    tail_call(ctx, 0x08ACD5D4u, {word(rt, self + 0xB0u), self});
}
void func_08ACDBF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    tail_call(ctx, 0x08ACD920u, {word(rt, self + 0xACu), self});
}
void func_08AD3FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    tail_call(ctx, 0x08ABEA40u, {word(rt, self + 0x14u), self});
}

// 0x08ABFE64: a1 = a0, a0 = *(a0 + 0xC); j 0x08ABFDD0.
void func_08ABFE64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    tail_call(ctx, 0x08ABFDD0u, {word(rt, self + 0xCu), self});
}

// 0x08AC0B5C: lui a0, 0x2; j 0x08B0E234; addiu a0, a0, 0x3680 -> a0 = 0x08CFFB80 (the relocated global), nothing
// else changes.

// 0x08AD0830: lui a0, 0x9; j 0x08B3252C; addiu a0, a0, -0x3390 -> a0 = 0x08D69170.

// 0x08B0DF0C: a1 = a0, a0 = *(a0 + 0x38); j 0x08B10C74.

// 0x08B2E224: a0 = *a0; j 0x08C7A9D8; a1 = 0 — 0x08C7A9D8 is a `.sceStub.text` entry (host HLE import).

// 0x08C75504 (a2 = holder): a2 = *a2, a3 = *(a2 - 0xC); j 0x08C752BC — a0-a1 pass through, a2 is the unwrapped
// object and a3 the word before it (the load is the delay slot).

} // namespace
} // namespace new_batch_main_169
} // namespace gt::game

#define NEW_MAIN169(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_169::name, gt::ReturnKind::kind)
NEW_MAIN169(0x0886A020u, func_0886A020, Word);
NEW_MAIN169(0x08ABFA0Cu, func_08ABFA0C, Word);
NEW_MAIN169(0x08ACE6D4u, func_08ACE6D4, Word);
NEW_MAIN169(0x08ACD7E8u, func_08ACD7E8, Word);
NEW_MAIN169(0x08ACDBF4u, func_08ACDBF4, Word);
NEW_MAIN169(0x08AD3FF8u, func_08AD3FF8, Word);
NEW_MAIN169(0x08ABFE64u, func_08ABFE64, Word);
