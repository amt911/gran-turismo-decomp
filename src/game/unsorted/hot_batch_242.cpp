// Hot batch 242: sixty- to sixty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (quaternion products, sorted inserts, pointer-to-member calls and record copies).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_242 {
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

// A guest call with the argument registers set as the original sets them before the jal; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                       std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Scaled (f12 * 0.5) product of two 4-float records, p = a0 and q = a1. Four components go to a temp at sp+8, then
// func_08B4A6A0 is called on the temp (f12 = sp+0) and on p (f12 = sp+4), and func_08B4A890 combines p, p and the temp.
void func_08B4BCC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    G[1] = 0x3F000000u;
    ctx.fpr[0] = std::bit_cast<float>(G[1]);  // 0.5
    ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]);
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t p = G[4];
    const std::uint32_t q = G[5];
    put(rt, frame.at(0x24u), G[17]);
    put(rt, frame.at(0x20u), G[16]);
    put(rt, frame.at(0x28u), G[31]);
    G[17] = p;
    G[16] = q;
    G[4] = frame.at(0u);
    G[5] = frame.at(4u);
    call_here(rt, ctx, 0x08B498ACu);

    const float p0 = float_at(rt, p);
    const float p1 = float_at(rt, p + 4u);
    const float p2 = float_at(rt, p + 8u);
    const float p3 = float_at(rt, p + 0xCu);
    const float q0 = float_at(rt, q);
    const float q1 = float_at(rt, q + 4u);
    const float q2 = float_at(rt, q + 8u);
    const float neg_p0 = -p0;
    put_float(rt, frame.at(8u), (psp_mul(p3, q0) - psp_mul(p1, q2)) + psp_mul(p2, q1));
    put_float(rt, frame.at(0xCu), (psp_mul(p3, q1) + psp_mul(p0, q2)) - psp_mul(p2, q0));
    put_float(rt, frame.at(0x10u), (psp_mul(neg_p0, q1) + psp_mul(p1, q0)) + psp_mul(p3, q2));
    put_float(rt, frame.at(0x14u), (psp_mul(neg_p0, q0) - psp_mul(p1, q1)) - psp_mul(p2, q2));

    const std::uint32_t temp = frame.at(8u);
    ctx.fpr[12] = float_at(rt, frame.at(0u));
    G[16] = temp;
    G[4] = temp;
    call_here(rt, ctx, 0x08B4A6A0u);
    G[4] = G[17];
    ctx.fpr[12] = float_at(rt, frame.at(4u));
    call_here(rt, ctx, 0x08B4A6A0u);
    G[4] = G[17];
    G[5] = G[17];
    G[6] = G[16];
    call_here(rt, ctx, 0x08B4A890u);
    G[17] = word(rt, frame.at(0x24u));
    G[16] = word(rt, frame.at(0x20u));
}
// For each 8-byte record in [a1, a2) (float key at +0, word at +4), compared with the key at a0: a record that is less
// (or equal with a smaller word) is inserted at the output cursor s0 through func_08B92850 (count s4); otherwise the
// cursor just advances past it. Then tail-calls func_08B92DB0 with a1 = the original a1.
void func_08B92E58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t key = ctx.gpr[4];
    const std::uint32_t first = ctx.gpr[5];
    const std::uint32_t last = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x30u);
        put(rt, frame.at(0x1Cu), ctx.gpr[19]);
        put(rt, frame.at(0x18u), ctx.gpr[18]);
        put(rt, frame.at(0x14u), ctx.gpr[17]);
        put(rt, frame.at(0x24u), ctx.gpr[31]);
        put(rt, frame.at(0x20u), ctx.gpr[20]);
        put(rt, frame.at(0x10u), ctx.gpr[16]);
        ctx.gpr[17] = key;  // the callees see s0-s4
        ctx.gpr[18] = first;
        ctx.gpr[19] = last;
        call_set(rt, ctx, 0x08B929A0u, {key, first, last});
        ctx.gpr[2] = first < last ? 1u : 0u;
        if (first < last) {
            const std::uint32_t count = sra(first - key, 3);
            ctx.gpr[20] = count;
            std::uint32_t cursor = first;
            do {
                ctx.gpr[16] = cursor;
                const float value = float_at(rt, cursor);
                const float reference = float_at(rt, key);
                ctx.fpr[0] = reference;
                ctx.fpr[1] = value;
                bool insert = value < reference;
                std::uint32_t tag = 0u;
                if (insert) {
                    tag = word(rt, cursor + 4u);
                } else if (!(reference < value)) {
                    tag = word(rt, cursor + 4u);
                    const std::uint32_t key_tag = word(rt, key + 4u);
                    insert = static_cast<std::int32_t>(tag) < static_cast<std::int32_t>(key_tag);
                    ctx.gpr[2] = insert ? 1u : 0u;
                }
                if (insert) {
                    put(rt, frame.at(4u), tag);
                    put_float(rt, frame.at(0u), value);
                    const std::uint32_t low = word(rt, key);
                    const std::uint32_t high = word(rt, key + 4u);
                    put(rt, cursor, low);
                    put(rt, cursor + 4u, high);
                    ctx.gpr[2] = low;
                    ctx.gpr[3] = high;
                    call_set(rt, ctx, 0x08B92850u, {key, 0u, count, frame.at(0u)});
                }
                cursor += 8u;
                ctx.gpr[2] = cursor < last ? 1u : 0u;
                ctx.gpr[3] = cursor;
            } while (cursor < last);
        }
        ctx.gpr[20] = word(rt, frame.at(0x20u));
        ctx.gpr[19] = word(rt, frame.at(0x1Cu));
        ctx.gpr[18] = word(rt, frame.at(0x18u));
        ctx.gpr[17] = word(rt, frame.at(0x14u));
        ctx.gpr[16] = word(rt, frame.at(0x10u));
    }
    tail_call(ctx, 0x08B92DB0u, {key, first});
}
void func_08BF0784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x38u), G[18]); G[18] = G[5]; put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x34u), G[17]); G[7] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[6]); G[5] = word(rt, G[16] + 0x14u); G[4] = sra(G[7], 1); G[3] = G[7] & 1u; G[4] = G[6] + G[4]; G[2] = G[5]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else { G[4] = sra(G[7], 1); G[4] = G[6] + G[4]; } call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[16] = frame.at(0x10u); G[5] = G[2]; G[17] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[17] + 0x10u); G[4] = frame.at(0u); G[5] = G[16]; put(rt, frame.at(0x20u), G[2]); call_here(rt, ctx, 0x08BEFE64u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
void func_08C0CA90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); G[21] = G[5]; G[5] += 0x40u; put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[3] = word(rt, G[4] + 4u); G[20] = G[4]; if (G[5] != G[3]) { G[2] = G[3] - G[5]; G[19] = sra(G[2], 6); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[21]; G[18] = 0u; do { G[3] = word(rt, G[17] + 8u); ctx.fpr[0] = float_at(rt, G[17] + 0xCu); ctx.fpr[1] = float_at(rt, G[17] + 0x10u); ctx.fpr[2] = float_at(rt, G[17] + 0x14u); ctx.fpr[3] = float_at(rt, G[17] + 0x18u); ctx.fpr[4] = float_at(rt, G[17] + 0x1Cu); G[2] = word(rt, G[17] + 4u); G[4] = G[16] + 0x20u; G[5] = G[17] + 0x20u; put(rt, G[16] + 8u, G[3]); G[18] += 1u; put_float(rt, G[16] + 0xCu, ctx.fpr[0]); put_float(rt, G[16] + 0x10u, ctx.fpr[1]); put_float(rt, G[16] + 0x14u, ctx.fpr[2]); put_float(rt, G[16] + 0x18u, ctx.fpr[3]); put_float(rt, G[16] + 0x1Cu, ctx.fpr[4]); put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x089FB570u); G[4] = G[16] + 0x30u; G[5] = G[17] + 0x30u; call_here(rt, ctx, 0x089FB570u); G[17] += 0x40u; G[16] += 0x40u; } while (G[19] != G[18]); G[3] = word(rt, G[20] + 4u); } } G[4] = G[3] - 0x40u; put(rt, G[20] + 4u, G[4]); G[2] = word(rt, G[3] - 0x40u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); G[2] = G[21]; G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_0884308C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(8u); call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(0xCu)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[5] = G[2] + 0x20u; G[6] = frame.at(1u); G[4] = G[20]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08855B74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(8u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(0xCu)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A6184u); G[5] = G[2]; G[6] = frame.at(1u); G[4] = G[20]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_0880D054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[31]); G[2] = G[5]; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[6]; G[6] = frame.at(1u); put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x10u), G[16]); G[16] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); G[5] = sext(load8(G[5]), 8); G[17] = word(rt, G[4] + 4u); G[4] = G[16]; G[5] ^= 0x2Fu; G[5] = G[5] == 0u ? 1u : 0u; G[5] = G[2] + G[5]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[16]; G[7] = frame.at(8u); G[6] = frame.at(2u); call_here(rt, ctx, 0x089A3348u); G[3] = word(rt, frame.at(4u)); G[17] = G[2]; G[16] = G[3] - 0xCu; G[2] = 0x08D74FD0u; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[6] = word(rt, frame.at(8u)); if (static_cast<std::int32_t>(G[18]) >= 0) { G[2] = G[18] < G[6] ? 1u : 0u; if (G[2] != 0u) { G[6] = G[18]; put(rt, frame.at(8u), G[18]); } } G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x08B79A88u); G[3] = load8(frame.at(2u)); G[4] = G[17]; if (G[3] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = word(rt, frame.at(8u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Calls the pair helpers on the block at sp+4 (func_08AB85F0, func_08AB856C, func_08B77BF4, func_08B71EC8) and the
// word at a0; the second func_08B71EC8 result times 60.0 goes to func_0886B130. Then the block's count word (sp+4, -0xC)
// is checked against the sentinel 0x08D75298 and, if it differs, func_08B60804 and func_08B93554 run on it.
void func_08876C7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t object = ctx.gpr[4];
    const std::uint32_t block = frame.at(4u);
    put(rt, frame.at(0x20u), ctx.gpr[16]);
    put(rt, frame.at(0x30u), ctx.gpr[20]);
    put(rt, frame.at(0x34u), ctx.gpr[31]);
    put(rt, frame.at(0x2Cu), ctx.gpr[19]);
    put(rt, frame.at(0x28u), ctx.gpr[18]);
    put(rt, frame.at(0x24u), ctx.gpr[17]);
    put_float(rt, frame.at(0x40u), ctx.fpr[20]);
    call_set(rt, ctx, 0x08AB85F0u, {block});
    std::uint32_t data = call_set(rt, ctx, 0x08AB856Cu, {block});
    const std::uint32_t firstLow = call_set(rt, ctx, 0x08B77BF4u, {data});
    const std::uint32_t firstHigh = ctx.gpr[3];
    data = call_set(rt, ctx, 0x08AB856Cu, {block});
    const std::uint32_t secondLow = call_set(rt, ctx, 0x08B77BF4u, {data});
    const std::uint32_t secondHigh = ctx.gpr[3];
    call_set(rt, ctx, 0x08B71EC8u, {firstLow, firstHigh});
    const float first = ctx.fpr[0];
    call_set(rt, ctx, 0x08B71EC8u, {secondLow, secondHigh});
    const float scaled = psp_mul(ctx.fpr[0], 60.0f);
    const GuestResult result = call_guest(rt, ctx, 0x0886B130u, {word(rt, object)}, {first, scaled, 0.0f});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    const std::uint32_t text = word(rt, block);
    const std::uint32_t header = text - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    ctx.gpr[3] = text;
    if (header != 0x08D75298u) {
        const std::uint32_t remaining = call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<std::int32_t>(remaining) <= 0) call_set(rt, ctx, 0x08B93554u, {header, frame.at(0u)});
    }
    ctx.gpr[20] = word(rt, frame.at(0x30u));
    ctx.gpr[19] = word(rt, frame.at(0x2Cu));
    ctx.gpr[18] = word(rt, frame.at(0x28u));
    ctx.gpr[17] = word(rt, frame.at(0x24u));
    ctx.gpr[16] = word(rt, frame.at(0x20u));
    ctx.fpr[20] = float_at(rt, frame.at(0x40u));
}
// Shared by func_08978F6C (field 0x174) and func_08979060 (field 0x176). a2 == 0: the object at a0 is looked up through
// func_08978000 and its 16-bit field is passed to func_08A85B1C; a2 == 1: the object is looked up the same way, the
// field's pointer chain is followed (a vtable call at slot 0x3C with a0 = the inner object) and the 16-bit result is
// stored back into the field. Other a2 values only leave v0 = 1.
static void update_object_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::uint32_t field) {
    const std::uint32_t self = G[4];
    const std::uint32_t item = G[7];
    const std::uint32_t out_slot = frame.at(4u);  // sp+4: out parameter of func_08978000
    const std::uint32_t sp_out = frame.at(0u);    // sp+0: out parameter of func_08A85B1C
    if (G[6] == 0u) {
        G[4] = out_slot;
        call_here(rt, ctx, 0x08978000u);
        const std::uint32_t object = word(rt, out_slot);
        if (object == 0u) { G[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[5] = sext(load16(object + field), 16);
        G[4] = sp_out;
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, sp_out);
        if (self != sp_out) { G[4] = self; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = sp_out;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = out_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            G[4] = out_slot;
            call_here(rt, ctx, 0x08978000u);
            const std::uint32_t object = word(rt, out_slot);
            if (object == 0u) { G[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t owner = word(rt, item);
            if (owner == 0u) { G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, owner);
            G[2] = word(rt, G[3] + 0x3Cu);
            G[4] = owner;
            call_here(rt, ctx, G[2]);
            store16(object + field, G[2]);
            G[4] = out_slot;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}

void func_08978F6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    update_object_field(rt, ctx, frame, 0x174u);
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
void func_08979060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    update_object_field(rt, ctx, frame, 0x176u);
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// Sort-like pass over the 16-bit table at a0+0x138 (weights at a0+0xC0, count from func_088D9F80): for k = 1, 2, ...
// while k < that count, k passes each compare the halfword pairs through func_088E9258 and swap them when it says so.
void func_088E9520(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(8u), G[18]);
    put(rt, frame.at(0x14u), G[31]);
    put(rt, frame.at(4u), G[17]);
    put(rt, frame.at(0u), G[16]);
    const std::uint32_t object = G[4];
    const std::uint32_t scale = G[5];
    std::uint32_t k = 1u;
    for (;;) {
        G[4] = object;
        call_here(rt, ctx, 0x088D9F80u);
        G[2] = static_cast<std::int32_t>(k) < static_cast<std::int32_t>(G[2]) ? 1u : 0u;
        if (G[2] == 0u) break;
        if (static_cast<std::int32_t>(k) <= 0) {
            k += 1u;
            continue;
        }
        std::uint32_t offset = k << 1;
        std::uint32_t done = 0u;
        do {
            done += 1u;
            const std::uint32_t table = word(rt, object + 0x138u);
            const std::uint32_t cell = table + offset;
            const std::uint32_t hi = load16(cell - 2u);
            const std::uint32_t lo = load16(cell);
            const std::uint32_t weights = word(rt, object + 0xC0u);
            G[3] = lo;
            G[7] = hi;
            G[4] = weights + (((lo << 7) - (lo << 5) - lo) << 3);
            G[6] = weights + (((hi << 7) - (hi << 5) - hi) << 3);
            G[5] = scale;
            call_here(rt, ctx, 0x088E9258u);
            if (G[2] != 0u) {
                const std::uint32_t swap_at = word(rt, object + 0x138u) + offset;
                const std::uint32_t a = load16(swap_at - 2u);
                const std::uint32_t b = load16(swap_at);
                G[4] = a;
                G[5] = b;
                store16(swap_at, a);
                const std::uint32_t swap_at2 = word(rt, object + 0x138u) + offset;
                G[2] = swap_at2;
                store16(swap_at2 - 2u, b);
            }
            offset -= 2u;
        } while (done != k);
        k += 1u;
    }
    G[20] = word(rt, frame.at(0x10u));
    G[19] = word(rt, frame.at(0xCu));
    G[18] = word(rt, frame.at(8u));
    G[17] = word(rt, frame.at(4u));
    G[16] = word(rt, frame.at(0u));
}
// Scales f12 by f13 and calls func_08B49D7C. Then, from the result f0 and the divisors f21 (span) and f20/f22, it stores
// six floats through a0, a1, a2, a3, t0, t1: a0 and a1 get the two scaled quotients, a2 and a3 get them times 2.0 (k2),
// t0 = 0.3 and t1 = 0.7 (the constants of the asm).
void func_0895EE04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { ctx.fpr[12] = psp_mul(ctx.fpr[13], ctx.fpr[12]); { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[21]); G[21] = G[9]; put(rt, frame.at(0x10u), G[20]); G[20] = G[8]; put(rt, frame.at(0xCu), G[19]); G[19] = G[7]; put(rt, frame.at(8u), G[18]); G[18] = G[6]; put(rt, frame.at(4u), G[17]); G[17] = G[5]; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put_float(rt, frame.at(0x28u), ctx.fpr[22]); ctx.fpr[22] = ctx.fpr[15]; put_float(rt, frame.at(0x24u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[14]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[16]; call_here(rt, ctx, 0x08B49D7Cu); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[0]; G[1] = 0x3E99999Au; ctx.fpr[3] = std::bit_cast<float>(G[1]); ctx.fpr[1] = ctx.fpr[3] / ctx.fpr[21]; G[1] = 0x3FFFFFFFu; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[20] = psp_mul(ctx.fpr[0], ctx.fpr[20]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[22]); ctx.fpr[20] = ctx.fpr[20] / ctx.fpr[21]; ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[21]; ctx.fpr[20] = psp_mul(ctx.fpr[1], ctx.fpr[20]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); put_float(rt, G[16], ctx.fpr[0]); put_float(rt, G[17], ctx.fpr[20]); ctx.fpr[0] = float_at(rt, G[16]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[2]); put_float(rt, G[18], ctx.fpr[0]); G[1] = 0x3F333333u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = float_at(rt, G[17]); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[2]); put_float(rt, G[19], ctx.fpr[1]); put_float(rt, G[20], ctx.fpr[3]); put_float(rt, G[21], ctx.fpr[0]); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); ctx.fpr[22] = float_at(rt, frame.at(0x28u)); ctx.fpr[21] = float_at(rt, frame.at(0x24u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } } }
// Two paths on a2. a2 == 0: looks up the object through func_0897E844 (out block sp+4), calls func_089833AC on
// object + 0xF0, copies the result block (sp+8) through func_08A87EEC, releases it into *a0 (func_08A5BAD8 when a0 differs),
// then releases both blocks. a2 == 1: looks up through func_0897E844 (sp+0), calls the method at slot 0x54 of the
// object held at a3 with a0 = that object, then releases sp+0.
void func_08981E40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t self = G[4];
    const std::uint32_t slot = G[7];
    if (G[6] == 0u) {
        const std::uint32_t lookup = frame.at(4u);
        G[4] = lookup;
        call_here(rt, ctx, 0x0897E844u);
        const std::uint32_t object = word(rt, lookup);
        if (object == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = object + 0xF0u;
        call_here(rt, ctx, 0x089833ACu);
        ctx.fpr[12] = ctx.fpr[0];
        const std::uint32_t copy = frame.at(8u);
        G[4] = copy;
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, copy);
        if (self != copy) { G[4] = self; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = copy;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = lookup;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            const std::uint32_t lookup = frame.at(0u);
            G[4] = lookup;
            call_here(rt, ctx, 0x0897E844u);
            if (word(rt, lookup) == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t holder = word(rt, slot);
            if (holder == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, holder);
            G[2] = word(rt, G[3] + 0x54u);
            G[4] = holder;
            call_here(rt, ctx, G[2]);
            G[4] = lookup;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// Two paths on a2. a2 == 0: looks up the object through func_0898E170 (out block sp+4), calls func_089833AC on
// object + 0x130, copies the result block (sp+8) through func_08A87EEC, releases it into *a0 (func_08A5BAD8 when a0 differs),
// then releases both blocks. a2 == 1: looks up through func_0898E170 (sp+0), calls the method at slot 0x54 of the
// object held at a3 with a0 = that object, then releases sp+0.
void func_0898FC74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t self = G[4];
    const std::uint32_t slot = G[7];
    if (G[6] == 0u) {
        const std::uint32_t lookup = frame.at(4u);
        G[4] = lookup;
        call_here(rt, ctx, 0x0898E170u);
        const std::uint32_t object = word(rt, lookup);
        if (object == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = object + 0x130u;
        call_here(rt, ctx, 0x089833ACu);
        ctx.fpr[12] = ctx.fpr[0];
        const std::uint32_t copy = frame.at(8u);
        G[4] = copy;
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, copy);
        if (self != copy) { G[4] = self; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = copy;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = lookup;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            const std::uint32_t lookup = frame.at(0u);
            G[4] = lookup;
            call_here(rt, ctx, 0x0898E170u);
            if (word(rt, lookup) == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t holder = word(rt, slot);
            if (holder == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, holder);
            G[2] = word(rt, G[3] + 0x54u);
            G[4] = holder;
            call_here(rt, ctx, G[2]);
            G[4] = lookup;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// a2 == 0: looks up the object through func_0899DD60 (out block sp+4), reads its float at +0x138 as f12, calls
// func_08A87EEC on the block at sp+0, copies it into *a0 (func_08A5BAD8 when a0 differs), then releases both blocks.
// a2 == 1: looks up through func_0899DD60, calls the method at slot 0x54 of the object held at a3, and stores f0 into
// the object's float at +0x138; then releases the lookup block.
void func_0899F3D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t self = G[4];
    const std::uint32_t slot = G[7];
    if (G[6] == 0u) {
        const std::uint32_t lookup = frame.at(4u);
        G[4] = lookup;
        call_here(rt, ctx, 0x0899DD60u);
        const std::uint32_t object = word(rt, lookup);
        if (object == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        ctx.fpr[12] = float_at(rt, object + 0x138u);
        const std::uint32_t copy = frame.at(0u);
        G[4] = copy;
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, copy);
        if (self != copy) { G[4] = self; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = copy;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = lookup;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            const std::uint32_t lookup = frame.at(4u);
            G[4] = lookup;
            call_here(rt, ctx, 0x0899DD60u);
            const std::uint32_t object = word(rt, lookup);
            if (object == 0u) { G[4] = 0x08CA496Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t holder = word(rt, slot);
            if (holder == 0u) { G[4] = 0x08CA485Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, holder);
            G[2] = word(rt, G[3] + 0x54u);
            G[4] = holder;
            call_here(rt, ctx, G[2]);
            put_float(rt, object + 0x138u, ctx.fpr[0]);
            G[4] = lookup;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// func_0899F3D4 with other constants:
void func_08978E78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t self = G[4];
    const std::uint32_t slot = G[7];
    if (G[6] == 0u) {
        const std::uint32_t lookup = frame.at(4u);
        G[4] = lookup;
        call_here(rt, ctx, 0x08978000u);
        const std::uint32_t object = word(rt, lookup);
        if (object == 0u) { G[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); }
        ctx.fpr[12] = float_at(rt, object + 0x170u);
        const std::uint32_t copy = frame.at(0u);
        G[4] = copy;
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, copy);
        if (self != copy) { G[4] = self; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = copy;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = lookup;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            const std::uint32_t lookup = frame.at(4u);
            G[4] = lookup;
            call_here(rt, ctx, 0x08978000u);
            const std::uint32_t object = word(rt, lookup);
            if (object == 0u) { G[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t holder = word(rt, slot);
            if (holder == 0u) { G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, holder);
            G[2] = word(rt, G[3] + 0x54u);
            G[4] = holder;
            call_here(rt, ctx, G[2]);
            put_float(rt, object + 0x170u, ctx.fpr[0]);
            G[4] = lookup;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
// When a0 == 1 and a1 == 0xFFFF: func_08A92114 and func_0897D534 on fixed records, then func_08BFDF00 twice on the
// two word pairs at 0x08C8C988 and 0x08C8C980 (copied to the stack as its arguments). Otherwise nothing.
void func_089B5A3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 1u; put(rt, frame.at(0x18u), G[31]); G[3] = G[5]; put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); if (G[4] == G[2]) { G[16] = 0x08CA0000u; G[8] = 0x089B8574u; G[9] = 0x089B581Cu; G[4] = 0x08CF4BECu; G[7] = 0x089B57F8u; G[2] = 0xFFFFu; G[5] = 0x08CA58BCu; G[6] = 0x180u; G[17] = 0x08CF0000u; if (G[3] == G[2]) { call_here(rt, ctx, 0x08A92114u); G[6] = 0x089B86A4u; G[7] = 0x089B7334u; G[5] = 0x08CA58BCu; G[4] = 0x08CF4BDCu; call_here(rt, ctx, 0x0897D534u); G[3] = 0x08C90000u; G[2] = 0x08C8C988u; G[9] = word(rt, G[2] + 4u); G[8] = word(rt, 0x08C8C988u); G[4] = 0x08CF4C18u; G[5] = 0x08CA58C8u; G[6] = frame.at(8u); G[7] = 0x08CF4BDCu; put(rt, frame.at(8u), G[8]); put(rt, frame.at(0xCu), G[9]); call_here(rt, ctx, 0x08BFDF00u); G[3] = 0x08C90000u; G[2] = 0x08C8C980u; G[9] = word(rt, G[2] + 4u); G[8] = word(rt, 0x08C8C980u); G[4] = 0x08CF4C08u; G[5] = 0x08CA58D0u; G[7] = 0x08CF4BDCu; G[6] = frame.at(0u); put(rt, frame.at(0u), G[8]); put(rt, frame.at(4u), G[9]); call_here(rt, ctx, 0x08BFDF00u); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// func_089B5A3C with other constants:
void func_089B93AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 1u; put(rt, frame.at(0x18u), G[31]); G[3] = G[5]; put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); if (G[4] == G[2]) { G[16] = 0x08CA0000u; G[8] = 0x089B9B3Cu; G[9] = 0x089B92DCu; G[4] = 0x08CF4C68u; G[7] = 0x089B92B8u; G[2] = 0xFFFFu; G[5] = 0x08CA5B00u; G[6] = 0x80u; G[17] = 0x08CF0000u; if (G[3] == G[2]) { call_here(rt, ctx, 0x08A92114u); G[6] = 0x089B9D00u; G[7] = 0x089B9CBCu; G[5] = 0x08CA5B00u; G[4] = 0x08CF4C58u; call_here(rt, ctx, 0x0897D534u); G[3] = 0x08C90000u; G[2] = 0x08C8C9E0u; G[9] = word(rt, G[2] + 4u); G[8] = word(rt, 0x08C8C9E0u); G[4] = 0x08CF4C94u; G[5] = 0x08CA5B0Cu; G[6] = frame.at(8u); G[7] = 0x08CF4C58u; put(rt, frame.at(8u), G[8]); put(rt, frame.at(0xCu), G[9]); call_here(rt, ctx, 0x08BFE5C8u); G[3] = 0x08C90000u; G[2] = 0x08C8C9D8u; G[9] = word(rt, G[2] + 4u); G[8] = word(rt, 0x08C8C9D8u); G[4] = 0x08CF4C84u; G[5] = 0x08CA5B14u; G[7] = 0x08CF4C58u; G[6] = frame.at(0u); put(rt, frame.at(0u), G[8]); put(rt, frame.at(4u), G[9]); call_here(rt, ctx, 0x08BFE5C8u); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_242
} // namespace gt::game

#define HOT242(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_242::name, gt::ReturnKind::kind)
HOT242(0x08B4BCC0u, func_08B4BCC0, Word);
HOT242(0x08B92E58u, func_08B92E58, Word);
// HOT242(0x08BF0784u, func_08BF0784, Word);  // no comparable synthetic case yet
// HOT242(0x08C0CA90u, func_08C0CA90, Word);  // no comparable synthetic case yet
// HOT242(0x0884308Cu, func_0884308C, Word);  // no comparable synthetic case yet
// HOT242(0x08855B74u, func_08855B74, Word);  // no comparable synthetic case yet
// HOT242(0x0880D054u, func_0880D054, Word);  // no comparable synthetic case yet
HOT242(0x08876C7Cu, func_08876C7C, Word);
HOT242(0x08978F6Cu, func_08978F6C, Word);
HOT242(0x08979060u, func_08979060, Word);
HOT242(0x088E9520u, func_088E9520, Word);
HOT242(0x0895EE04u, func_0895EE04, Word);
HOT242(0x08981E40u, func_08981E40, Word);
HOT242(0x0898FC74u, func_0898FC74, Word);
HOT242(0x0899F3D4u, func_0899F3D4, Word);
HOT242(0x08978E78u, func_08978E78, Word);
HOT242(0x089B5A3Cu, func_089B5A3C, Word);
HOT242(0x089B93ACu, func_089B93AC, Word);
