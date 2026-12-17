// New functions, main-session batch 3586: drafts for the formal equivalence proof (no game route reaches them).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3586_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A call keeping both result words (v0 and v1) in the context.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const auto result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// The callee-saved registers (s0-s7, fp), restored on every exit.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 s[8];
    u32 fp;
    explicit SavedRegisters(AllegrexContext &c) : ctx(c), fp(c.gpr[30]) {
        for (u32 i = 0u; i < 8u; ++i) s[i] = c.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = s[i];
        ctx.gpr[30] = fp;
    }
};

// 0x08AAADC8 (a0 = object, a1 = argument of the temporary built on the stack).
constexpr u32 kNullMemberMessage = 0x08CB30B0u;
constexpr u32 kEmptyStringData = 0x08D74FD0u;

// s0 = the member at +4; a null one is reported first (and stays null).
void require_member(Runtime &rt, AllegrexContext &ctx) {
    if (ctx.gpr[16] == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMemberMessage});
}

// Drops the string whose character pointer is `data`; `scratch` is the allocator temporary.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 representation = data - 12u;
    ctx.gpr[16] = representation;
    if (ctx.gpr[22] == representation) return;
    const u32 left = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<s32>(left) <= 0) call(rt, ctx, 0x08B8542Cu, {representation, scratch});
}


// 0x08B69EBC (a1:a0 = a double): its square root, bit by bit (soft-float helpers only for NaN, infinity and negatives); v1:v0.
void func_08B69EBC(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 low = ctx.gpr[4];
    const u32 high = ctx.gpr[5];
    ctx.gpr[16] = low;
    ctx.gpr[17] = high;
    if ((high & 0x7FF00000u) == 0x7FF00000u) {
        call(rt, ctx, 0x08B71394u, {low, high, low, high});
        const u32 square_low = ctx.gpr[2];
        const u32 square_high = ctx.gpr[3];
        call(rt, ctx, 0x08B71328u, {low, high, square_low, square_high});
        return;
    }
    if (static_cast<s32>(high) <= 0) {
        if (((high & 0x7FFFFFFFu) | low) == 0u) {
            ctx.gpr[2] = low;
            ctx.gpr[3] = high;
            return;
        }
        if (static_cast<s32>(high) < 0) {
            call(rt, ctx, 0x08B712B0u, {low, high, low, high});
            const u32 difference_low = ctx.gpr[2];
            const u32 difference_high = ctx.gpr[3];
            call(rt, ctx, 0x08B71720u, {difference_low, difference_high, difference_low, difference_high});
            return;
        }
    }

    u32 mantissa_high = high;
    u32 mantissa_low = low;
    u32 exponent = static_cast<u32>(static_cast<s32>(high) >> 20);
    if (exponent == 0u) {
        if (high == 0u) {
            do {
                mantissa_high = mantissa_low >> 11;
                exponent -= 21u;
                mantissa_low <<= 21;
            } while (mantissa_high == 0u);
        }
        u32 shift = 0u;
        u32 back = 32u;
        if ((mantissa_high & 0x100000u) == 0u) {
            do {
                mantissa_high <<= 1;
                ++shift;
            } while ((mantissa_high & 0x100000u) == 0u);
            back = 32u - shift;
        }
        const u32 carried = mantissa_low >> (back & 31u);
        exponent -= shift;
        mantissa_high |= carried;
        mantissa_low <<= (shift & 31u);
        exponent += 1u;
    }
    const u32 unbiased = exponent - 0x3FFu;
    u32 ix0 = (mantissa_high & 0xFFFFFu) | 0x100000u;
    if ((unbiased & 1u) != 0u) {
        ix0 += ix0 + (mantissa_low >> 31);
        mantissa_low <<= 1;
    }
    const u32 half_exponent = static_cast<u32>(static_cast<s32>(unbiased) >> 1);
    ix0 += ix0 + (mantissa_low >> 31);
    u32 ix1 = mantissa_low << 1;

    u32 root_high = 0u;
    u32 sum_high = 0u;
    u32 bit = 0x200000u;
    for (u32 count = 22u; count != 0u; --count) {
        const u32 trial = sum_high + bit;
        const u32 carry = ix1 >> 31;
        const bool below = static_cast<s32>(ix0) < static_cast<s32>(trial);
        ix1 <<= 1;
        if (!below) {
            ix0 -= trial;
            root_high += bit;
            sum_high = trial + bit;
        }
        ix0 += carry + ix0;
        bit >>= 1;
    }

    u32 sum_low = 0u;
    u32 root_low = 0u;
    bit = 0x80000000u;
    for (u32 count = 32u; count != 0u; --count) {
        const u32 trial = bit + sum_low;
        const u32 borrow = ix1 < trial ? 1u : 0u;
        const bool take = static_cast<s32>(sum_high) < static_cast<s32>(ix0) || (sum_high == ix0 && borrow == 0u);
        if (take) {
            ix0 -= sum_high;
            ix1 -= trial;
            root_low += bit;
            sum_low = trial + bit;
            if ((trial & 0x80000000u) != 0u && static_cast<s32>(sum_low) >= 0) sum_high += 1u;
            ix0 -= borrow;
        }
        const u32 doubled = (ix1 >> 31) + ix0;
        bit >>= 1;
        ix1 <<= 1;
        ix0 += doubled;
    }

    u32 result_low = root_low >> 1;
    if ((ix0 | ix1) != 0u) {
        if (root_low == 0xFFFFFFFFu) {
            root_high += 1u;
            result_low = 0u;
        } else {
            result_low = (root_low + (root_low & 1u)) >> 1;
        }
    }
    const u32 result_base = static_cast<u32>(static_cast<s32>(root_high) >> 1) + 0x3FE00000u;
    if ((root_high & 1u) != 0u) result_low |= 0x80000000u;
    ctx.gpr[2] = result_low;
    ctx.gpr[3] = result_base + (half_exponent << 20);
}

// 0x08C515B4 (a0 = tree, a1 = string key: first byte, +4 data, +8 length): unique insert; v0 = node, v1 = inserted flag
// in the low byte of a stack word.

} // namespace
} // namespace new_batch_main_3586_f14
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3586_f14::name, gt::ReturnKind::kind)
NEWM(0x08B69EBCu, func_08B69EBC, DoubleWord);
