// 0x088BC0C4 (a0 = path object, a1 = mode, a2 = lane/parameter word, a3 = optional output vector, f12 = start parameter t):
// samples the path's point with the curve object returned by the virtual +0x1C and its virtual +8 (curve, owner, query
// record on the stack; the point comes back at query +0x28 / +0x2C / +0x30). The first sample is the reference; the
// parameter then grows by 0.5 up to 10 times until the point has moved by 0.2 (squared distance 0.04 in x and y).
// The reference point goes to a3 (x, y, z) when given, and the result is the heading atan2 (0x08B4A430) of the last
// step: f12 = -dx, f13 = dy.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088BC0C4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr float kStep = 0.5f;                                      // 0x3F00 << 16
constexpr float kMoved = std::bit_cast<float>(0x3D23D70Bu);        // 0.04
constexpr u32 kSamples = 10u;

void func_088BC0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 lane = ctx.gpr[6];
    const u32 output = ctx.gpr[7];
    float t = ctx.fpr[12];
    float f12 = t;
    float f13 = ctx.fpr[13];
    GuestFrame frame(ctx, 0xA0u);
    put(rt, frame.at(0xCu), lane);
    put(rt, frame.at(4u), mode == 4u ? 2u : 0u);
    put(rt, frame.at(8u), mode);
    put_float(rt, frame.at(0x10u), t);
    put(rt, frame.at(0u), 1u);
    put(rt, frame.at(0x14u), 0u);
    const u32 curve = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x1Cu), {self, mode, lane, output}, {f12}).v0;
    call_indirect(rt, ctx, word(rt, word(rt, curve) + 8u), {curve, self, frame.at(0u), output}, {f12});
    const float first_x = float_at(rt, frame.at(0x28u));
    const float first_y = float_at(rt, frame.at(0x2Cu));
    const float first_z = float_at(rt, frame.at(0x30u));
    t += kStep;
    u32 samples = kSamples;
    for (;;) {
        put_float(rt, frame.at(0x10u), t);
        call_indirect(rt, ctx, word(rt, word(rt, curve) + 8u), {curve, self, frame.at(0u), output}, {f12, f13});
        samples -= 1u;
        f12 = float_at(rt, frame.at(0x28u)) - first_x;
        f13 = float_at(rt, frame.at(0x2Cu)) - first_y;
        if (kMoved <= psp_mul(f12, f12) + psp_mul(f13, f13)) break;
        if (samples == 0u) break;
        t += kStep;
    }
    if (output != 0u) {
        put_float(rt, output + 8u, first_z);
        put_float(rt, output, first_x);
        put_float(rt, output + 4u, first_y);
    }
    const GuestResult heading = call_guest(rt, ctx, 0x08B4A430u, {curve, self, frame.at(0u), output}, {-f12, f13});
    ctx.gpr[2] = heading.v0;
    ctx.gpr[3] = heading.v1;
    ctx.fpr[0] = heading.f0;
}

} // namespace
} // namespace big_088BC0C4
} // namespace gt::game

GT_DECOMP(0x088BC0C4u, gt::game::big_088BC0C4::func_088BC0C4, gt::ReturnKind::Float);
