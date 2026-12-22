// Hot batch 250: sixty-six- and sixty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and
// verified by synthetic cases (variable-length reads, stream reads, destructors and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_250 {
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

// Runs the init chain 08B5DE48 and 08C7A888 and stores the second result at 0x08D6E134; swaps the word at 0x08D6E120 for the
// word at *a1 around the 08B5C4B0 / 08C73E84 pair, tears down a block through 08B79794 and 08C74884 when the checks ask for it, then
// 08C7A8A8 and 08B5C14C. Returns a0 (the item).
void func_08B5DF40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); G[21] = 0x08D70000u; put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x18u), G[18]); G[18] = 0x08D70000u; put(rt, frame.at(0x10u), G[16]); G[16] = G[5]; put(rt, frame.at(0x14u), G[17]); call_here(rt, ctx, 0x08B5DE48u); call_here(rt, ctx, 0x08C7A888u); put(rt, 0x08D6E134u, G[2]); G[5] = 1u; G[20] = word(rt, 0x08D6E120u); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08B6085Cu); G[2] = word(rt, G[16]); G[17] = frame.at(4u); G[5] = G[16]; put(rt, 0x08D6E120u, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08B5C4B0u); G[5] = 0x08CB57CCu; G[4] = G[17]; call_here(rt, ctx, 0x08C73E84u); if (G[2] != 0u) { G[5] = word(rt, frame.at(4u)); G[4] = 0u; call_here(rt, ctx, 0x08B79794u); } G[4] = word(rt, frame.at(4u)); G[2] = 0x08D77498u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08C74884u); } } G[4] = word(rt, 0x08D6E134u); call_here(rt, ctx, 0x08C7A8A8u); G[5] = G[20]; G[4] = G[19]; call_here(rt, ctx, 0x08B5C14Cu); G[2] = G[19]; G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Work-list loop: scans the entry at a1 with 08B7394C (0 or 5 continue to the step callback at item+0xC with a1 0xA / 0x1A; other values
// return 2). The callback result is 0 when it passes; then the 0x9B0 callback runs, returns 7 or the value itself when it is 7 or not 8,
// and loops back to 08B75204 when it is 8 or there is none. Returns the scan or 2 (see the asm for each exit).
void func_08B753BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xA00u); put(rt, frame.at(0x9ECu), G[23]); G[23] = 7u; put(rt, frame.at(0x9E8u), G[22]); G[22] = 8u; put(rt, frame.at(0x9E4u), G[21]); G[21] = 5u; put(rt, frame.at(0x9D8u), G[18]); G[18] = G[5]; put(rt, frame.at(0x9D4u), G[17]); G[17] = G[4]; put(rt, frame.at(0x9F0u), G[31]); put(rt, frame.at(0x9E0u), G[20]); put(rt, frame.at(0x9DCu), G[19]); put(rt, frame.at(0x9D0u), G[16]); G[20] = word(rt, G[4] + 0xCu); G[19] = word(rt, G[4] + 0x10u); G[4] = G[18]; for (;;) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B7394Cu); G[16] = G[2]; G[8] = G[17]; G[9] = G[18]; G[10] = G[19]; G[4] = 1u; G[5] = 0xAu; if (G[2] != 0u) { if (G[2] != G[21]) goto two; G[5] = 0x1Au; } G[6] = word(rt, G[17]); G[7] = word(rt, G[17] + 4u); call_here(rt, ctx, G[20]); G[8] = G[17]; G[9] = G[18]; G[4] = 1u; G[5] = 0xAu; if (G[2] != 0u) goto two; G[2] = word(rt, frame.at(0x9B0u)); if (G[16] == G[21]) goto done; if (G[2] != 0u) { G[6] = word(rt, G[17]); G[7] = word(rt, G[17] + 4u); call_here(rt, ctx, G[2]); G[16] = G[2]; if (G[2] == G[23]) goto done; G[16] = 2u; if (G[2] != G[22]) goto done; } G[4] = G[18]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B75204u); G[4] = G[18]; } two: G[16] = 2u; done: G[2] = G[16]; G[23] = word(rt, frame.at(0x9ECu)); G[22] = word(rt, frame.at(0x9E8u)); G[21] = word(rt, frame.at(0x9E4u)); G[20] = word(rt, frame.at(0x9E0u)); G[19] = word(rt, frame.at(0x9DCu)); G[18] = word(rt, frame.at(0x9D8u)); G[17] = word(rt, frame.at(0x9D4u)); G[16] = word(rt, frame.at(0x9D0u)); } } }
// Copies the 16-bit ids from a1 up to a2 through the matcher 089063A8 (owner record at the input's word 3, table at word 2, stream at
// word 1); each match goes through 08BD32A8 and then 08906304 / 08AF2978 with the matched entry. Writes the output record at a0 and
// returns it. The input record (a3) supplies the four words that are stored back.
void func_08BD32F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); G[2] = word(rt, G[7]); put(rt, frame.at(0x40u), G[30]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x2Cu), G[19]); G[30] = word(rt, G[7] + 0x10u); G[19] = word(rt, G[7] + 0xCu); G[22] = word(rt, G[7] + 4u); G[21] = word(rt, G[7] + 8u); put(rt, frame.at(0x3Cu), G[23]); G[23] = G[6]; put(rt, frame.at(0x30u), G[20]); G[20] = G[4]; put(rt, frame.at(0x28u), G[18]); G[18] = G[5]; put(rt, frame.at(0x44u), G[31]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x10u), G[2]); for (;;) { G[4] = G[19]; if (G[18] == G[23]) break; G[17] = load16(G[18]); G[5] = G[21]; G[6] = G[17]; call_here(rt, ctx, 0x089063A8u); G[18] += 2u; G[4] = G[22]; G[5] = frame.at(0u); if (G[2] == 0u) continue; store16(frame.at(0u), G[17]); call_here(rt, ctx, 0x08BD32A8u); G[16] = G[2]; G[5] = word(rt, G[19] + 0x30u); G[3] = G[17] << 4; G[2] = G[17] << 6; G[2] -= G[3]; G[5] += G[2]; G[4] = G[30]; G[5] += 4u; call_here(rt, ctx, 0x08906304u); ctx.fpr[12] = ctx.fpr[0]; G[4] = word(rt, frame.at(0x10u)); G[5] = G[16]; call_here(rt, ctx, 0x08AF2978u); } put(rt, G[20] + 0x10u, G[30]); G[2] = G[20]; put(rt, G[20] + 4u, G[22]); G[3] = word(rt, frame.at(0x10u)); put(rt, G[20] + 8u, G[21]); put(rt, G[20], G[3]); put(rt, G[20] + 0xCu, G[19]); G[30] = word(rt, frame.at(0x40u)); G[23] = word(rt, frame.at(0x3Cu)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// Tears down the object at a0: stamps its vtable word 0x08CC5FC0, runs the destructor chains of the two sub-tables (0x2E8 / 0x2BC and
// 0x238, three 0x2C-byte entries each, each called through its first word with the entry address), stamps the 0x08CC6130 slot words
// and calls 08925F98, then tail-jumps to 08B64654 with a0 = the object.
void func_08BDD558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5FC0u; put(rt, frame.at(0x10u), G[20]); G[20] = G[4] + 0x264u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, G[4], G[2]); if (G[20] != 0u) { G[17] = G[4] + 0x2E8u; G[2] = G[16] + 0x1E0u; if (G[20] == G[17]) goto second; G[18] = G[4] + 0x2BCu; G[19] = 3u; G[2] = word(rt, G[18]); for (;;) { G[17] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[17]; G[18] -= 0x2Cu; call_here(rt, ctx, G[3]); if (G[19] == 0u) break; G[2] = word(rt, G[18]); } } G[2] = G[16] + 0x1E0u; second: if (G[2] != 0u) { G[17] = G[20]; if (G[2] != G[20]) { G[18] = G[16] + 0x238u; G[19] = 3u; G[2] = word(rt, G[18]); for (;;) { G[17] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[17]; G[18] -= 0x2Cu; call_here(rt, ctx, G[3]); if (G[19] == 0u) break; G[2] = word(rt, G[18]); } } } G[2] = 0x08CC6130u; G[4] = G[16]; put(rt, G[16] + 0x10u, G[2]); put(rt, G[16] + 0x1A0u, G[2]); put(rt, G[16] + 0x174u, G[2]); put(rt, G[16] + 0x144u, G[2]); put(rt, G[16] + 0x118u, G[2]); put(rt, G[16] + 0xECu, G[2]); put(rt, G[16] + 0xC0u, G[2]); put(rt, G[16] + 0x94u, G[2]); put(rt, G[16] + 0x68u, G[2]); put(rt, G[16] + 0x3Cu, G[2]); call_here(rt, ctx, 0x08925F98u); G[4] = G[16]; G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B64654u); } }
// Picks the best-fitting record of the list at a0+8 (the link is the word at +0xC for a smaller key, +8 for a larger one; the key is
// the record's word at +0x10 compared through 08B36170 against the record at a1). Returns the chosen node, or a0+4 (the list head)
// when no node fits.
void func_08C00EB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {31u, 0x2Cu}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 pair = ctx.gpr[5];
    const u32 head = ctx.gpr[4] + 4u;
    u32 node = word(rt, ctx.gpr[4] + 8u);
    u32 best = head;
    if (node != 0u) {
        const u32 ref = word(rt, pair);
        for (;;) {
            const u32 target = word(rt, node + 0x10u);
            const u32 a = word(rt, target - 0xCu);
            const u32 b = word(rt, ref - 0xCu);
            ctx.gpr[4] = target;
            ctx.gpr[5] = ref;
            ctx.gpr[6] = b < a ? b : a;
            call_here(rt, ctx, 0x08B36170u);
            u32 diff = a - b;
            if (ctx.gpr[2] != 0u) diff = ctx.gpr[2];
            const u32 current = node;
            if (static_cast<std::int32_t>(diff) < 0) {
                node = word(rt, current + 0xCu);
            } else {
                best = current;
                node = word(rt, current + 8u);
            }
            if (node == 0u) break;
        }
    }
    u32 result = head;
    if (best != head) {
        const u32 ref = word(rt, pair);
        const u32 target = word(rt, best + 0x10u);
        const u32 c = word(rt, ref - 0xCu);
        const u32 d = word(rt, target - 0xCu);
        ctx.gpr[4] = ref;
        ctx.gpr[5] = target;
        ctx.gpr[6] = d < c ? d : c;
        call_here(rt, ctx, 0x08B36170u);
        u32 diff = c - d;
        if (ctx.gpr[2] != 0u) diff = ctx.gpr[2];
        result = static_cast<std::int32_t>(diff) >= 0 ? best : head;
    }
    ctx.gpr[2] = result;
}
// Two-step virtual dispatch: 08A76ABC fills a temporary (sp+8) from the object's arguments; the first callee comes from the table at
// the object's +0x14 word (or through the pointer at *a2 + (+0x18 >> 1) when +0x18 is odd), the second from +0x1C (the same odd rule on +0x20).
// The temporary and the result slot (sp+4) are then released through 08BF7C60, 08A5BAD8 and 08A5B9EC.
void func_08C268C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = frame.at(8u); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[5]; G[5] = G[8]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; G[4] = G[18]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[16] = G[6]; call_here(rt, ctx, 0x08A76ABCu); G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } else { G[4] = sra(G[5], 1); G[4] = G[16] + G[4]; } call_here(rt, ctx, G[7]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[17] + 0x1Cu); G[5] = G[3] + G[4]; } G[6] = G[18]; G[4] = frame.at(0u); G[16] = frame.at(4u); call_here(rt, ctx, G[2]); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08BF7C60u); G[4] = G[19]; if (G[19] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Two-step dispatch like 08C268C0, from the list at a0 with the two words it holds: 08AA2A30 is called first with a0 = t0, its result is the
// second argument of the dispatched callee; the first callee is the table entry at a2 (or through the pointer at *a2 when the +0x18 word is
// odd), the second comes from +0x1C (the odd rule on +0x20). Then 0896418C, 08BEFE64 and, when a1 differs from sp, 08A5BAD8 and 08A5B9EC
// finish it.
void func_08C10A58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x34u), G[17]); G[17] = G[4]; G[4] = G[8]; put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x38u), G[18]); G[18] = G[5]; put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x40u), G[31]); G[16] = G[6]; call_here(rt, ctx, 0x08AA2A30u); G[19] = G[2]; G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } else { G[4] = sra(G[5], 1); G[4] = G[16] + G[4]; } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[19]; call_here(rt, ctx, G[2]); G[16] = frame.at(0x10u); G[5] = G[2]; G[17] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[17] + 0x10u); G[4] = frame.at(0u); G[5] = G[16]; put(rt, frame.at(0x20u), G[2]); call_here(rt, ctx, 0x08BEFE64u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
// Links the node at a1 (its three words: the table pointers at +4 and +0xC and the value at +8) into the object at a0: the object's
// slot words are set (+4 cleared), 08C771D4 is called on the object's +8 slot, then 08C54A7C, and 08C7835C decides whether the
// object's flag word is updated through 08C54CFC (with a1 = 0 or with its own +0x14 | 4).
void func_08C794CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); G[21] = G[5] + 4u; put(rt, frame.at(0x10u), G[20]); G[20] = G[5] + 8u; put(rt, frame.at(0xCu), G[19]); G[19] = G[6]; put(rt, frame.at(8u), G[18]); G[18] = G[7]; put(rt, frame.at(4u), G[17]); G[17] = G[4] + 8u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x18u), G[31]); G[3] = word(rt, G[5] + 4u); G[8] = word(rt, G[5]); G[9] = word(rt, G[5] + 0xCu); G[2] = word(rt, G[3] - 0xCu); put(rt, G[4] + 4u, 0u); G[2] = G[4] + G[2]; G[3] = word(rt, G[8] - 0xCu); G[4] = word(rt, G[5] + 8u); G[3] = G[16] + G[3]; put(rt, G[2], G[4]); G[4] = G[17]; put(rt, G[16], G[8]); put(rt, G[3], G[9]); call_here(rt, ctx, 0x08C771D4u); G[2] = word(rt, G[16]); G[5] = G[17]; G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); G[4] = G[17]; G[5] = G[19]; G[6] = G[18] | 8u; call_here(rt, ctx, 0x08C7835Cu); if (G[2] != 0u) { G[2] = word(rt, G[16]); G[5] = 0u; G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54CFCu); } else { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 4u; call_here(rt, ctx, 0x08C54CFCu); } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// For a count above zero: 0880F0C0 fills a record at sp+4; its pointer gets the 0xE8 sub-record, which takes the handle from sp+0 (stored at
// +0xC4) and is then walked through 08968A38 with the two 08A7BDB0 / 08B35FD8 tests (the first stores the node at +0xCC, the second at
// +0xC8 when it matches). The record's +0xE flag is set and 08C7AFF8 and 08A5B9EC release the temporaries.
void func_0880F364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 owner = ctx.gpr[7];
    if (static_cast<std::int32_t>(ctx.gpr[6]) > 0) {
        const u32 slot = frame.at(4u);
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x0880F0C0u);
        const u32 pointer = word(rt, slot);
        ctx.gpr[5] = owner;
        if (pointer == 0u) {
            ctx.gpr[4] = 0x08C986F4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[5] = owner;
        }
        ctx.gpr[4] = frame.at(0u);
        const u32 rec = word(rt, pointer + 0xE8u);
        call_here(rt, ctx, 0x08969244u);
        const u32 handle = word(rt, frame.at(0u));
        put(rt, rec + 0xC4u, handle);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = word(rt, rec + 0xC4u);
        call_here(rt, ctx, 0x08968A38u);
        u32 current = ctx.gpr[2];
        if (current != 0u) {
            for (;;) {
                ctx.gpr[4] = current;
                call_here(rt, ctx, 0x08A7BDB0u);
                ctx.gpr[4] = ctx.gpr[2];
                ctx.gpr[5] = 0x08C98714u;
                call_here(rt, ctx, 0x08B35FD8u);
                if (ctx.gpr[2] == 0u) {
                    put(rt, rec + 0xCCu, current);
                } else {
                    ctx.gpr[4] = current;
                    call_here(rt, ctx, 0x08A7BDB0u);
                    ctx.gpr[4] = ctx.gpr[2];
                    ctx.gpr[5] = 0x08C9871Cu;
                    call_here(rt, ctx, 0x08B35FD8u);
                    if (ctx.gpr[2] == 0u) put(rt, rec + 0xC8u, current);
                }
                ctx.gpr[4] = current;
                call_here(rt, ctx, 0x08968A38u);
                current = ctx.gpr[2];
                if (current == 0u) break;
            }
        }
        ctx.gpr[2] = 1u;
        store8(rec + 0xEu, ctx.gpr[2]);
        call_here(rt, ctx, 0x08C7AFF8u);
        ctx.gpr[4] = slot;
        put(rt, rec + 0x18u, ctx.gpr[2]);
        put(rt, rec + 0x1Cu, ctx.gpr[3]);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Two-stage update of the record at a0: 0881A8C0 and 0881A8F0 give the first and second counts; when the first is positive, 0881A880
// returns a slot whose byte at +2 is decremented, the record's +4 word (when the second count is 1) and +8 word are decremented, and when
// the first count is exactly 1, 0881AE5C, 0881AC4C and 0881AC30 finish it. Returns 1 when the first count was positive, else 0.
void func_0881B9B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}, {31u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {17u, 0x4u}});
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[6];
    const u32 tag = ctx.gpr[7];
    const u32 extra = ctx.gpr[8];
    call_here(rt, ctx, 0x0881A8C0u);
    const u32 first = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[6] = key;
    ctx.gpr[7] = tag;
    call_here(rt, ctx, 0x0881A8F0u);
    const u32 second = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[6] = key;
    ctx.gpr[7] = tag;
    u32 result = 0u;
    if (static_cast<std::int32_t>(first) > 0) {
        call_here(rt, ctx, 0x0881A880u);
        const u32 slot = ctx.gpr[2] + extra;
        store8(slot + 2u, load8(slot + 2u) - 1u);
        ctx.gpr[5] = 1u;
        ctx.gpr[4] = self;
        ctx.gpr[6] = key;
        ctx.gpr[7] = tag;
        ctx.gpr[8] = extra;
        if (second == 1u) put(rt, self + 4u, word(rt, self + 4u) - 1u);
        put(rt, self + 8u, word(rt, self + 8u) - 1u);
        result = 1u;
        if (first == 1u) {
            call_here(rt, ctx, 0x0881AE5Cu);
            ctx.gpr[4] = self;
            ctx.gpr[6] = key;
            ctx.gpr[7] = tag;
            ctx.gpr[8] = extra;
            call_here(rt, ctx, 0x0881AC4Cu);
            ctx.gpr[4] = self;
            ctx.gpr[6] = key;
            ctx.gpr[7] = tag;
            ctx.gpr[8] = extra;
            call_here(rt, ctx, 0x0881AC30u);
        }
    }
    ctx.gpr[2] = result;
}
// Runs 0881BD98 into a temporary, then 0881B068 on its pointer (with 08C98F48 as the message when it is null), frees the temporary and
// calls 0881BF5C with the two arguments. When both of its results are -1 the pointer is released through 08A97A6C, 08A5BAD8 and 08A5B9EC;
// otherwise 0881AD9C and 08A85B1C handle the pair.
void func_0881E9C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); G[20] = frame.at(8u); put(rt, frame.at(0x2Cu), G[19]); G[19] = G[4]; G[4] = G[20]; put(rt, frame.at(0x28u), G[18]); G[18] = G[7]; put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x34u), G[31]); G[17] = G[6]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[6] = G[18]; G[7] = frame.at(0x10u); G[4] = G[16]; G[5] = G[17]; G[8] = frame.at(0xCu); call_here(rt, ctx, 0x0881BF5Cu); G[6] = word(rt, frame.at(0x10u)); G[2] = 0xFFFFFFFFu; G[7] = word(rt, frame.at(0x14u)); G[8] = word(rt, frame.at(0xCu)); if (G[6] != G[2]) goto other; if (G[7] != G[2]) goto other; G[16] = frame.at(4u); G[4] = G[16]; G[5] = 0u; call_here(rt, ctx, 0x08A97A6Cu); G[5] = word(rt, frame.at(4u)); if (G[19] != G[16]) { G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); goto out; other: G[4] = G[16]; call_here(rt, ctx, 0x0881AD9Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[19] != frame.at(0u)) { G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); out: G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// For a count above zero: 088354AC fills a record at sp+0, its pointer is handled by 08969244 and 088350E4 (with 08C9B5DC as the message
// when null). With a count of two or more, the next record of the list at a3 goes through 088292D0 / 08A76F20 and, on success, 088297A8,
// and the record it returns is released through 08A5BAD8 / 08A5B9EC. Finally both temporaries are released through 08A5B9EC.
void func_088355B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}});
    const u32 count = ctx.gpr[6];
    u32 cursor = ctx.gpr[7];
    if (static_cast<std::int32_t>(count) > 0) {
        const u32 temp = frame.at(4u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x088354ACu);
        ctx.gpr[4] = temp;
        ctx.gpr[5] = cursor;
        call_here(rt, ctx, 0x08969244u);
        const u32 owner = word(rt, frame.at(0u));
        ctx.gpr[5] = word(rt, frame.at(4u));
        if (owner == 0u) {
            ctx.gpr[4] = 0x08C9B5DCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[5] = word(rt, frame.at(4u));
        }
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x088350E4u);
        if (static_cast<std::int32_t>(count) >= 2) {
            u32 next = word(rt, cursor + 4u);
            cursor += 4u;
            if (next == 0u) {
                ctx.gpr[4] = 0x08C9B568u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            call_here(rt, ctx, 0x088292D0u);
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[4] = next;
            call_here(rt, ctx, 0x08A76F20u);
            const u32 temp2 = frame.at(8u);
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[5] = cursor;
                ctx.gpr[4] = temp2;
                call_here(rt, ctx, 0x088297A8u);
                const u32 owner2 = word(rt, frame.at(0u));
                if (owner2 == 0u) {
                    ctx.gpr[4] = 0x08C9B5DCu;
                    call_here(rt, ctx, 0x08A5BB7Cu);
                }
                ctx.gpr[4] = owner2 + 0x7Cu;
                if (ctx.gpr[4] != temp2) {
                    ctx.gpr[5] = word(rt, frame.at(8u));
                    call_here(rt, ctx, 0x08A5BAD8u);
                }
                ctx.gpr[4] = temp2;
                call_here(rt, ctx, 0x08A5B9ECu);
            }
        }
        ctx.gpr[4] = temp;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Fetches the record at a0 through 088547C4 into a temporary (08C9E188 as the message when null), reads its pointer through 08854678,
// 088A5A48 and 08A98C1C / 08A87EEC with a float argument from the temporary, releases the two sub-records and the temporary through
// 08A5BAD8 / 08A5B9EC, and runs 08A85B1C for the last one.
void func_088566E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(8u); put(rt, frame.at(0x30u), G[20]); G[20] = G[4]; G[4] = G[18]; put(rt, frame.at(0x2Cu), G[19]); G[19] = frame.at(0x14u); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x34u), G[31]); G[17] = frame.at(4u); call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C9E188u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; G[6] = frame.at(0x10u); G[5] = frame.at(0xCu); call_here(rt, ctx, 0x088A5A48u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = 2u; G[4] = G[19]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = word(rt, frame.at(0x14u)); ctx.fpr[12] = float_at(rt, frame.at(0xCu)); G[4] = G[17]; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(0x14u)); G[5] = word(rt, frame.at(0x10u)); G[4] = frame.at(0u); G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A85B1Cu); G[16] += 4u; G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; if (G[20] != G[19]) { G[5] = word(rt, frame.at(0x14u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// Runs 08AB85F0 and 08AB856C three times on the record at sp+4 (the last two results are kept). When the count at sp+0xC is positive,
// the object at a0 gets 0886B9A4 / 0886AB7C, a new 0x78-byte block from 08B62344 that 0887EB44, 0887E8F0, 0886ADEC and 0886B2E8 set up.
// Then the record at sp+4 is released through 08B60804 and, if that answer is not positive, 08B93554.
void func_08878EEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x20u), G[16]); G[16] = frame.at(4u); put(rt, frame.at(0x28u), G[18]); G[18] = G[4]; G[4] = G[16]; put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x24u), G[17]); call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; G[20] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[19] = G[2]; G[2] = word(rt, frame.at(0xCu)); G[5] = 0x08CA0090u; G[6] = 0u; if (static_cast<std::int32_t>(G[2]) > 0) { G[4] = word(rt, G[18]); call_here(rt, ctx, 0x0886B9A4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x0886AB7Cu); G[17] = word(rt, G[18]); G[4] = 0x78u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; G[6] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x0887EB44u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x0887E8F0u); G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x0886ADECu); G[4] = word(rt, G[18]); G[5] = G[16]; call_here(rt, ctx, 0x0886B2E8u); } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// Two record probes through 08AB85F0 / 08AB856C into a temporary, then 088756F0 on the key (its byte when non-zero) with 08CA0088. When it
// finds a record, 0886C798 fills the sub-record and 0887EE68 is called; the record at sp+4 and then the one at sp+8 are released through
// 08B60804 and 08B93554 (both compared with the list head 0x08D75298).
void func_0887A600(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[16]); G[16] = frame.at(8u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[18]); call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[6] = G[2]; if (G[2] != 0u) { G[2] = sext(load8(G[2]), 8); if (G[2] == 0u) G[6] = 0u; } G[5] = 0x08CA0088u; G[4] = G[17]; call_here(rt, ctx, 0x088756F0u); G[16] = G[2]; if (G[2] == 0u) { G[17] = 0x08D75298u; G[4] = word(rt, frame.at(8u)); goto second; } G[5] = word(rt, G[17]); G[6] = G[18]; G[4] = frame.at(4u); call_here(rt, ctx, 0x0886C798u); G[5] = word(rt, frame.at(4u)); G[4] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x0887EE68u); G[4] = word(rt, frame.at(4u)); G[17] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = word(rt, frame.at(8u)); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(1u); call_here(rt, ctx, 0x08B93554u); G[4] = word(rt, frame.at(8u)); } } else { G[4] = word(rt, frame.at(8u)); } second: G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// Fetches the record at a0 through 088547C4 into a temporary (08C9E188 as the message when null), reads its pointer through 08854678,
// 088A5A48 and 08A98C1C / 08A87EEC with a float argument from the temporary, releases the two sub-records and the temporary through
// 08A5BAD8 / 08A5B9EC, and runs 08A85B1C for the last one.
void func_088569CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(8u); put(rt, frame.at(0x30u), G[20]); G[20] = G[4]; G[4] = G[18]; put(rt, frame.at(0x2Cu), G[19]); G[19] = frame.at(0x14u); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x34u), G[31]); G[17] = frame.at(4u); call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C9E188u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; G[6] = frame.at(0x10u); G[5] = frame.at(0xCu); call_here(rt, ctx, 0x088A5A6Cu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = 2u; G[4] = G[19]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = word(rt, frame.at(0x14u)); ctx.fpr[12] = float_at(rt, frame.at(0xCu)); G[4] = G[17]; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(0x14u)); G[5] = word(rt, frame.at(0x10u)); G[4] = frame.at(0u); G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08A85B1Cu); G[16] += 4u; G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; if (G[20] != G[19]) { G[5] = word(rt, frame.at(0x14u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// When the object at a0's +0xC table has the busy bit (bit 1 of its word +0x38), 0886B120 and 0886BAEC must both answer 0 and the bit is then
// cleared. Then the table's hook (+0x30) goes through 088FC080; when it answers non-zero, the object at a1 calls its method (+0x24),
// 0886B038 and 08887074 run, and the object at +0x30 of the table gets the method at +0xC with the record at +0x20 and the result
// slot at sp+0, which is set to 0x08CBF428.
void func_0888062C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {17u, 0x14u}, {31u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    const u32 object = word(rt, self + 0xCu);
    const u32 target = word(rt, self + 8u);
    if (((word(rt, object + 0x38u) >> 1) & 1u) != 0u) {
        ctx.gpr[4] = target;
        call_here(rt, ctx, 0x0886B120u);
        if (ctx.gpr[2] != 0u) return;
        ctx.gpr[4] = target;
        call_here(rt, ctx, 0x0886BAECu);
        if (ctx.gpr[2] != 0u) return;
        put(rt, object + 0x38u, word(rt, object + 0x38u) & ~2u);
    }
    ctx.gpr[2] = word(rt, self + 0xCu);
    ctx.gpr[4] = word(rt, ctx.gpr[2] + 0x30u);
    if (ctx.gpr[4] == 0u) return;
    call_here(rt, ctx, 0x088FC080u);
    if (ctx.gpr[2] == 0u) return;
    const u32 vtable = word(rt, item);
    ctx.gpr[2] = word(rt, vtable + 0x24u);
    ctx.gpr[4] = item;
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 result = ctx.gpr[2];
    ctx.gpr[4] = word(rt, self + 8u);
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x0886B038u);
    if (result == 0u) return;
    ctx.gpr[5] = ctx.gpr[2];
    if (ctx.gpr[2] == 0u) return;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08887074u);
    const u32 owner = word(rt, self + 0xCu);
    const u32 owner_obj = word(rt, owner + 0x30u);
    const u32 method = word(rt, word(rt, owner_obj) + 0xCu);
    ctx.gpr[4] = owner_obj;
    ctx.gpr[5] = result;
    ctx.gpr[6] = owner + 0x20u;
    ctx.gpr[7] = frame.at(0u);
    call_here(rt, ctx, method);
    ctx.gpr[2] = 0x08CBF428u;
    put(rt, frame.at(0u), ctx.gpr[2]);
}
// 0x088BA30C (a0 = 1 and a1 = 0xFFFF are required; v0 = 1, 0xFFFF, or the tail target's): a one-shot guard. Anything but a0 = 1 returns 1; a1 other than 0xFFFF
// returns 0xFFFF. Otherwise the 64-bit counter at 0x08D75F48 / 0x08D75F4C is advanced, and when it becomes exactly (1, 0) the byte 0x08D75F50, if clear and
// 0x08B6441C(0x08D75F50) answers non-zero, has the block at 0x08D75F5C set up (+0x18 = 0x1001, +0xC and +0x14 = 0x08D75F68, the other words 0) and released
// (0x08B64494(0x08D75F50) with the block's first word zeroed before it), then 0x08B77B1C(0x088B8234) runs. Either way the counter at 0x08D75F88 / 0x08D75F8C
// is advanced too and, when it is exactly (1, 0), the function ends in a jump to 0x08BB1F48 with the registers as they stand; otherwise it returns 1.
void func_088BA30C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 command = ctx.gpr[4], value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[8] = command;
    if (command != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (value != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    const u32 low = word(rt, 0x08D75F48u), high = word(rt, 0x08D75F4Cu);
    const u32 next_low = low + 1u;
    const u32 next_high = (next_low < low ? 1u : 0u) + high;
    put(rt, 0x08D75F48u, next_low);
    put(rt, 0x08D75F4Cu, next_high);
    if (next_low == command && next_high == 0u) {
        const u32 prepared = signed_byte(rt, 0x08D75F50u);
        ctx.gpr[16] = 0x08D75F50u;
        if (prepared == 0u && call_set(rt, ctx, 0x08B6441Cu, {0x08D75F50u}) != 0u) {
            const u32 block = 0x08D75F5Cu;
            put(rt, block + 0x18u, 0x1001u);
            put(rt, block + 0xCu, 0x08D75F68u);
            put(rt, block + 0x10u, 0u);
            put(rt, block + 0x4u, 0u);
            put(rt, block + 0x8u, 0u);
            put(rt, block + 0x14u, 0x08D75F68u);
            put(rt, block + 0x1Cu, 0u);
            put(rt, block + 0x20u, 0u);
            put(rt, block + 0x24u, 0u);
            put(rt, block, 0u);
            call_set(rt, ctx, 0x08B64494u, {0x08D75F50u});
            call_set(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
        }
    }
    const u32 low_again = word(rt, 0x08D75F88u), high_again = word(rt, 0x08D75F8Cu);
    const u32 next_low_again = low_again + 1u;
    const u32 next_high_again = (next_low_again < low_again ? 1u : 0u) + high_again;
    put(rt, 0x08D75F88u, next_low_again);
    put(rt, 0x08D75F8Cu, next_high_again);
    ctx.gpr[2] = 1u;
    if (next_low_again != 1u || next_high_again != 0u) return;
    tail_call(ctx, 0x08BB1F48u, {});
}
// Stores the argument (f12) and its square-based terms as three floats at a0, then runs the double-precision helpers 08B70F28 / 08B71394 /
// 08B71720 / 08B71EC8 on the constants 0x400921FB54442D18 (pi), 4.0 and 3.0 (the 0x40080000 word) and writes the results back at a0+8 and +0xC.
void func_088F63C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{53u, 0x14u}, {52u, 0x10u}, {18u, 0x8u}, {31u, 0xCu}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 out = ctx.gpr[4];
    const float x = ctx.fpr[14];
    const float a = ctx.fpr[12];
    const float square = psp_mul(x, x);
    ctx.fpr[0] = x + x;
    put_float(rt, out, a);
    put_float(rt, out + 4u, ctx.fpr[13]);
    put_float(rt, out + 0x10u, ctx.fpr[0]);
    ctx.fpr[12] = psp_mul(x, square);
    call_here(rt, ctx, 0x08B70F28u);
    ctx.gpr[6] = 0x54442D18u;
    ctx.gpr[7] = 0x400921FBu;
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    call_here(rt, ctx, 0x08B71394u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0x40100000u;
    call_here(rt, ctx, 0x08B71394u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0x40080000u;
    call_here(rt, ctx, 0x08B71720u);
    ctx.fpr[12] = a;
    const u32 lo = ctx.gpr[2];
    const u32 hi = ctx.gpr[3];
    call_here(rt, ctx, 0x08B70F28u);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[7] = ctx.gpr[3];
    ctx.gpr[4] = lo;
    ctx.gpr[5] = hi;
    call_here(rt, ctx, 0x08B71394u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    call_here(rt, ctx, 0x08B71EC8u);
    ctx.fpr[12] = square;
    put_float(rt, out + 8u, ctx.fpr[0]);
    call_here(rt, ctx, 0x08B70F28u);
    ctx.gpr[6] = 0x54442D18u;
    ctx.gpr[7] = 0x400921FBu;
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    call_here(rt, ctx, 0x08B71394u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    call_here(rt, ctx, 0x08B71EC8u);
    put_float(rt, out + 0xCu, ctx.fpr[0]);
}
// Advances the 0x80-capped counter at a1+0x1AC (store value kept in a0) and clears the three words at a0. For a counter index >= 0 the
// records at a1+0x1B0 are walked down from the top entry (each 0xC bytes): 08B4AA34 runs on each, and the three floats of the record
// below are copied up while the index is under 0x7F. Ends with 08B4A5E8 on a0 with 1 / (count) as the float argument, and returns a0.
void func_08911594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x18u}, {19u, 0xCu}, {31u, 0x1Cu}, {21u, 0x14u}, {20u, 0x10u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 byte_value = load8(record + 0x1ACu);
    s32 top = static_cast<s32>(byte_value);
    u32 count = byte_value + 1u;
    u32 stored;
    if (static_cast<s32>(count) < 0x81) {
        stored = count & 0xFFu;
    } else {
        count = 0x80u;
        stored = 0x80u;
        top = 0x7F;
    }
    store8(record + 0x1ACu, stored);
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    if (top >= 0) {
        const u32 base = record + static_cast<u32>(top) * 12u;
        u32 entry = base + 0x1B0u;
        u32 done = 0u;
        const u32 stop = static_cast<u32>(top) + 1u;
        u32 slot = base + 0x1BCu;
        s32 index = top;
        do {
            ctx.gpr[4] = self;
            ctx.gpr[5] = self;
            ctx.gpr[6] = entry;
            call_here(rt, ctx, 0x08B4AA34u);
            done += 1u;
            entry -= 0xCu;
            const bool copy = index < 0x7F;
            index -= 1;
            if (copy) {
                const float f0v = float_at(rt, slot - 0xCu);
                const float f1v = float_at(rt, slot - 0x8u);
                const float f2v = float_at(rt, slot - 0x4u);
                put_float(rt, slot, f0v);
                put_float(rt, slot + 4u, f1v);
                put_float(rt, slot + 8u, f2v);
            }
            slot -= 0xCu;
        } while (done != stop);
    }
    ctx.gpr[4] = self;
    ctx.fpr[12] = 1.0f;
    ctx.fpr[0] = static_cast<float>(static_cast<s32>(count));
    ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[0];
    call_here(rt, ctx, 0x08B4A5E8u);
    ctx.gpr[2] = self;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_250
} // namespace gt::game

#define HOT250(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_250::name, gt::ReturnKind::kind)
// HOT250(0x08B5DF40u, func_08B5DF40, Word);  // no comparable synthetic case yet
HOT250(0x08B753BCu, func_08B753BC, Word);
// HOT250(0x08BD32F8u, func_08BD32F8, Word);  // no comparable synthetic case yet
// HOT250(0x08BDD558u, func_08BDD558, Word);  // no comparable synthetic case yet
HOT250(0x08C00EB8u, func_08C00EB8, Word);
// HOT250(0x08C268C0u, func_08C268C0, Word);  // no comparable synthetic case yet
// HOT250(0x08C10A58u, func_08C10A58, Word);  // no comparable synthetic case yet
// HOT250(0x08C794CCu, func_08C794CC, Word);  // no comparable synthetic case yet
HOT250(0x0880F364u, func_0880F364, Word);
HOT250(0x0881B9B4u, func_0881B9B4, Word);
// HOT250(0x0881E9C4u, func_0881E9C4, Word);  // no comparable synthetic case yet
HOT250(0x088355B4u, func_088355B4, Word);
// HOT250(0x088566E8u, func_088566E8, Word);  // no comparable synthetic case yet
HOT250(0x08878EECu, func_08878EEC, Word);
// HOT250(0x0887A600u, func_0887A600, Word);  // no comparable synthetic case yet
// HOT250(0x088569CCu, func_088569CC, Word);  // no comparable synthetic case yet
HOT250(0x0888062Cu, func_0888062C, Word);
HOT250(0x088BA30Cu, func_088BA30C, Word);
HOT250(0x088F63C8u, func_088F63C8, Word);
HOT250(0x08911594u, func_08911594, Word);
