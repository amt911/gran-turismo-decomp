// Big function 0x088CAC4C (draft from the equivalence fuzzer's pool, fixed against the asm; verified by synthetic cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088CAC4C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call; afterwards `v0` holds its result, as after the original's `jal` (a callee that never writes v0
// leaves it what it was called with, and call_guest does the same).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-$f19 and a float result in $f0; v0, v1 and f0 land in the context as after
// the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Copies the four floats of one frame slot block to another (the original's lwc1/swc1 runs).
void copy_quad(Runtime &rt, u32 from, u32 to) {
    for (u32 i = 0u; i < 4u; ++i) put_float(rt, to + 4u * i, float_at(rt, from + 4u * i));
}

// 0x088CAC4C (a0 = curve, a1 = row, a2 = column, f12 = start): writes 21 samples of a spline into the mesh at
// curve + 0xAB0. The provider at a0 + 0xC picks one of three modes for each of two parameter ranges (virtual slot
// +0x18 asked for 9/2/6 and 8/1/6); 0x088CA2BC turns a mode and the current 0x30/0x34 pair into the next pair and
// writes two 4-vectors (0x70/0x90, 0x80, 0x60). Each of the two stages then walks the direction with 0x08B4A6A0,
// adds the start vector (0x08B4A890) and consumes the pair (0x088C969C), writing one 3-float vector per sample.
void func_088CAC4C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x110u);
    const u32 curve = ctx.gpr[4];
    const u32 row = ctx.gpr[5];
    const u32 column = ctx.gpr[6];
    const float start = ctx.fpr[12];
    const u32 provider = word(rt, curve + 0xCu);

    const auto supported = [&](u32 mode) {
        const u32 table = word(rt, provider);
        ctx.gpr[3] = table;
        return call_indirect(rt, ctx, word(rt, table + 0x18u), {provider, mode}) != 0u;
    };
    u32 mode_a = 9u;
    if (!supported(9u)) mode_a = supported(2u) ? 2u : 6u;
    u32 mode_b = 8u;
    if (!supported(8u)) mode_b = supported(1u) ? 1u : 6u;
    put(rt, frame.at(0xC4u), mode_a);
    put(rt, frame.at(0xC0u), mode_b);

    u32 pair_lo = call_f(rt, ctx, 0x088CA2BCu,
                         {curve, mode_a, word(rt, curve + 0x30u), word(rt, curve + 0x34u), frame.at(0x70u),
                          frame.at(0x90u)},
                         {0.0f, start})
                        .v0;
    u32 pair_hi = ctx.gpr[3];
    put(rt, curve + 0x30u, pair_lo);
    put(rt, curve + 0x34u, pair_hi);
    pair_lo = call_f(rt, ctx, 0x088CA2BCu, {curve, word(rt, frame.at(0xC0u)), pair_lo, pair_hi, frame.at(0x80u), 0u},
                     {0.0f, start})
                   .v0;
    pair_hi = ctx.gpr[3];
    put(rt, curve + 0x30u, pair_lo);
    put(rt, curve + 0x34u, pair_hi);
    const float shifted = start + 1.0f;
    pair_lo = call_f(rt, ctx, 0x088CA2BCu, {curve, word(rt, frame.at(0xC4u)), pair_lo, pair_hi, frame.at(0x60u), 0u},
                     {0.0f, shifted})
                   .v0;
    pair_hi = ctx.gpr[3];
    put(rt, curve + 0x30u, pair_lo);
    put(rt, curve + 0x34u, pair_hi);

    const u32 stride = (column << 9) - (column << 3);  // 504 * column
    const u32 grid = (row << 10) - (row << 4);         // 1008 * row
    put(rt, frame.at(0xCCu), column << 9);
    put(rt, frame.at(0xC8u), column << 3);

    // Stage one: direction from the 0x80 block, 21 samples at 0xAB0 + 0x18 * i + stride + grid, vec3 at +0.
    copy_quad(rt, frame.at(0x80u), frame.at(0x50u));
    call(rt, ctx, 0x08B4A8D4u, {frame.at(0x50u), frame.at(0x50u), frame.at(0x70u)});
    copy_quad(rt, frame.at(0x50u), frame.at(0xA0u));
    const float length = call_f(rt, ctx, 0x08B4A744u, {frame.at(0xA0u)}, {}).f0;
    const float step_scale = std::sqrt(length) / 20.0f;
    const float normalization = 1.0f / std::sqrt(call_f(rt, ctx, 0x08B4A744u, {frame.at(0xA0u)}, {}).f0);
    call_f(rt, ctx, 0x08B4A6A0u, {frame.at(0xA0u)}, {normalization});
    for (u32 i = 0u; i < 0x15u; ++i) {
        copy_quad(rt, frame.at(0xA0u), frame.at(0x30u));
        call_f(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {step_scale});
        copy_quad(rt, frame.at(0x30u), frame.at(0x40u));
        call_f(rt, ctx, 0x08B4A6A0u, {frame.at(0x40u)}, {static_cast<float>(i)});
        copy_quad(rt, frame.at(0x70u), frame.at(0xB0u));
        call(rt, ctx, 0x08B4A890u, {frame.at(0xB0u), frame.at(0xB0u), frame.at(0x40u)});
        const u32 next_lo = call_f(rt, ctx, 0x088C969Cu,
                                  {curve, frame.at(0xB0u), word(rt, curve + 0x30u), word(rt, curve + 0x34u),
                                   frame.at(0xB0u)},
                                  {})
                                .v0;
        const u32 next_hi = ctx.gpr[3];
        put(rt, curve + 0x30u, next_lo);
        put(rt, curve + 0x34u, next_hi);
        const u32 entry = curve + 0xAB0u + 0x18u * i + stride + grid;
        put_float(rt, entry, float_at(rt, frame.at(0xB0u)));
        put_float(rt, entry + 4u, float_at(rt, frame.at(0xB4u)) + std::bit_cast<float>(0x3D4CCCCDu));
        put_float(rt, entry + 8u, float_at(rt, frame.at(0xB8u)));
    }

    // Stage two: the same walk one step later (start + 0.3), vec3 at entry + 0xC.
    const float later = start + std::bit_cast<float>(0x3E99999Au);
    pair_lo = call_f(rt, ctx, 0x088CA2BCu,
                     {curve, word(rt, frame.at(0xC4u)), word(rt, curve + 0x30u), word(rt, curve + 0x34u),
                      frame.at(0x70u), frame.at(0x90u)},
                     {0.0f, later})
                   .v0;
    pair_hi = ctx.gpr[3];
    put(rt, curve + 0x30u, pair_lo);
    put(rt, curve + 0x34u, pair_hi);
    pair_lo = call_f(rt, ctx, 0x088CA2BCu, {curve, word(rt, frame.at(0xC0u)), pair_lo, pair_hi, frame.at(0x80u), 0u},
                     {0.0f, later})
                   .v0;
    pair_hi = ctx.gpr[3];
    put(rt, curve + 0x30u, pair_lo);
    put(rt, curve + 0x34u, pair_hi);
    pair_lo = call_f(rt, ctx, 0x088CA2BCu,
                     {curve, word(rt, frame.at(0xC4u)), pair_lo, pair_hi, frame.at(0x60u), 0u},
                     {0.0f, later + 1.0f})
                   .v0;
    pair_hi = ctx.gpr[3];
    put(rt, curve + 0x30u, pair_lo);
    put(rt, curve + 0x34u, pair_hi);

    copy_quad(rt, frame.at(0x80u), frame.at(0x20u));
    call(rt, ctx, 0x08B4A8D4u, {frame.at(0x20u), frame.at(0x20u), frame.at(0x70u)});
    copy_quad(rt, frame.at(0x20u), frame.at(0xA0u));
    const float length2 = call_f(rt, ctx, 0x08B4A744u, {frame.at(0xA0u)}, {}).f0;
    const float step_scale2 = std::sqrt(length2) / 20.0f;
    const float normalization2 = 1.0f / std::sqrt(call_f(rt, ctx, 0x08B4A744u, {frame.at(0xA0u)}, {}).f0);
    call_f(rt, ctx, 0x08B4A6A0u, {frame.at(0xA0u)}, {normalization2});
    for (u32 i = 0u; i < 0x15u; ++i) {
        copy_quad(rt, frame.at(0xA0u), frame.at(0x0u));
        call_f(rt, ctx, 0x08B4A6A0u, {frame.at(0x0u)}, {step_scale2});
        copy_quad(rt, frame.at(0x0u), frame.at(0x10u));
        call_f(rt, ctx, 0x08B4A6A0u, {frame.at(0x10u)}, {static_cast<float>(i)});
        copy_quad(rt, frame.at(0x70u), frame.at(0xB0u));
        call(rt, ctx, 0x08B4A890u, {frame.at(0xB0u), frame.at(0xB0u), frame.at(0x10u)});
        const u32 next_lo = call_f(rt, ctx, 0x088C969Cu,
                                  {curve, frame.at(0xB0u), word(rt, curve + 0x30u), word(rt, curve + 0x34u),
                                   frame.at(0xB0u)},
                                  {})
                                .v0;
        const u32 next_hi = ctx.gpr[3];
        put(rt, curve + 0x30u, next_lo);
        put(rt, curve + 0x34u, next_hi);
        const u32 entry = curve + 0xAB0u + 0x18u * i + stride + grid + 0xCu;
        put_float(rt, entry, float_at(rt, frame.at(0xB0u)));
        put_float(rt, entry + 4u, float_at(rt, frame.at(0xB4u)) + std::bit_cast<float>(0x3D4CCCCDu));
        put_float(rt, entry + 8u, float_at(rt, frame.at(0xB8u)));
    }
    ctx.gpr[2] = 0x15u;  // the loop test's `addiu $v0, $zero, 0x15`
}

} // namespace
} // namespace big_088CAC4C
} // namespace gt::game

#define BIG088CAC4C(address, name, kind) GT_DECOMP(address, gt::game::big_088CAC4C::name, gt::ReturnKind::kind)
BIG088CAC4C(0x088CAC4Cu, func_088CAC4C, Word);
