// Big function 0x088ACBA0: structured C written from tools/disasm, repaired against the asm (equiv drafts, 2026-12-16).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <cmath>
#include <initializer_list>

namespace gt::game {
namespace big_088ACBA0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call; afterwards v0/v1 and a1 hold the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
         std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
s16 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u16 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
// mul.s with the asm's operand order: a NaN operand comes back quieted, fs first (as the host's mulss does).
float mul_fs_first(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u);
    return a * b;
}

// 0x088ACBA0 (a0 = this, a1 = an argument of 0x08B4AD90, a2 = a vector, a3 = a vector + 8): 0x08B4AD90(&a, a2,
// a3 + this's word +0x3D0 * 0x28 + 0x284) and 0x08B4AC30(&a, &a, this + 8) run, then 0x08B4AC0C(&b, &b, &a) and
// 0x08B4AD90(&c, a1, this + this's word +0x3CC * 0x28 + 0x294) with 0x08B4ABCC(&c, &b) answering a float that takes this's
// word +0x3CC element's +0x29C added; a value not above zero ends it, else 0x08B4A560(&d, (value * -0.5)) runs with
// 0x08B4AC0C(a3 + 8, a3 + 8, &d) and 0x08B4AC30(this + 8, this + 8, &d).
void func_088ACBA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    const u32 index = word(rt, self + 0x3D0u);
    call(rt, ctx, 0x08B4AD90u, {frame.at(0x20u), third, fourth + index * 0x28u + 0x284u});
    put_float(rt, frame.at(0u), float_at(rt, fourth + 8u));
    put_float(rt, frame.at(4u), float_at(rt, fourth + 0xCu));
    call(rt, ctx, 0x08B4AC30u, {frame.at(0u), frame.at(0u), self + 8u});
    put_float(rt, frame.at(8u), float_at(rt, frame.at(0u)));
    put_float(rt, frame.at(0xCu), float_at(rt, frame.at(4u)));
    call(rt, ctx, 0x08B4AC0Cu, {frame.at(8u), frame.at(8u), frame.at(0x20u)});
    const u32 other = word(rt, self + 0x3CCu);
    put_float(rt, frame.at(0x14u), float_at(rt, frame.at(0xCu)));
    put_float(rt, frame.at(0x10u), float_at(rt, frame.at(8u)));
    call(rt, ctx, 0x08B4AD90u, {frame.at(0x18u), second, self + other * 0x28u + 0x294u});
    const GuestResult measured = call_guest(rt, ctx, 0x08B4ABCCu, {frame.at(0x18u), frame.at(0x10u)}, {});
    ctx.gpr[2] = measured.v0;
    ctx.gpr[3] = measured.v1;
    ctx.gpr[5] = measured.a1;
    ctx.fpr[0] = measured.f0;
    const u32 third_index = word(rt, self + 0x3CCu);
    ctx.gpr[3] = third_index << 5;
    ctx.gpr[2] = self + third_index * 0x28u;
    const float total = measured.f0 + float_at(rt, self + third_index * 0x28u + 0x29Cu);
    const float scale = mul_fs_first(-total, 0.5f);
    ctx.fpr[0] = total;
    ctx.fpr[1] = 0.0f;
    ctx.fpr[2] = -total;
    ctx.fpr[12] = scale;
    if (total <= 0.0f) return;
    put_float(rt, frame.at(0x28u), float_at(rt, frame.at(0x18u)));
    put_float(rt, frame.at(0x2Cu), float_at(rt, frame.at(0x1Cu)));
    call(rt, ctx, 0x08B4A560u, {frame.at(0x28u)}, {scale});
    call(rt, ctx, 0x08B4AC0Cu, {fourth + 8u, fourth + 8u, frame.at(0x28u)});
    call(rt, ctx, 0x08B4AC30u, {self + 8u, self + 8u, frame.at(0x28u)});
}

} // namespace
} // namespace big_088ACBA0
} // namespace gt::game

GT_DECOMP(0x088ACBA0u, gt::game::big_088ACBA0::func_088ACBA0, gt::ReturnKind::Word);
