// Hot batch 240: fifty-nine- and sixty-instruction functions no route reaches, written by hand from `tools.disasm` and
// verified by synthetic cases (pointer-to-member calls, timestamp checks, physics steps and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_240 {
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

// Three guest calls chained: 0x08AA2A30 (a0 = t0) returns a value; a slot of the object (self+0x18 selects it, odd means the
// pointer is adjusted by half the index and the slot is read through a vtable) is called with a0 = base + index/2; a second
// such call takes the first value as a1; then 0x08B8C5AC on a stack temporary, 0x08A5BAD8 when the destination differs,
// and 0x08A5B9EC on the temporary.
void func_08BF4728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; G[4] = G[8]; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); G[18] = G[5]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[16] = G[6]; call_here(rt, ctx, 0x08AA2A30u); G[19] = G[2]; G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } else { G[4] = sra(G[5], 1); G[4] = G[16] + G[4]; } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[19]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B8C5ACu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// The same chain as 08BF4728 (0x08AA2A30, two slot calls, then the temporary): the third call's result is the second
// argument of 0x08B8C564 on a stack temporary, then 0x08A5BAD8 when the destination differs and 0x08A5B9EC.
void func_08BFE018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; G[4] = G[8]; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); G[18] = G[5]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[16] = G[6]; call_here(rt, ctx, 0x08AA2A30u); G[19] = G[2]; G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } else { G[4] = sra(G[5], 1); G[4] = G[16] + G[4]; } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[19]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B8C564u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08AF3084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x60u); put(rt, frame.at(0x44u), G[17]); G[17] = G[4]; put(rt, frame.at(0x40u), G[16]); put(rt, frame.at(0x48u), G[31]); put_float(rt, frame.at(0x50u), ctx.fpr[20]); G[2] = word(rt, G[5] + 4u); G[16] = G[5]; if (G[2] == 0u) { G[2] = word(rt, G[5] + 8u); if (G[2] == 0u) { call_here(rt, ctx, 0x08AF4294u); G[2] = G[17]; goto done; } } G[3] = word(rt, G[2]); G[5] = G[2]; G[2] = word(rt, G[3] + 8u); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); ctx.fpr[1] = float_at(rt, G[16] + 0x14u); ctx.fpr[0] = std::bit_cast<float>(0u); G[1] = 0x3C0EFA35u; ctx.fpr[12] = std::bit_cast<float>(G[1]); ctx.fpr[20] = float_at(rt, G[16] + 0x10u); { const bool zero = ctx.fpr[1] == ctx.fpr[0]; ctx.fpr[12] = psp_mul(ctx.fpr[1], ctx.fpr[12]); if (!zero) { call_here(rt, ctx, 0x08B66604u); ctx.fpr[1] = float_at(rt, frame.at(0x14u)); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[0]); } } ctx.fpr[2] = float_at(rt, G[16] + 0xCu); ctx.fpr[1] = float_at(rt, G[16] + 0x18u); ctx.fpr[0] = float_at(rt, frame.at(0x24u)); ctx.fpr[2] = -ctx.fpr[2]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[1]; G[4] = G[17]; G[5] = frame.at(0u); ctx.fpr[2] = ctx.fpr[2] / ctx.fpr[20]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[1] = float_at(rt, frame.at(0u)); put_float(rt, frame.at(0x24u), ctx.fpr[0]); ctx.fpr[0] = float_at(rt, frame.at(0x20u)); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[1]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2]; put_float(rt, frame.at(0x20u), ctx.fpr[0]); call_here(rt, ctx, 0x08B4E734u); G[2] = G[17]; done: G[17] = word(rt, frame.at(0x44u)); G[16] = word(rt, frame.at(0x40u)); ctx.fpr[20] = float_at(rt, frame.at(0x50u)); } } }
// Stores the 64-bit value that a method of the object at self+0xB0 returns (v1:v0) into self+0x910/0x914 once it has moved
// by more than a threshold since the last store (a flag in a1 forces a store). A hit calls 0x08B429D0 with the record
// buffer; otherwise v0 is the object's pointer at self+0x930 (or 0/1 from the threshold test), as the original leaves it.
void func_08B4485C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x18u), G[31]); G[4] = word(rt, G[4] + 0xB0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); G[16] = G[5] & 0xFFu; call_here(rt, ctx, G[2]); G[8] = word(rt, G[17] + 0x910u); G[9] = word(rt, G[17] + 0x914u); G[14] = G[2]; G[2] -= G[8]; G[6] = G[14] < G[2] ? 1u : 0u; G[15] = G[3]; G[3] -= G[9]; G[3] -= G[6]; G[10] = sra(G[3], 31); G[2] ^= G[10]; G[3] ^= G[10]; G[12] = G[2] - G[10]; G[9] = G[2] < G[12] ? 1u : 0u; G[13] = G[3] - G[10]; G[4] = G[17]; G[5] = 1u; G[6] = frame.at(0u); G[7] = 0xCu; G[8] = 1u; G[13] -= G[9]; if (G[16] != 0u) goto store; if (static_cast<std::int32_t>(G[13]) > 0) goto store; G[2] = G[12] < 0xBB9u ? 1u : 0u; if (G[13] == 0u && G[2] == 0u) goto store; G[2] = word(rt, G[17] + 0x930u); G[3] = 0x64u; G[9] = word(rt, G[2] + 0x644u); if (G[9] == G[3]) goto done; if (static_cast<std::int32_t>(G[13]) > 0) goto store; G[2] = G[12] < 0xC9u ? 1u : 0u; if (G[13] != 0u || G[2] != 0u) goto done; store: put(rt, G[17] + 0x910u, G[14]); put(rt, G[17] + 0x914u, G[15]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, 0x08B429D0u); done: G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Two 0x08A76ABC calls fill a stack buffer (the second at t0+4); then the same slot-chain as 08BF4728, with the buffer
// as the first call's second argument; the buffer is then released through 0x08A5B9EC, once on the temporary and once on
// the buffer's own address.
void func_08C26328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(4u); G[5] = G[8]; put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x10u), G[16]); G[16] = G[8]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x14u), G[17]); G[17] = G[6]; call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); G[5] = G[16] + 4u; call_here(rt, ctx, 0x08A76ABCu); G[5] = word(rt, G[18] + 0x18u); G[17] = word(rt, G[17]); G[6] = word(rt, G[18] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[17] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } else { G[4] = sra(G[5], 1); G[4] = G[17] + G[4]; } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[18] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[18] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[18] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[19]; G[6] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Three 0x08AA2AFC calls (a0 = t0, t0+4, t0+8) keep their results; a slot-chain call like 08BF4728 gives a value, and the
// function then tail-jumps to the slot's second target with a0 = that value, a1/a2/a3 = the three results. The frame
// is released before the jump, as the original's `jr` does.
void func_08C07510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(8u), G[18]); G[18] = G[4]; G[4] = G[8]; put(rt, frame.at(0u), G[16]); G[16] = G[8]; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(4u), G[17]); G[17] = G[6]; call_here(rt, ctx, 0x08AA2AFCu); G[4] = G[16] + 4u; G[20] = G[2]; call_here(rt, ctx, 0x08AA2AFCu); G[4] = G[16] + 8u; G[19] = G[2]; call_here(rt, ctx, 0x08AA2AFCu); G[16] = G[2]; G[5] = word(rt, G[18] + 0x18u); G[17] = word(rt, G[17]); G[6] = word(rt, G[18] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[17] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } else { G[4] = sra(G[5], 1); G[4] = G[17] + G[4]; } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[18] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[18] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[25] = word(rt, G[2]); } else { G[25] = word(rt, G[18] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[20]; G[6] = G[19]; G[7] = G[16]; G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, G[25]); } }
// Stream read into a buffer: while the count is not reached, copies the readable part of the stream's window (fill pointer
// at +0x14, end at +0x18) through 0x08B79A88, then reads one byte through the stream's vtable (slot +0x34); a result of -1
// ends it. Returns the number of bytes delivered.
void func_08C73160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}, {20, 0x20u}, {21, 0x24u}, {31, 0x28u}});
    const u32 stream = ctx.gpr[4];
    u32 buffer = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    u32 total = 0u;
    if (static_cast<s32>(count) > 0) {
        for (;;) {
            const u32 position = word(rt, stream + 0x14u);
            const u32 avail = word(rt, stream + 0x18u) - position;
            const u32 remaining = count - total;
            const u32 slot = remaining < avail ? frame.at(4u) : frame.at(0u);
            put(rt, frame.at(0u), avail);
            u32 chunk = 0u;
            if (avail != 0u) {
                put(rt, frame.at(4u), remaining);
                chunk = word(rt, slot);
                call_set(rt, ctx, 0x08B79A88u, {position, buffer, chunk, remaining});
                total += chunk;
                put(rt, stream + 0x14u, word(rt, stream + 0x14u) + chunk);
                buffer += chunk;
                if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
            }
            ctx.gpr[6] = chunk;
            ctx.gpr[7] = remaining;
            const u32 byte = load8(buffer);
            const u32 method = word(rt, word(rt, stream) + 0x34u);
            buffer += 1u;
            const u32 result = call_set(rt, ctx, method, {stream, byte});
            if (result == 0xFFFFFFFFu) break;
            total += 1u;
            if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
        }
    }
    ctx.gpr[2] = total;
}
// Stream write from a buffer: the mirror of 08C73160. While the count is not reached, copies the writable part of the
// buffer into the stream's window (fill pointer at +0x08, end at +0x0C) through 0x08B79A88, then writes one byte, the
// vtable's slot +0x28 gives the byte's value; a result of -1 ends it. Returns the number of bytes written.
void func_08C7327C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}, {20, 0x20u}, {21, 0x24u}, {31, 0x28u}});
    const u32 stream = ctx.gpr[4];
    u32 buffer = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    u32 total = 0u;
    if (static_cast<s32>(count) > 0) {
        for (;;) {
            const u32 position = word(rt, stream + 0x08u);
            const u32 avail = word(rt, stream + 0x0Cu) - position;
            const u32 remaining = count - total;
            const u32 slot = remaining < avail ? frame.at(4u) : frame.at(0u);
            put(rt, frame.at(0u), avail);
            u32 chunk = 0u;
            if (avail != 0u) {
                put(rt, frame.at(4u), remaining);
                chunk = word(rt, slot);
                call_set(rt, ctx, 0x08B79A88u, {buffer, position, chunk, remaining});
                total += chunk;
                put(rt, stream + 0x08u, word(rt, stream + 0x08u) + chunk);
                buffer += chunk;
                if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
            }
            ctx.gpr[6] = chunk;
            ctx.gpr[7] = remaining;
            const u32 method = word(rt, word(rt, stream) + 0x28u);
            const u32 result = call_set(rt, ctx, method, {stream, position});
            if (result == 0xFFFFFFFFu) break;
            store8(buffer, result);
            total += 1u;
            buffer += 1u;
            if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
        }
    }
    ctx.gpr[2] = total;
}
// 0x0882B834 (a2 = a selector, a3 = the object): nothing happens when a2 >= 2. Otherwise 0x088297A8(sp+4) fills a slot whose object
// 0x088294D0 turns into a text (the slot is released by 0x08A5B9EC; a null object asserts 0x08C9A2F8), the object's virtual +0x3C is
// called (a null asserts 0x08C9A2B4), then 0x088547C4(sp, object+4) fills a second slot whose object 0x08854678 turns into a text
// (released by 0x08A5B9EC; a null asserts 0x08C9A340), and 0x0885EC8C takes the three texts. v0 = the last call's.
void func_0882B834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}});
    const u32 slot = frame.at(4u);
    ctx.gpr[18] = slot;
    ctx.gpr[17] = object;
    const bool skip = static_cast<s32>(ctx.gpr[6]) < 2;
    ctx.gpr[6] = skip ? 1u : 0u;
    if (skip) return;
    call_set(rt, ctx, 0x088297A8u, {slot, ctx.gpr[5]});
    const u32 first = word(rt, slot);
    ctx.gpr[16] = first;
    if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 text = call_set(rt, ctx, 0x088294D0u, {first});
    ctx.gpr[19] = text;
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 inner = word(rt, object);
    ctx.gpr[16] = inner;
    if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
    const u32 vtable = call_set(rt, ctx, word(rt, word(rt, inner) + 0x3Cu), {inner});
    const u32 base = frame.at(0u);
    ctx.gpr[18] = vtable;
    call_set(rt, ctx, 0x088547C4u, {base, object + 4u});
    const u32 second = word(rt, base);
    ctx.gpr[16] = second;
    if (second == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A340u});
    const u32 text2 = call_set(rt, ctx, 0x08854678u, {second});
    ctx.gpr[16] = text2;
    call_set(rt, ctx, 0x08A5B9ECu, {base});
    call_set(rt, ctx, 0x0885EC8Cu, {text, vtable, text2});
}
// When count > 0: fetches a handle (0x088297A8 into a stack slot, 0x088294D0 on it, 0x08A5B9EC, 0x0885EDF8), gets an
// object from the slot the caller passed (a method at +0x3C, and at +0x30 for a second slot when count >= 2, the second
// result defaulting to 1), then 0x088D6928 with the handle's value. Calls 0x08A5BB7C with a message when a pointer is null.
void func_0882C07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}, {20, 0x20u}, {31, 0x24u}});
    const u32 count = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    if (static_cast<s32>(count) > 0) {
        call_set(rt, ctx, 0x088297A8u, {frame.at(0u), ctx.gpr[5]});
        u32 handle = word(rt, frame.at(0u));
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
        handle = call_set(rt, ctx, 0x088294D0u, {handle});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        const u32 value = call_set(rt, ctx, 0x0885EDF8u, {handle});
        const u32 object = word(rt, slot);
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const u32 first = call_set(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
        u32 second = 1u;
        if (static_cast<s32>(count) >= 2) {
            const u32 object2 = word(rt, slot + 4u);
            if (object2 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
            second = call_set(rt, ctx, word(rt, word(rt, object2) + 0x30u), {object2});
        }
        call_set(rt, ctx, 0x088D6928u, {value, first, second, slot});
    }
}
// Like 0882C07C: a handle from a stack slot (0x088297A8, 0x088294D0, 0x08A5B9EC, 0x0885EDEC); when count > 0 a method
// (+0x3C) of the object in the caller's slot gives the flag, else -1. Then 0x088DF324 with the handle's value, the flag and
// 0 (a2), then 0x08A85B1C on a stack temporary, 0x08A5BAD8 when the destination differs, and 0x08A5B9EC.
void func_088314BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; G[4] = G[17]; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[7]; put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[18] = G[6]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDECu); G[17] = G[2]; G[2] = 0xFFFFFFFFu; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9A2B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[4] = G[17]; G[5] = G[2]; G[6] = 0u; call_here(rt, ctx, 0x088DF324u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[20]; if (G[20] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Like 088314BC with a different table: a handle from 0x0884D660 / 0x0884D3D8 / 0x08A5B9EC; when count > 0 the record from
// 0x08896FB0 gets the result of a method (+0x3C) of the caller's slot stored at +0x88; else the record's +0x88 value goes
// to 0x08A85B1C on a stack temporary, then 0x08A5BAD8 when the destination differs, and 0x08A5B9EC.
void func_0884DEA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = frame.at(4u); put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; G[4] = G[18]; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[7]; put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = G[6]; call_here(rt, ctx, 0x0884D660u); G[4] = 0x08C9D198u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; if (static_cast<std::int32_t>(G[17]) > 0) { call_here(rt, ctx, 0x08896FB0u); G[16] = word(rt, G[19]); G[4] = 0x08C9D158u; G[17] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x88u, G[2]); } else { call_here(rt, ctx, 0x08896FB0u); G[5] = word(rt, G[2] + 0x88u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[20]; if (G[20] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x0886B1CC (a0 = the object, a2 = a source): when 0x08AC2690(source) answers 0x45534947 three streams are read out of it — the ones on the frame at
// +8, +4 and +0, each set by 0x08AC2730(stream, source, 0 / 1 / 2) and then 0x08AC28B8 / 0x08AC2900 followed by 0x08AC26DC(stream) — and
// 0x0886B1AC(object, second, first, third) reports them. v0 = 1 when the source matched, 0 otherwise.
void func_0886B1CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}, {18u, 0x18u}});
    const u32 second_stream = frame.at(0x8u), first_stream = frame.at(0x4u), third_stream = frame.at(0x0u);
    ctx.gpr[20] = self;
    ctx.gpr[19] = first_stream;
    ctx.gpr[17] = second_stream;
    ctx.gpr[16] = source;
    ctx.gpr[7] = 0u;
    u32 result = 0u;
    if (call_set(rt, ctx, 0x08AC2690u, {source}) == 0x45534947u) {
        call_set(rt, ctx, 0x08AC2730u, {second_stream, source, 0u, 0u});
        const u32 second = call_set(rt, ctx, 0x08AC28B8u, {second_stream});
        call_set(rt, ctx, 0x08AC26DCu, {second_stream});
        ctx.gpr[18] = second;
        call_set(rt, ctx, 0x08AC2730u, {first_stream, source, 1u, 0u});
        const u32 first = call_set(rt, ctx, 0x08AC2900u, {first_stream});
        call_set(rt, ctx, 0x08AC26DCu, {first_stream});
        ctx.gpr[17] = first;
        call_set(rt, ctx, 0x08AC2730u, {third_stream, source, 2u, 0u});
        const u32 third = call_set(rt, ctx, 0x08AC2900u, {third_stream});
        call_set(rt, ctx, 0x08AC26DCu, {third_stream});
        ctx.gpr[16] = third;
        call_set(rt, ctx, 0x0886B1ACu, {self, second, first, third});
        result = 1u;
    }
    ctx.gpr[2] = result;
}
// 0x088737EC (a0 = the holder of an object pointer, a1 = mode, a2 = a replacement object). Mode other than 1 returns 1. Mode 1:
// a live object in the holder gets its vtable +0x2C called and the holder is cleared; the replacement, if any, gets its vtable
// +0x18 called and the result is the new object, stored in the holder. A non-zero object gets 0x0887BD94(0xE, its vtable) and its
// vtable +0x8 method, then the holder's object gets vtable +0x14 (holder as a1) and +0x18 (0x08B97450), and the function
// tail-jumps to that object's vtable +0x28 with a0 = the object. A zero object returns with v0 as the last call left it.
void func_088737EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 replacement = ctx.gpr[6];
    bool tail = false;
    u32 tail_target = 0u;
    ctx.gpr[2] = 1u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{17, 4u}, {16, 0u}, {31, 0xCu}, {18, 8u}});
        if (mode == 1u) {
            const u32 live = word(rt, holder);
            ctx.gpr[2] = live;
            ctx.gpr[4] = live;
            u32 object = 0u;
            if (live != 0u) {
                ctx.gpr[2] = word(rt, live);
                ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x2Cu);
                call_here(rt, ctx, ctx.gpr[3]);
                put(rt, holder, 0u);
            }
            ctx.gpr[4] = replacement;
            if (replacement != 0u) {
                ctx.gpr[3] = word(rt, replacement);
                ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x18u);
                call_here(rt, ctx, ctx.gpr[2]);
                object = ctx.gpr[2];
            }
            ctx.gpr[4] = 0xEu;
            put(rt, holder, object);
            if (object != 0u) {
                ctx.gpr[2] = word(rt, object);
                const u32 method = word(rt, ctx.gpr[2] + 8u);
                call_here(rt, ctx, 0x0887BD94u);
                ctx.gpr[5] = ctx.gpr[2];
                ctx.gpr[4] = object;
                call_here(rt, ctx, method);
                ctx.gpr[4] = word(rt, holder);
                ctx.gpr[3] = word(rt, ctx.gpr[4]);
                ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x14u);
                ctx.gpr[5] = holder;
                call_here(rt, ctx, ctx.gpr[2]);
                ctx.gpr[4] = word(rt, holder);
                ctx.gpr[5] = 0x08B97450u;
                ctx.gpr[3] = word(rt, ctx.gpr[4]);
                ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x18u);
                call_here(rt, ctx, ctx.gpr[2]);
                ctx.gpr[4] = word(rt, holder);
                ctx.gpr[2] = word(rt, ctx.gpr[4]);
                tail_target = word(rt, ctx.gpr[2] + 0x28u);
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, tail_target);
}
// 0x08875418 (a1 = the argument, a2/a3 = bytes, t0 = a string): builds an object with 0x0886A9A0(a1, 3) and, when it is
// non-null, packs three bits into +0x10 (bit 0 = a2&0xFF, bit 1 = a3&0xFF, bit 2 = 0x0886A9A0's result == 0) and a flag
// word into +0xC from the three 0x08B7B8C4(text, 0x08C9FF70/78/80) results: 0x80, or 0x92 when a2&0xFF, or 0x89 when the
// second is non-zero, or 0x10080 when the third is zero; then bit 0 and bit 3 are set and bit 3 also when bit 2 is set.
// v0 = the object.
void func_08875418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[5];
    const u32 low = ctx.gpr[6] & 0xFFu;
    const u32 high = ctx.gpr[7] & 0xFFu;
    const u32 text = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {19u, 0xCu}, {17u, 4u}, {16u, 0u}, {31u, 0x18u}, {20u, 0x10u}, {18u, 8u}});
    ctx.gpr[21] = high;
    ctx.gpr[19] = low;
    ctx.gpr[16] = text;
    const u32 object = call_set(rt, ctx, 0x0886A9A0u, {argument, 3u});
    ctx.gpr[17] = object;
    if (object != 0u) {
        call_set(rt, ctx, 0x08B7B8C4u, {text, 0x08C9FF70u});
        const u32 bits = word(rt, object + 0x10u);
        const u32 zero = ctx.gpr[2] == 0u ? 1u : 0u;
        ctx.gpr[20] = zero;
        put(rt, object + 0x10u, ins(ins(ins(bits, low, 0), high, 1), zero, 2));
        call_set(rt, ctx, 0x08B7B8C4u, {text, 0x08C9FF78u});
        const u32 second = ctx.gpr[2];
        ctx.gpr[18] = second;
        call_set(rt, ctx, 0x08B7B8C4u, {text, 0x08C9FF80u});
        const u32 third = ctx.gpr[2];
        u32 flag = 0x80u;
        if (low != 0u) {
            flag = 0x92u;
            if (second != 0u) {
                flag = 0x89u;
                if (third == 0u) flag = 0x10080u;
            }
        }
        const u32 with9 = flag | 9u;
        if (high != 0u) flag = with9;
        const u32 with8 = flag | 8u;
        if (zero != 0u) flag = with8;
        put(rt, object + 0xCu, flag);
    }
    ctx.gpr[2] = object;
}
// 0x088762F8 (a0 = the object, a2 = a byte). Fills a stack buffer through 0x08AB85F0 and 0x08AB856C, then takes a pointer from
// 0x08875878(object, 0) and the text from 0x08AB856C. When both are non-zero and the text's first byte is non-zero, the text is
// scanned: 0x0890B0F4(pointer, byte) and 0x08AB856C on the buffer, while the next text is non-null and its byte is non-zero. The
// buffer's value (minus 0xC) is then checked against 0x08D75298: when it differs, 0x08B60804(value - 4, -1) and, when that is <= 0,
// 0x08B93554(record, frame). v0 is 0x08D75298 or the last call's result.
void func_088762F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 byte = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{18, 0x28u}, {16, 0x20u}, {31, 0x30u}, {19, 0x2Cu}, {17, 0x24u}});
    const u32 buffer = frame.at(4u);
    ctx.gpr[4] = buffer;
    call_here(rt, ctx, 0x08AB85F0u);
    ctx.gpr[4] = buffer;
    call_here(rt, ctx, 0x08AB856Cu);
    const u32 text = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08875878u);
    const u32 dest = ctx.gpr[2];
    if (dest != 0u && text != 0u && sext(load8(text), 8) != 0u) {
        ctx.gpr[5] = text;
        u32 cursor = text;
        for (;;) {
            ctx.gpr[6] = byte;
            ctx.gpr[4] = dest;
            call_here(rt, ctx, 0x0890B0F4u);
            ctx.gpr[4] = buffer;
            call_here(rt, ctx, 0x08AB856Cu);
            cursor = ctx.gpr[2];
            if (cursor == 0u) break;
            ctx.gpr[5] = cursor;
            if (sext(load8(cursor), 8) == 0u) break;
        }
    }
    ctx.gpr[4] = word(rt, buffer);
    ctx.gpr[2] = 0x08D75298u;
    const u32 value = ctx.gpr[4];
    const u32 record = value - 0xCu;
    if (record != 0x08D75298u) {
        call_set(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_set(rt, ctx, 0x08B93554u, {record, frame.at(0u)});
    }
}
void func_088BEB4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x10u), G[16]); G[5] = frame.at(0u); G[16] = G[4]; put_float(rt, frame.at(0x24u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[12]; put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[17]); put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[17] = word(rt, G[4] + 0x14u); call_here(rt, ctx, 0x088BE9C4u); if (G[2] == 0u) { ctx.fpr[12] = ctx.fpr[21]; G[4] = G[17] + 0xE4u; call_here(rt, ctx, 0x089468C0u); ctx.fpr[12] = ctx.fpr[21]; ctx.fpr[20] = ctx.fpr[0]; G[4] = G[17] + 0xF0u; call_here(rt, ctx, 0x089468C0u); ctx.fpr[13] = ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0x24u); call_here(rt, ctx, 0x088BB5C4u); ctx.fpr[0] = ctx.fpr[21] + ctx.fpr[0]; } else { G[4] = word(rt, G[16] + 0x24u); ctx.fpr[12] = float_at(rt, frame.at(0u)); call_here(rt, ctx, 0x088BB5ECu); ctx.fpr[1] = ctx.fpr[0]; G[1] = 0xBF800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[1] = 0x3F800000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); if (ctx.fpr[1] < ctx.fpr[0]) ctx.fpr[1] = ctx.fpr[0]; else if (ctx.fpr[2] < ctx.fpr[1]) ctx.fpr[1] = ctx.fpr[2]; ctx.fpr[0] = float_at(rt, G[17] + 0x28Cu); G[1] = 0x3DCCCCCDu; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[21]; if (ctx.fpr[0] < ctx.fpr[2]) ctx.fpr[0] = ctx.fpr[2]; } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); ctx.fpr[21] = float_at(rt, frame.at(0x24u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } } }
void func_08955AD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put_float(rt, frame.at(0x24u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[12]; put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0u), G[16]); G[16] = G[6]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); call_here(rt, ctx, 0x089559C4u); G[4] = G[17]; ctx.fpr[20] = ctx.fpr[0] + ctx.fpr[21]; call_here(rt, ctx, 0x089551B0u); G[4] = G[17]; G[5] = G[16]; G[19] = G[2]; call_here(rt, ctx, 0x0893C780u); G[4] = G[17]; G[5] = G[16]; G[20] = G[2]; call_here(rt, ctx, 0x08955300u); G[3] = G[16] << 4; G[16] <<= 2; G[3] -= G[16]; G[1] = 0x3F800000u; ctx.fpr[3] = std::bit_cast<float>(G[1]); G[3] += G[19]; ctx.fpr[3] = ctx.fpr[3] - ctx.fpr[20]; ctx.fpr[0] = float_at(rt, G[20]); ctx.fpr[1] = float_at(rt, G[3] + 0xC8u); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[3]); ctx.fpr[1] = psp_mul(ctx.fpr[20], ctx.fpr[1]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[18], ctx.fpr[1]); ctx.fpr[2] = float_at(rt, G[2] + 0xBCu); ctx.fpr[0] = float_at(rt, G[3] + 0xCCu); ctx.fpr[2] = psp_mul(ctx.fpr[3], ctx.fpr[2]); ctx.fpr[0] = psp_mul(ctx.fpr[20], ctx.fpr[0]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2]; put_float(rt, G[18] + 4u, ctx.fpr[0]); ctx.fpr[0] = float_at(rt, G[20] + 8u); ctx.fpr[1] = float_at(rt, G[3] + 0xD0u); ctx.fpr[3] = psp_mul(ctx.fpr[3], ctx.fpr[0]); ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[1]); ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[3]; put_float(rt, G[18] + 8u, ctx.fpr[20]); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); ctx.fpr[21] = float_at(rt, frame.at(0x24u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } } }
// Reads a record through 0x089C9C34 into a stack word, calls the record's hook (+0x108) and the slot object's method (+0xC)
// with the buffer, then unless the buffer's value equals 0x08D74FD0 calls 0x08B60804 (a1 = -1) and, when its result is
// <= 0, 0x08B8542C on the slot; 0x08A5B9EC on the buffer ends it. Does nothing when count <= 0.
void func_0897A9C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}, {20, 0x20u}, {31, 0x24u}});
    const u32 count = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    if (static_cast<s32>(count) > 0) {
        call_set(rt, ctx, 0x089C9C34u, {frame.at(8u), ctx.gpr[5]});
        const u32 object = word(rt, frame.at(8u));
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3268u});
        const u32 slot_object = word(rt, slot);
        const u32 hook = word(rt, word(rt, object) + 0x108u);
        if (slot_object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
        call_set(rt, ctx, word(rt, word(rt, slot_object) + 0x0Cu), {frame.at(4u), slot_object});
        call_set(rt, ctx, hook, {object, frame.at(4u)});
        const u32 value = word(rt, frame.at(4u));
        const u32 record = value - 0x0Cu;
        if (record != 0x08D74FD0u) {
            const u32 sign = call_set(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(sign) <= 0) call_set(rt, ctx, 0x08B8542Cu, {record, frame.at(0u)});
        }
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    }
}
// 0x08983E84 (a0 = a source record; the target is the global at 0x08CF68E8). Calls 0x08A4D57C(target, source+0x30), copies six
// floats (source +0xC0/+0xBC/+0x48/+0x70/+0xA0/+0xA4 to target +0x24/+0x20/+0x5C/+0x60/+0x68/+0x64), then sets bits 10, 11, 14
// and 9 of target+0x58 from source bytes +0x34, +0x35, +0x39, +0x36. A non-zero source byte +0x38 stores 0x08A4CCE8(target,
// source+0x3C) in byte +0x58 and sets bit 8; otherwise 0x08A4D738(target) with f12/f13 = source +0xB4/+0xB8. Bit 16 comes from
// source +0xA9. v0 = the flag word.
void func_08983E84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17, 4u}, {31, 8u}, {16, 0u}});
    const u32 target = word(rt, 0x08CF68E8u);
    ctx.gpr[5] = word(rt, source + 0x30u);
    ctx.gpr[4] = target;
    call_here(rt, ctx, 0x08A4D57Cu);
    ctx.fpr[0] = float_at(rt, source + 0xC0u);
    ctx.fpr[1] = float_at(rt, source + 0xBCu);
    u32 bits = word(rt, target + 0x58u);
    put_float(rt, target + 0x24u, ctx.fpr[0]);
    put_float(rt, target + 0x20u, ctx.fpr[1]);
    ctx.fpr[0] = float_at(rt, source + 0x48u);
    put_float(rt, target + 0x5Cu, ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, source + 0x70u);
    put_float(rt, target + 0x60u, ctx.fpr[1]);
    ctx.fpr[0] = float_at(rt, source + 0xA0u);
    put_float(rt, target + 0x68u, ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, source + 0xA4u);
    put_float(rt, target + 0x64u, ctx.fpr[1]);
    bits = ins(bits, static_cast<u32>(load8(source + 0x34u)), 10);
    put(rt, target + 0x58u, bits);
    bits = ins(bits, static_cast<u32>(load8(source + 0x35u)), 11);
    put(rt, target + 0x58u, bits);
    bits = ins(bits, static_cast<u32>(load8(source + 0x39u)), 14);
    put(rt, target + 0x58u, bits);
    bits = ins(bits, static_cast<u32>(load8(source + 0x36u)), 9);
    put(rt, target + 0x58u, bits);
    ctx.gpr[2] = load8(source + 0x38u);
    ctx.gpr[4] = target;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[5] = word(rt, source + 0x3Cu);
        call_here(rt, ctx, 0x08A4CCE8u);
        store8(target + 0x58u, ctx.gpr[2]);
        ctx.gpr[5] = word(rt, target + 0x58u) | 0x100u;
        put(rt, target + 0x58u, ctx.gpr[5]);
    } else {
        ctx.fpr[12] = float_at(rt, source + 0xB4u);
        ctx.fpr[13] = float_at(rt, source + 0xB8u);
        ctx.gpr[4] = target;
        call_here(rt, ctx, 0x08A4D738u);
        ctx.gpr[5] = word(rt, target + 0x58u);
    }
    ctx.gpr[3] = load8(source + 0xA9u);
    ctx.gpr[2] = ins(ctx.gpr[5], ctx.gpr[3], 16);
    put(rt, target + 0x58u, ctx.gpr[2]);
}
// Reads a record through 0x089BEE4C. With count > 0 it stores at the record's +0x243 a flag (1 when a method (+0x3C) of
// the slot's object returns nonzero) and releases the buffer with 0x08A5B9EC. With count <= 0 it copies the record's +0x243
// byte as a flag through 0x08A85B1C on a stack temporary, then 0x08A5BAD8 when the destination differs, and 0x08A5B9EC twice.
void func_089C0270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[7]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); if (static_cast<std::int32_t>(G[6]) > 0) { G[18] = frame.at(8u); G[4] = G[18]; call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(8u)); if (G[17] == 0u) { G[4] = 0x08CA5EB4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); G[17] += 0x22Cu; if (G[16] == 0u) { G[4] = 0x08CA5E6Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = G[2] != 0u ? 1u : 0u; store8(G[17] + 0x17u, G[2]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x089BEE4Cu); G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) { G[4] = 0x08CA5EB4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = load8(G[16] + 0x243u); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_240
} // namespace gt::game

#define HOT240(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_240::name, gt::ReturnKind::kind)
// HOT240(0x08BF4728u, func_08BF4728, Word);  // no comparable synthetic case yet
// HOT240(0x08BFE018u, func_08BFE018, Word);  // no comparable synthetic case yet
// HOT240(0x08AF3084u, func_08AF3084, Word);  // no comparable synthetic case yet
// HOT240(0x08B4485Cu, func_08B4485C, Word);  // no comparable synthetic case yet
// HOT240(0x08C26328u, func_08C26328, Word);  // no comparable synthetic case yet
// HOT240(0x08C07510u, func_08C07510, Word);  // no comparable synthetic case yet
HOT240(0x08C73160u, func_08C73160, Word);
HOT240(0x08C7327Cu, func_08C7327C, Word);
HOT240(0x0882B834u, func_0882B834, Word);
HOT240(0x0882C07Cu, func_0882C07C, Word);
// HOT240(0x088314BCu, func_088314BC, Word);  // no comparable synthetic case yet
// HOT240(0x0884DEA0u, func_0884DEA0, Word);  // no comparable synthetic case yet
HOT240(0x0886B1CCu, func_0886B1CC, Word);
HOT240(0x088737ECu, func_088737EC, Word);
HOT240(0x08875418u, func_08875418, Word);
HOT240(0x088762F8u, func_088762F8, Word);
// HOT240(0x088BEB4Cu, func_088BEB4C, Float);  // no comparable synthetic case yet
// HOT240(0x08955AD0u, func_08955AD0, Word);  // no comparable synthetic case yet
HOT240(0x0897A9C4u, func_0897A9C4, Word);
HOT240(0x08983E84u, func_08983E84, Word);
// HOT240(0x089C0270u, func_089C0270, Word);  // no comparable synthetic case yet
