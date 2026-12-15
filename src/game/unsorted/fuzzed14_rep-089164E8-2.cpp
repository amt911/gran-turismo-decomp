// Main-session batch 3584 (for proof): structured C from tools.disasm. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3584_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A `jal`: afterwards v0 / v1 / f0 are the callee's.
float call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// s0..s6 and f20..f22 of the caller, put back on scope exit.
class Saved {
public:
    explicit Saved(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 7u; ++i) s_[i] = ctx.gpr[16u + i];
        for (unsigned i = 0u; i < 3u; ++i) f_[i] = ctx.fpr[20u + i];
    }
    ~Saved() {
        for (unsigned i = 0u; i < 7u; ++i) ctx_.gpr[16u + i] = s_[i];
        for (unsigned i = 0u; i < 3u; ++i) ctx_.fpr[20u + i] = f_[i];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 s_[7];
    float f_[3];
};

// The FPU's sqrt.s: a negative input gives the PSP's default NaN (0x7FC00000); a NaN input passes through. The host's
// std::sqrt is kept to inputs it cannot reject, so no libm call (errno path) is made where the asm makes none.
float psp_sqrt(float a) {
    if (a < 0.0f) return std::bit_cast<float>(0x7FC00000u);
    if (a != a) return a;
    return std::sqrt(a);
}

} // namespace

// 0x08915970 (a0, a1 = kind, a2, a3 = float out, t0 = float out).

// 0x089164E8 (a0 = holder, a1 = four float quads out, f12 = a parameter).
void func_089164E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float parameter = ctx.fpr[12];
    constexpr u32 one = 0x3F800000u;
    constexpr u32 half = 0x3F000000u;
    constexpr u32 minus_half = 0xBF000000u;
    constexpr u32 fifth = 0x3E4CCCCDu;
    constexpr u32 six_fifths = 0x3F99999Au;
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x100u);
    const u32 sp = frame.at(0u);
    const auto load = [&](u32 offset) { return word(rt, sp + offset); };
    const auto store = [&](u32 offset, u32 value) { put(rt, sp + offset, value); };
    ctx.gpr[22] = sp + 0x90u;
    ctx.gpr[18] = sp + 0x48u;
    ctx.gpr[17] = out;
    ctx.gpr[19] = out + 0x10u;
    ctx.gpr[16] = holder;
    ctx.gpr[20] = out + 0x20u;
    ctx.fpr[21] = parameter;
    ctx.gpr[21] = out + 0x30u;
    ctx.fpr[20] = 1.0f;
    call(rt, ctx, 0x088D32E0u, {sp + 0xCu, word(rt, holder + 4u), 6u}, {parameter});

    u32 value = load(0xCu);
    const u32 second_argument = word(rt, holder + 4u);
    store(0x28u, value);
    value = load(0x10u);
    store(0x34u, one);
    ctx.gpr[16] = sp + 0x58u;
    store(0x2Cu, value);
    value = load(0x14u);
    store(0x30u, value);
    ctx.fpr[0] = std::bit_cast<float>(value);
    call(rt, ctx, 0x088D32E0u, {sp, second_argument, 6u}, {parameter + 1.0f});

    value = load(0x28u);
    const u32 x = load(0u);
    const u32 y = load(4u);
    const u32 z = load(8u);
    const u32 second_y = load(0x2Cu);
    store(0x18u, value);
    value = load(0x30u);
    store(0x38u, x);
    store(0x3Cu, y);
    store(0x40u, z);
    store(0xCu, x);
    store(0x10u, y);
    store(0x14u, z);
    store(0x1Cu, second_y);
    store(0x20u, value);
    store(0x5Cu, one);
    store(0x34u, one);
    store(0x44u, one);
    store(0x24u, one);
    store(0x58u, 0u);
    store(0x60u, 0u);
    store(0x64u, 0u);
    ctx.fpr[0] = std::bit_cast<float>(value);
    call(rt, ctx, 0x08B4A8D4u, {sp + 0x18u, sp + 0x18u, sp + 0x38u});

    const u32 a = load(0x18u);
    const u32 b = load(0x1Cu);
    store(0x34u, one);
    store(0x48u, a);
    value = load(0x20u);
    store(0x4Cu, b);
    store(0x50u, value);
    store(0x54u, 0u);
    ctx.fpr[0] = std::bit_cast<float>(value);
    float length = std::sqrt(call(rt, ctx, 0x08B4A744u, {sp + 0x48u}));
    ctx.fpr[0] = length;
    call(rt, ctx, 0x08B4A6A0u, {sp + 0x48u}, {1.0f / length});
    store(0x64u, 0u);
    length = std::sqrt(call(rt, ctx, 0x08B4A744u, {sp + 0x58u}));
    ctx.fpr[0] = length;
    call(rt, ctx, 0x08B4A6A0u, {sp + 0x58u}, {1.0f / length});
    call(rt, ctx, 0x08B4A82Cu, {sp + 0x78u, sp + 0x58u, sp + 0x48u});

    const u32 f0_58 = load(0x58u);
    const u32 f1_5c = load(0x5Cu);
    store(0xA0u, f0_58);
    value = load(0x60u);
    store(0xA4u, f1_5c);
    store(0xA8u, value);
    value = load(0x48u);
    u32 other = load(0x64u);
    const u32 cross_x = load(0x78u);
    store(0xB0u, value);
    value = load(0x50u);
    store(0xACu, other);
    store(0xB8u, value);
    other = load(0x4Cu);
    value = load(0x28u);
    const u32 cross_y = load(0x7Cu);
    store(0xB4u, other);
    store(0xC0u, value);
    other = load(0x54u);
    value = load(0x30u);
    const u32 cross_z = load(0x80u);
    store(0xBCu, other);
    store(0xC8u, value);
    other = load(0x2Cu);
    value = load(0x34u);
    store(0x90u, cross_x);
    store(0x94u, cross_y);
    store(0x98u, cross_z);
    store(0xC4u, other);
    store(0x68u, cross_x);
    store(0x6Cu, cross_y);
    store(0x70u, cross_z);
    store(0x9Cu, 0u);
    store(0x74u, 0u);
    store(0xCCu, value);
    ctx.fpr[0] = std::bit_cast<float>(value);
    const u32 second = out + 0x10u;
    const u32 third = out + 0x20u;
    const u32 fourth = out + 0x30u;
    put(rt, out, half);
    put(rt, out + 4u, fifth);
    put(rt, out + 8u, 0u);
    put(rt, out + 0x10u, minus_half);
    put(rt, out + 0xCu, one);
    put(rt, second + 4u, fifth);
    put(rt, second + 8u, 0u);
    put(rt, second + 0xCu, one);
    put(rt, out + 0x20u, minus_half);
    put(rt, third + 4u, six_fifths);
    put(rt, third + 8u, 0u);
    put(rt, third + 0xCu, one);
    put(rt, out + 0x30u, half);
    put(rt, fourth + 4u, six_fifths);
    put(rt, fourth + 8u, 0u);
    put(rt, fourth + 0xCu, one);
    const u32 matrix = sp + 0x90u;
    call(rt, ctx, 0x08B4A774u, {out, matrix, out});
    call(rt, ctx, 0x08B4A774u, {second, matrix, second});
    call(rt, ctx, 0x08B4A774u, {third, matrix, third});
    call(rt, ctx, 0x08B4A774u, {fourth, matrix, fourth});
}

} // namespace new_batch_main_3584_f14
} // namespace gt::game

GT_DECOMP(0x089164E8u, gt::game::new_batch_main_3584_f14::func_089164E8, gt::ReturnKind::Word);
