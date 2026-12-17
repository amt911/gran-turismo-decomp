// New batch main 918: the small wrappers, thunks and tail-call adapters of the main session's list, written by hand from
// `tools.disasm`. Most of them hand an argument taken from a member or a global straight to the callee; four are the
// teardown chain (0x08B64564 → 0x08B77B04 → 0x08B35530, whose `break 0` is a trap, so no case can return from them) and
// four are the self-recursive 0x08B52A48 group, left unregistered for the same reason.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate;
// drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_918 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// 0x08ACC8D8 (a0 = object, a1, a2): 0x08ACC704(*a0, 1, a1, 0, a2) — the asm's `j`, with a2 moved to t0 in the delay slot.

// 0x08B64564 (a0 = a function pointer): calls it, then 0x08B77B04, which never returns (it ends at 0x08B35530's trap).

// 0x08B6459C: calls the handler the global 0x08CE0E54 holds, through 0x08B64564 (no return, the chain above traps).

// 0x08B645B4 (a0 = a function pointer): calls it, then the registered handler through 0x08B6459C.

// 0x08B77B04: 0x08B35530(6) — a `break 0` trap, so the 0x08B77654(1) after it only runs if a host answers the trap.

// 0x08C76328 (a0, a1, a2, a3 = a record whose first word is a table): 0x08C75FF8(a0, a1 - *a0, a2 - a1, *a3, *(*a3 - 0xC)).

// 0x08869CCC (a0 = object, a1 = a word): stores a1 in the block at +4 and calls 0x0886C12C(block + 0x4238, 0, *block).

// 0x08869CE8: the same block, its second word, and 1 as the second argument.

// 0x088750E4 (a0 = object holding a pointer): 0x08875CD0(*a0).

// 0x0888FBF8: 0x0888F558(a0..a3) with a zero in the stack argument slot at sp+0.

// 0x08892084 (a0 = object holding a pointer): 0x08891F04(*a0).

// 0x088A258C (a0 = object, a1 = a record index, a2): 0x088A2544(*(a0 + 4) + a1 * 124, a2), the stride split into a1*128 - a1*4.

// 0x08ACBBF4: 0x08ACBBA8(*a0).

// 0x08ACC624: 0x08ACC5DC(*a0).

// 0x08ACCD54 (a1 = object with the words at +0xB0 / +0xB8, a3 = a record): 0x08C7AD78(*(a1 + 0xB0), *(a1 + 0xB8), a2, *a3); v0 = a1.

// 0x08B14708: 0x08B144F0(a0..a3).

// 0x08B52A48: its `jal` targets its own entry, so it recurses until the stack dies; no case can compare it.

// 0x08B52D24: the same, through 0x08B52A48.

// 0x08860FD8 (a0 = object): 0x08860C80(*a0, a1, a2, -1).

// 0x0888FBD8: 0x0888F558(a0..a3) with 1 in the stack argument slot at sp+0 (v0 holds 1 on entry, the callee's result after).

// 0x088E46BC (a0 = object): the virtual at +0x7C of the vtable in *a0, with a0 = *a0, a2 = a3 = t0 = 0 and t1 = -1.
void func_088E46BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = word(rt, ctx.gpr[4]);
    const u32 table = word(rt, self);
    const u32 target = word(rt, table + 0x7Cu);
    ctx.gpr[2] = table;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {self, ctx.gpr[5], 0u, 0u, 0u, 0xFFFFFFFFu});
}

// 0x08930844: 0x089306DC(1, 0).

// 0x08A1C0FC: 0x08B2D584(a0..a3), and v0 = 0 whatever it answered.

// 0x08AC3340: the pending pointer in the global 0x08CFFCB0 (v0 = 0 when there is none) goes to 0x08AC3324; the global is
// cleared in the jump's delay slot.

// 0x08AE30C0 (a0 = object): 0x08ADA9A0 takes the signed half at +0x1C, v0 is the first byte of its answer.

// 0x08AFA498 (a0 = object): v0 = (0x08B52A48(a0 + 0x2C) != 0), the `sltu v0, zero, v0` of the asm.

// 0x08AFA6AC: the same through 0x08B52D24.

// 0x08B0B34C (a0 = object): 0x08B0B2E0(word at +4) when it is set; otherwise v0 = 0 with v1 holding that word.
void func_08B0B34C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = member;
    if (member == 0u) return;
    tail_call(ctx, 0x08B0B2E0u, {member, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// 0x08805AF8: 0x08B19F60(0x08B19FA4(a0..a3)), then the frame is popped and the work goes on in the tail call 0x08805C0C.

// 0x08874BE0 (a0 = object with two pointers at +8 / +0xC, a1): 0x08874820(*(a0 + 0xC), *(a0 + 8), a1), the old a1 moved to a2.
} // namespace
} // namespace new_batch_main_918
} // namespace gt::game

#define NEW918(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_918::name, gt::ReturnKind::kind)
// The teardown chain ends at 0x08B35530's `break 0` and the 0x08B52A48 group recurses into itself: neither returns, so no
// synthetic case can compare them (the same reason hot_batch_172 left 0x08AFA498 and 0x08B0B34C out).
NEW918(0x088E46BCu, func_088E46BC, Word);
NEW918(0x08B0B34Cu, func_08B0B34C, Word);
