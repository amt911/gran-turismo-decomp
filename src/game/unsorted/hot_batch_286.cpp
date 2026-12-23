// Hot batch 286: seventy-three and seventy-four-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (heap sifts, a walk over stream tables, setters and a clamped steering vector).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_286 {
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

void func_08B76150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x1Cu), G[23]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = G[7] << 1; G[18] = G[2] + 1u; G[3] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[8]) ? 1u : 0u; G[23] = G[5]; G[22] = G[4]; G[20] = G[8]; G[19] = G[6]; if (G[3] != 0u) { G[21] = G[7]; while (true) { G[17] = G[18] + 1u; G[5] = G[18] << 2; G[3] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[20]) ? 1u : 0u; G[4] = G[22]; G[16] = G[19] + G[5]; if (G[3] != 0u) { G[5] = word(rt, G[16]); G[6] = word(rt, G[16] + 4u); call_here(rt, ctx, G[23]); G[3] = G[17] << 2; if (static_cast<std::int32_t>(G[2]) < 0) { G[18] = G[17]; G[16] = G[19] + G[3]; } } G[2] = G[21] << 2; G[17] = G[2] + G[19]; G[5] = word(rt, G[17]); G[6] = word(rt, G[16]); G[4] = G[22]; G[21] = G[18]; call_here(rt, ctx, G[23]); G[3] = G[18] << 1; G[3] += 1u; G[18] = G[3]; G[4] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[20]) ? 1u : 0u; if (static_cast<std::int32_t>(G[2]) >= 0) break; G[3] = word(rt, G[17]); G[2] = word(rt, G[16]); put(rt, G[17], G[2]); put(rt, G[16], G[3]); if (G[4] == 0u) break; } } G[18] = word(rt, frame.at(0x8u)); G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[21] = word(rt, frame.at(0x14u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
// 0x08B794F4: walks the record lists hanging off the block a0 (its +0x25C node, then the next node at each node's first word)
// and, when the global block at 0x08CE0E60 is not a0, the global block's lists too. Each node with a count calls the callback
// a1 on every 0x5C-byte entry whose half-word at +0xC is non-zero; the callbacks' results are or-ed into the return value.
void func_08B794F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x18u), G[22]);
    put(rt, frame.at(0x14u), G[21]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x0u), G[16]);
    const u32 block = G[4];
    const u32 callback = G[5];
    G[22] = 0x08CE0000u;
    u32 result = 0u;
    const auto walk = [&](u32 block_base) {
        u32 node = block_base + 0x25Cu;
        while (node != 0u) {
            const u32 count = word(rt, node + 4u);
            if (static_cast<s32>(count - 1u) >= 0) {
                u32 cursor = word(rt, node + 8u);
                u32 index = 0u;
                do {
                    const u32 flag = sext(load16(cursor + 0xCu), 16);
                    G[4] = cursor;
                    index += 1u;
                    cursor += 0x5Cu;
                    if (flag != 0u) {
                        G[16] = cursor;
                        G[17] = index;
                        G[18] = count;
                        G[19] = node;
                        G[20] = result;
                        G[21] = callback;
                        call_here(rt, ctx, callback);
                        result |= G[2];
                    }
                } while (count != index);
            }
            node = word(rt, node);
        }
    };
    if (word(rt, 0x08CE0E60u) != block) walk(block);
    walk(word(rt, 0x08CE0E60u));
    G[2] = result;
    G[22] = word(rt, frame.at(0x18u));
    G[21] = word(rt, frame.at(0x14u));
    G[20] = word(rt, frame.at(0x10u));
    G[19] = word(rt, frame.at(0xCu));
    G[18] = word(rt, frame.at(0x8u));
    G[17] = word(rt, frame.at(0x4u));
    G[16] = word(rt, frame.at(0x0u));
}
void func_08B92850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[31]); G[13] = G[5]; G[2] = G[13] << 1; G[11] = G[6]; G[5] = word(rt, G[7] + 4u); F[0] = float_at(rt, G[7]); G[6] = G[2] + 2u; G[3] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[11]) ? 1u : 0u; put(rt, frame.at(4u), G[5]); G[9] = G[4]; G[7] = G[13]; put_float(rt, frame.at(0u), F[0]); if (G[3] != 0u) { G[12] = G[13]; do { G[8] = G[6] - 1u; G[3] = G[6] << 3; G[2] = G[8] << 3; G[4] = G[2] + G[9]; G[3] += G[9]; F[1] = float_at(rt, G[4]); F[0] = float_at(rt, G[3]); G[5] = G[6]; if (F[0] < F[1]) { G[7] = word(rt, G[4] + 4u); G[5] = G[8]; } else if (F[1] < F[0]) { G[7] = word(rt, G[3] + 4u); G[4] = G[3]; } else { G[7] = word(rt, G[4] + 4u); G[10] = word(rt, G[3] + 4u); G[2] = static_cast<std::int32_t>(G[10]) < static_cast<std::int32_t>(G[7]) ? 1u : 0u; if (G[2] != 0u) G[5] = G[8]; else { G[4] = G[3]; G[7] = G[10]; } } G[4] = word(rt, G[4]); G[3] = G[5] << 1; G[2] = G[12] << 3; G[6] = G[3] + 2u; G[2] += G[9]; G[3] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[11]) ? 1u : 0u; G[12] = G[5]; put(rt, G[2] + 4u, G[7]); put(rt, G[2], G[4]); } while (G[3] != 0u); G[7] = G[5]; } G[5] = G[7]; if (G[11] == G[6]) { G[6] -= 1u; G[2] = G[6] << 3; G[2] += G[9]; G[4] = word(rt, G[2] + 4u); G[5] = word(rt, G[2]); G[3] = G[7] << 3; G[3] += G[9]; put(rt, G[3] + 4u, G[4]); G[7] = G[6]; put(rt, G[3], G[5]); G[5] = G[7]; } G[4] = G[9]; G[7] = frame.at(0u); G[6] = G[13]; call_here(rt, ctx, 0x08B92790u);  }  } } }
void func_08C2E1DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); G[19] = frame.at(4u); G[21] = frame.at(0xCu); G[20] = G[4]; G[18] = G[6]; G[17] = G[5]; G[16] = G[19]; do { G[4] = G[16]; G[16] += 4u; call_here(rt, ctx, 0x08A76AA0u); } while (G[21] != G[16]); G[4] = G[16]; G[4] = frame.at(8u); if (G[19] != G[17]) { G[5] = word(rt, G[17]); G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); G[4] = frame.at(8u); } if (G[4] != G[18]) { G[5] = word(rt, G[18]); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A76AA0u); G[16] = word(rt, G[20] + 4u); if (G[16] == 0u) { G[4] = 0x08CB2328u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[16]); G[4] = G[16]; G[5] = frame.at(0u); G[3] = word(rt, G[2] + 0xCCu); G[6] = 2u; G[7] = G[19]; call_here(rt, ctx, G[3]); G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) { G[4] = 0x08CB2328u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x30u); G[16] = G[21]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] -= 4u; do { G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); const bool more = G[19] != G[16]; G[16] -= 4u; if (!more) break; } while (true); G[2] = G[17]; G[19] = word(rt, frame.at(0x1Cu)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08C4935C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[31]); G[2] = G[5] << 1; G[24] = G[5]; G[5] = G[2] + 2u; G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[13] = G[6]; G[10] = G[4]; G[7] = sext(G[7] & 0xFFFFu, 16); const std::uint32_t extra = word(rt, G[8]); G[25] = word(rt, G[8] + 4u); G[3] = G[24]; if (G[2] != 0u) { G[15] = G[24]; G[9] = G[5]; G[14] = extra << 2; while (true) { G[12] = G[5] - 1u; G[2] = G[5] << 1; G[3] = G[12] << 1; G[3] += G[10]; G[2] += G[10]; G[11] = load16(G[2]); G[8] = load16(G[3]); G[6] = word(rt, G[25]); G[3] = sext(G[11], 16); G[4] = sext(G[8], 16); G[5] = G[3] << 8; G[2] = G[4] << 8; G[3] <<= 4; G[4] <<= 4; G[5] -= G[3]; G[2] -= G[4]; G[2] = G[6] + G[2]; G[6] += G[5]; G[6] += G[14]; G[2] += G[14]; F[1] = float_at(rt, G[6] + 0x98u); F[0] = float_at(rt, G[2] + 0x98u); if (F[1] < F[0]) G[9] = G[12]; else G[8] = G[11]; G[2] = G[9] << 1; G[3] = G[15] << 1; G[5] = G[2] + 2u; G[3] += G[10]; G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[13]) ? 1u : 0u; G[15] = G[9]; store16(G[3], G[8]); if (G[2] == 0u) break; G[9] = G[5]; } G[3] = G[9]; } G[8] = frame.at(0u); if (G[13] == G[5]) { G[5] -= 1u; G[2] = G[5] << 1; G[2] += G[10]; G[4] = load16(G[2]); G[3] <<= 1; G[3] += G[10]; store16(G[3], G[4]); G[3] = G[5]; } G[4] = G[10]; G[5] = G[3]; G[6] = G[24]; put(rt, frame.at(0u), extra); put(rt, frame.at(4u), G[25]); call_here(rt, ctx, 0x08C4929Cu);  }  } } }
void func_08C7240C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x1Cu), G[31]); G[16] = G[4]; G[4] = frame.at(0u); G[17] = G[5]; G[5] = G[16]; G[18] = G[6]; call_here(rt, ctx, 0x08C70314u); G[2] = load8(frame.at(0u)); if (G[2] != 0u) { G[3] = word(rt, G[16]); G[5] = G[17]; G[2] = word(rt, G[3] - 0xCu); G[2] = G[16] + G[2]; G[4] = word(rt, G[2] + 0x78u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x30u); G[6] = G[18]; call_here(rt, ctx, G[2]); if (G[18] != G[2]) { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 1u; call_here(rt, ctx, 0x08C54CFCu); } } G[3] = word(rt, frame.at(4u)); G[2] = word(rt, G[3]); G[4] = word(rt, G[2] - 0xCu); G[3] += G[4]; G[2] = word(rt, G[3] + 0xCu); G[2] &= 0x2000u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B62318u); const bool pending = G[2] != 0u; G[2] = word(rt, frame.at(4u)); if (!pending) { G[3] = word(rt, G[2]); G[4] = word(rt, G[3] - 0xCu); G[2] += G[4]; G[4] = word(rt, G[2] + 0x78u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = 0xFFFFFFFFu; if (G[2] == G[3]) { G[4] = word(rt, frame.at(4u)); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] - 0xCu); G[4] += G[3]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 1u; call_here(rt, ctx, 0x08C54CFCu); } } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); }  } }
// 0x08C79CD0: sets up the object at a0+0xA8 (its vtable word, flag bytes and words, a second vtable word at +0 of a0) with
// the calls at 0x08B65660, 0x08C771D4 and 0x08C54A7C, then 0x08C7835C with a2 | 0x10. The flag passed on to 0x08C54CFC is 0
// when that call returned non-zero, else the object's +0x14 word | 4.
void func_08C79CD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x14u), G[21]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x18u), G[31]);
    const u32 self = G[4];
    const u32 sub = self + 0xA8u;
    const u32 base = self + 4u;
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    G[16] = sub;
    G[17] = self;
    G[18] = base;
    G[19] = a1;
    G[20] = a2;
    G[21] = 0x08CE0000u;
    G[4] = sub;
    call_here(rt, ctx, 0x08B65660u);
    const u32 table = 0x08CDC358u;
    const u32 table_word = word(rt, table + 4u);
    const u32 field_off = word(rt, table_word - 0xCu);
    const u32 field_val = word(rt, table + 8u);
    store8(sub + 0x74u, 0u);
    put(rt, sub + 0x70u, 0u);
    put(rt, self + field_off, field_val);
    put(rt, self, 0x08CDC374u);
    put(rt, sub, 0x08CDC388u);
    store8(sub + 0x75u, 0u);
    put(rt, sub + 0x78u, 0u);
    put(rt, sub + 0x7Cu, 0u);
    put(rt, sub + 0x80u, 0u);
    put(rt, sub + 0x84u, 0u);
    G[4] = base;
    call_here(rt, ctx, 0x08C771D4u);
    G[4] = sub;
    G[5] = base;
    call_here(rt, ctx, 0x08C54A7Cu);
    G[4] = base;
    G[5] = a1;
    G[6] = a2 | 0x10u;
    call_here(rt, ctx, 0x08C7835Cu);
    const bool opened = G[2] != 0u;
    const u32 self_vt = word(rt, self);
    const u32 target = self + word(rt, self_vt - 0xCu);
    G[4] = target;
    G[5] = opened ? 0u : (word(rt, target + 0x14u) | 4u);
    call_here(rt, ctx, 0x08C54CFCu);
    G[16] = word(rt, frame.at(0x0u));
    G[21] = word(rt, frame.at(0x14u));
    G[17] = word(rt, frame.at(0x4u));
    G[20] = word(rt, frame.at(0x10u));
    G[19] = word(rt, frame.at(0xCu));
    G[18] = word(rt, frame.at(0x8u));
}
namespace {
// One reference of the count at `count_address` is dropped; true when it was the last one (the count was 1).
bool drop_count(psprecomp::Runtime &rt, u32 count_address) {
    const u32 count = word(rt, count_address);
    put(rt, count_address, count - 1u);
    return count == 1u;
}
// The release of 0x0887D3BC on the object at `entry`: its +4 count, then on the last reference its +8 method (a0 = entry), then its
// +8 count. True when that was the last reference of the +8 count; the caller then runs the +0xC method.
bool drop_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 entry) {
    if (!drop_count(rt, entry + 4u)) return false;
    ctx.gpr[4] = entry;
    call_here(rt, ctx, word(rt, word(rt, entry) + 0x8u));
    return drop_count(rt, entry + 8u);
}
} // namespace
// 0x0887D3BC: releases the object at +0x54 of a0 (its count at +4, then its +8 and +0xC entries on the last reference), then the
// entry picked by the byte at +0x25 of the table at +0x58 (its count at +8, then the +0xC entry as a tail jump).
void func_0887D3BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0x0u), G[16]);
        put(rt, frame.at(0x4u), G[17]);
        put(rt, frame.at(0x8u), G[31]);

        const u32 object = G[4];
        const u32 first = word(rt, object + 0x54u);
        put(rt, object + 0x50u, 0u);
        put(rt, object + 0x54u, 0u);
        if (first != 0u && drop_object(rt, ctx, first)) {
            G[4] = first;
            call_here(rt, ctx, word(rt, word(rt, first) + 0xCu));
        }

        const u32 table = word(rt, object + 0x58u);
        const u32 offset = 0x10u + (static_cast<u32>(load8(table + 0x25u)) << 3);
        const u32 entry = table + offset;
        const u32 second = word(rt, entry + 0x8u);
        put(rt, entry + 0x4u, 0u);
        put(rt, entry + 0x8u, 0u);
        if (second != 0u && drop_object(rt, ctx, second)) {
            const u32 vtable = word(rt, second);
            G[2] = vtable;
            G[4] = second;
            target = word(rt, vtable + 0xCu);
            G[25] = target;
            tail = true;
        } else {
            G[2] = second != 0u ? 1u : offset;
        }

        G[17] = word(rt, frame.at(0x4u));
        G[16] = word(rt, frame.at(0x0u));
        G[31] = word(rt, frame.at(0x8u));
    }
    if (tail) jump(ctx, target);
}
void func_08937574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x120u); put(rt, frame.at(0x108u), G[18]); put(rt, frame.at(0x104u), G[17]); put(rt, frame.at(0x114u), G[31]); put(rt, frame.at(0x110u), G[20]); put(rt, frame.at(0x10Cu), G[19]); put(rt, frame.at(0x100u), G[16]); G[18] = G[4]; G[4] = frame.at(0u); G[17] = G[5]; G[5] = G[18] + 0xCu; G[20] = 0x08CA0000u; call_here(rt, ctx, 0x08B7BB6Cu); G[3] = G[17] << 2; G[2] = 0x08CDDE40u; G[2] = G[3] + G[2]; G[5] = word(rt, G[2]); G[4] = frame.at(0u); G[19] = G[3] + G[18]; call_here(rt, ctx, 0x08B7B9ACu); G[4] = 0xCu; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08937E04u); G[5] = G[17]; G[4] = G[18]; put(rt, G[19] + 0x8Cu, G[16]); call_here(rt, ctx, 0x08936498u); G[6] = 0x08CA21D0u; G[4] = G[18]; G[5] = frame.at(0u); if (G[2] != 0u) { call_here(rt, ctx, 0x089372C8u); G[5] = G[2]; G[4] = 0x10u; G[16] = G[2]; call_here(rt, ctx, 0x08937AFCu); G[3] = word(rt, G[18] + 8u); G[17] = G[2]; G[2] = 0x08CDDE0Cu; G[3] <<= 2; G[3] += G[2]; G[5] = word(rt, G[3]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B7B9ACu); G[4] = frame.at(0u); G[5] = 0x08CA21D0u; call_here(rt, ctx, 0x08B7B9ACu); G[4] = word(rt, G[19] + 0x8Cu); G[6] = G[17]; G[7] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08937F60u); } else { G[5] = 0x08CA21D0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B7B9ACu); G[4] = word(rt, G[19] + 0x8Cu); G[5] = frame.at(0u); call_here(rt, ctx, 0x08937EBCu); } G[18] = word(rt, frame.at(0x108u)); G[17] = word(rt, frame.at(0x104u)); G[20] = word(rt, frame.at(0x110u)); G[19] = word(rt, frame.at(0x10Cu)); G[16] = word(rt, frame.at(0x100u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_286
} // namespace gt::game

#define HOT286(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_286::name, gt::ReturnKind::kind)
HOT286(0x08B76150u, func_08B76150, Word);
HOT286(0x08B794F4u, func_08B794F4, Word);
HOT286(0x08B92850u, func_08B92850, Word);
// HOT286(0x08C2E1DCu, func_08C2E1DC, Word);  // no comparable synthetic case yet
HOT286(0x08C4935Cu, func_08C4935C, Word);
// HOT286(0x08C7240Cu, func_08C7240C, Word);  // no comparable synthetic case yet
HOT286(0x08C79CD0u, func_08C79CD0, Word);
HOT286(0x0887D3BCu, func_0887D3BC, Word);
// HOT286(0x08937574u, func_08937574, Word);  // no comparable synthetic case yet
