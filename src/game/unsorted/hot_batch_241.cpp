// Hot batch 241: sixty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by synthetic
// cases (handle-guarded calls through temporaries, clamped gauges and string releases).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_241 {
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

// func_089C7418 (a2 = count, a3 = pointer to the owner): with a positive count, builds a handle in the stack slot sp+8
// (0x089C5850), runs the owner's virtual at +0xC over the temporary at sp+4, then the handle's virtual at +0x108 over
// the same temporary, releases the temporary (control block at -0xC, guard word 0x08D74FD0; 08B60804 / 08B8542C) and the
// handle (08A5B9EC). A null handle or owner is reported by 08A5BB7C. v0 = 08A5B9EC's answer; with a non-positive count v0
// is left as it came in.
void func_089C7418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x24u), G[31]);
    const std::uint32_t slot = frame.at(8u);      // the handle out-parameter
    const std::uint32_t temporary = frame.at(4u); // the object the two virtuals work on
    const std::uint32_t owner_at = G[7];
    if (static_cast<std::int32_t>(G[6]) > 0) {
        G[4] = slot;
        call_here(rt, ctx, 0x089C5850u);
        const std::uint32_t handle = word(rt, slot);
        G[4] = 0x08CA63A0u;
        if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const std::uint32_t method = word(rt, word(rt, handle) + 0x108u);
        const std::uint32_t owner = word(rt, owner_at);
        G[4] = 0x08CA6304u;
        if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        call_indirect(rt, ctx, word(rt, word(rt, owner) + 0xCu), {temporary, owner});
        G[4] = handle;
        G[5] = temporary;
        call_here(rt, ctx, method);
        const std::uint32_t object = word(rt, temporary);
        if (object - 0xCu != 0x08D74FD0u) {
            G[5] = 0xFFFFFFFFu;
            G[4] = object - 4u;
            call_here(rt, ctx, 0x08B60804u);
            G[4] = object - 0xCu;
            G[5] = frame.at(0u);
            if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
    G[18] = word(rt, frame.at(0x18u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[20] = word(rt, frame.at(0x20u));
}
// func_089E55E4 (self = a0): a float clamped into the window [f22, f21] built from the calls 089E4E3C / 089E55A8 /
// 089E4EC8 and the fields of self (+0x12A halfword, +0x144, +0x14C, +0x150, +0x164). Returns 0 when 089E4EC8 gives a
// negative v0; v0 & 4 returns the unclamped value. Result in f0.
void func_089E55E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), G[16]);
    G[16] = G[4];
    put(rt, frame.at(4u), G[31]);
    put_float(rt, frame.at(0x18u), ctx.fpr[22]);
    put_float(rt, frame.at(0x14u), ctx.fpr[21]);
    put_float(rt, frame.at(0x10u), ctx.fpr[20]);

    call_here(rt, ctx, 0x089E4EC8u);
    G[4] = G[16];
    ctx.fpr[1] = std::bit_cast<float>(0u);
    if (static_cast<std::int32_t>(G[2]) >= 0) {
        G[2] = sext(load16(G[16] + 0x12Au), 16);
        ctx.fpr[20] = float_at(rt, G[16] + 0x164u);
        ctx.fpr[1] = std::bit_cast<float>(G[2]);
        ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2]));
        ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0];
        call_here(rt, ctx, 0x089E4E3Cu);
        G[4] = G[16];
        ctx.fpr[21] = ctx.fpr[0];
        call_here(rt, ctx, 0x089E55A8u);
        G[4] = G[16];
        ctx.fpr[22] = ctx.fpr[0];
        call_here(rt, ctx, 0x089E4EC8u);
        ctx.fpr[0] = std::bit_cast<float>(G[2]);
        ctx.fpr[1] = float_at(rt, G[16] + 0x144u);
        G[2] = word(rt, G[16] + 0x150u);
        ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0])));
        ctx.fpr[0] = float_at(rt, G[16] + 0x164u);
        G[2] &= 4u;
        const bool within = ctx.fpr[21] <= ctx.fpr[22];
        ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]);
        ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[2]);
        ctx.fpr[1] = psp_mul(ctx.fpr[21], ctx.fpr[1]);
        ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0];
        ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[20];
        if (G[2] == 0u) {
            ctx.fpr[0] = std::bit_cast<float>(0u);
            ctx.fpr[2] = ctx.fpr[21] - ctx.fpr[22];
            if (!within) {
                ctx.fpr[0] = float_at(rt, G[16] + 0x14Cu);
                ctx.fpr[1] = psp_mul(ctx.fpr[2], ctx.fpr[0]);
            } else {
                if (ctx.fpr[0] < ctx.fpr[1]) ctx.fpr[1] = ctx.fpr[0];
                ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[22];
                if (ctx.fpr[0] < ctx.fpr[21]) ctx.fpr[1] = ctx.fpr[21] - ctx.fpr[22];
            }
        }
    }
    ctx.fpr[0] = ctx.fpr[1];
    G[16] = word(rt, frame.at(0u));
    ctx.fpr[22] = float_at(rt, frame.at(0x18u));
    ctx.fpr[21] = float_at(rt, frame.at(0x14u));
    ctx.fpr[20] = float_at(rt, frame.at(0x10u));
}
// func_089E5724 (self = a0): a float clamped into the window [f22, f21] built from the calls 089E56D4 / 089E556C /
// 089E4EA0 and the fields of self (+0x128 halfword, +0x140, +0x148, +0x150, +0x160). Returns 0 when 089E4EA0 gives a
// negative v0; v0 & 4 returns the unclamped value. Result in f0.
void func_089E5724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), G[16]);
    G[16] = G[4];
    put(rt, frame.at(4u), G[31]);
    put_float(rt, frame.at(0x18u), ctx.fpr[22]);
    put_float(rt, frame.at(0x14u), ctx.fpr[21]);
    put_float(rt, frame.at(0x10u), ctx.fpr[20]);

    call_here(rt, ctx, 0x089E4EA0u);
    G[4] = G[16];
    ctx.fpr[1] = std::bit_cast<float>(0u);
    if (static_cast<std::int32_t>(G[2]) >= 0) {
        G[2] = sext(load16(G[16] + 0x128u), 16);
        ctx.fpr[20] = float_at(rt, G[16] + 0x160u);
        ctx.fpr[1] = std::bit_cast<float>(G[2]);
        ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2]));
        ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0];
        call_here(rt, ctx, 0x089E56D4u);
        G[4] = G[16];
        ctx.fpr[21] = ctx.fpr[0];
        call_here(rt, ctx, 0x089E556Cu);
        G[4] = G[16];
        ctx.fpr[22] = ctx.fpr[0];
        call_here(rt, ctx, 0x089E4EA0u);
        ctx.fpr[0] = std::bit_cast<float>(G[2]);
        ctx.fpr[1] = float_at(rt, G[16] + 0x140u);
        G[2] = word(rt, G[16] + 0x150u);
        ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0])));
        ctx.fpr[0] = float_at(rt, G[16] + 0x160u);
        G[2] &= 4u;
        const bool within = ctx.fpr[21] <= ctx.fpr[22];
        ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]);
        ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[2]);
        ctx.fpr[1] = psp_mul(ctx.fpr[21], ctx.fpr[1]);
        ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0];
        ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[20];
        if (G[2] == 0u) {
            ctx.fpr[0] = std::bit_cast<float>(0u);
            ctx.fpr[2] = ctx.fpr[21] - ctx.fpr[22];
            if (!within) {
                ctx.fpr[0] = float_at(rt, G[16] + 0x148u);
                ctx.fpr[1] = psp_mul(ctx.fpr[2], ctx.fpr[0]);
            } else {
                if (ctx.fpr[0] < ctx.fpr[1]) ctx.fpr[1] = ctx.fpr[0];
                ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[22];
                if (ctx.fpr[0] < ctx.fpr[21]) ctx.fpr[1] = ctx.fpr[21] - ctx.fpr[22];
            }
        }
    }
    ctx.fpr[0] = ctx.fpr[1];
    G[16] = word(rt, frame.at(0u));
    ctx.fpr[22] = float_at(rt, frame.at(0x18u));
    ctx.fpr[21] = float_at(rt, frame.at(0x14u));
    ctx.fpr[20] = float_at(rt, frame.at(0x10u));
}
void func_08A2D840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[20]; put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(8u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(0xCu); call_here(rt, ctx, 0x08A2D338u); G[4] = 0x08CAC2A8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A2D1B8u); G[4] = G[2]; call_here(rt, ctx, 0x08B09658u); G[5] = G[2]; G[6] = frame.at(1u); G[4] = G[19]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(0xCu)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08A395B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[7]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); if (static_cast<std::int32_t>(G[6]) > 0) { G[18] = frame.at(8u); G[4] = G[18]; call_here(rt, ctx, 0x08A391F0u); G[17] = word(rt, frame.at(8u)); if (G[17] == 0u) { G[4] = 0x08CAD378u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CAD34Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[17]; call_here(rt, ctx, 0x08A38D28u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A391F0u); G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) { G[4] = 0x08CAD378u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x20u); G[16] = frame.at(4u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08A63A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CCB980u; put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4] + 0x24u; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); put(rt, G[4], G[2]); for (;;) { G[3] = word(rt, G[17] + 4u); G[2] = word(rt, G[18] + 0x24u); G[2] = G[3] - G[2]; G[2] = sra(G[2], 2); G[5] = G[18]; if (G[2] == 0u) break; G[16] = word(rt, G[3] - 4u); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[3]); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 4u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[2] = word(rt, G[17] + 4u); G[2] -= 4u; put(rt, G[17] + 4u, G[2]); } G[4] = word(rt, G[18] + 0x3Cu); call_here(rt, ctx, 0x08A72B94u); G[4] = G[18] + 0x54u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18] + 0x4Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, G[18] + 0x24u); G[5] = word(rt, G[17] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08C1FBC4u); G[2] = word(rt, G[17] + 8u); G[4] = word(rt, G[18] + 0x24u); G[2] -= G[4]; G[2] = sra(G[2], 2); if (G[4] != 0u) { G[5] = G[2] << 2; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[4] = word(rt, G[18] + 0x1Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[18]; call_here(rt, ctx, 0x08A780B0u); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08A6FD00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); G[16] = word(rt, G[6]); put(rt, frame.at(0x18u), G[18]); G[18] = G[5]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[19] = frame.at(4u); G[4] = G[19]; G[2] = word(rt, G[3] + 0xCu); G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = word(rt, frame.at(4u)); G[2] = word(rt, G[4] - 0xCu); { const bool empty = G[2] == 0u; G[2] = 0x08D70000u; if (!empty) { G[3] = word(rt, G[17] + 0x14u); G[2] = word(rt, G[3] - 4u); G[5] = G[17] + 0x14u; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[5]; call_here(rt, ctx, 0x08B88FF8u); G[3] = word(rt, G[17] + 0x14u); G[4] = word(rt, frame.at(4u)); } G[2] = word(rt, G[4] - 4u); G[16] = G[3] + G[18]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[19]; call_here(rt, ctx, 0x08B88FF8u); G[4] = word(rt, frame.at(4u)); } G[2] = sext(load8(G[4]), 8); store8(G[16], G[2]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D70000u; } } G[16] = G[4] - 0xCu; G[2] = 0x08D74FD0u; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08A8B4E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); put_float(rt, frame.at(0x30u), ctx.fpr[20]); G[16] = word(rt, G[7]); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[4] = word(rt, G[17] + 0x18u); G[5] = word(rt, G[17] + 0x1Cu); call_here(rt, ctx, 0x08B71EC8u); G[16] = word(rt, G[18]); G[4] = 0x08CB1BE8u; ctx.fpr[20] = ctx.fpr[0]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B71EC8u); ctx.fpr[13] = ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08B6728Cu); ctx.fpr[12] = ctx.fpr[0]; call_here(rt, ctx, 0x08B70F28u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A8B098u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); ctx.fpr[20] = float_at(rt, frame.at(0x30u)); } } }
void func_08AA3AF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); G[16] = word(rt, G[6]); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = 0x08CB2BB8u; put(rt, frame.at(0x14u), G[17]); G[17] = G[6]; put(rt, frame.at(0x1Cu), G[31]); put_float(rt, frame.at(0x24u), ctx.fpr[21]); put_float(rt, frame.at(0x20u), ctx.fpr[20]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[17] + 4u); G[4] = 0x08CB2BB8u; ctx.fpr[21] = ctx.fpr[0]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[17] + 8u); G[4] = 0x08CB2BB8u; ctx.fpr[20] = ctx.fpr[0]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[1] = ctx.fpr[20] - ctx.fpr[21]; G[4] = frame.at(0u); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[12] = ctx.fpr[21] + ctx.fpr[0]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); ctx.fpr[21] = float_at(rt, frame.at(0x24u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } } }
// func_08AB3330 (a0 = string object, a1 = source): stores 0x08D74FDC as the object's first word, then repeatedly asks the
// source reader 0x08AB2B50 for a byte and appends its sign-extended value to the string: the buffer's capacity at
// buffer-8 is grown (08B864EC) when it is below length+1 or when the refcount at buffer-4 is positive (shared buffer),
// then the length at buffer-0xC is set and a terminator byte from 0x08CB7430 written after it. Stops at the reader's -1
// or after 0x0A bytes. v0 = the string object.
void func_08AB3330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0u), G[16]);
    put(rt, frame.at(4u), G[17]);
    put(rt, frame.at(8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0x14u), G[21]);
    put(rt, frame.at(0x18u), G[22]);
    put(rt, frame.at(0x1Cu), G[23]);
    put(rt, frame.at(0x20u), G[31]);
    const std::uint32_t source = G[5];
    const std::uint32_t self = G[4];
    put(rt, self, 0x08D74FDCu);
    for (;;) {
        G[4] = source;
        call_here(rt, ctx, 0x08AB2B50u);
        const std::uint32_t value = G[2];
        G[4] = self;
        if (value == 0xFFFFFFFFu) break;
        std::uint32_t buffer = word(rt, self);
        const std::uint32_t length = word(rt, buffer - 0xCu);
        const std::uint32_t needed = length + 1u;
        G[5] = needed;
        if (word(rt, buffer - 8u) < needed || static_cast<std::int32_t>(word(rt, buffer - 4u)) > 0) {
            call_here(rt, ctx, 0x08B864ECu);
            buffer = word(rt, self);
        }
        store8(buffer + word(rt, buffer - 0xCu), sext(value, 8));
        const std::uint32_t grown = word(rt, self);
        put(rt, grown - 4u, 0u);
        put(rt, grown - 0xCu, needed);
        store8(grown + needed, load8(0x08CB7430u));
        if (value == 0xAu) break;
    }
    G[2] = self;
    G[16] = word(rt, frame.at(0u));
    G[17] = word(rt, frame.at(4u));
    G[18] = word(rt, frame.at(8u));
    G[19] = word(rt, frame.at(0xCu));
    G[20] = word(rt, frame.at(0x10u));
    G[21] = word(rt, frame.at(0x14u));
    G[22] = word(rt, frame.at(0x18u));
    G[23] = word(rt, frame.at(0x1Cu));
}
// func_08AB5264 (a0 = self): destructor of the object at a0+0x1C — installs the vtable 0x08CD5798 at self, releases the
// two owned blocks at self+0x2C and self+0x28 (control block at -0xC, guard word 0x08D74FD0; 08B60804 then 08B8542C when
// the refcount call answers <= 0), destroys the vector self+0x1C through 08C2BF24 and frees its storage with 08A5BC54,
// then runs 08A5BB5C on self. v0 = 08A5BB5C's answer.
void func_08AB5264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x20u), G[31]);
    const std::uint32_t self = G[4];
    const std::uint32_t list = self + 0x1Cu;
    put(rt, self, 0x08CD5798u);
    const std::uint32_t first = word(rt, self + 0x2Cu);
    G[5] = 0xFFFFFFFFu;
    G[4] = first - 4u;
    if (first - 0xCu != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = first - 0xCu;
        G[5] = frame.at(2u);
        if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    const std::uint32_t second = word(rt, self + 0x28u);
    G[5] = 0xFFFFFFFFu;
    G[4] = second - 4u;
    if (second - 0xCu != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = second - 0xCu;
        G[5] = frame.at(1u);
        if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    G[4] = word(rt, self + 0x1Cu);
    G[5] = word(rt, list + 4u);
    G[6] = frame.at(0u);
    call_here(rt, ctx, 0x08C2BF24u);
    const std::uint32_t begin = word(rt, self + 0x1Cu);
    G[6] = 4u;
    G[4] = begin;
    G[5] = sra(word(rt, list + 8u) - begin, 2) << 2;
    if (begin != 0u) call_here(rt, ctx, 0x08A5BC54u);
    G[4] = self;
    call_here(rt, ctx, 0x08A5BB5Cu);
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
    G[18] = word(rt, frame.at(0x18u));
    G[19] = word(rt, frame.at(0x1Cu));
}
void func_08AB6564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(8u); call_here(rt, ctx, 0x08AB61DCu); G[4] = 0x08CB4034u; G[16] = word(rt, frame.at(0xCu)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AB5EFCu); G[4] = G[19]; store8(frame.at(2u), G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[6] = 1u; G[7] = frame.at(1u); G[4] = G[20]; G[5] = frame.at(2u); call_here(rt, ctx, 0x08C00AD4u); G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// func_08B4B4A0 (a0 = quaternion [w,x,y,z], a1 = output, a2 = input [x,y,z,w]): rotates the vector a2 by the quaternion's
// vector part into a1 — out[i] = 2*((0.5 - qi^2 - qj^2)*vi + (qi*qj -/+ qk*w)*vj + (qi*qk +/- qj*w)*vk) for the three
// axes, and out[3] = a2[3]. Every product is the PSP's multiply; a leaf.
void func_08B4B4A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float q0 = float_at(rt, G[4]);
    const float q1 = float_at(rt, G[4] + 4u);
    const float q2 = float_at(rt, G[4] + 8u);
    const float q3 = float_at(rt, G[4] + 0xCu);
    const float half = std::bit_cast<float>(0x3F000000u);
    const float q0q1 = psp_mul(q0, q1);
    const float q0q2 = psp_mul(q0, q2);
    const float q0q3 = psp_mul(q0, q3);
    const float q1q2 = psp_mul(q1, q2);
    const float q1q3 = psp_mul(q1, q3);
    const float q2q3 = psp_mul(q2, q3);
    const float q0q0 = psp_mul(q0, q0);
    const float q1q1 = psp_mul(q1, q1);
    const float q2q2 = psp_mul(q2, q2);
    // The vector is read again for each component, after the store of the one before: the output may be the input.
    {
        const float v0 = float_at(rt, G[6]), v1 = float_at(rt, G[6] + 4u), v2 = float_at(rt, G[6] + 8u);
        const float row0 = psp_mul((half - q1q1) - q2q2, v0) + psp_mul(q0q1 - q2q3, v1);
        const float out0 = row0 + psp_mul(q0q2 + q1q3, v2);
        put_float(rt, G[5], out0 + out0);
    }
    {
        const float v0 = float_at(rt, G[6]), v1 = float_at(rt, G[6] + 4u), v2 = float_at(rt, G[6] + 8u);
        const float row1 = psp_mul(q0q1 + q2q3, v0) + psp_mul((half - q2q2) - q0q0, v1);
        const float out1 = row1 + psp_mul(q1q2 - q0q3, v2);
        put_float(rt, G[5] + 4u, out1 + out1);
    }
    {
        const float v0 = float_at(rt, G[6]), v1 = float_at(rt, G[6] + 4u), v2 = float_at(rt, G[6] + 8u);
        const float row2 = psp_mul(q0q2 - q1q3, v0) + psp_mul(q0q3 + q1q2, v1);
        const float out2 = row2 + psp_mul((half - q0q0) - q1q1, v2);
        put_float(rt, G[5] + 8u, out2 + out2);
    }
    put_float(rt, G[5] + 0xCu, float_at(rt, G[6] + 0xCu));
}
// func_08B060E8 (a0 = self, a1 = record, a2 = first vector block, a3 = second vector block; f12 = scale, f13 = cap):
// four dot products through 0x08BBBEC4 — self's vectors +0 / +0xC against the first block's +0x38 / +0x50 and self's
// +0x18 / +0x24 against the second block's +0x38 / +0x50 — summed as (d0 + d1) + (d2 + d3), then the record's field
// +0x30 clamped by f13 and negated, times f12, is the floor: result = min(total * record[+0x2C], -min(field, f13)*f12)
// + total. Float result in f0.
void func_08B060E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0u), G[16]);
    put(rt, frame.at(4u), G[17]);
    put(rt, frame.at(8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    put_float(rt, frame.at(0x24u), ctx.fpr[21]);
    put_float(rt, frame.at(0x28u), ctx.fpr[22]);
    put_float(rt, frame.at(0x2Cu), ctx.fpr[23]);
    put_float(rt, frame.at(0x30u), ctx.fpr[24]);
    const std::uint32_t self = G[4];
    const std::uint32_t record = G[5];
    const std::uint32_t first = G[6];
    const std::uint32_t second = G[7];
    ctx.fpr[24] = ctx.fpr[12];
    ctx.fpr[23] = ctx.fpr[13];

    G[4] = self;
    G[5] = first + 0x38u;
    call_here(rt, ctx, 0x08BBBEC4u);
    ctx.fpr[21] = ctx.fpr[0];
    G[4] = self + 0xCu;
    G[5] = first + 0x50u;
    call_here(rt, ctx, 0x08BBBEC4u);
    ctx.fpr[22] = ctx.fpr[0];
    G[4] = self + 0x18u;
    G[5] = second + 0x38u;
    call_here(rt, ctx, 0x08BBBEC4u);
    ctx.fpr[20] = ctx.fpr[0];
    G[4] = self + 0x24u;
    G[5] = second + 0x50u;
    call_here(rt, ctx, 0x08BBBEC4u);

    const float total = (ctx.fpr[21] + ctx.fpr[22]) + (ctx.fpr[20] + ctx.fpr[0]);
    float limit = float_at(rt, record + 0x30u);
    if (!(limit < ctx.fpr[23])) limit = ctx.fpr[23];
    const float floor_value = psp_mul(-limit, ctx.fpr[24]);
    const float scaled = psp_mul(total, float_at(rt, record + 0x2Cu));
    ctx.fpr[0] = scaled < floor_value ? scaled : floor_value;
    ctx.fpr[0] = ctx.fpr[0] + total;

    G[16] = word(rt, frame.at(0u));
    G[17] = word(rt, frame.at(4u));
    G[18] = word(rt, frame.at(8u));
    G[19] = word(rt, frame.at(0xCu));
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
    ctx.fpr[21] = float_at(rt, frame.at(0x24u));
    ctx.fpr[22] = float_at(rt, frame.at(0x28u));
    ctx.fpr[23] = float_at(rt, frame.at(0x2Cu));
    ctx.fpr[24] = float_at(rt, frame.at(0x30u));
}
// func_08AE4688 (a0 = self, a1 = value kept in the descriptor, t0 = second argument of the first call, t1 = value kept
// at sp+0x14, t2 = switches the final call, a2 = mode, a3 = index): the table at 0x08CDFCC4 is indexed by mode (and by
// index when mode is one of 0x10/0x18/0x20/0x28); a negative entry ends the call with v0 untouched. Otherwise the 0x18
// descriptor at sp — kind 0xC, the a1 value, both table entries — is filled and 0x08AE4120(self, t0) runs over it, its
// result going to sp+0x10 and the t1 value to sp+0x14; then 0x08AE4568(self, sp) when t2 is non-zero, else 0x08AE85E8
// with the self halfword at +0x1A. v0 = that last call's answer.
void func_08AE4688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x40u), G[16]);
    put(rt, frame.at(0x44u), G[17]);
    put(rt, frame.at(0x48u), G[18]);
    put(rt, frame.at(0x4Cu), G[31]);
    const std::uint32_t self = G[4];
    const std::uint32_t mode = G[6];
    const std::uint32_t index = G[7];
    const std::uint32_t arg_t0 = G[8];
    const std::uint32_t arg_t1 = G[9];
    const std::uint32_t arg_switch = G[10];
    const std::uint32_t arg_a1 = G[5];
    const std::uint32_t table = 0x08CDFCC4u;
    const std::uint32_t selected = word(rt, table + (mode << 2));
    G[5] = arg_t0;
    if (static_cast<std::int32_t>(selected) >= 0) {
        const bool first_pair = mode == 0x10u || mode == 0x18u;
        const bool second_pair = mode == 0x20u || mode == 0x28u;
        const std::uint32_t other = first_pair || second_pair ? word(rt, table + (index << 2)) : index;
        ctx.fpr[12] = float_at(rt, 0x08CB612Cu);
        put(rt, frame.at(0u), 0xCu);
        put(rt, frame.at(4u), arg_a1);
        put(rt, frame.at(8u), selected);
        put(rt, frame.at(0xCu), other);
        G[4] = self;
        G[5] = arg_t0;
        call_here(rt, ctx, 0x08AE4120u);
        put(rt, frame.at(0x10u), G[2]);
        G[4] = self;
        G[5] = frame.at(0u);
        put(rt, frame.at(0x14u), arg_t1);
        if (arg_switch != 0u) {
            call_here(rt, ctx, 0x08AE4568u);
        } else {
            G[4] = sext(load16(self + 0x1Au), 16);
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08AE85E8u);
        }
    }
    G[16] = word(rt, frame.at(0x40u));
    G[17] = word(rt, frame.at(0x44u));
    G[18] = word(rt, frame.at(0x48u));
}
// func_08B31FAC (a0 = record whose +4 must be 2, a1 = output records of 0x14 bytes, a2 = count): 0x08C7AEF8 fills
// sp with a list head and sp+4 with the list body — a failure (-1) or an empty list (0) ends at once. Each entry's +4
// goes to the output's first word, then +8..+0xF (a word copy of 8 bytes) and the six bytes at +0x10 follow at +4 and
// +0xC; the walk follows the list and stops after `count` entries. v0 = -1, 0, or the number of entries copied.
void func_08B31FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x1F0u);
    put(rt, frame.at(0x1D0u), G[16]);
    put(rt, frame.at(0x1D4u), G[17]);
    put(rt, frame.at(0x1D8u), G[18]);
    put(rt, frame.at(0x1DCu), G[19]);
    put(rt, frame.at(0x1E0u), G[31]);
    const std::uint32_t count = G[6];
    const std::uint32_t out = G[5];
    std::uint32_t written = 0xFFFFFFFFu;
    if (word(rt, G[4] + 4u) == 2u) {
        put(rt, frame.at(0u), 0u);
        G[4] = frame.at(0u);
        G[5] = 0u;
        call_here(rt, ctx, 0x08C7AEF8u);
        const bool failed = static_cast<std::int32_t>(G[2]) < 0;
        const std::uint32_t head = word(rt, frame.at(0u));
        if (!failed) {
            if (head == 0u) {
                written = 0u;
            } else {
                G[4] = frame.at(0u);
                G[5] = frame.at(4u);
                call_here(rt, ctx, 0x08C7AEF8u);
                const bool failed_second = static_cast<std::int32_t>(G[2]) < 0;
                const std::uint32_t entry = word(rt, frame.at(0u));
                if (failed_second || entry == 0u) {
                    written = 0u;
                } else {
                    std::uint32_t node = entry;
                    std::uint32_t dest = out;
                    std::uint32_t copied = 0u;
                    std::uint32_t first_word = word(rt, node + 4u);
                    for (;;) {
                        put(rt, dest, first_word);
                        G[4] = dest + 4u;
                        G[5] = node + 8u;
                        G[6] = 8u;
                        call_here(rt, ctx, 0x08B7C830u);
                        const std::uint32_t source = node + 0x10u;
                        std::uint32_t value = 0u;
                        for (std::uint32_t i = 0u; i < 4u; ++i) value |= static_cast<std::uint32_t>(load8(source + i)) << (i * 8u);
                        G[5] = dest + 0xCu;
                        for (std::uint32_t i = 0u; i < 4u; ++i) store8(G[5] + i, value >> (i * 8u));
                        store8(dest + 0x10u, load8(source + 4u));
                        store8(dest + 0x11u, load8(source + 5u));
                        copied += 1u;
                        dest += 0x14u;
                        if (copied == count) break;
                        node = word(rt, node);
                        if (node == 0u) break;
                        first_word = word(rt, node + 4u);
                    }
                    written = copied;
                }
            }
        }
    }
    G[2] = written;
    G[16] = word(rt, frame.at(0x1D0u));
    G[17] = word(rt, frame.at(0x1D4u));
    G[18] = word(rt, frame.at(0x1D8u));
    G[19] = word(rt, frame.at(0x1DCu));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_241
} // namespace gt::game

#define HOT241(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_241::name, gt::ReturnKind::kind)
HOT241(0x089C7418u, func_089C7418, Word);
HOT241(0x089E55E4u, func_089E55E4, Float);
HOT241(0x089E5724u, func_089E5724, Float);
// HOT241(0x08A2D840u, func_08A2D840, Word);  // no comparable synthetic case yet
// HOT241(0x08A395B4u, func_08A395B4, Word);  // no comparable synthetic case yet
// HOT241(0x08A63A6Cu, func_08A63A6C, Word);  // no comparable synthetic case yet
// HOT241(0x08A6FD00u, func_08A6FD00, Word);  // no comparable synthetic case yet
// HOT241(0x08A8B4E4u, func_08A8B4E4, Word);  // no comparable synthetic case yet
// HOT241(0x08AA3AF8u, func_08AA3AF8, Word);  // no comparable synthetic case yet
HOT241(0x08AB3330u, func_08AB3330, Word);
HOT241(0x08AB5264u, func_08AB5264, Word);
// HOT241(0x08AB6564u, func_08AB6564, Word);  // no comparable synthetic case yet
HOT241(0x08B4B4A0u, func_08B4B4A0, Word);
HOT241(0x08B060E8u, func_08B060E8, Float);
HOT241(0x08AE4688u, func_08AE4688, Word);
HOT241(0x08B31FACu, func_08B31FAC, Word);
