// ---- from main-session batch 169 (draft 972bf2ad35dedc9f010cd51c1a7deb9abcab3fc7) ----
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
void func_088057A0(Runtime &rt, AllegrexContext &ctx) { forward_all(rt, ctx, 0x08A4D37Cu); }
// 0x0885C0D4: j 0x08864A74; lw a0, 0x4(a0)
void func_0885C0D4(Runtime &rt, AllegrexContext &ctx) { forward_member(rt, ctx, 0x08864A74u, 0x4u); }
// 0x0885F428: j 0x0885F3FC; lw a0, 0x0(a0)
// 0x08891560: j 0x088910E4; lw a0, 0x0(a0)
// 0x088A3710: j 0x088A5E5C; addiu a0, a0, 0x8
void func_088A3710(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A5E5Cu, 0x8u); }
// func_088A3710 with other constants:
void func_0889DD54(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08899E44u, 0x28u); }
void func_0889DD74(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08913524u, 0x30u); }
void func_0889DD94(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0889DB3Cu, 0x4u); }
// func_0889DD94 with other constants:
void func_0888EB6C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0888FC14u, 0x8u); }
// func_0888EB6C with other constants:
void func_0889DDE0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0889DD74u, 0x4u); }
void func_08A61778(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A75F54u, 0x8u); }
void func_08B87E9C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8DA0u, 0x84u); }
void func_08B87EA4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8BB4u, 0x84u); }
void func_08B87EAC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8EDCu, 0x84u); }
void func_08B87EB4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8E5Cu, 0x84u); }
void func_08B87F88(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8DA0u, 0xE8u); }
void func_08B87F90(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8BB4u, 0xE8u); }
void func_08B87FA0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8E5Cu, 0xE8u); }
void func_08B884FC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880A048u, 0xFFFFFFC8u); }
void func_08B88504(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880A0B4u, 0xFFFFFFC8u); }
void func_08B885A0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880A8C0u, 0xFFFFFFC8u); }
void func_08B885A8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880A8DCu, 0xFFFFFFC8u); }
void func_08B88A48(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880AEC4u, 0xFFFFFFC8u); }
void func_08B88A50(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880AF30u, 0xFFFFFFC8u); }
void func_08B88EF0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880BDC8u, 0xFFFFFFC8u); }
void func_08B88EF8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880BE34u, 0xFFFFFFC8u); }
void func_08B89164(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880D9F8u, 0xFFFFFFC8u); }
void func_08B896D4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880F5C8u, 0xFFFFFFC8u); }
void func_08B896DC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880F634u, 0xFFFFFFC8u); }
void func_08BA469C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0887ED48u, 0xFFFFFF90u); }
void func_08BA47B8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0887F458u, 0xFFFFFF90u); }
void func_08BA4828(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0887F704u, 0xFFFFFF90u); }
void func_08BA4A50(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0887FBE0u, 0xFFFFFF90u); }
void func_08BADE6C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A34BCu, 0xFFFFFFFCu); }
void func_08BADE74(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A3544u, 0xFFFFFFFCu); }
void func_08BAE394(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A7F1Cu, 0xFFFFFFFCu); }
void func_08BB80EC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088C4F3Cu, 0xFFFFFFF8u); }
void func_08BBC064(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088FBBB0u, 0xFFFFFFF4u); }
void func_08BE4DFC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8DA0u, 0x78u); }
void func_08BE4E0C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8EDCu, 0x78u); }
void func_08BE4E14(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8E5Cu, 0x78u); }
void func_08BE535C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8DA0u, 0x64u); }
void func_08BE5364(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8BB4u, 0x64u); }
void func_08BE536C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8EDCu, 0x64u); }
void func_08BE5374(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8E5Cu, 0x64u); }
void func_08BE8E04(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08965DA0u, 0xFFFFFFC8u); }
void func_08BE9F70(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0896BB6Cu, 0xFFFFFFC8u); }
void func_08BEC8C4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08974310u, 0xFFFFFFC8u); }
void func_08BECC44(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08974E28u, 0xFFFFFFC8u); }
void func_08BECC4C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08974E9Cu, 0xFFFFFFC8u); }
void func_08BEDC58(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08976B80u, 0xFFFFFFC8u); }
void func_08BEDC60(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08976B9Cu, 0xFFFFFFC8u); }
void func_08BEDC68(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089770A4u, 0xFFFFFFC8u); }
void func_08BEDC70(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089770C0u, 0xFFFFFFC8u); }
void func_08BEEA58(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0897E4F0u, 0xFFFFFFC8u); }
void func_08BEEA7C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0897E52Cu, 0xFFFFFFC8u); }
void func_08BEEEC8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0897EA6Cu, 0xFFFFFFC8u); }
void func_08BEF028(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0898325Cu, 0xFFFFFFC8u); }
void func_08BEFCF8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08988FBCu, 0xFFFFFFC8u); }
void func_08BEFD00(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08988FF8u, 0xFFFFFFC8u); }
void func_08BF0628(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089899ECu, 0xFFFFFFC8u); }
void func_08BF0874(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0898D6D8u, 0xFFFFFFC8u); }
void func_08BF0898(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0898DA18u, 0xFFFFFFC8u); }
void func_08BF08A0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0898DA54u, 0xFFFFFFC8u); }
void func_08BF0930(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08990720u, 0xFFFFFFC8u); }
void func_08BF0938(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089912E8u, 0xFFFFFFC8u); }
void func_08BF0940(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899218Cu, 0xFFFFFFC8u); }
void func_08BF0948(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089921A8u, 0xFFFFFFC8u); }
void func_08BF0950(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899315Cu, 0xFFFFFFC8u); }
void func_08BF097C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08993278u, 0xFFFFFFC8u); }
void func_08BF09A0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08993F1Cu, 0xFFFFFFC8u); }
void func_08BF09A8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08993F6Cu, 0xFFFFFFC8u); }
void func_08BF0A38(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08994DC4u, 0xFFFFFFC8u); }
void func_08BF0A40(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08994E10u, 0xFFFFFFC8u); }
void func_08BF0A64(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089950FCu, 0xFFFFFFC8u); }
void func_08BF0A88(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08995730u, 0xFFFFFFC8u); }
void func_08BF0A90(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899574Cu, 0xFFFFFFC8u); }
void func_08BF0BCC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08995EA0u, 0xFFFFFFC8u); }
void func_08BF1A5C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08997A4Cu, 0xFFFFFFC8u); }
void func_08BF1A64(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08997B2Cu, 0xFFFFFFC8u); }
void func_08BF3374(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899A490u, 0xFFFFFFC8u); }
void func_08BF337C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899A4E0u, 0xFFFFFFC8u); }
void func_08BF35A0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899AFE8u, 0xFFFFFFC8u); }
void func_08BF35A8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899B004u, 0xFFFFFFC8u); }
void func_08BF40B8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899D5D4u, 0xFFFFFFC8u); }
void func_08BF43A0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899E2A8u, 0xFFFFFFC8u); }
void func_08BF43A8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899E304u, 0xFFFFFFC8u); }
void func_08BF4A08(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A1180u, 0xFFFFFFC8u); }
void func_08BF4A10(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A1214u, 0xFFFFFFC8u); }
void func_08BF598C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A2A00u, 0xFFFFFFC8u); }
void func_08BF5994(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A2A1Cu, 0xFFFFFFC8u); }
void func_08BF5AB8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A2BACu, 0xFFFFFFC8u); }
void func_08BF7A30(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A5868u, 0xFFFFFFC8u); }
void func_08BF7A38(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A5AB0u, 0xFFFFFFC8u); }
void func_08BFD200(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B3448u, 0xFFFFFFC8u); }
void func_08BFD300(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B3ED8u, 0xFFFFFFC8u); }
void func_08BFD308(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B3F78u, 0xFFFFFFC8u); }
void func_08BFD540(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B4D94u, 0xFFFFFFC8u); }
void func_08BFD548(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B4DD8u, 0xFFFFFFC8u); }
void func_08BFDECC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B56B0u, 0xFFFFFFC8u); }
void func_08BFE1D0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B7178u, 0xFFFFFFC8u); }
void func_08BFE1D8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B71CCu, 0xFFFFFFC8u); }
void func_08BFE5C0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B9370u, 0xFFFFFFC8u); }
void func_08BFE5E4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B994Cu, 0xFFFFFFC8u); }
void func_08BFE6D8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089BA54Cu, 0xFFFFFFC8u); }
void func_08BFEE28(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089BBBB0u, 0xFFFFFFC8u); }
void func_08BFFAF4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089BE8C0u, 0xFFFFFFC8u); }
void func_08BFFC00(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089BFDA0u, 0xFFFFFFC8u); }
void func_08BFFC08(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089BFDF4u, 0xFFFFFFC8u); }
void func_08BFFDDC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089C1778u, 0xFFFFFFC8u); }
void func_08C02258(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089CB164u, 0xFFFFFFC8u); }
void func_08C02260(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089CB2B4u, 0xFFFFFFC8u); }
void func_08C0241C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089CCA5Cu, 0xFFFFFFC8u); }
void func_08C035AC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089D03DCu, 0xFFFFFFC8u); }
void func_08C035B4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089D04F4u, 0xFFFFFFC8u); }
void func_08C04F54(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089D8C20u, 0xFFFFFFC8u); }
void func_08C04F5C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089D8CB0u, 0xFFFFFFC8u); }
void func_08C070EC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089DBB68u, 0xFFFFFFC8u); }
void func_08C070F4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089DBCE8u, 0xFFFFFFC8u); }
void func_08C08F6C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089E2548u, 0xFFFFFFC8u); }
void func_08C08F74(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089E2660u, 0xFFFFFFC8u); }
void func_08C0968C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089E5084u, 0xFFFFFFC8u); }
void func_08C09954(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089E68F8u, 0xFFFFFFC8u); }
void func_08C0995C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089E69F4u, 0xFFFFFFC8u); }
void func_08C0AA00(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089ED370u, 0xFFFFFFC8u); }
void func_08C0AA08(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089ED38Cu, 0xFFFFFFC8u); }
void func_08C0AA10(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089ED894u, 0xFFFFFFC8u); }
void func_08C0AA18(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089ED8B0u, 0xFFFFFFC8u); }
void func_08C0AABC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089EDBFCu, 0xFFFFFFC8u); }
void func_08C0B360(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089EF8A8u, 0xFFFFFFC8u); }
void func_08C0B368(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089EF980u, 0xFFFFFFC8u); }
void func_08C0B444(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F17B0u, 0xFFFFFFC8u); }
void func_08C0B468(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F3F30u, 0xFFFFFFC8u); }
void func_08C0B470(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F4140u, 0xFFFFFFC8u); }
void func_08C0C328(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F78CCu, 0xFFFFFFC8u); }
void func_08C0C640(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F85E0u, 0xFFFFFFC8u); }
void func_08C0C648(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F8674u, 0xFFFFFFC8u); }
void func_08C0EC9C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FC76Cu, 0xFFFFFFC8u); }
void func_08C0ECA4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FC788u, 0xFFFFFFC8u); }
void func_08C0ECEC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FCFB8u, 0xFFFFFFC8u); }
void func_08C0ECF4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FD040u, 0xFFFFFFC8u); }
void func_08C0EE98(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FE9ACu, 0xFFFFFFC8u); }
void func_08C0EEA0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FE9C8u, 0xFFFFFFC8u); }
void func_08C0F07C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FFDE4u, 0xFFFFFFC8u); }
void func_08C0FDA0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0284Cu, 0xFFFFFFC8u); }
void func_08C0FDA8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A028F4u, 0xFFFFFFC8u); }
void func_08C100F0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A03944u, 0xFFFFFFC8u); }
void func_08C10990(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A04C3Cu, 0xFFFFFFC8u); }
void func_08C10C80(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A057F0u, 0xFFFFFFC8u); }
void func_08C10C88(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A05884u, 0xFFFFFFC8u); }
void func_08C12AE8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A08934u, 0xFFFFFFC8u); }
void func_08C12AF0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A08A38u, 0xFFFFFFC8u); }
void func_08C14730(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0D090u, 0xFFFFFFC8u); }
void func_08C14754(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0DD5Cu, 0xFFFFFFC8u); }
void func_08C1475C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0DD78u, 0xFFFFFFC8u); }
void func_08C14A34(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A10268u, 0xFFFFFFC8u); }
void func_08C14A3C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A102D8u, 0xFFFFFFC8u); }
void func_08C4C8E8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B120E0u, 0xFFFFFF60u); }
void func_08C4C910(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B1213Cu, 0xFFFFFF60u); }
void func_08C4CAC4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B13358u, 0xFFFFFF60u); }
void func_08C4CAD4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B14708u, 0xFFFFFF60u); }
void func_08891184(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08890068u, 0x8u); }
void func_088B450C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088C4A08u, 0x4u); }
void func_08916AB0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0890AFC0u, 0x4u); }
void func_08937090(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B7BB6Cu, 0xCu); }
void func_08A06ED0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FB168u, 0x10Cu); }
void func_08A3ED74(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B21590u, 0x14u); }
void func_08A70B74(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B855E0u, 0x18u); }
void func_08AD066C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B7BB6Cu, 0x11u); }
void func_08AD0674(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B7BB6Cu, 0x211u); }
void func_0889DD9C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0889DBACu, 0x4u); }
void func_0889DDD0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0889DD54u, 0x4u); }
void func_0889DDD8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0889DD5Cu, 0x4u); }
void func_0889DE10(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0889DDE8u, 0x4u); }
void func_088A3FE0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A595Cu, 0x8u); }
void func_088A3FE8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A5968u, 0x8u); }
void func_089B358C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B487B8u, 0x120u); }
void func_08A616DC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A75F54u, 0x8u); }
void func_08A617BC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A75F54u, 0x8u); }
void func_08AFA574(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B52AF8u, 0x2Cu); }
void func_08AFA588(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08AFA3E8u, 0x2Cu); }
void func_08AFA788(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B52C8Cu, 0x2Cu); }
void func_08AFA7D8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B52D40u, 0x2Cu); }
void func_08AFA7E0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B52D48u, 0x2Cu); }
void func_08AFA9F0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08AFA3E8u, 0x2Cu); }
void func_08B402D4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B344E0u, 0x12Cu); }
void func_08B402DC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B3457Cu, 0x12Cu); }
void func_08B464D0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B344E0u, 0x48u); }
void func_08B464D8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B3457Cu, 0x48u); }
void func_08B87EBC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8C18u, 0x84u); }
void func_08B87F98(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8EDCu, 0xE8u); }
void func_08B87FA8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8C18u, 0xE8u); }
void func_08B8916C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0880DA14u, 0xFFFFFFC8u); }
void func_08B90D88(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088668F0u, 0xFFFFFF9Cu); }
void func_08B90D90(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088668F8u, 0xFFFFFF9Cu); }
void func_08B90D98(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08866900u, 0xFFFFFF9Cu); }
void func_08B96E4C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08872150u, 0xFFFFFFF4u); }
void func_08B971EC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088733F4u, 0xFFFFFFF4u); }
void func_08BA8D80(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088884E8u, 0xFFFFFFF8u); }
void func_08BA8D88(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088884F0u, 0xFFFFFFF8u); }
void func_08BAA16C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088899CCu, 0xFFFFFFF8u); }
void func_08BAD940(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0889FDB4u, 0xFFFFFFFCu); }
void func_08BAD948(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0889FDC4u, 0xFFFFFFFCu); }
void func_08BADD8C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A1538u, 0xFFFFFFFCu); }
void func_08BAE38C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A7CE8u, 0xFFFFFFFCu); }
void func_08BAE544(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A9B30u, 0xFFFFFFFCu); }
void func_08BAE54C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088A9B3Cu, 0xFFFFFFFCu); }
void func_08BB0C50(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088B1930u, 0xFFFFFFFCu); }
void func_08BB153C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088B230Cu, 0xFFFFFFFCu); }
void func_08BB15DC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088B32FCu, 0xFFFFFFFCu); }
void func_08BB80DC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088C4EB0u, 0xFFFFFFFCu); }
void func_08BB80E4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088C4EB8u, 0xFFFFFFFCu); }
void func_08BB80F4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088C4F94u, 0xFFFFFFF4u); }
void func_08BB80FC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088C4F9Cu, 0xFFFFFFF4u); }
void func_08BB8104(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088C4FFCu, 0xFFFFFFF4u); }
void func_08BBC05C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088FBADCu, 0xFFFFFFF8u); }
void func_08BBD9CC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x088FC214u, 0xFFFFFFF4u); }
void func_08BD2AB4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089000F4u, 0xFFFFFFFCu); }
void func_08BD2ABC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089000FCu, 0xFFFFFFFCu); }
void func_08BD2AC4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0890013Cu, 0xFFFFFFF8u); }
void func_08BD2B04(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08900158u, 0xFFFFFFF8u); }
void func_08BD2B0C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089002E8u, 0xFFFFFFFCu); }
void func_08BDD738(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08929610u, 0xFFFFFFFCu); }
void func_08BDD740(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08929618u, 0xFFFFFFFCu); }
void func_08BE4E04(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8BB4u, 0x78u); }
void func_08BE4E1C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8C18u, 0x78u); }
void func_08BE537C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B8C18u, 0x64u); }
void func_08BE9C88(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0896BA38u, 0xFFFFFFC8u); }
void func_08BE9F68(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0896BABCu, 0xFFFFFFC8u); }
void func_08BECEA4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08975270u, 0xFFFFFFC8u); }
void func_08BEF020(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0897FC48u, 0xFFFFFFC8u); }
void func_08BF06B0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0898AA8Cu, 0xFFFFFFC8u); }
void func_08BF0928(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0898FF88u, 0xFFFFFFC8u); }
void func_08BF0958(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089931C0u, 0xFFFFFFC8u); }
void func_08BF0A30(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089941F0u, 0xFFFFFFC8u); }
void func_08BF0B18(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089959D4u, 0xFFFFFFC8u); }
void func_08BF1A54(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089978C8u, 0xFFFFFFC8u); }
void func_08BF3350(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08999708u, 0xFFFFFFC8u); }
void func_08BF3404(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899A794u, 0xFFFFFFC8u); }
void func_08BF3488(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899AA2Cu, 0xFFFFFFC8u); }
void func_08BF3840(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899B180u, 0xFFFFFFC8u); }
void func_08BF4398(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x0899E1A8u, 0xFFFFFFC8u); }
void func_08BF46A4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A0738u, 0xFFFFFFC8u); }
void func_08BF4C68(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A1628u, 0xFFFFFFC8u); }
void func_08BF6590(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B855E0u, 0x128u); }
void func_08BF6E40(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089A4C18u, 0xFFFFFFC8u); }
void func_08BFD2F8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B3A18u, 0xFFFFFFC8u); }
void func_08BFDEC4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B5694u, 0xFFFFFFC8u); }
void func_08BFDEF8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B5994u, 0xFFFFFFC8u); }
void func_08BFE59C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B72F4u, 0xFFFFFFC8u); }
void func_08BFE5EC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B9990u, 0xFFFFFFC8u); }
void func_08BFE674(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089B9C7Cu, 0xFFFFFFC8u); }
void func_08BFEE20(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089BBB3Cu, 0xFFFFFFC8u); }
void func_08BFF6A4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089BCC58u, 0xFFFFFFC8u); }
void func_08BFFAEC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089BE884u, 0xFFFFFFC8u); }
void func_08BFFD64(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089C063Cu, 0xFFFFFFC8u); }
void func_08C007D4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089C2CA8u, 0xFFFFFFC8u); }
void func_08C01DB8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089CA724u, 0xFFFFFFC8u); }
void func_08C02250(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089CB0C0u, 0xFFFFFFC8u); }
void func_08C0260C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B855E0u, 0x150u); }
void func_08C035A4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089D0358u, 0xFFFFFFC8u); }
void func_08C04598(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089D83B8u, 0xFFFFFFC8u); }
void func_08C046E0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B855E0u, 0x78u); }
void func_08C04FE4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089D8EB8u, 0xFFFFFFC8u); }
void func_08C06454(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089DA950u, 0xFFFFFFC8u); }
void func_08C070E4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089DB74Cu, 0xFFFFFFC8u); }
void func_08C08004(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089DFA40u, 0xFFFFFFC8u); }
void func_08C0921C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089E2EE4u, 0xFFFFFFC8u); }
void func_08C0994C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089E6758u, 0xFFFFFFC8u); }
void func_08C0B358(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089EF1F4u, 0xFFFFFFC8u); }
void func_08C0B4F8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F4640u, 0xFFFFFFC8u); }
void func_08C0B57C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F6300u, 0xFFFFFFC8u); }
void func_08C0C090(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F6EF0u, 0xFFFFFFC8u); }
void func_08C0C8A0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089F8A88u, 0xFFFFFFC8u); }
void func_08C0ECC8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FC908u, 0xFFFFFFC8u); }
void func_08C0ED7C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FD3F4u, 0xFFFFFFC8u); }
void func_08C0EE74(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FE4F8u, 0xFFFFFFC8u); }
void func_08C0EF28(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FEC18u, 0xFFFFFFC8u); }
void func_08C0EF5C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FF214u, 0xFFFFFFC8u); }
void func_08C0F074(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FFDA0u, 0xFFFFFFC8u); }
void func_08C0F104(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x089FFF6Cu, 0xFFFFFFC8u); }
void func_08C0F5D8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0048Cu, 0xFFFFFFC8u); }
void func_08C0FB70(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A027C8u, 0xFFFFFFC8u); }
void func_08C100E8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A03928u, 0xFFFFFFC8u); }
void func_08C100F8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0ADE8u, 0x20u); }
void func_08C10100(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0B000u, 0x20u); }
void func_08C10108(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0AE10u, 0x20u); }
void func_08C10110(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0AFB0u, 0x20u); }
void func_08C10118(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0AE38u, 0x20u); }
void func_08C10120(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0AF60u, 0x20u); }
void func_08C10EE0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A05C98u, 0xFFFFFFC8u); }
void func_08C1203C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A06E58u, 0xFFFFFFC8u); }
void func_08C13078(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A08EF8u, 0xFFFFFFC8u); }
void func_08C147E4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0E050u, 0xFFFFFFC8u); }
void func_08C14848(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A0F080u, 0xFFFFFFC8u); }
void func_08C14A2C(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08A10154u, 0xFFFFFFC8u); }
void func_08C36CE0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B855E0u, 0x14u); }
void func_08C445B0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08AFA974u, 0xFFFFFF2Cu); }
void func_08C446A0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08AFABF4u, 0xFFFFFFD8u); }
void func_08C45CC8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08AFBAB0u, 0xFFFFFFD8u); }
void func_08C45CD0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08AFBAFCu, 0xFFFFFFD8u); }
void func_08C4C8D8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B11D7Cu, 0xFFFFFF60u); }
void func_08C4C8E0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B11DD8u, 0xFFFFFF60u); }
void func_08C4C8F0(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B12108u, 0xFFFFFF60u); }
void func_08C4C8F8(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B12118u, 0xFFFFFF60u); }
void func_08C4C900(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B12124u, 0xFFFFFF60u); }
void func_08C4C908(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B1212Cu, 0xFFFFFF60u); }
void func_08C4C918(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B12174u, 0xFFFFFF60u); }
void func_08C4CAB4(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B125A8u, 0xFFFFFF60u); }
void func_08C4CABC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B126BCu, 0xFFFFFF60u); }
void func_08C4CACC(Runtime &rt, AllegrexContext &ctx) { forward_this_plus(rt, ctx, 0x08B14188u, 0xFFFFFF60u); }
// 0x089F0AF4: j 0x08B0B8CC; addiu a0, a0, 0xC
// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 0x5
// 0x08ACC0EC: j 0x08ACBC10; lw a0, 0x0(a0)
// 0x08ACC6B4: j 0x08ACC640; lw a0, 0x0(a0)
void func_08ACC6B4(Runtime &rt, AllegrexContext &ctx) { forward_member(rt, ctx, 0x08ACC640u, 0x0u); }
// 0x08AD096C: j 0x08B2E9F8; nop
void func_08AD096C(Runtime &rt, AllegrexContext &ctx) { forward_all(rt, ctx, 0x08B2E9F8u); }
// 0x08B19FEC: j 0x08B19FB0; lw a0, 0x0(a0)
// 0x08B2E2B8: j 0x08C7A988; nop  (0x08C7A988 is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's a0 unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu a0, zero, 0x1
// 0x08B3027C: j 0x08B301C4; nop
void func_08B3027C(Runtime &rt, AllegrexContext &ctx) { forward_all(rt, ctx, 0x08B301C4u); }
// 0x08B35444: j 0x08C7A928; nop  (0x08C7A928 is a `.sceStub.text` entry: SysMemUserForUser import 0xF919F628;
// a0-a3 go to the host HLE implementation unchanged)
// 0x08BBFF7C: j 0x08BBFE68; addiu a0, a0, 0x98
// 0x08C501D8: j 0x08C50034; nop

// --- the three-instruction forwarders ---

// 0x0885E83C (a0 = holder): v0 = *a0 — at the `j` v0 is the outer object, which is also what the original leaves in
// v0 for a target that never writes it — and *(v0 + 0x5AC) becomes a0 of 0x088D80D4 (the load is the delay slot).

// 0x0886A020: a0 = *(a0 + 4) + 0x4238; j 0x0886B9A4 (the add is the delay slot, applied to the loaded member).

// 0x08892468: a0 = *a0, t2 = 1; j 0x088921E0 — a0-a3 and t0-t1 pass through, t2 is the only other change.

// 0x089B17AC: a2 = a0 + 0x18, a1 = a0 + 0x30; j 0x089B14F0 (a2 first, a1 in the delay slot; a0 unchanged).
void func_089B17AC(Runtime &, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    tail_call(ctx, 0x089B14F0u, {self, self + 0x30u, self + 0x18u});
}

// 0x08ABFA0C: a1 = a0, a0 = *(a0 + 0xC); j 0x08B1FA64 (a1 is the original object, a0 the member at +0xC).

// 0x08ABFE64: a1 = a0, a0 = *(a0 + 0xC); j 0x08ABFDD0.

// 0x08AC0B5C: lui a0, 0x2; j 0x08B0E234; addiu a0, a0, 0x3680 -> a0 = 0x08CFFB80 (the relocated global), nothing
// else changes.

// 0x08AD0830: lui a0, 0x9; j 0x08B3252C; addiu a0, a0, -0x3390 -> a0 = 0x08D69170.

// 0x08B0DF0C: a1 = a0, a0 = *(a0 + 0x38); j 0x08B10C74.

// 0x08B2E224: a0 = *a0; j 0x08C7A9D8; a1 = 0 — 0x08C7A9D8 is a `.sceStub.text` entry (host HLE import).
void func_08B2E224(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08C7A9D8u, {word(rt, ctx.gpr[4]), 0u});
}

// 0x08C75504 (a2 = holder): a2 = *a2, a3 = *(a2 - 0xC); j 0x08C752BC — a0-a1 pass through, a2 is the unwrapped
// object and a3 the word before it (the load is the delay slot).

} // namespace
} // namespace new_batch_main_169
} // namespace gt::game

#define NEW_MAIN169(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_169::name, gt::ReturnKind::kind)
NEW_MAIN169(0x088057A0u, func_088057A0, Word);
NEW_MAIN169(0x0885C0D4u, func_0885C0D4, Word);
NEW_MAIN169(0x088A3710u, func_088A3710, Word);
NEW_MAIN169(0x0889DD54u, func_0889DD54, Word);
NEW_MAIN169(0x0889DD74u, func_0889DD74, Word);
NEW_MAIN169(0x0889DD94u, func_0889DD94, Word);
NEW_MAIN169(0x0888EB6Cu, func_0888EB6C, Word);
NEW_MAIN169(0x0889DDE0u, func_0889DDE0, Word);
NEW_MAIN169(0x08A61778u, func_08A61778, Word);
NEW_MAIN169(0x08B87E9Cu, func_08B87E9C, Word);
NEW_MAIN169(0x08B87EA4u, func_08B87EA4, Word);
NEW_MAIN169(0x08B87EACu, func_08B87EAC, Word);
NEW_MAIN169(0x08B87EB4u, func_08B87EB4, Word);
NEW_MAIN169(0x08B87F88u, func_08B87F88, Word);
NEW_MAIN169(0x08B87F90u, func_08B87F90, Word);
NEW_MAIN169(0x08B87FA0u, func_08B87FA0, Word);
NEW_MAIN169(0x08B884FCu, func_08B884FC, Word);
NEW_MAIN169(0x08B88504u, func_08B88504, Word);
NEW_MAIN169(0x08B885A0u, func_08B885A0, Word);
NEW_MAIN169(0x08B885A8u, func_08B885A8, Word);
NEW_MAIN169(0x08B88A48u, func_08B88A48, Word);
NEW_MAIN169(0x08B88A50u, func_08B88A50, Word);
NEW_MAIN169(0x08B88EF0u, func_08B88EF0, Word);
NEW_MAIN169(0x08B88EF8u, func_08B88EF8, Word);
NEW_MAIN169(0x08B89164u, func_08B89164, Word);
NEW_MAIN169(0x08B896D4u, func_08B896D4, Word);
NEW_MAIN169(0x08B896DCu, func_08B896DC, Word);
NEW_MAIN169(0x08BA469Cu, func_08BA469C, Word);
NEW_MAIN169(0x08BA47B8u, func_08BA47B8, Word);
NEW_MAIN169(0x08BA4828u, func_08BA4828, Word);
NEW_MAIN169(0x08BA4A50u, func_08BA4A50, Word);
NEW_MAIN169(0x08BADE6Cu, func_08BADE6C, Word);
NEW_MAIN169(0x08BADE74u, func_08BADE74, Word);
NEW_MAIN169(0x08BAE394u, func_08BAE394, Word);
NEW_MAIN169(0x08BB80ECu, func_08BB80EC, Word);
NEW_MAIN169(0x08BBC064u, func_08BBC064, Word);
NEW_MAIN169(0x08BE4DFCu, func_08BE4DFC, Word);
NEW_MAIN169(0x08BE4E0Cu, func_08BE4E0C, Word);
NEW_MAIN169(0x08BE4E14u, func_08BE4E14, Word);
NEW_MAIN169(0x08BE535Cu, func_08BE535C, Word);
NEW_MAIN169(0x08BE5364u, func_08BE5364, Word);
NEW_MAIN169(0x08BE536Cu, func_08BE536C, Word);
NEW_MAIN169(0x08BE5374u, func_08BE5374, Word);
NEW_MAIN169(0x08BE8E04u, func_08BE8E04, Word);
NEW_MAIN169(0x08BE9F70u, func_08BE9F70, Word);
NEW_MAIN169(0x08BEC8C4u, func_08BEC8C4, Word);
NEW_MAIN169(0x08BECC44u, func_08BECC44, Word);
NEW_MAIN169(0x08BECC4Cu, func_08BECC4C, Word);
NEW_MAIN169(0x08BEDC58u, func_08BEDC58, Word);
NEW_MAIN169(0x08BEDC60u, func_08BEDC60, Word);
NEW_MAIN169(0x08BEDC68u, func_08BEDC68, Word);
NEW_MAIN169(0x08BEDC70u, func_08BEDC70, Word);
NEW_MAIN169(0x08BEEA58u, func_08BEEA58, Word);
NEW_MAIN169(0x08BEEA7Cu, func_08BEEA7C, Word);
NEW_MAIN169(0x08BEEEC8u, func_08BEEEC8, Word);
NEW_MAIN169(0x08BEF028u, func_08BEF028, Word);
NEW_MAIN169(0x08BEFCF8u, func_08BEFCF8, Word);
NEW_MAIN169(0x08BEFD00u, func_08BEFD00, Word);
NEW_MAIN169(0x08BF0628u, func_08BF0628, Word);
NEW_MAIN169(0x08BF0874u, func_08BF0874, Word);
NEW_MAIN169(0x08BF0898u, func_08BF0898, Word);
NEW_MAIN169(0x08BF08A0u, func_08BF08A0, Word);
NEW_MAIN169(0x08BF0930u, func_08BF0930, Word);
NEW_MAIN169(0x08BF0938u, func_08BF0938, Word);
NEW_MAIN169(0x08BF0940u, func_08BF0940, Word);
NEW_MAIN169(0x08BF0948u, func_08BF0948, Word);
NEW_MAIN169(0x08BF0950u, func_08BF0950, Word);
NEW_MAIN169(0x08BF097Cu, func_08BF097C, Word);
NEW_MAIN169(0x08BF09A0u, func_08BF09A0, Word);
NEW_MAIN169(0x08BF09A8u, func_08BF09A8, Word);
NEW_MAIN169(0x08BF0A38u, func_08BF0A38, Word);
NEW_MAIN169(0x08BF0A40u, func_08BF0A40, Word);
NEW_MAIN169(0x08BF0A64u, func_08BF0A64, Word);
NEW_MAIN169(0x08BF0A88u, func_08BF0A88, Word);
NEW_MAIN169(0x08BF0A90u, func_08BF0A90, Word);
NEW_MAIN169(0x08BF0BCCu, func_08BF0BCC, Word);
NEW_MAIN169(0x08BF1A5Cu, func_08BF1A5C, Word);
NEW_MAIN169(0x08BF1A64u, func_08BF1A64, Word);
NEW_MAIN169(0x08BF3374u, func_08BF3374, Word);
NEW_MAIN169(0x08BF337Cu, func_08BF337C, Word);
NEW_MAIN169(0x08BF35A0u, func_08BF35A0, Word);
NEW_MAIN169(0x08BF35A8u, func_08BF35A8, Word);
NEW_MAIN169(0x08BF40B8u, func_08BF40B8, Word);
NEW_MAIN169(0x08BF43A0u, func_08BF43A0, Word);
NEW_MAIN169(0x08BF43A8u, func_08BF43A8, Word);
NEW_MAIN169(0x08BF4A08u, func_08BF4A08, Word);
NEW_MAIN169(0x08BF4A10u, func_08BF4A10, Word);
NEW_MAIN169(0x08BF598Cu, func_08BF598C, Word);
NEW_MAIN169(0x08BF5994u, func_08BF5994, Word);
NEW_MAIN169(0x08BF5AB8u, func_08BF5AB8, Word);
NEW_MAIN169(0x08BF7A30u, func_08BF7A30, Word);
NEW_MAIN169(0x08BF7A38u, func_08BF7A38, Word);
NEW_MAIN169(0x08BFD200u, func_08BFD200, Word);
NEW_MAIN169(0x08BFD300u, func_08BFD300, Word);
NEW_MAIN169(0x08BFD308u, func_08BFD308, Word);
NEW_MAIN169(0x08BFD540u, func_08BFD540, Word);
NEW_MAIN169(0x08BFD548u, func_08BFD548, Word);
NEW_MAIN169(0x08BFDECCu, func_08BFDECC, Word);
NEW_MAIN169(0x08BFE1D0u, func_08BFE1D0, Word);
NEW_MAIN169(0x08BFE1D8u, func_08BFE1D8, Word);
NEW_MAIN169(0x08BFE5C0u, func_08BFE5C0, Word);
NEW_MAIN169(0x08BFE5E4u, func_08BFE5E4, Word);
NEW_MAIN169(0x08BFE6D8u, func_08BFE6D8, Word);
NEW_MAIN169(0x08BFEE28u, func_08BFEE28, Word);
NEW_MAIN169(0x08BFFAF4u, func_08BFFAF4, Word);
NEW_MAIN169(0x08BFFC00u, func_08BFFC00, Word);
NEW_MAIN169(0x08BFFC08u, func_08BFFC08, Word);
NEW_MAIN169(0x08BFFDDCu, func_08BFFDDC, Word);
NEW_MAIN169(0x08C02258u, func_08C02258, Word);
NEW_MAIN169(0x08C02260u, func_08C02260, Word);
NEW_MAIN169(0x08C0241Cu, func_08C0241C, Word);
NEW_MAIN169(0x08C035ACu, func_08C035AC, Word);
NEW_MAIN169(0x08C035B4u, func_08C035B4, Word);
NEW_MAIN169(0x08C04F54u, func_08C04F54, Word);
NEW_MAIN169(0x08C04F5Cu, func_08C04F5C, Word);
NEW_MAIN169(0x08C070ECu, func_08C070EC, Word);
NEW_MAIN169(0x08C070F4u, func_08C070F4, Word);
NEW_MAIN169(0x08C08F6Cu, func_08C08F6C, Word);
NEW_MAIN169(0x08C08F74u, func_08C08F74, Word);
NEW_MAIN169(0x08C0968Cu, func_08C0968C, Word);
NEW_MAIN169(0x08C09954u, func_08C09954, Word);
NEW_MAIN169(0x08C0995Cu, func_08C0995C, Word);
NEW_MAIN169(0x08C0AA00u, func_08C0AA00, Word);
NEW_MAIN169(0x08C0AA08u, func_08C0AA08, Word);
NEW_MAIN169(0x08C0AA10u, func_08C0AA10, Word);
NEW_MAIN169(0x08C0AA18u, func_08C0AA18, Word);
NEW_MAIN169(0x08C0AABCu, func_08C0AABC, Word);
NEW_MAIN169(0x08C0B360u, func_08C0B360, Word);
NEW_MAIN169(0x08C0B368u, func_08C0B368, Word);
NEW_MAIN169(0x08C0B444u, func_08C0B444, Word);
NEW_MAIN169(0x08C0B468u, func_08C0B468, Word);
NEW_MAIN169(0x08C0B470u, func_08C0B470, Word);
NEW_MAIN169(0x08C0C328u, func_08C0C328, Word);
NEW_MAIN169(0x08C0C640u, func_08C0C640, Word);
NEW_MAIN169(0x08C0C648u, func_08C0C648, Word);
NEW_MAIN169(0x08C0EC9Cu, func_08C0EC9C, Word);
NEW_MAIN169(0x08C0ECA4u, func_08C0ECA4, Word);
NEW_MAIN169(0x08C0ECECu, func_08C0ECEC, Word);
NEW_MAIN169(0x08C0ECF4u, func_08C0ECF4, Word);
NEW_MAIN169(0x08C0EE98u, func_08C0EE98, Word);
NEW_MAIN169(0x08C0EEA0u, func_08C0EEA0, Word);
NEW_MAIN169(0x08C0F07Cu, func_08C0F07C, Word);
NEW_MAIN169(0x08C0FDA0u, func_08C0FDA0, Word);
NEW_MAIN169(0x08C0FDA8u, func_08C0FDA8, Word);
NEW_MAIN169(0x08C100F0u, func_08C100F0, Word);
NEW_MAIN169(0x08C10990u, func_08C10990, Word);
NEW_MAIN169(0x08C10C80u, func_08C10C80, Word);
NEW_MAIN169(0x08C10C88u, func_08C10C88, Word);
NEW_MAIN169(0x08C12AE8u, func_08C12AE8, Word);
NEW_MAIN169(0x08C12AF0u, func_08C12AF0, Word);
NEW_MAIN169(0x08C14730u, func_08C14730, Word);
NEW_MAIN169(0x08C14754u, func_08C14754, Word);
NEW_MAIN169(0x08C1475Cu, func_08C1475C, Word);
NEW_MAIN169(0x08C14A34u, func_08C14A34, Word);
NEW_MAIN169(0x08C14A3Cu, func_08C14A3C, Word);
NEW_MAIN169(0x08C4C8E8u, func_08C4C8E8, Word);
NEW_MAIN169(0x08C4C910u, func_08C4C910, Word);
NEW_MAIN169(0x08C4CAC4u, func_08C4CAC4, Word);
NEW_MAIN169(0x08C4CAD4u, func_08C4CAD4, Word);
NEW_MAIN169(0x08891184u, func_08891184, Word);
NEW_MAIN169(0x088B450Cu, func_088B450C, Word);
NEW_MAIN169(0x08916AB0u, func_08916AB0, Word);
NEW_MAIN169(0x08937090u, func_08937090, Word);
NEW_MAIN169(0x08A06ED0u, func_08A06ED0, Word);
NEW_MAIN169(0x08A3ED74u, func_08A3ED74, Word);
NEW_MAIN169(0x08A70B74u, func_08A70B74, Word);
NEW_MAIN169(0x08AD066Cu, func_08AD066C, Word);
NEW_MAIN169(0x08AD0674u, func_08AD0674, Word);
NEW_MAIN169(0x0889DD9Cu, func_0889DD9C, Word);
NEW_MAIN169(0x0889DDD0u, func_0889DDD0, Word);
NEW_MAIN169(0x0889DDD8u, func_0889DDD8, Word);
NEW_MAIN169(0x0889DE10u, func_0889DE10, Word);
NEW_MAIN169(0x088A3FE0u, func_088A3FE0, Word);
NEW_MAIN169(0x088A3FE8u, func_088A3FE8, Word);
NEW_MAIN169(0x089B358Cu, func_089B358C, Word);
NEW_MAIN169(0x08A616DCu, func_08A616DC, Word);
NEW_MAIN169(0x08A617BCu, func_08A617BC, Word);
NEW_MAIN169(0x08AFA574u, func_08AFA574, Word);
NEW_MAIN169(0x08AFA588u, func_08AFA588, Word);
NEW_MAIN169(0x08AFA788u, func_08AFA788, Word);
NEW_MAIN169(0x08AFA7D8u, func_08AFA7D8, Word);
NEW_MAIN169(0x08AFA7E0u, func_08AFA7E0, Word);
NEW_MAIN169(0x08AFA9F0u, func_08AFA9F0, Word);
NEW_MAIN169(0x08B402D4u, func_08B402D4, Word);
NEW_MAIN169(0x08B402DCu, func_08B402DC, Word);
NEW_MAIN169(0x08B464D0u, func_08B464D0, Word);
NEW_MAIN169(0x08B464D8u, func_08B464D8, Word);
NEW_MAIN169(0x08B87EBCu, func_08B87EBC, Word);
NEW_MAIN169(0x08B87F98u, func_08B87F98, Word);
NEW_MAIN169(0x08B87FA8u, func_08B87FA8, Word);
NEW_MAIN169(0x08B8916Cu, func_08B8916C, Word);
NEW_MAIN169(0x08B90D88u, func_08B90D88, Word);
NEW_MAIN169(0x08B90D90u, func_08B90D90, Word);
NEW_MAIN169(0x08B90D98u, func_08B90D98, Word);
NEW_MAIN169(0x08B96E4Cu, func_08B96E4C, Word);
NEW_MAIN169(0x08B971ECu, func_08B971EC, Word);
NEW_MAIN169(0x08BA8D80u, func_08BA8D80, Word);
NEW_MAIN169(0x08BA8D88u, func_08BA8D88, Word);
NEW_MAIN169(0x08BAA16Cu, func_08BAA16C, Word);
NEW_MAIN169(0x08BAD940u, func_08BAD940, Word);
NEW_MAIN169(0x08BAD948u, func_08BAD948, Word);
NEW_MAIN169(0x08BADD8Cu, func_08BADD8C, Word);
NEW_MAIN169(0x08BAE38Cu, func_08BAE38C, Word);
NEW_MAIN169(0x08BAE544u, func_08BAE544, Word);
NEW_MAIN169(0x08BAE54Cu, func_08BAE54C, Word);
NEW_MAIN169(0x08BB0C50u, func_08BB0C50, Word);
NEW_MAIN169(0x08BB153Cu, func_08BB153C, Word);
NEW_MAIN169(0x08BB15DCu, func_08BB15DC, Word);
NEW_MAIN169(0x08BB80DCu, func_08BB80DC, Word);
NEW_MAIN169(0x08BB80E4u, func_08BB80E4, Word);
NEW_MAIN169(0x08BB80F4u, func_08BB80F4, Word);
NEW_MAIN169(0x08BB80FCu, func_08BB80FC, Word);
NEW_MAIN169(0x08BB8104u, func_08BB8104, Word);
NEW_MAIN169(0x08BBC05Cu, func_08BBC05C, Word);
NEW_MAIN169(0x08BBD9CCu, func_08BBD9CC, Word);
NEW_MAIN169(0x08BD2AB4u, func_08BD2AB4, Word);
NEW_MAIN169(0x08BD2ABCu, func_08BD2ABC, Word);
NEW_MAIN169(0x08BD2AC4u, func_08BD2AC4, Word);
NEW_MAIN169(0x08BD2B04u, func_08BD2B04, Word);
NEW_MAIN169(0x08BD2B0Cu, func_08BD2B0C, Word);
NEW_MAIN169(0x08BDD738u, func_08BDD738, Word);
NEW_MAIN169(0x08BDD740u, func_08BDD740, Word);
NEW_MAIN169(0x08BE4E04u, func_08BE4E04, Word);
NEW_MAIN169(0x08BE4E1Cu, func_08BE4E1C, Word);
NEW_MAIN169(0x08BE537Cu, func_08BE537C, Word);
NEW_MAIN169(0x08BE9C88u, func_08BE9C88, Word);
NEW_MAIN169(0x08BE9F68u, func_08BE9F68, Word);
NEW_MAIN169(0x08BECEA4u, func_08BECEA4, Word);
NEW_MAIN169(0x08BEF020u, func_08BEF020, Word);
NEW_MAIN169(0x08BF06B0u, func_08BF06B0, Word);
NEW_MAIN169(0x08BF0928u, func_08BF0928, Word);
NEW_MAIN169(0x08BF0958u, func_08BF0958, Word);
NEW_MAIN169(0x08BF0A30u, func_08BF0A30, Word);
NEW_MAIN169(0x08BF0B18u, func_08BF0B18, Word);
NEW_MAIN169(0x08BF1A54u, func_08BF1A54, Word);
NEW_MAIN169(0x08BF3350u, func_08BF3350, Word);
NEW_MAIN169(0x08BF3404u, func_08BF3404, Word);
NEW_MAIN169(0x08BF3488u, func_08BF3488, Word);
NEW_MAIN169(0x08BF3840u, func_08BF3840, Word);
NEW_MAIN169(0x08BF4398u, func_08BF4398, Word);
NEW_MAIN169(0x08BF46A4u, func_08BF46A4, Word);
NEW_MAIN169(0x08BF4C68u, func_08BF4C68, Word);
NEW_MAIN169(0x08BF6590u, func_08BF6590, Word);
NEW_MAIN169(0x08BF6E40u, func_08BF6E40, Word);
NEW_MAIN169(0x08BFD2F8u, func_08BFD2F8, Word);
NEW_MAIN169(0x08BFDEC4u, func_08BFDEC4, Word);
NEW_MAIN169(0x08BFDEF8u, func_08BFDEF8, Word);
NEW_MAIN169(0x08BFE59Cu, func_08BFE59C, Word);
NEW_MAIN169(0x08BFE5ECu, func_08BFE5EC, Word);
NEW_MAIN169(0x08BFE674u, func_08BFE674, Word);
NEW_MAIN169(0x08BFEE20u, func_08BFEE20, Word);
NEW_MAIN169(0x08BFF6A4u, func_08BFF6A4, Word);
NEW_MAIN169(0x08BFFAECu, func_08BFFAEC, Word);
NEW_MAIN169(0x08BFFD64u, func_08BFFD64, Word);
NEW_MAIN169(0x08C007D4u, func_08C007D4, Word);
NEW_MAIN169(0x08C01DB8u, func_08C01DB8, Word);
NEW_MAIN169(0x08C02250u, func_08C02250, Word);
NEW_MAIN169(0x08C0260Cu, func_08C0260C, Word);
NEW_MAIN169(0x08C035A4u, func_08C035A4, Word);
NEW_MAIN169(0x08C04598u, func_08C04598, Word);
NEW_MAIN169(0x08C046E0u, func_08C046E0, Word);
NEW_MAIN169(0x08C04FE4u, func_08C04FE4, Word);
NEW_MAIN169(0x08C06454u, func_08C06454, Word);
NEW_MAIN169(0x08C070E4u, func_08C070E4, Word);
NEW_MAIN169(0x08C08004u, func_08C08004, Word);
NEW_MAIN169(0x08C0921Cu, func_08C0921C, Word);
NEW_MAIN169(0x08C0994Cu, func_08C0994C, Word);
NEW_MAIN169(0x08C0B358u, func_08C0B358, Word);
NEW_MAIN169(0x08C0B4F8u, func_08C0B4F8, Word);
NEW_MAIN169(0x08C0B57Cu, func_08C0B57C, Word);
NEW_MAIN169(0x08C0C090u, func_08C0C090, Word);
NEW_MAIN169(0x08C0C8A0u, func_08C0C8A0, Word);
NEW_MAIN169(0x08C0ECC8u, func_08C0ECC8, Word);
NEW_MAIN169(0x08C0ED7Cu, func_08C0ED7C, Word);
NEW_MAIN169(0x08C0EE74u, func_08C0EE74, Word);
NEW_MAIN169(0x08C0EF28u, func_08C0EF28, Word);
NEW_MAIN169(0x08C0EF5Cu, func_08C0EF5C, Word);
NEW_MAIN169(0x08C0F074u, func_08C0F074, Word);
NEW_MAIN169(0x08C0F104u, func_08C0F104, Word);
NEW_MAIN169(0x08C0F5D8u, func_08C0F5D8, Word);
NEW_MAIN169(0x08C0FB70u, func_08C0FB70, Word);
NEW_MAIN169(0x08C100E8u, func_08C100E8, Word);
NEW_MAIN169(0x08C100F8u, func_08C100F8, Word);
NEW_MAIN169(0x08C10100u, func_08C10100, Word);
NEW_MAIN169(0x08C10108u, func_08C10108, Word);
NEW_MAIN169(0x08C10110u, func_08C10110, Word);
NEW_MAIN169(0x08C10118u, func_08C10118, Word);
NEW_MAIN169(0x08C10120u, func_08C10120, Word);
NEW_MAIN169(0x08C10EE0u, func_08C10EE0, Word);
NEW_MAIN169(0x08C1203Cu, func_08C1203C, Word);
NEW_MAIN169(0x08C13078u, func_08C13078, Word);
NEW_MAIN169(0x08C147E4u, func_08C147E4, Word);
NEW_MAIN169(0x08C14848u, func_08C14848, Word);
NEW_MAIN169(0x08C14A2Cu, func_08C14A2C, Word);
NEW_MAIN169(0x08C36CE0u, func_08C36CE0, Word);
NEW_MAIN169(0x08C445B0u, func_08C445B0, Word);
NEW_MAIN169(0x08C446A0u, func_08C446A0, Word);
NEW_MAIN169(0x08C45CC8u, func_08C45CC8, Word);
NEW_MAIN169(0x08C45CD0u, func_08C45CD0, Word);
NEW_MAIN169(0x08C4C8D8u, func_08C4C8D8, Word);
NEW_MAIN169(0x08C4C8E0u, func_08C4C8E0, Word);
NEW_MAIN169(0x08C4C8F0u, func_08C4C8F0, Word);
NEW_MAIN169(0x08C4C8F8u, func_08C4C8F8, Word);
NEW_MAIN169(0x08C4C900u, func_08C4C900, Word);
NEW_MAIN169(0x08C4C908u, func_08C4C908, Word);
NEW_MAIN169(0x08C4C918u, func_08C4C918, Word);
NEW_MAIN169(0x08C4CAB4u, func_08C4CAB4, Word);
NEW_MAIN169(0x08C4CABCu, func_08C4CABC, Word);
NEW_MAIN169(0x08C4CACCu, func_08C4CACC, Word);
NEW_MAIN169(0x08ACC6B4u, func_08ACC6B4, Word);
NEW_MAIN169(0x08AD096Cu, func_08AD096C, Word);
NEW_MAIN169(0x08B3027Cu, func_08B3027C, Word);
NEW_MAIN169(0x089B17ACu, func_089B17AC, Word);
NEW_MAIN169(0x08B2E224u, func_08B2E224, Word);

// ---- from main-session batch 170 (draft 20572e09d5c09af9862c99ab4ddd9d7949ad91d1) ----
// New batch, main session 170: 30 short functions, written by hand as structured C from `tools.disasm`. All of them are
// leaves: a handful of loads on the object they receive, then either a `j` to another guest function (a tail call) or a
// `jr $ra` with the result in v0/v1. Nothing allocates a frame and nothing calls an import, so the synthetic generator can
// compare them on its own inputs — the input shapes it needs are drafted in /tmp/claude-1000/shapes_main170.txt.
//
// The asm sets v0 in most of these before the jump (`lw v0, 0(a0)`, the vtable load, the virtual-base offset, the `lui`
// constant it stores), and v0 is part of what a call leaves behind, so each of those sets ctx.gpr[2] before the
// `tail_call`: a callee that never writes v0 still hands the original's value on. Where the asm does not write v0, this
// code does not either.
//
// Most of these addresses had a register-level (`G[n]`) draft in an older hot_batch file, left unregistered for "no
// comparable synthetic case yet"; this file is the structured-C rewrite and the registration a gate has to confirm or drop.
// No names: none of them has evidence.
//
// 0x0893389C / 0x089338B0 return a pair of words (`lw v0, ...; jr $ra; lw v1, ...`), so they are registered DoubleWord.
// 0x0885F43C is an 8-byte entry point: `j 0x0885F430` with `lw a0, 0(a0)` in the delay slot. tools.disasm prints the four
// instructions that follow it as part of its body because the function table has no entry for them; they belong to the next
// function (0x0885F444 onwards), and 0x0885F430 is a different function that the jump re-enters.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_170 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The session/global the two 0x089338xx getters read their object from (a pointer word in .data).
constexpr u32 kSession = 0x08CF2968u;

// 0x0886006C / 0x088E46DC / 0x088E4704: `lw a0, 0(a0); lw v0, 0(a0); lw t9, slot(v0); jr t9` — the virtual at `slot` of the
// vtable `*(*a0)`, called with the object as a0; v0 is the vtable word at the jump, t9 the target.
void deref_virtual_tail(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    ctx.gpr[2] = vtable;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {object});
}

// 0x088E43A8 / 0x088E444C: the same dispatch through slot of the vtable, but the asm keeps the vtable in v1 and the target
// in v0 (`lw v1, 0(a0); lw v0, slot(v1); addu t9, v0, zero`); `mask_second_argument` is the `andi a1, a1, 0xFF` of the first.
void virtual_tail_keeping_vtable(Runtime &rt, AllegrexContext &ctx, u32 slot, bool mask_second_argument) {
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = target;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {object, mask_second_argument ? (ctx.gpr[5] & 0xFFu) : ctx.gpr[5]});
}

// 0x08C78724 and the four 0x08C798xx / 0x08C79Exx twins: `lw v0, 0(a0); lw v0, -0xC(v0); addu a0, a0, v0` — a virtual-base
// adjustment, this += the offset at *(*(this) - 0xC), then the tail call; v0 keeps the offset.
void adjust_and_jump(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    const u32 offset = word(rt, word(rt, self) - 0xCu);
    ctx.gpr[2] = offset;
    tail_call(ctx, target, {self + offset});
}

// 0x08C76264: v0 = *(a0) (the data pointer of the holder), a1 = a1 - v0 (the position inside the data), a2 = a2 - a1;
// then 0x08C75FF8(a0, position, count, a3, t0).
void relative_tail(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    ctx.gpr[2] = data;
    tail_call(ctx, target, {ctx.gpr[4], position - data, count - position, ctx.gpr[7], ctx.gpr[8]});
}

// 0x08C76214 / 0x08C76228 / 0x08C7623C / 0x08C76250: the same, and t0 = t0 - a3 (the source length relative to the source
// object's own base), so the tail call gets five arguments.
void relative_tail_with_length(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 source_length = ctx.gpr[8];
    ctx.gpr[2] = data;
    tail_call(ctx, target, {ctx.gpr[4], position - data, count - position, source, source_length - source});
}

// 0x08C7506C: like 0x08C76264 but the fifth argument is the signed byte of t0 (`seb t0, t0`), not a subtraction.
void relative_tail_with_signed_length(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const s32 length = static_cast<std::int8_t>(ctx.gpr[8] & 0xFFu);
    ctx.gpr[2] = data;
    tail_call(ctx, target, {ctx.gpr[4], position - data, count - position, ctx.gpr[7], static_cast<u32>(length)});
}

// 0x08ACFFC4 / 0x08AD414C: the vtable word (a `lui`/`addiu` pair) goes to *(a0) in the delay slot of the jump to the base
// destructor, which is entered with the object untouched. v0 stays the constant.
void store_vtable_then_jump(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 target) {
    put(rt, ctx.gpr[4], vtable);
    ctx.gpr[2] = vtable;
    tail_call(ctx, target, {ctx.gpr[4]});
}

// 0x08C78738: `addiu a0, a0, -8`, then 0x08C78744(a0 - 8) — a second-base adjustment with nothing loaded (the offset
// member at -0xC of the first base is not read here). v0 is not written.

// 0x088A5CC0 (a0 = a holder): v0 = *a0; a0 = *(v0 + 0x4C8) + 0x690; tail call 0x08944AAC(a0).

// 0x08A1C1E0: drops a0 and shifts the arguments down — 0x08B2D61C(a1, a2, a3). Nothing is read or written.

// 0x08ACFFC4: v0 = 0x08CD6B88 (its vtable) is stored at *a0, then the base destructor 0x08AC0194 runs on the object.

// 0x08AD414C: the same shape with vtable 0x08CD6DA8 and base destructor 0x08AD4430.

// 0x08C76264: the replace of count bytes at a1 (an address inside the data of the holder a0) with t0 bytes of a3.

// 0x0885EA48 (a0 = a holder): v0 = *a0; a0 = *(v0 + 0x5AC); a2 = a3 = -1; tail call 0x088DA2F4(object, a1, -1, -1).

// 0x0885F43C (a0 = a holder): re-enters 0x0885F430 with a0 = *a0 (an 8-byte entry, see the header).

// 0x0886006C (a0 = a holder): the virtual at slot 0x20 of the object's vtable, called with the object.

// 0x088E46DC: the same dispatch through slot 0x80.

// 0x088E4704: the same dispatch through slot 0x88.

// 0x0893389C: v0 = the word at +0xC0 and v1 = the word at +0xC4 of the object the global pointer 0x08CF2968 holds.

// 0x089338B0: the same pair, at +0xC8 and +0xCC.

// 0x08B1C3E4 (a0, a1): 0x08B1C590(0x08D68A50, a1, a0, a1) — the constant goes to a0, a2 takes the original a0 and a3 the
// original a1.

// 0x08B1C47C: 0x08B1C590(0x08D68A70, a1, -5, -1) — only the first argument is built here.

// 0x08C7506C: the replace with a signed-byte source length (see relative_tail_with_signed_length), through 0x08C74FAC.

// 0x08C76214: the five-argument replace through 0x08C75FF8.

// 0x08C76228: an identical body to 0x08C76214.

// 0x08C7623C: an identical body to 0x08C76214.

// 0x08C76250: an identical body to 0x08C76214.

// 0x08C78724 (a0 = an object of a virtual base): tail call 0x08C78744(this + *(*(this) - 0xC)).

// 0x08C79814: the same adjustment, tail call 0x08C79828.

// 0x08C798E8: the same adjustment, tail call 0x08C798FC.

// 0x08C79EC4: the same adjustment, tail call 0x08C79ED8.

// 0x08C79F90: the same adjustment, tail call 0x08C79FA4.

// 0x088E43A8 (a0 = a holder, a1 = a value): the virtual at slot 0x18 with a0 = the object and a1 truncated to a byte.

// 0x088E444C: the same dispatch through slot 0x20, a1 untouched.

// 0x0892A58C (a0 = a destination record, a1 = a source record): the halfword at a1 + 0 goes to a0 + 0, then
// 0x0892A454(a0 + 4, *(a1 + 4)); v0 is the original a0 and v1 the halfword.

// 0x08ACC8C0 (a0 = a holder, a1 = a word, a2 = another): 0x08ACC704(*a0, 0, a1, a2, 0) — a1 is the mode, cleared.

// 0x08ACC8D8: 0x08ACC704(*a0, 1, a1, 0, a2) — the same call with the mode set and the fourth argument cleared.

} // namespace
} // namespace new_batch_main_170
} // namespace gt::game

#define NEW_MAIN170(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_170::name, gt::ReturnKind::kind)

// ---- from main-session batch 171 (draft 6360e1caab11a50c94e51f6cf68f72762839d1e5) ----
// New batch 171 (main session): 30 small functions that no src/ file registers (a few have an
// unregistered emitter-style draft in a hot_batch_*.cpp file), written by hand from `tools/disasm` as
// structured C. This is a draft batch: none of it has passed the differential gate yet.
//
// The shapes the batch repeats:
//   * the wrapper: a 0x10-byte frame, ra saved, one `jalr a0` (the first argument is the function to
//     run) and then 0x08B77B04, the fatal path — and no epilogue at all, because that call never
//     returns. Modelled as the calls it makes; the code after them is the next function's body in the
//     binary and no recompiled run reaches it.
//   * the single-dereference forwarder: `lw a0, 0(a0); jal other` (the load sits in the jal's delay
//     slot, so it runs before the call), epilogue after.
//   * the tail call: the arguments are already in place at the `j` / `jr $t9` and the frame is gone,
//     so the body ends with `tail_call`.
//   * the self-call: 0x08B52A48's `jal` target is its own entry and the delay slot is a nop, so the
//     callee gets the arguments untouched and nothing after the call can run. The reference (the
//     recompiled original) resolves that jal to a label of the same function, i.e. an endless loop
//     that grows the guest stack by 0x10 per round; a native self-call would exhaust the host stack
//     long before the harness's step cap, so it is written as the jump it behaves as.
//
// Delay slots are read as "before the call / branch". Every argument register a callee reads is
// passed, a caller-saved register a callee only scribbles on is not. `v0` ends as the asm leaves it on
// every path, and a function that returns keeps the callee-saved registers the caller gave it (the
// `GuestFrame` puts sp back).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_171 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

// A guest call with the argument registers the original sets before its `jal`, in order (a0-a3,
// t0-t3); registers the call does not pass keep the values the caller had, as they do at the jal.
// Afterwards v0 / v1 / f0 are the callee's, as a recompiled call leaves them.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The high half a `lui`/`lw` pair builds before the relocation's offset is added (the register the
// original leaves behind, never a value the function returns).
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// `jalr $a0`: the target is also the first argument and, unlike `lw v0, slot; jalr v0`, the call
// leaves v0 to the caller's value, so the callee starts from the registers as they stand.
u32 call_register(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// --- the fatal-path wrappers: jalr a0, then 0x08B77B04, no epilogue ----------------------------------

// 0x08B64564 (a0 = the function to run): a 0x10-byte frame, s0 spilled to sp in the jalr's delay
// slot, a0 invoked through the register with itself as its first argument, then 0x08B77B04.
// 0x08B6459C: a0 = the word at 0x08CE0E54 (a function pointer the game stores there), then
// 0x08B64564. The frame is 0x10 bytes and the epilogue never runs either.
// 0x08B645B4 (a0 = the function to run): the same wrapper with no spill, then 0x08B6459C.
// 0x08B77B04: 0x08B35530(6) (a trap stub: `break 0`), then 0x08B77654(1); the epilogue is gone, so
// the binary's next instructions would run if either returned.

// --- single-dereference forwarders: lw a0, 0(a0) in the jal's delay slot ----------------------------

// 0x088750E4 (a0 = pointer to the argument): 0x08875CD0(*a0); v0 = its result.
// 0x08892084 (a0 = pointer to the object): 0x08891F04(*a0); v0 = its result.
// 0x08ACBBF4 (a0 = pointer to the object): 0x08ACBBA8(*a0); v0 = its result.
// 0x08ACC624 (a0 = pointer to the object): 0x08ACC5DC(*a0); v0 = its result.
// 0x08860FD8 (a0 = pointer to the object, a1 = index): 0x08860C80(*a0, a1, a2, -1); v0 = its result.

// --- plain forwarders: a frame, one call, the epilogue ---------------------------------------------

// 0x08B14708: 0x08B144F0(a0) with the caller's own a0; v0 = its result.
// 0x08930844: 0x089306DC(1, 0); v0 = its result.
// 0x08A1C0FC: 0x08B2D584(), then v0 = 0.
// 0x08AE30C0 (a0 = object, a1 = second argument): 0x08ADA9A0(signed half at a0+0x1C, a1), then
// v0 = the unsigned byte at the record it answers.
// 0x08B31960: 0x08C7B1F8(); the `xori v0, v0, 1; sltiu v0, v0, 1` pair answers v0 == 1.
// 0x08B61F9C: 0x08B7E89C(2, 0x08CB5B50, 0x1B) (a forwarder into 0x08B778B0), then the fatal
// 0x08B6459C; no epilogue.
// 0x08B645CC: a0 = the word at 0x08CE0E08 (another function pointer), 0x08B645B4(a0); then
// v0 = the old word at 0x08CE0E54 and that global receives a0. The wrapper does not return, so the
// epilogue's two instructions are unreachable in the binary as well.
// 0x0888FBF8 (a0-a3, t0-t3 and a ninth argument on the stack): 0x0888F558 with the ninth argument
// (stored at sp in the jal's delay slot) zero. The callee saves all eight argument registers, so they
// are passed through unchanged.
// 0x0888FBD8: the same with the ninth argument 1 (v0 = 1 is built before the frame and moved to sp).

// --- the self-call: 0x08B52A48 ----------------------------------------------------------------------

// 0x08B52A48: 0x10-byte frame, ra spilled, `jal` to its own entry with a nop delay slot. Nothing can
// follow it; the reference loops here (the jal resolves to a label of the same function) until the
// guest stack runs out, which is what the jump models without exhausting the host stack.
// 0x08B52D24: the same frame and a jal to 0x08B52A48, which never returns; the epilogue's `jr ra`
// would hand the caller the callee's v0, exactly what the tail call does.
// 0x08AFA498 (a0 = object): 0x08B52A48(a0 + 0x2C); v0 = (0 < result) unsigned.
// 0x08AFA6AC: the same through 0x08B52D24.

// --- tail calls: the arguments are in place at the jump, the frame is gone --------------------------

// 0x08C76328 (a0 = base, a1 = from, a2 = to, a3 = object): a3 = *a3, t0 = word(a3 - 0xC),
// a2 = a2 - a1 and a1 = a1 - *a0 (the subtraction sits in the `j`'s delay slot), then 0x08C75FF8.
// 0x08869CCC (a0 = holder, a1 = value): store a1 at +0 of the object the word at a0+4 points to, then
// 0x0886C12C(object + 0x4238, 0, the stored word); v0 = that object.
// 0x08869CE8: the same with the store and the value at +4 of that object and a1 = 1.
// 0x088A258C (a0 = table holder, a1 = index, a2 = value): a0 = word(a0+4) + index * 124 (the
// `sll 7` minus `sll 2`), a1 = value, then 0x088A2544.
// 0x08AC3340: the object held by the global 0x08CFFCB0; zero answers v0 = 0 and returns, otherwise
// the global is cleared in the `j`'s delay slot and the object goes to 0x08AC3324.
// 0x08B0B34C (a0 = holder, a1 = output, a2 = second output): v0 = 0; a null word at +4 returns,
// otherwise 0x08B0B2E0(member, a1, a2), which writes the +4 word at a1 and (when not null) the +8
// word at a2.
// 0x088E46BC (a0 = pointer to the object): the object's vtable slot 0x7C, called with the object as
// a0, a2 = a3 = t0 = 0 and t1 = -1; v0 is the vtable word the asm loads.
// 0x08A66F3C (a0 = object): tag byte 0x25 at +4, vtable 0x08CD2E58 at +0, the tag word reloaded and
// its upper three bytes cleared by `ins`, then 0x08A75D04(object + 8, a1).

} // namespace
} // namespace new_batch_main_171
} // namespace gt::game

#define MAIN171(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_171::name, gt::ReturnKind::kind)

// ---- from main-session batch 172 (draft 05ecf3d2ca19df3a7054959bfbe438e5938347e6) ----
// Main-session batch 172: thirty small emitted functions that no src/ file registers, written by hand from
// `tools/disasm` as structured C. They are the shapes the compiler emits per class, which the earlier attempts could not
// verify because the synthetic cases had no usable inputs:
//   - constructors that store their class's vtable and chain their members' initialisers (0x08A21A4C, 0x08A61240,
//     0x0880BEF8, 0x08A66C60), destructors that store the vtable, destroy one member and finish the base in a tail
//     call (0x089C6B20/0x089C6B58, 0x08BF97A4, 0x08BF97DC, 0x08C3D818, 0x089B4D50),
//   - the four throw helpers (0x08B5A960, 0x08B5A994, 0x08B5A9C8, 0x08B5A9FC): allocate the exception object, store its
//     vtable and hand it to 0x08B62498 (__cxa_throw-shaped, never returns),
//   - four `as class` holder casts (0x08999AD4, 0x08A1C370, 0x08A23C8C, 0x08AB57A4),
//   - single entry points: a thread body that loops forever (0x08AD093C), a stack-block thunk (0x08B2ECAC), a global
//     release (0x08B10348), a vtable-slot float getter (0x0889A01C), a virtual float dispatch (0x08927B84).
// `v0` is what the asm leaves at every exit: a result, the last call's result, the loaded constant, or (for a tail
// call) the value it had at the jump. Delay slots are read as "before the branch or call". A `jal` whose return address
// is the next function's entry starts a callee that never returns (0x08B62498), so the throw helpers just end there.
// No names: none has evidence. Input shapes for the synthetic generator (one line per address that dereferences an
// argument or a global, config/synth_shapes.txt format) were written for this batch by the drafting session.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_172 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using Runtime = psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call: the arguments go in a0-a3/t0-t3 and stay there (so the next call, which the asm gives no argument
// registers, passes them on), and v0, v1 and f0 afterwards are the callee's, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

constexpr u32 kEmptyHolder = 0x08CF6ED8u;  // a holder that holds nothing (the as-class casts reset to it)
constexpr u32 kThrow = 0x08B62498u;        // (exception, type_info, destructor): noreturn, its return address is the next function
constexpr u32 kNewException = 0x08B61E98u; // (size) -> a new exception object

// The `as class` casts: reset the output holder to the shared empty holder with `copy`, then that class's checked
// assignment `cast(out, source)` finishes in a tail call. v0 at the jump is the copy's result.
void as_class(Runtime &rt, AllegrexContext &ctx, u32 copy, u32 cast) {
    GuestFrame frame(ctx, 0x10u);
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    call_set(rt, ctx, copy, {out, kEmptyHolder});
    tail_call(ctx, cast, {out, source});
}

// Destructor of a class whose own work is one member: reset the vtable, destroy the member at `offset`, then the base
// destructor in a tail call. v0 at the jump is the member destructor's result.
void destroy_member(Runtime &rt, AllegrexContext &ctx, u32 table, u32 offset, u32 member_destroyer, u32 base) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, table);
        call_set(rt, ctx, member_destroyer, {self + offset});
    }
    tail_call(ctx, base, {self});
}

// The same with one more step before the tail: destroy the member, release the object itself (its second virtual),
// then the deallocation finishes.
void destroy_member_then_release(Runtime &rt, AllegrexContext &ctx, u32 table, u32 offset, u32 member_destroyer,
                                 u32 release, u32 deallocate) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, table);
        call_set(rt, ctx, member_destroyer, {self + offset});
        call_set(rt, ctx, release, {self});
    }
    tail_call(ctx, deallocate, {self});
}

// A throw helper: allocate the exception object, store its vtable and throw it. The throw never returns, so nothing
// follows it (v0 is the throw's, which is never read).
void throw_exception(Runtime &rt, AllegrexContext &ctx, u32 table, u32 type_info, u32 destructor) {
    GuestFrame frame(ctx, 0x10u);
    const u32 exception = call_set(rt, ctx, kNewException, {4u});
    put(rt, exception, table);
    call_set(rt, ctx, kThrow, {exception, type_info, destructor});
}

// ---- 0x08AD093C ----
// A thread body: two initialisers run, the second's result goes to 0x08B344E0 (its a0 sits in that call's delay
// slot), and the last call repeats forever (the `j` jumps back to this function's own `jal`). It never returns, so
// nothing follows the loop. Each round's a0 is what the previous call left in the original, which a decompiled caller
// cannot see: the argument registers keep what this body last passed, as a callee that preserves them would.

// ---- 0x08A21A4C ----
// Constructor: vtable 0x08CD0808 at +0 (in the first call's delay slot), 0x08A2159C(this), then 0x08A780B0(this).

// ---- 0x08ACEFD4 ----
// 0x08B5A344(0) and 0x08AF4EA8(this + 0xFC) run, then 0x08B599E0(1) finishes (the argument is loaded before the frame
// is popped).

// ---- 0x08B2ECAC ----
// A 0x20-byte block at sp (a0, a1 and a2 at +4, +8 and +0xC) goes to 0x08B2E930 through the exception-frame thunk
// 0x08B2EBE4; the word the callee leaves at the block's start is returned.

// ---- the throw helpers ----
// Each allocates 4 bytes, stores its class's vtable and throws (0x08B62498: (exception, type_info, destructor)).

// ---- 0x08BEFE30 ----
// 0x0896418C(this, 0), then the word at the absolute address 0x10 (the original's `lw $v1, 0x10($zero)`) is stored at
// this + 0x10; v0 = this.

// ---- 0x0889A01C ----
// (a0 = a float out slot, a1 = an owner.) holder = *(a1 + 0xB04), object = *holder; the virtual at object's vtable
// +0x6C, called with a0 = holder and a1 = object, answers a float that is stored at *a0. Registered Float, as batch
// 149 had it (the value is f0; v0 is the callee's).

// ---- the member-only destructors ----

// ---- 0x08ABCE2C ----
// An initializer: 0x08ABC650(), 0x08ABC318(0x08CB438C, 1), its result stored at 0x08CFFAA8 (in the next call's delay
// slot), 0x08ABBC10(), then 0x08ABCDE0() finishes. The two calls that set no a0 run with what the previous callee left
// there, which a decompiled caller cannot see: it passes the a0 it received instead.

// ---- 0x08B10348 ----
// Release the global pointer at 0x08D4749C (both accesses are `lui $s0, 0x7` relative in the original), clear it, and
// return the word at 0x08D47498.

// ---- 0x08B61B90 ----
// *a0 = 0; 0x08B35FD8(a1, 0x08CB5B14) (a string comparison) answers; when it is non-zero the message at 0x08CB5B1C goes
// to the throw-shaped helper 0x08B5AFDC, whose own path loops in 0x08B61BC8 (so the found path cannot be compared).

// ---- 0x0880BEF8 ----
// Releases the holders at this + 0x208, + 0x30 and + 0x28, then 0x08B28DC4(this) finishes.

// ---- 0x08ACC944 ----
// 0x08ACC6B4(this) (it tail-jumps to 0x08ACC640 with a0 = *this) answers; zero continues in 0x08ACC93C(this), anything
// else is returned as it is.

// ---- 0x08B0EBF0 ----
// Five initializers with the caller's a0, then 0x08B0E9DC(a0) finishes.

// ---- the `as class` casts ----
// (a0 = the output holder, a1 = the source holder.)

// ---- 0x08A61240 ----
// vtable 0x08CD2468 at +0; 0x08C1F510(this + 0x18), 0x08A5B9EC(this + 0x14), then 0x08A780B0(this).

// ---- 0x08BF97DC ----
// vtable 0x08CCED68 at +0; the member at +0x1C is destroyed, then 0x089FD82C(this) and 0x08B64654(this).

// ---- 0x08C3D818 ----
// vtable 0x08CD6A18 at +0; the member at +0xA8 is destroyed (0x08B28BE0 tail-jumps to 0x08B346B4), 0x08AC0194(this)
// runs, then 0x08B64654(this).

// ---- 0x08927B84 ----
// (f12 and f13 = two floats; a0-a3 go to the lookup unchanged.) 0x08927120(a0-a3, f12, f13) answers an object; its
// vtable slot 0x38=(object, f12, f13) finishes as a tail call, with the same two floats (kept in f20/f21 over the
// lookup). v0 at the jump is the lookup's result; the jump's v1 is the object's vtable word.

// ---- 0x089378D4 ----
// 0x0893641C(a0, a1, a2) answers (a name/key-table lookup: it reads *(a2) and compares a0/a1 with two globals),
// 0x08936944(this, that) stores the class index it finds at this + 8, then 0x089377C4(this, a2) finishes.
// tools.arg_reads: 0x0893641C's a3 is written (a3 = 0) on the only path that reaches its first a3 read, so not passing
// it is harmless.

// ---- 0x089B4D50 ----
// Two vtable words (0x08CCB198 at +0 and, in the call's delay slot, 0x08CCB3D4 at +0x38); the holder at +0x22C is
// released, then 0x089E2430(this).

// ---- 0x08A66C60 ----
// 0x08A5BC14(0x14) (an allocator: 0x08B2B4D8(0x10, 0x14)) answers an object, 0x08A66C34(object, a0) builds it, and the
// object itself is returned.

} // namespace
} // namespace new_batch_main_172
} // namespace gt::game

#define NEW172(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_172::name, gt::ReturnKind::kind)

// ---- from main-session batch 173 (draft 019a24c883fba137b3a664861ba006a59052c863) ----
// Main-session batch 173: functions an earlier draft left unverified because the synthetic generator had no useful
// inputs for them (hot_leaves 0x08AD0900 / 0x08ACB500, hot_batch_135 / 148 / 153, hot_batch_108, new_batch_main_4 and
// the 0x08B843xx/0x08B32950 shapes). Structured C from `tools.disasm`. These are two- and three-line wrappers plus a
// handful of constructors/setters:
//   * constructors that store a vtable, call two member constructors and store the final vtable;
//   * a VFPU record copy (four lv.q / eight svl-svr.q);
//   * loop destructors, `this`-reassign setters and checked forwarders whose a0 holds `this` and whose +4 word is the
//     real object (a null one trips the empty assert at 0x08CB30B0);
//   * a graphics-state reset, two container-view builders and two table-driven getters.
// No names: none has evidence. DRAFT ONLY: the differential gate has not run yet.
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main173.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_173 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ---- 0x08AD0900: 0x08B1A8BC(0x08AD093C); 0x08B2ECAC(0x08CB4A18, 0x08AD08D8, 0); tail 0x08C7A8C0(that). ----

// ---- 0x08B32950: self = a0; *self = 0x08CDA730; 0x08B3252C(self); 0x08B31918(self + 0x18); *self = 0x08CDA7A8;
// v0 = 0x08CDA7A8. ----

// ---- 0x08B567B0: the 0x40-byte record selected by a0->+0xD10 at a0 + 0xD00 is copied to a1 (a column a row at a time,
// svl/svr); v0 = a0 + the index * 4. ----

// ---- 0x08B8436C: when the global word 0x08D740F8 is 1, v0 = 0x08C7B0B8(0x08D74100, 0x08042100, 1); otherwise
// v0 = 0x08042100. ----

// ---- 0x08B84324: when the global word 0x08D740F8 is 1, v0 = 0x08C7B0C8(0x08D74100, a0, 0x08042100, 1); otherwise
// v0 = 0x08042100. ----

// ---- 0x08B843B0: as 0x08B84324 with 0x08C7B0E8. ----

// The four loop destructors: `destroy` runs on every word from a0 up to (not including) a1; v0 is the last call's.
void destroy_range(Runtime &rt, AllegrexContext &ctx, u32 destroy) {
    GuestFrame frame(ctx, 0x10u);
    const u32 end = ctx.gpr[5];
    for (u32 p = ctx.gpr[4]; p != end; p += 4u) call(rt, ctx, destroy, {p});
}

// The four `this` reassigners: value = getter(this); setter(&local, value) moves it into the local; release it; then the
// local is destroyed. -> v0 is the destructor's result. The local starts at sp + 0.
void name_assign(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 setter) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 value = call(rt, ctx, getter, {self});
    call(rt, ctx, setter, {frame.at(0u), value});
    if (self != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// The checked forwarders: object = this->+4; a null one is reported through the empty assert at 0x08CB30B0; then the
// original tail-calls `target` with (object, a1) after popping its frame.
void forward_checked(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    }
    tail_call(ctx, target, {object, argument});
}

// ---- 0x08ACB500: 0x08ACB4F8(this); when this->+4 exists, call its vtable word 0 with (object, *this) and clear both
// words. v0 is the last call's. ----

// ---- 0x08B590D0: resets the graphics library's state — 0x08C7AC48(0), then 0x08C7AC20(word(0x08D6CE00 + 0x34), 0)
// when that word is set, and the word is cleared. v0 is that call's result, or 0. ----

// ---- 0x08C754BC (a2 = container, a3 = count, t0 = limit): object = *container; size = object[-0xC]; when size < count
// the original reports it through 0x08B5AEDC (which does not return), otherwise it tail-calls 0x08C752BC(a0, a1,
// object + count, min(limit, size - count)). ----

// ---- 0x08C762D4 (a3 = container, t0 = count, t1 = limit): as 0x08C754BC with a five-argument tail call to
// 0x08C75FF8. ----

// ---- 0x088B13CC: builds the block {0x08CC3020, 7, a1} on the stack and calls the object's vtable word 0x30 with
// (object, object->+4, block); v0 is that call's. ----

// The singleton accessors: getter(&guard) fills a guard object on the stack; word(guard) is the object; a null one trips
// the empty assert; `action` runs on the object and the guard's destructor releases it. v0 is the destructor's result.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};
void singleton_action(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 assert_string, u32 action) {
    SavedS0 saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, getter, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_string});
    call(rt, ctx, action, {object});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace
} // namespace new_batch_main_173
} // namespace gt::game

#define NEWMAIN173(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_173::name, gt::ReturnKind::kind)

// ---- from main-session batch 174 (draft 5db145fd62e3d95459000c032ea38ef6f006891a) ----
// Main-session batch 174: 30 short functions written by hand from `tools.disasm` as structured C (draft, not yet
// verified by the differential gate). Every one of them is one of two shapes:
//   * 28 singleton-under-guard accessors (0x089A53B0 .. 0x08A3F7AC): the same 0x20-byte prologue (s0 and ra saved, a
//     guard holder at sp). A maker fills the guard; the object is the holder's word; a null object reports through
//     0x08A5BB7C (an empty `jr $ra` in this build) with a message constant and the action still runs on it; then
//     0x08A5B9EC releases the holder. v0 is the release's result.
//   * 2 destructors (0x08A357FC, 0x08A8123C): a 0x10-byte frame, the vtable word stored at +0, three member holders
//     released (plus one member pair released for 0x08A8123C), then a tail call to 0x08A780B0 with the object.
// Each body keeps its own `GuestFrame` (the size the original's prologue allocates, checked by tools.frame_audit).
// tools.sp_loads lists the 28 accessors' `lw $s0, 0x0($sp)`: that is the guard's word, modelled in held_object_action
// as `word(rt, frame.at(0u))`; the destructors' `lw s0, 0x0(sp)` is the saved-s0 restore.
// tools.arg_reads sees none of these calls (they go through the local `call()`), so the callee heads were read by
// hand: each maker reads a0 (the guard) and a1 (the native's self, which goes through untouched); every action, the
// null report and both releases read only a0; 0x08C28648 takes a0 and the a1 this body passes.
// The func_ names stay: where config/symbol_addrs.txt records which Adhoc native registers the address, the comment
// above the body names it and cites that registration (evidence, not a guess); the address takes the name only when
// a subsystem owns it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_174 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result, as it does after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0 is callee-saved: the original keeps the object in it across the calls and restores the caller's value at the
// end (lw s0, 0x10(sp) in the accessors, 0x0(sp) in the destructors), so the visible exit state has the entry s0 back.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};

// The null report every accessor calls: 0x08A5BB7C is `jr $ra; nop` in this build (the message is ignored).
inline constexpr u32 kReportNull = 0x08A5BB7Cu;
// The holder release: 0x08A5B9EC releases word(holder) through 0x08A5B970, or does nothing for a null holder;
// v0 = the release's result (the holder's word when null).
inline constexpr u32 kReleaseHolder = 0x08A5B9ECu;

// The guard accessor: maker(guard) fills the holder at frame.at(0) (a1, the native's self, goes in as it came); the
// object is the holder's word; a null one reports and the action still runs on it; then the holder is released.
// v0 = the release's result, the last call's.
void held_object_action(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 maker, u32 message, u32 action,
                        u32 action_offset) {
    SavedS0 saved(ctx);
    const u32 holder = frame.at(0u);
    call(rt, ctx, maker, {holder});
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, kReportNull, {message});
    call(rt, ctx, action, {object + action_offset});
    call(rt, ctx, kReleaseHolder, {holder});
}

// --- 0x089A53B0: MRootWindow::setPreloadAfterRealized (adhoc native, registrar 0x383108) ---
// --- 0x089BF92C: MMovieFace::clearKey (adhoc native, registrar 0x383108) ---
// --- 0x089C11D0: MMovieFace::unload (adhoc native, registrar 0x383108) ---
// --- 0x089C2278: MMoveActor::resetGeometry (adhoc native, registrar 0x383108) ---
// --- 0x089C22C4: MMoveActor::doFlip (adhoc native, registrar 0x383108) ---
// --- 0x089C5CB8: MManager::finishProject (adhoc native, registrar 0x383108) ---
// --- 0x08A146EC: MMenuGameObjectManager::finalize (adhoc native, registrar 0x383108) ---
// --- 0x08A14FF0: MMenuGameObjectManager::initialize (adhoc native, registrar 0x383108) ---
// --- 0x08A20D48: MStreamPlayer::unload (adhoc native, registrar 0x383108) ---
// --- 0x08A23D78: MEngineSound::stop (adhoc native, registrar 0x383108) ---
// --- 0x08A23DC4: MEngineSound::play (adhoc native, registrar 0x383108) ---
// --- 0x08A34404: MThread::join (adhoc native, registrar 0x383108) ---
// --- 0x08A34450: MThread::start (adhoc native, registrar 0x383108) ---
// --- 0x08A355FC: MSound::unload (adhoc native, registrar 0x383108) ---
// --- 0x08A35694: MSound::stopStream (adhoc native, registrar 0x383108) ---
// --- 0x08A39230: MProgress::warp (adhoc native, registrar 0x383108) ---
// --- 0x08A3927C: MProgress::complete (adhoc native, registrar 0x383108) ---
// --- 0x08A3ABF4: MMusic::unload (adhoc native, registrar 0x383108) ---
// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CDB8: MMonitor::puls2 (adhoc native, registrar 0x383108) ---
// --- 0x08A3CE04: MMonitor::wait2 (adhoc native, registrar 0x383108) ---
// --- 0x08A3CE50: MMonitor::clear2 (adhoc native, registrar 0x383108) ---
// --- 0x08A3CE9C: MMonitor::pulsAll (adhoc native, registrar 0x383108) ---
// --- 0x08A3CEE8: MMonitor::puls (adhoc native, registrar 0x383108) ---
// --- 0x08A3CF34: MMonitor::wait (adhoc native, registrar 0x383108) ---
// --- 0x08A3CF80: MMonitor::unlock (adhoc native, registrar 0x383108) ---
// --- 0x08A3CFCC: MMonitor::trylock (adhoc native, registrar 0x383108) ---
// --- 0x08A3D018: MMonitor::lock (adhoc native, registrar 0x383108) ---
// --- 0x08A3F7AC: MGamePort::update (adhoc native, registrar 0x383108) ---

// 0x08A357FC (a0 = object): a destructor in two vtable runs — vtable 0x08CCE588 stored at +0 (the first jal's delay
// slot), the base destructor 0x08A35114, the three holder members at +0x1C, +0x18, +0x14 released in that order
// (0x08A5B9EC), then a tail call to 0x08A780B0 with the object. Identical body to 0x08A35848.

// 0x08A8123C (a0 = object): a destructor — vtable 0x08CB8798 at +0, the members at +0x30 and +0x2C released
// (0x08A5B9EC), then 0x08C28648(self + 0x14, word(self + 0x1C)); the word is loaded in the call's delay slot, before
// it, from a0 = self + 0x14 (a0 + 8). Ends in a tail call to 0x08A780B0 with the object.

} // namespace
} // namespace new_batch_main_174
} // namespace gt::game

#define MAIN174(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_174::name, gt::ReturnKind::kind)

