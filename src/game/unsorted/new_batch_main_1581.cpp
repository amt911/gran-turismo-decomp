// New batch (main session 1581): function-local static registration guards and one vtable probe, written as structured C
// from `tools.disasm`. Every body keeps the original's exits (`v0` on each path), the call order and the call's delay
// slot, and a callee-saved register the original keeps a value in is a plain local here.
// Input shapes for the synthetic generator: /home/andres/repos/gt-ops/shapes/shapes_main1581.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1581 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0`, `v1`, `f0` and `a1` hold what the callee left, as after the original's `jal`.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}

// A function-local static's one-time guard (0x08BAD4C8 and its 28 twins): `lb a1, flag` gates construction. When the
// flag is zero, 0x08B6441C is called with the flag's address; if it answers non-null the destructor entry `ctor` is
// stored in `slot` and 0x08B64494 runs with the same a0. The answer is `slot` on every path (v0 = s1), and a1 is the
// flag byte on the untouched path, the last callee's otherwise.
u32 static_guard(Runtime &rt, AllegrexContext &ctx, u32 flag, u32 slot, u32 ctor) {
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = slot;
    const s32 guard = static_cast<std::int8_t>(rt.memory().load8(flag));
    ctx.gpr[5] = static_cast<u32>(guard);
    if (guard == 0) {
        if (call_result(rt, ctx, 0x08B6441Cu, {flag}).v0 != 0u) {
            put(rt, slot, ctor);
            call_result(rt, ctx, 0x08B64494u, {flag});
        }
    }
    ctx.gpr[2] = answer;
    return answer;
}

// 0x088E5750 (a0 = holder): the word at a0's +0 is an object whose vtable slot 0x38 is called. A zero answer, a zero
// byte at +0x523, a +0x548 word of -1, or a +0x548 / +0x54C mismatch each answer 1; otherwise +0x550 decides (0 when
// the signed word is below 2). v1 is the +0x548 word on the paths that read it, and a1 equals v0 on every exit.

void func_08BAD4C8(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D75F08u, 0x08D75F10u, 0x08CC2560u); }
void func_08BADDD4(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D75F18u, 0x08D75F20u, 0x08CC28B0u); }
void func_08BAE140(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D75F28u, 0x08D75F30u, 0x08CC2C00u); }
void func_08BAE848(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D75F38u, 0x08D75F40u, 0x08CC2EA8u); }
void func_08BB8624(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D75FE8u, 0x08D75FF0u, 0x08CC3748u); }
void func_08BB9078(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D76008u, 0x08D76010u, 0x08CC3B78u); }
void func_08BB92DC(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D76018u, 0x08D76074u, 0x08CC3C28u); }
void func_08BBA984(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D76138u, 0x08D76148u, 0x08CC4060u); }
void func_08BBA9FC(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D76140u, 0x08D7614Cu, 0x08CC4090u); }
void func_08BBB880(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D76150u, 0x08D76158u, 0x08CC40E0u); }
void func_08BBCFBC(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D761B0u, 0x08D76448u, 0x08CC43A0u); }
void func_08BCF75C(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D76988u, 0x08D76990u, 0x08CC5370u); }
void func_08BDB0DC(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D769E8u, 0x08D769F0u, 0x08CC56D8u); }
void func_08BDB154(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D769E0u, 0x08D769F4u, 0x08CC5708u); }
void func_08BDFF18(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D76A18u, 0x08D76A20u, 0x08CC6768u); }
void func_08C190E4(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77108u, 0x08D77110u, 0x08CD0D58u); }
void func_08C191B4(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77118u, 0x08D77120u, 0x08CD0D88u); }
void func_08C192B0(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77128u, 0x08D77130u, 0x08CD0DB8u); }
void func_08C1A8F0(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77148u, 0x08D77150u, 0x08CD1E00u); }
void func_08C1B714(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77170u, 0x08D77178u, 0x08CD1E80u); }
void func_08C3CB88(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77198u, 0x08D771A0u, 0x08CD6660u); }
void func_08C3D510(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D771A8u, 0x08D771B0u, 0x08CD6940u); }
void func_08C3D748(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D771C8u, 0x08D77238u, 0x08CD69E8u); }
void func_08C3D898(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77240u, 0x08D77248u, 0x08CD6A70u); }
void func_08C3D9E8(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77250u, 0x08D77258u, 0x08CD6AF8u); }
void func_08C3DC4C(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77260u, 0x08D77268u, 0x08CD6CF0u); }
void func_08C3F108(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77270u, 0x08D77278u, 0x08CD7018u); }
void func_08C49BB0(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77330u, 0x08D77338u, 0x08CD79B0u); }
void func_08C4C62C(Runtime &rt, AllegrexContext &ctx) { static_guard(rt, ctx, 0x08D77340u, 0x08D77348u, 0x08CD7B20u); }

} // namespace
} // namespace new_batch_main_1581
} // namespace gt::game

#define NEW1581(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1581::name, gt::ReturnKind::kind)
NEW1581(0x08BAD4C8u, func_08BAD4C8, Word);
NEW1581(0x08BADDD4u, func_08BADDD4, Word);
NEW1581(0x08BAE140u, func_08BAE140, Word);
NEW1581(0x08BAE848u, func_08BAE848, Word);
NEW1581(0x08BB8624u, func_08BB8624, Word);
NEW1581(0x08BB9078u, func_08BB9078, Word);
NEW1581(0x08BB92DCu, func_08BB92DC, Word);
NEW1581(0x08BBA984u, func_08BBA984, Word);
NEW1581(0x08BBA9FCu, func_08BBA9FC, Word);
NEW1581(0x08BBB880u, func_08BBB880, Word);
NEW1581(0x08BBCFBCu, func_08BBCFBC, Word);
NEW1581(0x08BCF75Cu, func_08BCF75C, Word);
NEW1581(0x08BDB0DCu, func_08BDB0DC, Word);
NEW1581(0x08BDB154u, func_08BDB154, Word);
NEW1581(0x08BDFF18u, func_08BDFF18, Word);
NEW1581(0x08C190E4u, func_08C190E4, Word);
NEW1581(0x08C191B4u, func_08C191B4, Word);
NEW1581(0x08C192B0u, func_08C192B0, Word);
NEW1581(0x08C1A8F0u, func_08C1A8F0, Word);
NEW1581(0x08C1B714u, func_08C1B714, Word);
NEW1581(0x08C3CB88u, func_08C3CB88, Word);
NEW1581(0x08C3D510u, func_08C3D510, Word);
NEW1581(0x08C3D748u, func_08C3D748, Word);
NEW1581(0x08C3D898u, func_08C3D898, Word);
NEW1581(0x08C3D9E8u, func_08C3D9E8, Word);
NEW1581(0x08C3DC4Cu, func_08C3DC4C, Word);
NEW1581(0x08C3F108u, func_08C3F108, Word);
NEW1581(0x08C49BB0u, func_08C49BB0, Word);
NEW1581(0x08C4C62Cu, func_08C4C62C, Word);
