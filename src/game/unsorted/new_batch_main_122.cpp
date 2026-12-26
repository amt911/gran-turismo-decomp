// New batch (main session 122): five functions read from `tools.disasm` and written as structured C by hand. No names: none has
// evidence. The rest of the candidate list is either a Sony import stub (.sceStub.text), VFPU (the harness compares the VFPU
// register file), reads uninitialised stack, or is long enough (object-graph constructors, std::string internals) that a wrong draft
// would cost a verification round: they are listed in the batch report, not drafted.
//
// Every call_guest passes the argument registers the original sets before the `jal`; the ones it leaves alone keep the caller's
// value (host/guest_call.hpp). The callee-saved registers are never written here (the original restores them before it returns or
// tail-calls). The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` delay slot only when the branch is taken,
// and the delay slot of a non-likely branch on both paths. v0 is set as the original leaves it on every exit path; the dead stack is
// not reproduced, the frames that callees read or write are (`GuestFrame`, offsets as in the original).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_122 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A `lw v0, slot(vtable); jalr v0` call: v1 and f0 of the callee reach the next instruction like v0 does, and a callee that writes
// no v0 hands on its own address (hot_common's call_indirect rule).
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_virtual_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_virtual(rt, ctx, object, slot, arguments).v0;
}

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// 0x08AC972C (a0 = destination, a1 = destination again in s5, a2 = length, a3 = a holder whose word +4 points at a table, t0 = an
// index). The table's header sits at +0x30: [begin, end) of entry pointers. Each entry's word +0x10 names a string table with a
// count (func_08ADC988(entry[4], 0)); the index runs over the concatenation of those tables. The first entry whose range holds t0
// fills a stack copy of its table (func_08ADC988(entry[4], buffer), one word per string) and copies the t0-th string there into a0
// with a2 bytes (func_08B7C830), zeroing the last byte; v0 = 1. Every other exit stores a zero byte at a1 and answers 0.

// 0x08B51F7C (a0 = an object with a status byte +0x24 and a byte +4, a1 = the text compared against). The text's rotated forms
// are tried one after another: func_08B51F38(a0) names the object's current form (null ends the loop, v0 = 0) and its byte +0xC
// decides whether the rotation gets the object's byte +4 in front. Two stack copies of the text (length from func_08B35F60) hold
// the rotated string and the candidate: round r rotates by r % length, copies the tail behind the head (func_08B7C830 twice) and
// asks func_08B7C6BC(text, candidate, length); a zero answer ends the function with v0 = 0, otherwise the next round runs.
void func_08B51F7C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 object = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 length = call(rt, ctx, 0x08B35F60u, {text});
    const u32 aligned = (length + 0x1Fu) & ~15u;
    GuestFrame buffers(ctx, aligned * 2u);
    const u32 candidate = ctx.gpr[29];
    const u32 rotated = candidate + aligned;
    rt.memory().store8(rotated + length, 0u);
    rt.memory().store8(candidate + length, 0u);
    u32 round = 0u;
    for (;;) {
        const u32 form = call(rt, ctx, 0x08B51F38u, {object});
        if (form == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        // A length of zero would divide by it (the original's `div` result is undefined there); no rotation exists then.
        const u32 offset = length == 0u ? 0u : round % length;
        std::uint8_t fill = 0u;
        if (rt.memory().load8(form + 0xCu) != 0u) fill = static_cast<std::uint8_t>(signed_byte(rt, form + 4u));
        round += 1u;
        rt.memory().store8(rotated + offset, fill);
        const u32 tail = length - offset - 1u;
        (void)call(rt, ctx, 0x08B7C830u, {candidate, rotated + offset + 1u, tail});
        (void)call(rt, ctx, 0x08B7C830u, {candidate + tail, rotated, offset + 1u});
        if (call(rt, ctx, 0x08B7C6BCu, {text, candidate, length}) == 0u) return;  // v0 = 0, the callee's answer
    }
}

// 0x08B34748 (a0 = lock object, a1 = a flag byte): pushes a wait node on the lock's second queue while the interrupts are masked
// (0x08C7A888 / 0x08C7A8A8 are sceKernelCpuSuspendIntr / sceKernelCpuResumeIntr, the mask travels in a0). thread = the owner id
// from func_08B2E6DC(lock). With lock[0x20] == 0 the owner word lock[0x18] is set and lock[0x20] = 1 (nothing pushed); with
// lock[0x18] already the thread only lock[0x20] goes up by one. Otherwise the node {0, thread, -1, 0, -1} on the stack is pushed
// (lock[4] or the old tail points at it) and lock[4] = sp. A flag byte set, a node pushed and a negative lock[0x24] save lock[0x20]
// into lock[0x24] and the id from func_08B2E0B0 into lock[0x1C]. After the resume a pushed node calls func_08B2E0A4(id) when the
// flag is set, func_08C7AA98(id) always, and the round starts again; nothing pushed returns with the resume's answer in v0.

// A shared object whose last use runs `slot` with itself; the weak count is released the same way afterwards.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 uses = rt.memory().load32(object + 4u);
    put(rt, object + 4u, uses - 1u);
    if (uses != 1u) return;
    (void)call_virtual_v0(rt, ctx, object, 8u, {object});
    const u32 weak = rt.memory().load32(object + 8u);
    put(rt, object + 8u, weak - 1u);
    if (weak != 1u) return;
    (void)call_virtual_v0(rt, ctx, object, slot, {object});
}

// 0x088763E8 (a0 = the array): the five two-word slots built over a cleared header. *(a0) is zeroed, then the ten words at
// a0 + 4 .. a0 + 0x28 (five pairs). Each slot then gets an object of 0x38 bytes (vtable 0x08CBFD38, words +4 and +8 zero, the shared
// cell 0x08D752A4 at +0xC and +0x10, +0x14..+0x20 zero, byte +0x24 and +0x25 zero with bit 16 of that word cleared, +0x30 the shared
// cell) and a control block of 0x10 (vtable 0x08CBFD78, 1 at +4 and +8, the object at +0xC), both handed to func_08B8E380(a1 = a2 =
// the object) through the stack words +0 and +4; the slot's old two words are released (use count at +4, then the weak count at +8).
// v0 = 5 on every exit.

} // namespace
} // namespace new_batch_main_122
} // namespace gt::game

#define MAIN122(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_122::name, gt::ReturnKind::kind)
MAIN122(0x08B51F7Cu, func_08B51F7C, Word);
