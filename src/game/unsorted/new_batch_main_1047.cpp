// Main-session batch 1047 (functions earlier drafts left out or mismatched). Structured C from tools.disasm.
// 0x088AFBA4 is the script-thread's "run one compiled instruction" step: it asks the two handler objects at +0x38
// for their program/stack, builds the two smart-pointer slots the virtual machine consumes and then reports the
// machine's answer (1 = done, 2 = blocked, 3 = a call failed, 4 = the program ran out).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1047 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct call: v0, v1 and f0 afterwards are the callee's, as they are after the jal.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `lw v1, 0(object); lw v0, offset(v1); jalr v0`: v1 holds the vtable word while the callee runs.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + offset);
    ctx.gpr[3] = vtable;
    return call_indirect(rt, ctx, target, arguments);
}

// The ll/sc pairs are a plain single-threaded read-modify-write here: +4 is the strong count and +8 the weak one.
void inc_count(Runtime &rt, u32 counter) { put(rt, counter, word(rt, counter) + 1u); }
u32 dec_count(Runtime &rt, u32 counter) {
    const u32 old = word(rt, counter);
    put(rt, counter, old - 1u);
    return old;
}

// One release of the referenced object at `object`: the strong count dropping to zero runs the destructor at vtable
// +8, the weak one dropping to zero the deallocation at vtable +0xC. Answers the v1 the caller's test then reads —
// the counter address the sequence last touched, or, when the object was freed, what the last call left in v1.
u32 release_reference(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return 4u;
    if (dec_count(rt, object + 4u) != 1u) return object + 4u;
    vcall(rt, ctx, object, 0x8u, {object});
    if (dec_count(rt, object + 8u) != 1u) return object + 8u;
    vcall(rt, ctx, object, 0xCu, {object});
    return ctx.gpr[3];
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return byte_at(rt, address) | (byte_at(rt, address + 1u) << 8u); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(half_at(rt, address)); }

// `div` / `divu` leave their results undefined for a zero divisor; the R4000's convention (all ones, the dividend) is
// kept so a bytecode that divides by zero does not trap on the host.
s32 signed_quotient(s32 a, s32 b) {
    if (b == 0) return -1;
    if (a == static_cast<s32>(0x80000000u) && b == -1) return a;
    return a / b;
}
s32 signed_remainder(s32 a, s32 b) {
    if (b == 0) return a;
    if (a == static_cast<s32>(0x80000000u) && b == -1) return 0;
    return a % b;
}

// A call of a guest function that takes its arguments in $f12/$f13 and answers in $f0.
float float_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, {}, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// 0x08AF6474 (a0 = the machine, a1 = the entry offset, a2 = the host object or 0): the bytecode interpreter.
// The word at +0 of the machine is the code base, +4 the global page table; locals and the value stack live in the
// 0x400-byte area at sp+0x10 (s4 = the current locals base, s1 = the stack top). 0x2711 steps, a stack underflow or an
// overflow past sp+0x410 end the run. The 178-entry jump table at 0x08C92764 selects the handlers; every opcode the
// table sends to 0x08AF64D8 is a one-byte no-op.

} // namespace

#define NEW1047(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1047::name, gt::ReturnKind::kind)

} // namespace new_batch_main_1047
} // namespace gt::game
