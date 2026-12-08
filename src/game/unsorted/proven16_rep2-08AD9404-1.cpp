// Main-session batch 3576: functions no route reaches, drafted from tools.disasm for formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3576_p16 {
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

void func_08AD9404(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kHi = 0x08CE0000u;  // relocated lui of the flag words
    constexpr u32 kState = 0x08D405D0u;
    constexpr u32 kFlags = 0x08CDFB3Cu;
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, kState);
    ctx.gpr[17] = 0x08D40000u;
    ctx.gpr[16] = kState;
    ctx.gpr[2] = first;
    if (first == 0u) {
        const u32 flags = word(rt, kFlags);
        ctx.gpr[3] = kHi;
        ctx.gpr[2] = kHi;
        if ((flags & 1u) != 0u) {
            run(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9085Cu, 0x335u, 0x08C909B8u});
        }
        return;
    }
    ctx.gpr[18] = kHi;
    const u32 flags = word(rt, kFlags);
    ctx.gpr[3] = 1u;
    put(rt, kState + 4u, 1u);
    ctx.gpr[2] = flags & 4u;
    if ((flags & 4u) != 0u) run(rt, ctx, 0x08AD8464u, {0x08C909D0u});
    run(rt, ctx, 0x08ADFC20u, {0u});
    ctx.fpr[12] = 0.0f;
    run(rt, ctx, 0x08AD96D8u, {}, {0.0f});
    run(rt, ctx, 0x08ADBAD0u);
    run(rt, ctx, 0x08AEB320u);
    run(rt, ctx, 0x08AEA0A4u);
    run(rt, ctx, 0x08ADDF3Cu);
    run(rt, ctx, 0x08AE2EB4u);
    run(rt, ctx, 0x08AE687Cu);
    run(rt, ctx, 0x08ADB4BCu);
    run(rt, ctx, 0x08AD9FF0u);
    run(rt, ctx, 0x08AEB3BCu);
    u32 object = word(rt, kState + 0x28u);
    if (object != 0u) run(rt, ctx, 0x08AEB8C8u, {object});
    object = word(rt, kState + 0x24u);
    if (object != 0u) run(rt, ctx, 0x08AEB8C8u, {object});
    object = word(rt, kState + 0x18u);
    if (object != 0u) run(rt, ctx, 0x08AD85C8u, {object});
    const u32 last_flags = word(rt, kFlags);
    put(rt, kState, 0u);
    ctx.gpr[2] = last_flags & 4u;
    put(rt, kState + 0x28u, 0u);
    for (u32 offset = 4u; offset <= 0x24u; offset += 4u) put(rt, kState + offset, 0u);
    if ((last_flags & 4u) != 0u) run(rt, ctx, 0x08AD8464u, {0x08C909F4u});
}

// The null check the smart-pointer dereferences share: the assert is called and the read goes on.
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 message) {
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) run(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}


// The pair (low, high) turned into a double: converted directly when the compare says it is positive, else halved
// (keeping the low bit), converted and added to itself.
GuestResult to_double(Runtime &rt, AllegrexContext &ctx, u32 low, u32 high, u32 zero_low, u32 zero_high) {
    const u32 order = run(rt, ctx, 0x08B6EE4Cu, {low, high, zero_low, zero_high}).v0;
    if (static_cast<s32>(order) > 0) return run(rt, ctx, 0x08B6EE80u, {low, high});
    const u32 carry = high << 31;
    ctx.gpr[6] = carry;
    const u32 half_low = (low & 1u) | (carry | (low >> 1));
    const u32 half_high = high >> 1;
    const GuestResult half = run(rt, ctx, 0x08B6EE80u, {half_low, half_high});
    return run(rt, ctx, 0x08B71328u, {half.v0, half.v1, half.v0, half.v1});
}



void copy_pair(Runtime &rt, u32 to, u32 from) {
    rt.memory().store8(to, rt.memory().load8(from));
    rt.memory().store8(to + 1u, rt.memory().load8(from + 1u));
}

// Insert of one two-byte element into a vector {begin, end, capacity end}.


}  // namespace
}  // namespace new_batch_main_3576_p16
}  // namespace gt::game

#define NEW3576(address, name) GT_DECOMP(address, gt::game::new_batch_main_3576_p16::name, gt::ReturnKind::Word)
NEW3576(0x08AD9404u, func_08AD9404);
