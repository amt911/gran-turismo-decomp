// Big function 0x088CCE44 (see the description above the body).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088CCE44 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them: a callee that never writes v0 hands the
// previous one on, and a body that stores v1 after the call stores the callee's v1.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (f12-f15).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: v1 = the vtable (object[0]), v0 = vtable[offset], a0 = `arguments`.
// v0/v1 stay the callee's afterwards; a callee that never writes v0 returns the target, as the
// original's `jalr v0` does.
GuestResult call_method(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                        std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
// FPU ops with the asm's operand order (fs first): on x86 two NaN inputs give the first operand's payload, and a plain
// `a + b` may be compiled with the operands swapped.
inline bool fpu_nan_operand(float a, float b, float &out) {
    // A NaN operand comes back quieted, fs's first: what the host's addss/subss do in the recompiled original.
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fadd_o(float a, float b) { float r; return fpu_nan_operand(a, b, r) ? r : a + b; }
inline float fsub_o(float a, float b) { float r; return fpu_nan_operand(a, b, r) ? r : a - b; }

} // namespace

// 0x088CCE44 (a0 = state object, a1 = object whose +0x18 method is called, a2 = id, a3 = mode,
// t0 = argument for 0x088CB7F0/0x088CC988, t1 = object stepped through its +0x20 method). Copies the
// +0x2C/+0x30 slots, then walks the float window at +0x5E0..+0x5E8 one entry of a 40-byte-stride
// array up or down and queues the new entry through 0x088CC988; ends in a tail call of 0x08B3457C.
// v0 of every exit is what the asm leaves there: untouched when +0x63C is null, the call's result
// otherwise.
void func_088CCE44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 id = ctx.gpr[6];
    const u32 mode = ctx.gpr[7];
    const u32 extra = ctx.gpr[8];
    const u32 stepper = ctx.gpr[9];
    GuestFrame frame(ctx, 0x30u);

    if (word(rt, self + 0x63Cu) == 0u) return;  // v0 is the caller's, as the original leaves it

    const float current = call_method(rt, ctx, word(rt, self + 0x63Cu), 0x14u,
                                      {word(rt, self + 0x63Cu)}).f0;
    const float half_step = psp_mul(current, 0.5f);  // the call's delay slot

    const u32 controller = word(rt, self + 0x63Cu);
    const GuestResult decided = call_method(rt, ctx, controller, 0x18u, {controller, mode});
    u32 step = mode;
    u32 changed = 0u;
    if (decided.v0 == 0u) {
        const u32 retry = word(rt, self + 0x63Cu);
        const GuestResult again = call_method(rt, ctx, retry, 0x18u, {retry, 6u});
        step = 6u;  // the beqz's delay slot
        if (again.v0 == 0u) return;
    }
    if (step != word(rt, self + 0x30u)) {
        put(rt, self + 0x30u, step);
        changed = 1u;
    }
    if (word(rt, self + 0x2Cu) != id) {
        put(rt, self + 0x2Cu, id);
        changed = 1u;
    }
    const GuestResult stepped = call_method(rt, ctx, stepper, 0x20u, {stepper, id});
    if (stepped.v0 == 0u) return;
    const u32 stepper_value = stepped.v0;

    if (changed != 0u || rt.memory().load8(self + 0x634u) != 0u) {
        call(rt, ctx, 0x08B344E0u, {self});
        call(rt, ctx, 0x088CCBCCu, {self, arg1, extra});
        rt.memory().store8(self + 0x634u, 0u);
        call(rt, ctx, 0x08B3457Cu, {self});
    }
    const u32 leaf_target = word(rt, word(rt, arg1) + 0x18u);
    ctx.gpr[2] = leaf_target;  // `jalr v0` leaves v0 = the target for a callee that never writes it
    const GuestResult found = call_keep(rt, ctx, leaf_target, {arg1, word(rt, self + 0x2Cu)});
    if (found.v0 == 0u) return;
    const u32 target = found.v0;
    const float window = call_method(rt, ctx, target, 0x50u, {target}).f0;

    const float high = float_at(rt, self + 0x5E8u);
    const float width = float_at(rt, self + 0x608u);
    const float reach = fadd_o(half_step, window);
    const float upper = fadd_o(high, width);
    const float lower = fsub_o(high, width);  // the bc1f's delay slot, always computed
    float value = window;
    if (reach < upper) {
        value = fadd_o(value, current);
    } else if (fadd_o(half_step, lower) < value) {
        value = fsub_o(value, current);
    }

    if (upper <= value) {
        // One entry further along the 40-byte array at +0x5D8.
        call(rt, ctx, 0x08B344E0u, {self});
        const float delta = float_at(rt, self + 0x608u);
        const float e0 = fadd_o(float_at(rt, self + 0x5E0u), delta);
        const float e1 = fadd_o(float_at(rt, self + 0x5E4u), delta);
        const float e2 = fadd_o(float_at(rt, self + 0x5E8u), delta);
        const u32 index = word(rt, self + 0x5D8u);
        const float sample = float_at(rt, self + index * 40u + 0x3Cu);
        put_float(rt, self + 0x5E0u, e0);
        put_float(rt, self + 0x5E4u, e1);
        put_float(rt, self + 0x5E8u, e2);
        put(rt, self + 0x5D8u, index + 1u);
        put(rt, self + 0x5DCu, word(rt, self + 0x5DCu) + 1u);
        ctx.fpr[0] = delta;  // f0 as left: 0x088CBEB0 wraps by it when the length method returns none
        call(rt, ctx, 0x088CBEB0u, {self});
        const GuestResult queued = call_keepf(
            rt, ctx, 0x088CC988u,
            {self, step, 0u, word(rt, self + 0x5D8u), word(rt, self + 0x5F0u), word(rt, self + 0x5F4u), extra},
            {float_at(rt, self + 0x5E0u), sample});
        put(rt, self + 0x5F0u, queued.v0);
        const u32 next = self + word(rt, self + 0x5DCu) * 40u;
        put(rt, self + 0x5F4u, queued.v1);
        put(rt, self + 0x5F8u, word(rt, next + 0x50u));
        put(rt, self + 0x5FCu, word(rt, next + 0x54u));
        rt.memory().store8(self + 0x635u, 1u);
        call(rt, ctx, 0x08B3457Cu, {self});
    } else if (value < lower) {
        // One entry back.
        call(rt, ctx, 0x08B344E0u, {self});
        const float delta = float_at(rt, self + 0x608u);
        const float e0 = fsub_o(float_at(rt, self + 0x5E0u), delta);
        const float e1 = fsub_o(float_at(rt, self + 0x5E4u), delta);
        const float e2 = fsub_o(float_at(rt, self + 0x5E8u), delta);
        const u32 index = word(rt, self + 0x5DCu);
        const float sample = float_at(rt, self + index * 40u + 0x3Cu);
        put_float(rt, self + 0x5E0u, e0);
        put_float(rt, self + 0x5E4u, e1);
        put_float(rt, self + 0x5E8u, e2);
        put(rt, self + 0x5D8u, word(rt, self + 0x5D8u) - 1u);
        put(rt, self + 0x5DCu, index - 1u);
        ctx.fpr[0] = delta;  // f0 as left: 0x088CBEB0 wraps by it when the length method returns none
        call(rt, ctx, 0x088CBEB0u, {self});
        const u32 entry = self + word(rt, self + 0x5D8u) * 40u;
        const u32 t0 = word(rt, self + 0x5F8u);
        const u32 t1 = word(rt, self + 0x5FCu);
        const u32 entry_t3 = word(rt, entry + 0x54u);  // t3 stays set for the callee
        put(rt, self + 0x5F0u, word(rt, entry + 0x50u));
        put(rt, self + 0x5F4u, word(rt, entry + 0x54u));
        const GuestResult queued = call_keepf(
            rt, ctx, 0x088CC988u,
            {self, step, 0u, word(rt, self + 0x5DCu), t0, t1, extra, entry_t3},
            {float_at(rt, self + 0x5E4u), sample});
        put(rt, self + 0x5F8u, queued.v0);
        put(rt, self + 0x5FCu, queued.v1);
        rt.memory().store8(self + 0x635u, 1u);
        call(rt, ctx, 0x08B3457Cu, {self});
    }

    call(rt, ctx, 0x08B344E0u, {self});
    call(rt, ctx, 0x088CB7F0u, {self, arg1, stepper_value, extra});
    tail_call(ctx, 0x08B3457Cu, {self});
}

} // namespace big_088CCE44
} // namespace gt::game
GT_DECOMP(0x088CCE44u, gt::game::big_088CCE44::func_088CCE44, gt::ReturnKind::Word);

