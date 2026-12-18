// 0x08B6E920 (f12 = x): the shape of fdlibm's expm1f (e^x - 1). Repaired draft of the 2026-12-16 fuzz run:
// trunc.w.s saturates (fpu_float_to_word_ct<1>), every product goes through psp_mul. Constants are floats in .rodata
// (0x08CB6568..0x08CB65B8). The result is f0 (= f12). Verified by the synthetic gate (float cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_08B6E920 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }
u32 float_word(float value) { return std::bit_cast<u32>(value); }

// 0x08B6E920 (f12 = x): the shape of fdlibm's expm1f. The constants are floats in .rodata (0x08CB6568..0x08CB65B8). The result is f0 (= f12).
// The tail (label 0x08B6E9FC) takes the reduced argument `hi` (f12), its correction `lo` (f7) and the exponent `k` (a0).
void func_08B6E920(Runtime &rt, AllegrexContext &ctx) {
    float x = ctx.fpr[12];
    const u32 raw = std::bit_cast<u32>(x);
    const u32 magnitude = raw & 0x7FFFFFFFu;
    const u32 sign = raw & 0x80000000u;
    float lo = ctx.fpr[7];
    s32 k = 0;
    auto finish = [&](float result) {
        ctx.fpr[12] = result;
        ctx.fpr[0] = result;
    };
    // 0 = reduce by ln2 (label 0x08B6E974), 1 = k and hi/lo are set (label 0x08B6E9FC), 2 = k == 0 (label 0x08B6E9F4)
    int stage;
    if (magnitude <= 0x4195B843u) {
        if (magnitude > 0x3EB17218u) {
            if (magnitude > 0x3F851591u) {
                stage = 0;
            } else if (sign != 0u) {
                float t = x + float_at(rt, 0x08CB6574u);
                x = t - float_at(rt, 0x08CB657Cu);
                lo = (t - x) - float_at(rt, 0x08CB657Cu);
                k = -1;
                stage = 1;
            } else {
                float t = x - float_at(rt, 0x08CB6574u);
                x = t - float_at(rt, 0x08CB6578u);
                lo = (t - x) - float_at(rt, 0x08CB6578u);
                k = 1;
                stage = 1;
            }
        } else if (magnitude > 0x32FFFFFFu) {
            stage = 2;
        } else {
            const float t = x + float_at(rt, 0x08CB6590u);
            finish(x - (t - t));
            return;
        }
    } else {
        if (magnitude > 0x7F800000u) {
            finish(x + x);
            return;
        }
        if (magnitude == 0x7F800000u) {
            finish(sign == 0u ? x : float_at(rt, 0x08CB6568u));
            return;
        }
        if (sign != 0u) {
            if (x + float_at(rt, 0x08CB6570u) < 0.0f) {
                finish(float_at(rt, 0x08CB6568u));
                return;
            }
            stage = 0;
        } else if (magnitude > 0x42B17217u) {
            finish(float_at(rt, 0x08CB656Cu));
            return;
        } else {
            stage = 0;
        }
    }
    if (stage == 0) {
        float scaled = psp_mul(x, float_at(rt, 0x08CB6580u));
        const float half = sign == 0u ? float_at(rt, 0x08CB6584u) : float_at(rt, 0x08CB6588u);
        scaled = half + scaled;
        k = static_cast<s32>(ctx.fpu_float_to_word_ct<1u>(scaled));  // trunc.w.s saturates
        const float kf = static_cast<float>(k);
        const float hi_term = psp_mul(kf, float_at(rt, 0x08CB658Cu));
        const float lo_term = psp_mul(kf, float_at(rt, 0x08CB6578u));
        const float t = x + hi_term;
        x = t - lo_term;
        lo = (t - x) - lo_term;
        stage = 1;
    }
    const float half = float_at(rt, 0x08CB6584u);
    const float one = float_at(rt, 0x08CB65A8u);
    const float hfx = psp_mul(x, half);
    const float hxs = psp_mul(x, hfx);
    float r1 = psp_mul(hxs, float_at(rt, 0x08CB6594u)) + float_at(rt, 0x08CB6598u);
    r1 = psp_mul(hxs, r1) - float_at(rt, 0x08CB659Cu);
    r1 = psp_mul(hxs, r1) + float_at(rt, 0x08CB65A0u);
    r1 = psp_mul(hxs, r1) - float_at(rt, 0x08CB65A4u);
    r1 = psp_mul(hxs, r1) + one;
    const float t3 = float_at(rt, 0x08CB65ACu) - psp_mul(hfx, r1);
    const float denom = float_at(rt, 0x08CB65B0u) - psp_mul(x, t3);
    const float e = psp_mul(hxs, (r1 - t3) / denom);
    if (k == 0) {
        finish(x - (psp_mul(x, e) - hxs));
        return;
    }
    float corrected = psp_mul(x, e - lo) - lo;
    const float shifted = corrected - hxs;
    if (k == -1) {
        finish(psp_mul(x - shifted, half) - half);
        return;
    }
    if (k == 1) {
        if (x < float_at(rt, 0x08CB65B4u)) {
            finish(psp_mul(shifted - (x + half), float_at(rt, 0x08CB65B8u)));
        } else {
            const float twice = (x - shifted) + (x - shifted);
            finish(twice + one);
        }
        return;
    }
    const u32 exponent = static_cast<u32>(k) << 23;
    if (static_cast<u32>(k) + 1u >= 0x3Au) {
        const float y = one - (shifted - x);
        finish(bits_float(float_word(y) + exponent) - one);
    } else if (k < 0x17) {
        const s32 shifted_bits = static_cast<s32>(0x01000000) >> (static_cast<u32>(k) & 31u);
        const float y = bits_float(0x3F800000u - static_cast<u32>(shifted_bits)) - (shifted - x);
        finish(bits_float(float_word(y) + exponent));
    } else {
        const float scale = bits_float(static_cast<u32>(0x7F - k) << 23);
        const float y = (x - (shifted + scale)) + one;
        finish(bits_float(float_word(y) + exponent));
    }
}

} // namespace
} // namespace big_08B6E920
} // namespace gt::game

GT_DECOMP(0x08B6E920u, gt::game::big_08B6E920::func_08B6E920, gt::ReturnKind::Float);
