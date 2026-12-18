// 0x088BF3BC (a0 = the axis object, a1 = key, a2 = the two output floats): one steering/force axis step.
// self+0x14 = the axis parameters (byte +9 = which terms are on: 1 slip term, 2 margin term, 4 wheel balance; floats +0x7C,
// +0x84 gains, +0x88 step), self+0x24 = the axis state (bytes +0x10 kind, +0x11, +0x12, +0x15, +0x96, floats +0x20 blend,
// +0x54 current, +0x58 / +0x5C margins), self+0x2C = the band (floats +0x20 low, +0x24 high), self+8 = the world
// (float +0x704, +0x4F4 step scale, +0x28 / +0x2C direction, 4 wheel records of 0x118 bytes from +0, flag byte +0x15D).
// It sums the terms into a target, clamps it to the band, moves the state's current value toward it by one step and adds
// current * the world's direction to the two floats at a2. Repaired from the 2026-12-16 draft: frame slots 0/4/8/0xC/0x10/0x14
// are the callees' outputs; no register spills (the guest frame is GuestFrame).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_088BF3BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kAxisSample = 0x088BF1FCu;   // (self, kind, kind2, key, out *, f12 = 0): writes two floats at out
constexpr u32 kNormalize = 0x08B498ACu;    // (out0 *, out1 *, f12 = float): writes two floats
constexpr u32 kWorldKind = 0x088B1A0Cu;    // (self->vtable owner): returns a small kind (2 or 3 skips the wheel term)

void func_088BF3BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 position = ctx.gpr[6];
    auto byte_at = [&](u32 address) { return rt.memory().load8(address); };
    float sum = 0.0f;
    u32 params = word(rt, self + 0x14u);
    const u32 state = word(rt, self + 0x24u);
    if ((byte_at(params + 9u) & 1u) != 0u) {
        call_guest(rt, ctx, kAxisSample, {self, byte_at(state + 0x10u), byte_at(state + 0x11u), key, frame.at(8u)}, {sum});
        const float blend = float_at(rt, state + 0x20u);
        if (!(blend == sum)) {
            call_guest(rt, ctx, kAxisSample, {self, byte_at(state + 0x15u), byte_at(state + 0x11u), key, frame.at(0x10u)}, {sum});
            const float x0 = float_at(rt, frame.at(8u));
            const float y0 = float_at(rt, frame.at(0xCu));
            const float x1 = float_at(rt, frame.at(0x10u));
            const float y1 = float_at(rt, frame.at(0x14u));
            const float weight = float_at(rt, state + 0x20u);
            put_float(rt, frame.at(8u), x0 + psp_mul(x1 - x0, weight));
            put_float(rt, frame.at(0xCu), psp_mul(y1 - y0, weight) + y0);
        }
        call_guest(rt, ctx, kNormalize, {frame.at(0u), frame.at(4u)}, {float_at(rt, word(rt, self + 8u) + 0x704u)});
        const float projected = psp_mul(float_at(rt, frame.at(8u)), float_at(rt, frame.at(4u))) +
                                psp_mul(float_at(rt, frame.at(0xCu)), float_at(rt, frame.at(0u)));
        params = word(rt, self + 0x14u);
        float gain = float_at(rt, params + 0x7Cu);
        if (((byte_at(state + 0x10u) - 3u) & 0xFFu) < 2u) gain = float_at(rt, params + 0x84u);
        sum = psp_mul(gain, projected) + sum;
    }
    if ((byte_at(params + 9u) & 2u) != 0u && byte_at(state + 0x10u) != 4u) {
        const float margin_a = float_at(rt, state + 0x58u);
        float extra = 0.0f;
        if (margin_a < 2.0f) extra = (2.0f - margin_a) + extra;
        const float margin_b = float_at(rt, state + 0x5Cu);
        if (margin_b < 2.0f) extra = extra - (2.0f - margin_b);
        sum = sum + extra;
    }
    const u32 kind = call_guest(rt, ctx, kWorldKind, {word(rt, self)}, {}).v0;
    params = word(rt, self + 0x14u);
    const u32 world = word(rt, self + 8u);
    if ((kind - 2u) >= 2u && (byte_at(params + 9u) & 4u) != 0u && word(rt, self + 0x20u) != 0u &&
        (byte_at(state + 0x12u) == 0u || static_cast<std::int8_t>(byte_at(state + 0x96u)) == 0)) {
        // The wheels on the even / odd sides that touch (flag byte +0x15D): each side counts once.
        u32 even_side = 0u;
        u32 odd_side = 0u;
        for (u32 i = 0u; i < 4u; ++i) {
            if (byte_at(world + i * 0x118u + 0x15Du) != 0u) {
                if ((i & 1u) == 0u) even_side = 1u;
                else odd_side = 1u;
            }
        }
        const s32 balance = static_cast<s32>(even_side - odd_side);
        if (balance != 0) sum = sum + psp_mul(static_cast<float>(balance), 0.5f);
    }
    bool scale = false;
    if (0.0f <= sum) {
        if (!(sum <= 0.0f)) scale = byte_at(state + 0x12u) == 1u;
    } else {
        scale = byte_at(state + 0x12u) == 2u;
    }
    if (scale) sum = psp_mul(sum, 0.75f);
    const u32 band = word(rt, self + 0x2Cu);
    const u32 mode = byte_at(state + 0x10u);
    float limit_high = float_at(rt, band + 0x24u);
    float limit_low = float_at(rt, band + 0x20u);
    if (mode == 2u) {
        limit_low = psp_mul(limit_low, 0.5f);
    } else if (mode == 1u) {
        limit_high = psp_mul(limit_high, 0.5f);
    }
    const float negative_low = -limit_low;
    float target;
    if (sum < negative_low) {
        target = negative_low;
    } else {
        target = (limit_high < sum) ? limit_high : sum;
    }
    float current = float_at(rt, state + 0x54u);
    const float step = psp_mul(float_at(rt, params + 0x88u), float_at(rt, world + 0x4F4u));
    if (current < target) {
        current = current + step;
        if (target < current) current = target;
    } else if (target < current) {
        current = current - step;
        if (current < target) current = target;
    }
    put_float(rt, state + 0x54u, current);
    const u32 world_x = word(rt, self + 8u);
    const float px = float_at(rt, position) + psp_mul(current, float_at(rt, world_x + 0x28u));
    const float py_base = float_at(rt, position + 4u);
    put_float(rt, position, px);
    const u32 world_y = word(rt, self + 8u);
    put_float(rt, position + 4u, py_base + psp_mul(current, float_at(rt, world_y + 0x2Cu)));
    ctx.gpr[2] = world_y;
}

} // namespace
} // namespace big_088BF3BC
} // namespace gt::game

GT_DECOMP(0x088BF3BCu, gt::game::big_088BF3BC::func_088BF3BC, gt::ReturnKind::Void);
