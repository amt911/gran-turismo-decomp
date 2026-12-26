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

// --- the fatal-path wrappers: jalr a0, then 0x08B77B04, no epilogue ----------------------------------

// 0x08B64564 (a0 = the function to run): a 0x10-byte frame, s0 spilled to sp in the jalr's delay
// slot, a0 invoked through the register with itself as its first argument, then 0x08B77B04.
// 0x08B6459C: a0 = the word at 0x08CE0E54 (a function pointer the game stores there), then
// 0x08B64564. The frame is 0x10 bytes and the epilogue never runs either.
// 0x08B645B4 (a0 = the function to run): the same wrapper with no spill, then 0x08B6459C.
// 0x08B77B04: 0x08B35530(6) (a trap stub: `break 0`), then 0x08B77654(1); the epilogue is gone, so
// the binary's next instructions would run if either returned.

// --- single-dereference forwarders: lw a0, 0(a0) in the jal's delay slot ----------------------------

// --- plain forwarders: a frame, one call, the epilogue ---------------------------------------------

// --- the self-call: 0x08B52A48 ----------------------------------------------------------------------

// 0x08B52A48: 0x10-byte frame, ra spilled, `jal` to its own entry with a nop delay slot. Nothing can
// follow it; the reference loops here (the jal resolves to a label of the same function) until the
// guest stack runs out, which is what the jump models without exhausting the host stack.
// 0x08B52D24: the same frame and a jal to 0x08B52A48, which never returns; the epilogue's `jr ra`
// would hand the caller the callee's v0, exactly what the tail call does.
// 0x08AFA498 (a0 = object): 0x08B52A48(a0 + 0x2C); v0 = (0 < result) unsigned.
// 0x08AFA6AC: the same through 0x08B52D24.

// --- tail calls: the arguments are in place at the jump, the frame is gone --------------------------

} // namespace
} // namespace new_batch_main_171
} // namespace gt::game

#define MAIN171(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_171::name, gt::ReturnKind::kind)
