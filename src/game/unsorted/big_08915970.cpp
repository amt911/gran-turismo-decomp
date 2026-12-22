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

// 0x08915970 (a0, a1 = kind, a2, a3 = float out, t0 = float out).
void func_08915970(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 out_a = ctx.gpr[7];
    const u32 out_b = ctx.gpr[8];
    u32 tail = 0u;
    u32 object = 0u;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x30u);
        call(rt, ctx, 0x08955300u, {first, third, third, out_a, out_b});
        object = ctx.gpr[2];
        ctx.fpr[0] = 1.0f;
        put(rt, out_a, 0u);
        put_float(rt, out_b, 1.0f);
        const u32 entry = 0x08CDD93Cu + (kind << 2);
        const u32 type = rt.memory().load8(object + 0xE9u);
        const u32 allowed = word(rt, entry);
        const u32 bit = 1u << (type & 31u);
        ctx.gpr[3] = entry;
        ctx.gpr[2] = bit & allowed;
        if ((bit & allowed) == 0u) return;
        if (kind == 1u) {
            ctx.gpr[2] = 4u;
            tail = 0x0893B160u;
        } else if (kind == 4u || kind == 6u || kind == 7u) {
            ctx.gpr[2] = kind == 4u ? 6u : 7u;
            tail = 0x0893BCDCu;
        } else {
            const u32 enabled = rt.memory().load8(object + 0x10Cu);
            ctx.gpr[2] = enabled;
            if (enabled == 0u) {
                put(rt, out_a, 0u);
                put_float(rt, out_b, 1.0f);
                return;
            }
            u32 table_index = 0u;
            ctx.gpr[2] = type < 0x17u ? 1u : 0u;
            if (type < 0x17u) {
                ctx.gpr[3] = bit;
                if ((bit & 0x00200C02u) != 0u) {
                    ctx.gpr[2] = bit & 0x00200C02u;
                    put(rt, out_a, 0u);
                    put_float(rt, out_b, 1.0f);
                    return;
                }
                if ((bit & 0x00500040u) != 0u) table_index = 2u;
                else if ((bit & 0x603Cu) != 0u) table_index = 1u;
            }
            ctx.gpr[2] = table_index << 2;
            ctx.gpr[3] = table_index << 7;
            const u32 offset = (table_index << 2) + (table_index << 7);
            u32 base = 0x08CF1E40u;
            // a1 = the type byte and a2 = 1 still hold their values at the first float call.
            float f0 = call(rt, ctx, 0x089467ACu, {offset + 0x20u + base, type, 1u}, {float_at(rt, object + 0x104u)});
            float f20 = f0;
            const float second_input = float_at(rt, object + 0x100u);
            f0 = call(rt, ctx, 0x089467ACu, {offset + 0x60u + base + 0xCu}, {second_input});
            f0 = fmul_o(f0, f0);
            f20 = fmul_o(f20, f20);
            ctx.fpr[0] = f0;
            float f2 = call(rt, ctx, 0x08B49D7Cu, {}, {fadd_o(f0, f20)});
            u32 row = offset + base;
            ctx.gpr[2] = row;
            float f1 = float_at(rt, object + 0x4Cu);
            f0 = float_at(rt, row + 0x7Cu);
            f1 = fsub_o(f1, f0);
            if (0.0f < f1) {
                f0 = float_at(rt, row + 0x80u);
                f0 = fmul_o(f1, f0);
                f2 = fadd_o(f2, f0);
            }
            if (f2 == 0.0f) {
                put_float(rt, out_a, f2);
            } else {
                f0 = float_at(rt, row + 0x78u);
                f2 = fadd_o(f2, f0);
                put_float(rt, out_a, f2);
            }
            ctx.fpr[0] = f0;
            base = 0x08CF1C30u;
            const float third_input = float_at(rt, object + 0x104u);
            row = offset + base;
            f0 = call(rt, ctx, 0x089467ACu, {offset + 0x20u + base}, {third_input});
            f20 = f0;
            const float fourth_input = float_at(rt, object + 0x100u);
            const u32 second_row = offset + 0x60u + base;
            f0 = call(rt, ctx, 0x089467ACu, {second_row + 0xCu}, {fourth_input});
            f0 = fmul_o(f0, f0);
            f20 = fmul_o(f20, f20);
            float f21 = float_at(rt, row + 0x78u);
            ctx.fpr[0] = f0;
            f0 = call(rt, ctx, 0x08B49D7Cu, {}, {fadd_o(f0, f20)});
            f2 = float_at(rt, object + 0x4Cu);
            f1 = float_at(rt, row + 0x7Cu);
            f2 = fsub_o(f2, f1);
            f21 = fadd_o(f21, f0);
            if (0.0f < f2) {
                f0 = float_at(rt, row + 0x80u);
                f0 = fmul_o(f2, f0);
                f21 = fadd_o(f21, f0);
                ctx.fpr[0] = f0;
            }
            put_float(rt, out_b, f21);
            return;
        }
    }
    if (tail == 0x0893B160u) tail_call(ctx, 0x0893B160u, {first, third, out_a, out_b});
    else tail_call(ctx, 0x0893BCDCu, {object, out_a, out_b});
}

} // namespace
} // namespace big_08915970
} // namespace gt::game

GT_DECOMP(0x08915970u, gt::game::big_08915970::func_08915970, gt::ReturnKind::Word);
