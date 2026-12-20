// Big function 0x088CCBCC: the sequencer's stepped setup (see the comment above the function). Rewritten from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088CCBCC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 after a call are what the next instruction sees.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// The same for callees that take floats in $f12-$f19.
inline GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                              std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` (the callee starts with v0 = its own address).
inline GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// The two wrap loops of the sequencer (`c.le.s` / `c.lt.s`, so a NaN comparison is false and stops them).
inline float wrap_into_range(float value, float step) {
    while (step <= value) value = value - step;
    while (value < 0.0f) value = value + step;
    return value;
}
// --- 0x088CCBCC: the sequencer's stepped setup --------------------------------------------------------------------
// a0 = self, a1 = an object, a2 = an argument handed on to 0x088CC988 (its t2). Two vtable calls on the object
// (slots 0x18 and 0x1C, a1 = word(self + 0x2C)) gate the work: a zero from the second returns at once, a zero from
// the first returns the second's answer. The object at self + 0x63C's slot 0x14 answers f0 (the step), the first
// answer's slot 0x50 answers f21 (the base). 0x23 steps are wrapped into [0, step) and fed to 0x088CC988 with
// (self, word(self + 0x30), 0, step, word(self + 0x5F0), word(self + 0x5F4), a2) and (f12 = wrapped, f13 = float of
// self + 0x3C + 0x28 * (step - 1)); its v0/v1 are stored back into +0x5F0/+0x5F4 (+0x5F8/+0x5FC for the first
// step). v0 = 1 at the end, with byte self + 0x635 set.
void func_088CCBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];             // s1
    const u32 object = ctx.gpr[5];           // s0
    const u32 argument = ctx.gpr[6];         // s4
    GuestFrame frame(ctx, 0x40u);
    const u32 owner = word(rt, self + 0x2Cu);  // a1 of both first calls, and still in a1 for the next ones
    const u32 first = call_virtual(rt, ctx, object, 0x18u, {object, owner}).v0;  // s2
    const u32 second = call_virtual(rt, ctx, object, 0x1Cu, {object, owner}).v0;  // s0
    if (second == 0u) {
        ctx.gpr[2] = second;
        return;
    }
    if (first == 0u) {
        ctx.gpr[2] = second;
        return;
    }
    const u32 stepper = word(rt, self + 0x63Cu);
    const float step = call_virtual(rt, ctx, stepper, 0x14u, {stepper, owner}).f0;   // f20
    const float scale = float_at(rt, self + 0x608u);                          // f1
    const float base = call_virtual(rt, ctx, first, 0x50u, {first, owner}).f0;      // f21: slot 0x50 of s2, the FIRST answer
    put(rt, self + 0x5D8u, 0x23u);
    put_float(rt, self + 0x5E0u, base + psp_mul(scale, 35.0f));
    put(rt, self + 0x5DCu, 0u);
    put_float(rt, self + 0x5E4u, base + psp_mul(scale, -0.0f));               // -0.0: the PSP's `lui 0x8000`
    put_float(rt, self + 0x5E8u, base);
    call_keep(rt, ctx, 0x088CBEB0u, {self, owner});
    put(rt, self + 0x5F8u, 0u);
    put(rt, self + 0x5FCu, 0u);
    call_virtual(rt, ctx, second, 0x10u, {second, frame.at(0u)});
    // f13 of the first step is loaded in the first wrap test's delay slot, from sp+4 of the block just filled.
    const float element_first = float_at(rt, frame.at(4u));
    const GuestResult step1 =
        call_keepf(rt, ctx, 0x088CC988u,
                   {self, word(rt, self + 0x30u), 0u, 0u, word(rt, self + 0x5F8u), word(rt, self + 0x5FCu), argument},
                   {wrap_into_range(base - psp_mul(scale, 0.0f), step), element_first});
    put(rt, self + 0x5F8u, step1.v0);
    put(rt, self + 0x5FCu, step1.v1);
    put(rt, self + 0x5F0u, 0u);
    put(rt, self + 0x5F4u, 0u);
    float element = float_at(rt, self + 0x3Cu);   // f13 of the first loop step
    u32 cursor = self + 0x64u;                    // s0: the per-step float in the table at +0x64
    for (u32 index = 1u; index != 0x24u; ++index) {
        const float scaled = psp_mul(float_at(rt, self + 0x608u), static_cast<float>(static_cast<s32>(index)));
        const GuestResult stepped =
            call_keepf(rt, ctx, 0x088CC988u,
                       {self, word(rt, self + 0x30u), 0u, index, word(rt, self + 0x5F0u),
                        word(rt, self + 0x5F4u), argument},
                       {wrap_into_range(base + scaled, step), element});
        put(rt, self + 0x5F0u, stepped.v0);
        put(rt, self + 0x5F4u, stepped.v1);
        element = float_at(rt, cursor);
        cursor += 0x28u;                          // the branch's delay slot: it runs on the last pass too
    }
    put8(rt, self + 0x635u, 1u);
    ctx.gpr[2] = 1u;
}

} // namespace

} // namespace big_088CCBCC
} // namespace gt::game

GT_DECOMP(0x088CCBCCu, gt::game::big_088CCBCC::func_088CCBCC, gt::ReturnKind::Word);
