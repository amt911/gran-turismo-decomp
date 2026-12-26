// shape_batch_44: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_44 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
// A guest call with float arguments ($f12 on): v0, v1 and f0 are left as the callee did.
[[maybe_unused]] GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, {}, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Allegrex trunc.w.s: toward zero, NaN or out of range gives 0x7FFFFFFF (INT_MIN below the range).
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// A guest call with integer arguments whose result is in f0.
[[maybe_unused]] float call_float_return(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
} // namespace

// Three coefficients computed in double precision from a ratio of two squares and three scale constants.
void func_088F6878(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const float numerator = ctx.fpr[12];
    const float denominator = ctx.fpr[13];
    const float scale = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    float first_constant = std::bit_cast<float>(0x46D8299Au);
    float third_constant = std::bit_cast<float>(0x46B54C33u);
    float second_constant = std::bit_cast<float>(0x46F45B66u);
    if (!(scale < 1.0f)) {
        second_constant = std::bit_cast<float>(0x46F45B66u) / scale;
        third_constant = std::bit_cast<float>(0x46B54C33u) / scale;
        first_constant = std::bit_cast<float>(0x46D8299Au) / scale;
    }
    const float divisor = psp_mul(denominator, denominator);
    const float ratio = psp_mul(psp_mul(numerator, numerator) / divisor, 500.0f);

    float value = call_float(rt, ctx, 0x08B67100u, {first_constant}).f0;
    u32 low = call_float(rt, ctx, 0x08B70F28u, {value - 1.0f}).v0;
    u32 high = ctx.gpr[3];
    low = call(rt, ctx, 0x08B71720u, {0x0FBB6800u, 0x43417B63u, low, high});
    high = ctx.gpr[3];
    const float first = call_float_return(rt, ctx, 0x08B71EC8u, {low, high});

    value = call_float(rt, ctx, 0x08B67100u, {second_constant}).f0;
    low = call_float(rt, ctx, 0x08B70F28u, {value - 1.0f}).v0;
    high = ctx.gpr[3];
    low = call(rt, ctx, 0x08B71720u, {0x37A41000u, 0x435022BEu, low, high});
    high = ctx.gpr[3];
    const float second = call_float_return(rt, ctx, 0x08B71EC8u, {low, high});

    value = call_float(rt, ctx, 0x08B67100u, {third_constant}).f0;
    const float scaled_second = psp_mul(ratio, second);
    low = call_float(rt, ctx, 0x08B70F28u, {value - 1.0f}).v0;
    high = ctx.gpr[3];
    low = call(rt, ctx, 0x08B71720u, {0x0D67B800u, 0x432D0551u, low, high});
    high = ctx.gpr[3];
    const float third = call_float_return(rt, ctx, 0x08B71EC8u, {low, high});

    const float scaled_third = psp_mul(ratio, third);
    const float scaled_first = psp_mul(ratio, first);
    put_float(rt, out + 8u, scaled_second);
    put_float(rt, out, scaled_third);
    put_float(rt, out + 4u, scaled_first);
}

// Static initialiser of one translation unit: a table, a root object and eight named entries under it.
void func_089C17B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[2] = 1u;
    if (initialise != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    (void)call(rt, ctx, 0x08A92114u, {0x08CF4D90u, 0x08CA60E4u, 0xE0u, 0x089C16FCu, 0x089C2FA0u, 0x089C1720u});
    (void)call(rt, ctx, 0x0897D534u, {0x08CF4D80u, 0x08CA60E4u, 0x089C30D0u, 0x089C2CE8u});
    const auto entry = [&](u32 object, u32 name, u32 source, u32 slot) {
        const u32 second = word(rt, source + 4u);
        const u32 first = word(rt, source);
        put(rt, frame.at(slot), first);
        put(rt, frame.at(slot + 4u), second);
        (void)call(rt, ctx, 0x08BFFDE4u, {object, name, frame.at(slot), 0x08CF4D80u, first, second});
    };
    entry(0x08CF4E1Cu, 0x08CA60F0u, 0x08C8CB54u, 0x38u);
    entry(0x08CF4E0Cu, 0x08CA60F8u, 0x08C8CB4Cu, 0x30u);
    entry(0x08CF4DFCu, 0x08CA6104u, 0x08C8CB44u, 0x28u);
    entry(0x08CF4DECu, 0x08CA6114u, 0x08C8CB3Cu, 0x20u);
    entry(0x08CF4DDCu, 0x08CA611Cu, 0x08C8CB34u, 0x18u);
    entry(0x08CF4DCCu, 0x08CA6120u, 0x08C8CB2Cu, 0x10u);
    entry(0x08CF4DBCu, 0x08CA6128u, 0x08C8CB24u, 0x8u);
    entry(0x08CF4DACu, 0x08CA6130u, 0x08C8CB1Cu, 0x0u);
}

} // namespace shape_batch_44
} // namespace gt::game

#define SHAPE44(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_44::name, gt::ReturnKind::kind)

SHAPE44(0x088F6878u, func_088F6878, Void);
SHAPE44(0x089C17B4u, func_089C17B4, Void);
