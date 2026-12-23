// Main-session batch 2478: three functions whose earlier drafts mismatched the differential gate (fix_info.txt), re-read
// from `tools.disasm` as structured C. Each body quotes the gate's finding and the instruction the earlier draft read
// wrong. Drafts only: the gate verifies them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2478 {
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

// A guest call that also keeps what the callee left in v0 / v1 / a1 / f0, as after the original's `jal`. `floats` go to
// $f12 onwards.
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
              std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    (void)call_keep(rt, ctx, target, arguments, floats);
    return ctx.fpr[0];
}
// `lw v1, 0x0(object); lw v0, slot(v1); jalr v0`: the first word is the object's vtable and the callee starts with
// v0 = its own address.
u32 call_object(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    return call_keep(rt, ctx, word(rt, ctx.gpr[3] + slot), arguments);
}

// --- the phase of a key timeline (a0 = self, a1, a2, a3 = holder, f12 = phase) ----------------------------------------
// 0x088BDA50: the period is self's virtual +0x14; a period <= 0 answers 0 in f0. The phase then wraps into [0, period]
// by repeated subtraction (or addition for a negative phase), the 2-word container 0x088C50B8(&keys, self, 6) is
// searched for the first key whose +0x14 float exceeds it (found = count when none does), and the key before that index
// (0x088C52A0, which walks back to a valid key) together with the one after it (0x088C5324, from that answer + 1 when
// that is >= count, minus count) are measured by 0x088BD8F8(key, a1, holder, a2, holder->[0x1360]): f0 is the smaller.
// Gate detail: "vfpu[0]: original 0xBDDDDCC1, decompiled 0xBDD38504". The earlier draft wrapped the second index the
// wrong way (the asm's movz subtracts when !(next < count)) and kept the larger answer (bc1fl branches on the false
// case, so the second answer only wins when it is not larger), which sent a different key pair to 0x088BD8F8.
void func_088BDA50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    float phase = ctx.fpr[12];  // the delay slot of the first jalr
    GuestFrame frame(ctx, 0x40u);
    (void)call_object(rt, ctx, self, 0x14u, {self});
    const float period = ctx.fpr[0];
    if (period <= 0.0f) {  // c.le.s $f0, 0 with bc1t
        ctx.fpr[0] = 0.0f;  // mov.s $f21, $f1 (the delay slot)
        return;
    }
    if (period < phase) {
        do {
            phase -= period;
        } while (period < phase);
    } else if (phase < 0.0f) {
        do {
            phase += period;
        } while (phase < 0.0f);
    }
    const u32 keys = frame.at(0u);
    (void)call_keep(rt, ctx, 0x088C50B8u, {keys, self, 6u});
    const s32 count = static_cast<s32>(word(rt, keys));
    s32 found = count;  // the blez on the count leaves a1 = count
    for (s32 index = 0; index < count; ++index) {
        const u32 key = call_keep(rt, ctx, 0x088C50C4u, {keys, static_cast<u32>(index)});
        if (phase < float_at(rt, key + 0x14u)) {
            found = index;
            break;
        }
    }
    s32 before = found + count - 1;  // the key one before `found`, wrapped
    while (before >= count) before -= count;
    const s32 low = static_cast<s32>(call_keep(rt, ctx, 0x088C52A0u, {keys, static_cast<u32>(before)}));
    s32 next = low + 1;
    if (!(next < count)) next -= count;
    const u32 high = call_keep(rt, ctx, 0x088C5324u, {keys, static_cast<u32>(next)});
    const u32 holder_block = word(rt, holder);
    const u32 low_key = call_keep(rt, ctx, 0x088C50C4u, {keys, static_cast<u32>(low)});
    const float step = float_at(rt, holder_block + 0x1360u);  // the delay slot of the call above
    const float near_answer = call_float(rt, ctx, 0x088BD8F8u, {low_key, first, holder, second}, {step});
    const u32 high_key = call_keep(rt, ctx, 0x088C50C4u, {keys, high});
    const float far_answer = call_float(rt, ctx, 0x088BD8F8u, {high_key, first, holder, second}, {step});
    ctx.fpr[0] = near_answer < far_answer ? near_answer : far_answer;
}

// --- a ray against a box, one axis per step (a0 = box, a1 = near out, a2 = far out, a3 = point, t0 = direction) -------
// --- the objects a container holds, released (a0 = self) ---------------------------------------------------------------
// 0x088890AC: 0x088884D4(self) answers a signed count; <= 0 returns it. For each index the object is asked through its
// virtual +0x28 with (sp, self, index), which leaves {object, counted} at sp: the object (when non-zero) is asked
// through its virtual +0x30 and released, then the counted holder (when non-zero) loses one at +4 and, when that was its
// last, runs its virtual +8 and loses one at +8 and, when that was its last, runs its virtual +0xC. The same two steps
// follow the virtual +0x30 of self. The decrements are ll/sc pairs, whose store-conditional answer is 1 in v0.
// Gate detail: "v0: original 0x00000001, decompiled 0x00000000". The earlier draft's decrement helper left v0 alone, so
// the path that ends right after a successful store (the counted holder had more than one reference) answered 0 instead
// of the sc's 1.
u32 decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 previous = word(rt, address);  // ll
    put(rt, address, previous - 1u);         // sc
    ctx.gpr[2] = 1u;                         // the sc's answer (one thread: the store cannot be lost)
    return previous;
}
// One entry: self's virtual `slot` fills {object, counted} at `pair`, then both are released (v0 ends as the asm leaves
// it: the self call's answer, the object call's answer, or the 1 of the last successful sc).
void release_pair(Runtime &rt, AllegrexContext &ctx, u32 self, u32 pair, u32 index, u32 slot) {
    (void)call_object(rt, ctx, self, slot, {pair, self, index});
    const u32 object = word(rt, pair);
    u32 held = word(rt, pair + 4u);  // the delay slot of the null test below
    if (object != 0u) {
        (void)call_object(rt, ctx, object, 0x30u, {object});
        held = word(rt, pair + 4u);  // reloaded after the call
    }
    if (held == 0u) return;
    if (decrement(rt, ctx, held + 4u) != 1u) return;
    (void)call_object(rt, ctx, held, 8u, {held});
    if (decrement(rt, ctx, held + 8u) != 1u) return;
    (void)call_object(rt, ctx, held, 0xCu, {held});
}
void func_088890AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 pair = frame.at(0u);
    const s32 count = static_cast<s32>(call(rt, ctx, 0x088884D4u, {self}));
    if (count <= 0) return;  // v0 = the count, as the blez leaves it
    for (u32 index = 0u; index != static_cast<u32>(count); ++index) {
        release_pair(rt, ctx, self, pair, index, 0x28u);
        release_pair(rt, ctx, self, pair, index, 0x30u);
    }
}

} // namespace
} // namespace new_batch_main_2478
} // namespace gt::game

#define NEW2478(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2478::name, gt::ReturnKind::kind)
NEW2478(0x088BDA50u, func_088BDA50, Float);
NEW2478(0x088890ACu, func_088890AC, Word);
