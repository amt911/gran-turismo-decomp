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
void func_088750E4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08875CD0u, {word(rt, ctx.gpr[4])});
}
// 0x08892084 (a0 = pointer to the object): 0x08891F04(*a0); v0 = its result.
void func_08892084(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08891F04u, {word(rt, ctx.gpr[4])});
}
// 0x08ACBBF4 (a0 = pointer to the object): 0x08ACBBA8(*a0); v0 = its result.
// 0x08ACC624 (a0 = pointer to the object): 0x08ACC5DC(*a0); v0 = its result.
// 0x08860FD8 (a0 = pointer to the object, a1 = index): 0x08860C80(*a0, a1, a2, -1); v0 = its result.
void func_08860FD8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[7] = 0xFFFFFFFFu;  // a3 = -1, set before the jal
    call_set(rt, ctx, 0x08860C80u, {word(rt, ctx.gpr[4]), ctx.gpr[5], ctx.gpr[6], 0xFFFFFFFFu});
}

// --- plain forwarders: a frame, one call, the epilogue ---------------------------------------------

// 0x08B14708: 0x08B144F0(a0) with the caller's own a0; v0 = its result.
// 0x08930844: 0x089306DC(1, 0); v0 = its result.
void func_08930844(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x089306DCu, {1u, 0u});
}
// 0x08A1C0FC: 0x08B2D584(), then v0 = 0.
// 0x08AE30C0 (a0 = object, a1 = second argument): 0x08ADA9A0(signed half at a0+0x1C, a1), then
// v0 = the unsigned byte at the record it answers.
void func_08AE30C0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const s16 index = static_cast<s16>(rt.memory().load16(ctx.gpr[4] + 0x1Cu));
    const u32 record = call_set(rt, ctx, 0x08ADA9A0u, {static_cast<u32>(static_cast<s32>(index)), ctx.gpr[5]});
    ctx.gpr[2] = rt.memory().load8(record);
}
// 0x08B31960: 0x08C7B1F8(); the `xori v0, v0, 1; sltiu v0, v0, 1` pair answers v0 == 1.
// 0x08B61F9C: 0x08B7E89C(2, 0x08CB5B50, 0x1B) (a forwarder into 0x08B778B0), then the fatal
// 0x08B6459C; no epilogue.
// 0x08B645CC: a0 = the word at 0x08CE0E08 (another function pointer), 0x08B645B4(a0); then
// v0 = the old word at 0x08CE0E54 and that global receives a0. The wrapper does not return, so the
// epilogue's two instructions are unreachable in the binary as well.
// 0x0888FBF8 (a0-a3, t0-t3 and a ninth argument on the stack): 0x0888F558 with the ninth argument
// (stored at sp in the jal's delay slot) zero. The callee saves all eight argument registers, so they
// are passed through unchanged.
void func_0888FBF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0), 0u);
    call_set(rt, ctx, 0x0888F558u,
             {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
}
// 0x0888FBD8: the same with the ninth argument 1 (v0 = 1 is built before the frame and moved to sp).
void func_0888FBD8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0), 1u);
    call_set(rt, ctx, 0x0888F558u,
             {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
}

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
void func_088A258C(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 4u);
    const u32 index = ctx.gpr[5];
    const u32 entry = base + (index << 7) - (index << 2);
    ctx.gpr[2] = base;
    tail_call(ctx, 0x088A2544u, {entry, ctx.gpr[6]});
}
// 0x08AC3340: the object held by the global 0x08CFFCB0; zero answers v0 = 0 and returns, otherwise
// the global is cleared in the `j`'s delay slot and the object goes to 0x08AC3324.
// 0x08B0B34C (a0 = holder, a1 = output, a2 = second output): v0 = 0; a null word at +4 returns,
// otherwise 0x08B0B2E0(member, a1, a2), which writes the +4 word at a1 and (when not null) the +8
// word at a2.
// 0x088E46BC (a0 = pointer to the object): the object's vtable slot 0x7C, called with the object as
// a0, a2 = a3 = t0 = 0 and t1 = -1; v0 is the vtable word the asm loads.
// 0x08A66F3C (a0 = object): tag byte 0x25 at +4, vtable 0x08CD2E58 at +0, the tag word reloaded and
// its upper three bytes cleared by `ins`, then 0x08A75D04(object + 8, a1).
void func_08A66F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(self + 4u, 0x25u);
    ctx.gpr[2] = 0x08CD2E58u;
    put(rt, self, 0x08CD2E58u);
    put(rt, self + 4u, 0x25u);  // the word reloaded with only its low byte kept
    tail_call(ctx, 0x08A75D04u, {self + 8u, ctx.gpr[5]});
}

} // namespace
} // namespace new_batch_main_171
} // namespace gt::game

#define MAIN171(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_171::name, gt::ReturnKind::kind)
MAIN171(0x08860FD8u, func_08860FD8, Word);
MAIN171(0x088750E4u, func_088750E4, Word);
MAIN171(0x0888FBD8u, func_0888FBD8, Word);
MAIN171(0x0888FBF8u, func_0888FBF8, Word);
MAIN171(0x08892084u, func_08892084, Word);
MAIN171(0x088A258Cu, func_088A258C, Word);
MAIN171(0x08930844u, func_08930844, Word);
MAIN171(0x08A66F3Cu, func_08A66F3C, Word);
MAIN171(0x08AE30C0u, func_08AE30C0, Word);
