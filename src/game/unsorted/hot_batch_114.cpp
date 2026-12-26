// Hot batch 114: functions of 141-185 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_114 {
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
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// func_08B6DFD0(x = f12, y = f13, iy = a0): the libm float tangent kernel (fdlibm's __kernel_tan shape) over the
// coefficients at 0x08CB6520..0x08CB6564; returns in f0. |x| below 2^-28: x itself (iy = 1), 1 / |x| (x = 0 and
// iy = -1; func_08B663A4 is the fabs) or -1 / x. |x| above 0.6744: x = (pi/4 - x) + (pi/4lo - y) with y = 0 first (sign
// folded). The odd polynomial gives w = x + r; iy = 1 returns w, otherwise -1 / w with the low 12 bits of w and of the
// quotient cleared (the usual correction); for the large range the closed form sign x (iy - 2 (x - (w w / (w + iy) - r))).
void func_08B6DFD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    float x = ctx.fpr[12];
    float y = ctx.fpr[13];
    const std::uint32_t iy = ctx.gpr[4];
    const std::uint32_t hx = std::bit_cast<std::uint32_t>(x);
    const std::uint32_t ix = hx & 0x7FFFFFFFu;
    const auto constant = [&](std::uint32_t address) { return float_at(rt, address); };
    const auto finish = [&](float result) { ctx.fpr[0] = result; };
    if (signed_of(ix) <= 0x317FFFFF) {
        if (ctx.fpu_float_to_word(x, 1u) == 0u) {
            if ((ix | (iy + 1u)) == 0u) {
                const float magnitude = call_setf(rt, ctx, 0x08B663A4u, {}, {x}).f0;
                return finish(constant(0x08CB6520u) / magnitude);
            }
            if (iy == 1u) return finish(x);
            return finish(constant(0x08CB6524u) / ctx.fpr[12]);
        }
    } else if (signed_of(ix) > 0x3F2CA13F) {
        if (signed_of(hx) < 0) {
            x = -x;
            y = -y;
        }
        const float high = constant(0x08CB6528u) - x;
        const float low = constant(0x08CB652Cu) - y;
        y = 0.0f;
        x = high + low;
    }
    const float z = psp_mul(x, x);
    const float w = psp_mul(z, z);
    float odd = psp_mul(w, constant(0x08CB6548u));
    float even = psp_mul(w, constant(0x08CB6530u));
    odd = odd + constant(0x08CB654Cu);
    even = even + constant(0x08CB6534u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6550u);
    even = even + constant(0x08CB6538u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6554u);
    even = even + constant(0x08CB653Cu);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB6558u);
    even = even + constant(0x08CB6540u);
    odd = psp_mul(w, odd);
    const float xz = psp_mul(x, z);
    float tail = psp_mul(w, even);
    odd = odd + constant(0x08CB655Cu);
    tail = tail + constant(0x08CB6544u);
    odd = psp_mul(z, odd);
    tail = tail + odd;
    const float last = psp_mul(xz, constant(0x08CB6560u));
    float inner = psp_mul(xz, tail);
    inner = y + inner;
    float rest = psp_mul(z, inner);
    rest = y + rest;
    rest = rest + last;
    const float sum = x + rest;
    if (signed_of(ix) > 0x3F2CA13F) {
        const float step = static_cast<float>(signed_of(iy));
        const float sign = static_cast<float>(1 - ((signed_of(hx) >> 30) & 2));
        float quotient = psp_mul(sum, sum) / (sum + step);
        quotient = quotient - rest;
        quotient = x - quotient;
        quotient = psp_mul(quotient, constant(0x08CB6564u));
        const float inside = step + quotient;
        return finish(psp_mul(sign, inside));
    }
    if (iy == 1u) return finish(sum);
    float inverse = constant(0x08CB6524u) / sum;
    const float head = std::bit_cast<float>(std::bit_cast<std::uint32_t>(sum) & ~0xFFFu);
    float correction = head - x;
    correction = rest - correction;
    const float cut = std::bit_cast<float>(std::bit_cast<std::uint32_t>(inverse) & ~0xFFFu);
    float product = psp_mul(head, cut);
    const float scaled = psp_mul(correction, cut);
    product = product + constant(0x08CB6520u);
    product = product + scaled;
    inverse = psp_mul(inverse, product);
    finish(cut + inverse);
}

// func_08B65F0C(x = f12): the libm float arctangent (fdlibm's atanf shape), result in f0. ix = |x| bits: above 0x507FFFFF a
// NaN gives x + x, else +-(pi/2 hi + lo) (constants 0x08CB6264 / 0x08CB6268); below 2^-29 x itself (the 0x08CB626C "huge" test);
// from 0.4375 the argument is reduced by the id = 0..3 step (|x| from func_08B663A4 as the fabs): (2|x| - 1) / (2 + |x|),
// (|x| - 1) / (|x| + 1), (|x| - 1.5) / (1 + 1.5 |x|) or -1 / |x| (constants 0x08CB6270.. 0x08CB627C); then the polynomial
// of the 11 coefficients at 0x08CB6280..0x08CB62A8 in z = x x: without a reduction (id -1) x - x (s1 + s2), else
// atan_hi[id] - ((x (s1 + s2) - atan_lo[id]) - x) (tables 0x08C96034 / 0x08C96024), negated for a negative input.
void func_08B65F0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    float x = ctx.fpr[12];
    const std::uint32_t hx = std::bit_cast<std::uint32_t>(x);
    const std::uint32_t ix = hx & 0x7FFFFFFFu;
    const auto constant = [&](std::uint32_t address) { return float_at(rt, address); };
    const auto finish = [&](float result) { ctx.fpr[0] = result; };
    std::int32_t id;
    if (signed_of(ix) > 0x507FFFFF) {
        if (signed_of(ix) > 0x7F800000) return finish(x + x);
        if (signed_of(hx) <= 0) return finish((-constant(0x08CB6264u)) - constant(0x08CB6268u));
        return finish(constant(0x08CB6264u) + constant(0x08CB6268u));
    }
    if (signed_of(ix) > 0x3EDFFFFF) {
        const float magnitude = call_setf(rt, ctx, 0x08B663A4u, {}, {ctx.fpr[12]}).f0;
        if (signed_of(ix) > 0x3F97FFFF) {
            if (signed_of(ix) > 0x401BFFFF) {
                id = 3;
                x = constant(0x08CB627Cu) / magnitude;
            } else {
                id = 2;
                const float three_halves = constant(0x08CB6278u);
                const float scaled = psp_mul(magnitude, three_halves);
                const float numerator = magnitude - three_halves;
                x = numerator / (scaled + constant(0x08CB6270u));
            }
        } else if (signed_of(ix) > 0x3F2FFFFF) {
            id = 1;
            const float one = constant(0x08CB6270u);
            x = (magnitude - one) / (magnitude + one);
        } else {
            id = 0;
            const float doubled = magnitude + magnitude;
            const float numerator = doubled - constant(0x08CB6270u);
            x = numerator / (magnitude + constant(0x08CB6274u));
        }
    } else {
        id = -1;
        if (!(signed_of(ix) > 0x30FFFFFF)) {
            if (constant(0x08CB6270u) < x + constant(0x08CB626Cu)) return finish(x);
        }
    }
    const float z = psp_mul(x, x);
    const float w = psp_mul(z, z);
    float even = psp_mul(w, constant(0x08CB6280u));
    float odd = psp_mul(w, constant(0x08CB6298u));
    even = even + constant(0x08CB6284u);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB629Cu);
    even = even + constant(0x08CB6288u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A0u);
    even = even + constant(0x08CB628Cu);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A4u);
    even = even + constant(0x08CB6290u);
    odd = psp_mul(w, odd);
    even = psp_mul(w, even);
    odd = odd + constant(0x08CB62A8u);
    even = even + constant(0x08CB6294u);
    odd = psp_mul(w, odd);
    even = psp_mul(z, even);
    if (id < 0) {
        const float sum = even + odd;
        return finish(x - psp_mul(x, sum));
    }
    float rest = even + odd;
    rest = psp_mul(x, rest);
    rest = rest - float_at(rt, 0x08C96024u + static_cast<std::uint32_t>(id) * 4u);
    rest = rest - x;
    const float result = float_at(rt, 0x08C96034u + static_cast<std::uint32_t>(id) * 4u) - rest;
    finish(signed_of(hx) >= 0 ? result : -result);
}

} // namespace hot_batch_114
} // namespace gt::game

#define HOT114(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_114::name, gt::ReturnKind::kind)
// HOT114(0x088DC974u, func_088DC974, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT114(0x089C8C70u, func_089C8C70, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT114(0x08B0B8CCu, func_08B0B8CC, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT114(0x088D2098u, func_088D2098, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT114(0x08B6DFD0u, func_08B6DFD0, Float);
// HOT114(0x088638A8u, func_088638A8, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT114(0x08BBF0D0u, func_08BBF0D0, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
HOT114(0x08B65F0Cu, func_08B65F0C, Float);
// HOT114(0x08A20010u, func_08A20010, Word);  // batch 114: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
