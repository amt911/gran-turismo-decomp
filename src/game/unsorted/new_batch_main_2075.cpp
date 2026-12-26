// Main-session batch 2075: thunks, constructors and destructors re-drafted from `tools.disasm` after the earlier drafts
// mismatched or never compared. The two adjustor thunks and the small destructors are straightforward; the fixes against
// the old drafts are the relocated `lui` halves that are also used as call arguments (`lui a2, 0xA` in 0x08ABA064 /
// 0x08AB9F60 relocates to 0x08D70000, the high half of the 0x08D77180 list head, not 0x000A0000), and a1 as the previous
// callee left it (0x08931F48 / 0x08931F9C pass it on to 0x08931D70 untouched). Every call carries the registers the
// original set before the `jal`; the delay-slot stores happen before the call; v0 is what the asm leaves on every exit.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2075 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0, v1, f0 and a1 hold what the callee left, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// The same with float arguments ($f12, $f13, ...).
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

// Callee-saved registers a body keeps values in (bit n = s_n), put back on scope exit.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 mask;
    u32 saved[8];
    SavedRegisters(AllegrexContext &c, u32 m) : ctx(c), mask(m) {
        for (u32 i = 0; i < 8; ++i) saved[i] = c.gpr[16 + i];
    }
    ~SavedRegisters() {
        for (u32 i = 0; i < 8; ++i)
            if (mask & (1u << i)) ctx.gpr[16 + i] = saved[i];
    }
};
constexpr u32 kS0 = 0x1u;
constexpr u32 kS0S1 = 0x3u;
constexpr u32 kS0S1S2 = 0x7u;
constexpr u32 kS0S2S3 = 0xDu;

// 0x08C7A724: a0 is shifted by -8 and the real body at 0x08C7A730 runs (tail call); v0 is untouched.

// 0x08C7A710 (a0 = object): v0 = *(*(a0) - 0xC) (the virtual-base offset), a0 += v0, tail call 0x08C7A730.

// 0x0899485C / 0x089947C4 (a0 = object): the word at +0x11C / +0x118, read between the lock and the unlock of
// 0x08CF4470 (the load sits in the unlock call's delay slot).
void locked_word_reader(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    u32 value;
    {
        SavedRegisters saved(ctx, kS0S1S2);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = 0x08CF0000u;
        ctx.gpr[17] = self;
        call(rt, ctx, 0x08B344E0u, {0x08CF4470u});
        value = word(rt, self + offset);
        ctx.gpr[18] = value;
        call(rt, ctx, 0x08B3457Cu, {0x08CF4470u});
    }
    ctx.gpr[2] = value;
}
// 0x089B7124 (a0 = this): vtable 0x08CCAC10, a second vtable 0x08CCAE6C at +0x38, 0x08A5B9EC on +0x134, +0x130 and
// +0x12C in that order, then 0x089A29E4(this) finishes (tail call).

// 0x08ACC93C: a0 = *(a0), then the body at 0x08ACC8F0 runs (tail call); v0 is untouched.

// 0x08931F48 / 0x08931F9C: vtable 0x08CC67A8, 0x0893168C(this, a1, a2, a3), then 0x08931D70(this, a1, a2, a3) with a1
// as the first callee left it (the original never reloads a1) and v0 = the first call's result.
void initialise_three_arguments(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    {
        SavedRegisters saved(ctx, kS0S2S3);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[18] = second;
        ctx.gpr[19] = third;
        put(rt, self, 0x08CC67A8u);
        call(rt, ctx, 0x0893168Cu, {self, first, second, third});
    }
    tail_call(ctx, 0x08931D70u, {self, ctx.gpr[5], second, third});
}
// 0x08A1C49C (a0 = this): vtable 0x08CD0B38, the member at +0x14 released (object at +0x18), then 0x08A780B0(this).

// 0x08A23E9C (a0 = this): vtable 0x08CD06F8, 0x08A23A2C(this), the member at +0x14 released (object at +0x18), then
// 0x08A780B0(this). v0 is the first call's result when there is no member to release.

// 0x088F200C (a0 = this): vtable 0x08CC3B48, 0x088F1C98(this), the member at +8 released (object at +0xC), then the
// base vtable 0x08CBF518 goes to *this; v0 = 0x08CBF518.

// 0x088E642C (a0 = this holding the object, a2 and a3 passed on): the object's member at +0xEC is locked, its virtual at
// +0x50 (called with the object and -1) answers a record that receives a2 at +0x30 and a3 at +0x34 (skipped when the
// answer is null, `beql`); the object's member at +0xEC is unlocked (0x08B3457C, tail call).

} // namespace
} // namespace new_batch_main_2075
} // namespace gt::game

#define NEW2075(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2075::name, gt::ReturnKind::kind)
