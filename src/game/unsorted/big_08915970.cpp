// 0x08915970: decompiled by hand from tools.disasm, repaired against the asm (see the function comment).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08915970 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A `jal`: afterwards v0 / v1 / f0 are the callee's.
float call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// s0..s6 and f20..f22 of the caller, put back on scope exit.
class Saved {
public:
    explicit Saved(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 7u; ++i) s_[i] = ctx.gpr[16u + i];
        for (unsigned i = 0u; i < 3u; ++i) f_[i] = ctx.fpr[20u + i];
    }
    ~Saved() {
        for (unsigned i = 0u; i < 7u; ++i) ctx_.gpr[16u + i] = s_[i];
        for (unsigned i = 0u; i < 3u; ++i) ctx_.fpr[20u + i] = f_[i];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 s_[7];
    float f_[3];
};

// FPU ops with the asm's operand order (fs first): a NaN operand comes back quieted, fs's first, as in the host's
// addss/subss/mulss. Written in C so the file builds on every target.
inline bool fpu_nan_operand(float a, float b, float &out) {
    // Two NaNs: a signalling first operand yields to a quiet second one, as in the SSE rule.
    if (std::isnan(a) && std::isnan(b) && (std::bit_cast<std::uint32_t>(a) & 0x00400000u) == 0u &&
        (std::bit_cast<std::uint32_t>(b) & 0x00400000u) != 0u) {
        out = b;
        return true;
    }
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fadd_o(float a, float b) { float r; return fpu_nan_operand(a, b, r) ? r : a + b; }
inline float fsub_o(float a, float b) { float r; return fpu_nan_operand(a, b, r) ? r : a - b; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand(a, b, r) ? r : a * b;
}

} // namespace
} // namespace big_08915970
} // namespace gt::game

