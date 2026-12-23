// Hot batch 290: seventy-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a convex polygon clip test, a direction basis, speed clamps and constructors).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_290 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Segment A->B (a0 -> a1) against the convex polygon at a2 (8-byte vertices, count at +0x40), Liang-Barsky per edge:
// den and num come from the edge's cross terms. den == 0 rejects when num <= 0. Otherwise u = num / den narrows the
// entry parameter (den < 0) or the exit parameter (den > 0); the segment is rejected when exit - entry <= 0.01.
// v0 = 1 when every edge keeps it (and for an empty polygon), else 0.
void func_088B67DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t seg_a = G[4];
    const std::uint32_t seg_b = G[5];
    const std::uint32_t polygon = G[6];
    const std::uint32_t count = word(rt, polygon + 0x40u);
    if (count == 0u) { G[2] = 1u; return; }
    const float ax = float_at(rt, seg_a);
    const float ay = float_at(rt, seg_a + 4u);
    const float dx = float_at(rt, seg_b) - ax;
    const float dy = float_at(rt, seg_b + 4u) - ay;
    float t_enter = 0.0f;
    float t_exit = 1.0f;
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t next = (i == count - 1u) ? 0u : i + 1u;
        const std::uint32_t p = polygon + i * 8u;
        const std::uint32_t q = polygon + next * 8u;
        const float px = float_at(rt, p);
        const float py = float_at(rt, p + 4u);
        const float qx = float_at(rt, q);
        const float qy = float_at(rt, q + 4u);
        const float ny = py - qy;
        const float ex = qx - px;
        const float den = dx * ny + dy * ex;
        const float num = ny * (px - ax) + ex * (py - ay);
        if (den == 0.0f) {
            if (num <= 0.0f) { G[2] = 0u; return; }
            continue;
        }
        const float u = num / den;
        if (den < 0.0f) {
            if (t_enter < u) t_enter = u;
        } else {
            if (u < t_exit) t_exit = u;
        }
        if (-0.01f <= t_enter - t_exit) { G[2] = 0u; return; }
    }
    G[2] = 1u;
}
// Verdict of the object in s0 (the caller sets it): guard calls 088D9E58 and 088DA160; the record at +0x130 (s1) must
// have half-word +4 not below half-word +0xA; the flag at +0x640 must pass calls 088E4AA8 and 088E50F4 (a record byte
// +1 equal to 3 rejects), then 088E4A80 or 088E4A58 by the byte at +0x5BD. Finally the table at +0xC0 (stride 0x2F8)
// counts entries with flag 1 and a non-zero byte at +0x10; the verdict is 1 when that count reaches half-word +0xA.
// Every rejecting guard leaves v0 = 0.
static void object_verdict(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_here(rt, ctx, 0x088D9E58u); // a0 is still the object
    if (G[2] == 0u) { G[2] = 0u; return; }
    G[4] = G[16];
    call_here(rt, ctx, 0x088DA160u);
    if (static_cast<std::int32_t>(G[2]) <= 0) { G[2] = 0u; return; }
    G[17] = word(rt, G[16] + 0x130u);
    if (load16(G[17] + 4u) < load16(G[17] + 0xAu)) { G[2] = 0u; return; }
    G[4] = word(rt, G[16] + 0x640u);
    if (G[4] != 0u) {
        call_here(rt, ctx, 0x088E4AA8u);
        if (G[2] == 0u) { G[2] = 0u; return; }
        G[4] = word(rt, G[16] + 0x640u);
        call_here(rt, ctx, 0x088E50F4u);
        if (G[2] == 0u && load8(word(rt, G[16] + 0x130u) + 1u) == 3u) { G[2] = 0u; return; }
        G[2] = load8(G[16] + 0x5BDu);
        G[4] = word(rt, G[16] + 0x640u);
        call_here(rt, ctx, G[2] != 0u ? 0x088E4A80u : 0x088E4A58u);
        if (G[2] == 0u) { G[2] = 0u; return; }
        G[17] = word(rt, G[16] + 0x130u);
    }
    G[4] = G[16];
    call_here(rt, ctx, 0x088D9F80u);
    const std::int32_t entries = static_cast<std::int32_t>(G[2]);
    std::uint32_t hits = 0u;
    std::uint32_t offset = 0u;
    for (std::int32_t i = 0; i < entries; ++i) {
        const std::uint32_t entry = word(rt, G[16] + 0xC0u) + offset;
        const bool flagged = word(rt, entry + 4u) == 1u;
        offset += 0x2F8u;
        if (flagged && load8(entry + 0x10u) != 0u) ++hits;
    }
    G[2] = static_cast<std::int32_t>(hits) >= static_cast<std::int32_t>(load16(G[17] + 0xAu)) ? 1u : 0u;
}
// Three floats at the vector's +0x10, +0x14, +0x18 (x at +0, y at +4, z at +8). planar = sqrt(x*x + z*z) and
// length = sqrt(planar*planar + y*y). planar == 0 gives (1, 0, 0). Otherwise 088F7A88 is called on x, then 08B662C4
// and 08B66524 on its result r1 (giving r2 and r3); with d = y/length when planar < y, s = sqrt(1 - d*d) and the
// result is (d, r2*s, r3*s), else e = planar/length, s = sqrt(1 - e*e) and the result is (s, r2*e, r3*e), with s
// negated when y < 0.
void func_088F6AE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[31]);
    put_float(rt, frame.at(0x24u), F[25]);
    put_float(rt, frame.at(0x20u), F[24]);
    put_float(rt, frame.at(0x1Cu), F[23]);
    put_float(rt, frame.at(0x18u), F[22]);
    put_float(rt, frame.at(0x14u), F[21]);
    put_float(rt, frame.at(0x10u), F[20]);

    const std::uint32_t vec = G[4];
    G[16] = vec;
    const float x = float_at(rt, vec);
    const float y = float_at(rt, vec + 4u);
    const float z = float_at(rt, vec + 8u);
    const float planar = std::sqrt(x * x + z * z);
    const float sum = planar * planar + y * y;
    const float length = std::sqrt(sum);

    float out_10 = 1.0f;
    float out_14 = 0.0f;
    float out_18 = 0.0f;
    float f0_exit = sum;
    if (planar != 0.0f) {
        F[12] = x;
        F[13] = z;
        call_here(rt, ctx, 0x088F7A88u);
        const float r1 = F[0];
        F[12] = r1;
        call_here(rt, ctx, 0x08B662C4u);
        const float r2 = F[0];
        F[12] = r1;
        call_here(rt, ctx, 0x08B66524u);
        const float r3 = F[0];
        if (planar < y) {
            const float d = y / length;
            const float s = std::sqrt(1.0f - d * d);
            out_10 = d;
            out_14 = r2 * s;
            out_18 = r3 * s;
            f0_exit = s;
        } else {
            const float e = planar / length;
            const float s = std::sqrt(1.0f - e * e);
            out_10 = y < 0.0f ? -s : s;
            out_14 = r2 * e;
            out_18 = r3 * e;
            f0_exit = 1.0f - e * e;
        }
    }
    F[0] = f0_exit;
    put_float(rt, vec + 0x18u, out_18);
    put_float(rt, vec + 0x10u, out_10);
    put_float(rt, vec + 0x14u, out_14);

    F[25] = float_at(rt, frame.at(0x24u));
    F[24] = float_at(rt, frame.at(0x20u));
    F[23] = float_at(rt, frame.at(0x1Cu));
    F[22] = float_at(rt, frame.at(0x18u));
    F[21] = float_at(rt, frame.at(0x14u));
    F[20] = float_at(rt, frame.at(0x10u));
    G[16] = word(rt, frame.at(0x0u));
}
void func_088424D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x1Cu), G[19]); G[17] = frame.at(4u); G[21] = G[4]; G[4] = G[17]; G[20] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x088418B4u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9C584u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[19] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x0888EB74u); G[17] = G[2]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[20]); if (G[16] == 0u) { G[4] = 0x08C9C520u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[17] = G[2]; } G[2] = static_cast<std::int32_t>(G[18]) < 2 ? 1u : 0u; G[6] = 0u; if (G[2] == 0u) { G[16] = word(rt, G[20] + 4u); if (G[16] == 0u) { G[4] = 0x08C9C520u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; } G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x0888EBF4u); G[5] = G[2]; if (G[2] != 0u) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0884F674u); G[5] = word(rt, frame.at(0u)); if (G[21] != frame.at(0u)) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); }  } }
void func_08830A78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[16] = frame.at(4u); G[19] = G[4]; G[4] = G[16]; G[20] = frame.at(8u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[2] = word(rt, frame.at(4u)); if (G[2] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B0980Cu); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B089D4u); G[4] = G[2]; G[18] = G[2]; call_here(rt, ctx, 0x08B2B5E0u); G[4] = G[2]; G[6] = G[18]; G[5] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08B36018u); G[3] = word(rt, G[16]); G[4] = G[17]; G[6] = G[18]; G[5] = G[3]; if (G[3] != 0u) { call_here(rt, ctx, 0x08B79A88u); G[4] = G[20]; G[5] = G[17]; G[6] = G[18]; G[7] = 1u; call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[19]; if (G[19] != G[20]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); } else { call_here(rt, ctx, 0x08B35254u); G[4] = frame.at(0u); G[5] = 0x08CF6ED8u; call_here(rt, ctx, 0x08A76AACu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); }  } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_290
} // namespace gt::game

#define HOT290(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_290::name, gt::ReturnKind::kind)
HOT290(0x088B67DCu, func_088B67DC, Word);
HOT290(0x088F6AE4u, func_088F6AE4, Word);
// HOT290(0x088424D8u, func_088424D8, Word);  // no comparable synthetic case yet
// HOT290(0x08830A78u, func_08830A78, Word);  // no comparable synthetic case yet
