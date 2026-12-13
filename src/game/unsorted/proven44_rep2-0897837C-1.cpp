// Main-session batch 3576: functions no route reaches, drafted from tools.disasm for formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3576_p44 {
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

void func_0897837C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kNull = 0x08CA2F84u;
    const u32 second = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 holders = ctx.gpr[7];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[20] = 0u;
    ctx.gpr[19] = second;
    ctx.gpr[18] = holders;
    ctx.gpr[17] = static_cast<u32>(count);
    u32 first_value = 0u;
    if (count > 0) {
        const u32 object = checked(rt, ctx, holders, kNull);
        const u32 table = word(rt, object);
        ctx.gpr[3] = table;
        const u32 target = word(rt, table + 0x3Cu);
        ctx.gpr[2] = target;
        first_value = run(rt, ctx, target, {object}).v0;
        ctx.gpr[20] = first_value;
    }
    float values[3] = {1.0f, 1.0f, 1.0f};
    for (int i = 0; i < 3; ++i) {
        // f22, f21, f20 in turn.
        ctx.gpr[1] = 0x3F800000u;
        ctx.fpr[22 - i] = 1.0f;
        // Delay slots of the count tests: v0 holds the next test, and a1 is reloaded before the last block.
        if (i < 2) {
            ctx.gpr[2] = count < i + 3 ? 1u : 0u;
        } else {
            ctx.gpr[5] = second;
        }
        if (count >= i + 2) {
            const u32 object = checked(rt, ctx, holders + 4u * static_cast<u32>(i + 1), kNull);
            const u32 table = word(rt, object);
            ctx.gpr[3] = table;
            const u32 target = word(rt, table + 0x54u);
            ctx.gpr[2] = target;
            values[i] = run(rt, ctx, target, {object}).f0;
            ctx.fpr[22 - i] = values[i];
        }
    }
    const u32 local = frame.at(0u);
    ctx.gpr[5] = second;
    run(rt, ctx, 0x08978000u, {local, second});
    const u32 object = checked(rt, ctx, local, 0x08CA2F94u);
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    ctx.fpr[12] = values[0];
    ctx.fpr[13] = values[1];
    ctx.fpr[14] = values[2];
    const u32 target = word(rt, table + 0x138u);
    ctx.gpr[2] = target;
    run(rt, ctx, target, {object, first_value}, {values[0], values[1], values[2]});
    run(rt, ctx, 0x08A5B9ECu, {local});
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
}  // namespace new_batch_main_3576_p44
}  // namespace gt::game

#define NEW3576(address, name) GT_DECOMP(address, gt::game::new_batch_main_3576_p44::name, gt::ReturnKind::Word)
NEW3576(0x0897837Cu, func_0897837C);
