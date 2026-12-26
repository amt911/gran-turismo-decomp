// New batch (main session 2069): a redraft of 0x089614D8 from tools.disasm, structured C. Not gate-verified yet.
// The two earlier drafts both wrote +4 from word(+0xC) as the asm says and both mismatched the same single byte
// (self+5, 01 > 04) on the same case: the value they stored never varied, but the virtual the flush calls after it
// saw a different $a1. call_guest discards the callee's registers and hot_common's call_indirect gives back only v0
// (or v1/f0), so $a1 in the decompiled caller stayed the entry 4 instead of the 1 the mutex wrapper leaves, which is
// what the callee received in the original. Here $a1 is carried along the call chain (GuestResult::a1 is documented
// for exactly this) and passed to every virtual, so the callee reads what the asm leaves it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2069 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }

// `lw v0, slot(vtable); jalr v0` with a0 = object: the asm leaves $a1 / $a2 from the previous call, so they are passed
// on, and $a1 afterwards is the callee's (a virtual that never writes it keeps it), which the next call receives.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, u32 object, u32 &a1) {
    const GuestResult result = call_indirect(rt, ctx, target, {object, a1, 0u}, {});
    a1 = result.a1;
    return result.v0;
}

// The intrusive release: the strong count at +4 drops by one and, when it was the last, the object's vtable slot +8
// runs; then the weak count at +8 drops and its vtable slot +0xC runs when that was the last.
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object, u32 &a1) {
    if (object == 0u) return;
    const u32 strong = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, strong);
    if (strong != 0u) return;
    (void)call_virtual(rt, ctx, word(rt, word(rt, object) + 8u), object, a1);
    const u32 weak = word(rt, object + 8u) - 1u;
    put(rt, object + 8u, weak);
    if (weak != 0u) return;
    (void)call_virtual(rt, ctx, word(rt, word(rt, object) + 0xCu), object, a1);
}

} // namespace
} // namespace new_batch_main_2069
} // namespace gt::game

#define NEW2069(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2069::name, gt::ReturnKind::kind)
