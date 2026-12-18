// 0x08AD45F4 (a0 = object, a1 and a2 = the two words the tail virtual gets after a0): resets the object
// and starts a turn-in animation. Zeroes the twelve words at +0, +0x10 and +0x20 and the quads at +0x40 and
// +0x50, clears +0x30; +0x34/+0x38 take the two floats the table record at +0x9C + 0x10 * byte(+0x85) gives
// (an angle in turns through a small-angle series, then one minus it times the record's +0xC); 0x08AD7334
// fills the three floats at sp (a unit vector) and 0x08AD791C scales them with the record's +4 and +0xC.
// The two rotation columns go out as VFPU columns: C000 = (sp[0], sp[4], sp[8], 0) at +0x70 and C010 =
// -(sp[0xC], sp[0x10], 0, 0) at +0x60 (the negation flips the sign bits, also of the zeros). +0x80 takes the
// vtable entry the call goes through (table 0x08C907F8, index (mode) 0, 4, 8 or 12 from the byte at +0x84 and
// the record's +0xC). v0 = the virtual's result. The compiler's VFPU scratch C400 is saved and restored.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace big_08AD45F4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kUnitVector = 0x08AD7334u;   // (out *): {1.0f, 0, 0, 0, 0}
constexpr u32 kScaleVector = 0x08AD791Cu;  // (out *, f12, f13, f14)
constexpr u32 kAnimationTable = 0x08C907F8u;

void func_08AD45F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 record = self + 0x9Cu + (static_cast<u32>(rt.memory().load8(self + 0x85u)) << 4);
    const u32 flags = rt.memory().load8(self + 0x84u);
    u32 mode = word(rt, record) != 1u ? 0u : 2u;
    mode |= flags;
    if (static_cast<s32>(mode) >= 4) mode = 0u;
    mode <<= 2;
    for (u32 offset = 0u; offset <= 0x30u; offset += 4u) put(rt, self + offset, 0u);
    const s32 steps = static_cast<s32>(word(rt, record + 4u));
    const float angle = static_cast<float>(steps) * std::bit_cast<float>(0x40C90FDBu);
    const float scaled = angle * std::bit_cast<float>(0x37BE37C6u);
    const float squared = scaled * scaled;
    const float negative_half = scaled * -0.5f;
    const float half = scaled * 0.5f;
    const float root = std::sqrt(squared + 4.0f);
    const float cubic = scaled * half;
    const float turned = (cubic + negative_half * root) + 1.0f;
    put_float(rt, self + 0x34u, turned);
    put_float(rt, frame.at(0x14u), std::bit_cast<float>(0x39156593u));
    put_float(rt, self + 0x38u, (1.0f - turned) * float_at(rt, record + 0xCu));
    call_guest(rt, ctx, kUnitVector, {frame.at(0u)});
    call_guest(rt, ctx, kScaleVector, {frame.at(0u)}, {float_at(rt, record + 0xCu), static_cast<float>(steps), 250.0f});
    // mtv zero,S012; lv.s S010,0xC(sp); lv.s S011,0x10(sp); vmov.s S013,S012; lv.s S000..S002 from sp+0/4/8; vmov.s S003,S012;
    // vneg.q C010,C010. The registers stay as the original leaves them: later graphics code reads them.
    gt::vfpu::move_to(ctx, 0u, 65u);
    gt::vfpu::load_scalar(rt, ctx, 1u, frame.at(0xCu));
    gt::vfpu::load_scalar(rt, ctx, 33u, frame.at(0x10u));
    gt::vfpu::unary(ctx, 0u, 97u, 65u, 1u);
    gt::vfpu::load_scalar(rt, ctx, 0u, frame.at(0u));
    gt::vfpu::load_scalar(rt, ctx, 32u, frame.at(4u));
    gt::vfpu::load_scalar(rt, ctx, 64u, frame.at(8u));
    gt::vfpu::unary(ctx, 0u, 96u, 65u, 1u);
    gt::vfpu::unary(ctx, 2u, 1u, 1u, 4u);
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(rt, self + 0x40u + offset, 0u);  // C400 is zero here
    gt::vfpu::store_quad(rt, ctx, 1u, self + 0x60u);
    gt::vfpu::store_quad(rt, ctx, 0u, self + 0x70u);
    const u32 target = word(rt, kAnimationTable + mode);
    put(rt, self + 0x80u, target);
    ctx.gpr[2] = call_indirect(rt, ctx, target, {self, first, second});
}

} // namespace
} // namespace big_08AD45F4
} // namespace gt::game

GT_DECOMP(0x08AD45F4u, gt::game::big_08AD45F4::func_08AD45F4, gt::ReturnKind::Word);
