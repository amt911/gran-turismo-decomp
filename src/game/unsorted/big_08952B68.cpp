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
  // abs.s
} // namespace

} // namespace big_08952B68
} // namespace gt::game

