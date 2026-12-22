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
// Copies src (a1) into self (a0) after 08A0F560 on self. The 16-byte records at +0x80 and +0x90 are copied from src
// (each when it differs from self's), self+0xA0 takes src+0xA0, and the flag bytes +0xC8..+0xCB, the float +0xC4 and
// self+0xC0 = 1.0 come from src. Records at +0xB0 and +0xD0 (when they are not the frame's own slots) and the frame
// words are zeroed or set to -1.0 as the asm does. src == 0: only the call and v0 = 0x80 (src+0x80), v1 = self+0x80.
// Otherwise v0 and v1 end as the flag bytes +0xC8 and +0xC9 of src, and f0 = 1.0.
void func_089C1B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[17]);
    put(rt, frame.at(0x20u), G[16]);
    put(rt, frame.at(0x28u), G[31]);
    const std::uint32_t self = G[4];
    const std::uint32_t src = G[5];
    G[17] = src;
    G[16] = self;
    call_here(rt, ctx, 0x08A0F560u);

    const std::uint32_t self_80 = self + 0x80u;
    const std::uint32_t src_80 = src + 0x80u;
    const std::uint32_t self_90 = self + 0x90u;
    const std::uint32_t src_90 = src + 0x90u;
    const std::uint32_t local = frame.at(0x10u);
    const std::uint32_t self_b0 = self + 0xB0u;
    const std::uint32_t self_d0 = self + 0xD0u;
    const float minus_one = -1.0f;
    F[4] = minus_one;

    if (src == 0u) {
        G[2] = src_80;
        G[3] = self_80;
    } else {
        // Copies the 16-byte record at `from` to `dst`: loads first, then the stores in the asm's order.
        auto copy_record = [&](std::uint32_t dst, std::uint32_t from) {
            const float w3 = float_at(rt, from + 0xCu);
            const float w0 = float_at(rt, from);
            const float w1 = float_at(rt, from + 4u);
            const float w2 = float_at(rt, from + 8u);
            put_float(rt, dst + 0xCu, w3);
            put_float(rt, dst + 4u, w1);
            put_float(rt, dst + 8u, w2);
            put_float(rt, dst, w0);
        };

        put(rt, self + 0x78u, 0u);
        if (self_80 != src_80) copy_record(self_80, src_80);
        if (self_90 != src_90) copy_record(self_90, src_90);

        const float a0_value = float_at(rt, src + 0xA0u);
        put(rt, local, 0u);
        put_float(rt, self + 0xA0u, a0_value);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0u);
        if (self_b0 != local) {
            put(rt, self_b0 + 0xCu, 0u);
            put(rt, self_b0 + 4u, 0u);
            put(rt, self_b0 + 8u, 0u);
            put(rt, self + 0xB0u, 0u);
        }

        const std::uint32_t flag_cb = load8(src + 0xCBu);
        const float c4 = float_at(rt, src + 0xC4u);
        const std::uint32_t flag_c8 = load8(src + 0xC8u);
        const std::uint32_t flag_c9 = load8(src + 0xC9u);
        const std::uint32_t flag_ca = load8(src + 0xCAu);
        F[0] = 1.0f;
        put_float(rt, self + 0xC0u, F[0]);
        put_float(rt, self + 0xC4u, c4);
        store8(self + 0xC8u, flag_c8);
        store8(self + 0xC9u, flag_c9);
        store8(self + 0xCAu, flag_ca);
        store8(self + 0xCBu, flag_cb);

        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put_float(rt, frame.at(8u), minus_one);
        put_float(rt, frame.at(0xCu), minus_one);
        if (self_d0 != frame.at(0u)) {
            put_float(rt, self_d0 + 0xCu, minus_one);
            put(rt, self + 0xD0u, 0u);
            put(rt, self_d0 + 4u, 0u);
            put_float(rt, self_d0 + 8u, minus_one);
        }
        G[2] = flag_c8;
        G[3] = flag_c9;
    }

    G[17] = word(rt, frame.at(0x24u));
    G[16] = word(rt, frame.at(0x20u));
}
// Destructor of the object at a0 (self): its vtable is 0x08CC30A0 and then 0x08CC30B8 (word +4). The held pointers at
// +0x318, +0x310, +0x2F0 and +0x2E4 are each freed through 08B61FC0 when non-null, and their slots and the +4 words
// of their records cleared. The array at +0x2DC (count word before its first element, 0x400-byte elements) is
// destroyed from its last element down to the first: each element's vtable slot 0 is called with the element as a0,
// and the loop stops at the element whose address equals the array pointer. The array is then freed at its cookie
// (begin - 4). +0x2E0 and +0x2DC are cleared, 08AF20E8 runs on self+4, and the vtable becomes 0x08CC31A0 (v0 = that).
void func_088B32FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x10u), G[31]);
    put(rt, frame.at(0xCu), G[19]);

    const std::uint32_t self = G[4];
    put(rt, self, 0x08CC30A0u);
    put(rt, self + 4u, 0x08CC30B8u);

    const std::uint32_t held_318 = word(rt, self + 0x318u);
    if (held_318 != 0u) {
        G[4] = held_318;
        call_here(rt, ctx, 0x08B61FC0u);
    }
    put(rt, self + 0x31Cu, 0u);

    const std::uint32_t held_310 = word(rt, self + 0x310u);
    put(rt, self + 0x318u, 0u);
    if (held_310 != 0u) {
        G[4] = held_310;
        call_here(rt, ctx, 0x08B61FC0u);
    }
    put(rt, self + 0x314u, 0u);

    const std::uint32_t held_2f0 = word(rt, self + 0x2F0u);
    put(rt, self + 0x310u, 0u);
    if (held_2f0 != 0u) {
        G[4] = held_2f0;
        call_here(rt, ctx, 0x08B61FC0u);
    }
    put(rt, self + 0x2F4u, 0u);

    const std::uint32_t held_2e4 = word(rt, self + 0x2E4u);
    put(rt, self + 0x2F0u, 0u);
    if (held_2e4 != 0u) {
        G[4] = held_2e4;
        call_here(rt, ctx, 0x08B61FC0u);
    }
    put(rt, self + 0x2E8u, 0u);

    const std::uint32_t begin = word(rt, self + 0x2DCu);
    put(rt, self + 0x2E4u, 0u);
    if (begin != 0u) {
        const std::uint32_t count = word(rt, begin - 4u);
        const std::uint32_t end = begin + (count << 10);
        std::uint32_t last = end;
        if (begin != end) {
            std::uint32_t elem = end - 0x400u;
            do {
                last = elem;
                G[4] = elem;
                call_here(rt, ctx, word(rt, word(rt, elem)));
                elem -= 0x400u;
            } while (word(rt, self + 0x2DCu) != last);
        }
        G[4] = last - 4u;
        call_here(rt, ctx, 0x08B61FC0u);
    }

    put(rt, self + 0x2E0u, 0u);
    G[4] = self + 4u;
    put(rt, self + 0x2DCu, 0u);
    call_here(rt, ctx, 0x08AF20E8u);

    G[2] = 0x08CC31A0u;
    put(rt, self, G[2]);
    G[18] = word(rt, frame.at(0x8u));
    G[17] = word(rt, frame.at(0x4u));
    G[16] = word(rt, frame.at(0x0u));
    G[19] = word(rt, frame.at(0xCu));
}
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
