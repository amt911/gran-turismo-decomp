// Hot batch 126: functions of 350-450 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>
#include <optional>

namespace gt::game {
namespace hot_batch_126 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

// A 0x2C-byte focus entry is plain data (11 words); its assignment copies them all.
void copy_entry(psprecomp::Runtime &rt, std::uint32_t to, std::uint32_t from) {
    for (std::uint32_t k = 0u; k != 0x2Cu; k += 4u) put(rt, to + k, word(rt, from + k));
}

} // namespace


// func_0894C460(engine, spec, power, extra): fills an engine from its spec. engine+0xCE = 10 * (spec+0x120, else the
// byte +0xBC); engine+0xCC = 100 * (the byte +0xBD, else the last rpm byte), at least 100 * byte +0xBE + 200; an empty
// last torque entry takes the one before it. The n = byte +0xBF rpm bytes (+0xC0) become rad/s at engine+0xC
// (100 rpm * pi / 30). Torque at engine+0x6C: the spec's halfwords +0xD8 (below -1 read as unsigned) * 9.8 * scale,
// the scale a line from f21 to f21 + f22 over the rpm range, through the curve func_08960BE8 (made by func_08960A48
// from byte +0xC and D_08CDE094) when the signed byte +0xB is set (f21, f22 from it and D_08CDE096 / D_08CDE097,
// floored at the minimum D_08CDE095 %), else from +0x10C / +0x10A (0.01 / 0.001); times +0x108 * 1e-5 (else 0.01)
// and +0x7 % (unless 0 or 100). Then func_08946734(engine, n, rpm, torque, 0, 0), engine+0xD0 = +0xBA * 0.98 (* 0.9
// with D_08CDE690, else / the top rpm), func_0894C294(spec, engine, extra), each torque entry scaled by
// func_0894C240 / func_0894C178 at its rpm, and a positive `power` gives engine+0xDB = 1 and the limits +0xE0 / +0xDC.
void func_0894C460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t engine = ctx.gpr[4];
    const std::uint32_t spec = ctx.gpr[5];
    const std::int32_t power = signed_of(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x10u), ctx.gpr[7]);
    const auto f = [&](std::uint32_t address) { return float_at(rt, address); };
    const auto constant = [](std::uint32_t bits) { return std::bit_cast<float>(bits); };
    const auto lh = [&](std::uint32_t address) { return signed_of(sext16(half_u(rt, address))); };
    const std::int32_t limit = lh(spec + 0x120u);
    put16(rt, engine + 0xCEu, static_cast<std::uint32_t>((limit != 0 ? limit : static_cast<std::int32_t>(byte_u(rt, spec + 0xBCu))) * 10));
    const std::uint32_t top = byte_u(rt, spec + 0xBDu);
    put16(rt, engine + 0xCCu, (top != 0u ? top : byte_u(rt, spec + 0xBFu + byte_u(rt, spec + 0xBFu))) * 100u);
    const std::int32_t least = static_cast<std::int32_t>(byte_u(rt, spec + 0xBEu) * 100u) + 0xC8;
    if (static_cast<std::int32_t>(half_u(rt, engine + 0xCCu)) < least) put16(rt, engine + 0xCCu, static_cast<std::uint32_t>(least));
    const std::uint32_t n = byte_u(rt, spec + 0xBFu);
    const std::uint32_t last_torque = spec + (n - 1u) * 2u + 0xD8u;
    if (lh(last_torque) == 0) put16(rt, last_torque, half_u(rt, spec + n * 2u + 0xD4u));
    for (std::uint32_t i = 0u; static_cast<std::int32_t>(i) < static_cast<std::int32_t>(n); ++i) {
        put_float(rt, engine + 0xCu + 4u * i, psp_mul(static_cast<float>(static_cast<std::int32_t>(byte_u(rt, spec + 0xC0u + i) * 100u)), constant(0x3DD67750u)));
    }
    const std::int32_t shape = signed_of(sext8(byte_u(rt, spec + 0xBu)));
    float base, span;
    if (shape != 0) {
        const float amount = static_cast<float>(shape) / 100.0f;
        const float low = static_cast<float>(static_cast<std::int32_t>(byte_u(rt, 0x08CDE096u))) / -100.0f;
        const float high = static_cast<float>(static_cast<std::int32_t>(byte_u(rt, 0x08CDE097u))) / 100.0f;
        base = psp_mul(amount, low) + 1.0f;
        span = psp_mul(amount, high) + 1.0f;
    } else {
        base = 1.0f;
        const std::uint32_t low = half_u(rt, spec + 0x10Cu);
        if (low != 0u) base = psp_mul(static_cast<float>(static_cast<std::int32_t>(low)), constant(0x3C23D70Au));
        span = 1.0f;
        const std::uint32_t high = half_u(rt, spec + 0x10Au);
        if (high != 0u) span = psp_mul(static_cast<float>(static_cast<std::int32_t>(high)), constant(0x3A83126Fu));
    }
    float rpm_top = f(engine + 8u + 4u * n);
    const float rpm_low = f(engine + 0xCu);
    float scale = constant(0x3C23D70Au);
    const std::uint32_t factor = half_u(rt, spec + 0x108u);
    if (factor != 0u) scale = psp_mul(psp_mul(static_cast<float>(static_cast<std::int32_t>(factor)), constant(0x3A83126Fu)), scale);
    const std::uint32_t percent = byte_u(rt, spec + 7u);
    if (percent != 0u && percent != 0x64u) scale = psp_mul(scale, static_cast<float>(static_cast<std::int32_t>(percent)) / 100.0f);
    const float floor = psp_mul(scale, static_cast<float>(static_cast<std::int32_t>(byte_u(rt, 0x08CDE095u))) / 100.0f);
    const std::uint32_t curve = byte_u(rt, spec + 0xCu);
    (void)call_set(rt, ctx, 0x08960A48u, {frame.at(0u), curve < 3u ? curve : 0u, byte_u(rt, 0x08CDE094u)});
    if (static_cast<std::int32_t>(n) > 0) {
        rpm_top = rpm_top - rpm_low;
        span = span - base;
        for (std::uint32_t i = 0u; i != n; ++i) {
            const float rpm = f(engine + 0xCu + 4u * i);
            float torque;
            if (shape != 0) {
                const float at = call_setf(rt, ctx, 0x08960BE8u, {frame.at(0u), 0u}, {(rpm - rpm_low) / rpm_top}).f0;
                torque = psp_mul(scale, base + psp_mul(at, span));
                if (torque < floor) torque = floor;
            } else {
                torque = psp_mul(scale, base + psp_mul(span, rpm - rpm_low) / rpm_top);
            }
            std::int32_t raw = lh(spec + 0xD8u + 2u * i);
            if (raw < -1) raw += 0x10000;
            put_float(rt, engine + 0x6Cu + 4u * i, psp_mul(torque, psp_mul(static_cast<float>(raw), constant(0x411CCCCDu))));
        }
    }
    (void)call_set(rt, ctx, 0x08946734u, {engine, byte_u(rt, spec + 0xBFu), engine + 0xCu, engine + 0x6Cu, 0u, 0u});
    const float force = psp_mul(psp_mul(static_cast<float>(static_cast<std::int32_t>(half_u(rt, spec + 0xBAu))), constant(0x3DCCCCCDu)), constant(0x411CCCCDu));
    const float top_rpm = f(engine + 8u + 4u * byte_u(rt, spec + 0xBFu));
    put_float(rt, engine + 0xD0u, byte_u(rt, 0x08CDE690u) != 0u ? psp_mul(force, constant(0x3F666666u)) : force / top_rpm);
    (void)call_set(rt, ctx, 0x0894C294u, {spec, engine, word(rt, frame.at(0x10u))});
    // v0 after the loop: its last test (0), or the count when it is not positive
    ctx.gpr[2] = static_cast<std::uint32_t>(lh(engine));
    for (std::int32_t i = 0; i < lh(engine);) {
        const std::uint32_t rpm = sext16(byte_u(rt, spec + 0xC0u + static_cast<std::uint32_t>(i)) * 100u);
        const float numerator = call_setf(rt, ctx, 0x0894C240u, {engine, rpm, rpm, frame.at(0u)}, {}).f0;
        const float denominator = call_setf(rt, ctx, 0x0894C178u, {engine, rpm, rpm, frame.at(0u)}, {}).f0;
        const std::uint32_t slot = engine + 0x6Cu + 4u * static_cast<std::uint32_t>(i);
        put_float(rt, slot, psp_mul(numerator / denominator, f(slot)));
        ++i;
        ctx.gpr[2] = i < lh(engine) ? 1u : 0u;
    }
    put8(rt, engine + 0xDBu, 0u);
    put(rt, engine + 0xDCu, 0u);
    if (power <= 0) return;
    put8(rt, engine + 0xDBu, 1u);
    float limit_force = psp_mul(static_cast<float>(power), constant(0x411CCCCDu));
    limit_force = psp_mul(limit_force, constant(0x44330CCDu));
    limit_force = psp_mul(limit_force, constant(0x40C90FDBu));
    limit_force = limit_force / 60.0f;
    const std::uint32_t raw_share = byte_u(rt, 0x08CDE510u);
    const float share = psp_mul(static_cast<float>(static_cast<std::int32_t>(raw_share)), constant(0x3C23D70Au));
    put_float(rt, engine + 0xE0u, share);
    put_float(rt, engine + 0xDCu, limit_force / (psp_mul(share, -0.5f) + 1.0f));
    ctx.gpr[2] = raw_share;
}

} // namespace hot_batch_126
} // namespace gt::game

#define HOT126(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_126::name, gt::ReturnKind::kind)
// HOT126(0x0894C460u, func_0894C460, Word);  // batch 126: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
