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

// 0x088813A8 (a0 = a context object, a1 = the object it drives): when the driven object's flag bit 1 is set it is cleared
// (after two 0x0886XXXX checks), then the first virtual of a1 and 0x0886B0F8 give a scale, a 0x30-byte callback block is
// filled on the stack (scaled factor at +0x48, sub-block pointers), the driver's virtual at slot 8 consumes it, and every
// counted object the block held is released.
void func_088813A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0xC0u);
    const u32 object = word(rt, context + 0x0Cu);
    const u32 inner = word(rt, context + 0x08u);
    u32 flags = word(rt, object + 0x38u);
    u32 pending = (flags >> 1) & 1u;
    float f0 = ctx.fpr[0];
    if (pending != 0u) {
        if (call(rt, ctx, 0x0886B120u, {inner}) != 0u) return;
        if (call(rt, ctx, 0x0886BAECu, {inner}) != 0u) return;
        flags = word(rt, object + 0x38u) & ~2u;
        put(rt, object + 0x38u, flags);
        pending = (flags >> 1) & 1u;
    }
    if (pending != 0u) {
        ctx.gpr[2] = pending;
        return;
    }

    const GuestResult measured = call_virtual(rt, ctx, word(rt, word(rt, target) + 0x1Cu), {target}, f0);
    float scale = measured.f0;
    (void)call_f(rt, ctx, 0x0886B0F8u, {word(rt, context + 0x08u)}, {}, f0);
    scale = psp_mul(scale, f0);
    const u32 owner = word(rt, context + 0x0Cu);
    const u32 device = word(rt, owner + 0x30u);
    if (device == 0u) {
        ctx.gpr[2] = owner;
        return;
    }
    if (call(rt, ctx, 0x088FC080u, {device}) == 0u) return;

    // The callback block: 0x08B8ED84 builds it at sp + 4 and the fields below overwrite what it left.
    for (u32 offset = 0x14u; offset <= 0x2Cu; offset += 4u) put(rt, frame.at(offset), 0u);
    for (u32 offset = 0x58u; offset <= 0x80u; offset += 4u) put(rt, frame.at(offset), 0u);
    (void)call(rt, ctx, 0x08B8ED84u, {frame.at(0x04u)});
    put(rt, frame.at(0x30u), frame.at(0x14u));
    put(rt, frame.at(0x34u), frame.at(0x58u));
    put(rt, frame.at(0x38u), frame.at(0x04u));
    put_float(rt, frame.at(0x4Cu), scale);
    for (u32 offset = 0x3Cu; offset <= 0x48u; offset += 4u) put(rt, frame.at(offset), 0u);
    put(rt, frame.at(0x50u), 0u);
    rt.memory().store8(frame.at(0x54u), 0u);
    rt.memory().store8(frame.at(0x55u), 0u);
    const u32 method = word(rt, word(rt, device) + 8u);
    const u32 block_owner = word(rt, context + 0x0Cu);
    (void)call_virtual(rt, ctx, method, {device, frame.at(0x30u), block_owner + 0x20u}, f0);

    release_object(rt, ctx, word(rt, frame.at(0x10u)), f0);
    release_object(rt, ctx, word(rt, frame.at(0x08u)), f0);
    cleanup_pair(rt, ctx, frame.at(0x78u), frame.at(0x01u));
    release_object(rt, ctx, word(rt, frame.at(0x74u)), f0);
    release_object(rt, ctx, word(rt, frame.at(0x6Cu)), f0);
    release_object(rt, ctx, word(rt, frame.at(0x64u)), f0);
    release_object(rt, ctx, word(rt, frame.at(0x5Cu)), f0);
    release_object(rt, ctx, word(rt, frame.at(0x2Cu)), f0);
    release_object(rt, ctx, word(rt, frame.at(0x24u)), f0);
    cleanup_pair(rt, ctx, frame.at(0x14u), frame.at(0x00u));
}

} // namespace
} // namespace big_088813A8
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_088813A8::name, gt::ReturnKind::kind)
BIG16(0x088813A8u, func_088813A8, Word);
