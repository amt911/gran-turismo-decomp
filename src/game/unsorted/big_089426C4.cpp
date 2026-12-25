// New batch main 365: func_089426C4 (6716 bytes, 1679 instructions), written by hand from
// `tools/disasm` as structured C. Verified by synthetic cases (config/synth_shapes.txt shape for a1): see the commit message.
//
// func_089426C4(state = a0, record = a1, a2, a3, t0, speeds = t1, mode = t2): copies one car's
// parameter record into its state object and derives what the simulation reads from it. a2 and t0
// are never read (dead parameters: its two callers pass 0/0x7F and a byte/0x7F); t1 is a table the
// speed loop reads (float at +0x29C, and float at +0x14C of the copy at +4) and t2 goes on to
// func_0894CA04 (a2) and func_0894BF60 (a1). The state fields the original reads before writing them
// (+0x3A0/+0x3A4, +0x414/+0x418, +0x318..+0x328, +0x2F0.., +0x23C, +0x270..) belong to the object's
// earlier update; the frame words at +0x50 and +0x54 are the original's own scratch. v0 = 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089426C4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The game-mode block whose bytes pick several of the record's interpretations (0x08CDE508).
constexpr u32 kMode = 0x08CDE508u;
// The two-entry tables read by the speed loop.
constexpr u32 kSpeedA = 0x08CDE050u;
constexpr u32 kSpeedB = 0x08CDE04Cu;

u32 byte(Runtime &rt, u32 at) { return rt.memory().load8(at); }
s32 sbyte(Runtime &rt, u32 at) { return static_cast<std::int8_t>(rt.memory().load8(at)); }
u32 half(Runtime &rt, u32 at) { return rt.memory().load16(at); }
s32 shalf(Runtime &rt, u32 at) { return static_cast<std::int16_t>(rt.memory().load16(at)); }
void put_byte(Runtime &rt, u32 at, u32 value) { rt.memory().store8(at, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 at, u32 value) { rt.memory().store16(at, static_cast<std::uint16_t>(value)); }
// A float constant by the bits the original's `lui`/`ori` pair loads, so the value is the asm's.
constexpr float f32(u32 bits) { return std::bit_cast<float>(bits); }

// FPU values with the asm's operand order (fs first): a NaN operand comes back quieted, fs's first, as the host's
// addss/subss/mulss/divss do in the recompiled original; a plain `a + b` may be compiled with the operands swapped.
// Written in C so the file builds on every target.
struct Fp {
    float v;
    Fp() = default;
    constexpr Fp(float x) : v(x) {}
    explicit operator float() const { return v; }
};
inline bool nan_operand(Fp a, Fp b, float &out) {
    if (std::isnan(a.v)) { out = std::bit_cast<float>(std::bit_cast<u32>(a.v) | 0x00400000u); return true; }
    if (std::isnan(b.v)) { out = std::bit_cast<float>(std::bit_cast<u32>(b.v) | 0x00400000u); return true; }
    return false;
}
inline Fp operator+(Fp a, Fp b) { float r; return nan_operand(a, b, r) ? Fp(r) : Fp(a.v + b.v); }
inline Fp operator-(Fp a, Fp b) { float r; return nan_operand(a, b, r) ? Fp(r) : Fp(a.v - b.v); }
inline Fp operator/(Fp a, Fp b) { float r; return nan_operand(a, b, r) ? Fp(r) : Fp(a.v / b.v); }
inline Fp operator-(Fp a) { return Fp(std::bit_cast<float>(std::bit_cast<u32>(a.v) ^ 0x80000000u)); }  // neg.s
inline Fp pm(Fp a, Fp b) {
    if ((std::isinf(a.v) && b.v == 0.0f) || (std::isinf(b.v) && a.v == 0.0f)) return Fp(std::bit_cast<float>(0x7FC00000u));
    float r;
    return nan_operand(a, b, r) ? Fp(r) : Fp(a.v * b.v);
}
inline bool operator<(Fp a, Fp b) { return a.v < b.v; }
inline bool operator>(Fp a, Fp b) { return a.v > b.v; }
inline bool operator<=(Fp a, Fp b) { return a.v <= b.v; }
inline bool operator>=(Fp a, Fp b) { return a.v >= b.v; }
inline Fp fl(Runtime &rt, u32 at) { return Fp(float_at(rt, at)); }
inline void pf(Runtime &rt, u32 at, Fp value) { put_float(rt, at, value.v); }

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<Fp> floats = {}) {
    const Fp *f = floats.begin();
    GuestResult result{};
    switch (floats.size()) {
    case 0: result = call_guest(rt, ctx, target, arguments, {}); break;
    case 1: result = call_guest(rt, ctx, target, arguments, {f[0].v}); break;
    case 2: result = call_guest(rt, ctx, target, arguments, {f[0].v, f[1].v}); break;
    default: result = call_guest(rt, ctx, target, arguments, {f[0].v, f[1].v, f[2].v}); break;
    }
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace big_089426C4
} // namespace gt::game

