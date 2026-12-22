// Hot batch 291: seventy-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (name setters, a bounding union, time stamps, a ring-buffer lookup and a glyph width class).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_291 {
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

// Merge step of two nodes: `*arg` and `*(self + 0x134)`, whose size words sit 0xC below each. The smaller size goes to
// 0x08B36170; when that answers 0 and the sizes are equal, a free `self + 0x13C` lets the node be re-keyed
// (0x08BEEF60, then 0x08B60804 and maybe 0x08B8542C), and 0x089DB454 (flag 1) ends it.
void func_089DB610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x28u), G[22]);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x2Cu), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);

    constexpr std::uint32_t kSentinel = 0x08D74FD0u;
    const std::uint32_t self = G[4];
    const std::uint32_t arg = G[5];
    const std::uint32_t cell = self + 0x134u;
    const std::uint32_t left = word(rt, arg);
    const std::uint32_t right = word(rt, cell);
    const std::uint32_t left_size = word(rt, left - 0xCu);
    const std::uint32_t right_size = word(rt, right - 0xCu);
    put(rt, frame.at(8u), left_size);
    put(rt, frame.at(0xCu), right_size);
    const bool right_less = right_size < left_size;
    G[3] = right_less ? 1u : 0u;
    G[7] = right_less ? frame.at(0xCu) : frame.at(8u);
    G[6] = word(rt, G[7]);
    G[4] = left;
    G[5] = right;
    call_here(rt, ctx, 0x08B36170u);

    bool go = G[2] != 0u || left_size != right_size;
    if (!go) {
        G[2] = right_size;
        if (G[2] != 0u) {
            G[2] = word(rt, self + 0x13Cu);
            go = G[2] == 0u;
        }
    }
    if (go) {
        if (left_size != 0u) {
            G[4] = cell;
            G[5] = arg;
            call_here(rt, ctx, 0x08B855E0u);
        } else {
            G[2] = kSentinel + 0xCu;
            G[4] = frame.at(4u);
            G[5] = cell;
            put(rt, frame.at(4u), G[2]);
            call_here(rt, ctx, 0x08BEEF60u);
            G[4] = word(rt, frame.at(4u));
            const std::uint32_t node = G[4] - 0xCu;
            if (node != kSentinel) {
                G[4] -= 4u;
                G[5] = 0xFFFFFFFFu;
                call_here(rt, ctx, 0x08B60804u);
                if (static_cast<std::int32_t>(G[2]) <= 0) {
                    G[4] = node;
                    G[5] = frame.at(0u);
                    call_here(rt, ctx, 0x08B8542Cu);
                }
            }
        }
        G[4] = self;
        G[5] = 1u;
        call_here(rt, ctx, 0x089DB454u);
    }

    G[22] = word(rt, frame.at(0x28u));
    G[21] = word(rt, frame.at(0x24u));
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// Merge step of two nodes: `*arg` and `*(self + 0x134)`, whose size words sit 0xC below each. The smaller size goes to
// 0x08B36170; when that answers 0 and the sizes are equal, a free `self + 0x108` lets the node be re-keyed
// (0x08BEEF60, then 0x08B60804 and maybe 0x08B8542C), and 0x08A02110 (flag 1) ends it.
void func_08A0268C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x28u), G[22]);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x2Cu), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);

    constexpr std::uint32_t kSentinel = 0x08D74FD0u;
    const std::uint32_t self = G[4];
    const std::uint32_t arg = G[5];
    const std::uint32_t cell = self + 0x104u;
    const std::uint32_t left = word(rt, arg);
    const std::uint32_t right = word(rt, cell);
    const std::uint32_t left_size = word(rt, left - 0xCu);
    const std::uint32_t right_size = word(rt, right - 0xCu);
    put(rt, frame.at(8u), left_size);
    put(rt, frame.at(0xCu), right_size);
    const bool right_less = right_size < left_size;
    G[3] = right_less ? 1u : 0u;
    G[7] = right_less ? frame.at(0xCu) : frame.at(8u);
    G[6] = word(rt, G[7]);
    G[4] = left;
    G[5] = right;
    call_here(rt, ctx, 0x08B36170u);

    bool go = G[2] != 0u || left_size != right_size;
    if (!go) {
        G[2] = right_size;
        if (G[2] != 0u) {
            G[2] = word(rt, self + 0x108u);
            go = G[2] == 0u;
        }
    }
    if (go) {
        if (left_size != 0u) {
            G[4] = cell;
            G[5] = arg;
            call_here(rt, ctx, 0x08B855E0u);
        } else {
            G[2] = kSentinel + 0xCu;
            G[4] = frame.at(4u);
            G[5] = cell;
            put(rt, frame.at(4u), G[2]);
            call_here(rt, ctx, 0x08BEEF60u);
            G[4] = word(rt, frame.at(4u));
            const std::uint32_t node = G[4] - 0xCu;
            if (node != kSentinel) {
                G[4] -= 4u;
                G[5] = 0xFFFFFFFFu;
                call_here(rt, ctx, 0x08B60804u);
                if (static_cast<std::int32_t>(G[2]) <= 0) {
                    G[4] = node;
                    G[5] = frame.at(0u);
                    call_here(rt, ctx, 0x08B8542Cu);
                }
            }
        }
        G[4] = self;
        G[5] = 1u;
        call_here(rt, ctx, 0x08A02110u);
    }

    G[22] = word(rt, frame.at(0x28u));
    G[21] = word(rt, frame.at(0x24u));
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// Bounding box of a list: zeroes the 4-word box at `out`, then for each node of `*(arg + 0xF4)` gets its box through
// 0x0896A35C and unions it into `out`, moving to the node that 0x08968A38 returns (0 ends the walk). Returns `out`.
void func_08A00D00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x24u), G[31]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);

    auto &F = ctx.fpr;
    const std::uint32_t out = G[4];
    const std::uint32_t object = G[5];
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put(rt, out + 0xCu, 0u);
    std::uint32_t node = word(rt, object + 0xF4u);
    if (node != 0u) {
        do {
            G[4] = node;
            G[5] = frame.at(0u);
            G[6] = frame.at(4u);
            G[7] = frame.at(8u);
            G[8] = frame.at(0xCu);
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(4u), 0u);
            put(rt, frame.at(8u), 0u);
            put(rt, frame.at(0xCu), 0u);
            call_here(rt, ctx, 0x0896A35Cu);

            G[4] = node;
            const float o0 = float_at(rt, out);
            const float b0 = float_at(rt, frame.at(0u));
            const float b1 = float_at(rt, frame.at(4u));
            const float b2 = float_at(rt, frame.at(8u));
            const float b3 = float_at(rt, frame.at(0xCu));
            const float low0 = o0 < b0 ? o0 : b0;
            const float sum0 = b0 + b2;
            const float sum1 = b1 + b3;
            const float o1 = float_at(rt, out + 4u);
            const float low1 = o1 < b1 ? o1 : b1;
            const float o2 = float_at(rt, out + 8u);
            float span0 = o0 + o2;
            if (span0 < sum0) span0 = sum0;
            const float o3 = float_at(rt, out + 0xCu);
            const float span1_raw = o1 + o3;
            const bool taller = span1_raw < sum1;
            span0 = span0 - low0;
            float span1 = taller ? sum1 : span1_raw;
            span1 = span1 - low1;
            put_float(rt, out, low0);
            put_float(rt, out + 8u, span0);
            put_float(rt, out + 4u, low1);
            put_float(rt, out + 0xCu, span1);
            F[0] = span1;
            F[1] = span0;
            F[2] = o1;
            F[3] = b1;
            F[4] = o0;
            F[5] = low1;
            F[6] = low0;
            F[7] = sum0;
            F[8] = sum1;
            call_here(rt, ctx, 0x08968A38u);
            node = G[2];
        } while (G[2] != 0u);
    }
    G[2] = out;

    G[17] = word(rt, frame.at(0x14u));
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
}
void func_08A1C5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CAA224u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08A1CA40u; put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08B8850Cu); G[5] = 0x08CAA278u; G[6] = 0x08A1C704u; G[4] = G[18]; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CAA28Cu; G[6] = 0x08A1C3B0u; G[4] = G[18]; call_here(rt, ctx, 0x08B87108u); G[5] = 0x08CAA2A0u; G[6] = 0x08A1C408u; G[4] = G[18]; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); }  } }
// Does nothing when a2 >= 2. Otherwise: fills a temporary (0x08A94DA0), takes the service at 0x08CF6648 (0x08B09A04),
// calls the virtual slots +0x3C of the pointer in a3, then +0xDC and +0xD8 of the temporary's object, then merges the
// four results with 0x08B31000 and 0x08A97A6C, and releases with 0x08A5BAD8 / 0x08A5B9EC.
void func_08A30468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x28u), G[31]);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);

    G[6] = static_cast<std::int32_t>(G[6]) < 2 ? 1u : 0u;
    const std::uint32_t self = G[4];
    const std::uint32_t slot = G[7];
    if (G[6] == 0u) {
        const std::uint32_t temp = frame.at(4u);
        G[4] = temp;
        G[5] = slot + 4u;
        call_here(rt, ctx, 0x08A94DA0u);
        G[4] = word(rt, 0x08CF6648u);
        call_here(rt, ctx, 0x08B09A04u);
        const std::uint32_t resolved = G[2];
        const std::uint32_t object = word(rt, slot);
        if (object == 0u) {
            G[4] = 0x08CAC378u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[3] = word(rt, object);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = object;
        call_here(rt, ctx, G[2]);
        const std::uint32_t a_value = G[2];

        std::uint32_t temp_object = word(rt, temp);
        if (temp_object == 0u) {
            G[4] = 0x08CAC7E0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[3] = word(rt, temp_object);
        G[2] = word(rt, G[3] + 0xDCu);
        G[4] = temp_object;
        G[5] = 0u;
        call_here(rt, ctx, G[2]);
        const std::uint32_t b_value = G[2];

        temp_object = word(rt, temp);
        if (temp_object == 0u) {
            G[4] = 0x08CAC7E0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[3] = word(rt, temp_object);
        G[2] = word(rt, G[3] + 0xD8u);
        G[4] = temp_object;
        call_here(rt, ctx, G[2]);
        G[7] = G[2];

        G[4] = resolved;
        G[5] = a_value;
        G[6] = b_value;
        call_here(rt, ctx, 0x08B31000u);
        G[5] = G[2];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A97A6Cu);
        G[5] = word(rt, frame.at(0u));
        if (self != frame.at(0u)) {
            G[4] = self;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = temp;
        call_here(rt, ctx, 0x08A5B9ECu);
    }

    G[20] = word(rt, frame.at(0x20u));
    G[16] = word(rt, frame.at(0x10u));
    G[21] = word(rt, frame.at(0x24u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
}
void func_08A3397C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); G[16] = G[5]; G[22] = G[4]; G[21] = frame.at(4u); call_here(rt, ctx, 0x08B2DFB4u); G[4] = frame.at(0u); G[5] = G[16]; G[18] = G[2]; G[19] = G[3]; call_here(rt, ctx, 0x08A33604u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CACCECu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1B668u); G[4] = frame.at(0u); G[16] = G[2]; G[17] = G[3]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[21]; call_here(rt, ctx, 0x08A337A8u); G[20] = word(rt, frame.at(4u)); G[4] = 0x08CACCECu; if (G[20] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18] + G[16]; G[2] = G[4] < G[18] ? 1u : 0u; G[5] = G[19] + G[17]; G[5] = G[2] + G[5]; call_here(rt, ctx, 0x08B1B740u); G[6] = G[2]; G[5] = G[3]; G[4] = G[2] & 0xFFFFu; G[7] = G[3] & 0xFFFFu; put(rt, frame.at(0x10u), G[6]); G[4] = G[22]; put(rt, frame.at(0x14u), G[5]); put(rt, frame.at(8u), G[6]); put(rt, frame.at(0xCu), G[5]); put(rt, G[20] + 0x18u, G[5]); put(rt, G[20] + 0x14u, G[6]); G[2] = G[2] >> 16; G[3] = G[3] >> 16; if (G[22] != G[21]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, frame.at(0x20u)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); }  } }
void func_08A33AA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); G[16] = G[5]; G[22] = G[4]; G[19] = frame.at(4u); call_here(rt, ctx, 0x08B2DFB4u); G[4] = frame.at(0u); G[5] = G[16]; G[20] = G[2]; G[21] = G[3]; call_here(rt, ctx, 0x08A33604u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CACCECu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1B668u); G[4] = frame.at(0u); G[16] = G[2]; G[17] = G[3]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A337A8u); G[18] = word(rt, frame.at(4u)); G[4] = 0x08CACCECu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] - G[20]; G[2] = G[16] < G[4] ? 1u : 0u; G[5] = G[17] - G[21]; G[5] -= G[2]; call_here(rt, ctx, 0x08B1B740u); G[6] = G[2]; G[5] = G[3]; G[4] = G[2] & 0xFFFFu; G[7] = G[3] & 0xFFFFu; put(rt, frame.at(0x10u), G[6]); G[4] = G[22]; put(rt, frame.at(0x14u), G[5]); put(rt, frame.at(8u), G[6]); put(rt, frame.at(0xCu), G[5]); put(rt, G[18] + 0x18u, G[5]); put(rt, G[18] + 0x14u, G[6]); G[2] = G[2] >> 16; G[3] = G[3] >> 16; if (G[22] != G[19]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, frame.at(0x20u)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); }  } }
// With a count > 0: reads the node behind `*a2`, sizes it with 0x08B2B5E0 and 0x08C1CA2C, and for a non-negative index
// merges through 0x08B79A88 and 0x08A44D9C. Then 0x08B35254 runs, and the node the frame now holds is released with
// 0x08B60804 / 0x08B8542C unless it is the sentinel 0x08D74FD0, which is what the function returns in that case.
void func_08A4C40C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x24u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);

    constexpr std::uint32_t kSentinel = 0x08D74FD0u;
    const std::uint32_t self = G[4];
    if (static_cast<std::int32_t>(G[5]) > 0) {
        const std::uint32_t head = word(rt, G[6]);
        if (head == 0u) {
            G[4] = 0x08CAED38u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[3] = word(rt, head);
        G[5] = head;
        G[2] = word(rt, G[3] + 0xCu);
        G[4] = frame.at(8u);
        call_here(rt, ctx, G[2]);

        const std::uint32_t node = word(rt, frame.at(8u));
        const std::uint32_t size_a = word(rt, node - 0xCu);
        G[4] = size_a;
        call_here(rt, ctx, 0x08B2B5E0u);
        const std::uint32_t sized = G[2];
        G[5] = sized;
        G[7] = size_a;
        G[6] = node;
        G[4] = frame.at(1u);
        call_here(rt, ctx, 0x08C1CA2Cu);
        const std::uint32_t index = G[2];
        if (static_cast<std::int32_t>(index) >= 0) {
            G[4] = index;
            call_here(rt, ctx, 0x08B2B5E0u);
            const std::uint32_t merged = G[2];
            G[4] = merged;
            G[5] = sized;
            G[6] = index;
            G[19] = frame.at(4u);
            call_here(rt, ctx, 0x08B79A88u);
            G[5] = merged;
            G[6] = index;
            G[4] = frame.at(4u);
            G[7] = 1u;
            call_here(rt, ctx, 0x08A44D9Cu);
            G[5] = word(rt, frame.at(4u));
            if (self != frame.at(4u)) {
                G[4] = self;
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
        G[4] = sized;
        call_here(rt, ctx, 0x08B35254u);

        G[4] = word(rt, frame.at(8u));
        G[2] = kSentinel;
        const std::uint32_t tail = G[4] - 0xCu;
        if (tail != kSentinel) {
            G[4] -= 4u;
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<std::int32_t>(G[2]) <= 0) {
                G[4] = tail;
                G[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
    }

    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
void func_08A510B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); G[18] = G[5]; G[17] = G[4]; G[7] = load16(G[4] + 0x1Cu); G[8] = word(rt, G[4] + 0x20u); G[6] = word(rt, G[4] + 0x10u); G[5] = load16(G[5]); G[2] = G[8] + G[7]; G[4] = G[2] - 1u; G[3] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[7]) ? 1u : 0u; G[2] = G[4] - G[7]; if (G[3] == 0u) G[4] = G[2]; G[16] = G[8]; G[3] = G[7] - 1u; auto madd = [&](std::uint32_t a, std::uint32_t b) { std::int64_t acc = static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo); acc += static_cast<std::int64_t>(static_cast<std::int32_t>(a)) * static_cast<std::int32_t>(b); ctx.lo = static_cast<std::uint32_t>(acc); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(acc) >> 32); }; bool found = false; while (true) { G[2] = G[16] << 1; G[2] += G[6]; G[2] = load16(G[2]); if (G[2] == G[5]) { G[3] = word(rt, G[17] + 0xCu); found = true; break; } if (G[2] == 0u || G[4] == G[16]) break; const bool wrap = G[16] == G[3]; G[16] += 1u; if (wrap) G[16] = 0u; } if (found) { G[2] = load16(G[17] + 0x1Eu); ctx.lo = G[3]; madd(G[16], G[2]); G[16] = ctx.lo; } else { G[2] = G[8] - 1u; if (G[8] == 0u) G[2] = G[7] - 1u; put(rt, G[17] + 0x20u, G[2]); G[16] = word(rt, G[17] + 0xCu); G[2] = load16(G[17] + 0x1Eu); G[3] = word(rt, G[17] + 0x20u); ctx.lo = G[16]; G[6] = G[2]; madd(G[3], G[2]); G[5] = 0u; G[16] = ctx.lo; G[4] = G[16]; call_here(rt, ctx, 0x08B36018u); G[3] = word(rt, G[17] + 0x20u); G[2] = word(rt, G[17] + 0x10u); G[4] = load16(G[18]); G[3] <<= 1; G[3] += G[2]; store16(G[3], G[4]); G[4] = load8(G[18] + 4u); G[2] = word(rt, G[17] + 0x20u); G[3] = word(rt, G[17] + 0x28u); G[4] <<= 1; G[3] += G[2]; G[2] = 1u; store8(G[3], G[4]); store8(G[17] + 0x5Du, G[2]); } G[2] = G[16]; G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_291
} // namespace gt::game

#define HOT291(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_291::name, gt::ReturnKind::kind)
HOT291(0x089DB610u, func_089DB610, Word);
HOT291(0x08A0268Cu, func_08A0268C, Word);
HOT291(0x08A00D00u, func_08A00D00, Word);
// HOT291(0x08A1C5CCu, func_08A1C5CC, Word);  // no comparable synthetic case yet
HOT291(0x08A30468u, func_08A30468, Word);
// HOT291(0x08A3397Cu, func_08A3397C, Word);  // no comparable synthetic case yet
// HOT291(0x08A33AA8u, func_08A33AA8, Word);  // no comparable synthetic case yet
HOT291(0x08A4C40Cu, func_08A4C40C, Word);
// HOT291(0x08A510B4u, func_08A510B4, Word);  // no comparable synthetic case yet
