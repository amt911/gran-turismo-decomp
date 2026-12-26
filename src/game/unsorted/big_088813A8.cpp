// Fuzz-found draft, checked against the asm and verified by synthetic cases (hand-built object chain, config/synth_corpus/088813A8.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088813A8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }
float f32(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call that also keeps $f0 flowing: the original reads $f0 left over from a callee that may not write it, so the
// caller's $f0 has to be the one the callee starts from (call_guest hands the callee the caller's registers).
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats, float &f0) {
    ctx.fpr[0] = f0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    f0 = result.f0;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: v0 starts as the target (a callee that never writes it answers its own address),
// and $f0 flows in and out as the original's does.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float &f0) {
    ctx.fpr[0] = f0;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    f0 = result.f0;
    return result;
}

// The shared count's release, which the original inlines: the counter at +4 counted down, and at 1 slot 8 of the object's
// table is called, then the counter at +8 the same way and at 1 slot 0xC (the deleting destructor). The PSP's ll/sc loop
// only re-reads on contention, so one read and one store stand for it here.
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

void release_object(Runtime &rt, AllegrexContext &ctx, u32 object, float &f0) {
    if (object == 0u) return;
    if (decrement(rt, object + 4u) != 1u) return;
    (void)call_virtual(rt, ctx, word(rt, word(rt, object) + 8u), {object}, f0);
    if (decrement(rt, object + 8u) != 1u) return;
    (void)call_virtual(rt, ctx, word(rt, word(rt, object) + 0x0Cu), {object}, f0);
}

// A pair of stack slots: 0x08B8FE44 takes both and the flag byte, then the first is freed when it is still there.
void cleanup_pair(Runtime &rt, AllegrexContext &ctx, u32 slots, u32 flag_slot) {
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B8FE44u, {word(rt, slots), word(rt, slots + 4u), flag_slot});
    const u32 first = word(rt, slots);
    if (first != 0u) ctx.gpr[2] = call_guest(rt, ctx, 0x08B35254u, {first});
}

} // namespace
} // namespace big_088813A8
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_088813A8::name, gt::ReturnKind::kind)
