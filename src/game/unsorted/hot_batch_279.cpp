// Hot batch 279: sixty-six and sixty-seven-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (tree searches, an insertion sort, constructors, list scans and stream position).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_279 {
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

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08BE5CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u); G[2] -= G[6]; G[19] = sra(G[2], 6); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[3] = word(rt, G[16] + 8u); F[0] = float_at(rt, G[16] + 0xCu); F[1] = float_at(rt, G[16] + 0x10u); F[2] = float_at(rt, G[16] + 0x14u); F[3] = float_at(rt, G[16] + 0x18u); F[4] = float_at(rt, G[16] + 0x1Cu); G[2] = word(rt, G[16] + 4u); G[4] = G[17] + 0x20u; G[5] = G[16] + 0x20u; put(rt, G[17] + 8u, G[3]); G[18] += 1u; put_float(rt, G[17] + 0xCu, F[0]); put_float(rt, G[17] + 0x10u, F[1]); put_float(rt, G[17] + 0x14u, F[2]); put_float(rt, G[17] + 0x18u, F[3]); put_float(rt, G[17] + 0x1Cu, F[4]); put(rt, G[17] + 4u, G[2]); call_here(rt, ctx, 0x089FB570u); G[4] = G[17] + 0x30u; G[5] = G[16] + 0x30u; call_here(rt, ctx, 0x089FB570u); G[16] += 0x40u; G[17] += 0x40u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08BE5988u); G[3] = word(rt, G[20] + 4u); G[2] = G[22] - G[21]; G[2] &= ~0x3Fu; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } } }
void func_08C0C0E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); G[16] = frame.at(8u); G[23] = G[4]; G[4] = G[16]; G[20] = frame.at(4u); G[18] = word(rt, G[6]); G[19] = word(rt, G[6] + 4u); G[22] = word(rt, G[8]); G[21] = word(rt, G[8] + 4u); call_here(rt, ctx, 0x08A69B3Cu); G[4] = 0x24u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08A98220u); G[6] = 0x08B90000u; G[2] = 0x08CCFC48u; G[3] = 0x08B867ACu; put(rt, G[17], G[2]); G[4] = G[16]; G[5] = G[18]; G[2] = G[19]; if (G[18] == G[3] && (G[19] == 0u || G[18] == 0u)) { G[5] = 0x08B867ACu; G[2] = 0u; } put(rt, G[17] + 0x18u, G[2]); put(rt, G[17] + 0x14u, G[5]); put(rt, G[17] + 0x20u, G[21]); put(rt, G[17] + 0x1Cu, G[22]); call_here(rt, ctx, 0x08A69D68u); G[4] = G[20]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[23]; G[5] = G[20]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, frame.at(0x10u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); }  } }
void func_08C15B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); G[16] = frame.at(8u); G[23] = G[4]; G[4] = G[16]; G[20] = frame.at(4u); G[18] = word(rt, G[6]); G[19] = word(rt, G[6] + 4u); G[22] = word(rt, G[8]); G[21] = word(rt, G[8] + 4u); call_here(rt, ctx, 0x08A69B3Cu); G[4] = 0x24u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08A98220u); G[6] = 0x08B90000u; G[2] = 0x08CD0398u; G[3] = 0x08B867ACu; put(rt, G[17], G[2]); G[4] = G[16]; G[5] = G[18]; G[2] = G[19]; if (G[18] == G[3] && (G[19] == 0u || G[18] == 0u)) { G[5] = 0x08B867ACu; G[2] = 0u; } put(rt, G[17] + 0x18u, G[2]); put(rt, G[17] + 0x14u, G[5]); put(rt, G[17] + 0x20u, G[21]); put(rt, G[17] + 0x1Cu, G[22]); call_here(rt, ctx, 0x08A69D68u); G[4] = G[20]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[23]; G[5] = G[20]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, frame.at(0x10u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); }  } }
// Key comparison of the tree below: the callee at 0x08B36170 on the two key strings (lengths at -0xC) with the shorter length; its result when
// non-zero, else len(a) - len(b).
s32 key_compare(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 a, u32 b) {
    const u32 len_a = word(rt, a - 0xCu);
    const u32 len_b = word(rt, b - 0xCu);
    ctx.gpr[4] = a;
    ctx.gpr[5] = b;
    ctx.gpr[6] = len_a < len_b ? len_a : len_b;
    call_here(rt, ctx, 0x08B36170u);
    const u32 result = ctx.gpr[2];
    return static_cast<s32>(result != 0u ? result : len_a - len_b);
}
// 0x08C1B84C (a0 = the tree header, a1 = a pointer to the key string): lower bound of the key in the tree at header + 8. A node whose
// key is not below the key (its key string at +0x10, children at +0x8 and +0xC) is the candidate, and the search goes left from it; a
// smaller one goes right. A candidate is kept only when the key is not below it. The header's own sentinel (header + 4) when none.
void func_08C1B84C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 header = ctx.gpr[4];
    const u32 key_ref = ctx.gpr[5];
    const u32 sentinel = header + 4u;
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {31u, 0x2Cu}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    u32 best = sentinel;
    u32 node = word(rt, header + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        while (node != 0u) {
            if (key_compare(rt, ctx, word(rt, node + 0x10u), key) < 0) {
                node = word(rt, node + 0xCu);
            } else {
                best = node;
                node = word(rt, node + 0x8u);
            }
        }
        if (best != sentinel && key_compare(rt, ctx, key, word(rt, best + 0x10u)) < 0) best = sentinel;
    }
    ctx.gpr[2] = best;
}
// 0x08C49038 (a0 = the first int16 of a list, a1 = its end, a2 = a pair {count, base}): insertion sort of the int16 indices in [a0, a1).
// Each index selects a 240-byte record at base + 240 * index; the sort key is the float at +0x98 + 4 * count of that record. An index
// whose key is below the first one's moves to the front (the callee at 0x08B79BAC shifts the sorted run); otherwise the callee at
// 0x08C48FC4 places it, with the pair copied to the stack.
void func_08C49038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[20] = G[5]; G[19] = G[4]; G[23] = word(rt, G[6]); G[22] = word(rt, G[6] + 4u); if (G[5] != G[4]) { G[3] = G[4] + 2u; G[16] = G[3]; if (G[3] != G[5]) { G[21] = G[23] << 2; do { G[18] = sext(load16(G[3]), 16); G[4] = sext(load16(G[19]), 16); G[5] = word(rt, G[22]); G[6] = G[18] << 4; G[2] = G[4] << 8; G[3] = G[18] << 8; G[4] <<= 4; G[3] -= G[6]; G[2] -= G[4]; G[2] = G[5] + G[2]; G[5] += G[3]; G[5] += G[21]; G[2] += G[21]; F[1] = float_at(rt, G[5] + 0x98u); F[0] = float_at(rt, G[2] + 0x98u); G[4] = G[16] - G[19]; G[4] &= ~1u; const bool less = F[1] < F[0]; G[17] = G[16] + 2u; G[6] = G[4]; G[5] = G[19]; G[4] = G[17] - G[4]; if (less) { G[16] = G[17]; call_here(rt, ctx, 0x08B79BACu); store16(G[19], G[18]); } else { G[4] = G[16]; G[5] = G[18]; G[6] = frame.at(0u); G[16] += 2u; put(rt, frame.at(0u), G[23]); put(rt, frame.at(4u), G[22]); call_here(rt, ctx, 0x08C48FC4u); } G[3] = G[16]; } while (G[20] != G[16]); } } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } } }
void func_08873260(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); G[20] = 0x08D75298u; G[19] = G[5] & 0xFFu; G[18] = G[4]; G[17] = G[6]; G[7] = word(rt, G[4] + 0x5Cu); G[4] = frame.at(4u); G[3] = word(rt, G[7] + 0x100u); G[3] = (G[3] & ~8u) | ((G[19] & 1u) << 3); put(rt, G[7] + 0x100u, G[3]); G[7] = G[20] + 0xCu; G[3] = word(rt, G[18] + 0x5Cu); G[2] = G[3] + 0x120u; put(rt, G[3] + 0x120u, 0u); put(rt, G[2] + 0xCu, 0u); put(rt, G[2] + 4u, 0u); put(rt, G[2] + 8u, 0u); bool text = false; if (G[6] != 0u) { G[2] = sext(load8(G[6]), 8); text = G[2] != 0u; } if (text) { G[16] = word(rt, G[18] + 0x5Cu); G[4] = G[6]; call_here(rt, ctx, 0x08B35F60u); G[16] += 0x10Cu; G[4] = G[16]; G[5] = G[17]; G[6] = G[2]; call_here(rt, ctx, 0x08B945C4u); } else { G[5] = word(rt, G[18] + 0x5Cu); put(rt, frame.at(4u), G[7]); G[5] += 0x10Cu; call_here(rt, ctx, 0x08B958A8u); G[2] = word(rt, frame.at(4u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[20]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[4] = G[18] + 0xCu; if (G[19] != 0u) { G[5] = word(rt, G[18] + 0x5Cu); G[5] += 0x120u; call_here(rt, ctx, 0x08AF43D0u); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08884314 (a0 = the object): resets its state. Two blocks at +0x130 and +0xC08 are set up by the callee at 0x0889FBA0 (the first
// one also by 0x088A0BD8, with 0.0 in f12); the words at +0x4C, +0x50 and +0x40..+0x48 are zeroed; the flags word at +0x16EC gets bit 2
// set and its low two bits cleared; the float at +0x16E8 is 1.0; the words at +0x16E0, +0x16E4, +0x16F4 and +0x16F8 are zeroed and
// +0x16F0 is -1. Sixteen rows of 38 bytes at +0x171C hold a zero byte and eighteen halfwords of -1. Four entries get a byte 1 at
// +0xDC4 + 0xB8 k and zero words at +0x16FC + 4 k and +0x170C + 4 k.
void func_08884314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[12] = 0.0f;
    const u32 self = ctx.gpr[4];
    const u32 block = self + 0x130u;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    ctx.gpr[4] = self + 0x54u;
    ctx.gpr[5] = block;
    ctx.gpr[6] = 0u;
    call_here(rt, ctx, 0x088A0BD8u);
    ctx.gpr[4] = block;
    call_here(rt, ctx, 0x0889FBA0u);
    ctx.gpr[4] = self + 0xC08u;
    call_here(rt, ctx, 0x0889FBA0u);

    const u32 flags = (word(rt, self + 0x16ECu) & ~3u) | 4u;
    put_float(rt, self + 0x16E8u, 1.0f);
    put(rt, self + 0x16ECu, flags);
    put(rt, self + 0x16F0u, 0xFFFFFFFFu);
    put(rt, self + 0x16E0u, 0u);
    put(rt, self + 0x16E4u, 0u);
    put(rt, self + 0x16F4u, 0u);
    put(rt, self + 0x16F8u, 0u);

    u32 row = self + 0x171Cu;
    for (u32 r = 0; r < 0x10u; ++r) {
        store8(row, 0u);
        for (u32 k = 0; k < 0x12u; ++k) store16(row + 2u + 2u * k, 0xFFFFu);
        row += 0x26u;
    }
    for (u32 k = 0; k < 3u; ++k) put(rt, self + 0x40u + 4u * k, 0u);
    for (u32 k = 0; k < 4u; ++k) {
        store8(self + 0xDC4u + 0xB8u * k, 1u);
        put(rt, self + 0x16FCu + 4u * k, 0u);
        put(rt, self + 0x170Cu + 4u * k, 0u);
    }
    // The registers the original leaves behind (the return value is v0).
    ctx.gpr[2] = self + 0x2E0u;
    ctx.gpr[3] = 0u;
    ctx.gpr[4] = self + 0x10u;
    ctx.gpr[5] = 1u;
    ctx.gpr[6] = row;
    ctx.gpr[7] = 0u;
}
void func_08890D80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto wsbw = [](std::uint32_t v) { return (v << 24) | ((v << 8) & 0xFF0000u) | ((v >> 8) & 0xFF00u) | (v >> 24); }; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[18] = G[4]; G[20] = G[7]; G[19] = G[6]; G[17] = wsbw(G[5]); G[16] = G[8] & 0xFFu; call_here(rt, ctx, 0x08890CC8u); G[4] = G[18]; call_here(rt, ctx, 0x0888F548u); G[16] = wsbw(G[16]); put(rt, G[2] + 0x64u, G[16]); G[21] = G[2]; put(rt, G[2] + 0xE0u, G[17]); call_here(rt, ctx, 0x08B2DEE4u); G[4] = wsbw(G[3]); G[2] = wsbw(G[2]); put(rt, G[21] + 0x18u, G[4]); G[4] = G[18]; put(rt, G[21] + 0x1Cu, G[2]); call_here(rt, ctx, 0x08890068u); G[4] = G[18]; G[5] = 0u; call_here(rt, ctx, 0x0889095Cu); G[4] = G[19]; G[5] = G[20]; G[16] = word(rt, G[2] + 0xCu); call_here(rt, ctx, 0x088DF13Cu); G[7] = G[2]; G[2] = word(rt, G[2] + 0x7Cu); G[16] = wsbw(G[16]); G[4] = G[16]; G[3] = G[7]; put(rt, G[16] + 0x7Cu, G[2]); G[5] = 0u; G[6] = 0x10u; do { G[2] = word(rt, G[3] + 0x80u); G[5] += 1u; G[3] += 4u; put(rt, G[4] + 0x80u, G[2]); G[4] += 4u; } while (G[5] != G[6]); G[2] = word(rt, G[7] + 0x7Cu); G[4] = 0xFFFFFFFFu; G[2] = wsbw(G[2]); put(rt, G[21] + 0x78u, G[2]); G[3] = word(rt, G[7] + 0x7Cu); store16(G[21] + 0x70u, G[4]); G[3] = wsbw(G[3]); put(rt, G[21] + 0x88u, G[3]); G[18] = word(rt, frame.at(0x8u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } } }
// 0x08893054 (a0 = the object): sets up its tables. Bytes +0 = 0, +1 = 1, +2 = 2, +3 = 1 and a call at 0x08B28DCC on +4; the words at
// +0x30 and +0x34 are zeroed. Four rounds from +0x38, each moving on 0x3E8 bytes: three records of 0x14C bytes go to 0x08893AC8, then
// the three 0x14C-byte blocks at the round's start, +0x14C and +0x298 are zeroed (0x08B36018). Then 0x08892BA4 runs on +0xFD8 and
// on the two next records, 0x26D0 bytes apart; finally a word at +0x8460, a byte at +0x8448 and words at +0x844C..+0x845C are cleared.
void func_08893054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    store8(self + 2u, 2u);
    store8(self + 3u, 1u);
    store8(self + 0u, 0u);
    store8(self + 1u, 1u);
    ctx.gpr[4] = self + 4u;
    call_here(rt, ctx, 0x08B28DCCu);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);

    u32 round = self + 0x38u;
    for (u32 n = 4u; n != 0u; --n) {
        u32 record = round;
        for (u32 k = 3u; k != 0u; --k) {
            ctx.gpr[4] = record;
            call_here(rt, ctx, 0x08893AC8u);
            record += 0x14Cu;
        }
        ctx.gpr[4] = round;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x14Cu;
        call_here(rt, ctx, 0x08B36018u);
        ctx.gpr[4] = round + 0x14Cu;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x14Cu;
        call_here(rt, ctx, 0x08B36018u);
        ctx.gpr[4] = round + 0x298u;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x14Cu;
        call_here(rt, ctx, 0x08B36018u);
        round += 0x3E8u;
    }

    u32 cursor = self + 0xFD8u;
    u32 left = 2u;
    do {
        ctx.gpr[4] = cursor;
        call_here(rt, ctx, 0x08892BA4u);
        left -= 1u;
        cursor += 0x26D0u;
    } while (left != 0xFFFFFFFFu);

    put(rt, self + 0x8460u, 0u);
    store8(self + 0x8448u, 0u);
    put(rt, self + 0x844Cu, 0u);
    put(rt, self + 0x8450u, 0u);
    put(rt, self + 0x8454u, 0u);
    put(rt, self + 0x8458u, 0u);
    put(rt, self + 0x845Cu, 0u);
    ctx.gpr[2] = self + 0x10000u;
}
// func_08893054 with other constants:
void func_08893884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    store8(self + 2u, 2u);
    store8(self + 3u, 1u);
    store8(self + 0u, 0u);
    store8(self + 1u, 1u);
    ctx.gpr[4] = self + 4u;
    call_here(rt, ctx, 0x08B28DCCu);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);

    u32 round = self + 0x38u;
    for (u32 n = 4u; n != 0u; --n) {
        u32 record = round;
        for (u32 k = 3u; k != 0u; --k) {
            ctx.gpr[4] = record;
            call_here(rt, ctx, 0x08893AC8u);
            record += 0x14Cu;
        }
        ctx.gpr[4] = round;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x14Cu;
        call_here(rt, ctx, 0x08B36018u);
        ctx.gpr[4] = round + 0x14Cu;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x14Cu;
        call_here(rt, ctx, 0x08B36018u);
        ctx.gpr[4] = round + 0x298u;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x14Cu;
        call_here(rt, ctx, 0x08B36018u);
        round += 0x3E8u;
    }

    u32 cursor = self + 0xFD8u;
    u32 left = 2u;
    do {
        ctx.gpr[4] = cursor;
        call_here(rt, ctx, 0x08892BA4u);
        left -= 1u;
        cursor += 0x26D0u;
    } while (left != 0xFFFFFFFFu);

    put(rt, self + 0x8460u, 0u);
    store8(self + 0x8448u, 0u);
    put(rt, self + 0x844Cu, 0u);
    put(rt, self + 0x8450u, 0u);
    put(rt, self + 0x8454u, 0u);
    put(rt, self + 0x8458u, 0u);
    put(rt, self + 0x845Cu, 0u);
    ctx.gpr[2] = self + 0x10000u;
}
// 0x088A386C (a0 = the object, a1 = a flag, a2 = a value passed on as a3): when the flag is set, the object's sub-object at +0x18 gives
// four floats (0x08955260, 0x0895526C, 0x08955284 and 0x08955284 after a first call to 0x08955290) that form the vector f12-f15 of a call to
// 0x088AAAE0 on +0x270 with a stack buffer; then 0x088A8420 on +0x318, and 0x088A7C14 on +0x318 with the flag and the result of 0x088AA758
// on +0x270. When 0x088A3844 on the object returns zero, 0x088AA744 on +0x270 and 0x088A82F8 on +0x318 (+0x20, the value as a3) follow.
void func_088A386C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[19] = G[5]; G[5] = frame.at(0u); G[20] = G[6]; G[18] = G[4] + 0x318u; G[17] = G[4] + 0x270u; G[16] = G[4]; put_float(rt, frame.at(0x38u), F[22]); put_float(rt, frame.at(0x34u), F[21]); put_float(rt, frame.at(0x30u), F[20]); if (G[19] != 0u) { G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x08955290u); G[4] = word(rt, G[16] + 0x18u); call_here(rt, ctx, 0x08955260u); G[4] = word(rt, G[16] + 0x18u); F[22] = F[0]; call_here(rt, ctx, 0x08955284u); G[4] = word(rt, G[16] + 0x18u); F[21] = F[0]; call_here(rt, ctx, 0x0895526Cu); F[20] = F[0]; G[4] = word(rt, G[16] + 0x18u); call_here(rt, ctx, 0x08955284u); F[15] = F[0]; F[12] = F[22]; F[13] = F[21]; F[14] = F[20]; G[5] = frame.at(0u); G[4] = G[17]; call_here(rt, ctx, 0x088AAAE0u); G[4] = G[18]; call_here(rt, ctx, 0x088A8420u); G[4] = G[17]; call_here(rt, ctx, 0x088AA758u); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x088A7C14u); G[4] = G[16]; call_here(rt, ctx, 0x088A3844u); G[4] = G[17]; if (G[2] == 0u) { call_here(rt, ctx, 0x088AA744u); G[6] = G[2]; G[4] = G[18]; G[5] = G[16] + 0x20u; G[7] = G[20]; call_here(rt, ctx, 0x088A82F8u); } } F[22] = float_at(rt, frame.at(0x38u)); F[21] = float_at(rt, frame.at(0x34u)); F[20] = float_at(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } } }
// 0x08952A5C (a0 = the object, a1 = a record of four floats then a kind word): resets the sub-object at +0x8 (the halfword at +0x500 moves
// to +0x502 and +0x500 is cleared; bytes +0x50A, +0x50E, +0x50F cleared), calls 0x089525EC, stores the record's floats at +0x520, +0x530,
// +0x534 and +0x538, calls 0x089567B4 (f12 = the record's second float), stores +0x510 = 0 and +0x53C, sets +0x510 to 1 when the kind is 2
// and +0x512 to 1 when the kind is 1, then calls 0x08952550 on the +0x520 float and stores it at +0x51C and that result times 0.6667 at
// +0x518. Finally 0x0894FE10 fills three stack floats, the first of which is stored at +0x560.
void func_08952A5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}, {52u, 0x20u}});
    const u32 sub = word(rt, self + 8u);
    ctx.gpr[16] = sub;
    ctx.gpr[17] = src;
    ctx.gpr[18] = self;

    const u32 old = load16(sub + 0x500u);
    store8(sub + 0x50Fu, 0u);
    store16(sub + 0x502u, old);
    store8(sub + 0x50Eu, 0u);
    store8(sub + 0x50Au, 0u);
    store16(sub + 0x500u, 0u);
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, 0x089525ECu);

    put_float(rt, sub + 0x520u, float_at(rt, src + 8u));
    put_float(rt, sub + 0x530u, float_at(rt, src));
    put_float(rt, sub + 0x534u, float_at(rt, src));
    put_float(rt, sub + 0x538u, float_at(rt, src + 4u));
    ctx.fpr[12] = float_at(rt, src + 4u);
    call_here(rt, ctx, 0x089567B4u);

    store8(sub + 0x510u, 0u);
    put_float(rt, sub + 0x53Cu, float_at(rt, src + 0xCu));
    u32 kind = word(rt, src + 0x10u);
    if (kind == 2u) {
        store8(sub + 0x510u, 1u);
        kind = word(rt, src + 0x10u);
    }
    if (kind == 1u) store8(sub + 0x512u, kind);

    const float first = float_at(rt, sub + 0x520u);
    ctx.fpr[12] = first;
    call_here(rt, ctx, 0x08952550u);
    const float scaled = ctx.fpr[0] * std::bit_cast<float>(0x3F2AACDAu);
    ctx.fpr[12] = 0.0f;
    put_float(rt, sub + 0x51Cu, first);
    put_float(rt, sub + 0x518u, scaled);

    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[7] = frame.at(8u);
    ctx.gpr[8] = frame.at(0xCu);
    call_here(rt, ctx, 0x0894FE10u);
    put_float(rt, sub + 0x560u, float_at(rt, frame.at(4u)));
}
// 0x0899D908 (a0 = the object): initialises it. 0x089A2528 runs first; word +0 gets 0x08CCB5F8 and +0x38 gets 0x08CCB850; the flags word at
// +0x13C gets bits 0-1 set and bits 2-6 cleared; floats: +0x130 = 100.0, +0x134 = 1.0, +0x120/+0x124/+0x12C/+0x138/+0x140/+0x148/+0x144/+0x150/
// +0x14C = 0.0, +0x128 = 100.0; words +0x154, +0x158, +0x15C cleared. Four vectors at +0x160..+0x16C go to 0x08A76AA0 (zero argument) and
// 0x0896A9C4 runs on the object with 256.0 and 24.0 on the stack. Last, bit 17 is set in +0xE0 and bit 0 cleared in +0x110.
void func_0899D908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x089A2528u);

    put(rt, self, 0x08CCB5F8u);
    put(rt, self + 0x38u, 0x08CCB850u);
    u32 flags = word(rt, self + 0x13Cu) | 3u;
    flags &= ~(0x1Fu << 2);
    put(rt, self + 0x13Cu, flags);
    put_float(rt, self + 0x130u, 100.0f);
    put_float(rt, self + 0x134u, 1.0f);
    put_float(rt, self + 0x120u, 0.0f);
    put_float(rt, self + 0x124u, 0.0f);
    put_float(rt, self + 0x128u, 100.0f);
    put_float(rt, self + 0x12Cu, 0.0f);
    put_float(rt, self + 0x138u, 0.0f);
    put_float(rt, self + 0x140u, 0.0f);
    put_float(rt, self + 0x148u, 0.0f);
    put_float(rt, self + 0x144u, 0.0f);
    put_float(rt, self + 0x150u, 0.0f);
    put_float(rt, self + 0x14Cu, 0.0f);
    put(rt, self + 0x154u, 0u);
    put(rt, self + 0x158u, 0u);
    put(rt, self + 0x15Cu, 0u);

    ctx.gpr[4] = self + 0x160u;
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = self + 0x164u;
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = self + 0x168u;
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = self + 0x16Cu;
    call_here(rt, ctx, 0x08A76AA0u);

    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = frame.at(4u);
    ctx.gpr[8] = frame.at(0u);
    put_float(rt, frame.at(4u), 256.0f);
    put_float(rt, frame.at(0u), 24.0f);
    call_here(rt, ctx, 0x0896A9C4u);

    const u32 with_bit = word(rt, self + 0xE0u) | 0x20000u;
    const u32 cleared = word(rt, self + 0x110u) & ~1u;
    put(rt, self + 0x110u, cleared);
    put(rt, self + 0xE0u, with_bit);
    ctx.gpr[2] = cleared;
    ctx.gpr[3] = 0x20000u;
    ctx.gpr[4] = with_bit;
}
// 0x089AAB80 (a0 = the object, a1 = a pointer or null): 0x089AA48C runs on both; when a1 is not null, 0x089A3130 runs on it and its result
// replaces the first. The result then feeds 0x08969B98 (when non-zero) or a 0x10-byte stack record taken from the object at +0xA0 (its
// first float goes to the record only when the record's address differs from +0xA0). The two floats of the record move halfway to the
// result (f0 + 0.5 * f2 and f1 + 0.5 * f0 in the asm's order) and go to 0x089A8A78; the object's +0xE4 and +0xE8 then take them and
// 0x08B3457C runs on the constant 0x08CF4A2C.
void func_089AAB80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 aux = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    ctx.gpr[16] = aux;
    ctx.gpr[17] = self;
    call_here(rt, ctx, 0x089AA48Cu);
    if (aux != 0u) {
        ctx.gpr[4] = aux;
        call_here(rt, ctx, 0x089A3130u);
    }
    ctx.gpr[4] = ctx.gpr[2];
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    ctx.gpr[5] = frame.at(0x10u);
    ctx.gpr[6] = frame.at(0x14u);
    ctx.gpr[7] = frame.at(0x18u);
    ctx.gpr[8] = frame.at(0x1Cu);
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x08969B98u);
    } else if (frame.at(0x10u) != self + 0xA0u) {
        const u32 record = self + 0xA0u;
        put_float(rt, frame.at(0x1Cu), float_at(rt, record + 0xCu));
        put_float(rt, frame.at(0x10u), float_at(rt, self + 0xA0u));
        put_float(rt, frame.at(0x14u), float_at(rt, record + 4u));
        put_float(rt, frame.at(0x18u), float_at(rt, record + 8u));
    }

    const float half = std::bit_cast<float>(0x3F000000u);
    const float w_half = float_at(rt, frame.at(0x1Cu)) * half;
    const float z_half = float_at(rt, frame.at(0x18u)) * half;
    const float y_new = float_at(rt, frame.at(0x14u)) + w_half;
    const float x_new = float_at(rt, frame.at(0x10u)) + z_half;
    put_float(rt, frame.at(4u), y_new);
    put_float(rt, frame.at(0u), x_new);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = frame.at(4u);
    call_here(rt, ctx, 0x089A8A78u);

    ctx.gpr[4] = 0x08CF4A2Cu;
    call_here(rt, ctx, 0x08B344E0u);
    const float fy = float_at(rt, frame.at(4u));
    const float fx = float_at(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CF4A2Cu;
    put_float(rt, self + 0xE8u, fy);
    put_float(rt, self + 0xE4u, fx);
    call_here(rt, ctx, 0x08B3457Cu);
}
// 0x08AAE4E4 (a0 = a value, a1 = a list header: finish at +4, end at +8): recursive insertion into the list. Two temporaries (sp+0xC and
// sp+8) are built from the value by 0x08AAE358; the first one's result decides: when it is not null, the second one's result (null fails
// through 0x08A5BB7C with the literal 0x08CB39A4) is inserted into the list by this function, and its temporary is released (0x08A5B9EC).
// Then the value is copied into a third temporary (sp+4, through 0x08AAE20C), which is pushed at the finish pointer (0x08AAE214; when the
// finish is the end, 0x08C3548C reallocates instead) and the finish moves on by one word; the temporary is released last.
void func_08AAE4E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    const u32 tmp_first = frame.at(0xCu);
    const u32 tmp_second = frame.at(0x8u);
    const u32 tmp_third = frame.at(0x4u);
    const u32 slot = frame.at(0x0u);

    ctx.gpr[4] = tmp_first;
    ctx.gpr[5] = value;
    call_here(rt, ctx, 0x08AAE358u);
    const u32 first = word(rt, tmp_first);
    ctx.gpr[4] = tmp_first;
    call_here(rt, ctx, 0x08A5B9ECu);

    if (first != 0u) {
        ctx.gpr[4] = tmp_second;
        ctx.gpr[5] = value;
        call_here(rt, ctx, 0x08AAE358u);
        const u32 second = word(rt, tmp_second);
        ctx.gpr[4] = 0x08CB39A4u;
        if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = second;
        ctx.gpr[5] = list;
        call_here(rt, ctx, 0x08AAE4E4u);
        ctx.gpr[4] = tmp_second;
        call_here(rt, ctx, 0x08A5B9ECu);
    }

    put(rt, slot, value);
    ctx.gpr[4] = tmp_third;
    ctx.gpr[5] = slot;
    call_here(rt, ctx, 0x08AAE20Cu);

    const u32 finish = word(rt, list + 4u);
    const u32 end = word(rt, list + 8u);
    ctx.gpr[4] = list;
    ctx.gpr[5] = finish;
    ctx.gpr[6] = tmp_third;
    if (finish == end) {
        call_here(rt, ctx, 0x08C3548Cu);
    } else {
        ctx.gpr[4] = finish;
        ctx.gpr[5] = tmp_third;
        u32 next = finish;
        if (finish != 0u) {
            call_here(rt, ctx, 0x08AAE214u);
            next = word(rt, list + 4u);
        }
        put(rt, list + 4u, next + 4u);
    }
    ctx.gpr[4] = tmp_third;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08B19030 (a0 = the object): finds the object's entry in the list at 0x08D688FC (next at +4, text at +8). The object's own 0x08B18FA8
// result is returned when it is not zero. Otherwise key = 0x08B35F60(object), and for each entry with n = 0x08B35F60(text): when n is below
// the key it does not match; when equal, it matches if 0x08B35FD8(text, object) is zero; when above, it matches if the byte before
// text + n - key is ':' and 0x08B35FD8(text + n - key, object) is zero. The matching entry is returned, 0 when none does.
void func_08B19030(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08B18FA8u);
    if (ctx.gpr[2] == 0u) {
        u32 result = 0u;
        const u32 head = word(rt, 0x08D688FCu);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B35F60u);
        const u32 key = ctx.gpr[2];
        if (head != 0u) {
            u32 node = head;
            while (true) {
                const u32 text = word(rt, node + 8u);
                ctx.gpr[4] = text;
                call_here(rt, ctx, 0x08B35F60u);
                const u32 n = ctx.gpr[2];
                bool found = false;
                if (n >= key) {
                    if (n == key) {
                        ctx.gpr[4] = text;
                        ctx.gpr[5] = self;
                        call_here(rt, ctx, 0x08B35FD8u);
                        found = ctx.gpr[2] == 0u;
                    } else {
                        const u32 at = text + n - key;
                        if (signed_byte(rt, at - 1u) == 0x3Au) {
                            ctx.gpr[4] = at;
                            ctx.gpr[5] = self;
                            call_here(rt, ctx, 0x08B35FD8u);
                            found = ctx.gpr[2] == 0u;
                        }
                    }
                }
                if (found) {
                    result = node;
                    break;
                }
                node = word(rt, node + 4u);
                if (node == 0u) break;
            }
        }
        ctx.gpr[2] = result;
    }
}
// 0x08B78F3C (a0 = self, a1 = the handle): a seek position. 0x08B796C4() reads the handle; when its word at +0x38 is
// null, 0x08B796C4() is called again and its result goes to 0x08B78430. The handle's word at +0x28 is the position: null
// writes 0x1D into *self and returns -1. Otherwise 0x08B7807C(handle) prepares it and the flags at +0xC decide: with
// 0x1000 set the position is the word at +0x50; without it the word at +0x1C is passed to the handle's own call at +0x28
// (a1 = 0, a2 = 1) and its result is the position (-1 aborts). With bit 4 the position drops by the words at +4 and, when
// +0x30 is set, +0x3C; with bit 8 it grows by the word at +0 minus the word at +0x10 when the word at +0 is set. The
// position is returned.
void func_08B78F3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 handle = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    ctx.gpr[17] = self;
    ctx.gpr[16] = handle;
    call_set(rt, ctx, 0x08B796C4u, {});
    if (word(rt, ctx.gpr[2] + 0x38u) == 0u) {
        call_set(rt, ctx, 0x08B796C4u, {});
        call_set(rt, ctx, 0x08B78430u, {ctx.gpr[2]});
    }
    if (word(rt, handle + 0x28u) == 0u) {
        ctx.gpr[2] = 0x1Du;
        ctx.gpr[4] = 0xFFFFFFFFu;
        put(rt, self, ctx.gpr[2]);
    } else {
        call_set(rt, ctx, 0x08B7807Cu, {handle});
        u32 flags = load16(handle + 0xCu);
        bool go = true;
        u32 position;
        if ((flags & 0x1000u) != 0u) {
            position = word(rt, handle + 0x50u);
        } else {
            position = word(rt, handle + 0x1Cu);
            const u32 call_result = call_set(rt, ctx, word(rt, handle + 0x28u), {position, 0u, 1u});
            position = call_result;
            if (call_result == 0xFFFFFFFFu) go = false;
            else flags = load16(handle + 0xCu);
        }
        if (go) {
            flags &= 0xFFFFu;
            if ((flags & 4u) != 0u) {
                const u32 delta = word(rt, handle + 4u);
                const u32 extra = word(rt, handle + 0x30u);
                position -= delta;
                if (extra != 0u) position -= word(rt, handle + 0x3Cu);
            } else if ((flags & 8u) != 0u) {
                const u32 base = word(rt, handle);
                if (base != 0u) position += base - word(rt, handle + 0x10u);
            }
        }
        ctx.gpr[4] = position;
    }
    ctx.gpr[2] = ctx.gpr[4];
}
void func_08C01094(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[6]; G[20] = G[4] + 4u; G[19] = G[4]; G[18] = G[7]; G[22] = 1u; if (G[5] == 0u && G[6] != G[20]) { G[22] = 0u; G[4] = word(rt, G[7]); G[2] = word(rt, G[6] + 0x10u); G[16] = word(rt, G[4] - 0xCu); G[5] = G[2]; put(rt, frame.at(0u), G[16]); G[17] = word(rt, G[2] - 0xCu); G[2] = frame.at(4u); G[3] = G[17] < G[16] ? 1u : 0u; if (G[3] == 0u) G[2] = frame.at(0u); put(rt, frame.at(4u), G[17]); G[16] -= G[17]; G[6] = word(rt, G[2]); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; if (static_cast<std::int32_t>(G[16]) < 0) G[22] = 1u; } G[4] = 0x1Cu; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[18]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B88F44u); G[2] = word(rt, G[18] + 4u); G[5] = G[18] + 8u; G[4] = G[16] + 0x18u; put(rt, G[16] + 0x14u, G[2]); call_here(rt, ctx, 0x089BAC2Cu); } G[4] = G[22]; G[6] = G[21]; G[7] = G[20]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[19] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[19] + 0x14u, G[3]); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[22] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x08C42424 (a0 = the first 8-byte entry, a1 = the end, a2 = a pointer to a key word, a3 = a flag kept in the frame): a binary search
// over the entries. Each step compares the middle entry's word with the key through 0x08B35FD8, and then the other way round: below
// it, the search moves right (the entry after the middle); above it, left. When neither holds, the entry splits the range through 0x08C42398
// (result in v0) and 0x08C4230C (result in v1). Without a split, both results are the position where the search ended.
void func_08C42424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 first = ctx.gpr[4];
    const u32 span = ctx.gpr[5] - ctx.gpr[4];
    const u32 fp = ctx.gpr[6];
    const u32 flag = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {19u, 0x2Cu}, {20u, 0x30u}, {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {18u, 0x28u}, {30u, 0x40u}, {31u, 0x44u}});
    store8(frame.at(0x10u), flag);
    s32 count = static_cast<s32>(span) >> 3;
    u32 split_v0 = 0u;
    u32 split_v1 = 0u;
    bool split = false;
    if (count > 0) {
        const u32 key = word(rt, fp);
        while (count > 0) {
            const s32 half = count >> 1;
            const u32 mid = first + static_cast<u32>(half) * 8u;
            const u32 element = word(rt, mid);
            ctx.gpr[4] = element;
            ctx.gpr[5] = key;
            call_here(rt, ctx, 0x08B35FD8u);
            if (static_cast<s32>(ctx.gpr[2]) < 0) {
                first = mid + 8u;
                count = count - half - 1;
                continue;
            }
            ctx.gpr[4] = key;
            ctx.gpr[5] = element;
            call_here(rt, ctx, 0x08B35FD8u);
            if (static_cast<s32>(ctx.gpr[2]) < 0) {
                count = half;
                continue;
            }
            ctx.gpr[4] = first;
            ctx.gpr[5] = mid;
            ctx.gpr[6] = fp;
            ctx.gpr[7] = element;
            call_here(rt, ctx, 0x08C42398u);
            split_v0 = ctx.gpr[2];
            ctx.gpr[4] = mid + 8u;
            ctx.gpr[5] = first + static_cast<u32>(count) * 8u;
            ctx.gpr[6] = fp;
            ctx.gpr[7] = split_v0;
            call_here(rt, ctx, 0x08C4230Cu);
            split_v1 = ctx.gpr[2];
            split = true;
            break;
        }
    }
    if (split) {
        ctx.gpr[2] = split_v0;
        ctx.gpr[3] = split_v1;
    } else {
        ctx.gpr[2] = first;
        ctx.gpr[3] = first;
    }
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_279
} // namespace gt::game

#define HOT279(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_279::name, gt::ReturnKind::kind)
// HOT279(0x08BE5CB8u, func_08BE5CB8, Word);  // no comparable synthetic case yet
// HOT279(0x08C0C0E4u, func_08C0C0E4, Word);  // no comparable synthetic case yet
// HOT279(0x08C15B68u, func_08C15B68, Word);  // no comparable synthetic case yet
HOT279(0x08C1B84Cu, func_08C1B84C, Word);
HOT279(0x08C49038u, func_08C49038, Word);
// HOT279(0x08873260u, func_08873260, Word);  // no comparable synthetic case yet
HOT279(0x08884314u, func_08884314, Word);
// HOT279(0x08890D80u, func_08890D80, Word);  // no comparable synthetic case yet
HOT279(0x08893054u, func_08893054, Word);
HOT279(0x08893884u, func_08893884, Word);
HOT279(0x088A386Cu, func_088A386C, Word);
HOT279(0x08952A5Cu, func_08952A5C, Word);
HOT279(0x0899D908u, func_0899D908, Word);
HOT279(0x089AAB80u, func_089AAB80, Word);
HOT279(0x08AAE4E4u, func_08AAE4E4, Word);
HOT279(0x08B19030u, func_08B19030, Word);
HOT279(0x08B78F3Cu, func_08B78F3C, Word);
// HOT279(0x08C01094u, func_08C01094, Word);  // no comparable synthetic case yet
HOT279(0x08C42424u, func_08C42424, Word);
