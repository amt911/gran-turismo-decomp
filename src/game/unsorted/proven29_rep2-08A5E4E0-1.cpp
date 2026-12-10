// Main-session batch 3576: functions no route reaches, drafted from tools.disasm for formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3576_p29 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0, v1 and f0 in the context as the callee returned them.
GuestResult run(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The callee-saved registers these functions use: s0-s5 and f20-f22.
struct Saved {
    AllegrexContext &ctx;
    u32 s[6];
    float f[3];
    explicit Saved(AllegrexContext &c)
        : ctx(c), s{c.gpr[16], c.gpr[17], c.gpr[18], c.gpr[19], c.gpr[20], c.gpr[21]},
          f{c.fpr[20], c.fpr[21], c.fpr[22]} {}
    ~Saved() {
        for (int i = 0; i < 6; ++i) ctx.gpr[16 + i] = s[i];
        for (int i = 0; i < 3; ++i) ctx.fpr[20 + i] = f[i];
    }
};


// The null check the smart-pointer dereferences share: the assert is called and the read goes on.
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 message) {
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) run(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}


// A call of func_08A5E4E0: the argument registers the original writes stay written in the context, and $a1 is
// left as the callee left it (a later call that does not set it passes it on).
GuestResult step(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    u32 index = 4u;
    for (const u32 argument : arguments) ctx.gpr[index++] = argument;
    const GuestResult result = run(rt, ctx, target, arguments);
    ctx.gpr[5] = result.a1;
    return result;
}

// The pair (low, high) turned into a double: converted directly when the compare says it is positive, else halved
// (keeping the low bit), converted and added to itself.
GuestResult to_double(Runtime &rt, AllegrexContext &ctx, u32 low, u32 high) {
    const u32 order = step(rt, ctx, 0x08B6EE4Cu, {low, high, 0u, 0u}).v0;
    ctx.gpr[4] = low;
    if (static_cast<s32>(order) > 0) return step(rt, ctx, 0x08B6EE80u, {low, high});
    const u32 carry = high << 31;
    ctx.gpr[6] = carry;
    ctx.gpr[2] = carry | (low >> 1);
    ctx.gpr[3] = high >> 1;
    const u32 half_low = (low & 1u) | ctx.gpr[2];
    const u32 half_high = ctx.gpr[3];
    const GuestResult half = step(rt, ctx, 0x08B6EE80u, {half_low, half_high});
    return step(rt, ctx, 0x08B71328u, {half.v0, half.v1, half.v0, half.v1});
}

void func_08A5E4E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[7];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[21] = output;
    ctx.gpr[20] = holder;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    const u32 high = word(rt, self + 0x1Cu);
    const u32 low = word(rt, self + 0x18u);
    ctx.gpr[17] = high;
    ctx.gpr[16] = low;
    const GuestResult numerator = to_double(rt, ctx, low, high);
    ctx.gpr[18] = numerator.v0;
    ctx.gpr[19] = numerator.v1;
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) step(rt, ctx, 0x08A5BB7Cu, {0x08CB0080u});
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x50u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    const GuestResult size = step(rt, ctx, target, {object});
    ctx.gpr[16] = size.v0;
    ctx.gpr[17] = size.v1;
    const GuestResult denominator = to_double(rt, ctx, size.v0, size.v1);
    ctx.gpr[6] = denominator.v0;
    ctx.gpr[7] = denominator.v1;
    const GuestResult quotient =
        step(rt, ctx, 0x08B6683Cu, {numerator.v0, numerator.v1, denominator.v0, denominator.v1});
    const GuestResult converted = step(rt, ctx, 0x08B6F1B8u, {quotient.v0, quotient.v1});
    const u32 local = frame.at(0u);
    step(rt, ctx, 0x08A5DEE8u, {local, ctx.gpr[5], converted.v0, converted.v1});
    const u32 made = word(rt, local);
    ctx.gpr[5] = made;
    if (output != local) step(rt, ctx, 0x08A5BAD8u, {output, made});
    step(rt, ctx, 0x08A5B9ECu, {local});
}


void copy_pair(Runtime &rt, u32 to, u32 from) {
    rt.memory().store8(to, rt.memory().load8(from));
    rt.memory().store8(to + 1u, rt.memory().load8(from + 1u));
}

// Insert of one two-byte element into a vector {begin, end, capacity end}.


}  // namespace
}  // namespace new_batch_main_3576_p29
}  // namespace gt::game

#define NEW3576(address, name) GT_DECOMP(address, gt::game::new_batch_main_3576_p29::name, gt::ReturnKind::Word)
NEW3576(0x08A5E4E0u, func_08A5E4E0);
