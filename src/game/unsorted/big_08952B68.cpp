// New batch, main session 364: 0x08952B68 (1662 instructions), the per-car input step that 0x0894DD9C calls for a car
// it drives itself (a0 = car, a1 = the 32-byte input record that 0x08896780 fills and 0x08948B78 clamps). Structured C
// written from `tools.disasm 08952B68`; the record is snapshotted into the frame and every field is read from the copy.
// Role words below describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08952B68 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers the original leaves them in (v0 / v1 / f0).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers the original sets before the jal (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// FPU values with the asm's operand order (fs first): a NaN operand comes back quieted, fs's first, as the host's
// addss/subss/mulss/divss do in the recompiled original (a plain `a + b` may be compiled with the operands swapped);
// mul.s of inf * 0 gives the canonical 0x7FC00000.
struct F {
    float v;
    F() = default;
    constexpr F(float x) : v(x) {}
    explicit operator float() const { return v; }
};
inline bool nan_first(F a, F b, float &out) {
    if (std::isnan(a.v)) { out = std::bit_cast<float>(std::bit_cast<u32>(a.v) | 0x00400000u); return true; }
    if (std::isnan(b.v)) { out = std::bit_cast<float>(std::bit_cast<u32>(b.v) | 0x00400000u); return true; }
    return false;
}
inline F operator+(F a, F b) { float r; return nan_first(a, b, r) ? F(r) : F(a.v + b.v); }
inline F operator-(F a, F b) { float r; return nan_first(a, b, r) ? F(r) : F(a.v - b.v); }
inline F operator/(F a, F b) { float r; return nan_first(a, b, r) ? F(r) : F(a.v / b.v); }
inline F operator*(F a, F b) {
    float r;
    if (nan_first(a, b, r)) return F(r);
    if ((std::isinf(a.v) && b.v == 0.0f) || (std::isinf(b.v) && a.v == 0.0f)) return F(std::bit_cast<float>(0x7FC00000u));
    return F(a.v * b.v);
}
inline F operator-(F a) { return F(std::bit_cast<float>(std::bit_cast<u32>(a.v) ^ 0x80000000u)); }  // neg.s
inline F &operator+=(F &a, F b) { return a = a + b; }
inline F &operator-=(F &a, F b) { return a = a - b; }
inline F &operator*=(F &a, F b) { return a = a * b; }
inline F &operator/=(F &a, F b) { return a = a / b; }
inline bool operator<(F a, F b) { return a.v < b.v; }
inline bool operator>(F a, F b) { return a.v > b.v; }
inline bool operator<=(F a, F b) { return a.v <= b.v; }
inline bool operator>=(F a, F b) { return a.v >= b.v; }
inline bool operator==(F a, F b) { return a.v == b.v; }
inline bool operator!=(F a, F b) { return a.v != b.v; }
inline F absf(F a) { return F(std::bit_cast<float>(std::bit_cast<u32>(a.v) & 0x7FFFFFFFu)); }  // abs.s
inline F fl(Runtime &rt, u32 at) { return F(float_at(rt, at)); }
inline void pf(Runtime &rt, u32 at, F value) { put_float(rt, at, value.v); }
inline F pm(F a, F b) { return a * b; }
inline F ps(F a, F b) { return a - b; }
inline F pd(F a, F b) { return a / b; }
inline F pa(F a, F b) { return a + b; }

// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<F> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const F argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument.v;
    }
    const F *f = float_arguments.begin();
    switch (float_arguments.size()) {
    case 0: return call_keep(rt, ctx, address, arguments, {});
    case 1: return call_keep(rt, ctx, address, arguments, {f[0].v});
    case 2: return call_keep(rt, ctx, address, arguments, {f[0].v, f[1].v});
    case 3: return call_keep(rt, ctx, address, arguments, {f[0].v, f[1].v, f[2].v});
    default: return call_keep(rt, ctx, address, arguments, {f[0].v, f[1].v, f[2].v, f[3].v});
    }
}
inline F call_f(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                std::initializer_list<F> float_arguments) {
    return F(call_setf(rt, ctx, address, arguments, float_arguments).f0);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline s32 sext8(u32 value) { return static_cast<std::int8_t>(value); }
inline s32 sext16(u32 value) { return static_cast<std::int16_t>(value); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The shared state block at 0x08CDE230 (this function reads +0x1C0, +0x1C5 and +0x1CE).
inline constexpr u32 kState = 0x08CDE230u;
// The parameter blocks the record's kind selects, in .rodata; their offsets are the original's own (`lwc1 0xAC(s0)`).
inline constexpr u32 kParamsA = 0x08CF323Cu;
inline constexpr u32 kParamsB = 0x08CF312Cu;
inline constexpr u32 kParamsC = 0x08CF301Cu;
// Table of the rate/limit values func_0893ECA4 selects between.
inline constexpr u32 kTableA = 0x08CF2FECu;
inline constexpr u32 kTableB = 0x08CDE10Cu;  // the disasm tool shows 0x08CEE10C (a [LO] annotation 0x10000 too high); the original loads 0x08CDE10C
// Constant floats in .rodata/.data the original loads.
inline constexpr u32 kTwoPointSeven = 0x08CF3018u;
inline constexpr u32 kLimitA = 0x08CF3010u;
inline constexpr u32 kLimitB = 0x08CF3014u;
inline constexpr u32 kK3 = 0x08CF300Cu;
inline constexpr u32 kK4 = 0x08CF3004u;
inline constexpr u32 kK5 = 0x08CF3008u;
inline constexpr u32 kBlend = 0x08CDE108u;

constexpr F kTwoPointSevenValue = std::bit_cast<float>(0x4031C71Du);   // 2.7777778
constexpr F kFivePointFiveValue = std::bit_cast<float>(0x40B1C71Du);   // 5.5555556
constexpr F kNegativeTwo = std::bit_cast<float>(0xC0000000u);          // -2.0
constexpr F kEighthThousandth = std::bit_cast<float>(0x39000000u);     // 1/8192
constexpr F kTwelfthThousandth = std::bit_cast<float>(0x39800000u);    // 1/4096

} // namespace

} // namespace big_08952B68
} // namespace gt::game


