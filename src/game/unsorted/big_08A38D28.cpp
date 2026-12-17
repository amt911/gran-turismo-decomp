// 0x08A38D28: synthetic-shape verified draft (equiv drafts, fixed against the asm). See config/synth_shapes.txt for the shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cstdint>
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_08A38D28 {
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

// A guest call with the argument registers written to ctx exactly as the original writes them before its `jal`
// (a0-a3, t0-t3 in order); a register the call does not name keeps what an earlier call left there. Afterwards v0
// holds the result, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same for a callee whose f0 / v1 the original reads afterwards.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u8 byte_at(Runtime &rt, u32 address) { return static_cast<u8>(rt.memory().load8(address)); }
s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
u16 half_at(Runtime &rt, u32 address) { return static_cast<u16>(rt.memory().load16(address)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// 0x08A38D28 (a0 = object, f12 = the limit): a rate tracker. The upper bound at +0x14 and the limit give the larger value, the
// floor at +0x18 the smaller of it and that (stored at +0x20, and at +0x2C when that is higher). When it equals the bound or the
// float at +0x30 is zero the clock words (0x08B2E05C: +0x38 / +0x3C and +0x48 / +0x4C) are restarted, +0x40 = -1 and the 32
// samples at +0x50 and the index at +0xD0 are cleared (v0 = object + 0x80). Otherwise 0x08B6F518 gives the elapsed milliseconds: at
// 251 and more a sample ((value - float +0x30) * 1000 / elapsed) goes at +0x50 + 4 * index (the index wraps at 32) and the clock
// restarts; when over 900000 ticks passed since +0x48 the positive samples are averaged and, with 5 or more of them,
// (floor - value at +0x20) / average goes to +0x40 when that is within it.
void func_08A38D28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];  // s0
    const float limit = ctx.fpr[12];
    GuestFrame frame(ctx, 0x20u);
    const float bound = float_at(rt, self + 0x14u);  // f1
    const float larger = (limit < bound) ? bound : limit;
    float value = float_at(rt, self + 0x18u);  // f20
    if (!(value <= larger)) value = larger;
    put_float(rt, self + 0x20u, value);
    if (value < float_at(rt, self + 0x2Cu)) put_float(rt, self + 0x2Cu, value);
    if (value == float_at(rt, self + 0x14u) || float_at(rt, self + 0x30u) == 0.0f) {
        put_float(rt, self + 0x30u, value);
        GuestResult first = call_setf(rt, ctx, 0x08B2E05Cu, {});
        put(rt, self + 0x38u, first.v0);
        put(rt, self + 0x3Cu, first.v1);
        GuestResult second = call_setf(rt, ctx, 0x08B2E05Cu, {});
        put(rt, self + 0x48u, second.v0);
        put_float(rt, self + 0x40u, -1.0f);
        put(rt, self + 0x4Cu, second.v1);
        for (u32 i = 0u; i < 32u; ++i) put(rt, self + 0x50u + i * 4u, 0u);
        put(rt, self + 0xD0u, 0u);
        ctx.gpr[2] = self + 0x80u;
        ctx.gpr[3] = 0x20u;
        return;
    }
    const GuestResult now = call_setf(rt, ctx, 0x08B2E05Cu, {});
    const u32 now_low = now.v0;   // s2
    const u32 now_high = now.v1;  // s3
    u32 base_low = word(rt, self + 0x38u);
    u32 base_high = word(rt, self + 0x3Cu);
    u32 delta_low = now_low - base_low;                       // a0
    const u32 borrow = (now_low < delta_low) ? 1u : 0u;      // t0
    u32 delta_high = now_high - base_high;                    // a1
    delta_high -= borrow;
    const u32 elapsed = call_set(rt, ctx, 0x08B6F518u, {delta_low, delta_high, 1000u, 0u});
    base_low = 0u;
    if (!(static_cast<s32>(elapsed) < 0xFB)) {
        const float sampled = value - float_at(rt, self + 0x30u);
        const u32 slot = word(rt, self + 0xD0u);
        const u32 next = slot + 1u;
        const float rate = psp_mul(sampled, 1000.0f) / static_cast<float>(static_cast<s32>(elapsed));
        put(rt, self + 0xD0u, next);
        put_float(rt, (slot << 2) + self + 0x50u, rate);
        if (!(static_cast<s32>(next) < 0x20)) put(rt, self + 0xD0u, 0u);
        put_float(rt, self + 0x30u, value);
        const GuestResult restarted = call_setf(rt, ctx, 0x08B2E05Cu, {});
        put(rt, self + 0x38u, restarted.v0);
        put(rt, self + 0x3Cu, restarted.v1);
    }
    base_low = word(rt, self + 0x48u);   // v0
    base_high = word(rt, self + 0x4Cu);  // v1
    ctx.gpr[2] = base_low;
    const u32 since_low = now_low - base_low;                    // a2
    const u32 since_borrow = (now_low < since_low) ? 1u : 0u;    // a0
    u32 since_high = now_high - base_high;                       // a3
    since_high -= since_borrow;
    if (!(static_cast<s32>(since_high) > 0)) {
        if (since_high != 0u) return;
        ctx.gpr[2] = (900000u < since_low) ? 1u : 0u;
        if (!(900000u < since_low)) return;
    }
    put(rt, self + 0x48u, now_low);
    put(rt, self + 0x4Cu, now_high);
    float sum = 0.0f;  // f1
    u32 positives = 0u;  // v0
    for (u32 i = 0u; i < 32u; ++i) {
        const float sample = float_at(rt, self + 0x50u + i * 4u);
        if (0.0f < sample) {
            sum = sum + sample;
            ++positives;
        }
    }
    ctx.gpr[2] = positives;
    const float average = sum / static_cast<float>(static_cast<s32>(positives));  // f3
    if (!(0.0f < average)) return;
    ctx.gpr[2] = (static_cast<s32>(positives) < 5) ? 1u : 0u;
    if (static_cast<s32>(positives) < 5) return;
    const float span = float_at(rt, self + 0x18u) - float_at(rt, self + 0x20u);
    const float current = float_at(rt, self + 0x40u);  // f4
    const float adjusted = span / average;             // f0
    if (current <= 0.0f || adjusted < current) put_float(rt, self + 0x40u, adjusted);
}

} // namespace
} // namespace big_08A38D28
} // namespace gt::game

GT_DECOMP(0x08A38D28u, gt::game::big_08A38D28::func_08A38D28, gt::ReturnKind::Word);
