// Hot batch 98: 35 functions written, 33 registered. Two pools: the 11 first-read reached functions of the 121-300 instruction bands left by batches 93-97 (the b93p / b95p probes and a new 231-300 probe, `b98p`: the draft's func_089C5FE0 ... func_089F7F64 and a family of three vector-resize functions, func_08BED9A0 / func_08C0D538 / func_08C11D08) and the reached functions of 22-120 instructions nobody had registered (a new probe, `b98s`, of all 7,866 unregistered functions of 20-120 instructions found 43 the routes call; the float-only ones among them were written, the VFPU ones and the ones that reach `sce*` imports were left). (main includes batch 97, 6,494 functions.)
//
// Left (read, not written): copy-on-write string code (func_089A50A0, func_089E1C90, func_089C06C0, func_08A43398, func_08BC17C8, func_08998838), the vector fill-insert / atomic-pointer code (func_08BA996C, func_0890673C, func_08BDFB84), 64-bit and soft-float wrappers (func_08B6728C, func_08B66E88, func_08C3EEE0 an introsort), the VFPU functions of the graphics library, the ones that reach sce* imports (func_08ACB3B4, the func_08B8443C family) and the long state machines (func_089525EC, func_0895D7CC, func_08C160CC).
//
// Not registered (2, each has a commented HOT98 line): func_0888E81C (reached once per run, 0 or 1 compared case, none changed memory) and func_0893B824 (two calls on the routes, compared 0 in every run).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f19): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value; `call_setf` also passes the float registers. A callee that reads a float argument register (func_08949B04 reads f12) must be given it: `tools.arg_reads` checks only the integer ones (FINDINGS). The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs; $f20-$f27 are locals. The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the constants a test leaves in v0; the dead stack is not reproduced, the frames that callees read are.
// Branches the compared cases do not take are listed in each function's comment; they were read against the asm by hand and by three independent read-only reviews (which found func_08AE78E8's n[0x40] store, func_088DFB68's read order before a slot call and func_08881A68's table read order).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <vector>

namespace gt::game {
namespace hot_batch_98 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (call_indirect's rule).
inline std::uint32_t call_set_v0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = address;
    return call_set(rt, ctx, address, arguments);
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]).
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }
// The HI of the MIPS signed `div` (what `mfhi` reads): the remainder; a zero divisor leaves the dividend (the recompiler's rule), INT_MIN / -1 leaves 0.
inline std::uint32_t mips_hi(std::uint32_t dividend, std::uint32_t divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<std::uint32_t>(signed_of(dividend) % signed_of(divisor));
}
// A guest call with integer and float argument registers set like the original sets them before the jal (a0-a3, t0-t3 and f12-f15): v0 / v1 / f0 of the callee stay in the context.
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


// func_08AE3DB4(self, a1 = default): evaluates a value node. t = self->fn_2C(self) (a function pointer at self + 0x2C); kind = t & 0xF0, arg = t & 0xF. kind >= 0xA0: v0 = a1. Otherwise self->fn_34(self) is called (result unused) and
// 0x00: func_08AE3D30(self, arg); 0x10: its negation; 0x30: func_08ADEACC(func_08AE3D30(self, arg)); 0x40: func_08AE3CD8(self, func_08AE3D30(self, arg)); 0x20: three nested evaluations (lo, hi, step) and a pick lo + rnd % (...) (func_08AD9E2C is the random generator);
// 0x50: n = func_08AE3D30(self, arg) values (n <= 0: a1) with n weights |value| (all weights 0: every weight 1), a weighted pick by rnd % total; any other kind: 0 (and when the bit-0 debug flag at 0x08CDFB3C is set, func_08AD83B8 reports it).
void func_08AE3DB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x40u);
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t deflt = ctx.gpr[5];
    (void)call_keep(rt, ctx, word(rt, self + 0x2Cu), {self});
    const std::uint32_t t = ctx.gpr[2];
    const std::uint32_t kind = t & 0xF0u;
    const std::uint32_t arg = t & 0xFu;
    if (signed_of(kind) >= 0xA0) {
        ctx.gpr[2] = deflt;
        return;
    }
    (void)call_set(rt, ctx, word(rt, self + 0x34u), {self});
    std::uint32_t result = 0u;
    switch (kind) {
    case 0x00u:
    case 0x10u:
        result = call_set(rt, ctx, 0x08AE3D30u, {self, arg});
        if (kind == 0x10u) result = 0u - result;
        break;
    case 0x30u:
        (void)call_set(rt, ctx, 0x08AE3D30u, {self, arg});
        result = call_set(rt, ctx, 0x08ADEACCu, {ctx.gpr[2]});
        break;
    case 0x40u: {
        const std::uint32_t value = call_set(rt, ctx, 0x08AE3D30u, {self, arg});
        result = call_set(rt, ctx, 0x08AE3CD8u, {self, value});
        break;
    }
    case 0x50u: {
        const std::uint32_t n = call_set(rt, ctx, 0x08AE3D30u, {self, arg});
        if (signed_of(n) <= 0) {
            ctx.gpr[2] = deflt;
            return;
        }
        std::vector<std::uint32_t> values(n);
        std::vector<std::uint32_t> weights(n);
        std::uint32_t total = 0u;
        for (std::uint32_t i = 0u; i < n; ++i) {
            values[i] = call_set(rt, ctx, 0x08AE3DB4u, {self, 0u});
            const std::uint32_t v = call_set(rt, ctx, 0x08AE3DB4u, {self, 0u});
            const std::uint32_t negated = 0u - v;
            weights[i] = signed_of(v) > signed_of(negated) ? v : negated;
            total += weights[i];
        }
        if (signed_of(total) <= 0) {
            for (std::uint32_t i = 0u; i < n; ++i) weights[i] = 1u;
            total = n;
        }
        const std::uint32_t r = call_set(rt, ctx, 0x08AD9E2Cu, {});
        const std::uint32_t pick = mips_hi(r, total);
        std::uint32_t base = 0u;
        for (std::uint32_t i = 0u; i < n; ++i) {
            const std::uint32_t weight = weights[i];
            if (signed_of(weight) > 0) {
                if (!(signed_of(pick) < signed_of(base))) {
                    if (signed_of(pick) < signed_of(base + weight)) {
                        ctx.gpr[2] = values[i];
                        return;
                    }
                }
                base += weight;
            }
        }
        break;
    }
    case 0x20u: {
        std::uint32_t lo = call_set(rt, ctx, 0x08AE3DB4u, {self, 0u});
        std::uint32_t hi = call_set(rt, ctx, 0x08AE3DB4u, {self, 0u});
        const std::uint32_t step = call_set(rt, ctx, 0x08AE3DB4u, {self, 0u});
        if (signed_of(hi) < signed_of(lo)) std::swap(lo, hi);
        result = lo;
        if (lo == hi) break;
        const std::uint32_t r = call_set(rt, ctx, 0x08AD9E2Cu, {});
        if (signed_of(step) < 2) {
            result = lo + mips_hi(r, hi - lo + 1u);
        } else {
            const std::uint32_t slots = static_cast<std::uint32_t>(signed_of(hi - lo) / signed_of(step)) + 1u;
            result = lo + mips_hi(r, slots) * step;
        }
        break;
    }
    default:
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            (void)call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x45Du, 0x08C91520u, t});
        }
        break;
    }
    ctx.gpr[2] = result;
}

// The low word of a MIPS `mult` shifted right 12 arithmetically (`mflo; sra 12`): fixed-point 20.12 scaling of two signed values.
inline std::uint32_t mul_sra12(std::uint32_t a, std::uint32_t b) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(a * b) >> 12); }

// func_08AE78E8(self = a0, p = a1): p = {+4 key, +8 list, +0xC id, +0x10 level, +0x14 scale}. func_08AE753C(self, p[4]); func_08ADC1CC(list) == 0 returns 0. func_08ADBF4C(list, id, sp) returns the first record r and writes the record count to sp[0]; the records are walked by r += r[8].
// A record matches when (int8)r[0x18] <= level <= (int8)r[0x19]; for each match a node n = func_08AE7618(self, p[4], list, a3, r[0xC], r[0xD], r[0xE], r[0xF]) (a3 = (r[0] & 4) ? r[0x1C] - 1000 : r[0x34]) is made (null: stop), the first node is remembered in fp, n's (int8)n[0x36] halfwords at n[0x38..] are passed to func_08AEF874(h, 7, r[0x28], r[0x2C]), and n[0x40..0x53] are filled from r: bit 0 of r[0] copies the scaled r[0x20] (n[0x40] = scale * r[0x20] >> 12, n[0x42] = r[0x22], n[0x44], n[0x46]) else n[0x40] = scale (the low halfword; the beqz delay slot leaves it in v0) and n[0x48] / n[0x4A] are scaled by r[0x20] / r[0x22]; bit 2 copies r[0x30..0x33] to n[0x50..0x53] directly, else n[0x4C] is scaled by r[0x1E] (and by func_08AD986C(level * 128 - r[0x1C] * 128 + (int8)r[0x1D]) unless bit 1); n[0x24] = r.
// At the end (or when a node could not be made) the chain from fp is searched for a negative halfword (func_08AE75C0(self, fp)); func_08ADC230(list) is the last call and its v0 the result.
// Branches the compared cases do not take (checked against the asm by hand): see the PR.
void func_08AE78E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t p = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t key = word(rt, p + 4u);
    const std::uint32_t list = word(rt, p + 8u);
    const std::uint32_t scale = word(rt, p + 0x14u);
    const std::uint32_t id = word(rt, p + 0xCu);
    const std::uint32_t level = word(rt, p + 0x10u);
    (void)call_set(rt, ctx, 0x08AE753Cu, {self, key, 0u});
    if (call_set(rt, ctx, 0x08ADC1CCu, {list}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    std::uint32_t r = call_set(rt, ctx, 0x08ADBF4Cu, {list, id, frame.at(0u)});
    std::uint32_t fp = 0u;
    const auto finish = [&]() { (void)call_set(rt, ctx, 0x08ADC230u, {list}); };
    // 0x7A34: the remembered node's chain has a negative halfword, or a node could not be made.
    const auto report = [&]() {
        if (fp != 0u) (void)call_set(rt, ctx, 0x08AE75C0u, {self, fp});
        finish();
    };
    if (r != 0u && signed_of(word(rt, frame.at(0u))) > 0) {
        const std::uint32_t scaled_level = level << 7u;
        std::uint32_t index = 0u;
        for (;;) {
            const std::uint32_t count = word(rt, frame.at(0u));
            const bool below = signed_of(level) < signed_of(sext8(byte_u(rt, r + 0x18u)));
            const bool above = !below && signed_of(sext8(byte_u(rt, r + 0x19u))) < signed_of(level);
            if (!below && !above) {
                const std::uint32_t bits = word(rt, r);
                const std::uint32_t flag4 = bits & 4u;
                const std::uint32_t a3 = flag4 != 0u ? byte_u(rt, r + 0x1Cu) - 0x3E8u : word(rt, r + 0x34u);
                const std::uint32_t node = call_set(rt, ctx, 0x08AE7618u,
                                                    {self, key, list, a3, sext8(byte_u(rt, r + 0xCu)), byte_u(rt, r + 0xDu), sext8(byte_u(rt, r + 0xEu)),
                                                     sext8(byte_u(rt, r + 0xFu))});
                if (node == 0u) {
                    report();
                    return;
                }
                if (fp == 0u) fp = node;
                const std::uint32_t entries = sext8(byte_u(rt, node + 0x36u));
                if (signed_of(entries) > 0) {
                    std::uint32_t at = node + 0x38u;
                    std::uint32_t i = 0u;
                    do {
                        (void)call_set(rt, ctx, 0x08AEF874u, {sext16(half_u(rt, at)), 7u, word(rt, r + 0x28u), word(rt, r + 0x2Cu)});
                        ++i;
                        at += 2u;
                    } while (signed_of(i) < signed_of(sext8(byte_u(rt, node + 0x36u))));
                }
                if ((bits & 1u) != 0u) {
                    put16(rt, node + 0x40u, mul_sra12(scale, sext16(half_u(rt, r + 0x20u))));
                    put16(rt, node + 0x42u, half_u(rt, r + 0x22u));
                } else {
                    const std::uint32_t y = sext16(half_u(rt, node + 0x4Au));
                    put16(rt, node + 0x40u, scale);  // v0 = the scale: the delay slot of the beqz loads it on both paths
                    put16(rt, node + 0x48u, mul_sra12(sext16(half_u(rt, node + 0x48u)), sext16(half_u(rt, r + 0x20u))));
                    put16(rt, node + 0x4Au, mul_sra12(y, sext16(half_u(rt, r + 0x22u))));
                }
                put16(rt, node + 0x44u, half_u(rt, r + 0x24u));
                put16(rt, node + 0x46u, half_u(rt, r + 0x26u));
                std::uint32_t b50;
                if (flag4 != 0u) {
                    b50 = byte_u(rt, r + 0x30u);
                } else {
                    std::uint32_t s0 = mul_sra12(sext16(half_u(rt, node + 0x4Cu)), sext16(half_u(rt, r + 0x1Eu)));
                    if ((bits & 2u) == 0u) {
                        const std::uint32_t arg = scaled_level - (byte_u(rt, r + 0x1Cu) << 7u) + sext8(byte_u(rt, r + 0x1Du));
                        const std::uint32_t factor = call_set(rt, ctx, 0x08AD986Cu, {arg});
                        s0 = mul_sra12(s0, factor);
                    }
                    put16(rt, node + 0x4Cu, s0);
                    b50 = byte_u(rt, r + 0x30u);
                }
                put8(rt, node + 0x50u, b50);
                put8(rt, node + 0x51u, byte_u(rt, r + 0x31u));
                put8(rt, node + 0x52u, byte_u(rt, r + 0x32u));
                put(rt, node + 0x24u, r);
                put8(rt, node + 0x53u, byte_u(rt, r + 0x33u));
                (void)count;
            }
            const std::uint32_t step = word(rt, r + 8u);
            ++index;
            const bool more = signed_of(index) < signed_of(word(rt, frame.at(0u)));
            r += step;
            if (!more) break;
        }
    }
    if (fp != 0u) {
        std::uint32_t chain = fp;
        for (;;) {
            const std::uint32_t entries = sext8(byte_u(rt, chain + 0x36u));
            if (signed_of(entries) > 0) {
                std::uint32_t at = chain + 0x38u;
                std::uint32_t i = 0u;
                for (;;) {
                    const std::uint32_t h = sext16(half_u(rt, at));
                    ++i;
                    if (signed_of(h) < 0) {
                        report();
                        return;
                    }
                    at += 2u;
                    if (!(signed_of(i) < signed_of(entries))) break;
                }
            }
            const std::uint32_t parent = word(rt, chain + 4u);
            chain = signed_of(word(rt, parent + 8u)) < 0 ? 0u : parent;
            if (chain == 0u) break;
        }
    }
    finish();
}

// func_0880E6EC(self; f12 = x, f13 = a, f14 = b): positions the five cells of a window w = self[0x24] (nothing when null; v0 is the caller's then). When func_089DDC94(w) is not 0xA the window is prepared: w[0xE8] = 6, func_089DCCD0(w, 0xA), func_089DE054(w, 0xA), func_089DE1BC(w, 0xA), then for k = 0, 2, 4, 6, 8 func_089DAEA0(w, k; 2.0f / 17.0f, 0, 21.0f / 22.0f, 25.0f), func_089DB078(w, k; 0, 0, 1.0f, 1.0f) and func_089DB204(w, k + 1, self[0x23C] + 0xA0 / 0xA0 / 0x40 / 0x40 / 0x80).
// Then with x' = 1.0f - x: func_089DAF14(w, 0 / 4; 2.0f, 0 / x' * 25.0f, 21.0f, x' * 25.0f / 25.0f) and func_089DB0EC(w, 0 / 4; ...), and with p = (a < b) ? 1.0f - b : 1.0f - a, q = 1.0f - b (b' = the new b) the cells 2, 6, 8 the same way; the last func_089DB0EC(w, 8; 0, b', 1.0f, 1.0f) is a tail call.
void func_0880E6EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x30u);
    const std::uint32_t self = ctx.gpr[4];
    float f20 = ctx.fpr[12];
    const float f26 = ctx.fpr[13];
    float f25 = ctx.fpr[14];
    const std::uint32_t w = word(rt, self + 0x24u);
    if (w == 0u) return;
    if (call_set(rt, ctx, 0x089DDC94u, {w}) != 0xAu) {
        put(rt, w + 0xE8u, 6u);
        (void)call_set(rt, ctx, 0x089DCCD0u, {w, 0xAu});
        (void)call_set(rt, ctx, 0x089DE054u, {w, 0xAu});
        (void)call_set(rt, ctx, 0x089DE1BCu, {w, 0xAu});
        for (std::uint32_t k = 0u; k != 10u; k += 2u) {
            const bool narrow = k == 0u || k == 4u;
            (void)call_setf(rt, ctx, 0x089DAEA0u, {w, k}, {narrow ? 2.0f : 17.0f, 0.0f, narrow ? 21.0f : 22.0f, 25.0f});
            (void)call_setf(rt, ctx, 0x089DB078u, {w, k}, {0.0f, 0.0f, 1.0f, 1.0f});
            (void)call_set(rt, ctx, 0x089DB204u, {w, k + 1u, word(rt, self + 0x23Cu) + (k < 4u ? 0xA0u : (k < 8u ? 0x40u : 0x80u))});
        }
    }
    const float f24 = 1.0f;
    f20 = f24 - f20;
    const float f23 = 25.0f;
    const float f21 = psp_mul(f20, f23);
    const float f22 = 0.0f;
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 0u}, {2.0f, 0.0f, 21.0f, f21});
    (void)call_setf(rt, ctx, 0x089DB0ECu, {w, 0u}, {f22, f22, f24, f20});
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 4u}, {2.0f, f21 + f22, 21.0f, f23});
    (void)call_setf(rt, ctx, 0x089DB0ECu, {w, 4u}, {f22, f20, f24, f24});
    float f24b = f24;
    if (f26 < f25) {
        f25 = f24 - f25;
        f24b = f25;
    } else {
        f25 = f24 - f25;
        f24b = f24 - f26;
    }
    float p = psp_mul(f24b, f23);
    const float z = 0.0f;
    float q = psp_mul(f25, f23);
    p = p + z;
    q = q + z;
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 2u}, {17.0f, z, 39.0f, p});
    (void)call_setf(rt, ctx, 0x089DB0ECu, {w, 2u}, {z, z, 1.0f, f24b});
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 6u}, {17.0f, p, 39.0f, q});
    (void)call_setf(rt, ctx, 0x089DB0ECu, {w, 6u}, {z, f24b, 1.0f, f25});
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 8u}, {17.0f, q, 39.0f, f23});
    ctx.fpr[12] = z;
    ctx.fpr[13] = f25;
    ctx.fpr[14] = 1.0f;
    ctx.fpr[15] = 1.0f;
    tail_call(ctx, 0x089DB0ECu, {w, 8u});
}

// func_0880EB34(self; f12 = x, f13 = y, f14 = d): positions the five cells of a window w = self[0x38] (nothing when null; v0 is the caller's then). f25 = x / d, f27 = y / d. When func_089DDC94(w) is not 0xA the window is prepared: w[0xE8] = 6, func_089DE054(w, 0xA), func_089DE1BC(w, 0xA), func_089DCCD0(w, 0xA), w[0x140] |= 0x60, then for k = 0, 2, 4, 6, 8 func_089DAEA0(w, k; the row of the first table below), func_089DB078(w, k; the second table) and func_089DB204(w, k + 1, self[0x23C] + 0xA0 / 0x40 / 0x80 / 0x40 / 0x80).
// Then with m = (y / d < x / d) ? y / d : x / d the cells 0 .. 6 get func_089DAF14 / func_089DB0EC pairs built from x / d * 80, m * 80, m * 2.5, x / d * 2.5, y / d * 80 and 1.0f / 2.5f / 8.0f / 3.0f / 81.0f / 82.0f; the last func_089DB0EC(w, 6; y / d * 2.5, 0, 2.5, 1.0) is a tail call.
void func_0880EB34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x30u);
    const std::uint32_t self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    const float y = ctx.fpr[13];
    const float d = ctx.fpr[14];
    const std::uint32_t w = word(rt, self + 0x38u);
    if (w == 0u) return;
    const float f27 = y / d;
    float f25 = x / d;
    if (call_set(rt, ctx, 0x089DDC94u, {w}) != 0xAu) {
        put(rt, w + 0xE8u, 6u);
        (void)call_set(rt, ctx, 0x089DE054u, {w, 0xAu});
        (void)call_set(rt, ctx, 0x089DE1BCu, {w, 0xAu});
        (void)call_set(rt, ctx, 0x089DCCD0u, {w, 0xAu});
        put(rt, w + 0x140u, word(rt, w + 0x140u) | 0x60u);
        struct Cell {
            std::uint32_t k;
            std::array<float, 4> first;
            std::array<float, 4> second;
            std::uint32_t offset;
        };
        static constexpr Cell kCells[5] = {
            {0u, {1.0f, 4.0f, 80.0f, 4.0f}, {0.0f, 0.0f, 2.5f, 1.0f}, 0xA0u},
            {2u, {1.0f, 4.0f, 0.0f, 4.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, 0x40u},
            {4u, {1.0f, 4.0f, 0.0f, 4.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, 0x80u},
            {6u, {2.0f, 2.0f, 80.0f, 1.0f}, {0.0f, 0.0f, 2.5f, 1.0f}, 0x40u},
            {8u, {1.0f, 9.0f, 80.0f, 1.0f}, {0.0f, 0.0f, 2.5f, 1.0f}, 0x80u},
        };
        for (const Cell &cell : kCells) {
            (void)call_setf(rt, ctx, 0x089DAEA0u, {w, cell.k}, {cell.first[0], cell.first[1], cell.first[2], cell.first[3]});
            (void)call_setf(rt, ctx, 0x089DB078u, {w, cell.k}, {cell.second[0], cell.second[1], cell.second[2], cell.second[3]});
            (void)call_set(rt, ctx, 0x089DB204u, {w, cell.k + 1u, word(rt, self + 0x23Cu) + cell.offset});
        }
    }
    const float f20a = f27 < f25 ? f27 : f25;
    const float f23 = 80.0f;
    float f21 = psp_mul(f25, f23);
    const float f22 = 1.0f;
    const float f24 = 2.5f;
    const float f26 = psp_mul(f20a, f24);
    f21 = f21 + f22;
    f25 = psp_mul(f25, f24);
    float f20 = psp_mul(f20a, f23);
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 0u}, {f21, 4.0f, 81.0f, 8.0f});
    f20 = f20 + f22;
    (void)call_setf(rt, ctx, 0x089DB0ECu, {w, 0u}, {f25, 0.0f, f24, f22});
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 2u}, {f20, 4.0f, f21, 8.0f});
    (void)call_setf(rt, ctx, 0x089DB0ECu, {w, 2u}, {f26, 0.0f, f25, f22});
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 4u}, {f22, 4.0f, f20, 8.0f});
    const float f23b = psp_mul(f27, f23);
    (void)call_setf(rt, ctx, 0x089DB0ECu, {w, 4u}, {0.0f, 0.0f, f26, f22});
    (void)call_setf(rt, ctx, 0x089DAF14u, {w, 6u}, {f23b + 2.0f, 2.0f, 82.0f, 3.0f});
    ctx.fpr[12] = psp_mul(f27, f24);
    ctx.fpr[13] = 0.0f;
    ctx.fpr[14] = f24;
    ctx.fpr[15] = f22;
    tail_call(ctx, 0x089DB0ECu, {w, 6u});
}

// ---- the "resize a vector, then hand each element to an object" family (func_08BED9A0, func_08C0D538, func_08C11D08): self[8] = n, self[0xC] = a vector of elements of 0x30 / 0x40 / 0x60 bytes ----
// The descriptor {vtable, string data pointer (the shared empty string's data 0x08D74FDC), -1, element pointer} at `desc`.
inline void descriptor_init(psprecomp::Runtime &rt, std::uint32_t desc, std::uint32_t vtable, std::uint32_t element) {
    put(rt, desc, vtable);
    put(rt, desc + 4u, 0x08D74FDCu);
    put(rt, desc + 8u, 0xFFFFFFFFu);
    put(rt, desc + 0xCu, element);
}
// The end of a descriptor: its vtable is reset to 0x08CCD990 and its string released: unless the representation (data - 0xC) is the shared empty one, func_08B60804(data - 4, -1) and, when that answers
// zero or less, func_08B8542C(rep, a1). v0 is the empty-case constant, or the last call's.
inline void descriptor_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t desc, std::uint32_t empty_v0, std::uint32_t frame_argument) {
    const std::uint32_t data = word(rt, desc + 4u);
    put(rt, desc, 0x08CCD990u);
    const std::uint32_t rep = data - 0xCu;
    if (rep == 0x08D74FD0u) {
        ctx.gpr[2] = empty_v0;
        return;
    }
    const std::uint32_t count = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(count) > 0) return;
    (void)call_set(rt, ctx, 0x08B8542Cu, {rep, frame_argument});
}
// The element count of a vector {begin, end}: (end - begin) >> shift (arithmetic) times 0xAAAAAAAB, the inverse of 3 (elements of 0x30 or 0x60 bytes), or just the shifted difference (0x40 bytes).
inline std::uint32_t element_count(std::uint32_t begin, std::uint32_t end, unsigned shift, bool times_inverse) {
    const std::uint32_t scaled = static_cast<std::uint32_t>(signed_of(end - begin) >> shift);
    return times_inverse ? scaled * 0xAAAAAAABu : scaled;
}

// The release of a counted block (the asm's ll / sc pairs, one thread: a plain load and store; v0 = 1 and a0 = the old count after each): the strong count at c[4] is decremented and, when it was 1, the virtual slot 8 of c runs; then the weak count at c[8] is decremented and, when that was 1, the slot 0xC.
inline void release_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t counted) {
    std::uint32_t old = word(rt, counted + 4u);
    put(rt, counted + 4u, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = old;
    if (old != 1u) return;
    (void)call_set(rt, ctx, slot_of(rt, counted, 8u), {counted});
    old = word(rt, counted + 8u);
    put(rt, counted + 8u, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = old;
    if (old != 1u) return;
    (void)call_set(rt, ctx, slot_of(rt, counted, 0xCu), {counted});
}

// @@END

}  // namespace
}  // namespace hot_batch_98
}  // namespace gt::game

#define HOT98(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_98::name, gt::ReturnKind::kind)
#define HOT98N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_98::name, gt::ReturnKind::kind)

// HOT98REGS
HOT98(0x08AE3DB4u, func_08AE3DB4, Word);
HOT98(0x08AE78E8u, func_08AE78E8, Word);
HOT98(0x0880E6ECu, func_0880E6EC, Word);
HOT98(0x0880EB34u, func_0880EB34, Word);
// HOT98(0x0888E81Cu, func_0888E81C, Word);  // HOT98: compared 0 or 1 case per run (hits=1), none changed memory
// HOT98(0x0893B824u, func_0893B824, Word);  // HOT98: compared 0 in every run (two calls on the routes)
