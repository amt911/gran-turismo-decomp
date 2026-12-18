// 0x08AFBFEC (a0 = a vertex array of 12-byte xyz triples, a1..t1 = five vertex indices): a point-in-cone test. It builds
// the four edge vectors from the vertex at a1 to the vertices at a2, a3, t0 and t1 in the frame (sp + 0, + 0xC, + 0x18,
// + 0x24) and folds them with 0x08AFBF8C (the triple product (a x b) . c) three times: (e1 x e2) . e4, (e2 x e3) . e4 and
// (e3 x e1) . e4. The static block at 0x08D47308 (guard byte, taken with 0x08B6441C / 0x08B64494) caches the tolerance
// -0.0001 * sqrt(sum of the squares) at 0x08D47310, set on the first call. v0 is 1 when the three values all lie on one
// side of the tolerance band (all <= -tolerance or all >= tolerance), else 0.
// FPU ops keep the asm's operand order (fs first): a NaN operand comes back quieted, fs's first, as the host's
// add/mul do in the recompiled original.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AFBFEC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

inline bool fpu_nan_operand(float a, float b, float &out) {
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fadd_o(float a, float b) { float r; return fpu_nan_operand(a, b, r) ? r : a + b; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand(a, b, r) ? r : a * b;
}

constexpr u32 kGuard = 0x08D47308u;
constexpr u32 kTolerance = 0x08D47310u;

float triple_product(Runtime &rt, AllegrexContext &ctx, u32 a, u32 b, u32 c) {
    return call_guest(rt, ctx, 0x08AFBF8Cu, {a, b, c}, {}).f0;
}

void func_08AFBFEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 base = ctx.gpr[4];
    const u32 origin = base + ctx.gpr[5] * 12u;
    const float x0 = float_at(rt, origin);
    const float y0 = float_at(rt, origin + 4u);
    const float z0 = float_at(rt, origin + 8u);
    const u32 index_register[4] = {6u, 7u, 8u, 9u};
    for (u32 edge = 0; edge < 4u; ++edge) {
        const u32 vertex = base + ctx.gpr[index_register[edge]] * 12u;
        const u32 slot = frame.at(edge * 0xCu);
        put_float(rt, slot, float_at(rt, vertex) - x0);
        put_float(rt, slot + 4u, float_at(rt, vertex + 4u) - y0);
        put_float(rt, slot + 8u, float_at(rt, vertex + 8u) - z0);
    }
    const u32 e1 = frame.at(0x00u);
    const u32 e2 = frame.at(0x0Cu);
    const u32 e3 = frame.at(0x18u);
    const u32 e4 = frame.at(0x24u);
    const float f20 = triple_product(rt, ctx, e1, e2, e4);
    const float f21 = triple_product(rt, ctx, e2, e3, e4);
    const float f22 = triple_product(rt, ctx, e3, e1, e4);
    if (rt.memory().load8(kGuard) == 0u && call_guest(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
        const float magnitude = std::sqrt(fadd_o(fadd_o(fmul_o(f20, f20), fmul_o(f21, f21)), fmul_o(f22, f22)));
        put_float(rt, kTolerance, fmul_o(magnitude, std::bit_cast<float>(0xB8D1B717u)));
        call_guest(rt, ctx, 0x08B64494u, {kGuard});
    }
    const float limit = float_at(rt, kTolerance);
    const float negative = -limit;
    u32 inside;
    if (!(negative < f20) && !(negative < f21) && f22 <= negative) inside = 1u;
    else if (f20 < limit) inside = 0u;
    else if (f21 < limit) inside = 0u;
    else inside = limit <= f22 ? 1u : 0u;
    ctx.gpr[2] = inside;
}

} // namespace
} // namespace big_08AFBFEC
} // namespace gt::game

GT_DECOMP(0x08AFBFECu, gt::game::big_08AFBFEC::func_08AFBFEC, gt::ReturnKind::Word);
