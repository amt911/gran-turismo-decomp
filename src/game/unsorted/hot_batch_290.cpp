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
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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
// Counted object verdict: saves s0, s1 and ra in a 0x10 frame, runs object_verdict with s0 = the object, then restores
// s0 and s1 (as the emitter does; ra is not reloaded there either). v0 = the verdict.
void func_088DF3CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x8u), G[31]);
    put(rt, frame.at(0x4u), G[17]);
    G[16] = G[4];
    object_verdict(rt, ctx);
    G[16] = word(rt, frame.at(0x0u));
    G[17] = word(rt, frame.at(0x4u));
}
void func_088F6AE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x4u), G[31]); put_float(rt, frame.at(0x24u), F[25]); put_float(rt, frame.at(0x20u), F[24]); put_float(rt, frame.at(0x1Cu), F[23]); put_float(rt, frame.at(0x18u), F[22]); put_float(rt, frame.at(0x14u), F[21]); put_float(rt, frame.at(0x10u), F[20]); G[1] = 0x3F800000u; F[3] = 1.0f; G[16] = G[4]; F[23] = 0.0f; F[4] = F[23]; F[5] = F[23]; F[12] = float_at(rt, G[4]); F[13] = float_at(rt, G[4] + 8u); F[22] = float_at(rt, G[4] + 4u); F[0] = F[12] * F[12]; F[1] = F[13] * F[13]; F[2] = F[22] * F[22]; F[0] = F[0] + F[1]; F[21] = std::sqrt(F[0]); F[0] = F[21] * F[21]; const bool flat = F[21] == F[23]; F[0] = F[0] + F[2]; F[24] = std::sqrt(F[0]); if (!flat) { call_here(rt, ctx, 0x088F7A88u); F[20] = F[0]; F[12] = F[0]; call_here(rt, ctx, 0x08B662C4u); F[12] = F[20]; F[25] = F[0]; call_here(rt, ctx, 0x08B66524u); F[6] = F[0]; if (F[21] < F[22]) { F[3] = F[22] / F[24]; G[1] = 0x3F800000u; F[0] = 1.0f; F[1] = F[3] * F[3]; F[0] = F[0] - F[1]; F[0] = std::sqrt(F[0]); F[4] = F[6] * F[0]; F[5] = F[25] * F[0]; } else { F[2] = F[21] / F[24]; const bool below = F[22] < F[23]; F[1] = F[2] * F[2]; F[4] = F[0] * F[2]; G[1] = 0x3F800000u; F[0] = 1.0f; F[5] = F[25] * F[2]; F[0] = F[0] - F[1]; F[3] = std::sqrt(F[0]); if (below) { F[4] = F[6] * F[2]; F[3] = -F[3]; F[5] = F[25] * F[2]; } } } put_float(rt, G[16] + 0x18u, F[4]); put_float(rt, G[16] + 0x10u, F[3]); put_float(rt, G[16] + 0x14u, F[5]); F[25] = float_at(rt, frame.at(0x24u)); F[24] = float_at(rt, frame.at(0x20u)); F[23] = float_at(rt, frame.at(0x1Cu)); F[22] = float_at(rt, frame.at(0x18u)); F[21] = float_at(rt, frame.at(0x14u)); F[20] = float_at(rt, frame.at(0x10u)); G[16] = word(rt, frame.at(0x0u)); }  } } }
// Clamped update of the value at sub+4, sub = word(self+8) + 0x778: when the flag byte at sub+8 is set, the value
// becomes value +/- step (step = the float from 0895549C times the table scale at 0x08CF34D0), clamped to the band
// [0, span] of the table and the record's float at +0x6C4 / +0x520. v0 = the callee's v0 (0x08CF0000 when the flag is
// clear, 0 when the first call 08958904 fails).
void func_08958974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[31]);
    put(rt, frame.at(0x0u), G[16]);
    G[17] = G[4];
    put_float(rt, frame.at(0x18u), F[22]);
    put_float(rt, frame.at(0x14u), F[21]);
    put_float(rt, frame.at(0x10u), F[20]);
    const std::uint32_t self = G[4];
    call_here(rt, ctx, 0x08958904u);
    if (G[2] != 0u) {
        const std::uint32_t rec = word(rt, self + 8u);
        const std::uint32_t sub = rec + 0x778u;
        G[2] = load8(sub + 8u);
        if (G[2] != 0u) {
            const std::uint32_t table = 0x08CF34D0u;
            const float threshold = float_at(rt, rec + 0x6C4u);
            float scale = float_at(rt, table + 0x60u);
            float span;
            float low;
            if (float_at(rt, table + 0x54u) < threshold) {
                span = float_at(rt, rec + 0x520u) * float_at(rt, table + 0x5Cu);
                scale = float_at(rt, table + 0x64u);
                low = float_at(rt, table + 0x6Cu);
            } else {
                span = 0.0f;
                low = 0.0f;
                if (float_at(rt, table + 0x50u) < threshold) {
                    span = float_at(rt, rec + 0x520u) * float_at(rt, table + 0x58u);
                    low = float_at(rt, table + 0x68u);
                }
            }
            G[4] = self;
            call_here(rt, ctx, 0x0895549Cu);
            const float step = scale * F[0];
            float hi = low;
            if (!(low < span)) {
                hi = -low;
                if (!(span < hi)) hi = span;
            }
            const float value = float_at(rt, sub + 4u);
            if (value < hi) {
                const float next = step + value;
                put_float(rt, sub + 4u, next);
                if (hi < next) put_float(rt, sub + 4u, hi);
            } else {
                const float next = value - step;
                put_float(rt, sub + 4u, next);
                if (next < hi) put_float(rt, sub + 4u, hi);
            }
        } else {
            G[2] = 0x08CF0000u;
        }
    }
    F[22] = float_at(rt, frame.at(0x18u));
    F[21] = float_at(rt, frame.at(0x14u));
    F[20] = float_at(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x4u));
    G[16] = word(rt, frame.at(0x0u));
}
void func_089C1B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x28u), G[31]); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08A0F560u); G[1] = 0xBF800000u; F[4] = -1.0f; G[3] = G[16] + 0x80u; G[2] = G[17] + 0x80u; G[5] = G[16] + 0x90u; G[4] = G[17] + 0x90u; G[6] = G[16] + 0xB0u; G[7] = G[16] + 0xD0u; if (G[17] != 0u) { put(rt, G[16] + 0x78u, 0u); if (G[3] != G[2]) { F[2] = float_at(rt, G[2] + 0xCu); F[3] = float_at(rt, G[17] + 0x80u); F[0] = float_at(rt, G[2] + 4u); F[1] = float_at(rt, G[2] + 8u); put_float(rt, G[3] + 0xCu, F[2]); put_float(rt, G[3] + 4u, F[0]); put_float(rt, G[3] + 8u, F[1]); put_float(rt, G[16] + 0x80u, F[3]); } if (G[5] != G[4]) { F[2] = float_at(rt, G[4] + 0xCu); F[3] = float_at(rt, G[17] + 0x90u); F[0] = float_at(rt, G[4] + 4u); F[1] = float_at(rt, G[4] + 8u); put_float(rt, G[5] + 0xCu, F[2]); put_float(rt, G[5] + 4u, F[0]); put_float(rt, G[5] + 8u, F[1]); put_float(rt, G[16] + 0x90u, F[3]); } F[0] = float_at(rt, G[17] + 0xA0u); G[2] = frame.at(0x10u); put(rt, frame.at(0x10u), 0u); put_float(rt, G[16] + 0xA0u, F[0]); put(rt, frame.at(0x14u), 0u); put(rt, frame.at(0x18u), 0u); put(rt, frame.at(0x1Cu), 0u); if (G[6] != G[2]) { put(rt, G[6] + 0xCu, 0u); put(rt, G[6] + 4u, 0u); put(rt, G[6] + 8u, 0u); put(rt, G[16] + 0xB0u, 0u); } G[5] = load8(G[17] + 0xCBu); F[1] = float_at(rt, G[17] + 0xC4u); G[2] = load8(G[17] + 0xC8u); G[3] = load8(G[17] + 0xC9u); G[4] = load8(G[17] + 0xCAu); G[1] = 0x3F800000u; F[0] = 1.0f; put_float(rt, G[16] + 0xC0u, F[0]); put_float(rt, G[16] + 0xC4u, F[1]); store8(G[16] + 0xC8u, G[2]); store8(G[16] + 0xC9u, G[3]); store8(G[16] + 0xCAu, G[4]); store8(G[16] + 0xCBu, G[5]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put_float(rt, frame.at(8u), F[4]); put_float(rt, frame.at(0xCu), F[4]); if (G[7] != frame.at(0u)) { put_float(rt, G[7] + 0xCu, F[4]); put(rt, G[16] + 0xD0u, 0u); put(rt, G[7] + 4u, 0u); put_float(rt, G[7] + 8u, F[4]); } } G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); }  } } }
void func_088B32FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); G[18] = G[4]; G[2] = 0x08CC30A0u; G[17] = G[18] + 0x310u; G[16] = G[18] + 0x318u; put(rt, G[18], G[2]); G[2] = 0x08CC30B8u; put(rt, G[18] + 4u, G[2]); G[4] = word(rt, G[18] + 0x318u); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[16] + 4u, 0u); put(rt, G[18] + 0x318u, 0u); G[4] = word(rt, G[18] + 0x310u); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[17] + 4u, 0u); G[16] = G[18] + 0x2F0u; put(rt, G[18] + 0x310u, 0u); G[4] = word(rt, G[18] + 0x2F0u); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[16] + 4u, 0u); G[16] = G[18] + 0x2E4u; put(rt, G[18] + 0x2F0u, 0u); G[4] = word(rt, G[18] + 0x2E4u); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[16] + 4u, 0u); G[19] = G[18] + 0x2DCu; G[5] = word(rt, G[18] + 0x2DCu); put(rt, G[18] + 0x2E4u, 0u); if (G[5] != 0u) { G[2] = word(rt, G[5] - 4u); G[2] <<= 10; G[16] = G[5] + G[2]; G[3] = G[16] - 0x400u; G[17] = G[3]; if (G[5] != G[16]) { do { G[2] = word(rt, G[17]); G[16] = G[3]; G[4] = G[3]; G[3] = word(rt, G[2]); G[17] -= 0x400u; call_here(rt, ctx, G[3]); G[2] = word(rt, G[19]); G[3] = G[16] - 0x400u; } while (G[2] != G[16]); } G[4] = G[16] - 4u; call_here(rt, ctx, 0x08B61FC0u); } put(rt, G[19] + 4u, 0u); G[4] = G[18] + 4u; put(rt, G[19], 0u); call_here(rt, ctx, 0x08AF20E8u); G[2] = 0x08CC31A0u; put(rt, G[18], G[2]); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); }  } }
void func_0885FF1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xC0u); put(rt, frame.at(0xA8u), G[18]); put(rt, frame.at(0xA4u), G[17]); put(rt, frame.at(0xA0u), G[16]); put(rt, frame.at(0xB4u), G[31]); put(rt, frame.at(0xB0u), G[20]); put(rt, frame.at(0xACu), G[19]); G[18] = G[4]; G[17] = G[5]; G[16] = G[6]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] + 0x5ACu); call_here(rt, ctx, 0x088DCD28u); if (G[2] != 0u) { G[4] = G[16]; if (G[16] != 0u) { G[5] = G[2] + 8u; call_here(rt, ctx, 0x088A6C18u); } G[2] = word(rt, G[18]); G[5] = G[17]; G[19] = frame.at(0x40u); G[4] = word(rt, G[2] + 0x5ACu); G[16] = G[19]; G[20] = frame.at(0xA0u); call_here(rt, ctx, 0x088D6ECCu); G[4] = word(rt, G[18]); G[3] = G[17] << 6; G[2] = G[17] << 4; G[2] += G[3]; G[2] += 0x4120u; G[17] = G[4] + G[2]; put(rt, G[17] + 0x24u, 0u); G[4] = frame.at(0u); G[5] = 0u; call_here(rt, ctx, 0x088A79ACu); do { G[4] = G[16]; G[16] += 0x30u; call_here(rt, ctx, 0x08897B8Cu); } while (G[20] != G[16]); G[4] = word(rt, G[17] + 0x44u); G[5] = word(rt, G[17] + 0x48u); G[16] = frame.at(8u); G[6] = G[16]; G[7] = frame.at(0u); G[8] = G[19]; call_here(rt, ctx, 0x08866510u); G[2] = 1u; put(rt, frame.at(0xCu), G[2]); G[6] = G[16]; G[7] = frame.at(0u); store8(frame.at(0x12u), 0u); G[8] = 0u; G[9] = G[19]; store8(frame.at(0x13u), 0u); G[16] = G[20]; G[5] = word(rt, G[17] + 0x48u); G[4] = word(rt, G[17] + 0x44u); call_here(rt, ctx, 0x088661B8u); G[16] -= 0x30u; while (true) { G[4] = G[16]; call_here(rt, ctx, 0x088978B4u); const bool more = G[19] != G[16]; G[16] -= 0x30u; if (!more) break; } G[4] = frame.at(0u); call_here(rt, ctx, 0x088A7548u); } G[18] = word(rt, frame.at(0xA8u)); G[17] = word(rt, frame.at(0xA4u)); G[16] = word(rt, frame.at(0xA0u)); G[20] = word(rt, frame.at(0xB0u)); G[19] = word(rt, frame.at(0xACu)); }  } }
void func_088424D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x1Cu), G[19]); G[17] = frame.at(4u); G[21] = G[4]; G[4] = G[17]; G[20] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x088418B4u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9C584u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[19] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x0888EB74u); G[17] = G[2]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[20]); if (G[16] == 0u) { G[4] = 0x08C9C520u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[17] = G[2]; } G[2] = static_cast<std::int32_t>(G[18]) < 2 ? 1u : 0u; G[6] = 0u; if (G[2] == 0u) { G[16] = word(rt, G[20] + 4u); if (G[16] == 0u) { G[4] = 0x08C9C520u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; } G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x0888EBF4u); G[5] = G[2]; if (G[2] != 0u) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0884F674u); G[5] = word(rt, frame.at(0u)); if (G[21] != frame.at(0u)) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); }  } }
void func_08830A78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[16] = frame.at(4u); G[19] = G[4]; G[4] = G[16]; G[20] = frame.at(8u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[2] = word(rt, frame.at(4u)); if (G[2] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B0980Cu); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B089D4u); G[4] = G[2]; G[18] = G[2]; call_here(rt, ctx, 0x08B2B5E0u); G[4] = G[2]; G[6] = G[18]; G[5] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08B36018u); G[3] = word(rt, G[16]); G[4] = G[17]; G[6] = G[18]; G[5] = G[3]; if (G[3] != 0u) { call_here(rt, ctx, 0x08B79A88u); G[4] = G[20]; G[5] = G[17]; G[6] = G[18]; G[7] = 1u; call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[19]; if (G[19] != G[20]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); } else { call_here(rt, ctx, 0x08B35254u); G[4] = frame.at(0u); G[5] = 0x08CF6ED8u; call_here(rt, ctx, 0x08A76AACu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); }  } }
// Constructor of the object at a0 (self): vtable 0x08CB97A8 at +0, a 0x2E0-byte sub-object at +0x38 (vtable 0x08CB99E0),
// its fields zeroed except -1 at +0x26C, 0x5B8D7F at +0x290, 4 (half) at +0x2CA and 1.0 at +0x2D4; then 08A76AA0 on it
// and the sub-object stored at +0xE8. The one-time global pair 0x08D75108 (flag byte) / 0x08D75110 (pointer) is set up
// when the flag is clear; the pointer is then stored at +0xEC.
void func_0880FCD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0xCu), G[31]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x0u), G[16]);
    const std::uint32_t self = G[4];
    call_here(rt, ctx, 0x0896BDF8u);
    put(rt, self, 0x08CB97A8u);
    put(rt, self + 0x38u, 0x08CB99E0u);
    G[4] = 0x2E0u;
    call_here(rt, ctx, 0x08B62344u);
    const std::uint32_t sub = G[2];
    put(rt, sub, 0u);
    put(rt, sub + 4u, 0u);
    store8(sub + 8u, 0u);
    store8(sub + 9u, 0u);
    put(rt, sub + 0x10u, 0u);
    put(rt, sub + 0x238u, 0u);
    put(rt, sub + 0x234u, 0u);
    put(rt, sub + 0x230u, 0u);
    put(rt, sub + 0x244u, 0u);
    put(rt, sub + 0x240u, 0u);
    put(rt, sub + 0x26Cu, 0xFFFFFFFFu);
    put(rt, sub + 0x290u, 0x005B8D7Fu);
    store16(sub + 0x2CAu, 4u);
    put_float(rt, sub + 0x2D4u, 1.0f);
    put(rt, sub + 0x23Cu, 0u);
    put(rt, sub + 0x270u, 0u);
    put(rt, sub + 0x274u, 0u);
    put(rt, sub + 0x278u, 0u);
    put(rt, sub + 0x294u, 0u);
    store16(sub + 0x2C8u, 0u);
    G[4] = sub + 0x2D8u;
    call_here(rt, ctx, 0x08A76AA0u);
    put(rt, self + 0xE8u, sub);
    const std::uint32_t flag_addr = 0x08D75108u;
    const std::uint32_t slot = 0x08D75110u;
    G[2] = 0x08D70000u;
    if (load8(flag_addr) == 0u) {
        G[4] = flag_addr;
        call_here(rt, ctx, 0x08B6441Cu);
        if (G[2] != 0u) {
            put(rt, slot, 0x08CBCFE8u);
            G[4] = flag_addr;
            call_here(rt, ctx, 0x08B64494u);
        }
    }
    put(rt, self + 0xECu, slot);
    G[18] = word(rt, frame.at(0x8u));
    G[17] = word(rt, frame.at(0x4u));
    G[16] = word(rt, frame.at(0x0u));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_290
} // namespace gt::game

#define HOT290(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_290::name, gt::ReturnKind::kind)
HOT290(0x088B67DCu, func_088B67DC, Word);
HOT290(0x088DF3CCu, func_088DF3CC, Word);
HOT290(0x088F6AE4u, func_088F6AE4, Word);
HOT290(0x08958974u, func_08958974, Word);
HOT290(0x089C1B68u, func_089C1B68, Word);
HOT290(0x088B32FCu, func_088B32FC, Word);
HOT290(0x0885FF1Cu, func_0885FF1C, Word);
// HOT290(0x088424D8u, func_088424D8, Word);  // no comparable synthetic case yet
// HOT290(0x08830A78u, func_08830A78, Word);  // no comparable synthetic case yet
HOT290(0x0880FCD8u, func_0880FCD8, Word);
