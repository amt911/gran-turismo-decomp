// New batch main 1604 (drafted from the asm of each address, structured C; unverified until the PR verdict).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1604_s1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// v0 / v1 of a guest call (the pair a callee returns).
struct Pair {
    u32 first;
    u32 second;
};

Pair pcall(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    if (floats.size() != 0u) ctx.fpr[12] = *floats.begin();  // f12 stays set for the next calls
    return Pair{result.v0, result.v1};
}

void store_pair(Runtime &rt, u32 at, Pair pair) {
    put(rt, at, pair.first);
    put(rt, at + 4u, pair.second);
}

// The quaternion product block: out = A * B, with A = word(pointer) and B = word(pointer + 4) (both vec4s,
// x y z w at +0 +4 +8 +C). Written term by term in the asm's order, so every rounding matches.
// FPU ops with the asm's operand order (fs first): on x86 two NaN inputs give the first operand's payload, and a plain
// `a + b` may be compiled with the operands swapped.
inline float fadd_o(float a, float b) { asm("addss %1, %0" : "+x"(a) : "x"(b)); return a; }
inline float fsub_o(float a, float b) { asm("subss %1, %0" : "+x"(a) : "x"(b)); return a; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    asm("mulss %1, %0" : "+x"(a) : "x"(b)); return a;
}

void quat_block(Runtime &rt, AllegrexContext &ctx, u32 out, u32 pointer) {
    const u32 a = word(rt, pointer);
    const u32 b = word(rt, pointer + 4u);
    const float a0 = float_at(rt, a), a1 = float_at(rt, a + 4u), a2 = float_at(rt, a + 8u), a3 = float_at(rt, a + 0xCu);
    const float b0 = float_at(rt, b), b1 = float_at(rt, b + 4u), b2 = float_at(rt, b + 8u), b3 = float_at(rt, b + 0xCu);
    // Four chains, each summed in the asm's order: x -> +0, p1 -> +4, p0 -> +8, w -> +0xC (asm stores at 0x170/0x174/0x178/0x17C).
    float x = fmul_o(a1, b2);
    float w = fmul_o(a3, b3);
    float p1 = fmul_o(a2, b0);
    float p0 = fmul_o(a0, b1);
    x = fsub_o(x, fmul_o(a2, b1));
    x = fadd_o(x, fmul_o(a0, b3));
    x = fadd_o(x, fmul_o(a3, b0));
    w = fsub_o(w, fmul_o(a0, b0));
    w = fsub_o(w, fmul_o(a1, b1));
    w = fsub_o(w, fmul_o(a2, b2));
    p1 = fsub_o(p1, fmul_o(a0, b2));
    p1 = fadd_o(p1, fmul_o(a1, b3));
    p1 = fadd_o(p1, fmul_o(a3, b1));
    p0 = fsub_o(p0, fmul_o(a1, b0));
    p0 = fadd_o(p0, fmul_o(a2, b3));
    p0 = fadd_o(p0, fmul_o(a3, b2));
    put_float(rt, out, x);
    put_float(rt, out + 4u, p1);
    put_float(rt, out + 8u, p0);
    put_float(rt, out + 0xCu, w);
    ctx.fpr[12] = b2;  // the asm's last f12 / f13 loads
    ctx.fpr[13] = fmul_o(a3, b2);  // mul.s f13, f13, f12
    ctx.fpr[14] = fmul_o(a2, b1);  // f14 = a2 * b1
    ctx.fpr[15] = fmul_o(a0, b0);  // f15 = a0 * b0
}

} // namespace

void run_body(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 out_quaternion, u32 out_position,
              float angle) {
    const auto slot = [&frame](u32 offset) { return frame.at(offset); };
    // Each pair result is stored at its slot and spilled at 0x200 / 0x204.
    const auto spair = [&](u32 at, Pair pair) {
        store_pair(rt, at, pair);
        put(rt, slot(0x200u), pair.first);
        put(rt, slot(0x204u), pair.second);
    };
    const float half = psp_mul(angle, 0.5f);                                    // f21 = f23 * f20 (0.5)
    const float sixth = psp_mul(angle, std::bit_cast<float>(0x3E2AAAABu));     // f12 = angle * (1/6)

    // Position: vec3 = (a0 + 0x20) + angle * (a0 + 0x38) through the 08C46718 / 08BAE2FC pair.
    const Pair scaled = pcall(rt, ctx, 0x08C45E40u, {self + 0x38u}, {angle});
    spair(slot(0xD0u), scaled);
    const Pair offset = pcall(rt, ctx, 0x08C45FCCu, {self + 0x20u, slot(0xD0u)});
    spair(slot(0xD8u), offset);
    pcall(rt, ctx, 0x08C46718u, {slot(0x170u), offset.second, word(rt, offset.second + 4u)});
    pcall(rt, ctx, 0x08BAE2FCu, {out_position, word(rt, slot(0xD8u)), slot(0x170u)});

    // E0 = {self[0x50], self[0x54], self[0x58], 0}: the vec4 the stages scale.
    put_float(rt, slot(0xE0u), float_at(rt, self + 0x50u));
    put_float(rt, slot(0xE4u), float_at(rt, self + 0x54u));
    put_float(rt, slot(0xE8u), float_at(rt, self + 0x58u));
    put_float(rt, slot(0xECu), 0.0f);

    // One stage after the other: `out` is the product, `dst` the scaled sum, `r`/`s` the pairs of the scale and the
    // object offset, `d6`/`d7` the two product buffers in the asm's order, `norm` the normalised quaternion of the stage.
    const auto stage_tail = [&](u32 self_arg, u32 out, u32 q_slot, u32 dst, float scale, u32 r_slot, u32 s_slot,
                                u32 d6, u32 d7, u32 norm, u32 m_slot, u32 t_slot) {
        pcall(rt, ctx, 0x08C466E0u, {slot(dst), slot(q_slot), slot(out)});
        const Pair r = pcall(rt, ctx, 0x08C45EF0u, {slot(dst)}, {scale});
        spair(slot(r_slot), r);
        const Pair s = pcall(rt, ctx, 0x08C45FF8u, {self_arg, slot(r_slot)});
        spair(slot(s_slot), s);
        const Pair t = pcall(rt, ctx, 0x08C45DD8u, {slot(s_slot)});
        put(rt, slot(t_slot), t.first);
        const u32 x = word(rt, t.first + 4u);
        pcall(rt, ctx, 0x08C466E0u, {slot(d6), x, word(rt, x + 4u)});
        pcall(rt, ctx, 0x08C4669Cu, {slot(d7), word(rt, t.first), slot(d6)});
        pcall(rt, ctx, 0x08C4677Cu, {slot(norm), slot(d7)});
        pcall(rt, ctx, 0x08AFE3F8u, {self_arg, slot(0x1D0u), slot(norm)});
        const Pair m = pcall(rt, ctx, 0x08C45E2Cu, {slot(0x1D0u), self_arg + 0x44u});
        spair(slot(m_slot), m);
        pcall(rt, ctx, 0x08C468E4u, {slot(0x170u), m.first, m.second});
        put_float(rt, slot(0xE0u), float_at(rt, slot(0x170u)));
        put_float(rt, slot(0xE4u), float_at(rt, slot(0x174u)));
        put_float(rt, slot(0xE8u), float_at(rt, slot(0x178u)));
    };

    // Stage 1: the object's own quaternion (the vec4 E0 against self).
    const Pair p1 = pcall(rt, ctx, 0x08BAC248u, {slot(0xE0u), self});
    spair(slot(0xC0u), p1);
    const Pair q1 = pcall(rt, ctx, 0x08C45FE0u, {slot(0xC0u)}, {0.5f});
    spair(slot(0xC8u), q1);
    quat_block(rt, ctx, slot(0x170u), q1.second);
    stage_tail(self, 0x170u, 0xC8u, 0xF0u, half, 0xB0u, 0xB8u, 0x160u, 0x170u, 0x100u, 0xA8u, 0xCu);

    // Stage 2: from the normalised quaternion of stage 1.
    const Pair p2 = pcall(rt, ctx, 0x08BAC248u, {slot(0xE0u), slot(0x100u)});
    spair(slot(0x98u), p2);
    const Pair q2 = pcall(rt, ctx, 0x08C45FE0u, {slot(0x98u)}, {0.5f});
    spair(slot(0xA0u), q2);
    quat_block(rt, ctx, slot(0x160u), q2.second);
    stage_tail(self, 0x160u, 0xA0u, 0x110u, half, 0x88u, 0x90u, 0x170u, 0x160u, 0x120u, 0x80u, 0x8u);

    // Stage 3: the full angle.
    const Pair p3 = pcall(rt, ctx, 0x08BAC248u, {slot(0xE0u), slot(0x120u)});
    spair(slot(0x70u), p3);
    const Pair q3 = pcall(rt, ctx, 0x08C45FE0u, {slot(0x70u)}, {0.5f});
    spair(slot(0x78u), q3);
    quat_block(rt, ctx, slot(0x170u), q3.second);
    stage_tail(self, 0x170u, 0x78u, 0x130u, angle, 0x60u, 0x68u, 0x160u, 0x170u, 0x140u, 0x58u, 0x4u);

    // Stage 4: only the slope.
    const Pair p4 = pcall(rt, ctx, 0x08BAC248u, {slot(0xE0u), slot(0x140u)});
    spair(slot(0x48u), p4);
    const Pair q4 = pcall(rt, ctx, 0x08C45FE0u, {slot(0x48u)}, {0.5f});
    spair(slot(0x50u), q4);
    quat_block(rt, ctx, slot(0x160u), q4.second);
    pcall(rt, ctx, 0x08C466E0u, {slot(0x150u), slot(0x50u), slot(0x160u)});

    // Weighted sum k1 + 2 k2 + 2 k3 + k4, scaled by angle / 6, added to the object's quaternion, normalised into a1.
    const Pair two2 = pcall(rt, ctx, 0x08C45EF0u, {slot(0x110u)}, {2.0f});
    spair(slot(0x18u), two2);
    const Pair k1 = pcall(rt, ctx, 0x08C45FF8u, {slot(0xF0u), slot(0x18u)});
    spair(slot(0x20u), k1);
    const Pair two3 = pcall(rt, ctx, 0x08C45EF0u, {slot(0x130u)}, {2.0f});
    spair(slot(0x10u), two3);
    const Pair sum = pcall(rt, ctx, 0x08C4600Cu, {slot(0x20u), slot(0x10u)});
    spair(slot(0x28u), sum);
    const Pair k4 = pcall(rt, ctx, 0x08C45EDCu, {slot(0x28u), slot(0x150u)});
    spair(slot(0x30u), k4);
    const Pair weighted = pcall(rt, ctx, 0x08C45DE0u, {slot(0x30u)}, {sixth});
    spair(slot(0x38u), weighted);
    const Pair base = pcall(rt, ctx, 0x08C45EC8u, {self, slot(0x38u)});
    spair(slot(0x40u), base);
    const u32 r0 = pcall(rt, ctx, 0x08C45DF8u, {slot(0x40u)}).first;
    put(rt, slot(0u), r0);

    // Walk the result pointers to the vec4s and normalise into the caller's quaternion.
    const u32 s5 = word(rt, r0 + 4u);
    const u32 s3 = word(rt, s5 + 4u);
    const u32 s1 = word(rt, s3);
    const u32 s0 = word(rt, s1);
    const u32 x0 = word(rt, s0 + 4u);
    pcall(rt, ctx, 0x08C466E0u, {slot(0x1C0u), x0, word(rt, x0 + 4u)});
    pcall(rt, ctx, 0x08C4669Cu, {slot(0x1A0u), word(rt, s0), slot(0x1C0u)});
    const u32 x1 = word(rt, s1 + 4u);
    pcall(rt, ctx, 0x08C466E0u, {slot(0x1B0u), x1, word(rt, x1 + 4u)});
    pcall(rt, ctx, 0x08C4669Cu, {slot(0x190u), slot(0x1A0u), slot(0x1B0u)});
    pcall(rt, ctx, 0x08C4669Cu, {slot(0x180u), slot(0x190u), word(rt, s3 + 4u)});
    pcall(rt, ctx, 0x08C466E0u, {slot(0x170u), s5, slot(0x180u)});
    pcall(rt, ctx, 0x08C4669Cu, {slot(0x160u), word(rt, r0), slot(0x170u)});
    pcall(rt, ctx, 0x08C4677Cu, {out_quaternion, slot(0x160u)});
}

// 0x08AFED50 (a0 = object, a1 = quaternion out, a2 = position out, f12 = angle). Early exit when the float at +0x60 of
// the object's +0xD8 member is zero (v0 = that member, f0 = the float). Otherwise: the position out gets the first callee
// pair applied to the object's +0x20/+0x38 vectors; then four quaternion stages (Runge-Kutta style, weights 1, 2, 2, 1)
// each normalise a quaternion from the previous one, the last sum is scaled by angle / 6 and normalised into a1.
// v0 on the exit is the v0 of the last guest call.
void func_08AFED50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out_quaternion = ctx.gpr[5];
    const u32 out_position = ctx.gpr[6];
    const float angle = ctx.fpr[12];
    GuestFrame frame(ctx, 0x260u);
    const auto slot = [&frame](u32 offset) { return frame.at(offset); };
    // Prologue saves (the caller's callee-saved registers), then a1 spilled at 0x210.
    put(rt, slot(0x240u), ctx.gpr[30]);
    put(rt, slot(0x220u), ctx.gpr[16]);
    put_float(rt, slot(0x25Cu), ctx.fpr[23]);
    put_float(rt, slot(0x258u), ctx.fpr[22]);
    put(rt, slot(0x244u), ctx.gpr[31]);
    put(rt, slot(0x23Cu), ctx.gpr[23]);
    put(rt, slot(0x238u), ctx.gpr[22]);
    put(rt, slot(0x234u), ctx.gpr[21]);
    put(rt, slot(0x230u), ctx.gpr[20]);
    put(rt, slot(0x22Cu), ctx.gpr[19]);
    put(rt, slot(0x228u), ctx.gpr[18]);
    put(rt, slot(0x224u), ctx.gpr[17]);
    put_float(rt, slot(0x254u), ctx.fpr[21]);
    put_float(rt, slot(0x250u), ctx.fpr[20]);
    const u32 member = word(rt, self + 0xD8u);
    put(rt, slot(0x210u), out_quaternion);
    ctx.gpr[2] = member;
    const float probe = float_at(rt, member + 0x60u);
    ctx.fpr[0] = probe;
    if (probe != 0.0f) {
    run_body(rt, ctx, frame, self, out_quaternion, out_position, angle);
    }
    // Epilogue: reload the saved registers from the frame.
    ctx.gpr[31] = word(rt, slot(0x244u));
    ctx.gpr[30] = word(rt, slot(0x240u));
    ctx.gpr[23] = word(rt, slot(0x23Cu));
    ctx.gpr[22] = word(rt, slot(0x238u));
    ctx.gpr[21] = word(rt, slot(0x234u));
    ctx.gpr[20] = word(rt, slot(0x230u));
    ctx.gpr[19] = word(rt, slot(0x22Cu));
    ctx.gpr[18] = word(rt, slot(0x228u));
    ctx.gpr[17] = word(rt, slot(0x224u));
    ctx.gpr[16] = word(rt, slot(0x220u));
    ctx.fpr[23] = float_at(rt, slot(0x25Cu));
    ctx.fpr[22] = float_at(rt, slot(0x258u));
    ctx.fpr[21] = float_at(rt, slot(0x254u));
    ctx.fpr[20] = float_at(rt, slot(0x250u));
}

} // namespace new_batch_main_1604_s1
} // namespace gt::game

#define NEW1604(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1604_s1::name, gt::ReturnKind::kind)
NEW1604(0x08AFED50u, func_08AFED50, Word);
