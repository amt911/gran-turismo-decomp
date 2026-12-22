// Hot batch 257: seventy- and seventy-one-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (handle-guarded calls through temporaries, an augmentation-string parse,
// unaligned record copies, tree insertion, reference-count acquires and per-key table reads).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_257 {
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

void func_08A05528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x70u); put(rt, frame.at(0x58u), G[18]); G[18] = G[4]; put(rt, frame.at(0x50u), G[16]); G[16] = G[5]; put(rt, frame.at(0x60u), G[31]); put(rt, frame.at(0x5Cu), G[19]); put(rt, frame.at(0x54u), G[17]); auto object = [&](std::uint32_t handle) { G[4] = handle; call_here(rt, ctx, 0x08A05104u); G[16] = word(rt, handle); if (G[16] == 0u) { G[4] = 0x08CA8EB0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; }; if (G[6] == 0u) { G[19] = frame.at(4u); object(G[19]); G[5] = 0u; call_here(rt, ctx, 0x08A04FB4u); G[17] = frame.at(0x10u); G[16] = G[2]; G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[16] + 0x10u); G[16] = frame.at(8u); G[5] = G[17]; G[4] = G[16]; put(rt, frame.at(0x20u), G[2]); call_here(rt, ctx, 0x08BEFE64u); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[17] = frame.at(0x30u); G[5] = G[7]; G[4] = G[17]; call_here(rt, ctx, 0x08BEFE08u); G[5] = G[16]; object(frame.at(0u)); G[5] = G[17]; call_here(rt, ctx, 0x08A05490u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[31] = word(rt, frame.at(0x60u)); G[19] = word(rt, frame.at(0x5Cu)); G[18] = word(rt, frame.at(0x58u)); G[17] = word(rt, frame.at(0x54u)); G[16] = word(rt, frame.at(0x50u)); } } }
void func_08A056D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x70u); put(rt, frame.at(0x58u), G[18]); G[18] = G[4]; put(rt, frame.at(0x50u), G[16]); G[16] = G[5]; put(rt, frame.at(0x60u), G[31]); put(rt, frame.at(0x5Cu), G[19]); put(rt, frame.at(0x54u), G[17]); auto object = [&](std::uint32_t handle) { G[4] = handle; call_here(rt, ctx, 0x08A05104u); G[16] = word(rt, handle); if (G[16] == 0u) { G[4] = 0x08CA8EB0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; }; if (G[6] == 0u) { G[19] = frame.at(4u); object(G[19]); G[5] = 0u; call_here(rt, ctx, 0x08A04FD0u); G[17] = frame.at(0x10u); G[16] = G[2]; G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[16] + 0x10u); G[16] = frame.at(8u); G[5] = G[17]; G[4] = G[16]; put(rt, frame.at(0x20u), G[2]); call_here(rt, ctx, 0x08BEFE64u); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[17] = frame.at(0x30u); G[5] = G[7]; G[4] = G[17]; call_here(rt, ctx, 0x08BEFE08u); G[5] = G[16]; object(frame.at(0u)); G[5] = G[17]; call_here(rt, ctx, 0x08A05640u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[31] = word(rt, frame.at(0x60u)); G[19] = word(rt, frame.at(0x5Cu)); G[18] = word(rt, frame.at(0x58u)); G[17] = word(rt, frame.at(0x54u)); G[16] = word(rt, frame.at(0x50u)); } } }
void func_08A09530(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t element = frame.at(0u); put(rt, frame.at(0x10u), G[16]); G[5] &= 0xFFu; G[16] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[2] = word(rt, G[4] + 0x1A0u); G[2] = ins(G[2], G[5], 5); G[3] = G[2] & 0x20u; put(rt, G[4] + 0x1A0u, G[2]); if (G[3] != 0u) { G[17] = G[4] + 0x100u; G[3] = word(rt, G[4] + 0x100u); G[2] = word(rt, G[17] + 4u); if (G[3] == G[2]) { G[3] = word(rt, G[4] + 0xECu); G[2] = word(rt, G[16] + 0xF8u); G[4] = word(rt, G[4] + 0xE8u); G[5] = word(rt, G[16] + 0xF4u); G[3] -= G[4]; G[2] -= G[5]; G[3] = sra(G[3], 2); G[2] = sra(G[2], 2); G[3] += 1u; G[2] += 1u; const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(product); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32); G[4] = element; G[18] = ctx.lo; call_here(rt, ctx, 0x089FA09Cu); G[6] = word(rt, G[17] + 4u); G[4] = word(rt, G[16] + 0x100u); G[2] = sra(G[6] - G[4], 4); G[3] = G[18] < G[2] ? 1u : 0u; G[5] = G[6]; if (G[3] != 0u) { G[5] = G[4] + (G[18] << 4); G[4] = G[17]; call_here(rt, ctx, 0x08C122C8u); } else { G[4] = G[17]; G[6] = G[18] - G[2]; G[7] = element; call_here(rt, ctx, 0x08C12BDCu); } G[4] = element; call_here(rt, ctx, 0x089F9B74u); if (static_cast<std::int32_t>(G[18]) > 0) { G[19] = G[16] + 0x10Cu; G[16] = 0u; G[2] = word(rt, G[17]); do { G[4] = G[16] << 4; G[5] = G[19]; G[16] += 1u; G[4] += G[2]; call_here(rt, ctx, 0x089FB570u); if (G[18] != G[16]) G[2] = word(rt, G[17]); } while (G[18] != G[16]); } } } G[31] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08B41E58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); G[20] = G[4] + 0x12Cu; put(rt, frame.at(4u), G[17]); G[17] = G[4]; G[4] = G[20]; put(rt, frame.at(8u), G[18]); G[18] = sext(G[5], 16); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08B344E0u); G[5] = G[17] + 0x454u; G[6] = word(rt, G[5] + 0x480u); G[16] = 1u; if (G[6] != 0u) { G[2] = load8(G[5] + 0x400u); G[7] = 0u; G[4] = G[5]; G[3] = 0u; bool found = G[2] != 0u; while (!found) { G[3] += 1u; if (G[6] == G[3]) break; G[2] = load8(G[4] + 0x401u); G[4] += 1u; if (G[2] != 0u) { G[7] = G[3]; found = static_cast<std::int32_t>(G[3]) >= 0; break; } } if (found) { G[2] = G[7] << 2; G[2] += G[5]; G[16] = word(rt, G[2]); G[19] = 1u; if (G[16] == 0u) G[16] = 1u; else { G[3] = word(rt, G[16]); for (;;) { if (G[3] != 0u) { G[2] = sext(load16(G[3] + 0x16u), 16); if (G[2] == G[18]) { G[2] = load8(G[3] + 8u); G[4] = G[17]; if (G[2] == 0u) { G[5] = sext(load16(G[3]), 16); call_here(rt, ctx, 0x08B41AF4u); if (G[2] == 0u) G[19] = 0u; } } } G[16] = word(rt, G[16] + 8u); if (G[16] == 0u) break; G[3] = word(rt, G[16]); } G[16] = G[19]; } } } G[4] = G[20]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; G[31] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08B75F68 (a0 = the text): reads a format string. Unless the byte at +9 is 'z' it returns 0. 0x08B35F60(text + 9)
// measures the header and 0x08B75D14(text + 9 + length + 1, frame + 4) and 0x08B75D48(that, frame + 8) read the next
// text; when the byte at +8 is not 1 a second 0x08B75D14(previous, frame + 4) reads it. Then the bytes from +0xA are
// scanned: 'R' returns the byte at the current position; 'P' calls 0x08B75DA0(byte & 0x7F, 0, position + 1, frame) and
// continues with its result; 'L' advances one byte; anything else returns 0.
void func_08B75F68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    const u32 start = source + 9u;
    ctx.gpr[17] = start;
    ctx.gpr[16] = source;
    if (load8(start) != 0x7Au) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 length = call_set(rt, ctx, 0x08B35F60u, {start});
    const u32 end = start + length;
    const u32 temporary = frame.at(4u);
    u32 text = call_set(rt, ctx, 0x08B75D14u, {end + 1u, temporary});
    text = call_set(rt, ctx, 0x08B75D48u, {text, frame.at(8u)});
    u32 position = text + 1u;
    if (load8(source + 8u) != 1u) {
        position = call_set(rt, ctx, 0x08B75D14u, {text, temporary});
    }
    u32 value = call_set(rt, ctx, 0x08B75D14u, {position, temporary});
    u32 scan = start + 1u;
    u32 byte = load8(scan);
    for (;;) {
        if (byte == 0x52u) {
            ctx.gpr[2] = load8(value);
            break;
        }
        if (byte == 0x50u) {
            const u32 argument = load8(value) & 0x7Fu;
            value = call_set(rt, ctx, 0x08B75DA0u, {argument, 0u, value + 1u, frame.at(0u)});
        } else if (byte == 0x4Cu) {
            value += 1u;
        } else {
            ctx.gpr[2] = 0u;
            break;
        }
        scan += 1u;
        byte = load8(scan);
    }
}
void func_08BAF828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); G[21] = G[6]; put(rt, frame.at(0x20u), G[20]); G[20] = G[4] + 4u; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[22] = 1u; if (G[5] == 0u) { G[22] = 0u; if (G[6] != G[20]) { G[4] = word(rt, G[7]); G[2] = word(rt, G[6] + 0x10u); G[16] = word(rt, G[4] - 0xCu); G[5] = G[2]; put(rt, frame.at(0u), G[16]); G[17] = word(rt, G[2] - 0xCu); G[2] = frame.at(4u); G[3] = G[17] < G[16] ? 1u : 0u; if (G[3] == 0u) G[2] = frame.at(0u); put(rt, frame.at(4u), G[17]); G[16] -= G[17]; G[6] = word(rt, G[2]); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; if (static_cast<std::int32_t>(G[16]) < 0) G[22] = 1u; } else G[22] = 1u; } G[4] = 0x1Cu; call_here(rt, ctx, 0x08B35DA0u); G[4] = G[2] + 0x10u; G[16] = G[2]; if (G[4] != 0u) { G[5] = G[18]; call_here(rt, ctx, 0x08B9432Cu); G[3] = word(rt, G[18] + 8u); G[2] = word(rt, G[18] + 4u); put(rt, G[16] + 0x18u, G[3]); put(rt, G[16] + 0x14u, G[2]); if (G[3] != 0u) { G[3] += 8u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } } G[4] = G[22]; G[6] = G[21]; G[7] = G[20]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[19] + 0x14u) + 1u; G[2] = G[16]; put(rt, G[19] + 0x14u, G[3]); G[31] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08817B10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); auto put_unaligned = [&](std::uint32_t at, std::uint32_t value) { for (unsigned i = 0; i < 4u; ++i) store8(at + i, value >> (8u * i)); }; G[3] = word(rt, G[4]); G[12] = G[4] + 4u; G[2] = G[5] + 4u; put_unaligned(G[5], G[3]); G[9] = G[5] + 8u; G[10] = 0u; G[13] = 100u; G[11] = word(rt, G[12] + 0xCu); put_unaligned(G[2], G[11]); put(rt, frame.at(0u), G[11]); do { G[2] = static_cast<std::int32_t>(G[10]) < static_cast<std::int32_t>(G[11]) ? 1u : 0u; if (G[2] != 0u) { G[3] = word(rt, G[12] + 8u); G[6] = G[9]; G[3] = G[10] + G[3]; G[4] = G[3] - 100u; G[5] = G[3] < 100u ? 1u : 0u; if (G[5] == 0u) G[3] = G[4]; G[2] = G[3] * 0x94u + 0x10u; G[7] = G[12] + G[2]; G[3] = (G[7] | G[9]) & 3u; G[8] = G[7] + 0x90u; const bool aligned = G[3] == 0u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); G[7] += 0x10u; if (aligned) { put(rt, G[6], G[2]); put(rt, G[6] + 4u, G[3]); put(rt, G[6] + 8u, G[4]); put(rt, G[6] + 0xCu, G[5]); } else { put_unaligned(G[6], G[2]); put_unaligned(G[6] + 4u, G[3]); put_unaligned(G[6] + 8u, G[4]); put_unaligned(G[6] + 0xCu, G[5]); } G[6] += 0x10u; } while (G[7] != G[8]); G[2] = word(rt, G[7]); if (aligned) put(rt, G[6], G[2]); else put_unaligned(G[6], G[2]); } G[10] += 1u; G[9] += 0x94u; } while (G[10] != G[13]); G[2] = G[9]; } } }
// Does nothing when a2 < 2 (signed). Otherwise takes an object into sp+8 (0x088248E4), reads its +0x14 word, releases the object,
// calls the vtable entry +0x3C of the object at a3 (result in sp+4) and 0x088547C4 on that slot, then 0x08854678 on the slot's
// object, 0x0885C978 with the two results and the object's +0x14 word, and assigns sp to the object slot (0x08A85B1C, 0x08A5BAD8).
void func_0882650C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {18u, 0x18u}, {31u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 object_slot = ctx.gpr[4];
    const u32 source_slot = ctx.gpr[7];
    const u32 temp = frame.at(0u);
    ctx.gpr[6] = static_cast<s32>(ctx.gpr[6]) < 2 ? 1u : 0u;
    if (ctx.gpr[6] == 0u) {
        const u32 holder = frame.at(8u);
        ctx.gpr[4] = holder;
        call_here(rt, ctx, 0x088248E4u);
        const u32 held = word(rt, holder);
        if (held == 0u) {
            ctx.gpr[4] = 0x08C99B4Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = holder;
        const u32 field = word(rt, held + 0x14u);
        call_here(rt, ctx, 0x08A5B9ECu);
        const u32 source = word(rt, source_slot);
        if (source == 0u) {
            ctx.gpr[4] = 0x08C99B24u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 out_slot = frame.at(4u);
        ctx.gpr[4] = source;
        const u32 method = word(rt, word(rt, source) + 0x3Cu);
        ctx.gpr[2] = method;
        call_here(rt, ctx, method);
        const u32 first_result = ctx.gpr[2];
        ctx.gpr[5] = source_slot + 4u;
        ctx.gpr[4] = out_slot;
        call_here(rt, ctx, 0x088547C4u);
        const u32 key = word(rt, out_slot);
        if (key == 0u) {
            ctx.gpr[4] = 0x08C9A184u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = key;
        call_here(rt, ctx, 0x08854678u);
        const u32 value = ctx.gpr[2];
        ctx.gpr[4] = out_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = field;
        ctx.gpr[5] = first_result;
        ctx.gpr[6] = value;
        call_here(rt, ctx, 0x0885C978u);
        ctx.gpr[4] = temp;
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x08A85B1Cu);
        if (object_slot != temp) {
            ctx.gpr[4] = object_slot;
            ctx.gpr[5] = word(rt, temp);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = temp;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[31] = word(rt, frame.at(0x28u));
}
// Takes an object into sp+4 (0x088297A8, 0x088294D0 on its pointer, released with 0x08A5B9EC), fills the float array at sp+0xC
// with 0x08917F78 (through 0x0885E710 on the object) and the list at sp+8 with 0x08A98C1C (3 elements). For each element it calls
// 0x08A87EEC with the float (f12) and sp, assigns the result to the list's array slot (+0x14 + 4 * index) and releases the temporary.
// The output slot gets the list's release at the end.
void func_0882EE14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x24u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x38u), G[22]); G[22] = G[4]; G[4] = G[17]; put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885E710u); G[21] = frame.at(0xCu); G[5] = G[2]; G[4] = G[21]; G[6] = 0u; G[18] = frame.at(8u); call_here(rt, ctx, 0x08917F78u); G[4] = G[18]; G[5] = 3u; call_here(rt, ctx, 0x08A98C1Cu); G[20] = value; G[17] = 0u; G[19] = 3u; G[2] = word(rt, frame.at(8u)); do { G[4] = G[17] << 2; G[3] = G[21] + G[4]; G[16] = word(rt, G[2] + 0x14u); ctx.fpr[12] = float_at(rt, G[3]); G[17] += 1u; G[16] += G[4]; G[4] = value; call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != value) { G[5] = word(rt, value); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(8u)); } while (G[17] != G[19]); G[5] = word(rt, frame.at(8u)); if (G[22] != G[18]) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x3Cu)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// Takes an object into sp+4 (0x088297A8, 0x088294D0 on its pointer, released with 0x08A5B9EC), fills the float array at sp+0xC
// with 0x08917FAC (through 0x0885E710 on the object) and the list at sp+8 with 0x08A98C1C (4 elements). For each element it calls
// 0x08A87EEC with the float (f12) and sp, assigns the result to the list's array slot (+0x14 + 4 * index) and releases the temporary.
// The output slot gets the list's release at the end.
void func_0882EF30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x24u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x38u), G[22]); G[22] = G[4]; G[4] = G[17]; put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885E710u); G[21] = frame.at(0xCu); G[5] = G[2]; G[4] = G[21]; G[6] = 0u; G[19] = frame.at(8u); call_here(rt, ctx, 0x08917FACu); G[4] = G[19]; G[5] = 4u; call_here(rt, ctx, 0x08A98C1Cu); G[20] = value; G[17] = 0u; G[18] = 4u; G[2] = word(rt, frame.at(8u)); do { G[4] = G[17] << 2; G[3] = G[21] + G[4]; G[16] = word(rt, G[2] + 0x14u); ctx.fpr[12] = float_at(rt, G[3]); G[17] += 1u; G[16] += G[4]; G[4] = value; call_here(rt, ctx, 0x08A87EECu); G[4] = G[16]; if (G[16] != value) { G[5] = word(rt, value); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, frame.at(8u)); } while (G[17] != G[18]); G[5] = word(rt, frame.at(8u)); if (G[22] != G[19]) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x3Cu)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// Takes an object into sp+4 (0x088297A8, then 0x088294D0 on its pointer, released with 0x08A5B9EC), gets a list from 0x0885EDF8
// (+4 is its array) and 0x0885EC1C (the count), and fills the list with 0x08A98C1C. For each element index it calls 0x088D6294,
// assigns the result to the array slot at list+0x14 + 4 * index (0x08A85B1C, 0x08A5BAD8 when it differs) and releases the temporary.
// The output slot gets the list's release at the end (0x08A5BAD8 when it differs).
void func_08830350(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x28u), G[22]); G[22] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[16]; G[20] = G[2] + 4u; G[19] = frame.at(8u); call_here(rt, ctx, 0x0885EC1Cu); G[18] = G[2]; G[4] = G[19]; G[5] = G[2]; call_here(rt, ctx, 0x08A98C1Cu); G[21] = value; if (static_cast<std::int32_t>(G[18]) > 0) { G[17] = 0u; G[5] = G[17]; do { G[4] = G[20]; call_here(rt, ctx, 0x088D6294u); G[4] = word(rt, frame.at(8u)); G[3] = G[17] << 2; G[5] = G[2]; G[16] = word(rt, G[4] + 0x14u); G[4] = value; G[17] += 1u; G[16] += G[3]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[16]; if (G[16] != value) { G[5] = word(rt, value); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = G[17]; } while (G[18] != G[17]); } G[5] = word(rt, frame.at(8u)); if (G[22] != G[19]) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Does nothing when a2 <= 0 (signed). Otherwise calls the vtable entry +0x0C of the object at a3 (a1 = its pointer; the output in
// sp+0xC, a0 = sp+0xC), then 0x088297A8 on sp+8 with a1, the object 0x088294D0 / 0x0885EDF8 / 0x088DAF90 chain, assigns the result
// to sp+4 (0x08A85B1C) and the output slot (0x08A5BAD8 when it differs), and releases sp+4. Finally releases the sp+0xC object
// through 0x08B60804 and 0x08B8542C when the count check fails.
void func_088312C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {17u, 0x14u}, {31u, 0x20u}, {18u, 0x18u}, {16u, 0x10u}});
    const u32 out = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 source_slot = ctx.gpr[7];
    const u32 produced = frame.at(0xCu);
    const u32 list = frame.at(8u);
    const u32 temp = frame.at(4u);
    if (static_cast<s32>(count) > 0) {
        const u32 source = word(rt, source_slot);
        if (source == 0u) {
            ctx.gpr[4] = 0x08C9A2B4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = produced;
        ctx.gpr[5] = source;
        const u32 method = word(rt, word(rt, source) + 0x0Cu);
        ctx.gpr[2] = method;
        call_here(rt, ctx, method);
        ctx.gpr[5] = second;
        ctx.gpr[4] = list;
        call_here(rt, ctx, 0x088297A8u);
        const u32 object = word(rt, list);
        if (object == 0u) {
            ctx.gpr[4] = 0x08C9A2F8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088294D0u);
        const u32 owner = ctx.gpr[2];
        ctx.gpr[4] = list;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x0885EDF8u);
        ctx.gpr[5] = word(rt, produced);
        ctx.gpr[4] = ctx.gpr[2];
        call_here(rt, ctx, 0x088DAF90u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = temp;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[5] = word(rt, temp);
        if (out != temp) {
            ctx.gpr[4] = out;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = temp;
        call_here(rt, ctx, 0x08A5B9ECu);
        const u32 released = word(rt, produced);
        const u32 hold = released - 0xCu;
        if (hold != 0x08D74FD0u) {
            if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {released - 4u, 0xFFFFFFFFu})) <= 0) {
                ctx.gpr[4] = hold;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
    }
    ctx.gpr[31] = word(rt, frame.at(0x20u));
}
void func_0883BE74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x80u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x6Cu), G[23]); G[23] = G[4]; put(rt, frame.at(0x68u), G[22]); G[22] = frame.at(4u); put(rt, frame.at(0x60u), G[20]); put(rt, frame.at(0x74u), G[31]); put(rt, frame.at(0x70u), G[30]); put(rt, frame.at(0x64u), G[21]); put(rt, frame.at(0x5Cu), G[19]); put(rt, frame.at(0x58u), G[18]); put(rt, frame.at(0x54u), G[17]); put(rt, frame.at(0x50u), G[16]); call_here(rt, ctx, 0x08931090u); G[20] = G[2]; G[4] = G[22]; G[5] = G[2]; call_here(rt, ctx, 0x08A98C1Cu); G[19] = 0u; if (static_cast<std::int32_t>(G[20]) > 0) { G[21] = frame.at(8u); G[30] = 0x08CA0000u; G[4] = G[19]; do { G[5] = G[21]; G[6] = 0x40u; call_here(rt, ctx, 0x0893119Cu); G[4] = G[21]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08930170u); G[18] = word(rt, frame.at(4u)); G[16] = G[2]; G[17] = G[3]; G[4] = 0x08C9C42Cu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = value; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x08A5DEE8u); G[2] = word(rt, G[18] + 0x14u); G[3] = G[19] << 2; G[2] += G[3]; G[4] = G[2]; if (G[2] != value) { G[5] = word(rt, value); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = value; call_here(rt, ctx, 0x08A5B9ECu); } G[19] += 1u; G[4] = G[19]; } while (G[20] != G[19]); } G[5] = word(rt, frame.at(4u)); if (G[23] != G[22]) { G[4] = G[23]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[22]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x74u)); G[30] = word(rt, frame.at(0x70u)); G[23] = word(rt, frame.at(0x6Cu)); G[22] = word(rt, frame.at(0x68u)); G[21] = word(rt, frame.at(0x64u)); G[20] = word(rt, frame.at(0x60u)); G[19] = word(rt, frame.at(0x5Cu)); G[18] = word(rt, frame.at(0x58u)); G[17] = word(rt, frame.at(0x54u)); G[16] = word(rt, frame.at(0x50u)); } } }
void func_0883E6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x80u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x6Cu), G[23]); G[23] = G[4]; put(rt, frame.at(0x68u), G[22]); G[22] = frame.at(4u); put(rt, frame.at(0x60u), G[20]); put(rt, frame.at(0x74u), G[31]); put(rt, frame.at(0x70u), G[30]); put(rt, frame.at(0x64u), G[21]); put(rt, frame.at(0x5Cu), G[19]); put(rt, frame.at(0x58u), G[18]); put(rt, frame.at(0x54u), G[17]); put(rt, frame.at(0x50u), G[16]); call_here(rt, ctx, 0x08931098u); G[20] = G[2]; G[4] = G[22]; G[5] = G[2]; call_here(rt, ctx, 0x08A98C1Cu); G[19] = 0u; if (static_cast<std::int32_t>(G[20]) > 0) { G[21] = frame.at(8u); G[30] = 0x08CA0000u; G[4] = G[19]; do { G[5] = G[21]; G[6] = 0x40u; call_here(rt, ctx, 0x089311B4u); G[4] = G[21]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08931014u); G[18] = word(rt, frame.at(4u)); G[16] = G[2]; G[17] = G[3]; G[4] = 0x08C9C42Cu; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = value; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x08A5DEE8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[19] << 2; G[2] += G[3]; G[4] = G[2]; if (G[2] != value) { G[5] = word(rt, value); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = value; call_here(rt, ctx, 0x08A5B9ECu); } G[19] += 1u; G[4] = G[19]; } while (G[20] != G[19]); } G[5] = word(rt, frame.at(4u)); if (G[23] != G[22]) { G[4] = G[23]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[22]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x74u)); G[30] = word(rt, frame.at(0x70u)); G[23] = word(rt, frame.at(0x6Cu)); G[22] = word(rt, frame.at(0x68u)); G[21] = word(rt, frame.at(0x64u)); G[20] = word(rt, frame.at(0x60u)); G[19] = word(rt, frame.at(0x5Cu)); G[18] = word(rt, frame.at(0x58u)); G[17] = word(rt, frame.at(0x54u)); G[16] = word(rt, frame.at(0x50u)); } } }
// Takes an object into sp+4 (0x088547C4, then 0x08854678 on its pointer, released with 0x08A5B9EC), calls 0x088A5CC0 on the
// object with the float array at sp+0xC and the temporaries sp+0x10..0x1C, fills the list at sp+8 with 0x08A98C1C (5 elements).
// For each of the 5 floats it calls 0x08A87EEC with the float (f12) and sp, assigns the result to the list's array slot
// (+0x14 + 4 * index) and releases the temporary. The output slot gets the list's release at the end.
void func_088511E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x24u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x38u), G[22]); G[22] = G[4]; G[4] = G[17]; put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9D3BCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[17]; G[21] = frame.at(0xCu); call_here(rt, ctx, 0x08A5B9ECu); G[20] = frame.at(8u); G[4] = G[16]; G[5] = G[21]; G[6] = frame.at(0x10u); G[7] = frame.at(0x14u); G[8] = frame.at(0x18u); G[9] = frame.at(0x1Cu); call_here(rt, ctx, 0x088A5CC0u); G[4] = G[20]; G[5] = 5u; call_here(rt, ctx, 0x08A98C1Cu); G[19] = value; G[17] = 0u; G[18] = 0x14u; G[3] = word(rt, frame.at(8u)); do { G[2] = G[17] + G[21]; ctx.fpr[12] = float_at(rt, G[2]); G[16] = word(rt, G[3] + 0x14u); G[4] = value; call_here(rt, ctx, 0x08A87EECu); G[16] += G[17]; G[4] = G[16]; G[17] += 4u; if (G[16] != value) { G[5] = word(rt, value); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(8u)); } while (G[17] != G[18]); G[5] = word(rt, frame.at(8u)); if (G[22] != G[20]) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x3Cu)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
void func_08856D40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0x9Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x98u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0xA4u), G[21]); G[21] = frame.at(0x10u); put(rt, frame.at(0xA0u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x94u), G[17]); put(rt, frame.at(0x90u), G[16]); put(rt, frame.at(0xA8u), G[31]); G[17] = frame.at(8u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(0xCu)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A5A90u); G[8] = 0x08C9E52Cu; G[6] = 0x08C9E518u; G[7] = G[2]; G[5] = 0x80u; G[4] = G[21]; call_here(rt, ctx, 0x08B3767Cu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = G[21]; G[6] = frame.at(1u); G[4] = G[20]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[31] = word(rt, frame.at(0xA8u)); G[21] = word(rt, frame.at(0xA4u)); G[20] = word(rt, frame.at(0xA0u)); G[19] = word(rt, frame.at(0x9Cu)); G[18] = word(rt, frame.at(0x98u)); G[17] = word(rt, frame.at(0x94u)); G[16] = word(rt, frame.at(0x90u)); } } }
// Takes an object into sp+4 (0x08AB85F0, 0x08AB856C), feeds its results to 0x08B77BF4 and 0x08B71EC8 and keeps the float result
// (f0) as a scale. When the count word at sp+0xC is positive and 0x0886B2E0 (on the object at a0) gives a positive n, for each of
// the n elements: 0x0886BC5C gives an element; when 0x0886A950 (element, 0x08CA0088) is non-zero, 0x0886A9A0 (element, 2) gives a
// value passed to 0x08881D04 with the scale in f12. Finally releases sp+4 through 0x08B60804 and 0x08B93554 when the check fails.
void func_088783D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); auto &F = ctx.fpr; put(rt, frame.at(0x20u), G[16]); G[16] = frame.at(4u); put(rt, frame.at(0x2Cu), G[19]); G[19] = G[4]; G[4] = G[16]; put(rt, frame.at(0x34u), G[31]); put_float(rt, frame.at(0x40u), F[20]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BF4u); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B71EC8u); G[2] = word(rt, frame.at(0xCu)); F[20] = F[0]; if (static_cast<std::int32_t>(G[2]) > 0) { G[4] = word(rt, G[19]); call_here(rt, ctx, 0x0886B2E0u); G[18] = G[2]; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = 0u; G[20] = 0x08CA0000u; G[4] = word(rt, G[19]); do { G[5] = G[17]; G[17] += 1u; call_here(rt, ctx, 0x0886BC5Cu); G[16] = G[2]; G[4] = G[2]; G[5] = 0x08CA0088u; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A950u); G[4] = G[16]; G[5] = 2u; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A9A0u); F[12] = F[20]; G[4] = G[2]; call_here(rt, ctx, 0x08881D04u); } } if (G[18] == G[17]) break; G[4] = word(rt, G[19]); } while (true); } } G[4] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } G[31] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); F[20] = float_at(rt, frame.at(0x40u)); } } }
// Returns 1 after copying 32 bytes (one record) from the object's buffer (+0xC plus its base word) to the destination, and advances
// the object's count (+8) and offset (+0xC); returns 0 when the object's flag (+0x18) is set, or when its count is not below the
// swapped limit word (0x08894E10 then runs on the object). The base word comes from 0x08894B60.
void func_088950E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}});
    const u32 object = ctx.gpr[4];
    const u32 dst = ctx.gpr[5];
    u32 copied = 0u;
    if (load8(object + 0x18u) == 0u) {
        const u32 owner = word(rt, object);
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08894B60u);
        const u32 limit = __builtin_bswap32(word(rt, ctx.gpr[2] + 0xCu));
        const u32 count = word(rt, object + 8u);
        ctx.gpr[4] = object;
        copied = 1u;
        if (static_cast<s32>(count) < static_cast<s32>(limit)) {
            const u32 src = word(rt, object + 0xCu) + owner;
            std::uint8_t bytes[32];
            for (unsigned i = 0; i < 32u; ++i) bytes[i] = load8(src + i);
            for (unsigned i = 0; i < 32u; ++i) store8(dst + i, bytes[i]);
            const u32 offset = word(rt, object + 0xCu);
            const u32 next_count = word(rt, object + 8u);
            put(rt, object + 8u, next_count + 1u);
            put(rt, object + 0xCu, offset + 0x20u);
        } else {
            call_here(rt, ctx, 0x08894E10u);
            copied = 0u;
        }
    }
    ctx.gpr[11] = copied;
    ctx.gpr[31] = word(rt, frame.at(0xCu));
    ctx.gpr[2] = copied;
}
// 0x088A40B0 (a0 = the object): five values (keys 5, 6, 4, 1 and 2, in that order) are looked up with 0x089445D8(word(object + 0x18), key) and,
// when one is present, 0x089444F8(word(object + 0x18), key, 0, 0) gives its value; they fill the five words at sp (all -1 first) and
// 0x088A6628(object + 8, sp) takes the block. A key that was present leaves 0 in a2 for the following calls, as in the asm.
void func_088A40B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {31u, 0x28u}});
    ctx.gpr[16] = object;
    ctx.gpr[17] = 0x1u;
    const u32 values = frame.at(0u);
    for (u32 offset = 0u; offset <= 0x10u; offset += 0x4u) put(rt, values + offset, 0xFFFFFFFFu);
    const u32 keys[5] = {0x5u, 0x6u, 0x4u, 0x1u, 0x2u};
    u32 rest = ctx.gpr[6];
    for (unsigned index = 0; index < 5u; ++index) {
        if (call_set(rt, ctx, 0x089445D8u, {word(rt, object + 0x18u), keys[index], rest}) == 0x1u) {
            rest = 0u;
            put(rt, values + 0x4u * index, call_set(rt, ctx, 0x089444F8u, {word(rt, object + 0x18u), keys[index], 0u, 0u}));
        }
    }
    call_set(rt, ctx, 0x088A6628u, {object + 0x8u, values, rest});
}
void func_088B0638(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); G[20] = G[5] + 0x20u; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; G[4] = G[20]; put(rt, frame.at(0x18u), G[18]); G[18] = G[6]; put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[5] = G[18]; G[4] = G[17]; G[6] = frame.at(1u); call_here(rt, ctx, 0x08B93CD8u); G[4] = G[16] + 8u; G[5] = G[17]; call_here(rt, ctx, 0x08BAED18u); G[16] += 0xCu; bool found = false; if (G[16] != G[2]) { G[7] = word(rt, G[2] + 0x18u); G[8] = G[2] + 0x14u; if (G[7] != 0u) { G[2] = word(rt, G[7] + 4u); if (G[2] != 0u) { put(rt, G[19] + 4u, G[7]); G[5] = G[7] + 4u; G[4] = word(rt, G[7] + 4u); G[3] = G[4] + 1u; if (G[4] != 0u) { G[6] = word(rt, G[5]); G[2] = G[3]; put(rt, G[5], G[2]); G[2] = 1u; } G[2] = word(rt, G[8]); put(rt, G[19], G[2]); found = true; } } } if (!found) { put(rt, G[19], 0u); put(rt, G[19] + 4u, 0u); } G[4] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } G[4] = G[20]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[19]; G[31] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_257
} // namespace gt::game

#define HOT257(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_257::name, gt::ReturnKind::kind)
HOT257(0x08A05528u, func_08A05528, Word);
HOT257(0x08A056D8u, func_08A056D8, Word);
HOT257(0x08A09530u, func_08A09530, Word);
HOT257(0x08B41E58u, func_08B41E58, Word);
HOT257(0x08B75F68u, func_08B75F68, Word);
// HOT257(0x08BAF828u, func_08BAF828, Word);  // no comparable synthetic case yet
HOT257(0x08817B10u, func_08817B10, Word);
HOT257(0x0882650Cu, func_0882650C, Word);
// HOT257(0x0882EE14u, func_0882EE14, Word);  // no comparable synthetic case yet
// HOT257(0x0882EF30u, func_0882EF30, Word);  // no comparable synthetic case yet
// HOT257(0x08830350u, func_08830350, Word);  // no comparable synthetic case yet
HOT257(0x088312C0u, func_088312C0, Word);
HOT257(0x0883BE74u, func_0883BE74, Word);
HOT257(0x0883E6B0u, func_0883E6B0, Word);
// HOT257(0x088511E0u, func_088511E0, Word);  // no comparable synthetic case yet
// HOT257(0x08856D40u, func_08856D40, Word);  // no comparable synthetic case yet
HOT257(0x088783D4u, func_088783D4, Word);
HOT257(0x088950E0u, func_088950E0, Word);
HOT257(0x088A40B0u, func_088A40B0, Word);
// HOT257(0x088B0638u, func_088B0638, Word);  // no comparable synthetic case yet
