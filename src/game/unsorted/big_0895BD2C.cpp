// 0x0895BD2C: synthetic-shape verified draft (equiv drafts, fixed against the asm). See config/synth_shapes.txt for the shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cstdint>
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_0895BD2C {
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
// 0x0895BD2C (a0 = object; f12 stays the caller's until the last call): a follow-the-target float. The shared state is word(a0+8) and
// the table base word(a0+0xC) + 0x270. The current value (+0x5F0, kept in f20, starting at 1.0 or the table entry at +0x58 + 4 * kind)
// moves toward a target by factor * f0-of-0x0895549C * the previous step (+0x5F0): the target comes from byte +0x5F8 / +0x5F9 and, when
// 0x0895BBA4 agrees, from a halfword at +0x48 scaled and clamped between the table entry and 1.0; the constants are the floats at
// 0x08CDE4F0 / 4F4 / 4FC / 500. Byte +0x512 is set when it moves and no flag byte (+0xE, +4) forbids it. The result is the stored value
// times 0x089491A0(a0, f12 = the float at +0x534) (f0; v0 = that call's).
void func_0895BD2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];  // s4
    GuestFrame frame(ctx, 0x40u);
    float current = 1.0f;  // f20
    const u32 table = word(rt, self + 0xCu) + 0x270u;  // s2
    const u32 state = word(rt, self + 8u);              // s1
    const GuestResult first = call_setf(rt, ctx, 0x0895549Cu, {});
    const float scale = first.f0;  // f24
    call_setf(rt, ctx, 0x0895BC94u, {});
    const u32 kind = byte_at(rt, state + 0x5F8u);  // s0
    const float rate = float_at(rt, state + 0x534u);  // f23
    const bool small = kind < 2u;                  // s3
    const float gain = float_at(rt, state + 0x530u);  // f22
    if (!small) current = float_at(rt, table + kind * 4u + 0x58u);
    if (byte_at(rt, state + 0x5F9u) == 1u && kind != 0u) {
        const float span = float_at(rt, state + 0x5E8u);  // f21
        current = float_at(rt, state + 0x590u) / span;
        if (1.0f < current) {
            current = 1.0f;
        } else {
            const float lower = float_at(rt, table + byte_at(rt, table + 0x10u) * 4u + 0x58u);
            if (current < lower) current = lower;
        }
        float target;       // f4
        float factor;       // f0
        u32 may_flag;       // v1
        if (call_set(rt, ctx, 0x0895BBA4u, {table}) != 0u) {
            const float hundredth = psp_mul(static_cast<float>(static_cast<s32>(half_at(rt, table + 0x48u))), std::bit_cast<float>(0x3DD67750u));  // f3
            const float blend = psp_mul(gain, std::bit_cast<float>(0x3ECCCCCDu)) + std::bit_cast<float>(0x3F19999Au);  // f2
            const float demand = psp_mul(hundredth, blend);  // f3
            target = 1.0f;
            if (demand < span) {
                target = demand / span;
                const float lower = float_at(rt, table + byte_at(rt, table + 0x10u) * 4u + 0x58u);
                if (target < lower) {
                    target = lower;
                } else if (1.0f < target) {
                    target = 1.0f;
                }
            }
            const float low = float_at(rt, 0x08CDE4FCu);
            const float high = float_at(rt, 0x08CDE500u);
            factor = low + psp_mul(gain, high - low);
            may_flag = 0u;
        } else {
            target = 1.0f;
            if (!small) target = float_at(rt, table + kind * 4u + 0x58u);
            factor = (target < current) ? float_at(rt, 0x08CDE4F4u) : float_at(rt, 0x08CDE4F0u);
            may_flag = 1u;
            if (byte_at(rt, state + 0xEu) == 0u) may_flag = (byte_at(rt, state + 4u) != 0u) ? 0u : 1u;
        }
        const float step = psp_mul(factor, scale);  // f1
        if (!(current == target)) {
            const float previous = psp_mul(step, float_at(rt, state + 0x5F0u));  // f0
            bool reached = false;
            if (current < target) {
                current = current + previous;
                if (target <= current) {
                    current = target;
                    reached = true;
                }
            } else {
                current = current - previous;
                if (current <= target) {
                    current = target;
                    reached = true;
                }
            }
            if (!reached && may_flag != 0u) put8(rt, state + 0x512u, 1u);
        }
    }
    put_float(rt, state + 0x5F0u, current);
    const GuestResult last = call_setf(rt, ctx, 0x089491A0u, {self}, {rate});
    ctx.fpr[0] = psp_mul(current, last.f0);
}

} // namespace
} // namespace big_0895BD2C
} // namespace gt::game

GT_DECOMP(0x0895BD2Cu, gt::game::big_0895BD2C::func_0895BD2C, gt::ReturnKind::Float);
