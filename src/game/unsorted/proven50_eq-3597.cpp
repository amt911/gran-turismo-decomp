// Main-session batch 3597 (for proof). Structured C from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3597_p50 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A double in a register pair (soft-float ABI).
struct Pair {
    u32 lo;
    u32 hi;
};

Pair call2(Runtime &rt, AllegrexContext &ctx, u32 target, Pair a) {
    const GuestResult result = call_guest(rt, ctx, target, {a.lo, a.hi}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return {result.v0, result.v1};
}
Pair call4(Runtime &rt, AllegrexContext &ctx, u32 target, Pair a, Pair b) {
    const GuestResult result = call_guest(rt, ctx, target, {a.lo, a.hi, b.lo, b.hi}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return {result.v0, result.v1};
}
Pair load_pair(Runtime &rt, u32 address) {
    const u32 lo = word(rt, address);
    const u32 hi = word(rt, address + 4u);
    return {lo, hi};
}

constexpr u32 kAdd = 0x08B71328u;
constexpr u32 kSubtract = 0x08B712B0u;
constexpr u32 kMultiply = 0x08B71394u;
constexpr u32 kDivide = 0x08B71720u;
constexpr u32 kCompare = 0x08B71A90u;
constexpr u32 kAbsolute = 0x08B6E268u;
constexpr u32 kSquareRoot = 0x08B69EBCu;
constexpr u32 kConstants = 0x08CB6640u;

// Double in, double out (v1:v0); the shape of fdlibm's asin.
void func_08B67E04(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const Pair x{ctx.gpr[4], ctx.gpr[5]};
    const s32 magnitude = static_cast<s32>(x.hi & 0x7FFFFFFFu);
    const auto finish = [&ctx](Pair value) {
        ctx.gpr[2] = value.lo;
        ctx.gpr[3] = value.hi;
    };
    const auto add = [&](Pair a, Pair b) { return call4(rt, ctx, kAdd, a, b); };
    const auto subtract = [&](Pair a, Pair b) { return call4(rt, ctx, kSubtract, a, b); };
    const auto multiply = [&](Pair a, Pair b) { return call4(rt, ctx, kMultiply, a, b); };
    const auto divide = [&](Pair a, Pair b) { return call4(rt, ctx, kDivide, a, b); };
    const auto constant = [&rt](u32 offset) { return load_pair(rt, kConstants + offset); };

    if (magnitude > 0x3FEFFFFF) { // |x| >= 1
        if (((static_cast<u32>(magnitude) + 0xC0100000u) | x.lo) == 0u) { // |x| == 1
            const Pair first = multiply(x, constant(0x00u));
            const Pair second = multiply(x, constant(0x08u));
            finish(add(first, second));
            return;
        }
        const Pair zero = subtract(x, x);
        finish(divide(zero, zero));
        return;
    }

    if (magnitude <= 0x3FDFFFFF) { // |x| < 0.5
        if (magnitude > 0x3E3FFFFF) {
            const Pair t = multiply(x, x);
            Pair p = multiply(t, constant(0x20u));
            p = add(p, constant(0x28u));
            p = multiply(t, p);
            p = subtract(p, constant(0x30u));
            p = multiply(t, p);
            p = add(p, constant(0x38u));
            p = multiply(t, p);
            p = subtract(p, constant(0x40u));
            p = multiply(t, p);
            p = add(p, constant(0x48u));
            const Pair numerator = multiply(t, p);
            Pair q = multiply(t, constant(0x50u));
            q = subtract(q, constant(0x58u));
            q = multiply(t, q);
            q = add(q, constant(0x60u));
            q = multiply(t, q);
            q = subtract(q, constant(0x68u));
            q = multiply(t, q);
            const Pair denominator = add(q, constant(0x18u));
            const Pair ratio = divide(numerator, denominator);
            const Pair product = multiply(x, ratio);
            finish(add(x, product));
            return;
        }
        // tiny x: return x when huge + x > one
        const Pair sum = add(x, constant(0x10u));
        const Pair one = constant(0x18u);
        const GuestResult order = call_guest(rt, ctx, kCompare, {sum.lo, sum.hi, one.lo, one.hi}, {});
        ctx.gpr[2] = order.v0;
        ctx.gpr[3] = order.v1;
        if (static_cast<s32>(order.v0) > 0) {
            finish(x);
            return;
        }
    }

    const Pair absolute = call2(rt, ctx, kAbsolute, x);
    const Pair one = constant(0x18u);
    const Pair w = subtract(one, absolute);
    const Pair t = multiply(w, constant(0x70u));
    Pair p = multiply(t, constant(0x20u));
    p = add(p, constant(0x28u));
    p = multiply(t, p);
    p = subtract(p, constant(0x30u));
    p = multiply(t, p);
    p = add(p, constant(0x38u));
    p = multiply(t, p);
    p = subtract(p, constant(0x40u));
    p = multiply(t, p);
    p = add(p, constant(0x48u));
    p = multiply(t, p);
    const u32 numerator_slot = ctx.gpr[29] + 8u;
    put(rt, numerator_slot, p.lo);
    const Pair q_first = constant(0x50u);
    put(rt, numerator_slot + 4u, p.hi);
    Pair q = multiply(t, q_first);
    q = subtract(q, constant(0x58u));
    q = multiply(t, q);
    q = add(q, constant(0x60u));
    q = multiply(t, q);
    q = subtract(q, constant(0x68u));
    q = multiply(t, q);
    const Pair denominator = add(q, one);
    const Pair root = call2(rt, ctx, kSquareRoot, t);
    const u32 root_slot = ctx.gpr[29];
    put(rt, root_slot, root.lo);
    put(rt, root_slot + 4u, root.hi);

    Pair result;
    if (magnitude > 0x3FEF3332) { // |x| > 0.975
        const Pair numerator = load_pair(rt, numerator_slot);
        const Pair ratio = divide(numerator, denominator);
        const Pair product = multiply(load_pair(rt, root_slot), ratio);
        const Pair sum = add(load_pair(rt, root_slot), product);
        const Pair twice = add(sum, sum);
        const Pair corrected = subtract(twice, constant(0x08u));
        result = subtract(constant(0x00u), corrected);
    } else {
        const u32 root_high = word(rt, root_slot + 4u);
        const Pair numerator = load_pair(rt, numerator_slot);
        const Pair truncated{0u, root_high};
        const Pair ratio = divide(numerator, denominator);
        const Pair root_again = load_pair(rt, root_slot);
        const Pair doubled_root = add(root_again, root_again);
        const Pair first = multiply(ratio, doubled_root);
        const Pair square = multiply(truncated, truncated);
        const Pair rest = subtract(t, square);
        const Pair divisor = add(load_pair(rt, root_slot), truncated);
        const Pair c = divide(rest, divisor);
        const Pair two = constant(0x78u);
        const Pair twice_c = multiply(c, two);
        const Pair low = add(twice_c, constant(0x08u));
        const Pair high_part = subtract(first, low);
        const Pair twice_truncated = multiply(truncated, two);
        const Pair quarter_pi = constant(0x80u);
        const Pair q_part = add(twice_truncated, quarter_pi);
        const Pair difference = subtract(high_part, q_part);
        result = subtract(quarter_pi, difference);
    }
    if (static_cast<s32>(x.hi) <= 0) result.hi ^= 0x80000000u;
    finish(result);
}

} // namespace
} // namespace new_batch_main_3597_p50
} // namespace gt::game

#define NEW3597(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3597_p50::name, gt::ReturnKind::kind)
NEW3597(0x08B67E04u, func_08B67E04, DoubleWord);
